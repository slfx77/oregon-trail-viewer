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
/// Original resource renderers may resolve sibling palettes and allocate before the post-render admission check;
/// they remain synchronous. Disk identities hash their actual encoded output, so a cache hit still renders resources.
/// </remarks>
public sealed class ScanThumbnailProducer
{
    internal const int MaximumEncodedBytes = 64 * 1024 * 1024;
    internal const int MaximumMidiBytes = 8 * 1024 * 1024;
    internal const int MaximumDecodedPixels = 16 * 1024 * 1024;
    internal const int MaximumDecodedEdge = 16_384;
    internal const int MaximumCellPixels = 1024;
    private const string Recipe = "otv-original-png-rgba8-shared-fit-v1";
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
        var render = Renderer(node.Kind);
        if (render is null && node.Kind != NodeKind.LooseBmp) return null;
        if (node.BitmapWidth is { } width && node.BitmapHeight is { } height &&
            !ImageThumbnailDecoder.FitsDimensions(width, height, MaximumDecodedPixels, MaximumDecodedEdge))
            throw new NotSupportedException("The original image dimensions exceed the gallery pixel budget.");

        using var source = OpenBounded(node.FilePath, MaximumEncodedBytes);
        using var encoded = new ScanThumbnailRenderStream(cancellationToken);
        if (render is null)
            SourceFileRead.CopyToEnd(source, encoded, MaximumEncodedBytes, cancellationToken);
        else
        {
            cancellationToken.ThrowIfCancellationRequested();
            render(node, encoded);
            cancellationToken.ThrowIfCancellationRequested();
        }
        encoded.Position = 0;
        var key = CreateKey(identity, cellPixels,
            encoded.GetBuffer().AsSpan(0, checked((int)encoded.Length)), cancellationToken);
        var cache = _cache.TryOpen(cancellationToken);
        var cached = cache?.TryRead(key, cancellationToken);
        if (cached is not null)
        {
            cancellationToken.ThrowIfCancellationRequested();
            return cached;
        }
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
            using var input = OpenBounded(node.FilePath, MaximumMidiBytes);
            var bytes = SourceFileRead.ReadToEndBytes(input, MaximumMidiBytes, cancellationToken);
            using var captured = new BorrowedMemoryReadStream(bytes);
            using var cursor = new BorrowedReadOnlyRangeStream(captured, 0, bytes.Length, cancellationToken);
            var duration = new MidiFile(cursor).Length;
            cancellationToken.ThrowIfCancellationRequested();
            return new MediaFileMetadata(duration, 1, 0);
        }
        if (node.Kind == NodeKind.LooseWav)
        {
            using var input = File.OpenRead(node.FilePath);
            return InspectWave(input, cancellationToken);
        }
        if (node.Kind != NodeKind.EmbeddedWav) return null;
        using var source = OpenBounded(node.FilePath, MaximumEncodedBytes);
        cancellationToken.ThrowIfCancellationRequested();
        var payload = EmbeddedWaveConverter.LoadBytes(node);
        cancellationToken.ThrowIfCancellationRequested();
        if (payload.Length > MaximumEncodedBytes)
            throw new NotSupportedException("The embedded audio exceeds the gallery input byte budget.");
        using var wave = new BorrowedMemoryReadStream(payload);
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

    /// <summary>Selects only the existing resource-rendering entrypoints, preserving language, palette and frame policy.</summary>
    /// <param name="kind">The original scanner's image kind.</param>
    /// <returns>The current original renderer, or null when no resource renderer applies.</returns>
    private static Action<ScanNode, Stream>? Renderer(NodeKind kind) => kind switch
    {
        NodeKind.BitmapDescriptor => BitmapResourceConverter.RenderToPngStream,
        NodeKind.RawBitmap => RawBitmapConverter.RenderToPngStream,
        NodeKind.StandardBitmap => StandardBitmapConverter.RenderToPngStream,
        NodeKind.Cursor => CursorConverter.RenderToPngStream,
        NodeKind.Icon => IconConverter.RenderToPngStream,
        _ => null
    };

    /// <summary>Admits the primary physical extent and holds a read handle during the existing path-based renderer.</summary>
    /// <param name="path">The original source path; no copy or temporary export is created.</param>
    /// <param name="maximumBytes">The inclusive encoded primary-input ceiling.</param>
    /// <returns>An owned read handle; Windows sharing prevents primary replacement while it is retained.</returns>
    private static FileStream OpenBounded(string path, int maximumBytes)
    {
        var input = File.OpenRead(path);
        try
        {
            if (input.Length > maximumBytes)
                throw new NotSupportedException("The encoded source exceeds the gallery input byte budget.");
            return input;
        }
        catch { input.Dispose(); throw; }
    }

    /// <summary>Frames exact source and occurrence identity with a digest of resolved artwork and the fitting recipe.</summary>
    /// <param name="catalogId">The original catalog identity, including resource language where applicable.</param>
    /// <param name="cellPixels">The output fitting extent.</param>
    /// <param name="encoded">The same owned encoded bytes subsequently decoded on a miss.</param>
    /// <param name="token">Cancellation between bounded hashing segments and before publication.</param>
    /// <returns>The shared immutable disk key; no session generation or localized display label participates.</returns>
    private ThumbnailCacheKey CreateKey(string catalogId, int cellPixels, ReadOnlySpan<byte> encoded, CancellationToken token)
    {
        if ((long)IdentityEncoding.GetByteCount(_sourceId) + IdentityEncoding.GetByteCount(catalogId)
            > ThumbnailCacheKey.MaximumIdentityBytes - 1024)
            throw new NotSupportedException("The source occurrence exceeds the gallery cache-key budget.");
        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        for (var offset = 0; offset < encoded.Length; offset += 64 * 1024)
        {
            token.ThrowIfCancellationRequested();
            hash.AppendData(encoded.Slice(offset, Math.Min(64 * 1024, encoded.Length - offset)));
        }
        using var identity = new MemoryStream();
        using (var writer = new BinaryWriter(identity, IdentityEncoding, leaveOpen: true))
        {
            writer.Write(Recipe);
            writer.Write(_sourceId);
            writer.Write(catalogId);
            writer.Write(cellPixels);
            writer.Write(encoded.Length);
            writer.Write(hash.GetHashAndReset());
        }
        token.ThrowIfCancellationRequested();
        return new ThumbnailCacheKey(identity.GetBuffer().AsSpan(0, checked((int)identity.Length)));
    }

}
