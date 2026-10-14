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

        using var source = prepare is null
            ? OpenBounded(node, MaximumEncodedBytes, cancellationToken)
            : OpenBoundedResource(node, MaximumEncodedBytes, cancellationToken);
        using var encoded = new ScanThumbnailRenderStream(cancellationToken);
        PreparedResourceImage? prepared = null;
        byte[] digest;
        if (prepare is null)
        {
            SourceFileRead.CopyToEnd(source!, encoded, MaximumEncodedBytes, cancellationToken);
            digest = HashEncoded(encoded.GetBuffer().AsSpan(0, checked((int)encoded.Length)), cancellationToken);
        }
        else
        {
            prepared = prepare(node, cancellationToken);
            digest = prepared.ComputeDigest(cancellationToken);
        }
        var key = CreateKey(identity, node.Kind, cellPixels, digest, cancellationToken);
        var cache = _cache.TryOpen(cancellationToken);
        var cached = cache?.TryRead(key, cancellationToken);
        if (cached is not null)
        {
            cancellationToken.ThrowIfCancellationRequested();
            return cached;
        }
        prepared?.RenderToPngStream(encoded, cancellationToken);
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

    /// <summary>Hashes captured loose-file bytes before decoding, with cancellation between bounded segments.</summary>
    /// <param name="encoded">The same owned encoded bytes subsequently decoded on a miss.</param>
    /// <param name="token">The request cancellation.</param>
    /// <returns>The SHA-256 content digest.</returns>
    private static byte[] HashEncoded(ReadOnlySpan<byte> encoded, CancellationToken token)
    {
        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        for (var offset = 0; offset < encoded.Length; offset += 64 * 1024)
        {
            token.ThrowIfCancellationRequested();
            hash.AppendData(encoded.Slice(offset, Math.Min(64 * 1024, encoded.Length - offset)));
        }
        token.ThrowIfCancellationRequested();
        return hash.GetHashAndReset();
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
