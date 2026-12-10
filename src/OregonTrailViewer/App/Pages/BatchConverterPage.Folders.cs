using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage
{
    private const double DockFoldersAtWidth = 952;
    private readonly HashSet<ScanNode> _displayedAssets = new(ReferenceEqualityComparer.Instance);
    private ScanNode? _folderScope;
    private bool _buildingFolders;
    private bool? _wideFolderPreference;

    private void BuildFolderTree(ScanNode? root)
    {
        _buildingFolders = true;
        try
        {
            _folderScope = null;
            _displayedAssets.Clear();
            FolderTree.RootNodes.Clear();
            if (root is not null)
            {
                var node = CreateFolder(root, expanded: true);
                FolderTree.RootNodes.Add(node);
                FolderTree.SelectedNode = node;
            }
            FolderToggle.IsEnabled = root is not null;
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

    private void FolderTree_SelectionChanged(TreeView sender, TreeViewSelectionChangedEventArgs args)
    {
        if (_disposed || _buildingFolders || sender.SelectedNode?.Content is not ScanNode scope ||
            !_browser.Contains(scope)) return;
        _folderScope = scope;
        ApplyBrowserProjection();
        if (FolderPane.DisplayMode == SplitViewDisplayMode.Overlay)
            FolderPane.IsPaneOpen = false;
    }

    private void FolderToggle_Click(object sender, RoutedEventArgs args)
    {
        FolderPane.IsPaneOpen = FolderToggle.IsChecked == true;
        if (FolderPane.DisplayMode == SplitViewDisplayMode.Inline)
            _wideFolderPreference = FolderPane.IsPaneOpen;
    }

    private void FolderPane_SizeChanged(object sender, SizeChangedEventArgs args) => UpdateFolderPane();

    private void UpdateFolderPane()
    {
        var mode = FolderPane.ActualWidth >= DockFoldersAtWidth
            ? SplitViewDisplayMode.Inline : SplitViewDisplayMode.Overlay;
        if (FolderPane.DisplayMode != mode)
        {
            FolderPane.IsPaneOpen = false;
            FolderPane.DisplayMode = mode;
        }
        if (_scan is null || mode == SplitViewDisplayMode.Inline)
            FolderPane.IsPaneOpen = _scan is not null && (_wideFolderPreference ?? true);
    }
}
