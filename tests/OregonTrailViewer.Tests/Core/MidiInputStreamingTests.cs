using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks complete prepared-MIDI identity, bounded admission and handle retirement without a machine bank.</summary>
public sealed class MidiInputStreamingTests
{
    private const int MaximumMidiBytes = 16 * 1024 * 1024;
    private static readonly byte[] TailBytes = [0x7f];
    private static readonly byte[] InvalidMidi = "not-midi"u8.ToArray();
    private static readonly byte[] InvalidBank = "RIFF"u8.ToArray();

    /// <summary>Bytes after the parsed track change persistent identity without changing the independently rendered audio.</summary>
    /// <returns>Completion after both privately parsed inputs have produced an identical bounded PCM prefix.</returns>
    [Fact]
    public async Task UnparsedTailChangesIdentityWithoutChangingPcm()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var options = new MidiRenderOptions(SoundFontPath: fixture.BankPath);
        var original = await MidiSynthesisInput.LoadAsync(fixture.MidiPath, options, token);
        await using (var append = new FileStream(fixture.MidiPath, FileMode.Append, FileAccess.Write, FileShare.None))
        {
            await append.WriteAsync(TailBytes, token);
        }
        var replacement = await MidiSynthesisInput.LoadAsync(fixture.MidiPath, options, token);
        await using var first = await original.OpenSourceAsync(token);
        await using var second = await replacement.OpenSourceAsync(token);
        var firstIdentity = await IdentityAsync(first, token);
        var secondIdentity = await IdentityAsync(second, token);
        Assert.NotEqual(firstIdentity, secondIdentity);
        var expected = new float[2048];
        var actual = new float[2048];
        Assert.Equal(expected.Length, await first.ReadAsync(expected, token));
        Assert.Equal(actual.Length, await second.ReadAsync(actual, token));
        Assert.Contains(expected, sample => Math.Abs(sample) > 1e-8f);
        Assert.Equal(expected, actual);
        Assert.Equal(original.Frames, replacement.Frames);
    }

    /// <summary>The exact encoded limit remains admissible; one excess byte is rejected before opening the selected bank.</summary>
    /// <param name="excessBytes">Zero for the inclusive boundary, or one for a rejected encoded input.</param>
    /// <returns>Completion after admission or the original size failure has released the input handle.</returns>
    [Theory]
    [InlineData(0)]
    [InlineData(1)]
    public async Task EncodedLimitIsInclusiveAndCheckedBeforeBankAdmission(int excessBytes)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        using (var input = new FileStream(fixture.MidiPath, FileMode.Open, FileAccess.Write, FileShare.None))
        {
            input.SetLength(MaximumMidiBytes + excessBytes);
        }
        if (excessBytes == 0)
        {
            var content = await MidiSynthesisInput.LoadAsync(fixture.MidiPath,
                new MidiRenderOptions(SoundFontPath: fixture.BankPath), token);
            Assert.Equal(22050, content.Frames);
        }
        else
        {
            File.Delete(fixture.BankPath);
            var failure = await Assert.ThrowsAsync<InvalidDataException>(() => MidiSynthesisInput.LoadAsync(
                fixture.MidiPath, new MidiRenderOptions(SoundFontPath: fixture.BankPath), token));
            Assert.Contains("encoded-input limit", failure.Message, StringComparison.Ordinal);
        }
        AssertExclusiveOpen(fixture.MidiPath);
    }

    /// <summary>Malformed bank admission still precedes MIDI syntax validation, and either parser failure closes both inputs.</summary>
    /// <param name="malformedBank">Whether to make the selected bank invalid as well as the MIDI file.</param>
    /// <returns>Completion after original format errors and exclusive input access are checked.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task FormatFailuresPreservePrecedenceAndReleaseInputs(bool malformedBank)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        await File.WriteAllBytesAsync(fixture.MidiPath, InvalidMidi, token);
        if (malformedBank)
        {
            await File.WriteAllBytesAsync(fixture.BankPath, InvalidBank, token);
            await Assert.ThrowsAsync<EndOfStreamException>(() => MidiSynthesisInput.LoadAsync(fixture.MidiPath,
                new MidiRenderOptions(SoundFontPath: fixture.BankPath), token));
        }
        else
        {
            await Assert.ThrowsAsync<InvalidDataException>(() => MidiSynthesisInput.LoadAsync(fixture.MidiPath,
                new MidiRenderOptions(SoundFontPath: fixture.BankPath), token));
        }
        AssertExclusiveOpen(fixture.MidiPath);
        AssertExclusiveOpen(fixture.BankPath);
    }

    /// <summary>Pre-cancellation preserves its token and leaves both files available for a later independent admission.</summary>
    /// <returns>Completion after a subsequent valid opening renders actual nonzero PCM.</returns>
    [Fact]
    public async Task CanceledAdmissionReleasesInputsAndAllowsRetry()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var options = new MidiRenderOptions(SoundFontPath: fixture.BankPath);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            MidiSynthesisInput.LoadAsync(fixture.MidiPath, options, cancellation.Token));
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        AssertExclusiveOpen(fixture.MidiPath);
        AssertExclusiveOpen(fixture.BankPath);
        var content = await MidiSynthesisInput.LoadAsync(fixture.MidiPath, options, token);
        await using var source = await content.OpenSourceAsync(token);
        var samples = new float[1024];
        Assert.Equal(samples.Length, await source.ReadAsync(samples, token));
        Assert.Contains(samples, sample => Math.Abs(sample) > 1e-8f);
    }

    /// <summary>Requires an admitted source's persistent identity without advancing its renderer.</summary>
    /// <param name="source">The independently positioned normalized PCM source.</param>
    /// <param name="token">The active test cancellation token.</param>
    /// <returns>The exact analysis identity derived from complete MIDI and bank content.</returns>
    private static async Task<AudioWaveformCacheKey> IdentityAsync(IAudioSource source, CancellationToken token)
    {
        var provider = Assert.IsAssignableFrom<IAudioAnalysisIdentityProvider>(source);
        var identity = await provider.GetAnalysisIdentityAsync(token);
        Assert.NotNull(identity);
        return identity;
    }

    /// <summary>Requires exclusive writable access after a completed or failed admission releases its file handle.</summary>
    /// <param name="path">The fixture input whose retained read handle must have closed.</param>
    private static void AssertExclusiveOpen(string path)
    {
        using var input = new FileStream(path, FileMode.Open, FileAccess.ReadWrite, FileShare.None);
        Assert.True(input.CanWrite);
    }
}
