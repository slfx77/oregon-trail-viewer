namespace OregonTrailViewer.Core.Converters;

/// <summary>Deletes one private conversion directory on a worker; its Shared owner records successful retirement.</summary>
/// <param name="path">The generated staging directory, never an installed output directory.</param>
/// <param name="deleteDirectory">The directory deletion operation, or null for ordinary recursive deletion.</param>
internal sealed class BatchConversionStage(string path, Action<string>? deleteDirectory) : IAsyncDisposable
{
    /// <summary>Attempts uncanceled cleanup off the caller's context, including explicit GUI retries.</summary>
    /// <returns>Completion after deletion; a failure leaves this same directory available to its Shared retry owner.</returns>
    public ValueTask DisposeAsync() => new(Task.Run(() =>
    {
        try
        {
            if (deleteDirectory is null) Directory.Delete(path, true);
            else deleteDirectory(path);
        }
        catch (DirectoryNotFoundException) when (!Directory.Exists(path))
        {
            // An already-absent private stage has no remaining storage to retire.
        }
    }));
}
