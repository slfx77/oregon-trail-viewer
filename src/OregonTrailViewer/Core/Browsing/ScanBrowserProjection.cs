using System.Collections.ObjectModel;
using System.Collections.Specialized;
using System.Globalization;
using Slfx77.Multitool.Core.Browsing;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Filters the original scan tree without changing export checks, native expansion or source ownership.</summary>
/// <remarks>The presentation thread owns this adapter. Its caller retires it before replacing the source owner.</remarks>
public sealed class ScanBrowserProjection : IDisposable
{
    private readonly BrowserFilterController<ScanNode> _filter;
    private Dictionary<ScanNode, ScanNode[]> _children = new(ReferenceEqualityComparer.Instance);
    private readonly HashSet<ScanNode> _visible = new(ReferenceEqualityComparer.Instance);
    private bool _updating;
    private bool _projectionChanged;
    private bool _disposed;

    /// <summary>Creates an empty shared hierarchy projection whose expansion remains with the native tree.</summary>
    public ScanBrowserProjection()
    {
        _filter = new BrowserFilterController<ScanNode>(SearchFields, node => _children[node], static _ => true);
        _filter.SetFilter(string.Empty, Admits);
        ((INotifyCollectionChanged)_filter.VisibleItems).CollectionChanged += OnVisibleItemsChanged;
        Types.Changed += OnTypesChanged;
    }

    /// <summary>The current leaf kinds and their visibility decisions, independent of category export actions.</summary>
    public BrowserTypeFilterSelection Types { get; } = new();

    /// <summary>Original matching nodes and their ancestor context in scan order, including collapsed descendants.</summary>
    public ReadOnlyObservableCollection<ScanNode> VisibleItems => _filter.VisibleItems;

    /// <summary>The exact query, retained across source replacement and clear.</summary>
    public string Query => _filter.Query;

    /// <summary>Reports committed visible or source membership changes; observers must not mutate this adapter.</summary>
    public event EventHandler? Changed;

    /// <summary>Attaches a completed fixed tree while retaining decisions for kinds present in both source scans.</summary>
    /// <param name="scan">The exact completed scan borrowed from the current source opening.</param>
    public void Attach(ScanResult scan)
    {
        BeginUpdate();
        try
        {
            ArgumentNullException.ThrowIfNull(scan);
            var children = new Dictionary<ScanNode, ScanNode[]>(ReferenceEqualityComparer.Instance);
            var counts = new Dictionary<NodeKind, long>();
            var pending = new Stack<ScanNode>();
            pending.Push(scan.Root);
            while (pending.TryPop(out var node))
            {
                ArgumentNullException.ThrowIfNull(node);
                var descendants = node.Children.ToArray();
                if (!children.TryAdd(node, descendants))
                    throw new ArgumentException("A scan tree cannot repeat a node or contain a cycle.", nameof(scan));
                if (IsAsset(node)) counts[node.Kind] = counts.GetValueOrDefault(node.Kind) + 1;
                for (var index = descendants.Length - 1; index >= 0; index--) pending.Push(descendants[index]);
            }

            _children = children;
            Types.ReplaceOptions(counts.OrderBy(pair => pair.Key).Select(pair => new BrowserTypeFilterOption(
                pair.Key.ToString(), "Assets.Category." + pair.Key, pair.Value)));
            _filter.ReplaceItems([scan.Root]);
            Publish(force: true);
        }
        finally { _updating = false; }
    }

    /// <summary>Changes displayed membership only, without reading files or changing checks, focus or metadata.</summary>
    /// <param name="query">The complete literal search text; shared matching ignores case without trimming it.</param>
    public void SetQuery(string query)
    {
        BeginUpdate();
        try
        {
            _filter.SetFilter(query, Admits);
            Publish(force: false);
        }
        finally { _updating = false; }
    }

    /// <summary>Retires all source references while retaining the query and type decisions until the next attachment.</summary>
    public void Clear()
    {
        BeginUpdate();
        try
        {
            var hadSource = _children.Count != 0;
            _children.Clear();
            _filter.ReplaceItems([]);
            Publish(hadSource);
        }
        finally { _updating = false; }
    }

    /// <summary>Checks exact membership, including hidden nodes, without accepting same-path replacement objects.</summary>
    /// <param name="node">The original node carried by a presentation event.</param>
    /// <returns>Whether the currently attached fixed source tree contains this object.</returns>
    public bool Contains(ScanNode node) => !_disposed && _children.ContainsKey(node);

    /// <summary>Checks filtered membership without interpreting native expansion or changing logical preview focus.</summary>
    /// <param name="node">The original node carried by a presentation event.</param>
    /// <returns>Whether this exact object is a match or retained ancestor context.</returns>
    public bool IsVisible(ScanNode node) => !_disposed && _visible.Contains(node);

    /// <summary>Lists matching assets in the current location without adding directory rows.</summary>
    /// <param name="scope">The exact current folder, container or standalone file.</param>
    /// <param name="includeSubfolders">Whether to walk into descendant locations.</param>
    /// <param name="comparer">The existing sibling sort used by both result modes.</param>
    /// <returns>The original asset nodes in result order.</returns>
    internal IReadOnlyList<ScanNode> AssetRows(ScanNode scope, bool includeSubfolders, IComparer<ScanNode> comparer)
    {
        if (!Contains(scope)) return [];

        var rows = new List<ScanNode>();
        var pending = new Stack<ScanNode>();
        pending.Push(scope);
        while (pending.TryPop(out var node))
        {
            var isScope = ReferenceEquals(node, scope);
            if (node.Kind != NodeKind.Folder && (!isScope || node.Kind != NodeKind.Container) && IsVisible(node))
            {
                rows.Add(node);
            }

            if ((isScope || includeSubfolders) && _children[node] is { Length: > 0 } children)
            {
                foreach (var child in children.Where(IsVisible).OrderBy(child => child, comparer).Reverse())
                    pending.Push(child);
            }
        }
        return rows;
    }

    /// <summary>Releases projection references and callbacks without disposing borrowed nodes or source leases.</summary>
    public void Dispose()
    {
        if (_disposed) return;
        BeginUpdate();
        try
        {
            _disposed = true;
            Types.Changed -= OnTypesChanged;
            ((INotifyCollectionChanged)_filter.VisibleItems).CollectionChanged -= OnVisibleItemsChanged;
            Changed = null;
            _children.Clear();
            _visible.Clear();
            _filter.Dispose();
        }
        finally { _updating = false; }
    }

    /// <summary>Preserves structural rows with all types shown; a type subset retains only required ancestor context.</summary>
    /// <param name="node">An original scan node whose type is queried.</param>
    /// <returns>Whether the asset's type is selected or an unfiltered structural row remains eligible.</returns>
    private bool Admits(ScanNode node) => IsAsset(node)
        ? Types.IsSelected(node.Kind.ToString())
        : Types.Options.Count == 0 || Types.AllSelected == true;

    /// <summary>Distinguishes resource and loose-file kinds from structural folders and executable containers.</summary>
    /// <param name="node">The original node to classify without reading its source.</param>
    /// <returns>Whether the kind receives a visibility option.</returns>
    private static bool IsAsset(ScanNode node) => node.Kind is not (NodeKind.Folder or NodeKind.Container);

    /// <summary>Searches original metadata and invariant resource identities independently of display culture.</summary>
    /// <param name="node">The original node; no decoder or source access occurs.</param>
    /// <returns>The finite metadata fields exposed to the existing shared literal matcher.</returns>
    private static IEnumerable<string?> SearchFields(ScanNode node) =>
    [
        node.DisplayName, node.Detail, node.ResourceNameString,
        node.ResourceNameId?.ToString(CultureInfo.InvariantCulture),
        node.ResourceLanguageId?.ToString(CultureInfo.InvariantCulture),
        node.ResourceLanguageId is { } language ? "0x" + language.ToString("X4", CultureInfo.InvariantCulture) : null
    ];

    /// <summary>Reevaluates original nodes after a committed visibility decision, without admitting export commands.</summary>
    /// <param name="sender">The retained shared type selection.</param>
    /// <param name="args">The completed option or selection change.</param>
    private void OnTypesChanged(object? sender, EventArgs args)
    {
        if (!_updating && !_disposed) SetQuery(Query);
    }

    /// <summary>Defers publication until source, type and visible membership have all committed.</summary>
    /// <param name="sender">The retained shared collection.</param>
    /// <param name="args">The completed collection reset.</param>
    private void OnVisibleItemsChanged(object? sender, NotifyCollectionChangedEventArgs args) => _projectionChanged = true;

    /// <summary>Updates constant-time native membership checks before publishing one coherent adapter notification.</summary>
    /// <param name="force">Whether source replacement requires notification even with no visible matches.</param>
    private void Publish(bool force)
    {
        if (!_projectionChanged && !force) return;
        _projectionChanged = false;
        _visible.Clear();
        _visible.UnionWith(VisibleItems);
        Changed?.Invoke(this, EventArgs.Empty);
    }

    /// <summary>Rejects writes after retirement and reentrant writes during source evaluation or notification.</summary>
    private void BeginUpdate()
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        if (_updating) throw new InvalidOperationException("Scan browsing cannot change during an update.");
        _updating = true;
    }
}
