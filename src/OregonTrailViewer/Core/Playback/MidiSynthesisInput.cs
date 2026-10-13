using System.Security.Cryptography;
using System.Text;
using MeltySynth;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Captures parsed MIDI and its exact admitted sound bank for independent playback, replay and analysis cursors.</summary>
/// <remarks>
/// Encoded admission is limited to 16 MiB of MIDI and 512 MiB of bank data. MeltySynth and the existing DLS converter
/// still parse complete inputs and may allocate larger decoded representations; only synthesis buffers are bounded.
/// Parsing runs off the UI thread and observes cancellation before and after each synchronous parser.
/// </remarks>
internal sealed class MidiSynthesisInput
{
    private readonly SoundFont _bank;
    private readonly MidiFile _midi;
    private readonly AudioWaveformCacheKey _identity;

    /// <summary>Retains private parsed content and immutable analysis identity after admission.</summary>
    /// <param name="bank">The privately retained parsed bank.</param>
    /// <param name="midi">The privately retained event sequence.</param>
    /// <param name="identity">The exact content and implementation fingerprint.</param>
    private MidiSynthesisInput(SoundFont bank, MidiFile midi, AudioWaveformCacheKey identity)
    {
        _bank = bank;
        _midi = midi;
        _identity = identity;
        Frames = checked((long)Math.Ceiling(midi.Length.TotalSeconds * 44100));
        ArgumentOutOfRangeException.ThrowIfNegative(Frames);
    }

    /// <summary>The established non-looping MIDI extent without an added release tail.</summary>
    internal long Frames { get; }

    /// <summary>Snapshots MIDI and the selected bank once; subsequent cursors never reopen a mutable bank path.</summary>
    /// <param name="midiPath">A caller-retained immutable MIDI file.</param>
    /// <param name="options">One explicit bank or the original Windows default policy.</param>
    /// <param name="cancellationToken">Cancels reads and admission around legacy synchronous parsing.</param>
    /// <returns>Immutable parsed input shared by independently positioned synthesizers.</returns>
    internal static async Task<MidiSynthesisInput> LoadAsync(string midiPath, MidiRenderOptions options,
        CancellationToken cancellationToken)
    {
        MidiSoundBank.ValidateOptions(options);
        var midiBytes = await ReadBoundedAsync(midiPath, 16 * 1024 * 1024, cancellationToken).ConfigureAwait(false);
        return await Task.Run(() =>
        {
            var bank = MidiSoundBank.Load(options, 512 * 1024 * 1024, cancellationToken);
            return Parse(midiBytes, bank, cancellationToken);
        }, cancellationToken).ConfigureAwait(false);
    }

    /// <summary>Creates a fresh MeltySynth cursor over identical private parsed content with unchanged defaults.</summary>
    /// <param name="cancellationToken">Cancels before or after synthesizer allocation.</param>
    /// <returns>A forward-only normalized source suitable for Shared's replay-seek owner.</returns>
    internal ValueTask<IAudioSource> OpenSourceAsync(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var sequencer = new MidiFileSequencer(new Synthesizer(_bank, new SynthesizerSettings(44100)));
        sequencer.Play(_midi, false);
        cancellationToken.ThrowIfCancellationRequested();
        return ValueTask.FromResult<IAudioSource>(new MidiPcmSource(sequencer, Frames, _identity));
    }

    /// <summary>Parses the admitted bytes and fingerprints content, converter and synthesizer implementation.</summary>
    /// <param name="midiBytes">The admitted MIDI bytes.</param>
    /// <param name="bank">The privately parsed bank with original and derived content hashes.</param>
    /// <param name="token">Cancellation checked around synchronous parsing.</param>
    /// <returns>Parsed content whose waveform identity includes original and derived bank bytes.</returns>
    private static MidiSynthesisInput Parse(byte[] midiBytes, MidiSoundBank bank, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        using var midiStream = new MemoryStream(midiBytes, false);
        var midi = new MidiFile(midiStream);
        token.ThrowIfCancellationRequested();
        var midiHash = Convert.ToHexStringLower(SHA256.HashData(midiBytes));
        token.ThrowIfCancellationRequested();
        var recipe = $"otv-midi-pcm-v1\n{typeof(Synthesizer).Assembly.ManifestModule.ModuleVersionId:D}\n" +
            $"{typeof(MidiSynthesisInput).Assembly.ManifestModule.ModuleVersionId:D}\n44100;stereo;default-settings;nonloop;no-tail;4096\n" +
            $"{bank.IsDls}\n{bank.OriginalHash}\n{bank.SoundFontHash}\n" + midiHash;
        return new MidiSynthesisInput(bank.Bank, midi, new AudioWaveformCacheKey(Encoding.UTF8.GetBytes(recipe)));
    }

    /// <summary>Admits a complete encoded input under a fixed bound while preventing concurrent writers.</summary>
    /// <param name="path">The admitted immutable MIDI input path.</param>
    /// <param name="maximumBytes">The encoded-input allocation ceiling.</param>
    /// <param name="token">Cancellation forwarded to the complete bounded read.</param>
    /// <returns>The exact bytes read from one read-shared handle.</returns>
    private static async Task<byte[]> ReadBoundedAsync(string path, int maximumBytes, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        await using var input = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
            FileOptions.Asynchronous | FileOptions.SequentialScan);
        if (input.Length > maximumBytes)
            throw new InvalidDataException($"MIDI preview input exceeds the {maximumBytes} byte encoded-input limit.");
        token.ThrowIfCancellationRequested();
        var bytes = new byte[checked((int)input.Length)];
        await input.ReadExactlyAsync(bytes, token).ConfigureAwait(false);
        return bytes;
    }
}
