using Slfx77.Multitool.Core.Assets;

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
        : this(entry, sourceRoot, outputRoot, overwrite, null)
    {
    }

    /// <summary>Retains the source already leased by a GUI job while preserving the public path-based request contract.</summary>
    /// <param name="entry">The exact catalog occurrence selected before admission.</param>
    /// <param name="sourceRoot">The original source root used for output naming.</param>
    /// <param name="outputRoot">The selected output directory.</param>
    /// <param name="overwrite">Whether existing outputs may be replaced.</param>
    /// <param name="source">The borrowed source retained by the job's existing lease, or null for direct path reads.</param>
    internal AssetExtractionRequest(AssetCatalogEntry entry, string sourceRoot, string outputRoot, bool overwrite,
        IAssetSource? source)
    {
        ArgumentNullException.ThrowIfNull(entry);
        Entry = entry;
        SourceRoot = Path.GetFullPath(sourceRoot);
        OutputRoot = Path.GetFullPath(outputRoot);
        Overwrite = overwrite;
        Source = source;
    }

    /// <summary>The original borrowed source; this request never acquires or retires its lease.</summary>
    internal IAssetSource? Source { get; }

    /// <summary>Gets the unchanged original catalog entry, including its exact resource identity.</summary>
    public AssetCatalogEntry Entry { get; }

    /// <summary>Gets the absolute source root captured before execution.</summary>
    public string SourceRoot { get; }

    /// <summary>Gets the absolute output directory captured before execution.</summary>
    public string OutputRoot { get; }

    /// <summary>Gets whether the caller explicitly requested replacement of an existing output.</summary>
    public bool Overwrite { get; }
}
