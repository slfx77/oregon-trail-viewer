using Slfx77.Multitool.Core.Browsing;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Owns the source generation shared by this window's metadata and asset views.</summary>
public sealed class ExploreWorkspace : IAsyncDisposable
{
    private readonly SemaphoreSlim _changes = new(1, 1);
    private bool _disposed;
    public BrowserSession Session { get; } = new();
    public string? Input { get; private set; }
    public event EventHandler? Changed;

    public async Task OpenAsync(string input, bool refresh = false, CancellationToken cancellationToken = default)
    {
        var full = Path.TrimEndingDirectorySeparator(Path.GetFullPath(input));
        await _changes.WaitAsync(cancellationToken);
        try
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            if (!refresh && string.Equals(Input, full, OperatingSystem.IsWindows() ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal)) return;
            var source = new OregonAssetSource(full);
            try { await Session.ReplaceAsync(source, cancellationToken); }
            catch
            {
                if (!ReferenceEquals(Session.Current?.Source, source)) await source.DisposeAsync();
                throw;
            }
            finally
            {
                if (ReferenceEquals(Session.Current?.Source, source))
                {
                    Input = full;
                    Changed?.Invoke(this, EventArgs.Empty);
                }
            }
        }
        finally { _changes.Release(); }
    }

    public async ValueTask DisposeAsync()
    {
        await _changes.WaitAsync();
        try
        {
            if (_disposed) return;
            _disposed = true;
            await Session.DisposeAsync();
        }
        finally { _changes.Release(); }
    }
}
