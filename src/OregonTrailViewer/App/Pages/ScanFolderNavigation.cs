// SPDX-License-Identifier: 0BSD
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.WinUI.Browsing;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Localization;

namespace OregonTrailViewer;

/// <summary>
///     The Files page's folder tree (Shared <see cref="AssetTreePane" />, with the source's three-state checks), its
///     location bar and the gallery's folder chips. Folders and modules are the levels; their files stay in the gallery.
/// </summary>
internal sealed class ScanFolderNavigation : IDisposable
{
    private const string FolderGlyph = "";
    private const string ModuleGlyph = "";
    private readonly AssetTreePane _tree = new();
    private readonly AssetLocationBar _location = new();
    private readonly AssetResultsView _results;
    private readonly Func<ScanNode, bool> _isCurrent;
    private readonly Action _scopeChanged;
    private readonly Action<ScanNode> _selectFolderContents;
    private readonly FolderSource _source;
    private LocalizationController? _localization;
    private ScanNode? _root;
    private AssetCheckSelection<ScanNode>? _checks;
    private int _fileCount;
    private (int Loose, int Modules, int Resources) _census;
    private bool _bound;

    /// <summary>Drives the layout's folder tree and location bar.</summary>
    /// <param name="acceleratorScope">The element whose keyboard shortcuts include Alt+Up.</param>
    /// <param name="results">The gallery's header: its Recursive box, folder chips and Select all.</param>
    /// <param name="isCurrent">Whether a node belongs to the current opening.</param>
    /// <param name="scopeChanged">Called after the listed folder changes.</param>
    /// <param name="selectFolderContents">Checks everything in a folder.</param>
    internal ScanFolderNavigation(UIElement acceleratorScope, AssetResultsView results, Func<ScanNode, bool> isCurrent,
        Action scopeChanged, Action<ScanNode> selectFolderContents)
    {
        _results = results;
        _isCurrent = isCurrent;
        _scopeChanged = scopeChanged;
        _selectFolderContents = selectFolderContents;
        _source = new FolderSource(this);
        _tree.AcceleratorScope = acceleratorScope;
        _tree.SelectionChanged += OnTreeSelectionChanged;
        _tree.UpRequested += OnTreeUpRequested;
        _location.Up.Click += OnUpClicked;
        AutomationProperties.SetAutomationId(_location.Up, "Browser.Up");
        AutomationProperties.SetAutomationId(_location.Path, "Browser.Location");
        _results.Recursive.IsChecked = true;
        _results.Recursive.Checked += OnIncludeSubfoldersChanged;
        _results.Recursive.Unchecked += OnIncludeSubfoldersChanged;
        _results.SelectFolder.Click += OnSelectFolderContents;
        AutomationProperties.SetAutomationId(_results.Recursive, "Browser.IncludeSubfolders");
        AutomationProperties.SetAutomationId(_results.SelectFolder, "Browser.SelectFolderContents");
    }

    /// <summary>The folder tree, for the layout's tree pane.</summary>
    internal AssetTreePane Tree => _tree;

    /// <summary>Up and the steps from the source's root to the listed folder, for the layout's location bar.</summary>
    internal AssetLocationBar Location => _location;

    /// <summary>The listed folder, or null for the root.</summary>
    internal ScanNode? Scope { get; private set; }

    /// <summary>Whether the gallery lists the files of the folders under the listed one too.</summary>
    internal bool IncludeSubfolders => _results.Recursive.IsChecked == true;

    internal void Initialize(LocalizationController localization)
    {
        _localization = localization;
        _tree.Initialize(localization, "Assets");
        BindShared(_location.Up, AutomationProperties.NameProperty, "Browser.Up");
        BindShared(_location.Up, ToolTipService.ToolTipProperty, "Browser.Up");
        BindShared(_results.Recursive, ContentControl.ContentProperty, "Browser.IncludeSubfolders");
        BindShared(_results.Recursive, ToolTipService.ToolTipProperty, "Browser.IncludeSubfoldersHelp");
        BindShared(_results.SelectFolder, ContentControl.ContentProperty, "Browser.SelectFolderContents");
        BindShared(_results.SelectFolder, ToolTipService.ToolTipProperty, "Browser.SelectFolderContentsHelp");
        BindShared(_results.FoldersHeading, TextBlock.TextProperty, "Browser.ChildLocations");
        localization.Bind(_results.Search, TextBox.PlaceholderTextProperty, "Assets.SearchLocation");
        localization.Bind(_results.Search, AutomationProperties.NameProperty, "Assets.SearchLocation");
        localization.Language.Changed += OnLanguageChanged;
        OnLanguageChanged(null, EventArgs.Empty);
    }

    private IStringCatalog SharedCatalog(IStringCatalog catalog) =>
        SharedStrings.Create(catalog.Culture, _localization!.Language.IsPseudoLocalized);

    private void BindShared(DependencyObject target, DependencyProperty property, string key) =>
        _localization!.Bind(target, property, catalog => SharedCatalog(catalog).GetString(key));

    private void OnLanguageChanged(object? sender, EventArgs args)
    {
        if (_localization is null)
        {
            return;
        }
        var shared = SharedCatalog(_localization.Language.Catalog);
        _results.FilterLabel = shared.GetString("Browser.Filters");
        _results.Shortcuts.SetCaptions(shared);
    }

    /// <summary>Shows a new opening's folders with its checks, and lists its root.</summary>
    /// <param name="root">The scan's root, or null while nothing is open.</param>
    /// <param name="checks">The opening's check owner, or null.</param>
    internal void SetRoot(ScanNode? root, AssetCheckSelection<ScanNode>? checks)
    {
        Unbind();
        Scope = null;
        _root = root;
        _checks = checks;
        _fileCount = root is null ? 0 : CountFiles(root);
        _census = root is null ? default : Census(root, inModule: false);
        if (root is not null)
        {
            _tree.Bind(_source);
            _bound = true;
            _tree.Reveal(root, unfold: true);
        }
        _tree.IsEnabled = root is not null;
        UpdateLocation();
    }

    private static int CountFiles(ScanNode node)
    {
        var count = 0;
        foreach (var child in node.Children)
        {
            count += IsLevel(child) ? CountFiles(child) : 1;
        }
        return count;
    }

    // Loose files apart from the modules and the resources they hold, as the tree's count line names them.
    private static (int Loose, int Modules, int Resources) Census(ScanNode node, bool inModule)
    {
        var (loose, modules, resources) = (0, 0, 0);
        foreach (var child in node.Children)
        {
            if (IsLevel(child))
            {
                var inner = Census(child, inModule || child.Kind == NodeKind.Container);
                loose += inner.Loose;
                modules += inner.Modules + (child.Kind == NodeKind.Container ? 1 : 0);
                resources += inner.Resources;
            }
            else if (inModule)
            {
                resources++;
            }
            else
            {
                loose++;
            }
        }
        return (loose, modules, resources);
    }

    private static bool IsLevel(ScanNode node) => node.Kind is NodeKind.Folder or NodeKind.Container;

    private void Unbind()
    {
        if (!_bound)
        {
            return;
        }
        _bound = false;
        _tree.Unbind();
    }

    private void OnTreeSelectionChanged(object? sender, AssetTreeEventArgs args)
    {
        if (args.Node is ScanNode node && IsLevel(node))
        {
            OpenFolder(node, reveal: false);
        }
    }

    private void OnTreeUpRequested(object? sender, AssetTreeEventArgs args) => args.Handled = GoUp();

    private void OnUpClicked(object sender, RoutedEventArgs args) => GoUp();

    /// <summary>Lists the parent folder.</summary>
    /// <returns>False at the root.</returns>
    private bool GoUp()
    {
        if ((Scope ?? _root)?.Parent is not { } parent)
        {
            return false;
        }
        OpenFolder(parent, reveal: true);
        return true;
    }

    /// <summary>Lists a folder or module.</summary>
    /// <param name="folder">A level of the current opening.</param>
    /// <param name="reveal">Whether the tree selects its row too, as for a breadcrumb or chip.</param>
    private void OpenFolder(ScanNode folder, bool reveal)
    {
        if (_root is null || !_isCurrent(folder))
        {
            return;
        }
        var scope = ReferenceEquals(folder, _root) ? null : folder;
        var changed = !ReferenceEquals(scope, Scope);
        Scope = scope;
        if (reveal && _bound)
        {
            _tree.Reveal(folder);
        }
        UpdateLocation();
        if (changed)
        {
            _scopeChanged();
        }
    }

    private void UpdateLocation()
    {
        var node = Scope ?? _root;
        var steps = new List<ScanNode>();
        for (var step = node; step is not null; step = step.Parent)
        {
            steps.Insert(0, step);
        }
        _location.Show(steps, static step => step.DisplayName, step => OpenFolder(step, reveal: true));
        _location.Up.IsEnabled = node?.Parent is not null;
        if (_bound)
        {
            _tree.RefreshCommands();
        }
        var children = node?.Children.Where(IsLevel).OrderBy(child => child.DisplayName, StringComparer.OrdinalIgnoreCase).ToArray() ?? [];
        _results.Recursive.Visibility = children.Length > 0 ? Visibility.Visible : Visibility.Collapsed;
        _results.SelectFolder.Visibility = node is null ? Visibility.Collapsed : Visibility.Visible;
        _results.Shortcuts.Show(children, static child => child.DisplayName, child => OpenFolder(child, reveal: true),
            isContainer: static child => child.Kind == NodeKind.Container);
    }

    private void OnSelectFolderContents(object sender, RoutedEventArgs args)
    {
        if ((Scope ?? _root) is { } scope && _isCurrent(scope))
        {
            _selectFolderContents(scope);
        }
    }

    private void OnIncludeSubfoldersChanged(object sender, RoutedEventArgs args) => _scopeChanged();

    public void Dispose()
    {
        _tree.SelectionChanged -= OnTreeSelectionChanged;
        _tree.UpRequested -= OnTreeUpRequested;
        _tree.AcceleratorScope = null;
        Unbind();
        _location.Up.Click -= OnUpClicked;
        _results.Recursive.Checked -= OnIncludeSubfoldersChanged;
        _results.Recursive.Unchecked -= OnIncludeSubfoldersChanged;
        _results.SelectFolder.Click -= OnSelectFolderContents;
        if (_localization is not null)
        {
            _localization.Language.Changed -= OnLanguageChanged;
        }
        _results.Shortcuts.Show<ScanNode>([], static child => child.DisplayName, static _ => { });
        _root = null;
        _checks = null;
        Scope = null;
    }

    /// <summary>The Files tree as the shared pane reads it: folders and modules are the levels.</summary>
    private sealed class FolderSource(ScanFolderNavigation owner) : IBrowserTreeSource<ScanNode>
    {
        public ScanNode Root => owner._root!;
        public bool StartsExpanded => true;
        public string SourceLabel => owner._root?.DisplayName ?? string.Empty;
        public int FileCount => owner._fileCount;
        public int ShownFileCount => owner._fileCount;
        public AssetCheckSelection<ScanNode>? Checks => owner._checks;
        public ScanNode? ListedLevel => owner.Scope ?? owner._root;

        public bool Contains(ScanNode node) => owner._root is not null && owner._isCurrent(node);
        public IReadOnlyList<ScanNode> Children(ScanNode node) => [.. node.Children.Where(IsLevel)];
        public bool HasChildren(ScanNode node) => node.Children.Any(IsLevel);
        public ScanNode? Parent(ScanNode node) => node.Parent;
        public string Name(ScanNode node) => node.DisplayName;
        public string? Glyph(ScanNode node) => node.Kind == NodeKind.Container ? ModuleGlyph : FolderGlyph;
        bool IBrowserTreeSource<ScanNode>.IsLevel(ScanNode node) => ScanFolderNavigation.IsLevel(node);
        public bool CanCheck(ScanNode node) => owner._checks is not null && node.IsCheckable;
        public bool CanOpen(ScanNode node) => false;

        // The line follows the window's language through the viewer's own catalog, where these captions live.
        public string? CountLine(IStringCatalog strings)
        {
            if (owner._census is not { Modules: > 0 } census || owner._localization is not { } localization)
            {
                return null;
            }
            var catalog = localization.Language.Catalog;
            return census.Modules == 1
                ? catalog.Format("Files.Tree.Census.OneModule", census.Loose, census.Resources)
                : catalog.Format("Files.Tree.Census", census.Loose, census.Modules, census.Resources);
        }
    }
}
