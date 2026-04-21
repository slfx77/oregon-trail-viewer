using System.Globalization;
using System.Runtime.InteropServices;
using System.Text;

namespace OregonTrailViewer.Core;

public sealed class McidiPlayer : IDisposable
{
    private string? _alias;
    private bool _disposed;

    public bool IsOpen => _alias is not null;

    public string? CurrentFilePath { get; private set; }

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

    public void Resume()
    {
        if (_alias is null) return;
        _ = mciSendStringW($"resume {_alias}", null, 0, IntPtr.Zero);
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

    public int GetPositionMs() => QueryInt("position");

    public int GetLengthMs() => QueryInt("length");

    public string GetMode() => QueryString("mode");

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

    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        Stop();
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
        var buffer = new StringBuilder(128);
        var rc = mciSendStringW($"status {_alias} {what}", buffer, (uint)buffer.Capacity, IntPtr.Zero);
        return rc == 0 ? buffer.ToString() : string.Empty;
    }

    private static void Send(string command)
    {
        var buffer = new StringBuilder(256);
        var result = mciSendStringW(command, buffer, (uint)buffer.Capacity, IntPtr.Zero);
        if (result != 0)
        {
            var error = new StringBuilder(256);
            _ = mciGetErrorStringW(result, error, (uint)error.Capacity);
            throw new InvalidOperationException(
                $"MCI command '{command}' failed (0x{result:X8}): {error}");
        }
    }

    [DllImport("winmm.dll", EntryPoint = "mciSendStringW", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern uint mciSendStringW(string command, StringBuilder? returnBuffer, uint returnLength, IntPtr hwndCallback);

    [DllImport("winmm.dll", EntryPoint = "mciGetErrorStringW", CharSet = CharSet.Unicode)]
    private static extern int mciGetErrorStringW(uint error, StringBuilder buffer, uint length);
}
