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

    /// <summary>Reads one borrowed chunk and advances the cursor past its existing RIFF padding.</summary>
    /// <param name="cursor">The unconsumed suffix of the source memory.</param>
    /// <param name="source">The retained memory borrowed by the returned chunk.</param>
    /// <returns>The next chunk with its original payload slice.</returns>
    public static RiffChunk Read(ref ReadOnlySpan<byte> cursor, ReadOnlyMemory<byte> source) =>
        Read(ref cursor, source, default);

    /// <summary>Reads one borrowed chunk with cancellation checks before parsing and result publication.</summary>
    /// <param name="cursor">The unconsumed source suffix, advanced past the chunk and optional padding.</param>
    /// <param name="source">The retained memory borrowed by the returned chunk.</param>
    /// <param name="cancellationToken">Cancellation for this synchronous parse.</param>
    /// <returns>The next chunk, preserving the existing tolerant padding and blank-header handling.</returns>
    public static RiffChunk Read(ref ReadOnlySpan<byte> cursor, ReadOnlyMemory<byte> source,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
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
        cancellationToken.ThrowIfCancellationRequested();
        cursor = cursor[consumed..];
        return new RiffChunk(header, data);
    }

    /// <summary>Reads complete chunks while retaining the existing tolerance for a short trailing suffix.</summary>
    /// <param name="source">The retained memory borrowed by every returned chunk.</param>
    /// <returns>Chunks in their original order.</returns>
    public static List<RiffChunk> ReadAll(ReadOnlyMemory<byte> source) => ReadAll(source, default);

    /// <summary>Reads borrowed chunks in order with cancellation at every chunk boundary and before publication.</summary>
    /// <param name="source">The retained memory borrowed by every returned chunk.</param>
    /// <param name="cancellationToken">Cancellation for iteration, including empty input.</param>
    /// <returns>The same complete chunks as the original parser.</returns>
    public static List<RiffChunk> ReadAll(ReadOnlyMemory<byte> source, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var chunks = new List<RiffChunk>();
        var cursor = source.Span;
        while (cursor.Length >= 8)
        {
            cancellationToken.ThrowIfCancellationRequested();
            chunks.Add(Read(ref cursor, source, cancellationToken));
        }

        cancellationToken.ThrowIfCancellationRequested();
        return chunks;
    }

    /// <summary>Returns this LIST chunk when its original four-character inner type matches.</summary>
    /// <param name="listType">The exact, case-sensitive list type.</param>
    /// <returns>This original chunk or null.</returns>
    public RiffChunk? FindListType(string listType) => FindListType(listType, default);

    /// <summary>Matches the borrowed LIST prefix without publishing a result after observed cancellation.</summary>
    /// <param name="listType">The exact, case-sensitive list type.</param>
    /// <param name="cancellationToken">Cancellation before examining or returning the chunk.</param>
    /// <returns>This original chunk when its list type matches; otherwise null.</returns>
    public RiffChunk? FindListType(string listType, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (Header != "LIST" || Data.Length < 4) return null;
        var innerType = Encoding.ASCII.GetString(Data.Span[..4]);
        cancellationToken.ThrowIfCancellationRequested();
        if (innerType != listType) return null;
        return this;
    }

    /// <summary>Reads the borrowed children after this LIST chunk's four-byte type prefix.</summary>
    /// <returns>The original child ordering, including an empty result for a short LIST payload.</returns>
    public IReadOnlyList<RiffChunk> ReadListChildren() => ReadListChildren(default);

    /// <summary>Reads borrowed LIST children with cancellation throughout chunk iteration.</summary>
    /// <param name="cancellationToken">Cancellation checked before empty results and during child parsing.</param>
    /// <returns>The original child ordering and payload slices.</returns>
    public IReadOnlyList<RiffChunk> ReadListChildren(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (Header != "LIST")
        {
            throw new InvalidOperationException($"Cannot read list children from a '{Header}' chunk");
        }

        if (Data.Length < 4)
        {
            return [];
        }

        return ReadAll(Data[4..], cancellationToken);
    }
}

/// <summary>
///     Convenience: searches a collection of top-level chunks for a LIST chunk with the given inner type.
/// </summary>
public static class RiffChunkExtensions
{
    /// <summary>Finds the first LIST with the exact requested inner type.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="listType">The exact, case-sensitive list type.</param>
    /// <returns>The first original matching chunk or null.</returns>
    public static RiffChunk? FindList(this IEnumerable<RiffChunk> chunks, string listType) =>
        FindList(chunks, listType, default);

    /// <summary>Searches LIST types with cancellation before enumeration, between entries and before publication.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="listType">The exact, case-sensitive list type.</param>
    /// <param name="cancellationToken">Cancellation for search and result publication.</param>
    /// <returns>The first original matching chunk or null.</returns>
    public static RiffChunk? FindList(this IEnumerable<RiffChunk> chunks, string listType,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        RiffChunk? match = null;
        foreach (var chunk in chunks)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (chunk.Header == "LIST" && chunk.ListType == listType)
            {
                match = chunk;
                break;
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return match;
    }

    /// <summary>Finds the first chunk with the exact requested four-character header.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="header">The exact, case-sensitive chunk header.</param>
    /// <returns>The first original matching chunk or null.</returns>
    public static RiffChunk? FindByHeader(this IEnumerable<RiffChunk> chunks, string header) =>
        FindByHeader(chunks, header, default);

    /// <summary>Searches headers with cancellation before enumeration, between entries and after exhaustion.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="header">The exact, case-sensitive chunk header.</param>
    /// <param name="cancellationToken">Cancellation for search and result publication.</param>
    /// <returns>The first original matching chunk or null.</returns>
    public static RiffChunk? FindByHeader(this IEnumerable<RiffChunk> chunks, string header,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        RiffChunk? match = null;
        foreach (var chunk in chunks)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (chunk.Header == header)
            {
                match = chunk;
                break;
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return match;
    }
}
