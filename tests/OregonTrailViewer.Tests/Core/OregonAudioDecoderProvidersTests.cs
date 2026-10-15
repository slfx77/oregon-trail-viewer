// SPDX-License-Identifier: 0BSD

using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Audio;
using Slfx77.Multitool.Media.Playback;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises actual Shared codec-chain selection and ownership for Oregon's ordinary and explicit-bank policies.</summary>
public sealed class OregonAudioDecoderProvidersTests
{
    private static readonly byte[] PcmBytes = [0, 64, 0, 192];
    private static readonly float[] ExpectedSamples = [0.5f, -0.5f];
    private static readonly string[] ExpectedOrder = ["ffmpeg", "midi"];

    /// <summary>Ordinary WAVE can use optional FFmpeg PCM while the actual input owner remains alive until decoder retirement.</summary>
    /// <returns>Completion after actual PCM and its independent original-input retirement are observed.</returns>
    [Fact]
    public async Task WaveFallbackRetainsOriginalInputUntilDecodedAudioCloses()
    {
        var token = TestContext.Current.CancellationToken;
        var input = CreateInput("ordinary.wav");
        using var source = new AssetExtractionInputTestStream([]);
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => ValueTask.FromResult<IDecodedMediaDecoder?>(CreateDecoder()));
        var chain = OregonAudioDecoderProviders.ForWave(ffmpeg);

        await using (var decoder = await chain.OpenAsync(input, new MediaInputOwner(source), token))
        {
            Assert.False(source.Closed);
            Assert.Same(input, ffmpeg.LastInput);
            Assert.Equal(token, ffmpeg.LastToken);
            await AssertSamplesAsync(decoder, token);
        }

        Assert.True(source.Closed);
        Assert.Equal(1, source.DisposeAttempts);
        Assert.Equal(1, ffmpeg.OpenCount);
    }

    /// <summary>A clean optional-provider decline falls through to the application MIDI codec in the established order.</summary>
    /// <returns>Completion after the admitted application PCM decoder and original input close.</returns>
    [Fact]
    public async Task DefaultMidiTriesOptionalFfmpegBeforeApplicationCodec()
    {
        var token = TestContext.Current.CancellationToken;
        var calls = new List<string>();
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) =>
        {
            calls.Add("ffmpeg");
            return ValueTask.FromResult<IDecodedMediaDecoder?>(null);
        });
        var midi = new OregonCodecTestProvider("midi", (_, _) =>
        {
            calls.Add("midi");
            return ValueTask.FromResult<IDecodedMediaDecoder?>(CreateDecoder());
        });
        using var source = new AssetExtractionInputTestStream([]);
        var chain = OregonAudioDecoderProviders.ForMidi(new MidiRenderOptions(), ffmpeg, midi);

        await using (var decoder = await chain.OpenAsync(CreateInput("default.mid"), new MediaInputOwner(source), token))
        {
            await AssertSamplesAsync(decoder, token);
        }

        Assert.Equal(ExpectedOrder, calls);
        Assert.True(source.Closed);
    }

    /// <summary>Successful optional MIDI admission does not invoke another codec after a decoder has accepted the input.</summary>
    /// <returns>Completion after the optional decoder retires.</returns>
    [Fact]
    public async Task DefaultMidiStopsAfterOptionalCodecAccepts()
    {
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => ValueTask.FromResult<IDecodedMediaDecoder?>(CreateDecoder()));
        var midi = new OregonCodecTestProvider("midi", (_, _) => throw new InvalidOperationException("Unexpected application fallback."));
        using var source = new AssetExtractionInputTestStream([]);
        var chain = OregonAudioDecoderProviders.ForMidi(new MidiRenderOptions(), ffmpeg, midi);

        await using var decoder = await chain.OpenAsync(CreateInput("default.mid"), new MediaInputOwner(source),
            TestContext.Current.CancellationToken);

        Assert.Equal(1, ffmpeg.OpenCount);
        Assert.Equal(0, midi.OpenCount);
    }

    /// <summary>Either explicit bank bypasses optional ordinary-file decoding even if that provider would accept MIDI.</summary>
    /// <param name="dls">Whether the explicit interpretation is DLS instead of SF2.</param>
    /// <returns>Completion after only the application codec supplies actual PCM.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task ExplicitBankCannotBeBypassedByOptionalFfmpeg(bool dls)
    {
        var token = TestContext.Current.CancellationToken;
        var options = dls ? new MidiRenderOptions(DlsPath: "chosen.dls") : new MidiRenderOptions(SoundFontPath: "chosen.sf2");
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => throw new InvalidOperationException("An explicit bank was bypassed."));
        var midi = new OregonCodecTestProvider("midi", (_, _) => ValueTask.FromResult<IDecodedMediaDecoder?>(CreateDecoder()));
        using var source = new AssetExtractionInputTestStream([]);
        var chain = OregonAudioDecoderProviders.ForMidi(options, ffmpeg, midi);

        await using (var decoder = await chain.OpenAsync(CreateInput("selected.mid"), new MediaInputOwner(source), token))
        {
            await AssertSamplesAsync(decoder, token);
        }

        Assert.Equal(0, ffmpeg.OpenCount);
        Assert.Equal(1, midi.OpenCount);
        Assert.True(source.Closed);
    }

    /// <summary>Ordinary provider errors preserve their exact object and do not masquerade as an unsupported-codec decline.</summary>
    /// <param name="kind">An I/O, malformed-input or provider-reported unsupported failure.</param>
    /// <returns>Completion after failure cleanup closes the original input.</returns>
    [Theory]
    [InlineData("io")]
    [InlineData("malformed")]
    [InlineData("unsupported")]
    public async Task ProviderFailureDoesNotTryApplicationCodec(string kind)
    {
        Exception original = kind switch
        {
            "io" => new IOException("Original codec I/O failure."),
            "malformed" => new InvalidDataException("Original malformed input."),
            _ => new NotSupportedException("Original provider failure, not a null decline.")
        };
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => throw original);
        var midi = new OregonCodecTestProvider("midi", (_, _) => throw new InvalidOperationException("Unexpected fallback after failure."));
        using var source = new AssetExtractionInputTestStream([]);
        var chain = OregonAudioDecoderProviders.ForMidi(new MidiRenderOptions(), ffmpeg, midi);

        var failure = await Record.ExceptionAsync(async () =>
        {
            await chain.OpenAsync(CreateInput("default.mid"), new MediaInputOwner(source), TestContext.Current.CancellationToken);
        });

        Assert.Same(original, failure);
        Assert.Equal(0, midi.OpenCount);
        Assert.True(source.Closed);
    }

    /// <summary>Pre-cancellation opens no provider and preserves the caller token while Shared retires the transferred input.</summary>
    /// <returns>Completion after original input cleanup finishes.</returns>
    [Fact]
    public async Task CancellationBeforeFallbackOpensNoProvider()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => throw new InvalidOperationException("Unexpected provider open."));
        using var source = new AssetExtractionInputTestStream([]);
        var chain = OregonAudioDecoderProviders.ForWave(ffmpeg);

        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(async () =>
        {
            await chain.OpenAsync(CreateInput("ordinary.wav"), new MediaInputOwner(source), cancellation.Token);
        });

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(0, ffmpeg.OpenCount);
        Assert.True(source.Closed);
    }

    /// <summary>Failed original-input cleanup remains marked on the exact provider error for explicit ordered retry.</summary>
    /// <returns>Completion after the existing retained input owner is retried without reopening any provider.</returns>
    [Fact]
    public async Task OriginalProviderFailureKeepsRetryableInputCleanup()
    {
        var original = new IOException("Original provider failure.");
        var cleanup = new IOException("Original source close failed.");
        var ffmpeg = new OregonCodecTestProvider("ffmpeg", (_, _) => throw original);
        var midi = new OregonCodecTestProvider("midi", (_, _) => throw new InvalidOperationException("Unexpected fallback after failure."));
        using var source = new AssetExtractionInputTestStream([]) { DisposeFailure = cleanup };
        var chain = OregonAudioDecoderProviders.ForMidi(new MidiRenderOptions(), ffmpeg, midi);
        try
        {
            var failure = await Record.ExceptionAsync(async () =>
            {
                await chain.OpenAsync(CreateInput("default.mid"), new MediaInputOwner(source), TestContext.Current.CancellationToken);
            });
            Assert.Same(original, failure);
            Assert.Same(cleanup, original.Data[DecodedMediaProviderChain.CleanupFailureDataKey]);
            Assert.False(source.Closed);
            Assert.Equal(1, source.DisposeAttempts);
        }
        finally
        {
            source.DisposeFailure = null;
            if (original.Data[DecodedMediaProviderChain.RetirementDataKey] is IAsyncDisposable owner)
            {
                await owner.DisposeAsync();
            }
        }
        Assert.True(source.Closed);
        Assert.Equal(2, source.DisposeAttempts);
        Assert.Equal(1, ffmpeg.OpenCount);
        Assert.Equal(0, midi.OpenCount);
    }

    /// <summary>Creates an immutable input descriptor without opening a file or requiring installed tools.</summary>
    /// <param name="name">The ordinary or MIDI basename used by the composition scenario.</param>
    /// <returns>An absolute prepared-file context consumed only by controlled providers in these tests.</returns>
    private static MediaDecoderInput CreateInput(string name) => new(Path.Combine(Path.GetTempPath(), name), name);

    /// <summary>Supplies real bounded PCM through Shared's existing decoder instead of duplicating a decoder or player.</summary>
    /// <returns>An owning two-frame signed16 decoder with independently known half-scale samples.</returns>
    private static PcmDecodedMediaDecoder CreateDecoder() => new(
        new PcmStreamAudioSource(new MemoryStream(PcmBytes, writable: false), 8000, 1,
            PcmSampleEncoding.Signed16LittleEndian, PcmBytes.Length), "test-audio", "test-pcm");

    /// <summary>Checks that the selected provider's actual decoder supplies expected complete PCM frames.</summary>
    /// <param name="decoder">The owning decoder returned by the actual Shared chain.</param>
    /// <param name="token">The original test read token.</param>
    /// <returns>Completion after both fixed frames are read.</returns>
    private static async Task AssertSamplesAsync(IDecodedMediaDecoder decoder, CancellationToken token)
    {
        var samples = new float[2];
        var read = await decoder.ReadAudioAsync(samples, token);
        Assert.Equal(2, read.FrameCount);
        Assert.Equal(ExpectedSamples, samples);
    }
}
