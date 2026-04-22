using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     A RIFF chunk: four-character header, size, and a byte view over the payload.
///     Follows the Microsoft RIFF format used by DLS, WAV, and SF2.
/// </summary>
public sealed class RiffChunk
{
    public RiffChunk(string header, ReadOnlyMemory<byte> data)
    {
        Header = header;
        Data = data;
    }

    public string Header { get; }

    public ReadOnlyMemory<byte> Data { get; }

    public int Size => Data.Length;

    /// <summary>
    ///     Returns the list-type ("INFO", "wvpl", etc.) of a LIST chunk, or null if this isn't a LIST.
    /// </summary>
    public string? ListType
    {
        get
        {
            if (Header != "LIST" || Data.Length < 4) return null;
            return Encoding.ASCII.GetString(Data.Span[..4]);
        }
    }

    public override string ToString()
    {
        return $"{Header} ({Size} bytes)";
    }

    /// <summary>
    ///     Reads a single chunk from the cursor and advances it past the chunk (including RIFF pad).
    /// </summary>
    public static RiffChunk Read(ref ReadOnlySpan<byte> cursor, ReadOnlyMemory<byte> source)
    {
        if (cursor.Length < 8)
        {
            throw new InvalidDataException("Truncated RIFF chunk header");
        }

        var header = Encoding.ASCII.GetString(cursor[..4]);
        var size = (int)BinaryPrimitives.ReadUInt32LittleEndian(cursor[4..8]);
        // Some DLS files carry blank headers for trailing garbage; defend against that.
        if (string.IsNullOrWhiteSpace(header) || header.Length != 4)
        {
            size = 0;
        }

        var headerOffset = source.Length - cursor.Length;
        var dataOffset = headerOffset + 8;
        if (cursor.Length < 8 + size)
        {
            throw new InvalidDataException(
                $"RIFF chunk '{header}' claims {size} bytes but only {cursor.Length - 8} remain");
        }

        var data = source.Slice(dataOffset, size);
        var consumed = 8 + size + size % 2;
        if (consumed > cursor.Length) consumed = cursor.Length;
        cursor = cursor[consumed..];
        return new RiffChunk(header, data);
    }

    /// <summary>
    ///     Reads all chunks from a cursor until it is exhausted.
    /// </summary>
    public static List<RiffChunk> ReadAll(ReadOnlyMemory<byte> source)
    {
        var chunks = new List<RiffChunk>();
        var cursor = source.Span;
        while (cursor.Length >= 8)
        {
            chunks.Add(Read(ref cursor, source));
        }

        return chunks;
    }

    /// <summary>
    ///     Returns the first LIST chunk whose inner type (first four bytes of data) matches.
    ///     Chunks of type "LIST" carry a nested four-character type code at offset 0.
    /// </summary>
    public RiffChunk? FindListType(string listType)
    {
        if (Header != "LIST" || Data.Length < 4) return null;
        var innerType = Encoding.ASCII.GetString(Data.Span[..4]);
        if (innerType != listType) return null;
        return this;
    }

    /// <summary>
    ///     Iterates chunks inside a LIST chunk (skipping the 4-byte list type prefix).
    /// </summary>
    public IReadOnlyList<RiffChunk> ReadListChildren()
    {
        if (Header != "LIST")
        {
            throw new InvalidOperationException($"Cannot read list children from a '{Header}' chunk");
        }

        if (Data.Length < 4)
        {
            return [];
        }

        return ReadAll(Data[4..]);
    }
}

/// <summary>
///     Convenience: searches a collection of top-level chunks for a LIST chunk with the given inner type.
/// </summary>
public static class RiffChunkExtensions
{
    public static RiffChunk? FindList(this IEnumerable<RiffChunk> chunks, string listType)
    {
        foreach (var chunk in chunks)
        {
            if (chunk.Header == "LIST" && chunk.ListType == listType)
            {
                return chunk;
            }
        }

        return null;
    }

    public static RiffChunk? FindByHeader(this IEnumerable<RiffChunk> chunks, string header)
    {
        foreach (var chunk in chunks)
        {
            if (chunk.Header == header) return chunk;
        }

        return null;
    }
}