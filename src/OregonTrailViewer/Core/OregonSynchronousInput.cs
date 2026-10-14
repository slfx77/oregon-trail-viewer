namespace OregonTrailViewer.Core;

/// <summary>Preserves synchronous resource-module retirement inside the existing ordered async owner.</summary>
/// <param name="source">The original owner, retained until its Dispose succeeds.</param>
internal sealed class OregonSynchronousInput(IDisposable source) : IAsyncDisposable
{
    /// <summary>Completes the source's unchanged synchronous disposal before reporting success.</summary>
    /// <returns>A completed awaitable after successful disposal.</returns>
    public ValueTask DisposeAsync()
    {
        source.Dispose();
        return ValueTask.CompletedTask;
    }
}
