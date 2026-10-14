using MeltySynth;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Media.Audio;

namespace OregonTrailViewer.Core.Converters;

/// <summary>Renders MIDI to stereo PCM using bounded sample buffers and a caller-selected bank.</summary>
public static class MidiToWavConverter
{
    private const int SampleRate = 44100;
    internal const int BlockFrames = MidiPcmSource.BlockFrames;

    /// <summary>Renders with the local Windows bank, preserving the GUI's default behavior.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, new MidiRenderOptions());

    /// <summary>Retains the explicit cache adapter used by existing Windows-bank callers.</summary>
    /// <param name="node">The original MIDI node.</param>
    /// <param name="outputRoot">The destination root used by the existing WAV layout.</param>
    /// <param name="cache">The caller-selected bank cache.</param>
    /// <returns>The original single-item conversion result.</returns>
    internal static ConversionResult Convert(ScanNode node, string outputRoot, SoundFontCache cache) =>
        ConvertCore(node, outputRoot, () => new SoundFont(cache.GetOrCreate()), default);

    /// <summary>Renders with an explicit SF2 or DLS bank; cancellation leaves no incomplete WAV.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot, MidiRenderOptions options,
        CancellationToken cancellationToken = default)
    {
        MidiSoundBank.ValidateOptions(options);
        return ConvertCore(node, outputRoot,
            () => MidiSoundBank.Load(options, long.MaxValue, cancellationToken).Bank, cancellationToken);
    }

    /// <summary>Renders one MIDI with an execution-owned bank and an independent synthesizer.</summary>
    /// <param name="node">The original MIDI node.</param>
    /// <param name="outputRoot">The existing staging or destination root.</param>
    /// <param name="options">The original selection, validated as with the public overload.</param>
    /// <param name="loadBank">The cached parsed bank or its original preparation failure.</param>
    /// <param name="cancellationToken">Cancels synthesis and output publication.</param>
    /// <returns>The original per-item result, including ordinary bank failures.</returns>
    internal static ConversionResult Convert(ScanNode node, string outputRoot, MidiRenderOptions options,
        Func<SoundFont> loadBank, CancellationToken cancellationToken)
    {
        MidiSoundBank.ValidateOptions(options);
        ArgumentNullException.ThrowIfNull(loadBank);
        return ConvertCore(node, outputRoot, loadBank, cancellationToken);
    }

    /// <summary>Stages bounded PCM and publishes a complete WAV, preserving expected per-item failures.</summary>
    /// <param name="node">The original MIDI source whose events are parsed independently.</param>
    /// <param name="outputRoot">The destination root containing the established audio subdirectory.</param>
    /// <param name="loadBank">A private parsed bank provider; synth state is never shared between items.</param>
    /// <param name="cancellationToken">Cancellation checked before work and during sample rendering.</param>
    /// <returns>The successful WAV path or an ordinary conversion failure.</returns>
    private static ConversionResult ConvertCore(ScanNode node, string outputRoot, Func<SoundFont> loadBank,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();
        if (node.Kind != NodeKind.LooseMid) return ConversionResult.Fail(node, "Not a MIDI file");
        string? temporary = null;
        try
        {
            var bank = loadBank();
            cancellationToken.ThrowIfCancellationRequested();
            var midi = ReadMidi(node, cancellationToken);
            var sequencer = new MidiFileSequencer(new Synthesizer(bank, new SynthesizerSettings(SampleRate)));
            sequencer.Play(midi, false);
            var frames = checked((long)Math.Ceiling(midi.Length.TotalSeconds * SampleRate));
            if (frames < 0 || frames > (uint.MaxValue - 36L) / 4)
                throw new InvalidDataException("Rendered MIDI exceeds the RIFF WAVE size limit.");
            var directory = Path.Combine(outputRoot, "audio");
            Directory.CreateDirectory(directory);
            var output = Path.Combine(directory, Path.GetFileNameWithoutExtension(node.FilePath) + ".wav");
            temporary = output + "." + Guid.NewGuid().ToString("N") + ".tmp";
            using (var stream = new FileStream(temporary, FileMode.CreateNew, FileAccess.Write))
                WriteWave(stream, sequencer, frames, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            File.Move(temporary, output, true);
            return ConversionResult.Ok(node, output);
        }
        catch (Exception ex) when (ex is not OperationCanceledException && !ResourceContainer.HasPendingRetirement(ex))
        {
            return ConversionResult.Fail(node, ex.Message);
        }
        finally
        {
            if (temporary is not null && File.Exists(temporary)) File.Delete(temporary);
        }
    }

    /// <summary>Parses one independent cursor without reopening the path of a retained loose MIDI.</summary>
    /// <param name="node">The original MIDI occurrence, borrowing its source's retained input when attached.</param>
    /// <param name="cancellationToken">Cancels cursor admission, synchronous parser reads and publication.</param>
    /// <returns>The privately parsed event sequence after both temporary cursors close.</returns>
    private static MidiFile ReadMidi(ScanNode node, CancellationToken cancellationToken)
    {
        using var input = node.OpenLooseRead(cancellationToken);
        using var cursor = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
        var midi = new MidiFile(cursor);
        cancellationToken.ThrowIfCancellationRequested();
        return midi;
    }

    /// <summary>Streams interleaved PCM while retaining at most one block of rendered samples.</summary>
    internal static void WriteWave(Stream stream, IAudioRenderer renderer, long frames, CancellationToken cancellationToken)
    {
        if (frames < 0 || frames > (uint.MaxValue - 36L) / 4) throw new ArgumentOutOfRangeException(nameof(frames));
        var source = new MidiPcmSource(renderer, frames);
        try
        {
            WaveExporter.WritePcm16Async(source, stream, frames, Pcm16Quantization.Truncate32767, cancellationToken)
                .GetAwaiter().GetResult();
        }
        catch (TaskCanceledException) when (cancellationToken.IsCancellationRequested)
        {
            // Preserve this synchronous converter's original cancellation exception contract.
            throw new OperationCanceledException(cancellationToken);
        }
        finally
        {
            source.DisposeAsync().AsTask().GetAwaiter().GetResult();
            stream.Flush();
        }
    }
}
