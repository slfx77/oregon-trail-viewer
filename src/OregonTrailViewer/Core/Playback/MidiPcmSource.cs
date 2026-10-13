using MeltySynth;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Adapts an exclusively positioned MeltySynth renderer to bounded normalized stereo PCM.</summary>
/// <remarks>Callers serialize reads. The managed renderer owns no native handles; parsed MIDI and bank data remain shared and immutable.</remarks>
internal sealed class MidiPcmSource : IAudioSource, IAudioAnalysisIdentityProvider
{
    internal const int BlockFrames = 4096;
    private readonly IAudioRenderer _renderer;
    private readonly AudioWaveformCacheKey? _identity;
    private readonly float[] _left = new float[BlockFrames];
    private readonly float[] _right = new float[BlockFrames];
    private long _position;
    private bool _disposed;

    /// <summary>Owns one renderer positioned at zero, without adding a release tail or changing synthesizer defaults.</summary>
    /// <param name="renderer">An independent renderer that no other cursor advances.</param>
    /// <param name="frames">The exact nonnegative source extent, excluding a synthetic release tail.</param>
    /// <param name="identity">Actual bank, MIDI, renderer and settings identity; null disables persisted analysis.</param>
    internal MidiPcmSource(IAudioRenderer renderer, long frames, AudioWaveformCacheKey? identity = null)
    {
        ArgumentNullException.ThrowIfNull(renderer);
        ArgumentOutOfRangeException.ThrowIfNegative(frames);
        _renderer = renderer;
        FrameCount = frames;
        _identity = identity;
    }

    /// <summary>The application's established synthesis rate.</summary>
    public int SampleRate => 44100;
    /// <summary>Left and right interleaved channels.</summary>
    public int Channels => 2;
    /// <summary>The original MIDI duration rounded up to complete synthesis frames.</summary>
    public long? FrameCount { get; }

    /// <summary>Renders at most 4,096 complete frames into the borrowed interleaved destination.</summary>
    /// <param name="samples">A positive destination containing an integral number of stereo frames.</param>
    /// <param name="cancellationToken">Cancels before the next bounded synchronous renderer call.</param>
    /// <returns>The interleaved sample count, or zero at the declared endpoint.</returns>
    public ValueTask<int> ReadAsync(Memory<float> samples, CancellationToken cancellationToken = default)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        cancellationToken.ThrowIfCancellationRequested();
        if (samples.Length == 0 || samples.Length % Channels != 0)
            throw new ArgumentException("A MIDI read requires complete stereo frames.", nameof(samples));
        var frames = (int)Math.Min(Math.Min(samples.Length / Channels, BlockFrames), FrameCount!.Value - _position);
        if (frames == 0) return ValueTask.FromResult(0);
        _renderer.Render(_left.AsSpan(0, frames), _right.AsSpan(0, frames));
        var output = samples.Span;
        for (var index = 0; index < frames; index++)
        {
            output[index * 2] = _left[index];
            output[index * 2 + 1] = _right[index];
        }
        _position += frames;
        return ValueTask.FromResult(frames * Channels);
    }

    /// <summary>Returns admitted content and synthesis identity without advancing the renderer.</summary>
    public ValueTask<AudioWaveformCacheKey?> GetAnalysisIdentityAsync(CancellationToken cancellationToken = default)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        cancellationToken.ThrowIfCancellationRequested();
        return ValueTask.FromResult(_identity);
    }

    /// <summary>Rejects further rendering; the managed synthesizer has no external resource to drain.</summary>
    public ValueTask DisposeAsync()
    {
        _disposed = true;
        return ValueTask.CompletedTask;
    }
}
