using System.Security.Cryptography;
using System.Text;
using MeltySynth;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Audio;
using Slfx77.Multitool.Media.Images;
using Slfx77.Multitool.Media.IO;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Produces requested Oregon artwork and audio metadata through the existing decoders and shared caches.</summary>
/// <remarks>
/// The caller retains the exact source lease and runs these methods on its bounded thumbnail worker.
/// Resource preparation resolves the original bytes and sibling palette before lookup; only a cache miss renders.
/// Resource capture and synchronous decoders may still allocate before the post-render dimension check.
/// </remarks>
public sealed class ScanThumbnailProducer
{
    internal const int MaximumEncodedBytes = 64 * 1024 * 1024;
    internal const int MaximumMidiBytes = 8 * 1024 * 1024;
    internal const int MaximumDecodedPixels = 16 * 1024 * 1024;
    internal const int MaximumDecodedEdge = 16_384;
    internal const int MaximumCellPixels = 1024;
    private const string Recipe = "otv-prepared-original-png-rgba8-shared-fit-v2";
    private static readonly UTF8Encoding IdentityEncoding = new(false, true);
    private readonly string _sourceId;
    private readonly ApplicationThumbnailCache _cache;
    private readonly Dictionary<ScanNode, string> _identities = new(ReferenceEqualityComparer.Instance);

    /// <summary>Captures exact catalog occurrences without reading payloads, opening cache storage or acquiring leases.</summary>
    /// <param name="sourceId">The original source's opaque identity.</param>
    /// <param name="catalog">The completed catalog from that source opening, preserving resource languages.</param>
    /// <param name="cache">The window's single application thumbnail cache owner.</param>
    public ScanThumbnailProducer(string sourceId, IReadOnlyList<AssetCatalogEntry> catalog, ApplicationThumbnailCache cache)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(sourceId);
        ArgumentNullException.ThrowIfNull(catalog);
        ArgumentNullException.ThrowIfNull(cache);
        _sourceId = sourceId;
        _cache = cache;
        var ids = new HashSet<string>(StringComparer.Ordinal);
        foreach (var entry in catalog)
        {
            if (entry.ConvertibleNode is not { } node) continue;
            if (!ids.Add(entry.Id) || !_identities.TryAdd(node, entry.Id))
                throw new ArgumentException("Thumbnail catalog occurrences must have distinct nodes and identities.", nameof(catalog));
        }
    }

    /// <summary>Renders and fits one original image, retaining exact resource and resolved-palette content in its cache key.</summary>
    /// <param name="node">An exact attached catalog node; same-path replacement objects are rejected.</param>
    /// <param name="cellPixels">The positive device-pixel cell extent, at most 1024.</param>
    /// <param name="cancellationToken">The worker request's linked source and realization cancellation.</param>
    /// <returns>Owned straight-alpha RGBA pixels, or null for an attached kind without artwork.</returns>
    /// <exception cref="NotSupportedException">Encoded input, original dimensions, rendered output or cell size exceeds policy.</exception>
    public DecodedImage? ProduceImage(ScanNode node, int cellPixels, CancellationToken cancellationToken)
    {
        var identity = Identity(node, cancellationToken);
        ArgumentOutOfRangeException.ThrowIfNegativeOrZero(cellPixels);
        if (cellPixels > MaximumCellPixels)
            throw new NotSupportedException("The thumbnail cell exceeds the gallery pixel budget.");
        var prepare = Preparation(node.Kind);
        if (prepare is null && node.Kind != NodeKind.LooseBmp) return null;
        if (node.BitmapWidth is { } width && node.BitmapHeight is { } height &&
            !ImageThumbnailDecoder.FitsDimensions(width, height, MaximumDecodedPixels, MaximumDecodedEdge))
            throw new NotSupportedException("The original image dimensions exceed the gallery pixel budget.");

        if (prepare is null)
        {
            using var input = OpenBounded(node, MaximumEncodedBytes, cancellationToken);
            return ProduceLooseImage(input, identity, cellPixels, cancellationToken);
        }
        using var source = OpenBoundedResource(node, MaximumEncodedBytes, cancellationToken);
        using var encoded = new ScanThumbnailRenderStream(cancellationToken);
        var prepared = prepare(node, cancellationToken);
        var digest = prepared.ComputeDigest(cancellationToken);
        var key = CreateKey(identity, node.Kind, cellPixels, digest, cancellationToken);
        var cache = _cache.TryOpen(cancellationToken);
        var cached = cache?.TryRead(key, cancellationToken);
        if (cached is not null)
        {
            cancellationToken.ThrowIfCancellationRequested();
            return cached;
        }
        prepared.RenderToPngStream(encoded, cancellationToken);
        encoded.Position = 0;
        var image = ImageThumbnailDecoder.Decode(encoded, MaximumDecodedPixels, MaximumDecodedEdge, cancellationToken);
        var fitted = ImageThumbnailFitter.Fit(image, cellPixels, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        cache?.TryStore(key, fitted, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        return fitted;
    }

    /// <summary>Inspects original WAVE headers or bounded MIDI events without synthesis, playback or artwork generation.</summary>
    /// <param name="node">An exact attached catalog node, including an embedded WAVE's language.</param>
    /// <param name="cancellationToken">The worker request's linked source and realization cancellation.</param>
    /// <returns>Audio metadata with an unknown duration for unsupported ordinary WAVE encodings, or null for other kinds.</returns>
    /// <exception cref="NotSupportedException">Buffered MIDI or resource input exceeds its byte budget.</exception>
    public MediaFileMetadata? InspectAudio(ScanNode node, CancellationToken cancellationToken)
    {
        _ = Identity(node, cancellationToken);
        if (node.Kind == NodeKind.LooseMid)
        {
            using var input = OpenBounded(node, MaximumMidiBytes, cancellationToken);
            var bytes = SourceFileRead.ReadToEndBytes(input, MaximumMidiBytes, cancellationToken);
            using var captured = new BorrowedMemoryReadStream(bytes);
            using var cursor = new BorrowedReadOnlyRangeStream(captured, 0, bytes.Length, cancellationToken);
            var duration = new MidiFile(cursor).Length;
            cancellationToken.ThrowIfCancellationRequested();
            return new MediaFileMetadata(duration, 1, 0);
        }
        if (node.Kind == NodeKind.LooseWav)
        {
            using var input = node.OpenLooseRead(cancellationToken);
            return InspectWave(input, cancellationToken);
        }
        if (node.Kind != NodeKind.EmbeddedWav) return null;
        using var source = OpenBoundedResource(node, MaximumEncodedBytes, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        using var wave = EmbeddedWaveConverter.OpenRead(node, cancellationToken);
        if (wave.Length > MaximumEncodedBytes)
            throw new NotSupportedException("The embedded audio exceeds the gallery input byte budget.");
        return InspectWave(wave, cancellationToken);
    }

    /// <summary>Draws a WAVE occurrence's waveform for its tile, as the designs draw sounds in a gallery.</summary>
    /// <param name="node">An exact attached catalog node, including an embedded WAVE's language.</param>
    /// <param name="cellPixels">The tile's cell width in device pixels; the picture is two fifths as high.</param>
    /// <param name="cancellationToken">The worker request's linked source and realization cancellation.</param>
    /// <returns>The picture, or null for other kinds and for encodings the shared reader does not decode.</returns>
    /// <exception cref="NotSupportedException">Resource input exceeds its byte budget.</exception>
    public DecodedImage? ProduceWaveform(ScanNode node, int cellPixels, CancellationToken cancellationToken)
    {
        _ = Identity(node, cancellationToken);
        ArgumentOutOfRangeException.ThrowIfLessThan(cellPixels, 1);
        var width = Math.Min(cellPixels, MaximumCellPixels);
        var height = Math.Max(1, width * 2 / 5);
        if (node.Kind == NodeKind.LooseWav)
        {
            using var input = node.OpenLooseRead(cancellationToken);
            return DrawWave(input, width, height, cancellationToken);
        }
        if (node.Kind != NodeKind.EmbeddedWav)
        {
            return null;
        }
        using var source = OpenBoundedResource(node, MaximumEncodedBytes, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        using var wave = EmbeddedWaveConverter.OpenRead(node, cancellationToken);
        if (wave.Length > MaximumEncodedBytes)
        {
            throw new NotSupportedException("The embedded audio exceeds the gallery input byte budget.");
        }
        return DrawWave(wave, width, height, cancellationToken);
    }

    /// <summary>Reads a borrowed WAVE stream through the shared decoder on a worker and draws its peaks.</summary>
    /// <param name="input">A borrowed, exclusive seekable stream at its RIFF header; it stays open.</param>
    /// <param name="width">The picture's width in device pixels.</param>
    /// <param name="height">The picture's height in device pixels.</param>
    /// <param name="token">Cancels decoding.</param>
    /// <returns>The picture, or null for an encoding the shared reader does not decode.</returns>
    private static DecodedImage? DrawWave(Stream input, int width, int height, CancellationToken token)
    {
        try
        {
            return AudioWaveformPicture.DrawAsync(next => PcmWaveReader.OpenAsync(input, leaveOpen: true, next), width, height, token)
                .AsTask().GetAwaiter().GetResult();
        }
        catch (NotSupportedException)
        {
            return null;
        }
    }

    /// <summary>Adapts the shared asynchronous header reader on a worker, retaining unknown codec durations explicitly.</summary>
    /// <param name="input">A borrowed, exclusive seekable stream at its RIFF header.</param>
    /// <param name="token">Cancellation checked during common header inspection and before returning metadata.</param>
    /// <returns>One audio track and a validated PCM duration, or an unknown duration for another ordinary encoding.</returns>
    private static MediaFileMetadata InspectWave(Stream input, CancellationToken token)
    {
        TimeSpan? duration;
        try { duration = PcmWaveReader.ReadAsync(input, token).AsTask().GetAwaiter().GetResult().Duration; }
        catch (NotSupportedException)
        {
            // Unsupported sample representation still requires complete ordinary-WAVE framing.
            _ = WaveContainerReader.ReadAsync(input, input.Length, token).GetAwaiter().GetResult();
            duration = null;
        }
        token.ThrowIfCancellationRequested();
        return new MediaFileMetadata(duration, 1, 0);
    }

    /// <summary>Rejects foreign node objects before any payload or cache access.</summary>
    /// <param name="node">The exact requested source occurrence.</param>
    /// <param name="token">The request cancellation checked before admission.</param>
    /// <returns>The original opaque catalog identity.</returns>
    private string Identity(ScanNode node, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        ArgumentNullException.ThrowIfNull(node);
        return _identities.TryGetValue(node, out var identity) ? identity
            : throw new ArgumentException("The node is not an occurrence in this thumbnail source.", nameof(node));
    }

    /// <summary>Selects existing resource preparation, preserving language, palette and first-frame policy.</summary>
    /// <param name="kind">The original scanner's image kind.</param>
    /// <returns>The original preparer, or null when no resource renderer applies.</returns>
    private static Func<ScanNode, CancellationToken, PreparedResourceImage>? Preparation(NodeKind kind) => kind switch
    {
        NodeKind.BitmapDescriptor => BitmapResourceConverter.PrepareImage,
        NodeKind.RawBitmap => RawBitmapConverter.PrepareImage,
        NodeKind.StandardBitmap => StandardBitmapConverter.PrepareImage,
        NodeKind.Cursor => CursorConverter.PrepareImage,
        NodeKind.Icon => IconConverter.PrepareImage,
        _ => null
    };

    /// <summary>Checks the captured module extent without reopening it, retaining the physical-file gate for legacy nodes.</summary>
    /// <param name="node">The original embedded occurrence and optional borrowed source inputs.</param>
    /// <param name="maximumBytes">The unchanged inclusive primary-module byte ceiling.</param>
    /// <param name="cancellationToken">Cancellation checked before accessing retained metadata.</param>
    /// <returns>A legacy file handle, or null when the caller's retained source lease owns the captured module.</returns>
    private static Stream? OpenBoundedResource(ScanNode node, int maximumBytes, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (node.ResourceInputs is not { } inputs) return OpenBounded(node, maximumBytes, cancellationToken);
        if (inputs.GetLength(node.FilePath) > maximumBytes)
            throw new NotSupportedException("The encoded source exceeds the gallery input byte budget.");
        return null;
    }

    /// <summary>Admits one original loose cursor and its length without reopening retained paths or copying payloads.</summary>
    /// <param name="node">The original source occurrence, using legacy path admission only when unattached.</param>
    /// <param name="maximumBytes">The inclusive encoded primary-input ceiling.</param>
    /// <param name="cancellationToken">Cancels cursor admission before the same cursor supplies the payload.</param>
    /// <returns>A caller-owned cursor; the caller retains any session-owned source lease.</returns>
    private static Stream OpenBounded(ScanNode node, int maximumBytes, CancellationToken cancellationToken)
    {
        var input = node.OpenLooseRead(cancellationToken);
        try
        {
            if (input.Length > maximumBytes)
                throw new NotSupportedException("The encoded source exceeds the gallery input byte budget.");
            return input;
        }
        catch { input.Dispose(); throw; }
    }

    /// <summary>Reuses loose-image cache entries without retaining encoded bytes, then snapshots only a cache miss.</summary>
    /// <param name="input">Borrowed exclusive seekable input at its image start; left open and consumed through EOF.</param>
    /// <param name="identity">The admitted original catalog occurrence.</param>
    /// <param name="cellPixels">The admitted positive output extent.</param>
    /// <param name="token">Cancels hashing, capture, decoding and cache publication.</param>
    /// <returns>Owned fitted pixels keyed by the exact captured bytes, including a change between lookup and capture.</returns>
    /// <exception cref="NotSupportedException">Encoded input or decoded dimensions exceed the unchanged gallery limits.</exception>
    /// <exception cref="IOException">Reading, rewinding or snapshot storage fails, or the original declared extent changes while hashing.</exception>
    /// <remarks>
    /// Cache hits hash through one pooled 64 KiB buffer without rewinding or temporary storage. A miss makes one
    /// delete-on-close snapshot bounded by the encoded-input ceiling. Its own digest supplies the decode key;
    /// if the source changed after lookup, that new key is checked before decoding. Snapshot and source lifetimes
    /// remain within the caller's thumbnail request and existing source lease. Decoded pixel allocations remain.
    /// </remarks>
    internal DecodedImage ProduceLooseImage(Stream input, string identity, int cellPixels, CancellationToken token)
    {
        var start = input.Position;
        var digest = HashEncoded(input, token);
        var key = CreateKey(identity, NodeKind.LooseBmp, cellPixels, digest, token);
        var cache = _cache.TryOpen(token);
        var cached = cache?.TryRead(key, token);
        if (cached is not null)
        {
            token.ThrowIfCancellationRequested();
            return cached;
        }

        input.Position = start;
        using var snapshot = SeekableInputSnapshot.Create(input, MaximumEncodedBytes, token);
        var capturedDigest = Convert.FromHexString(snapshot.Sha256);
        if (!digest.AsSpan().SequenceEqual(capturedDigest))
        {
            key = CreateKey(identity, NodeKind.LooseBmp, cellPixels, capturedDigest, token);
            cached = cache?.TryRead(key, token);
            if (cached is not null)
            {
                token.ThrowIfCancellationRequested();
                return cached;
            }
        }
        var image = ImageThumbnailDecoder.Decode(snapshot.Stream, MaximumDecodedPixels, MaximumDecodedEdge, token);
        var fitted = ImageThumbnailFitter.Fit(image, cellPixels, token);
        token.ThrowIfCancellationRequested();
        cache?.TryStore(key, fitted, token);
        token.ThrowIfCancellationRequested();
        return fitted;
    }

    /// <summary>Hashes one complete remaining input with bounded scratch memory and exact seekable-extent checks.</summary>
    /// <param name="input">Borrowed input consumed to EOF without closing, rewinding or retaining encoded payloads.</param>
    /// <param name="token">Cancellation checked around bounded reads and before digest publication.</param>
    /// <returns>The SHA-256 content digest, compatible with the preceding contiguous-input recipe.</returns>
    private static byte[] HashEncoded(Stream input, CancellationToken token)
    {
        using var hash = SHA256.Create();
        using var sink = new CryptoStream(Stream.Null, hash, CryptoStreamMode.Write, leaveOpen: true);
        SourceFileRead.CopyToEnd(input, sink, MaximumEncodedBytes, token);
        sink.FlushFinalBlock();
        token.ThrowIfCancellationRequested();
        return hash.Hash ?? throw new CryptographicException("The thumbnail content digest is unavailable.");
    }

    /// <summary>Frames exact source and occurrence identity with a digest of captured inputs and the fitting recipe.</summary>
    /// <param name="catalogId">The original catalog identity, including resource language where applicable.</param>
    /// <param name="kind">The decoder selected for the original resource.</param>
    /// <param name="cellPixels">The output fitting extent.</param>
    /// <param name="digest">The digest of prepared bytes and decoder parameters subsequently rendered on a miss.</param>
    /// <param name="token">Cancellation before key publication.</param>
    /// <returns>The shared immutable disk key; no session generation or localized display label participates.</returns>
    private ThumbnailCacheKey CreateKey(string catalogId, NodeKind kind, int cellPixels, ReadOnlySpan<byte> digest, CancellationToken token)
    {
        if ((long)IdentityEncoding.GetByteCount(_sourceId) + IdentityEncoding.GetByteCount(catalogId)
            > ThumbnailCacheKey.MaximumIdentityBytes - 1024)
            throw new NotSupportedException("The source occurrence exceeds the gallery cache-key budget.");
        using var identity = new MemoryStream();
        using (var writer = new BinaryWriter(identity, IdentityEncoding, leaveOpen: true))
        {
            writer.Write(Recipe);
            writer.Write(_sourceId);
            writer.Write(catalogId);
            writer.Write((int)kind);
            writer.Write(cellPixels);
            writer.Write(digest.Length);
            writer.Write(digest);
        }
        token.ThrowIfCancellationRequested();
        return new ThumbnailCacheKey(identity.GetBuffer().AsSpan(0, checked((int)identity.Length)));
    }

}
