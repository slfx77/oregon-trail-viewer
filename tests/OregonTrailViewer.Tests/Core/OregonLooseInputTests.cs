using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using OregonTrailViewer.Core.Playback;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Caching;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises retained loose files through actual source, preview, extraction and conversion paths.</summary>
public sealed class OregonLooseInputTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvLooseInputs-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private synthetic source and output directory.</summary>
    public OregonLooseInputTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture's files after every retained input has closed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Real scanner nodes retain original bytes after staged path replacement and deletion.</summary>
    /// <param name="kind">The loose media route under test.</param>
    /// <returns>Completion of source-backed extraction and registered conversion checks.</returns>
    [Theory]
    [InlineData(NodeKind.LooseBmp)]
    [InlineData(NodeKind.LooseWav)]
    [InlineData(NodeKind.LooseMid)]
    public async Task OriginalBytesReachEveryLooseConsumer(NodeKind kind)
    {
        var token = TestContext.Current.CancellationToken;
        using var midi = new MidiPlaybackFixture();
        var path = kind switch
        {
            NodeKind.LooseBmp => HeaderFixtures.WriteBitmap(_root, "original.bmp", 1, 1, 24),
            NodeKind.LooseWav => HeaderFixtures.WriteWave(_root, "original.wav", 8000, 1, 8, 100),
            _ => HeaderFixtures.WriteMidiWithTrack(_root, "original.mid", 96, 0, 48)
        };
        var original = await File.ReadAllBytesAsync(path, token);
        await using var source = new OregonAssetSource(path);
        var content = await source.LoadAsync(token);
        var entry = Assert.Single(content.Catalog);
        var node = Assert.IsType<ScanNode>(entry.ConvertibleNode);
        Assert.Equal(kind, node.Kind);
        Assert.Equal(original.LongLength, node.SizeBytes);
        if (OperatingSystem.IsWindows())
        {
            Assert.Throws<IOException>(() =>
            {
                using var writer = File.Open(path, FileMode.Open, FileAccess.Write, FileShare.ReadWrite);
            });
        }
        var staged = path + ".replacement";
        await File.WriteAllBytesAsync(staged, new byte[] { 1, 2, 3 }, token);
        File.Replace(staged, path, null);
        File.Delete(path);
        await using (var input = await source.OpenReadAsync(new AssetReference(source.Id, entry.Id), token))
            Assert.Equal(original, await ReadAllAsync(input, token));
        var extracted = await new OregonOperations().ExecuteAsync(new AssetExtractionRequest(entry,
            source.SourceRoot, Path.Combine(_root, "extract"), false, source), token);
        Assert.Equal(original, await File.ReadAllBytesAsync(extracted, token));
        var result = Assert.Single(await new OregonOperations().ExecuteAsync(new BatchConversionRequest([node],
            Path.Combine(_root, "convert"), new ConversionOptions(_root, Midi: new MidiRenderOptions(midi.BankPath))), token));
        Assert.True(result.Success, result.Message);
        if (kind == NodeKind.LooseBmp)
        {
            using var image = await Image.LoadAsync<Rgba32>(result.OutputPath!, token);
            Assert.Equal(new Rgba32(0, 0, 0, 255), image[0, 0]);
        }
        else
        {
            await using var prepared = kind == NodeKind.LooseWav
                ? await ScanWavePreparation.PrepareAsync(node, token)
                : await ScanMidiPreparation.PrepareAsync(node, token);
            Assert.Equal(original, await File.ReadAllBytesAsync(prepared.FilePath, token));
            Assert.NotNull(WaveHeader.TryRead(result.OutputPath!));
            if (kind == NodeKind.LooseWav)
                Assert.Equal(original, await File.ReadAllBytesAsync(result.OutputPath!, token));
            var producer = new ScanThumbnailProducer(source.Id, content.Catalog,
                new ApplicationThumbnailCache("OtvLooseTests", Path.Combine(_root, "cache")));
            Assert.True(producer.InspectAudio(node, token)!.Duration > TimeSpan.Zero);
        }
    }

    /// <summary>Two openings of the same path keep distinct original pixels and persistent cache identities.</summary>
    /// <returns>Completion after both exact source generations render.</returns>
    [Fact]
    public async Task ThumbnailReadsRetainedPixelsAfterPathReplacement()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteBitmap(_root, "pixel.bmp", 1, 1, 24);
        await using var oldSource = new OregonAssetSource(path);
        var old = await oldSource.LoadAsync(token);
        var replacement = await File.ReadAllBytesAsync(path, token);
        replacement[56] = 255;
        await File.WriteAllBytesAsync(path + ".new", replacement, token);
        File.Replace(path + ".new", path, null);
        await using var newSource = new OregonAssetSource(path);
        var current = await newSource.LoadAsync(token);
        File.Delete(path);
        var cache = new ApplicationThumbnailCache("OtvLooseTests", Path.Combine(_root, "cache"));
        var oldImage = new ScanThumbnailProducer(oldSource.Id, old.Catalog, cache)
            .ProduceImage(Assert.Single(old.Catalog).ConvertibleNode!, 1, token);
        var newImage = new ScanThumbnailProducer(newSource.Id, current.Catalog, cache)
            .ProduceImage(Assert.Single(current.Catalog).ConvertibleNode!, 1, token);
        Assert.Equal(new byte[] { 0, 0, 0, 255 }, oldImage!.Pixels.ToArray());
        Assert.Equal(new byte[] { 255, 0, 0, 255 }, newImage!.Pixels.ToArray());
    }

    /// <summary>Ordered input retirement waits for an admitted loose cursor and sealed inputs cannot reopen new paths.</summary>
    /// <returns>Completion after the cursor releases the retained file.</returns>
    [Fact]
    public async Task RetirementDrainsLooseCursorsAndClosesAdmission()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteBitmap(_root, "retained.bmp", 1, 1, 24);
        using var inputs = new OregonResourceInputs();
        var cursor = inputs.OpenLooseRead(path, token);
        inputs.Seal();
        Assert.Throws<InvalidOperationException>(() => inputs.OpenLooseRead(path + ".unknown", token));
        var started = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var retirement = Task.Run(() => { started.SetResult(); inputs.Dispose(); }, token);
        try
        {
            await started.Task.WaitAsync(token);
            Assert.Equal((byte)'B', cursor.ReadByte());
            Assert.False(retirement.IsCompleted);
        }
        finally { await cursor.DisposeAsync(); }
        await retirement.WaitAsync(token);
        Assert.Throws<ObjectDisposedException>(() => inputs.OpenLooseRead(path, token));
        using var writable = File.Open(path, FileMode.Open, FileAccess.Write, FileShare.Read);
        Assert.True(writable.CanWrite);
    }

    /// <summary>Reads a tiny fixture through its actual admitted stream, without reopening its path.</summary>
    /// <param name="input">The caller-owned source cursor.</param>
    /// <param name="cancellationToken">The current test token.</param>
    /// <returns>The complete original fixture bytes.</returns>
    private static async Task<byte[]> ReadAllAsync(Stream input, CancellationToken cancellationToken)
    {
        var bytes = new byte[checked((int)input.Length)];
        await input.ReadExactlyAsync(bytes, cancellationToken);
        return bytes;
    }
}
