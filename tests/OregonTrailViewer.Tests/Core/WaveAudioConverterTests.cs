using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class WaveAudioConverterTests : IDisposable
{
    private static readonly byte[] PreviousOutput = [91, 92, 93];
    private readonly string _dir;
    private readonly string _outDir;

    public WaveAudioConverterTests()
    {
        _dir = Path.Combine(Path.GetTempPath(), "OtvWaveConvert_" + Guid.NewGuid().ToString("N"));
        _outDir = Path.Combine(_dir, "out");
        Directory.CreateDirectory(_dir);
    }

    public void Dispose()
    {
        if (Directory.Exists(_dir)) Directory.Delete(_dir, true);
    }

    [Fact]
    public void Convert_CopiesMFileToWaveOutputWithSourceExtension()
    {
        var source = HeaderFixtures.WriteWave(_dir, "LAND1.M", 22050, 1, 8, 500);
        var node = new ScanNode(NodeKind.LooseWav, "LAND1.M", source);

        var result = WaveAudioConverter.Convert(node, _outDir, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.m.wav"), result.OutputPath);
        Assert.True(File.Exists(result.OutputPath));

        var header = WaveHeader.TryRead(result.OutputPath);
        Assert.NotNull(header);
        Assert.Equal(22050, header.Value.SampleRate);
        Assert.Equal(1, header.Value.Channels);
        Assert.Equal(8, header.Value.BitsPerSample);
    }

    [Fact]
    public void Convert_DoesNotCollideMAndSFilesWithSameBaseName()
    {
        var mono = HeaderFixtures.WriteWave(_dir, "LAND1.M", 22050, 1, 8, 250);
        var stereo = HeaderFixtures.WriteWave(_dir, "LAND1.S", 22050, 2, 8, 250);

        var monoResult = WaveAudioConverter.Convert(new ScanNode(NodeKind.LooseWav, "LAND1.M", mono), _outDir, TestContext.Current.CancellationToken);
        var stereoResult = WaveAudioConverter.Convert(new ScanNode(NodeKind.LooseWav, "LAND1.S", stereo), _outDir, TestContext.Current.CancellationToken);

        Assert.True(monoResult.Success, monoResult.Message);
        Assert.True(stereoResult.Success, stereoResult.Message);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.m.wav"), monoResult.OutputPath);
        Assert.Equal(Path.Combine(_outDir, "audio", "wave", "LAND1.s.wav"), stereoResult.OutputPath);

        var stereoHeader = WaveHeader.TryRead(stereoResult.OutputPath!);
        Assert.NotNull(stereoHeader);
        Assert.Equal(2, stereoHeader.Value.Channels);
    }

    [Fact]
    public void Convert_RejectsInvalidWaveHeader()
    {
        var source = Path.Combine(_dir, "NOTAUDIO.M");
        File.WriteAllText(source, "not riff");
        var node = new ScanNode(NodeKind.LooseWav, "NOTAUDIO.M", source);

        var result = WaveAudioConverter.Convert(node, _outDir, TestContext.Current.CancellationToken);

        Assert.False(result.Success);
        Assert.Null(result.OutputPath);
    }

    /// <summary>Retained M and S conversions use their admitted bytes and preserve the original extension-qualified names.</summary>
    /// <param name="extension">The game's loose WAVE extension.</param>
    /// <param name="channels">The original channel count.</param>
    /// <param name="expectedName">The established collision-free WAVE output name.</param>
    /// <returns>Completion after the actual public retained-copy route publishes exact original bytes.</returns>
    [Theory]
    [InlineData("M", 1, "LAND1.m.wav")]
    [InlineData("S", 2, "LAND1.s.wav")]
    public async Task RetainedConversionPreservesOriginalBytesAndExtensionName(string extension, int channels,
        string expectedName)
    {
        var token = TestContext.Current.CancellationToken;
        var source = HeaderFixtures.WriteWave(_dir, "LAND1." + extension, 8000, channels, 8, 20);
        var original = await File.ReadAllBytesAsync(source, token);
        using var inputs = new OregonResourceInputs();
        using (var admitted = inputs.OpenLooseRead(source, token)) Assert.Equal(original.Length, admitted.Length);
        inputs.Seal();
        await File.WriteAllBytesAsync(source + ".new", PreviousOutput, token);
        File.Replace(source + ".new", source, null);
        File.Delete(source);
        var node = new ScanNode(NodeKind.LooseWav, "LAND1." + extension, source) { ResourceInputs = inputs };
        var expectedPath = Path.Combine(_outDir, "audio", "wave", expectedName);
        Directory.CreateDirectory(Path.GetDirectoryName(expectedPath)!);
        await File.WriteAllBytesAsync(expectedPath, PreviousOutput, token);

        var result = WaveAudioConverter.Convert(node, _outDir, token);

        Assert.True(result.Success, result.Message);
        Assert.Same(node, result.Source);
        Assert.Equal(expectedPath, result.OutputPath);
        Assert.Equal(original, await File.ReadAllBytesAsync(expectedPath, token));
        Assert.Equal(expectedPath, Assert.Single(Directory.GetFiles(Path.GetDirectoryName(expectedPath)!)));
        using var retained = inputs.OpenLooseRead(source, token);
        Assert.True(retained.CanRead);
    }

    /// <summary>The standalone File.Copy route retains its existing self-alias failure without truncating the source.</summary>
    /// <returns>Completion after the unchanged source and absence of staging files are observed.</returns>
    [Fact]
    public async Task LooseCopyPreservesSelfAliasFailureAndOriginal()
    {
        var token = TestContext.Current.CancellationToken;
        var directory = Path.Combine(_outDir, "audio", "wave");
        Directory.CreateDirectory(directory);
        var source = HeaderFixtures.WriteWave(directory, "original.wav", 8000, 1, 8, 20);
        var original = await File.ReadAllBytesAsync(source, token);

        var result = WaveAudioConverter.Convert(new ScanNode(NodeKind.LooseWav, "original.wav", source), _outDir, token);

        Assert.False(result.Success);
        Assert.Null(result.OutputPath);
        Assert.Equal(original, await File.ReadAllBytesAsync(source, token));
        Assert.Equal(source, Assert.Single(Directory.GetFiles(directory)));
    }

    /// <summary>Successful publication closes the owning input while the prior destination is still untouched.</summary>
    /// <returns>Completion after exact output bytes, one close and temporary cleanup are observed.</returns>
    [Fact]
    public async Task RetainedPublicationClosesOriginalBeforeReplacingOutput()
    {
        var token = TestContext.Current.CancellationToken;
        var source = HeaderFixtures.WriteWave(_dir, "source.wav", 8000, 1, 8, 20);
        var original = await File.ReadAllBytesAsync(source, token);
        var output = Path.Combine(_outDir, "published.wav");
        Directory.CreateDirectory(_outDir);
        await File.WriteAllBytesAsync(output, PreviousOutput, token);
        var input = new ClosingWaveStream(original, () => Assert.Equal(PreviousOutput, File.ReadAllBytes(output)));
        var node = new ScanNode(NodeKind.LooseWav, "source.wav", source);

        var result = WaveAudioConverter.PublishRetained(node, input, output, token);

        Assert.True(result.Success, result.Message);
        Assert.Same(node, result.Source);
        Assert.Equal(output, result.OutputPath);
        Assert.False(input.CanRead);
        Assert.Equal(1, input.CloseCalls);
        Assert.Equal(original, await File.ReadAllBytesAsync(output, token));
        Assert.Equal(output, Assert.Single(Directory.GetFiles(_outDir)));
    }

    /// <summary>A failed original close prevents replacement and retains the exact owner without an implicit second attempt.</summary>
    /// <returns>Completion after this caller explicitly retries its retained original cursor.</returns>
    [Fact]
    public async Task RetainedCloseFailurePreservesPriorOutputAndExactOwner()
    {
        var token = TestContext.Current.CancellationToken;
        var source = HeaderFixtures.WriteWave(_dir, "source.wav", 8000, 1, 8, 20);
        var original = await File.ReadAllBytesAsync(source, token);
        var output = Path.Combine(_outDir, "published.wav");
        Directory.CreateDirectory(_outDir);
        await File.WriteAllBytesAsync(output, PreviousOutput, token);
        var closeFailure = new IOException("Original WAVE close failed.");
        var failClose = true;
        var input = new ClosingWaveStream(original, () => { if (failClose) throw closeFailure; });
        try
        {
            var failure = Assert.Throws<IOException>(() => WaveAudioConverter.PublishRetained(
                new ScanNode(NodeKind.LooseWav, "source.wav", source), input, output, token));

            Assert.Same(closeFailure, failure);
            Assert.Same(input, failure.Data[ResourceContainer.InputRetirementDataKey]);
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.True(input.CanRead);
            Assert.Equal(1, input.CloseCalls);
            Assert.Equal(PreviousOutput, await File.ReadAllBytesAsync(output, token));
            Assert.Equal(output, Assert.Single(Directory.GetFiles(_outDir)));
        }
        finally
        {
            failClose = false;
            await input.DisposeAsync();
        }
        Assert.False(input.CanRead);
        Assert.Equal(2, input.CloseCalls);
    }

    /// <summary>Cancellation before Shared admits its producer still retires the transferred original exactly once.</summary>
    /// <returns>Completion after the caller token and untouched destination are inspected.</returns>
    [Fact]
    public async Task CanceledRetainedAdmissionClosesOriginalAndKeepsPriorOutput()
    {
        var token = TestContext.Current.CancellationToken;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        var input = new ClosingWaveStream(PreviousOutput, () => { });
        var output = Path.Combine(_outDir, "published.wav");
        Directory.CreateDirectory(_outDir);
        await File.WriteAllBytesAsync(output, PreviousOutput, token);

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => WaveAudioConverter.PublishRetained(
            new ScanNode(NodeKind.LooseWav, "source.wav", Path.Combine(_dir, "source.wav")), input, output,
            cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.False(input.CanRead);
        Assert.Equal(1, input.CloseCalls);
        Assert.Equal(PreviousOutput, await File.ReadAllBytesAsync(output, token));
        Assert.Equal(output, Assert.Single(Directory.GetFiles(_outDir)));
    }

    /// <summary>Observes the exact synchronous source-close boundary without adding a codec or publication substitute.</summary>
    /// <param name="bytes">Small original WAVE bytes owned by this test cursor.</param>
    /// <param name="beforeClose">Inspects the prior destination or injects the first close failure.</param>
    private sealed class ClosingWaveStream(byte[] bytes, Action beforeClose) : MemoryStream(bytes, writable: false)
    {
        /// <summary>Gets actual synchronous close attempts, including an explicit caller retry.</summary>
        internal int CloseCalls { get; private set; }

        /// <summary>Runs the close observation before retiring the original in-memory input.</summary>
        /// <param name="disposing">Whether managed close was requested.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing)
            {
                CloseCalls++;
                beforeClose();
            }
            base.Dispose(disposing);
        }
    }
}
