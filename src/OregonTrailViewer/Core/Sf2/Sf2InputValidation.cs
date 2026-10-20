// SPDX-License-Identifier: 0BSD

using System.Buffers.Binary;

namespace OregonTrailViewer.Core.Sf2;

/// <summary>Checks the encoded extents consumed by the pinned SoundFont parser before it allocates sample or record arrays.</summary>
/// <remarks>
/// This header-only pass follows MeltySynth's INFO, sdta and pdta consumption order, including its declared string padding.
/// It does not materialize payloads or replace the parser's semantic checks. Valid banks still require decoded allocations.
/// </remarks>
internal static class Sf2InputValidation
{
    /// <summary>Validates one SoundFont from the current position without consuming or owning the borrowed stream.</summary>
    /// <param name="source">A readable, seekable view whose length bounds the admitted encoded bank.</param>
    /// <param name="cancellationToken">Cancellation checked before and after each bounded header read.</param>
    /// <exception cref="ArgumentNullException">The borrowed input is null.</exception>
    /// <exception cref="ArgumentException">The borrowed input cannot be read or sought.</exception>
    /// <exception cref="InvalidDataException">A required header, declared extent or fixed-width record layout is malformed.</exception>
    /// <exception cref="OperationCanceledException">The caller cancels validation.</exception>
    /// <remarks>The starting position is restored on success or failure; unrelated stream I/O failures propagate.</remarks>
    internal static void Validate(Stream source, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(source);
        if (!source.CanRead || !source.CanSeek)
            throw new ArgumentException("SoundFont validation requires a readable, seekable stream.", nameof(source));
        cancellationToken.ThrowIfCancellationRequested();
        var start = source.Position;
        try
        {
            var length = source.Length;
            if (start < 0 || start > length)
                throw new InvalidDataException("The SoundFont starts outside its admitted input.");
            Span<byte> header = stackalloc byte[12];
            ReadHeader(source, header, length, cancellationToken);
            if (!header[..4].SequenceEqual("RIFF"u8) || !header[8..].SequenceEqual("sfbk"u8))
                throw new InvalidDataException("The input is not a RIFF SoundFont bank.");
            var size = BinaryPrimitives.ReadUInt32LittleEndian(header[4..8]);
            if (size < 4 || size > length - start - 8)
                throw new InvalidDataException("The SoundFont RIFF extent exceeds its admitted input.");
            var end = start + 8 + size;
            ReadList(source, "INFO"u8, end, cancellationToken);
            ReadList(source, "sdta"u8, end, cancellationToken);
            ReadList(source, "pdta"u8, end, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
        }
        finally
        {
            source.Position = start;
        }
    }

    /// <summary>Checks one required list and its immediate children without reading any child payload.</summary>
    /// <param name="source">The borrowed input positioned at the list header.</param>
    /// <param name="type">The list type consumed next by the existing parser.</param>
    /// <param name="parentEnd">The exclusive end of the admitted RIFF body.</param>
    /// <param name="token">Cancellation checked at every header boundary.</param>
    private static void ReadList(Stream source, ReadOnlySpan<byte> type, long parentEnd, CancellationToken token)
    {
        Span<byte> header = stackalloc byte[12];
        ReadHeader(source, header, parentEnd, token);
        if (!header[..4].SequenceEqual("LIST"u8) || !header[8..].SequenceEqual(type))
            throw new InvalidDataException("A required SoundFont list is missing or out of order.");
        var size = BinaryPrimitives.ReadInt32LittleEndian(header[4..8]);
        if (size < 4 || size - 4 > parentEnd - source.Position)
            throw new InvalidDataException("A SoundFont list exceeds its parent extent.");
        var end = source.Position + size - 4;
        while (source.Position < end)
        {
            ReadHeader(source, header[..8], end, token);
            var payloadSize = BinaryPrimitives.ReadInt32LittleEndian(header[4..8]);
            if (payloadSize < 0 || payloadSize > end - source.Position)
                throw new InvalidDataException("A SoundFont chunk exceeds its parent extent.");
            ValidateLeaf(type, header[..4], payloadSize);
            // The pinned parser consumes declared lengths; adding RIFF padding here would admit a different cursor layout.
            source.Position += payloadSize;
        }
    }

    /// <summary>Rejects lengths incompatible with the pinned parser's fixed-size reads and record allocations.</summary>
    /// <param name="listType">The enclosing list's four-byte identifier.</param>
    /// <param name="chunkType">The immediate child's four-byte identifier.</param>
    /// <param name="size">The nonnegative payload length already bounded by its admitted parent.</param>
    private static void ValidateLeaf(ReadOnlySpan<byte> listType, ReadOnlySpan<byte> chunkType, int size)
    {
        if (listType.SequenceEqual("INFO"u8))
        {
            if ((chunkType.SequenceEqual("ifil"u8) || chunkType.SequenceEqual("iver"u8)) && size != 4)
                throw new InvalidDataException("A SoundFont version chunk must contain exactly four bytes.");
            return;
        }
        if (listType.SequenceEqual("sdta"u8))
        {
            if (chunkType.SequenceEqual("smpl"u8) && (size < 4 || size % 2 != 0))
                throw new InvalidDataException("SoundFont sample data must contain complete sixteen-bit samples and its format prefix.");
            return;
        }
        var recordSize = GetParameterRecordSize(chunkType);
        if (recordSize != 0 && size % recordSize != 0)
            throw new InvalidDataException("A SoundFont parameter chunk contains an incomplete fixed-width record.");
    }

    /// <summary>Returns the encoded width of a known pdta record without decoding or allocating its records.</summary>
    /// <param name="chunkType">The immediate child's four-byte identifier.</param>
    /// <returns>The fixed record width, or zero for a chunk left to the parser's semantic validation.</returns>
    private static int GetParameterRecordSize(ReadOnlySpan<byte> chunkType)
    {
        if (chunkType.SequenceEqual("phdr"u8)) return 38;
        if (chunkType.SequenceEqual("pbag"u8) || chunkType.SequenceEqual("pgen"u8) ||
            chunkType.SequenceEqual("ibag"u8) || chunkType.SequenceEqual("igen"u8)) return 4;
        if (chunkType.SequenceEqual("pmod"u8) || chunkType.SequenceEqual("imod"u8)) return 10;
        if (chunkType.SequenceEqual("inst"u8)) return 22;
        if (chunkType.SequenceEqual("shdr"u8)) return 46;
        return 0;
    }

    /// <summary>Reads at most twelve header bytes after checking the enclosing extent and preserves unrelated I/O failures.</summary>
    /// <param name="source">The borrowed seekable input.</param>
    /// <param name="header">The fixed-size stack buffer to fill.</param>
    /// <param name="end">The exclusive enclosing bound, itself within the admitted input.</param>
    /// <param name="token">Cancellation checked before and after synchronous reads.</param>
    private static void ReadHeader(Stream source, Span<byte> header, long end, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        if (source.Position > end || header.Length > end - source.Position)
            throw new InvalidDataException("A SoundFont header is truncated by its enclosing extent.");
        try
        {
            source.ReadExactly(header);
        }
        catch (EndOfStreamException failure)
        {
            throw new InvalidDataException("A SoundFont header is truncated by its input.", failure);
        }
        token.ThrowIfCancellationRequested();
    }
}
