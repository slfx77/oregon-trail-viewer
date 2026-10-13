using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies MIDI bank admission, independent PCM cursors, actual replay seeks and analysis identity.</summary>
public sealed class MidiPlaybackPreparationTests
{
    private static readonly (int Milliseconds, int Frame)[] SeekPositions =
        [(300, 13230), (100, 4410), (0, 0), (450, 19845)];
    private static readonly byte[] TruncatedMidi =
        [0x4d, 0x54, 0x68, 0x64, 0, 0, 0, 6, 0, 0, 0, 1, 0, 96];

    /// <summary>The actual Windows DLS provider path produces PCM, seeks, and opens an identical independent cursor.</summary>
    [Fact]
    public async Task ExplicitWindowsDlsBankSupportsPlaybackReplayAndAnalysis()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "This test requires the local Windows gm.dls bank.");
        var bankPath = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.System), "drivers", "gm.dls");
        Assert.SkipUnless(File.Exists(bankPath), "The required Windows bank is unavailable.");
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(DlsPath: bankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        await using var playback = await OpenAsync(provider, input, token);
        var firstSamples = await ReadFramesAsync(playback, 2048, 0, token);
        Assert.Contains(firstSamples, sample => Math.Abs(sample) > 1e-8f);
        var identity = await IdentityAsync(playback, token);
        var position = TimeSpan.FromMilliseconds(100);
        Assert.Equal(position,
            (await playback.SeekAsync(new DecodedMediaSeekRequest(position, playback.Selection), token)).Position);
        Assert.Contains(await ReadFramesAsync(playback, 257, 4410, token), sample => Math.Abs(sample) > 1e-8f);

        await using var waveform = await OpenAsync(provider, input, token);
        Assert.Equal(identity, await IdentityAsync(waveform, token));
        Assert.Equal(firstSamples, await ReadFramesAsync(waveform, 2048, 0, token));
    }

    /// <summary>A later cursor reuses the admitted bank even after its original path contains a silent replacement.</summary>
    [Fact]
    public async Task AdmittedBankRemainsImmutableAfterOriginalFileChanges()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        await using var playback = await OpenAsync(provider, input, token);
        var expected = await ReadFramesAsync(playback, 2048, 0, token);
        var identity = await IdentityAsync(playback, token);
        Assert.Contains(expected, sample => Math.Abs(sample) > 1e-8f);

        fixture.WriteBank(0);

        await using var waveform = await OpenAsync(provider, input, token);
        Assert.Equal(identity, await IdentityAsync(waveform, token));
        Assert.Equal(expected, await ReadFramesAsync(waveform, 2048, 0, token));
        Assert.Equal(await ReadFramesAsync(playback, 257, 2048, token),
            await ReadFramesAsync(waveform, 257, 2048, token));
    }

    /// <summary>Analysis can advance farther than playback without moving or replacing the interactive sample cursor.</summary>
    [Fact]
    public async Task PlaybackAndWaveformCursorsAdvanceIndependently()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        await using var playback = await OpenAsync(provider, input, token);
        await using var waveform = await OpenAsync(provider, input, token);
        Assert.NotSame(playback, waveform);
        var prefix = await ReadFramesAsync(playback, 257, 0, token);
        var analysis = await ReadFramesAsync(waveform, 777, 0, token);
        Assert.Equal(prefix, analysis[..(257 * 2)]);
        Assert.Equal(analysis[(257 * 2)..], await ReadFramesAsync(playback, 520, 257, token));
        await waveform.DisposeAsync();
        Assert.Contains(await ReadFramesAsync(playback, 257, 777, token), sample => Math.Abs(sample) > 1e-8f);
    }

    /// <summary>Forward and backward seeks reproduce linear synthesis across note changes and report the actual frame.</summary>
    [Fact]
    public async Task ReplaySeeksMatchLinearSampleRunAndExactEndpoint()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        await using var linear = await OpenAsync(provider, input, token);
        var expected = await ReadFramesAsync(linear, 22050, 0, token);
        await using var replay = await OpenAsync(provider, input, token);
        var duration = Assert.IsType<TimeSpan>(replay.Description.Duration);
        Assert.Equal(TimeSpan.FromMilliseconds(500), duration);
        Assert.Equal(DecodedMediaSeekKind.Replay, replay.Description.SeekKind);
        var track = Assert.Single(replay.Description.Tracks);
        Assert.Equal(DecodedMediaKind.Audio, track.Kind);
        Assert.Equal(new DecodedAudioFormat(44100, 2), track.Audio);

        foreach (var (milliseconds, frame) in SeekPositions)
        {
            var position = TimeSpan.FromMilliseconds(milliseconds);
            var actual = await replay.SeekAsync(new DecodedMediaSeekRequest(position, replay.Selection), token);
            Assert.Equal(position, actual.Position);
            var samples = await ReadFramesAsync(replay, 257, frame, token);
            Assert.Equal(expected[(frame * 2)..((frame + 257) * 2)], samples);
        }

        var end = duration;
        Assert.Equal(end, (await replay.SeekAsync(new DecodedMediaSeekRequest(end, replay.Selection), token)).Position);
        var result = await replay.ReadAudioAsync(new float[2], token);
        Assert.Equal(22050, result.StartFrame);
        Assert.Equal(0, result.FrameCount);
        Assert.Equal(end, result.Timestamp);
    }

    /// <summary>The same MIDI with a newly admitted bank has a distinct persistent waveform identity and actual PCM.</summary>
    [Fact]
    public async Task ChangedBankDigestChangesAnalysisIdentity()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        var original = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        await using var first = await OpenAsync(original, input, token);
        var originalIdentity = await IdentityAsync(first, token);
        var originalSamples = await ReadFramesAsync(first, 2048, 0, token);

        fixture.WriteBank(8000);

        var replacement = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        await using var second = await OpenAsync(replacement, input, token);
        Assert.NotEqual(originalIdentity, await IdentityAsync(second, token));
        var replacementSamples = await ReadFramesAsync(second, 2048, 0, token);
        Assert.Contains(replacementSamples, sample => Math.Abs(sample) > 1e-8f);
        Assert.False(originalSamples.AsSpan().SequenceEqual(replacementSamples));
    }

    /// <summary>A request canceled before admission retains its token and does not poison a later valid opening.</summary>
    [Fact]
    public async Task CanceledAdmissionCanBeRetriedWithoutChangingTheProvider()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        var canceled = new CancellationToken(true);
        var error = await Assert.ThrowsAnyAsync<OperationCanceledException>(() => provider.TryOpenAsync(input, canceled).AsTask());
        Assert.Equal(canceled, error.CancellationToken);
        await using var decoder = await OpenAsync(provider, input, token);
        Assert.Contains(await ReadFramesAsync(decoder, 512, 0, token), sample => Math.Abs(sample) > 1e-8f);
    }

    /// <summary>A live sibling retries canceled shared preparation only after it drains, preserving the canceled caller's token.</summary>
    [Fact]
    public async Task ActiveSiblingRetriesAfterCanceledSharedPreparationDrains()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        using var firstCancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var started = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var cancellationObserved = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var allowDrain = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var attempts = 0;
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath),
            async (path, options, requestToken) =>
            {
                if (Interlocked.Increment(ref attempts) == 1)
                {
                    using var registration = requestToken.Register(() => cancellationObserved.TrySetResult());
                    started.TrySetResult();
                    await cancellationObserved.Task.WaitAsync(token);
                    await allowDrain.Task.WaitAsync(token);
                    requestToken.ThrowIfCancellationRequested();
                }
                return await MidiSynthesisInput.LoadAsync(path, options, requestToken);
            });
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        var firstOpening = OpenAsync(provider, input, firstCancellation.Token);
        var secondOpening = OpenAsync(provider, input, token);
        try
        {
            await started.Task.WaitAsync(TimeSpan.FromSeconds(5), token);
            Assert.Equal(1, Volatile.Read(ref attempts));
            Assert.False(firstOpening.IsCompleted);
            Assert.False(secondOpening.IsCompleted);

            await firstCancellation.CancelAsync();
            await cancellationObserved.Task.WaitAsync(TimeSpan.FromSeconds(5), token);
            Assert.False(firstOpening.IsCompleted);
            Assert.False(secondOpening.IsCompleted);
            Assert.Equal(1, Volatile.Read(ref attempts));

            allowDrain.TrySetResult();
            var error = await Assert.ThrowsAnyAsync<OperationCanceledException>(() => firstOpening);
            Assert.Equal(firstCancellation.Token, error.CancellationToken);
            var decoder = await secondOpening.WaitAsync(TimeSpan.FromSeconds(5), token);
            Assert.NotNull(decoder);
            Assert.Equal(2, Volatile.Read(ref attempts));
            Assert.Contains(await ReadFramesAsync(decoder, 512, 0, token), sample => Math.Abs(sample) > 1e-8f);
        }
        finally
        {
            allowDrain.TrySetResult();
            await firstCancellation.CancelAsync();
            await RetireOpeningAsync(firstOpening);
            await RetireOpeningAsync(secondOpening);
        }
    }

    /// <summary>Recognized truncated MIDI or bank data reports the original read failure instead of silently declining.</summary>
    /// <param name="malformedBank">Whether to truncate the bank rather than the primary MIDI.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task MalformedAdmittedContentReportsFailure(bool malformedBank)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        if (malformedBank) await File.WriteAllBytesAsync(fixture.BankPath, "RIFF"u8.ToArray(), token);
        else await File.WriteAllBytesAsync(fixture.MidiPath, TruncatedMidi, token);
        var provider = new OregonMidiDecoderProvider(new MidiRenderOptions(SoundFontPath: fixture.BankPath));
        var input = new MediaDecoderInput(fixture.MidiPath, "tone.mid");
        if (malformedBank)
            await Assert.ThrowsAsync<EndOfStreamException>(() => OpenAsync(provider, input, token));
        else
            await Assert.ThrowsAsync<InvalidDataException>(() => OpenAsync(provider, input, token));
    }

    /// <summary>Opens the public adapter and requires admission before any cursor assertions.</summary>
    /// <param name="provider">The bank policy and immutable prepared-input owner shared by these cursors.</param>
    /// <param name="input">The caller-retained primary file.</param>
    /// <param name="token">Cancellation for this test.</param>
    /// <returns>An independently owned decoded-media cursor.</returns>
    private static async Task<IDecodedMediaDecoder> OpenAsync(OregonMidiDecoderProvider provider,
        MediaDecoderInput input, CancellationToken token)
    {
        var decoder = await provider.TryOpenAsync(input, token);
        Assert.NotNull(decoder);
        return decoder;
    }

    /// <summary>Drains a race-test opening and disposes an admitted cursor even when an earlier assertion failed.</summary>
    /// <param name="opening">The opening already released from its controlled preparation barrier.</param>
    private static async Task RetireOpeningAsync(Task<IDecodedMediaDecoder> opening)
    {
        try
        {
            var decoder = await opening;
            if (decoder is not null) await decoder.DisposeAsync();
        }
        catch (OperationCanceledException)
        {
            // The first opening intentionally ends with its own caller's cancellation.
        }
    }

    /// <summary>Requires a complete analysis fingerprint without advancing the decoder.</summary>
    /// <param name="decoder">The admitted public PCM adapter.</param>
    /// <param name="token">Cancellation for this test.</param>
    /// <returns>The actual admitted dependency fingerprint.</returns>
    private static async Task<AudioWaveformCacheKey> IdentityAsync(IDecodedMediaDecoder decoder, CancellationToken token)
    {
        var provider = Assert.IsAssignableFrom<IAudioAnalysisIdentityProvider>(decoder);
        var identity = await provider.GetAnalysisIdentityAsync(token);
        Assert.NotNull(identity);
        return identity;
    }

    /// <summary>Collects a small synthetic run while checking complete frames and the absolute cursor at every read.</summary>
    /// <param name="decoder">The independently positioned public decoder.</param>
    /// <param name="frames">The exact fixture frame count to collect.</param>
    /// <param name="startFrame">The expected first frame, including a previously accepted seek.</param>
    /// <param name="token">Cancellation for this test.</param>
    /// <returns>Interleaved stereo samples in their original linear order.</returns>
    private static async Task<float[]> ReadFramesAsync(IDecodedMediaDecoder decoder, int frames, long startFrame,
        CancellationToken token)
    {
        var samples = new float[frames * 2];
        var completed = 0;
        while (completed < frames)
        {
            var result = await decoder.ReadAudioAsync(samples.AsMemory(completed * 2), token);
            Assert.Equal(startFrame + completed, result.StartFrame);
            Assert.InRange(result.FrameCount, 1, frames - completed);
            completed += result.FrameCount;
        }
        return samples;
    }
}
