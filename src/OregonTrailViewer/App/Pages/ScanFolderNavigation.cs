// SPDX-License-Identifier: 0BSD
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Controls.Primitives;
using OregonTrailViewer.Core;

namespace OregonTrailViewer;

/// <summary>Shows the source hierarchy and owns only the current browsing location.</summary>
internal sealed class ScanFolderNavigation : IDisposable
{
    private const double DockFoldersAtWidth = 952;
    private readonly SplitView _pane;
    private readonly TreeView _tree;
    private readonly ToggleButton _toggle;
    private readonly Func<ScanNode, bool> _isCurrent;
    private readonly Action _scopeChanged;
    private bool _buildingFolders;
    private bool? _wideFolderPreference;

    internal ScanFolderNavigation(SplitView pane, TreeView tree, ToggleButton toggle, Func<ScanNode, bool> isCurrent,
        Action scopeChanged)
    {
        _pane = pane;
        _tree = tree;
        _toggle = toggle;
        _isCurrent = isCurrent;
        _scopeChanged = scopeChanged;
        _tree.SelectionChanged += OnFolderSelected;
        _pane.SizeChanged += OnSizeChanged;
        _toggle.Click += OnToggle;
    }

    internal ScanNode? Scope { get; private set; }

    internal void SetRoot(ScanNode? root)
    {
        _buildingFolders = true;
        try
        {
            Scope = null;
            _tree.RootNodes.Clear();
            if (root is not null)
            {
                var node = CreateFolder(root, expanded: true);
                _tree.RootNodes.Add(node);
                _tree.SelectedNode = node;
            }
            _toggle.IsEnabled = root is not null;
            UpdateFolderPane();
        }
        finally { _buildingFolders = false; }
    }

    private static TreeViewNode CreateFolder(ScanNode source, bool expanded = false)
    {
        var item = new TreeViewNode { Content = source, IsExpanded = expanded };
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
        _scopeChanged();
        if (_pane.DisplayMode == SplitViewDisplayMode.Overlay)
            _pane.IsPaneOpen = false;
    }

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
        _tree.RootNodes.Clear();
        Scope = null;
    }
}
