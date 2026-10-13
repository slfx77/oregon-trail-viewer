using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Core.Operations;

/// <summary>Captures one complete conversion batch without changing node identity or converter policy.</summary>
/// <remarks>
/// Selection membership is copied, including repeated references. The existing converter filters and deduplicates it.
/// Nodes and their decoding metadata are borrowed and must remain valid and fixed until execution finishes; checkbox
/// changes do not affect the captured selection. GUI callers retain the source lease for the entire operation.
/// </remarks>
public sealed class BatchConversionRequest
{
    /// <summary>Copies a finite selection and captures output and source roots against the current directory.</summary>
    /// <param name="selected">The original selected nodes, independent of their checkbox state.</param>
    /// <param name="outputRoot">The caller-selected output directory, resolved once to an absolute path.</param>
    /// <param name="options">Immutable overwrite and MIDI options with a source root resolved once to an absolute path.</param>
    /// <param name="progress">The original progress sink, retained without changing its dispatch behavior.</param>
    /// <exception cref="ArgumentNullException">The selection, options, or either path is null.</exception>
    /// <exception cref="ArgumentException">Either path cannot be resolved to an absolute path.</exception>
    public BatchConversionRequest(IEnumerable<ScanNode> selected, string outputRoot, ConversionOptions options,
        IProgress<ConversionProgress>? progress = null)
    {
        ArgumentNullException.ThrowIfNull(selected);
        ArgumentNullException.ThrowIfNull(options);
        OutputRoot = Path.GetFullPath(outputRoot);
        Options = options with { SourceRoot = Path.GetFullPath(options.SourceRoot) };
        Selected = Array.AsReadOnly(selected.ToArray());
        Progress = progress;
    }

    /// <summary>Gets the independent, read-only membership snapshot containing the original node references.</summary>
    public IReadOnlyList<ScanNode> Selected { get; }

    /// <summary>Gets the absolute output directory captured before execution.</summary>
    public string OutputRoot { get; }

    /// <summary>Gets the immutable conversion options with the captured absolute source root.</summary>
    public ConversionOptions Options { get; }

    /// <summary>Gets the borrowed progress sink, or null when the caller does not observe progress.</summary>
    public IProgress<ConversionProgress>? Progress { get; }
}
