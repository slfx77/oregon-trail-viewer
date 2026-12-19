using System.Collections;
using System.Globalization;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Input;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Presentation;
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
    private readonly Dictionary<CheckBox, (CatalogCheckSelection Selection, AssetCatalogEntry Entry)> _rowChecks =
        new(ReferenceEqualityComparer.Instance);
    private readonly Dictionary<AssetCatalogEntry, bool> _visibleChecks = new(ReferenceEqualityComparer.Instance);
    private int _visibleCheckedCount;
    private CatalogCheckSelection? _selection;
    private LocalizationController? _localization;
    private AssetCatalogEntry? _selectedItem;
    private bool _changingSource;
    private bool _restoringSelection;
    private bool _updatingChecks;
    private bool _notifyingChecks;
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

    /// <summary>The shared model's count of checked originals, including those hidden by the current search.</summary>
    public int SelectedCount => _selection?.Checks.SelectedCount ?? 0;

    /// <summary>Reports a new valid preview focus or removal of that focus from the complete source.</summary>
    public event EventHandler? SelectionChanged;

    /// <summary>Reports committed check changes or replacement of the original checked catalog, independently of preview focus.</summary>
    public event EventHandler? CheckedSelectionChanged;

    /// <summary>Captures checked originals in catalog order against the caller's exact retained source snapshot.</summary>
    /// <param name="snapshot">The snapshot already retained by the extraction caller.</param>
    /// <returns>A fixed list of the original checked entries, or an empty list when no catalog is attached.</returns>
    /// <exception cref="ArgumentNullException">The supplied snapshot is null.</exception>
    /// <exception cref="InvalidOperationException">The supplied source opening differs from the checked catalog or has retired.</exception>
    /// <exception cref="ObjectDisposedException">The control has retired.</exception>
    public IReadOnlyList<AssetCatalogEntry> CaptureChecked(BrowserSnapshot snapshot)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(snapshot);
        return _selection?.CaptureSelected(snapshot) ?? Array.Empty<AssetCatalogEntry>();
    }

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
        localization.Bind(SizeHeader, ContentControl.ContentProperty, "Data.Column.Size");
        localization.Bind(VisibleCheckBox, AutomationProperties.NameProperty, "Data.CheckVisible");
        localization.Bind(VisibleCheckBox, ToolTipService.ToolTipProperty, "Data.CheckVisible");
        localization.Bind(ClearChecksButton, ContentControl.ContentProperty, "Data.ClearChecks");
        localization.Bind(ClearChecksButton, AutomationProperties.NameProperty, "Data.ClearChecks");

        FileTableBehavior.SetHeader(TableHost, ColumnHeader);
        FileTableBehavior.SetItemsView(TableHost, CatalogList);
        FileTableBehavior.SetIsEnabled(TableHost, true);
        FileTableBehavior.SetProjectionChangedHandler(TableHost, OnProjectionChanged);
        FileTableBehavior.SetSource(TableHost, (IList)_filter.VisibleItems);
        FilterToolbar.SearchChanged += OnSearchChanged;
    }

    /// <summary>Attaches one original checked catalog while preserving only an identical surviving preview-focused entry.</summary>
    /// <param name="selection">The borrowed original catalog and shared checks, or null to clear the current source.</param>
    /// <remarks>Equal record values from an earlier source cannot retain or acquire preview focus.</remarks>
    /// <exception cref="InvalidOperationException">The control has not been initialized or the new source has retired.</exception>
    /// <exception cref="ObjectDisposedException">The control has been disposed.</exception>
    public void SetSource(CatalogCheckSelection? selection)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        if (_localization is null)
            throw new InvalidOperationException("Initialize the catalog table before supplying its source.");
        if (selection?.Checks.Snapshot.CancellationToken.IsCancellationRequested == true)
            throw new InvalidOperationException("The checked catalog belongs to a retired source opening.");
        if (ReferenceEquals(selection, _selection)) return;
        var replacement = selection?.Entries.ToArray() ?? Array.Empty<AssetCatalogEntry>();
        var members = new HashSet<AssetCatalogEntry>(replacement, ReferenceEqualityComparer.Instance);
        var selectionRemoved = _selectedItem is not null && !members.Contains(_selectedItem);

        _changingSource = true;
        try
        {
            if (_selection is not null) _selection.Checks.Changed -= OnChecksChanged;
            ClearRealizedChecks();
            _selection = selection;
            if (_selection is not null) _selection.Checks.Changed += OnChecksChanged;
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
        OnProjectionChanged();
        if (selectionRemoved) SelectionChanged?.Invoke(this, EventArgs.Empty);
        RaiseCheckedSelectionChanged();
    }

    /// <summary>Previews the first shown row while no row is previewed, so the reader and details are never blank.</summary>
    public void SelectFirst()
    {
        if (_disposed || _selectedItem is not null || _filter.VisibleItems.Count == 0)
        {
            return;
        }
        if (_filter.VisibleItems[0] is not AssetCatalogEntry first || !_sourceItems.Contains(first))
        {
            return;
        }
        _selectedItem = first;
        RestoreNativeSelection();
        SelectionChanged?.Invoke(this, EventArgs.Empty);
    }

    /// <summary>The Clear checks command, for a page that shows it in its own header.</summary>
    public Button ClearChecks => ClearChecksButton;

    /// <summary>The rows the search and kind leave, and all the source's rows.</summary>
    public (int Visible, int Total) Counts => (_filter.VisibleItems.Count, _filter.SourceCount);

    /// <summary>Hides the table's own search line; the page's search box and kind choice filter through <see cref="SetQuery" />.</summary>
    public void UseOuterSearch()
    {
        FilterToolbar.Actions = null;
        FilterToolbar.Visibility = Visibility.Collapsed;
        if (Content is Grid root)
        {
            root.RowSpacing = 0;
        }
    }

    /// <summary>Filters by the page's search text and one kind, or every kind.</summary>
    /// <param name="query">The search text.</param>
    /// <param name="kind">The kind to keep, or null for every kind.</param>
    public void SetQuery(string query, string? kind)
    {
        if (_disposed)
        {
            return;
        }
        _filter.SetFilter(query, kind is null ? null : entry => string.Equals(entry.Kind, kind, StringComparison.Ordinal));
        RebuildVisibleChecks();
        RefreshChecks();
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
        if (_disposed) return;
        _filter.SetFilter(FilterToolbar.Query);
        RebuildVisibleChecks();
        RefreshChecks();
    }

    /// <summary>Reconciles both independent native presentations after Shared publishes a new row projection.</summary>
    private void OnProjectionChanged()
    {
        RestoreNativeSelection();
        RebuildVisibleChecks();
        RefreshChecks();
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
            if (container.ContentTemplateRoot is Grid oldCells && oldCells.FindName("RowCheckBox") is CheckBox oldCheck)
                RetireRowCheck(oldCheck);
            _localization.SetRaw(container, ToolTipService.ToolTipProperty, null);
            _localization.SetRaw(container, AutomationProperties.NameProperty, string.Empty);
            return;
        }
        if (!_sourceItems.Contains(entry)) return;

        if (args.Phase == 0)
        {
            // A recycled container may still hold its previous content during phase zero.
            // Schedule rebinding before checking that the native content has caught up.
            args.RegisterUpdateCallback(OnContainerContentChanging);
        }
        if (!ReferenceEquals(container.Content, entry)) return;
        if (args.Phase != 0 && container.ContentTemplateRoot is Grid cells && cells.FindName("RowCheckBox") is CheckBox checkBox)
            BindRowCheck(checkBox, entry);
        if (container.ContentTemplateRoot is Grid sizeCells && sizeCells.FindName("SizeCell") is TextBlock sizeCell)
        {
            // The column reads in KB and MB like every other size; the tooltip keeps the exact byte count.
            var size = entry.SizeBytes;
            var localization = _localization;
            localization.Bind(sizeCell, TextBlock.TextProperty,
                catalog => SizeText.Format(size, SharedStrings.Create(catalog.Culture, localization.Language.IsPseudoLocalized)));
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

    /// <summary>Returns only the currently attached, nonretired shared check model.</summary>
    /// <returns>The borrowed check selection, or null when its opening is no longer current.</returns>
    private CatalogCheckSelection? CurrentChecks() => !_disposed && _selection is { } selection &&
        !selection.Checks.Snapshot.CancellationToken.IsCancellationRequested ? selection : null;

    /// <summary>Associates a realized checkbox with its exact original row and source opening.</summary>
    /// <param name="checkBox">The native template checkbox retained by this row container.</param>
    /// <param name="entry">The exact original catalog object supplied by the current native binding phase.</param>
    private void BindRowCheck(CheckBox checkBox, AssetCatalogEntry entry)
    {
        if (CurrentChecks() is not { } selection || !_sourceItems.Contains(entry) || !selection.Checks.ContainsNode(entry))
        {
            RetireRowCheck(checkBox);
            return;
        }
        _rowChecks[checkBox] = (selection, entry);
        _localization!.Bind(checkBox, AutomationProperties.NameProperty, "Data.CheckOriginal", entry.Id);
        _localization.Bind(checkBox, ToolTipService.ToolTipProperty, "Data.CheckOriginal", entry.Id);
        var wasUpdating = _updatingChecks;
        _updatingChecks = true;
        try
        {
            checkBox.IsEnabled = true;
            checkBox.IsChecked = selection.Checks.GetState(entry) == true;
        }
        finally
        {
            _updatingChecks = wasUpdating;
        }
    }

    /// <summary>Caches membership and aggregate state once when the visible projection changes.</summary>
    private void RebuildVisibleChecks()
    {
        if (_disposed) return;
        _visibleChecks.Clear();
        _visibleCheckedCount = 0;
        if (CurrentChecks() is not { } selection) return;
        foreach (var entry in _filter.VisibleItems)
        {
            var isChecked = selection.Checks.GetState(entry) == true;
            _visibleChecks.Add(entry, isChecked);
            if (isChecked) _visibleCheckedCount++;
        }
    }

    /// <summary>Reflects committed state with work bounded by realized rows, independently of total catalog size.</summary>
    private void RefreshChecks()
    {
        if (_disposed) return;
        var wasUpdating = _updatingChecks;
        _updatingChecks = true;
        try
        {
            var selection = CurrentChecks();
            foreach (var (checkBox, binding) in _rowChecks)
            {
                var current = ReferenceEquals(binding.Selection, selection) && _sourceItems.Contains(binding.Entry);
                checkBox.IsEnabled = current;
                checkBox.IsChecked = current && selection!.Checks.GetState(binding.Entry) == true;
            }
            var checkedCount = selection is null ? 0 : _visibleCheckedCount;
            VisibleCheckBox.IsEnabled = selection is not null && _visibleChecks.Count != 0;
            bool? visibleState = null;
            if (checkedCount == 0) visibleState = false;
            else if (checkedCount == _visibleChecks.Count) visibleState = true;
            VisibleCheckBox.IsChecked = visibleState;
            ClearChecksButton.IsEnabled = selection?.Checks.SelectedCount > 0;
        }
        finally
        {
            _updatingChecks = wasUpdating;
        }
    }

    /// <summary>Applies one user row command only while its original checkbox binding and snapshot still match.</summary>
    /// <param name="sender">The native row checkbox.</param>
    /// <param name="args">The native pointer, keyboard or automation activation.</param>
    private void OnRowCheckBoxClick(object sender, RoutedEventArgs args)
    {
        try
        {
            if (_changingSource || _updatingChecks || _notifyingChecks || sender is not CheckBox checkBox || !checkBox.IsLoaded ||
                !_rowChecks.TryGetValue(checkBox, out var binding) || CurrentChecks() is not { } selection ||
                !ReferenceEquals(checkBox.DataContext, binding.Entry) ||
                !ReferenceEquals(binding.Selection, selection) || !_sourceItems.Contains(binding.Entry) ||
                !selection.Checks.ContainsNode(binding.Entry) || !_visibleChecks.ContainsKey(binding.Entry)) return;
            selection.Checks.Apply(selection.Checks.Snapshot,
                [new AssetCheckChange<AssetCatalogEntry>(binding.Entry, checkBox.IsChecked == true)]);
        }
        finally
        {
            // A stale or reentrant native activation must not leave an uncommitted visual toggle.
            RefreshChecks();
        }
    }

#pragma warning disable S2325 // WinUI's generated XAML event connections require instance handlers.
    /// <summary>Stops a row checkbox's pointer gesture from reaching the native preview-selection container.</summary>
    /// <param name="sender">The checkbox that has already processed its own native pointer input.</param>
    /// <param name="args">The bubbling pointer press or release.</param>
    private void OnRowCheckBoxPointer(object sender, PointerRoutedEventArgs args) => args.Handled = true;

    /// <summary>Stops the checkbox's tap from invoking the surrounding native preview row.</summary>
    /// <param name="sender">The activated native checkbox.</param>
    /// <param name="args">The bubbling tap after the checkbox has processed its activation.</param>
    private void OnRowCheckBoxTapped(object sender, TappedRoutedEventArgs args) => args.Handled = true;
#pragma warning restore S2325

    /// <summary>Checks or unchecks only the current filtered entries in one shared atomic change.</summary>
    /// <param name="sender">The retained three-state header checkbox.</param>
    /// <param name="args">The native click; mixed state means the next command checks every visible original.</param>
    private void OnVisibleCheckBoxClick(object sender, RoutedEventArgs args)
    {
        try
        {
            if (_changingSource || _updatingChecks || _notifyingChecks || CurrentChecks() is not { } selection ||
                _visibleChecks.Count == 0) return;
            var check = _visibleCheckedCount != _visibleChecks.Count;
            selection.Checks.Apply(selection.Checks.Snapshot,
                _filter.VisibleItems.Select(entry => new AssetCheckChange<AssetCatalogEntry>(entry, check)));
        }
        finally
        {
            RefreshChecks();
        }
    }

    /// <summary>Clears all shared checks, including hidden entries, without changing search or preview focus.</summary>
    /// <param name="sender">The native clear command in the shared toolbar.</param>
    /// <param name="args">The native command notification.</param>
    private void OnClearChecksClick(object sender, RoutedEventArgs args)
    {
        if (_changingSource || _updatingChecks || _notifyingChecks || CurrentChecks() is not { } selection) return;
        selection.Checks.Clear(selection.Checks.Snapshot);
    }

    /// <summary>Updates native state and publishes one notification for a committed change on the current model.</summary>
    /// <param name="sender">The shared selection controller that completed the change.</param>
    /// <param name="args">The committed change set and count, including entries currently hidden by search.</param>
    private void OnChecksChanged(object? sender, AssetChecksChangedEventArgs<AssetCatalogEntry> args)
    {
        if (CurrentChecks() is not { } selection || !ReferenceEquals(sender, selection.Checks)) return;
        foreach (var change in args.Changes)
        {
            if (!_visibleChecks.TryGetValue(change.Node, out var wasChecked)) continue;
            var isChecked = change.IsChecked == true;
            _visibleChecks[change.Node] = isChecked;
            _visibleCheckedCount += (isChecked ? 1 : 0) - (wasChecked ? 1 : 0);
        }
        RefreshChecks();
        RaiseCheckedSelectionChanged();
    }

    /// <summary>Prevents event subscribers from reentering native check commands during Shared's notification.</summary>
    private void RaiseCheckedSelectionChanged()
    {
        var wasNotifying = _notifyingChecks;
        _notifyingChecks = true;
        try { CheckedSelectionChanged?.Invoke(this, EventArgs.Empty); }
        finally { _notifyingChecks = wasNotifying; }
    }

    /// <summary>Restores the exact row association after navigation remounts an already realized native template.</summary>
    /// <param name="sender">The native checkbox whose existing template has loaded.</param>
    /// <param name="args">The native lifecycle notification.</param>
    private void OnRowCheckBoxLoaded(object sender, RoutedEventArgs args)
    {
        if (!_disposed && sender is CheckBox checkBox && checkBox.DataContext is AssetCatalogEntry entry)
            BindRowCheck(checkBox, entry);
    }

    /// <summary>Releases the stale binding whenever a native row leaves the realized presentation.</summary>
    /// <param name="sender">The native checkbox whose template has unloaded.</param>
    /// <param name="args">The native lifecycle notification.</param>
    private void OnRowCheckBoxUnloaded(object sender, RoutedEventArgs args)
    {
        if (sender is CheckBox checkBox) RetireRowCheck(checkBox);
    }

    /// <summary>Clears one recycled checkbox so delayed events cannot mutate a different source opening.</summary>
    /// <param name="checkBox">The existing row checkbox being detached.</param>
    private void RetireRowCheck(CheckBox checkBox)
    {
        _rowChecks.Remove(checkBox);
        checkBox.IsEnabled = false;
        checkBox.IsChecked = false;
        _localization?.SetRaw(checkBox, AutomationProperties.NameProperty, string.Empty);
        _localization?.SetRaw(checkBox, ToolTipService.ToolTipProperty, null);
    }

    /// <summary>Releases every realized row-to-source association before source replacement or disposal.</summary>
    private void ClearRealizedChecks()
    {
        foreach (var checkBox in _rowChecks.Keys.ToArray()) RetireRowCheck(checkBox);
    }

    /// <summary>Retires callbacks before clearing projections, then awaits accepted toolbar work.</summary>
    private async Task DisposeCoreAsync()
    {
        _disposed = true;
        if (_selection is not null) _selection.Checks.Changed -= OnChecksChanged;
        ClearRealizedChecks();
        _selection = null;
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
        _visibleChecks.Clear();
        _visibleCheckedCount = 0;
        _sourceItems.Clear();
        _selectedItem = null;
        SelectionChanged = null;
        CheckedSelectionChanged = null;
        _localization = null;
        await FilterToolbar.DisposeAsync();
    }
}
