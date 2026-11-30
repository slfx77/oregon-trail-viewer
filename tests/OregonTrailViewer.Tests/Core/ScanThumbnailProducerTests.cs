using System.Buffers.Binary;
using System.Diagnostics;
using System.Text.Json;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using SixLabors.ImageSharp;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises actual Oregon renderers, exact resource variants and bounded shared cache/metadata integration.</summary>
public sealed class ScanThumbnailProducerTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvThumbnails-" + Guid.NewGuid().ToString("N"));
    private readonly ApplicationThumbnailCache _cache;

    /// <summary>Creates isolated synthetic sources while leaving optional cache storage unopened.</summary>
    public ScanThumbnailProducerTests()
    {
        Directory.CreateDirectory(_root);
        _cache = new ApplicationThumbnailCache("OregonTrailViewerTests", Path.Combine(_root, "cache"));
    }

    /// <summary>Removes only this fixture's generated sources and cache files after synchronous producers return.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>The original raw renderer resolves named resources and palettes independently for each language.</summary>
    [Fact]
    public void NamedResourceLanguagesProduceDistinctOriginalPixels()
    {
        var path = Path.Combine(_root, "languages.dll");
        File.WriteAllBytes(path, PeFixtures.Build([
            (PaletteEntry(0x409), Palette(220, 20, 30)), (PaletteEntry(0x407), Palette(30, 20, 220)),
            (RawEntry(0x409), new byte[4]), (RawEntry(0x407), new byte[4])
        ]));
        var english = RawNode(path, 0x409);
        var german = RawNode(path, 0x407);
        var producer = Producer(english, german);
        Pixel(producer.ProduceImage(english, 1, TestContext.Current.CancellationToken), 220, 20, 30);
        Pixel(producer.ProduceImage(german, 1, TestContext.Current.CancellationToken), 30, 20, 220);
        Pixel(producer.ProduceImage(english, 1, TestContext.Current.CancellationToken), 220, 20, 30);
        Assert.Equal(2, CacheFiles().Length);
        Assert.True(english.IsChecked);
        Assert.Equal((ushort)0x407, german.ResourceLanguageId);
    }

    /// <summary>A changed sibling palette invalidates the same occurrence, and a different fitting extent has a separate key.</summary>
    [Fact]
    public void ResolvedSiblingBytesAndRequestedPixelsParticipateInPersistentIdentity()
    {
        var path = Path.Combine(_root, "target.dll");
        File.WriteAllBytes(path, PeFixtures.Build([(RawEntry(0x409), new byte[4])]));
        var donor = Path.Combine(_root, "palette.dll");
        File.WriteAllBytes(donor, PeFixtures.Build([(PaletteEntry(0x409), Palette(230, 40, 50))]));
        var node = RawNode(path, 0x409);
        var producer = Producer(node);
        Pixel(producer.ProduceImage(node, 1, TestContext.Current.CancellationToken), 230, 40, 50);
        File.WriteAllBytes(donor, PeFixtures.Build([(PaletteEntry(0x409), Palette(50, 40, 230))]));
        Pixel(producer.ProduceImage(node, 1, TestContext.Current.CancellationToken), 50, 40, 230);
        var enlarged = Assert.IsType<DecodedImage>(producer.ProduceImage(node, 2, TestContext.Current.CancellationToken));
        Assert.Equal((2, 2), (enlarged.Width, enlarged.Height));
        Pixel(enlarged, 50, 40, 230);
        Assert.Equal(3, CacheFiles().Length);
        Assert.Equal(512L * 1024 * 1024, _cache.TryOpen()!.MaximumBytes);
    }

    /// <summary>Identical bytes in different original source or catalog occurrences cannot share an incomplete disk key.</summary>
    [Fact]
    public void SourceAndCatalogOccurrencesRemainDistinctAndForeignNodesAreRejected()
    {
        var path = HeaderFixtures.WriteBitmap(_root, "image.bmp", 1, 1, 24);
        var node = new ScanNode(NodeKind.LooseBmp, "image", path);
        var first = new ScanThumbnailProducer("source-one", [Entry(node, "entry-one")], _cache);
        var second = new ScanThumbnailProducer("source-two", [Entry(node, "entry-one")], _cache);
        var third = new ScanThumbnailProducer("source-one", [Entry(node, "entry-two")], _cache);
        Assert.NotNull(first.ProduceImage(node, 1, TestContext.Current.CancellationToken));
        Assert.NotNull(second.ProduceImage(node, 1, TestContext.Current.CancellationToken));
        Assert.NotNull(third.ProduceImage(node, 1, TestContext.Current.CancellationToken));
        Assert.Equal(3, CacheFiles().Length);
        var replacement = new ScanNode(NodeKind.LooseBmp, "image", path);
        Assert.Throws<ArgumentException>(() => first.ProduceImage(replacement, 1, TestContext.Current.CancellationToken));
        Assert.Throws<ArgumentException>(() => first.InspectAudio(replacement, TestContext.Current.CancellationToken));
    }

    /// <summary>Known source, dimension and cell limits decline before decoding or optional cache creation.</summary>
    [Fact]
    public void OversizedRequestsAreDeclinedBeforeCacheArtifacts()
    {
        var path = Path.Combine(_root, "oversized.bmp");
        using (var source = File.Create(path)) source.SetLength(ScanThumbnailProducer.MaximumEncodedBytes + 1L);
        var largeFile = new ScanNode(NodeKind.LooseBmp, "oversized", path);
        var dimensions = new ScanNode(NodeKind.RawBitmap, "dimensions", Path.Combine(_root, "not-read.dll"))
        {
            BitmapWidth = ScanThumbnailProducer.MaximumDecodedEdge + 1,
            BitmapHeight = 1
        };
        var producer = Producer(largeFile, dimensions);
        Assert.Throws<NotSupportedException>(() => producer.ProduceImage(largeFile, 64, TestContext.Current.CancellationToken));
        Assert.Throws<NotSupportedException>(() => producer.ProduceImage(dimensions, 64, TestContext.Current.CancellationToken));
        Assert.Throws<NotSupportedException>(() => producer.ProduceImage(largeFile,
            ScanThumbnailProducer.MaximumCellPixels + 1, TestContext.Current.CancellationToken));
        var midi = new ScanNode(NodeKind.LooseMid, "oversized midi", path);
        Assert.Throws<NotSupportedException>(() => Producer(midi).InspectAudio(midi, TestContext.Current.CancellationToken));
        Assert.False(Directory.Exists(Path.Combine(_root, "cache")));
    }

    /// <summary>The raw PNG writer's asynchronous writes cannot bypass the thumbnail encoded-output admission.</summary>
    [Fact]
    public async Task AsyncRenderedWritesRetainEncodedOutputLimitBeforeAllocation()
    {
        using var stream = new ScanThumbnailRenderStream(TestContext.Current.CancellationToken);
        stream.Position = ScanThumbnailProducer.MaximumEncodedBytes;
        await Assert.ThrowsAsync<NotSupportedException>(async () =>
            await stream.WriteAsync(new byte[] { 1 }, TestContext.Current.CancellationToken));
        Assert.Equal(0, stream.Length);
        Assert.Equal(0, stream.Capacity);
        Assert.True(stream.CanWrite);
    }

    /// <summary>A canceled request performs no cache initialization or artifact publication.</summary>
    [Fact]
    public void CancellationLeavesNoCacheArtifacts()
    {
        var path = HeaderFixtures.WriteBitmap(_root, "cancel.bmp", 1, 1, 24);
        var node = new ScanNode(NodeKind.LooseBmp, "cancel", path);
        var producer = Producer(node);
        using var cancellation = new CancellationTokenSource();
        cancellation.Cancel();
        Assert.Throws<OperationCanceledException>(() => producer.ProduceImage(node, 64, cancellation.Token));
        Assert.Throws<OperationCanceledException>(() => producer.InspectAudio(node, cancellation.Token));
        Assert.False(Directory.Exists(Path.Combine(_root, "cache")));
    }

    /// <summary>Measures bounded cold and warm resource requests while checking identical fitted pixels and persistent reuse.</summary>
    [Fact]
    public void WarmResourceRequestsReuseFittedPixels()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "large-image.dll");
        File.WriteAllBytes(path, NeFixtures.BuildMinimalNe(4, [
            new(PeResources.PaletteType, PeResources.DefaultPaletteId, Palette(190, 60, 30)),
            new(PeResources.RtRcData, 7, new byte[1024 * 768])
        ]));
        var node = new ScanNode(NodeKind.RawBitmap, "large image", path)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 7,
            BitmapWidth = 1024,
            BitmapHeight = 768
        };
        long coldTicks = 0, warmTicks = 0, coldBytes = 0, warmBytes = 0;
        const int MeasuredRequests = 5;
        for (var iteration = 0; iteration <= MeasuredRequests; iteration++)
        {
            var producer = new ScanThumbnailProducer("measured-source", [Entry(node, $"image-{iteration}")], _cache);
            var allocated = GC.GetAllocatedBytesForCurrentThread();
            var started = Stopwatch.GetTimestamp();
            var cold = Assert.IsType<DecodedImage>(producer.ProduceImage(node, 128, token));
            var elapsed = Stopwatch.GetTimestamp() - started;
            var bytes = GC.GetAllocatedBytesForCurrentThread() - allocated;
            if (iteration > 0) { coldTicks += elapsed; coldBytes += bytes; }

            // A fresh producer demonstrates persistent disk reuse rather than an object-local image cache.
            producer = new ScanThumbnailProducer("measured-source", [Entry(node, $"image-{iteration}")], _cache);
            allocated = GC.GetAllocatedBytesForCurrentThread();
            started = Stopwatch.GetTimestamp();
            var warm = Assert.IsType<DecodedImage>(producer.ProduceImage(node, 128, token));
            elapsed = Stopwatch.GetTimestamp() - started;
            bytes = GC.GetAllocatedBytesForCurrentThread() - allocated;
            if (iteration > 0) { warmTicks += elapsed; warmBytes += bytes; }
            Assert.Equal((cold.Width, cold.Height), (warm.Width, warm.Height));
            Assert.Equal(cold.Pixels.ToArray(), warm.Pixels.ToArray());
            Pixel(warm, 190, 60, 30);
        }
        Assert.Equal(MeasuredRequests + 1, CacheFiles().Length);
        TestContext.Current.TestOutputHelper!.WriteLine(JsonSerializer.Serialize(new
        {
            measuredRequests = MeasuredRequests,
            width = 1024,
            height = 768,
            cellPixels = 128,
            coldMilliseconds = coldTicks * 1000.0 / Stopwatch.Frequency,
            warmMilliseconds = warmTicks * 1000.0 / Stopwatch.Frequency,
            coldCurrentThreadAllocatedBytes = coldBytes,
            warmCurrentThreadAllocatedBytes = warmBytes
        }));
    }

    /// <summary>Loose and exact-language embedded PCM plus MIDI expose duration without artwork, synthesis or a cache.</summary>
    [Fact]
    public void AudioMetadataPreservesLanguageAndDoesNotGenerateArtwork()
    {
        var shortWave = HeaderFixtures.WriteWave(_root, "short.wav", 8000, 1, 8, 100);
        var longWave = HeaderFixtures.WriteWave(_root, "long.wav", 8000, 1, 8, 300);
        var midiPath = HeaderFixtures.WriteMidiWithTrack(_root, "music.mid", 96, 0, 96);
        var path = Path.Combine(_root, "sounds.dll");
        var englishEntry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(7), 0x409);
        File.WriteAllBytes(path, PeFixtures.Build([
            (englishEntry, File.ReadAllBytes(shortWave)),
            (englishEntry with { LanguageId = 0x407 }, File.ReadAllBytes(longWave))
        ]));
        var english = WaveNode(path, 0x409);
        var german = WaveNode(path, 0x407);
        var loose = new ScanNode(NodeKind.LooseWav, "short.wav", shortWave);
        var midi = new ScanNode(NodeKind.LooseMid, "music.mid", midiPath);
        var producer = Producer(english, german, loose, midi);
        Assert.Equal(TimeSpan.FromMilliseconds(100), producer.InspectAudio(english, TestContext.Current.CancellationToken)!.Duration);
        Assert.Equal(TimeSpan.FromMilliseconds(300), producer.InspectAudio(german, TestContext.Current.CancellationToken)!.Duration);
        Assert.Equal(TimeSpan.FromMilliseconds(100), producer.InspectAudio(loose, TestContext.Current.CancellationToken)!.Duration);
        Assert.Equal(TimeSpan.FromMilliseconds(500), producer.InspectAudio(midi, TestContext.Current.CancellationToken)!.Duration);
        Assert.All(new[] { english, german, loose, midi }, node =>
        {
            Assert.Null(producer.ProduceImage(node, 64, TestContext.Current.CancellationToken));
            var metadata = producer.InspectAudio(node, TestContext.Current.CancellationToken)!;
            Assert.Equal(1, metadata.AudioTrackCount);
            Assert.Equal(0, metadata.VideoTrackCount);
        });
        Assert.False(Directory.Exists(Path.Combine(_root, "cache")));
    }

    /// <summary>Unsupported ordinary WAVE representation remains unknown; malformed framing and image bytes still fail.</summary>
    [Fact]
    public void UnsupportedDurationIsUnknownAndMalformedPayloadsPropagate()
    {
        var path = HeaderFixtures.WriteWave(_root, "compressed.wav", 8000, 1, 8, 100);
        var bytes = File.ReadAllBytes(path);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(20), 2);
        File.WriteAllBytes(path, bytes);
        var audio = new ScanNode(NodeKind.LooseWav, "compressed", path);
        var text = new ScanNode(NodeKind.RcDataText, "text", path);
        var producer = Producer(audio, text);
        Assert.Null(producer.InspectAudio(audio, TestContext.Current.CancellationToken)!.Duration);
        Assert.Null(producer.InspectAudio(text, TestContext.Current.CancellationToken));
        Assert.Null(producer.ProduceImage(text, 64, TestContext.Current.CancellationToken));
        File.WriteAllBytes(path, bytes[..20]);
        Assert.Throws<InvalidDataException>(() => producer.InspectAudio(audio, TestContext.Current.CancellationToken));
        var image = new ScanNode(NodeKind.LooseBmp, "malformed", path);
        Assert.Throws<InvalidDataException>(() => Producer(image).ProduceImage(image, 64, TestContext.Current.CancellationToken));
        Assert.Empty(CacheFiles());
    }

    /// <summary>Attaches exact original fixtures under distinct resource-language or loose-file catalog IDs.</summary>
    /// <param name="nodes">The original node references admitted by this producer.</param>
    /// <returns>A producer using only this fixture's application cache.</returns>
    private ScanThumbnailProducer Producer(params ScanNode[] nodes) => new("test-source",
        nodes.Select((node, index) => Entry(node, $"entry-{index}-{node.ResourceLanguageId:X4}")).ToArray(), _cache);

    /// <summary>Constructs a catalog occurrence without replacing its original converter node or resource metadata.</summary>
    private static AssetCatalogEntry Entry(ScanNode node, string id) =>
        new(id, node.DisplayName, node.Kind.ToString(), node.SizeBytes, node.ResourceIdentity, node.FilePath, node);

    /// <summary>Returns only committed shared thumbnail artifacts, excluding configuration, leases and temporary files.</summary>
    private string[] CacheFiles() => Directory.Exists(Path.Combine(_root, "cache"))
        ? Directory.GetFiles(Path.Combine(_root, "cache"), "*.thumb", SearchOption.AllDirectories) : [];

    /// <summary>Builds a named raw bitmap fixture that uses the original preferred-language palette resolution.</summary>
    private static ScanNode RawNode(string path, ushort language) => new(NodeKind.RawBitmap, "same name", path)
    {
        ResourceTypeId = PeResources.RtRcData,
        ResourceNameId = 0,
        ResourceNameString = "tile",
        ResourceLanguageId = language,
        BitmapWidth = 1,
        BitmapHeight = 1,
        IsChecked = true
    };

    /// <summary>Builds one exact embedded-audio occurrence without conflating its language variant.</summary>
    private static ScanNode WaveNode(string path, ushort language) => new(NodeKind.EmbeddedWav, "same name", path)
    {
        ResourceTypeId = PeResources.RtRcData,
        ResourceNameId = 7,
        ResourceLanguageId = language
    };

    /// <summary>Identifies the named raw payload selected by the raw converter.</summary>
    private static ResourceEntry RawEntry(ushort language) =>
        new(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName("tile"), language);

    /// <summary>Identifies the preferred palette in each original language view.</summary>
    private static ResourceEntry PaletteEntry(ushort language) =>
        new(ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), language);

    /// <summary>Creates a one-entry original palette with independently selected RGB channels.</summary>
    private static byte[] Palette(byte red, byte green, byte blue)
    {
        var bytes = new byte[0x1c];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x16), 1);
        bytes[0x18] = red;
        bytes[0x19] = green;
        bytes[0x1a] = blue;
        return bytes;
    }

    /// <summary>Checks actual straight-alpha decoded pixels rather than converter success flags alone.</summary>
    private static void Pixel(DecodedImage? image, byte red, byte green, byte blue)
    {
        Assert.NotNull(image);
        Assert.Equal(new byte[] { red, green, blue, 255 }, image.Pixels.Span[..4].ToArray());
    }
}
