using System.Security.Cryptography;
using MeltySynth;
using OregonTrailViewer.Core.Dls;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.IO;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies exact bank identity and retained synthesis across generated SoundFont storage.</summary>
public sealed class MidiSoundBankStreamingTests
{
    private static readonly byte[] UnsignedSamples = [0, 1, 127, 128, 129, 254, 255];
    private static readonly byte[] SignedSamples = [0, 128, 0, 129, 0, 255, 0, 0, 0, 1, 0, 126, 0, 127];

    /// <summary>Admission retains exact original/derived hashes and independent synthesis after the original bank is deleted.</summary>
    /// <param name="useDls">Whether admission generates a SoundFont from the portable DLS fixture.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task AdmittedBankRetainsHashesAndSynthesisAfterSourceDeletion(bool useDls)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls);
        var originalBytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var soundFontBytes = useDls
            ? DlsToSf2Converter.Convert(DownloadableSounds.Parse(originalBytes, token))
            : originalBytes;
        if (useDls) Assert.True(soundFontBytes.Length > originalBytes.Length);
        using var expectedStream = new MemoryStream(soundFontBytes, writable: false);
        var expectedBank = new SoundFont(expectedStream);
        var midiBytes = await File.ReadAllBytesAsync(fixture.First.FilePath, token);
        using var midiStream = new MemoryStream(midiBytes, writable: false);
        var midi = new MidiFile(midiStream);

        // The encoded original limit must not become a smaller derived-output limit.
        var admitted = MidiSoundBank.Load(fixture.Options, originalBytes.LongLength, token);
        Assert.Equal(useDls, admitted.IsDls);
        Assert.Equal(Hash(originalBytes), admitted.OriginalHash);
        Assert.Equal(Hash(soundFontBytes), admitted.SoundFontHash);
        File.Delete(fixture.BankPath);

        var expected = RenderPrefix(expectedBank, midi, token);
        Assert.Contains(expected, sample => Math.Abs(sample) > 1e-8f);
        Assert.Equal(expected, RenderPrefix(admitted.Bank, midi, token));
        Assert.Equal(expected, RenderPrefix(admitted.Bank, midi, token));
    }

    /// <summary>Both supported sample widths produce identical bytes through the byte-array and borrowed forward-write routes.</summary>
    /// <param name="eightBit">Whether to replace the fixture's sample with unsigned eight-bit boundary values.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task DlsStreamConversionPreservesPcmAndExactOutput(bool eightBit)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var dls = DownloadableSounds.Parse(await File.ReadAllBytesAsync(fixture.BankPath, token), token);
        if (eightBit)
        {
            var original = dls.Samples[0];
            dls.Samples[0] = new DlsSample
            {
                Name = original.Name,
                FormatTag = original.FormatTag,
                BytesPerSample = 1,
                SampleRate = original.SampleRate,
                SampleData = UnsignedSamples,
                WaveSample = original.WaveSample
            };
        }
        var expectedPcm = eightBit ? SignedSamples : dls.Samples[0].SampleData.ToArray();
        var expected = DlsToSf2Converter.Convert(dls);
        using var generated = SeekableInputSnapshot.CreateGenerated((output, writeToken) =>
        {
            Assert.False(output.CanSeek);
            DlsToSf2Converter.Convert(dls, output, writeToken);
            Assert.True(output.CanWrite);
        }, expected.LongLength, token);
        var actual = new byte[checked((int)generated.Length)];
        await generated.Stream.ReadExactlyAsync(actual, token);

        Assert.Equal(expected, actual);
        Assert.Equal(Hash(expected), generated.Sha256);
        var sampleList = Assert.Single(RiffChunk.ReadAll(actual.AsMemory(12), token), chunk => chunk.ListType == "sdta");
        var sampleData = Assert.Single(sampleList.ReadListChildren(token), chunk => chunk.Header == "smpl");
        Assert.Equal(expectedPcm.Length + 92, sampleData.Size);
        Assert.Equal(expectedPcm, sampleData.Data[..expectedPcm.Length].ToArray());
        Assert.All(sampleData.Data[expectedPcm.Length..].ToArray(), value => Assert.Equal((byte)0, value));
    }

    /// <summary>Pre-canceled conversion and admission retain the caller's token without closing borrowed output or preventing retry.</summary>
    [Fact]
    public async Task CanceledDlsConversionAndAdmissionCanBeRetried()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var original = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var dls = DownloadableSounds.Parse(original, token);
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(token);
        await canceled.CancelAsync();
        using var output = new MemoryStream();

        var conversionFailure = Assert.Throws<OperationCanceledException>(() =>
            DlsToSf2Converter.Convert(dls, output, canceled.Token));
        Assert.Equal(canceled.Token, conversionFailure.CancellationToken);
        Assert.Equal(0, output.Length);
        Assert.True(output.CanWrite);
        var admissionFailure = Assert.Throws<OperationCanceledException>(() =>
            MidiSoundBank.Load(fixture.Options, original.LongLength, canceled.Token));
        Assert.Equal(canceled.Token, admissionFailure.CancellationToken);

        DlsToSf2Converter.Convert(dls, output, token);
        var converted = output.ToArray();
        Assert.Equal(DlsToSf2Converter.Convert(dls), converted);
        var admitted = MidiSoundBank.Load(fixture.Options, original.LongLength, token);
        Assert.Equal(Hash(converted), admitted.SoundFontHash);
    }

    /// <summary>Renders a short deterministic stereo prefix with a fresh synthesizer over privately parsed content.</summary>
    /// <param name="bank">The already parsed SoundFont whose encoded storage is no longer needed.</param>
    /// <param name="midi">The shared immutable two-note MIDI fixture.</param>
    /// <param name="token">Cancellation checked before and after synchronous rendering.</param>
    /// <returns>Left and right sample blocks concatenated for exact comparison.</returns>
    private static float[] RenderPrefix(SoundFont bank, MidiFile midi, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        var sequencer = new MidiFileSequencer(new Synthesizer(bank, new SynthesizerSettings(44100)));
        sequencer.Play(midi, false);
        var samples = new float[4096];
        sequencer.Render(samples.AsSpan(0, 2048), samples.AsSpan(2048));
        token.ThrowIfCancellationRequested();
        return samples;
    }

    /// <summary>Computes the public lowercase digest format from independently retained expected bytes.</summary>
    /// <param name="bytes">The exact original or serialized bytes used by the test oracle.</param>
    /// <returns>The lowercase SHA-256 content identity.</returns>
    private static string Hash(byte[] bytes) => Convert.ToHexStringLower(SHA256.HashData(bytes));
}
