using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Adapts one completed Oregon source tree to shared checks without owning preview focus or source lifetime.</summary>
/// <remarks>Topology is fixed at attachment. Source refresh creates new nodes and a new adapter; expansion is only presentation.</remarks>
public sealed class ScanCheckSelection
{
    /// <summary>Maps opaque checked identities back to the captured original catalog entries.</summary>
    private readonly Dictionary<string, AssetCatalogEntry> _originals = new(StringComparer.Ordinal);
    private readonly Dictionary<ScanNode, AssetCatalogEntry> _entries = new(ReferenceEqualityComparer.Instance);

    /// <summary>Attaches the completed catalog supplied by this exact source opening.</summary>
    /// <param name="snapshot">The source opening retained by the caller while this adapter is constructed.</param>
    /// <param name="content">The source's completed catalog and tree from the same scan.</param>
    private ScanCheckSelection(BrowserSnapshot snapshot, ExploreContent content)
    {
        Content = content;
        foreach (var entry in content.Catalog)
        {
            _originals.Add(entry.Id, entry);
            if (entry.ConvertibleNode is { } convertible) _entries.Add(convertible, entry);
        }
        foreach (var node in content.Scan.Root.Descendants().Prepend(content.Scan.Root))
        {
            if (node.RawOriginal is { } original) _entries.Add(node, original);
            node.IsChecked = false;
        }
        Checks = new AssetCheckSelection<ScanNode>(snapshot, [content.Scan.Root], static node => node.Children,
            node => _entries.TryGetValue(node, out var entry) ? new AssetReference(snapshot.Source.Id, entry.Id) : null);
        Checks.Changed += OnChecksChanged;
    }

    /// <summary>Gets the completed original catalog and tree, independently of visual sort order.</summary>
    public ExploreContent Content { get; }

    /// <summary>Gets the actual shared controller; its change notifications expose committed batch state.</summary>
    public AssetCheckSelection<ScanNode> Checks { get; }

    /// <summary>Loads the complete tree from the exact retained source rather than accepting a foreign scan.</summary>
    /// <param name="snapshot">The window's source opening. No new browser session is created.</param>
    /// <param name="cancellationToken">Cancels this attachment without changing another source opening.</param>
    /// <returns>An initially unchecked adapter for this source's fixed tree.</returns>
    public static async Task<ScanCheckSelection> CreateAsync(BrowserSnapshot snapshot,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(snapshot);
        cancellationToken.ThrowIfCancellationRequested();
        if (snapshot.Source is not OregonAssetSource source)
            throw new ArgumentException("Selection requires an Oregon source catalog.", nameof(snapshot));
        await using var lease = snapshot.AcquireLease();
        var content = await source.LoadAsync(snapshot.CancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        snapshot.CancellationToken.ThrowIfCancellationRequested();
        return new ScanCheckSelection(snapshot, content);
    }

    /// <summary>Rejects delayed check or preview events from retired, foreign or late-discovered nodes.</summary>
    /// <param name="currentSnapshot">The window's published source opening, or null when none is current.</param>
    /// <param name="node">The exact object carried by the view event.</param>
    /// <returns>Whether this active fixed tree contains the node; false when no snapshot is current.</returns>
    /// <exception cref="ArgumentNullException">
    /// <paramref name="node"/> is null and <paramref name="currentSnapshot"/> is this active snapshot.
    /// </exception>
    public bool ContainsCurrentNode(BrowserSnapshot? currentSnapshot, ScanNode node) =>
        currentSnapshot is not null && ReferenceEquals(currentSnapshot, Checks.Snapshot) &&
        !currentSnapshot.CancellationToken.IsCancellationRequested && Checks.ContainsNode(node);

    /// <summary>Captures checked conversion nodes in tree order, preserving each catalog resource language.</summary>
    /// <param name="currentSnapshot">The exact source opening already retained by the conversion caller.</param>
    /// <returns>A stable node list independent of later check changes or source replacement.</returns>
    public IReadOnlyList<ScanNode> CaptureSelected(BrowserSnapshot currentSnapshot) =>
        Array.AsReadOnly(CaptureOriginals(currentSnapshot).Select(entry => entry.ConvertibleNode).OfType<ScanNode>().ToArray());

    /// <summary>Captures every checked original in tree order, including nonconvertible and filtered entries.</summary>
    public IReadOnlyList<AssetCatalogEntry> CaptureOriginals(BrowserSnapshot currentSnapshot) =>
        Array.AsReadOnly(Checks.CaptureSelected(currentSnapshot).Select(identity => _originals[identity.Path]).ToArray());

    internal AssetCatalogEntry? FindOriginal(ScanNode node) => _entries.GetValueOrDefault(node);

    internal bool HasCheckedConversions => _entries.Keys.Any(static node => node.IsConvertible && node.IsChecked == true);

    /// <summary>Mirrors only final changed states into existing one-way native checkbox bindings.</summary>
    /// <param name="sender">The attached shared controller.</param>
    /// <param name="args">The coherent changed-only batch, including aggregated containers.</param>
    private static void OnChecksChanged(object? sender, AssetChecksChangedEventArgs<ScanNode> args)
    {
        foreach (var change in args.Changes) change.Node.IsChecked = change.IsChecked;
    }
}
