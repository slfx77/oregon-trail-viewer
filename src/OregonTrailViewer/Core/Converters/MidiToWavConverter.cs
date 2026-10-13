using MeltySynth;
using OregonTrailViewer.Core.Dls;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Media.Audio;

namespace OregonTrailViewer.Core.Converters;

/// <summary>Renders MIDI to stereo PCM using bounded sample buffers and a caller-selected bank.</summary>
public static class MidiToWavConverter
{
    private const int SampleRate = 44100;
    internal const int BlockFrames = MidiPcmSource.BlockFrames;

    /// <summary>Renders with the local Windows bank, preserving the GUI's default behavior.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, new MidiRenderOptions());

    internal static ConversionResult Convert(ScanNode node, string outputRoot, SoundFontCache cache) =>
        ConvertCore(node, outputRoot, () => new SoundFont(cache.GetOrCreate()), default);

    /// <summary>Renders with an explicit SF2 or DLS bank; cancellation leaves no incomplete WAV.</summary>
    public static ConversionResult Convert(ScanNode node, string outputRoot, MidiRenderOptions options,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(options);
        if (options.SoundFontPath is not null && options.DlsPath is not null)
            throw new ArgumentException("Specify either a SoundFont or a DLS bank, not both.", nameof(options));
        return ConvertCore(node, outputRoot, () => LoadBank(options), cancellationToken);
    }

    private static SoundFont LoadBank(MidiRenderOptions options)
    {
        if (options.SoundFontPath is { } sf2) return new SoundFont(sf2);
        if (options.DlsPath is { } dls)
        {
            var bytes = DlsToSf2Converter.Convert(DownloadableSounds.Load(dls));
            using var stream = new MemoryStream(bytes, false);
            return new SoundFont(stream);
        }
        if (!OperatingSystem.IsWindows())
            throw new InvalidOperationException("MIDI rendering requires --soundfont <bank.sf2> or --dls <bank.dls> on this platform.");
        return new SoundFont(SoundFontCache.DefaultInstance.GetOrCreate());
    }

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
            var midi = new MidiFile(node.FilePath);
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
        catch (Exception ex) when (ex is not OperationCanceledException)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
        finally
        {
            if (temporary is not null && File.Exists(temporary)) File.Delete(temporary);
        }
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
