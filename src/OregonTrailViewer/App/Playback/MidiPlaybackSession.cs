using Microsoft.UI.Dispatching;
using Microsoft.UI.Xaml;
using OregonTrailViewer.Core;
using Slfx77.Multitool.Core.Playback;

namespace OregonTrailViewer;

/// <summary>Adapts OTV's existing MCI MIDI backend without claiming unsupported per-player volume or portable playback.</summary>
/// <remarks>The page owns this session, which owns its MCI player. Construction, commands and disposal require its UI dispatcher.</remarks>
internal sealed class MidiPlaybackSession : IPlaybackSession, IDisposable
{
    private readonly string _path;
    private readonly DispatcherQueue _dispatcher;
    private readonly McidiPlayer _player = new();
    private readonly DispatcherTimer _timer = new() { Interval = TimeSpan.FromMilliseconds(200) };
    private int _lengthMs;
    private bool _disposed;

    /// <summary>Prepares a selected MIDI source without opening or starting its native sequencer.</summary>
    public MidiPlaybackSession(string path, DispatcherQueue dispatcher)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(path);
        ArgumentNullException.ThrowIfNull(dispatcher);
        _path = path;
        _dispatcher = dispatcher;
        _timer.Tick += OnTick;
        Refresh();
    }

    /// <inheritdoc />
    public PlaybackSnapshot Snapshot { get; private set; } = PlaybackSnapshot.Empty;

    /// <inheritdoc />
    public event EventHandler? Changed;

    /// <summary>Continues an open sequence before its end, or opens the selected MIDI for initial playback and replay.</summary>
    public ValueTask PlayAsync(CancellationToken cancellationToken = default)
    {
        VerifyCommand(cancellationToken);
        var mode = _player.IsOpen ? _player.GetMode() : "stopped";
        if (mode != "playing")
        {
            // MCI seek changes paused mode to stopped while retaining the requested native position.
            if (_player.IsOpen && _lengthMs > 0 && _player.GetPositionMs() < _lengthMs)
            {
                _player.Resume();
            }
            else
            {
                _player.Play(_path);
                _lengthMs = Math.Max(0, _player.GetLengthMs());
            }
        }
        _timer.Start();
        Refresh();
        return ValueTask.CompletedTask;
    }

    /// <summary>Pauses the native sequence while retaining the current MCI position.</summary>
    public ValueTask PauseAsync(CancellationToken cancellationToken = default)
    {
        VerifyCommand(cancellationToken);
        _player.Pause();
        Refresh();
        return ValueTask.CompletedTask;
    }

    /// <summary>Closes the native sequence and resets its duration, preserving OTV's existing stop behavior.</summary>
    public ValueTask StopAsync(CancellationToken cancellationToken = default)
    {
        VerifyCommand(cancellationToken);
        _player.Stop();
        _lengthMs = 0;
        _timer.Stop();
        Refresh();
        return ValueTask.CompletedTask;
    }

    /// <summary>Seeks an open sequence using the existing backend's state-preserving seek operation.</summary>
    public ValueTask SeekAsync(TimeSpan position, CancellationToken cancellationToken = default)
    {
        VerifyCommand(cancellationToken);
        if (!_player.IsOpen || _lengthMs <= 0) throw new NotSupportedException("The MIDI timeline is not open.");
        _player.Seek((int)Math.Clamp(position.TotalMilliseconds, 0, _lengthMs));
        Refresh();
        return ValueTask.CompletedTask;
    }

    /// <summary>Rejects volume because the MCI sequencer does not expose a verified per-player volume control.</summary>
    public ValueTask SetVolumeAsync(double volume, CancellationToken cancellationToken = default)
    {
        VerifyCommand(cancellationToken);
        throw new NotSupportedException("MIDI playback does not support per-player volume.");
    }

    /// <summary>Stops observation and releases the owned native MCI player.</summary>
    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        _timer.Stop();
        _timer.Tick -= OnTick;
        _player.Dispose();
    }

    /// <summary>Validates lifetime, cancellation and thread ownership before a native command.</summary>
    private void VerifyCommand(CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        ObjectDisposedException.ThrowIf(_disposed, this);
        if (!_dispatcher.HasThreadAccess) throw new InvalidOperationException("MIDI playback requires the owning dispatcher.");
    }

    /// <summary>Samples the native sequencer and publishes failures without letting a timer exception escape.</summary>
    private void OnTick(object? sender, object args)
    {
        try { Refresh(); }
        catch (Exception ex)
        {
            _timer.Stop();
            Snapshot = Snapshot with { State = PlaybackState.Failed, Capabilities = PlaybackCapabilities.None, ErrorMessage = ex.Message };
            Changed?.Invoke(this, EventArgs.Empty);
        }
    }

    /// <summary>Publishes the active sequence's state and hides seek until MCI reports its timeline.</summary>
    private void Refresh()
    {
        if (_disposed) return;
        var mode = _player.IsOpen ? _player.GetMode() : "stopped";
        var state = mode switch { "playing" => PlaybackState.Playing, "paused" => PlaybackState.Paused, _ => PlaybackState.Stopped };
        var capabilities = PlaybackCapabilities.Play;
        if (_player.IsOpen)
        {
            capabilities |= PlaybackCapabilities.Pause | PlaybackCapabilities.Stop;
            if (_lengthMs > 0) capabilities |= PlaybackCapabilities.Seek;
        }
        var snapshot = new PlaybackSnapshot(state, capabilities,
            TimeSpan.FromMilliseconds(_player.IsOpen ? Math.Max(0, _player.GetPositionMs()) : 0),
            _lengthMs > 0 ? TimeSpan.FromMilliseconds(_lengthMs) : null);
        if (snapshot == Snapshot) return;
        Snapshot = snapshot;
        if (state == PlaybackState.Stopped) _timer.Stop();
        Changed?.Invoke(this, EventArgs.Empty);
    }
}
