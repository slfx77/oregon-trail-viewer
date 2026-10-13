using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Playback;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises exact embedded WAVE cursors and their ownership through conversion and canceled staging.</summary>
public sealed class EmbeddedWaveStreamTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvEmbeddedWaveStream-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory for small synthetic WAVE containers.</summary>
    public EmbeddedWaveStreamTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture's sources and conversion output.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Owning cursors retain distinct named PE languages after the original module is overwritten.</summary>
    [Fact]
    public async Task NamedLanguageCursorsRetainOriginalBytesAfterSourceRewrite()
    {
        var token = TestContext.Current.CancellationToken;
        var english = await ReadWaveAsync("english.wav", 20);
        var german = await ReadWaveAsync("german.wav", 40);
        var path = Path.Combine(_root, "sounds.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName("sound"), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (entry, english), (entry with { LanguageId = 0x407 }, german)
        ]), token);
        var englishNode = EmbeddedNode(path, 0x409, "sound");
        var germanNode = EmbeddedNode(path, 0x407, "sound");
        await using var englishInput = EmbeddedWaveConverter.OpenRead(englishNode, token);
        await using var germanInput = EmbeddedWaveConverter.OpenRead(germanNode, token);

        await File.WriteAllBytesAsync(path, new byte[] { 1, 2, 3 }, token);

        Assert.False(englishInput.CanWrite);
        Assert.False(germanInput.CanWrite);
        Assert.Equal(english, await ReadPayloadAsync(englishInput));
        Assert.Equal(german, await ReadPayloadAsync(germanInput));
    }

    /// <summary>NE allocation padding remains part of the original resource in streaming, export and independent staging.</summary>
    [Fact]
    public async Task NeAllocationPaddingSurvivesStreamingConversionAndStaging()
    {
        var token = TestContext.Current.CancellationToken;
        var wave = await ReadWaveAsync("unpadded.wav", 20);
        Assert.Equal(204, wave.Length);
        var expected = new byte[208];
        wave.CopyTo(expected, 0);
        var path = Path.Combine(_root, "sounds.exe");
        await File.WriteAllBytesAsync(path, NeFixtures.BuildMinimalNe(4,
            [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 7, wave)]), token);
        var node = EmbeddedNode(path);
        var output = Path.Combine(_root, "output");
        await using var input = EmbeddedWaveConverter.OpenRead(node, token);
        var result = EmbeddedWaveConverter.Convert(node, output, token);
        await using var prepared = await ScanWavePreparation.PrepareAsync(node, token);

        await File.WriteAllBytesAsync(path, new byte[] { 4, 5, 6 }, token);

        Assert.True(result.Success, result.Message);
        Assert.Equal(Path.Combine(output, "audio", "sounds.exe", "wav_0007.wav"), result.OutputPath);
        Assert.Equal(expected, await ReadPayloadAsync(input));
        Assert.Equal(expected, await File.ReadAllBytesAsync(result.OutputPath!, token));
        Assert.Equal(expected, await File.ReadAllBytesAsync(prepared.FilePath, token));
    }

    /// <summary>Caller cancellation takes precedence over opening a missing embedded source in each compatibility path.</summary>
    [Fact]
    public async Task CanceledEmbeddedCaptureDoesNotOpenTheSourceOrPublishOutput()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        var node = EmbeddedNode(Path.Combine(_root, "missing.dll"), 0x409);
        var output = Path.Combine(_root, "output");

        var streamFailure = Assert.ThrowsAny<OperationCanceledException>(() =>
            EmbeddedWaveConverter.OpenRead(node, cancellation.Token));
        var bytesFailure = Assert.ThrowsAny<OperationCanceledException>(() =>
            EmbeddedWaveConverter.LoadBytes(node, cancellation.Token));
        var conversionFailure = Assert.ThrowsAny<OperationCanceledException>(() =>
            EmbeddedWaveConverter.Convert(node, output, cancellation.Token));

        Assert.Equal(cancellation.Token, streamFailure.CancellationToken);
        Assert.Equal(cancellation.Token, bytesFailure.CancellationToken);
        Assert.Equal(cancellation.Token, conversionFailure.CancellationToken);
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>Canceled staging closes its captured input and removes completed output that was not adopted.</summary>
    /// <param name="duringRead">Whether cancellation begins at the first payload read or after the complete staged file exists.</param>
    [Theory]
    [InlineData(true)]
    [InlineData(false)]
    public async Task CanceledStagingRetiresCapturedInputAndUnadoptedOutput(bool duringRead)
    {
        var token = TestContext.Current.CancellationToken;
        var wave = await ReadWaveAsync("source.wav", 20);
        var path = Path.Combine(_root, "sounds.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(7), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(entry, wave)]), token);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var captured = EmbeddedWaveConverter.OpenRead(EmbeddedNode(path, 0x409), token);
        await using var input = new ResourceReadTestStream(captured, (_, count) =>
        {
            if (duringRead && count > 0) cancellation.Cancel();
        });
        PreparedMediaFile? staged = null;
        try
        {
            var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() => ScanWavePreparation.PrepareLooseAsync(
                input, async (source, stagingToken) =>
                {
                    staged = await PreparedMediaFile.CreateAsync(source, ".wav", source.Length,
                        cancellationToken: stagingToken);
                    await cancellation.CancelAsync();
                    return staged;
                }, cancellation.Token));

            Assert.Equal(cancellation.Token, failure.CancellationToken);
            Assert.True(input.ReadCalls > 0);
            Assert.False(input.CanRead);
            Assert.False(captured.CanRead);
            if (duringRead) Assert.Null(staged);
            else
            {
                Assert.NotNull(staged);
                Assert.False(File.Exists(staged.FilePath));
                Assert.False(Directory.Exists(Path.GetDirectoryName(staged.FilePath)));
            }
        }
        finally
        {
            if (staged is not null) await staged.DisposeAsync();
        }
    }

    /// <summary>Creates a valid small 8-bit WAVE using the existing independent header fixture.</summary>
    /// <param name="name">The private original's filename.</param>
    /// <param name="milliseconds">The requested small sample duration.</param>
    /// <returns>The complete original RIFF bytes.</returns>
    private Task<byte[]> ReadWaveAsync(string name, int milliseconds) => File.ReadAllBytesAsync(
        HeaderFixtures.WriteWave(_root, name, 8000, 1, 8, milliseconds), TestContext.Current.CancellationToken);

    /// <summary>Reads an admitted cursor's exact extent and confirms that no overlay bytes follow it.</summary>
    /// <param name="input">The still-open owning resource cursor.</param>
    /// <returns>The original resource bytes, including allocation padding.</returns>
    private static async Task<byte[]> ReadPayloadAsync(Stream input)
    {
        var token = TestContext.Current.CancellationToken;
        var bytes = new byte[checked((int)input.Length)];
        await input.ReadExactlyAsync(bytes, token);
        Assert.Equal(0, await input.ReadAsync(new byte[1], token));
        return bytes;
    }

    /// <summary>Identifies one original WAVE occurrence without a default-language lookup.</summary>
    /// <param name="path">The synthetic PE or NE module.</param>
    /// <param name="language">The exact PE language, or null for NE.</param>
    /// <param name="name">An optional named PE identity in place of numeric resource seven.</param>
    /// <returns>The original node accepted by streaming and compatibility APIs.</returns>
    private static ScanNode EmbeddedNode(string path, ushort? language = null, string? name = null) =>
        new(NodeKind.EmbeddedWav, "sound", path)
        {
            ResourceTypeId = PeResources.RtRcData, ResourceNameId = name is null ? 7 : 0,
            ResourceNameString = name, ResourceLanguageId = language
        };
}
