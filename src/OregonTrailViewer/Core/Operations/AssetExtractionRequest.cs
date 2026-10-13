namespace OregonTrailViewer.Core.Operations;

/// <summary>Captures one original catalog entry and the caller's extraction destination policy.</summary>
/// <remarks>
/// The original entry is retained without cloning or replacing its resource identity. GUI callers verify exact
/// catalog membership before admission and retain the source lease until execution finishes. This request neither
/// owns the source nor links execution to preview selection or source-replacement cancellation.
/// </remarks>
public sealed class AssetExtractionRequest
{
    /// <summary>Captures the original entry and resolves both roots against the current directory.</summary>
    /// <param name="entry">The exact original catalog entry selected for extraction.</param>
    /// <param name="sourceRoot">The opened source root used by the existing output naming policy.</param>
    /// <param name="outputRoot">The caller-selected extraction directory.</param>
    /// <param name="overwrite">Whether the caller explicitly permits replacing an existing output.</param>
    /// <exception cref="ArgumentNullException">The entry or either path is null.</exception>
    /// <exception cref="ArgumentException">Either path cannot be resolved to an absolute path.</exception>
    public AssetExtractionRequest(AssetCatalogEntry entry, string sourceRoot, string outputRoot, bool overwrite = false)
    {
        ArgumentNullException.ThrowIfNull(entry);
        Entry = entry;
        SourceRoot = Path.GetFullPath(sourceRoot);
        OutputRoot = Path.GetFullPath(outputRoot);
        Overwrite = overwrite;
    }

    /// <summary>Gets the unchanged original catalog entry, including its exact resource identity.</summary>
    public AssetCatalogEntry Entry { get; }

    /// <summary>Gets the absolute source root captured before execution.</summary>
    public string SourceRoot { get; }

    /// <summary>Gets the absolute output directory captured before execution.</summary>
    public string OutputRoot { get; }

    /// <summary>Gets whether the caller explicitly requested replacement of an existing output.</summary>
    public bool Overwrite { get; }
}
