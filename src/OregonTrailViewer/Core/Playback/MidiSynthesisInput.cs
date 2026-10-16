using System.Buffers;
using System.Security.Cryptography;
using System.Text;
using MeltySynth;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Captures parsed MIDI and its exact admitted sound bank for independent playback, replay and analysis cursors.</summary>
/// <remarks>
/// Encoded admission is limited to 16 MiB of MIDI and 512 MiB of bank data. MeltySynth and the existing DLS converter
/// still parse complete inputs and may allocate larger decoded representations. Encoded MIDI hashing and synthesis
/// use bounded buffers. Parsing runs off the UI thread and observes cancellation through borrowed parser reads.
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

    /// <summary>Parses one retained prepared MIDI and the selected bank once for subsequent independent cursors.</summary>
    /// <param name="midiPath">A caller-retained immutable MIDI file.</param>
    /// <param name="options">One explicit bank or the original Windows default policy.</param>
    /// <param name="cancellationToken">Cancels reads and admission around legacy synchronous parsing.</param>
    /// <returns>Immutable parsed input shared by independently positioned synthesizers.</returns>
    internal static async Task<MidiSynthesisInput> LoadAsync(string midiPath, MidiRenderOptions options,
        CancellationToken cancellationToken)
    {
        MidiSoundBank.ValidateOptions(options);
        cancellationToken.ThrowIfCancellationRequested();
        await using var input = new FileStream(midiPath, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
            FileOptions.Asynchronous | FileOptions.SequentialScan);
        var length = input.Length;
        const int maximumBytes = 16 * 1024 * 1024;
        if (length > maximumBytes)
        {
            throw new InvalidDataException($"MIDI preview input exceeds the {maximumBytes} byte encoded-input limit.");
        }
        var midiHash = await HashCompleteAsync(input, length, cancellationToken).ConfigureAwait(false);
        return await Task.Run(() =>
        {
            var bank = MidiSoundBank.Load(options, 512 * 1024 * 1024, cancellationToken);
            return Parse(input, length, midiHash, bank, cancellationToken);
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

    /// <summary>Parses the retained MIDI handle and fingerprints content, converter and synthesizer implementation.</summary>
    /// <param name="input">The read-shared prepared file, retained until parsing and bank admission finish.</param>
    /// <param name="length">The complete encoded extent admitted before bank preparation.</param>
    /// <param name="midiHash">The lowercase SHA-256 of that entire extent, including unparsed trailing bytes.</param>
    /// <param name="bank">The privately parsed bank with original and derived content hashes.</param>
    /// <param name="token">Cancellation checked around synchronous parsing.</param>
    /// <returns>Parsed content whose waveform identity includes original and derived bank bytes.</returns>
    private static MidiSynthesisInput Parse(Stream input, long length, string midiHash, MidiSoundBank bank,
        CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        using var midiStream = new BorrowedReadOnlyRangeStream(input, 0, length, token);
        // The borrowed cursor restores the file position after each read; buffer the parser's small reads.
        using var buffered = new BufferedStream(midiStream, 65536);
        var midi = new MidiFile(buffered);
        token.ThrowIfCancellationRequested();
        var recipe = $"otv-midi-pcm-v1\n{typeof(Synthesizer).Assembly.ManifestModule.ModuleVersionId:D}\n" +
            $"{typeof(MidiSynthesisInput).Assembly.ManifestModule.ModuleVersionId:D}\n44100;stereo;default-settings;nonloop;no-tail;4096\n" +
            $"{bank.IsDls}\n{bank.OriginalHash}\n{bank.SoundFontHash}\n" + midiHash;
        return new MidiSynthesisInput(bank.Bank, midi, new AudioWaveformCacheKey(Encoding.UTF8.GetBytes(recipe)));
    }

    /// <summary>Hashes every admitted byte with a pooled 64 KiB buffer before any bank or MIDI parser runs.</summary>
    /// <param name="input">The retained read-shared file, positioned at its beginning.</param>
    /// <param name="length">The fixed encoded extent already checked against the MIDI admission limit.</param>
    /// <param name="token">Cancellation forwarded to each exact bounded read and the final extent check.</param>
    /// <returns>The complete lowercase SHA-256, without retaining an encoded payload copy.</returns>
    /// <exception cref="EndOfStreamException">The file ends before its admitted extent.</exception>
    /// <exception cref="IOException">The file changes its declared extent or an original read fails.</exception>
    /// <remarks>The caller supplies an immutable prepared file; same-length external changes are not frozen.</remarks>
    private static async Task<string> HashCompleteAsync(Stream input, long length, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        const int blockBytes = 65536;
        var buffer = ArrayPool<byte>.Shared.Rent(blockBytes);
        try
        {
            using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
            var remaining = length;
            while (remaining > 0)
            {
                var count = (int)Math.Min(remaining, blockBytes);
                await input.ReadExactlyAsync(buffer.AsMemory(0, count), token).ConfigureAwait(false);
                token.ThrowIfCancellationRequested();
                hash.AppendData(buffer, 0, count);
                remaining -= count;
            }
            token.ThrowIfCancellationRequested();
            if (await input.ReadAsync(buffer.AsMemory(0, 1), token).ConfigureAwait(false) != 0 || input.Length != length)
            {
                throw new IOException("The prepared MIDI changed length while reading.");
            }
            token.ThrowIfCancellationRequested();
            return Convert.ToHexStringLower(hash.GetHashAndReset());
        }
        finally
        {
            ArrayPool<byte>.Shared.Return(buffer, clearArray: true);
        }
    }
}
