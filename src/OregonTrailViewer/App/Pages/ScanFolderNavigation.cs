// SPDX-License-Identifier: 0BSD
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Controls.Primitives;
using OregonTrailViewer.Core;
using Slfx77.Multitool.WinUI.Browsing;

namespace OregonTrailViewer;

/// <summary>Shows the source hierarchy and owns only the current browsing location.</summary>
internal sealed class ScanFolderNavigation : IDisposable
{
    private const double DockFoldersAtWidth = 952;
    private readonly SplitView _pane;
    private readonly TreeView _tree;
    private readonly ToggleButton _toggle;
    private readonly BrowserLocationBar _location;
    private readonly Dictionary<ScanNode, TreeViewNode> _folders = new(ReferenceEqualityComparer.Instance);
    private readonly Func<ScanNode, bool> _isCurrent;
    private readonly Action _scopeChanged;
    private readonly Action<ScanNode> _selectFolderContents;
    private ScanNode? _root;
    private bool _buildingFolders;
    private bool? _wideFolderPreference;

    internal ScanFolderNavigation(SplitView pane, TreeView tree, ToggleButton toggle, BrowserLocationBar location,
        Func<ScanNode, bool> isCurrent, Action scopeChanged, Action<ScanNode> selectFolderContents)
    {
        _pane = pane;
        _tree = tree;
        _toggle = toggle;
        _location = location;
        _isCurrent = isCurrent;
        _scopeChanged = scopeChanged;
        _selectFolderContents = selectFolderContents;
        _location.AcceleratorScope = pane;
        _location.IncludeSubfolders = true;
        _location.IncludeSubfoldersChanged += OnIncludeSubfoldersChanged;
        _location.UpRequested += OnUpRequested;
        _location.SelectFolderContentsRequested += OnSelectFolderContents;
        _tree.SelectionChanged += OnFolderSelected;
        _pane.SizeChanged += OnSizeChanged;
        _toggle.Click += OnToggle;
    }

    internal ScanNode? Scope { get; private set; }
    internal bool IncludeSubfolders => _location.IncludeSubfolders;

    internal void SetRoot(ScanNode? root)
    {
        _buildingFolders = true;
        try
        {
            Scope = null;
            _root = root;
            _folders.Clear();
            _tree.RootNodes.Clear();
            if (root is not null)
            {
                var node = CreateFolder(root, expanded: true);
                _tree.RootNodes.Add(node);
                _tree.SelectedNode = node;
            }
            _toggle.IsEnabled = root is not null;
            UpdateFolderPane();
            UpdateLocation();
        }
        finally { _buildingFolders = false; }
    }

    private TreeViewNode CreateFolder(ScanNode source, bool expanded = false)
    {
        var item = new TreeViewNode { Content = source, IsExpanded = expanded };
        _folders.Add(source, item);
        foreach (var child in source.Children)
        {
            if (child.Kind is NodeKind.Folder or NodeKind.Container)
                item.Children.Add(CreateFolder(child));
        }
        return item;
    }

    private void OnFolderSelected(TreeView sender, TreeViewSelectionChangedEventArgs args)
    {
        if (_buildingFolders || sender.SelectedNode?.Content is not ScanNode scope || !_isCurrent(scope)) return;
        Scope = scope;
        UpdateLocation();
        _scopeChanged();
        if (_pane.DisplayMode == SplitViewDisplayMode.Overlay)
            _pane.IsPaneOpen = false;
    }

    private void UpdateLocation()
    {
        var node = Scope ?? _root;
        _location.Location = node?.DisplayName ?? "";
        _location.CanGoUp = node?.Parent is not null;
        _location.UpDestination = node?.Parent?.DisplayName;
        _location.SelectFolderContentsVisible = node is not null;
        var children = node?.Children.Where(_folders.ContainsKey)
            .OrderBy(child => child.DisplayName, StringComparer.OrdinalIgnoreCase).ToArray() ?? [];
        _location.IncludeSubfoldersVisible = children.Length > 0;
        _location.ShowChildLocations(children, static child => child.DisplayName, OpenFolder);
    }

    private void OpenFolder(ScanNode node)
    {
        if (!_isCurrent(node) || !_folders.TryGetValue(node, out var item)) return;
        if (node.Parent is { } parent && _folders.TryGetValue(parent, out var parentItem))
        {
            parentItem.IsExpanded = true;
        }
        _tree.SelectedNode = item;
    }

    private void OnUpRequested(object? sender, EventArgs args)
    {
        if (Scope?.Parent is { } parent) OpenFolder(parent);
    }

    private void OnSelectFolderContents(object? sender, EventArgs args)
    {
        if ((Scope ?? _root) is { } scope && _isCurrent(scope)) _selectFolderContents(scope);
    }

    private void OnIncludeSubfoldersChanged(object? sender, EventArgs args) => _scopeChanged();

    private void OnToggle(object sender, RoutedEventArgs args)
    {
        _pane.IsPaneOpen = _toggle.IsChecked == true;
        if (_pane.DisplayMode == SplitViewDisplayMode.Inline)
            _wideFolderPreference = _pane.IsPaneOpen;
    }

    private void OnSizeChanged(object sender, SizeChangedEventArgs args) => UpdateFolderPane();

    private void UpdateFolderPane()
    {
        var mode = _pane.ActualWidth >= DockFoldersAtWidth
            ? SplitViewDisplayMode.Inline : SplitViewDisplayMode.Overlay;
        if (_pane.DisplayMode != mode)
        {
            _pane.IsPaneOpen = false;
            _pane.DisplayMode = mode;
        }
        if (!_toggle.IsEnabled || mode == SplitViewDisplayMode.Inline)
            _pane.IsPaneOpen = _toggle.IsEnabled && (_wideFolderPreference ?? true);
    }

    public void Dispose()
    {
        _tree.SelectionChanged -= OnFolderSelected;
        _pane.SizeChanged -= OnSizeChanged;
        _toggle.Click -= OnToggle;
        _location.AcceleratorScope = null;
        _location.UpRequested -= OnUpRequested;
        _location.SelectFolderContentsRequested -= OnSelectFolderContents;
        _location.IncludeSubfoldersChanged -= OnIncludeSubfoldersChanged;
        _tree.RootNodes.Clear();
        _folders.Clear();
        _root = null;
        Scope = null;
        UpdateLocation();
    }
}
