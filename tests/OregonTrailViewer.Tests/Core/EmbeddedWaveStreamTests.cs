using System.Buffers.Binary;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Playback;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises exact embedded WAVE cursors and their ownership through conversion and canceled staging.</summary>
public sealed class EmbeddedWaveStreamTests : IDisposable
{
    private static readonly byte[] PreviousOutput = [71, 72, 73];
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
        using var inputs = new OregonResourceInputs();
        var englishNode = EmbeddedNode(path, 0x409, "sound");
        var germanNode = EmbeddedNode(path, 0x407, "sound");
        englishNode.ResourceInputs = inputs;
        germanNode.ResourceInputs = inputs;
        await using var englishInput = EmbeddedWaveConverter.OpenRead(englishNode, token);
        await using var germanInput = EmbeddedWaveConverter.OpenRead(germanNode, token);

        await File.WriteAllBytesAsync(path, new byte[] { 1, 2, 3 }, token);

        Assert.False(englishInput.CanWrite);
        Assert.False(germanInput.CanWrite);
        Assert.Equal(english, await ReadPayloadAsync(englishInput));
        Assert.Equal(german, await ReadPayloadAsync(germanInput));
        var englishOutput = Path.Combine(_root, "english-output");
        var germanOutput = Path.Combine(_root, "german-output");
        var englishResult = EmbeddedWaveConverter.Convert(englishNode, englishOutput, token);
        var germanResult = EmbeddedWaveConverter.Convert(germanNode, germanOutput, token);
        Assert.True(englishResult.Success, englishResult.Message);
        Assert.True(germanResult.Success, germanResult.Message);
        Assert.Same(englishNode, englishResult.Source);
        Assert.Same(germanNode, germanResult.Source);
        Assert.Equal(Path.Combine(englishOutput, "audio", "sounds.dll", "wav_sound.wav"), englishResult.OutputPath);
        Assert.Equal(Path.Combine(germanOutput, "audio", "sounds.dll", "wav_sound.wav"), germanResult.OutputPath);
        Assert.Equal(english, await File.ReadAllBytesAsync(englishResult.OutputPath!, token));
        Assert.Equal(german, await File.ReadAllBytesAsync(germanResult.OutputPath!, token));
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

    /// <summary>Interrupted real resource copies preserve old output and the converter's ordinary-failure or own-token policy.</summary>
    /// <param name="cancel">Whether the second bounded read raises the original caller-token cancellation.</param>
    /// <param name="aggregate">Whether an ordinary producer failure already contains independent original causes.</param>
    /// <returns>Completion after one copied window, original resource retirement and staging cleanup are observed.</returns>
    [Theory]
    [InlineData(false, false)]
    [InlineData(false, true)]
    [InlineData(true, false)]
    public async Task InterruptedResourceCopyKeepsPriorOutputAndOriginalFailurePolicy(bool cancel, bool aggregate)
    {
        var token = TestContext.Current.CancellationToken;
        var wave = await ReadWaveAsync("long.wav", 20000);
        var path = Path.Combine(_root, "sounds.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(7), 0x409);
        await File.WriteAllBytesAsync(path, BuildLongWaveModule(entry, wave), token);
        var node = EmbeddedNode(path, 0x409);
        var captured = EmbeddedWaveConverter.OpenRead(node, token);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        Exception original = new IOException("Original resource copy failed.");
        if (cancel) original = new OperationCanceledException(cancellation.Token);
        else if (aggregate) original = new AggregateException("Original resource copy failures.",
            new IOException("First cause."), new InvalidDataException("Second cause."));
        using var input = new ResourceReadTestStream(captured, (offset, count) =>
        {
            if (offset < 65536 || count == 0) return;
            if (cancel) cancellation.Cancel();
            throw original;
        });
        var output = Path.Combine(_root, "output", "audio", "sounds.dll", "wav_0007.wav");
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        await File.WriteAllBytesAsync(output, PreviousOutput, token);

        if (cancel)
        {
            var failure = Assert.ThrowsAny<OperationCanceledException>(() => WaveAudioConverter.PublishRetained(
                node, input, output, cancellation.Token));
            Assert.Same(original, failure);
            Assert.Equal(cancellation.Token, failure.CancellationToken);
        }
        else
        {
            var result = WaveAudioConverter.PublishRetained(node, input, output, token);
            Assert.False(result.Success);
            Assert.Same(node, result.Source);
            Assert.Null(result.OutputPath);
            Assert.Equal(original.Message, result.Message);
        }

        Assert.Equal(2, input.ReadCalls);
        Assert.False(input.CanRead);
        Assert.False(captured.CanRead);
        Assert.Equal(PreviousOutput, await File.ReadAllBytesAsync(output, token));
        Assert.Equal(output, Assert.Single(Directory.GetFiles(Path.GetDirectoryName(output)!)));
    }

    /// <summary>Extends one tiny fixture's actual PE resource entry to hold the bounded two-window WAVE used here.</summary>
    /// <param name="entry">The existing single numeric resource and language identity.</param>
    /// <param name="wave">The complete small WAVE, deliberately larger than one 64 KiB copy window.</param>
    /// <returns>A complete PE with matching resource length, section extents and image size.</returns>
    private static byte[] BuildLongWaveModule(ResourceEntry entry, byte[] wave)
    {
        Assert.InRange(wave.Length, 65537, 192 * 1024);
        var module = PeFixtures.Build([(entry, wave[..44])]);
        var typeDirectory = checked((int)(BinaryPrimitives.ReadUInt32LittleEndian(
            module.AsSpan(PeFixtures.ResourceOffset + 20)) & 0x7fffffff));
        var nameDirectory = checked((int)(BinaryPrimitives.ReadUInt32LittleEndian(
            module.AsSpan(PeFixtures.ResourceOffset + typeDirectory + 20)) & 0x7fffffff));
        var dataEntry = checked(PeFixtures.ResourceOffset + (int)BinaryPrimitives.ReadUInt32LittleEndian(
            module.AsSpan(PeFixtures.ResourceOffset + nameDirectory + 20)));
        var payload = checked(PeFixtures.ResourceOffset + (int)BinaryPrimitives.ReadUInt32LittleEndian(
            module.AsSpan(dataEntry)) - PeFixtures.ResourceRva);
        Assert.InRange(payload, PeFixtures.ResourceOffset, module.Length - 44);
        var resourceSize = checked((uint)(payload + wave.Length - PeFixtures.ResourceOffset));
        var rawSize = checked((resourceSize + 511u) / 512u * 512u);
        Array.Resize(ref module, checked(PeFixtures.ResourceOffset + (int)rawSize));
        wave.CopyTo(module, payload);
        PeFixtures.U32(module, dataEntry + 4, checked((uint)wave.Length));
        const int optionalHeader = 0x98;
        const int sectionHeader = optionalHeader + 224;
        PeFixtures.U32(module, optionalHeader + 96 + 20, resourceSize);
        PeFixtures.U32(module, sectionHeader + 8, resourceSize);
        PeFixtures.U32(module, sectionHeader + 16, rawSize);
        PeFixtures.U32(module, optionalHeader + 56,
            checked(((uint)PeFixtures.ResourceRva + resourceSize + 4095u) / 4096u * 4096u));
        return module;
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
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = name is null ? 7 : 0,
            ResourceNameString = name,
            ResourceLanguageId = language
        };
}
