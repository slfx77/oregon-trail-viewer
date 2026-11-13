using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core.Dls;

/// <summary>
///     A RIFF chunk: four-character header, size, and a byte view over the payload.
///     Follows the Microsoft RIFF format used by DLS, WAV, and SF2.
/// </summary>
public sealed class RiffChunk
{
    private ReadOnlyMemory<byte> _data;
    private readonly Stream? _source;
    private readonly long _dataOffset;
    private readonly int _size;
    private readonly CancellationToken _sourceCancellation;
    private bool _materialized;

    /// <summary>Retains the original borrowed memory without copying its chunk payload.</summary>
    /// <param name="header">The original four-character identifier.</param>
    /// <param name="data">The payload retained by this chunk and any sample slices.</param>
    public RiffChunk(string header, ReadOnlyMemory<byte> data)
    {
        Header = header;
        _data = data;
        _size = data.Length;
        _materialized = true;
    }

    /// <summary>Retains a borrowed seekable range until its metadata or sample payload is consumed.</summary>
    /// <param name="header">The already validated four-character identifier.</param>
    /// <param name="source">The caller-owned seekable input, open through complete model parsing.</param>
    /// <param name="dataOffset">The absolute start of this payload in that input.</param>
    /// <param name="size">The original payload size, excluding padding.</param>
    /// <param name="cancellationToken">Cancellation for deferred payload reads.</param>
    private RiffChunk(string header, Stream source, long dataOffset, int size, CancellationToken cancellationToken)
    {
        Header = header;
        _source = source;
        _dataOffset = dataOffset;
        _size = size;
        _sourceCancellation = cancellationToken;
    }

    public string Header { get; }

    /// <summary>Gets borrowed original memory, or owns one materialized leaf payload from a stream-backed chunk.</summary>
    /// <remarks>Stream parsing consumes all model-required payloads before its caller closes the borrowed input.</remarks>
    public ReadOnlyMemory<byte> Data
    {
        get
        {
            if (!_materialized)
            {
                var bytes = new byte[_size];
                ReadAtExactly(_source!, _dataOffset, bytes, _sourceCancellation);
                _data = bytes;
                _materialized = true;
            }
            return _data;
        }
    }

    /// <summary>Gets the admitted payload size without loading a stream-backed payload.</summary>
    public int Size => _size;

    /// <summary>
    ///     Returns the list-type ("INFO", "wvpl", etc.) of a LIST chunk, or null if this isn't a LIST.
    /// </summary>
    public string? ListType
    {
        get
        {
            if (Header != "LIST" || Size < 4)
            {
                return null;
            }
            if (_source is null || _materialized)
            {
                return Encoding.ASCII.GetString(Data.Span[..4]);
            }
            Span<byte> type = stackalloc byte[4];
            ReadAtExactly(_source, _dataOffset, type, _sourceCancellation);
            return Encoding.ASCII.GetString(type);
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

        var (header, size) = ReadHeader(cursor);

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

    /// <summary>Indexes borrowed seekable chunks without reading ignored payloads or materializing LIST containers.</summary>
    /// <param name="source">The caller-owned input, retained through model construction.</param>
    /// <param name="offset">The absolute start of the chunk sequence.</param>
    /// <param name="length">The admitted sequence extent using the original signed RIFF size policy.</param>
    /// <param name="cancellationToken">Cancellation for header reads and descriptor publication.</param>
    /// <returns>Original ordered chunks whose required payloads are loaded only by model readers.</returns>
    /// <exception cref="InvalidDataException">A complete header claims more payload than remains.</exception>
    /// <exception cref="EndOfStreamException">The admitted input ends before a required header can be read.</exception>
    internal static List<RiffChunk> ReadAll(Stream source, long offset, int length,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (length < 0 || length > source.Length - offset)
        {
            throw new ArgumentOutOfRangeException(nameof(length));
        }
        var chunks = new List<RiffChunk>();
        var remaining = length;
        Span<byte> bytes = stackalloc byte[8];
        while (remaining >= 8)
        {
            cancellationToken.ThrowIfCancellationRequested();
            ReadAtExactly(source, offset, bytes, cancellationToken);
            var (header, size) = ReadHeader(bytes);
            if (remaining < unchecked(8 + size))
            {
                throw new InvalidDataException(
                    $"RIFF chunk '{header}' claims {size} bytes but only {remaining - 8} remain");
            }
            // The memory API rejects the same invalid signed/overflowed range before exposing a payload.
            if (size < 0 || size > remaining - 8)
            {
                throw new ArgumentOutOfRangeException(nameof(length));
            }
            var consumed = unchecked(8 + size + size % 2);
            if (consumed > remaining)
            {
                consumed = remaining;
            }
            if (consumed < 0)
            {
                throw new ArgumentOutOfRangeException(nameof(length));
            }
            chunks.Add(new RiffChunk(header, source, offset + 8, size, cancellationToken));
            offset += consumed;
            remaining -= consumed;
        }
        cancellationToken.ThrowIfCancellationRequested();
        return chunks;
    }

    /// <summary>Decodes the shared RIFF identifier and original signed-size/blank-header behavior.</summary>
    /// <param name="header">At least eight admitted bytes containing one complete chunk header.</param>
    /// <returns>The original identifier and payload size.</returns>
    private static (string Header, int Size) ReadHeader(ReadOnlySpan<byte> header)
    {
        var name = Encoding.ASCII.GetString(header[..4]);
        var size = (int)BinaryPrimitives.ReadUInt32LittleEndian(header[4..8]);
        if (string.IsNullOrWhiteSpace(name) || name.Length != 4)
        {
            size = 0;
        }
        return (name, size);
    }

    /// <summary>Reads one required payload with at most 64 KiB requested at a time, preserving original stream failures.</summary>
    /// <param name="source">The borrowed readable seekable stream, never closed by this method.</param>
    /// <param name="offset">The absolute source position for the required range.</param>
    /// <param name="destination">The owned leaf payload or small header destination.</param>
    /// <param name="cancellationToken">Cancellation before positioning, between reads and before publication.</param>
    /// <exception cref="EndOfStreamException">A required payload ends before its admitted extent.</exception>
    private static void ReadAtExactly(Stream source, long offset, Span<byte> destination,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        source.Position = offset;
        while (!destination.IsEmpty)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var read = source.Read(destination[..Math.Min(destination.Length, 65536)]);
            if (read == 0)
            {
                throw new EndOfStreamException();
            }
            destination = destination[read..];
        }
        cancellationToken.ThrowIfCancellationRequested();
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
        if (Header != "LIST" || Size < 4) return null;
        var innerType = ListType;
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

        if (Size < 4)
        {
            return [];
        }
        if (_source is not null && !_materialized)
        {
            return ReadAll(_source, _dataOffset + 4, Size - 4, cancellationToken);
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
    /// <exception cref="ArgumentNullException"><paramref name="chunks"/> is null.</exception>
    public static RiffChunk? FindList(this IEnumerable<RiffChunk> chunks, string listType) =>
        FindList(chunks, listType, default);

    /// <summary>Searches LIST types with cancellation before enumeration, between entries and before publication.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="listType">The exact, case-sensitive list type.</param>
    /// <param name="cancellationToken">Cancellation for search and result publication.</param>
    /// <returns>The first original matching chunk or null.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="chunks"/> is null.</exception>
    public static RiffChunk? FindList(this IEnumerable<RiffChunk> chunks, string listType,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(chunks);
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
    /// <exception cref="ArgumentNullException"><paramref name="chunks"/> is null.</exception>
    public static RiffChunk? FindByHeader(this IEnumerable<RiffChunk> chunks, string header) =>
        FindByHeader(chunks, header, default);

    /// <summary>Searches headers with cancellation before enumeration, between entries and after exhaustion.</summary>
    /// <param name="chunks">The borrowed sequence searched in its original order.</param>
    /// <param name="header">The exact, case-sensitive chunk header.</param>
    /// <param name="cancellationToken">Cancellation for search and result publication.</param>
    /// <returns>The first original matching chunk or null.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="chunks"/> is null.</exception>
    public static RiffChunk? FindByHeader(this IEnumerable<RiffChunk> chunks, string header,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(chunks);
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
