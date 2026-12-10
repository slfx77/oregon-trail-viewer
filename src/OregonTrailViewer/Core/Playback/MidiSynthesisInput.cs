using MeltySynth;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Captures parsed MIDI and its exact admitted sound bank for independent playback, replay and analysis cursors.</summary>
/// <remarks>
/// Encoded admission is limited to 16 MiB of MIDI and 512 MiB of bank data. MeltySynth and the existing DLS converter
/// still parse complete inputs and may allocate larger decoded representations. Synthesis uses bounded buffers. Parsing runs off the UI thread and observes cancellation through borrowed parser reads.
/// </remarks>
internal sealed class MidiSynthesisInput
{
    private readonly SoundFont _bank;
    private readonly MidiFile _midi;

    /// <summary>Retains private parsed content after admission.</summary>
    /// <param name="bank">The privately retained parsed bank.</param>
    /// <param name="midi">The privately retained event sequence.</param>
    private MidiSynthesisInput(SoundFont bank, MidiFile midi)
    {
        _bank = bank;
        _midi = midi;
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
        return await Task.Run(() =>
        {
            var bank = MidiSoundBank.Load(options, 512 * 1024 * 1024, cancellationToken);
            return Parse(input, length, bank, cancellationToken);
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
        return ValueTask.FromResult<IAudioSource>(new MidiPcmSource(sequencer, Frames));
    }

    /// <summary>Parses the retained MIDI handle.</summary>
    /// <param name="input">The read-shared prepared file, retained until parsing and bank admission finish.</param>
    /// <param name="length">The complete encoded extent admitted before bank preparation.</param>
    /// <param name="bank">The privately parsed sound bank.</param>
    /// <param name="token">Cancellation checked around synchronous parsing.</param>
    /// <returns>Parsed content for independent MIDI cursors.</returns>
    private static MidiSynthesisInput Parse(Stream input, long length, MidiSoundBank bank,
        CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        using var midiStream = new BorrowedReadOnlyRangeStream(input, 0, length, token);
        // The borrowed cursor restores the file position after each read; buffer the parser's small reads.
        using var buffered = new BufferedStream(midiStream, 65536);
        var midi = new MidiFile(buffered);
        token.ThrowIfCancellationRequested();
        return new MidiSynthesisInput(bank.Bank, midi);
    }
}
