using System.Globalization;
using System.Runtime.InteropServices;

namespace OregonTrailViewer.Core;

public sealed class McidiPlayer : IDisposable
{
    private string? _alias;
    private bool _disposed;

    public bool IsOpen => _alias is not null;

    public string? CurrentFilePath { get; private set; }

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        Stop();
    }

    public void Play(string filePath)
    {
        ArgumentException.ThrowIfNullOrEmpty(filePath);
        ObjectDisposedException.ThrowIf(_disposed, this);

        Stop();

        var alias = "otv_midi_" + Guid.NewGuid().ToString("N")[..8];
        Send($"open \"{filePath}\" type sequencer alias {alias}");
        _alias = alias;
        CurrentFilePath = filePath;

        Send($"set {alias} time format milliseconds");
        Send($"play {alias}");
    }

    public void Pause()
    {
        if (_alias is null) return;
        _ = mciSendStringW($"pause {_alias}", null, 0, IntPtr.Zero);
    }

    /// <summary>Continues the open sequencer from its paused position using its supported play command.</summary>
    /// <exception cref="InvalidOperationException">The native sequencer rejects the playback command.</exception>
    public void Resume()
    {
        if (_alias is null) return;
        Send($"play {_alias}");
    }

    public void Seek(int ms)
    {
        if (_alias is null) return;
        var clamped = Math.Max(0, ms);
        var wasPlaying = GetMode() == "playing";
        _ = mciSendStringW($"seek {_alias} to {clamped}", null, 0, IntPtr.Zero);
        if (wasPlaying)
        {
            _ = mciSendStringW($"play {_alias}", null, 0, IntPtr.Zero);
        }
    }

    public int GetPositionMs()
    {
        return QueryInt("position");
    }

    public int GetLengthMs()
    {
        return QueryInt("length");
    }

    public string GetMode()
    {
        return QueryString("mode");
    }

    public void Stop()
    {
        if (_alias is null) return;
        try
        {
            _ = mciSendStringW($"stop {_alias}", null, 0, IntPtr.Zero);
            _ = mciSendStringW($"close {_alias}", null, 0, IntPtr.Zero);
        }
        catch
        {
            // Best-effort cleanup
        }

        _alias = null;
        CurrentFilePath = null;
    }

    private int QueryInt(string what)
    {
        var text = QueryString(what);
        return int.TryParse(text, NumberStyles.Integer, CultureInfo.InvariantCulture, out var value)
            ? value
            : 0;
    }

    private string QueryString(string what)
    {
        if (_alias is null) return string.Empty;
        var buffer = new char[128];
        var rc = mciSendStringW($"status {_alias} {what}", buffer, (uint)buffer.Length, IntPtr.Zero);
        return rc == 0 ? NullTerminatedString(buffer) : string.Empty;
    }

    private static void Send(string command)
    {
        var buffer = new char[256];
        var result = mciSendStringW(command, buffer, (uint)buffer.Length, IntPtr.Zero);
        if (result != 0)
        {
            var error = new char[256];
            _ = mciGetErrorStringW(result, error, (uint)error.Length);
            throw new InvalidOperationException(
                $"MCI command '{command}' failed (0x{result:X8}): {NullTerminatedString(error)}");
        }
    }

    private static string NullTerminatedString(char[] buffer)
    {
        var end = Array.IndexOf(buffer, '\0');
        return new string(buffer, 0, end < 0 ? buffer.Length : end);
    }

    [DllImport("winmm.dll", EntryPoint = "mciSendStringW", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern uint mciSendStringW(string command, [Out] char[]? returnBuffer, uint returnLength,
        IntPtr hwndCallback);

    [DllImport("winmm.dll", EntryPoint = "mciGetErrorStringW", CharSet = CharSet.Unicode)]
    private static extern int mciGetErrorStringW(uint error, [Out] char[] buffer, uint length);
}
