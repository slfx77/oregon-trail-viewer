using OregonTrailViewer.Core.Browsing;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Holds a failed input prerequisite until explicitly released and observes source-last retirement.</summary>
/// <param name="source">The command's already admitted source, which must stay open before this prerequisite retires.</param>
/// <param name="token">The fixture's live cancellation token.</param>
internal sealed class CliSourceRetirementProbe(OregonAssetSource source, CancellationToken token) : IAsyncDisposable
{
    /// <summary>Whether the next explicit cleanup attempt must fail.</summary>
    internal bool BlockCleanup { get; set; } = true;

    /// <summary>The number of actual attempts made on this original prerequisite.</summary>
    internal int Attempts { get; private set; }

    /// <summary>Whether source admission stayed open throughout every prerequisite retirement attempt.</summary>
    internal bool SourceStayedOpen { get; private set; } = true;

    /// <summary>Checks original source lifetime, then either reports the pending failure or completes retirement.</summary>
    /// <returns>An independent cleanup failure while blocked, or successful explicit retirement.</returns>
    public ValueTask DisposeAsync()
    {
        Attempts++;
        try { SourceStayedOpen &= source.LoadAsync(token).IsCompletedSuccessfully; }
        catch (ObjectDisposedException) { SourceStayedOpen = false; }
        return BlockCleanup ? ValueTask.FromException(new IOException("The original input is still retiring."))
            : ValueTask.CompletedTask;
    }
}
