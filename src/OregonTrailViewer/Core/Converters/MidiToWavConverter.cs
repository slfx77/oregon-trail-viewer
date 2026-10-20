using MeltySynth;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Operations;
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
        ConvertCore(node, outputRoot,
            () => MidiSoundBank.Load(new MidiRenderOptions(SoundFontPath: cache.GetOrCreate()), long.MaxValue, default).Bank, default);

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
        MidiFileSequencer sequencer;
        long frames;
        string output;
        try
        {
            var bank = loadBank();
            cancellationToken.ThrowIfCancellationRequested();
            var midi = ReadMidi(node, cancellationToken);
            sequencer = new MidiFileSequencer(new Synthesizer(bank, new SynthesizerSettings(SampleRate)));
            sequencer.Play(midi, false);
            frames = checked((long)Math.Ceiling(midi.Length.TotalSeconds * SampleRate));
            if (frames < 0 || frames > (uint.MaxValue - 36L) / 4)
                throw new InvalidDataException("Rendered MIDI exceeds the RIFF WAVE size limit.");
            var directory = Path.Combine(outputRoot, "audio");
            Directory.CreateDirectory(directory);
            output = Path.Combine(directory, Path.GetFileNameWithoutExtension(node.FilePath) + ".wav");
        }
        catch (Exception ex) when (ex is not OperationCanceledException && !ResourceContainer.HasPendingRetirement(ex))
        {
            return ConversionResult.Fail(node, ex.Message);
        }
        return PublishWave(node, output, sequencer, frames, cancellationToken: cancellationToken);
    }

    /// <summary>Publishes one prepared MIDI renderer through the shared stage with the converter's original ordinary-failure policy.</summary>
    /// <param name="node">The original MIDI entry retained in the result; no source ownership is transferred.</param>
    /// <param name="output">The caller-planned WAVE path, returned with its original relative or absolute spelling.</param>
    /// <param name="renderer">The independent managed renderer positioned at frame zero.</param>
    /// <param name="frames">The already validated complete-frame extent; PCM writing keeps the existing RIFF bound.</param>
    /// <param name="validateBeforePublish">Optional final validation after the output closes, borrowing Shared's existing publication hook.</param>
    /// <param name="cancellationToken">Cancels bounded synthesis and the last prepublication boundary.</param>
    /// <returns>The existing success or ordinary per-item failure result.</returns>
    /// <exception cref="OperationCanceledException">Cancellation prevents publication and retains the caller's token.</exception>
    /// <exception cref="AggregateException">Publication or generation and independent temporary cleanup both fail.</exception>
    /// <remarks>
    /// The existing synchronous compatibility API remains; batch calls keep their worker boundary, and shared
    /// stage continuations do not capture that context. Existing unmarked producer aggregates remain ordinary results. A new staging aggregate
    /// escapes so cleanup cannot erase the original failure or normalize a canceled attempt into an item failure.
    /// Marked input-retirement failures still propagate without releasing their independent source owners.
    /// </remarks>
    internal static ConversionResult PublishWave(ScanNode node, string output, IAudioRenderer renderer, long frames,
        Action? validateBeforePublish = null, CancellationToken cancellationToken = default)
    {
        Exception? generationFailure = null;
        try
        {
            StagedStreamExport.WriteGeneratedAsync(output, (stream, token) =>
            {
                try
                {
                    WriteWave(stream, renderer, frames, token);
                    return Task.CompletedTask;
                }
                catch (Exception failure)
                {
                    generationFailure = failure;
                    throw;
                }
            }, StagedStreamPublicationPolicy.Move, overwrite: true, validateBeforePublish: validateBeforePublish,
                cancellationToken: cancellationToken).GetAwaiter().GetResult();
            return ConversionResult.Ok(node, output);
        }
        catch (TaskCanceledException failure) when (cancellationToken.IsCancellationRequested &&
                                                    !ResourceContainer.HasPendingRetirement(failure))
        {
            // Keep this synchronous converter's own-token cancellation type across Shared's additional flush await.
            throw new OperationCanceledException(cancellationToken);
        }
        catch (Exception failure) when (failure is not OperationCanceledException &&
                                       !ResourceContainer.HasPendingRetirement(failure) &&
                                       (failure is not AggregateException || ReferenceEquals(failure, generationFailure)))
        {
            return ConversionResult.Fail(node, failure.Message);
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
    /// <param name="stream">The borrowed writable output, flushed only after every requested frame succeeds.</param>
    /// <param name="renderer">The independently positioned renderer whose state advances in bounded blocks.</param>
    /// <param name="frames">The nonnegative frame count whose complete payload fits the RIFF size field.</param>
    /// <param name="cancellationToken">Cancels synthesis and writes while preserving the caller's token.</param>
    /// <exception cref="ArgumentOutOfRangeException">The requested frame count exceeds the RIFF bounds.</exception>
    /// <exception cref="OperationCanceledException">The caller cancels before generation completes.</exception>
    /// <remarks>Incomplete output remains with the publication owner; it is not flushed after a producer failure.</remarks>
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
        }
        stream.Flush();
    }
}
