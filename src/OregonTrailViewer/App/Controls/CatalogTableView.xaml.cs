using System.Collections;
using System.Globalization;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Tables;
using DisplayLocalization = Slfx77.Multitool.WinUI.Localization.Localization;

namespace OregonTrailViewer;

/// <summary>Adapts borrowed catalog entries to the shared native search and table presentation.</summary>
/// <remarks>
///     Use on the window's UI thread. Filtering and sorting retain the logical preview selection even
///     while its native row is hidden. This control never owns an entry, source session, or reader.
/// </remarks>
public sealed partial class CatalogTableView : UserControl, IAsyncDisposable
{
    private readonly BrowserFilterController<AssetCatalogEntry> _filter = new(SearchFields);
    private HashSet<AssetCatalogEntry> _sourceItems = new(ReferenceEqualityComparer.Instance);
    private LocalizationController? _localization;
    private AssetCatalogEntry? _selectedItem;
    private bool _changingSource;
    private bool _restoringSelection;
    private bool _disposed;
    private Task? _disposeTask;

    /// <summary>Creates retained native controls without acquiring or opening a catalog source.</summary>
    public CatalogTableView()
    {
        InitializeComponent();
        CatalogList.SelectionChanged += OnNativeSelectionChanged;
        CatalogList.ContainerContentChanging += OnContainerContentChanging;
    }

    /// <summary>The original preview-focused entry, including when search temporarily hides its row.</summary>
    public AssetCatalogEntry? SelectedItem => _selectedItem;

    /// <summary>Reports a new valid preview focus or removal of that focus from the complete source.</summary>
    public event EventHandler? SelectionChanged;

    /// <summary>Connects the retained controls to their window's display controller once.</summary>
    /// <param name="localization">The borrowed window-owned controller used by headers and accessible row text.</param>
    /// <exception cref="ArgumentNullException">The controller is null.</exception>
    /// <exception cref="InvalidOperationException">The control was already initialized.</exception>
    /// <exception cref="ObjectDisposedException">The control has been disposed.</exception>
    public void Initialize(LocalizationController localization)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(localization);
        if (_localization is not null)
            throw new InvalidOperationException("The catalog table is already initialized.");

        _localization = localization;
        DisplayLocalization.SetContext(this, localization);
        DisplayLocalization.SetContext(TableHost, localization);
        FilterToolbar.InitializeSearch(localization);
        if (FilterToolbar.FindName("SearchBox") is not TextBox search)
            throw new InvalidOperationException("The shared browser toolbar must expose its native search field.");
        AutomationProperties.SetAutomationId(search, "Explore.CatalogSearch");
        DisplayLocalization.BindShared(search, TextBox.HeaderProperty, "Browser.Search");
        localization.Bind(CatalogList, AutomationProperties.NameProperty, "Data.Catalog");
        localization.Bind(IdentityHeader, ContentControl.ContentProperty, "Data.Column.Identity");
        localization.Bind(KindHeader, ContentControl.ContentProperty, "Data.Column.Kind");
        localization.Bind(SizeHeader, ContentControl.ContentProperty, "Data.Column.SizeBytes");

        FileTableBehavior.SetHeader(TableHost, ColumnHeader);
        FileTableBehavior.SetItemsView(TableHost, CatalogList);
        FileTableBehavior.SetIsEnabled(TableHost, true);
        FileTableBehavior.SetProjectionChangedHandler(TableHost, RestoreNativeSelection);
        FileTableBehavior.SetSource(TableHost, (IList)_filter.VisibleItems);
        FilterToolbar.SearchChanged += OnSearchChanged;
    }

    /// <summary>Replaces borrowed entries while preserving only an identical surviving selected reference.</summary>
    /// <param name="items">The complete current source, independent of the current search and sort.</param>
    /// <remarks>Equal record values from an earlier source cannot retain or acquire preview focus.</remarks>
    /// <exception cref="ArgumentNullException">The source is null.</exception>
    /// <exception cref="ArgumentException">The source contains a null entry.</exception>
    /// <exception cref="InvalidOperationException">The control has not been initialized.</exception>
    /// <exception cref="ObjectDisposedException">The control has been disposed.</exception>
    public void SetSource(IReadOnlyList<AssetCatalogEntry> items)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(items);
        if (_localization is null)
            throw new InvalidOperationException("Initialize the catalog table before supplying its source.");
        var replacement = items.ToArray();
        if (replacement.Any(item => item is null))
            throw new ArgumentException("Catalog entries cannot be null.", nameof(items));
        var members = new HashSet<AssetCatalogEntry>(replacement, ReferenceEqualityComparer.Instance);
        var selectionRemoved = _selectedItem is not null && !members.Contains(_selectedItem);

        _changingSource = true;
        try
        {
            // Commit membership before native notifications so retired objects cannot reopen a reader.
            _sourceItems = members;
            if (selectionRemoved) _selectedItem = null;
            _filter.ReplaceItems(replacement);
            // Adopt synchronously and retire any queued publication from the preceding source.
            FileTableBehavior.SetSource(TableHost, (IList)_filter.VisibleItems);
        }
        finally
        {
            _changingSource = false;
        }
        RestoreNativeSelection();
        if (selectionRemoved) SelectionChanged?.Invoke(this, EventArgs.Empty);
    }

    /// <summary>Formats a raw machine byte count identically across display-language changes.</summary>
    /// <param name="sizeBytes">The original byte count from catalog metadata.</param>
    /// <returns>The invariant decimal representation without rounding or unit conversion.</returns>
    public static string FormatSizeBytes(long sizeBytes) => sizeBytes.ToString(CultureInfo.InvariantCulture);

    /// <summary>Unsubscribes table interactions and drains the shared toolbar without disposing borrowed entries.</summary>
    /// <returns>The same cleanup operation on repeated calls.</returns>
    public ValueTask DisposeAsync()
    {
        _disposeTask ??= DisposeCoreAsync();
        return new ValueTask(_disposeTask);
    }

    /// <summary>Exposes only cached catalog fields; search never performs source IO or opens a reader.</summary>
    private static IEnumerable<string?> SearchFields(AssetCatalogEntry item) =>
        [item.Id, item.RelativePath, item.Kind, FormatSizeBytes(item.SizeBytes)];

    /// <summary>Updates the shared filtered projection without changing the logical preview focus.</summary>
    private void OnSearchChanged(object? sender, EventArgs args)
    {
        if (!_disposed) _filter.SetFilter(FilterToolbar.Query);
    }

    /// <summary>Accepts only current original row objects outside shared projection updates.</summary>
    private void OnNativeSelectionChanged(object sender, SelectionChangedEventArgs args)
    {
        if (_disposed || _changingSource || _restoringSelection || _filter.IsUpdating ||
            FileTableBehavior.GetIsUpdating(TableHost)) return;
        // A transient native deselection is not a request to abandon the retained preview.
        if (CatalogList.SelectedItem is not AssetCatalogEntry selected || !_sourceItems.Contains(selected) ||
            ReferenceEquals(selected, _selectedItem)) return;
        _selectedItem = selected;
        SelectionChanged?.Invoke(this, EventArgs.Empty);
    }

    /// <summary>Restores native highlighting by reference after a completed shared source, search or sort update.</summary>
    private void RestoreNativeSelection()
    {
        if (_disposed) return;
        _restoringSelection = true;
        try
        {
            var index = -1;
            if (_selectedItem is not null && _sourceItems.Contains(_selectedItem))
                for (var candidate = 0; candidate < CatalogList.Items.Count; candidate++)
                    if (ReferenceEquals(CatalogList.Items[candidate], _selectedItem))
                    {
                        index = candidate;
                        break;
                    }
            // Index assignment avoids value equality selecting a different, equal record object.
            if (CatalogList.SelectedIndex != index) CatalogList.SelectedIndex = index;
        }
        finally
        {
            _restoringSelection = false;
        }
    }

    /// <summary>Keeps complete, localized column descriptions available on recycled native row containers.</summary>
    private void OnContainerContentChanging(ListViewBase sender, ContainerContentChangingEventArgs args)
    {
        if (_disposed || _localization is null) return;
        var container = args.ItemContainer;
        if (args.InRecycleQueue || args.Item is not AssetCatalogEntry entry)
        {
            _localization.SetRaw(container, ToolTipService.ToolTipProperty, null);
            _localization.SetRaw(container, AutomationProperties.NameProperty, string.Empty);
            return;
        }

        // Capture display values only, so recycled tooltips cannot retain an entry's source-related metadata.
        var identity = entry.Id;
        var kind = entry.Kind;
        var bytes = FormatSizeBytes(entry.SizeBytes);
        /// <summary>Relabels copied row values without reopening or retaining their source entry.</summary>
        /// <param name="catalog">The current display-language catalog.</param>
        /// <returns>Complete identity, kind and byte-count lines for the tooltip and accessible name.</returns>
        string Describe(IStringCatalog catalog) => string.Join(Environment.NewLine,
            $"{catalog.GetString("Data.Column.Identity")}: {identity}",
            $"{catalog.GetString("Data.Column.Kind")}: {kind}",
            $"{catalog.GetString("Data.Column.SizeBytes")}: {bytes}");
        _localization.Bind(container, ToolTipService.ToolTipProperty, Describe);
        _localization.Bind(container, AutomationProperties.NameProperty, Describe);
    }

    /// <summary>Retires callbacks before clearing projections, then awaits accepted toolbar work.</summary>
    private async Task DisposeCoreAsync()
    {
        _disposed = true;
        FilterToolbar.SearchChanged -= OnSearchChanged;
        CatalogList.SelectionChanged -= OnNativeSelectionChanged;
        CatalogList.ContainerContentChanging -= OnContainerContentChanging;
        if (_localization is not null)
        {
            FileTableBehavior.SetProjectionChangedHandler(TableHost, null);
            FileTableBehavior.SetIsEnabled(TableHost, false);
        }
        CatalogList.ItemsSource = null;
        _filter.Dispose();
        _sourceItems.Clear();
        _selectedItem = null;
        SelectionChanged = null;
        _localization = null;
        await FilterToolbar.DisposeAsync();
    }
}
