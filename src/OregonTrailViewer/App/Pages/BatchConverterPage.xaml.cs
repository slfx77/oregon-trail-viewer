using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Data;
using Microsoft.UI.Xaml.Media;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Playback;
using OregonTrailViewer.Core.Presentation;
using OregonTrailViewer.Data;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Concurrency;
using Slfx77.Multitool.Media.Playback;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Playback;
using Slfx77.Multitool.WinUI.Browsing;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Playback;
using Slfx77.Multitool.WinUI.Tables;
using Slfx77.Multitool.WinUI.Workflows;
using DisplayLocalization = Slfx77.Multitool.WinUI.Localization.Localization;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage : UserControl, IDisposable, IAsyncDisposable
{
    private IStringCatalog _strings = AppStrings.Create();
    private BrowserSession? _session;
    private IWindowWorkflowServices? _windowServices;
    private Func<bool>? _isWindowClosing;
    private CatalogExtractionPanel? _originalExtraction;
    private bool _originalContentsCleanupPending;

    /// <summary>Rejects admission and late presentation when the original window or this page is retiring.</summary>
    private bool IsWindowClosing => _disposed || _isWindowClosing?.Invoke() == true;
    private readonly NativeMediaSession _nativeMedia;
    private readonly DecodedMediaProviderChain _waveDecoders = OregonAudioDecoderProviders.ForWave();

    private ScanResult? _scan;
    private BrowserSnapshot? _snapshot;
    private ScanCheckSelection? _selection;
    private readonly ScanBrowserProjection _browser = new();
    private readonly Dictionary<ScanNode, TreeViewNode> _treeNodes = new(ReferenceEqualityComparer.Instance);
    private ScanNode? _focusedNode;
    private bool _updatingTree;
    private bool _browserInitialized;
    private readonly CancellationTokenSource _shutdown = new();
    private readonly PresentationActivity _categoryActivity;
    private readonly LatestOnlyJob _previewJobs = new(1);

    /// <summary>Whether the next listing with rows opens its first file, after a new source or another folder.</summary>
    private bool _openFirst;
    private readonly Dictionary<MediaInputOwner, Exception> _rejectedPreviewInputs =
        new(ReferenceEqualityComparer.Instance);
    private CancellationToken _previewToken;
    private long _previewRevision;
    private bool _previewInputCleanupPending;
    private Exception? _nativeShutdownFailure;
    /// <summary>Records that native-view cleanup began; a partial view disposal cannot safely be replayed.</summary>
    private bool _nativePreviewCleanupAttempted;
    private bool _disposed;
    private Task? _disposeTask;
    private readonly HashSet<Task> _pageWork = [];
    private readonly ScanFolderNavigation _folders;
    private readonly BrowserViewSelector _views = new(thumbnailsFirst: true);
    private readonly BrowserTypeFilterControl _typeFilter = new();
    private readonly AssetResultsView _results;

    /// <summary>The checked count under the gallery.</summary>
    private TextBlock SelectionText => _results.CheckedStatus;
    private readonly HashSet<ScanNode> _displayedAssets = new(ReferenceEqualityComparer.Instance);
    private ScanNodeSortColumn _sortColumn = ScanNodeSortColumn.Name;
    private bool _sortDescending;

    public BatchConverterPage()
    {
        InitializeComponent();
        FilesGalleryHost.Children.Remove(FilesResults);
        _results = new AssetResultsView(_views, FilesResults);
        _results.Filter.Flyout = new Flyout { Content = _typeFilter };
        _results.SelectVisible.Click += SelectVisible_Click;
        AutomationProperties.SetAutomationId(_results, "Assets.SearchToolbar");
        AutomationProperties.SetAutomationId(_results.Search, "Browser.Search");
        AutomationProperties.SetAutomationId(_results.Filter, "Browser.Filters");
        AutomationProperties.SetAutomationId(_results.ToggleTree, "Assets.Folders.Toggle");
        AutomationProperties.SetAutomationId(_results.SelectVisible, "Assets.SelectAll");
        AutomationProperties.SetAutomationId(_results.Status, "Assets.Status");
        AutomationProperties.SetAutomationId(_results.CheckedStatus, "Assets.CheckedCount");
        FilesLayout.GalleryContent = _results;
        FilesLayout.UseTreeToolbarButton(_results.ToggleTree);
        _folders = new ScanFolderNavigation(FilesLayout, _results,
            node => !_disposed && _browser.Contains(node), OnScopeChanged, SelectFolderContents);
        FilesLayout.LocationBar = _folders.Location;
        FilesLayout.TreeContent = _folders.Tree;
        _nativeMedia = new NativeMediaSession(NativeAudioPreview);
        _nativeMedia.Failed += OnNativeMediaFailed;
        _results.Search.TextChanged += OnSearchTextChanged;
        _browser.Changed += OnBrowserChanged;
        _categoryActivity = new PresentationActivity(this, DismissCategories);
        UpdateSelectionText();
        RefreshLocalization(_strings);
        Unloaded += OnUnloaded;
    }

    /// <summary>Borrows one window's existing source and presentation services before mounting the page.</summary>
    /// <param name="session">The window-owned browser session; this page never replaces or disposes it.</param>
    /// <param name="services">Native pickers, status and localization bound to that same window.</param>
    /// <param name="isClosing">The original window's shutdown predicate, retained independently of active-window lookup.</param>
    /// <exception cref="ArgumentNullException">A borrowed dependency is missing.</exception>
    /// <exception cref="InvalidOperationException">The page already has an owner or the supplied window is closing.</exception>
    /// <exception cref="ObjectDisposedException">The page has already retired.</exception>
    internal void ConfigureWindow(BrowserSession session, IWindowWorkflowServices services, Func<bool> isClosing)
    {
        ArgumentNullException.ThrowIfNull(session);
        ArgumentNullException.ThrowIfNull(services);
        ArgumentNullException.ThrowIfNull(isClosing);
        ObjectDisposedException.ThrowIf(_disposed, this);
        if (_session is not null) throw new InvalidOperationException("The asset page already has a window owner.");
        if (isClosing()) throw new InvalidOperationException("The window is closing.");
        _session = session;
        _windowServices = services;
        _isWindowClosing = isClosing;
        _originalExtraction = new CatalogExtractionPanel(session, services,
            () => _focusedNode is { } node ? CurrentSelection()?.FindOriginal(node) : null,
            () => CurrentSelection()?.Checks.SelectedCount ?? 0,
            snapshot => CurrentSelection()?.CaptureOriginals(snapshot) ?? [],
            () => _snapshot, () => IsWindowClosing, "Assets");
        OriginalExtractionHost.Content = _originalExtraction.BuildCommands(showCount: false);
        PreviewActionsHost.Content = _originalExtraction.BuildExtractOpened();
        OriginalAssetContents.Initialize(services.Localization, "Assets.Contents", alignCommands: true);
        OriginalAssetContents.Failed += OnOriginalContentsFailed;
        _folders.Initialize(services.Localization);
        FilesLayout.Initialize(services.Localization, null, "Assets");
        ConversionResults.Initialize(services.Localization);
        InitializeTreeTable(services);
        RefreshLocalization(_strings);
        UpdateSelectionText();
    }

    /// <summary>Shares native sizing, cell copying and sort presentation while the page retains its hierarchy.</summary>
    /// <param name="services">The original window's borrowed presentation and localization services.</param>
    private void InitializeTreeTable(IWindowWorkflowServices services)
    {
        var localization = services.Localization;
        DisplayLocalization.SetContext(TreeTable, localization);
        localization.Bind(NameHeaderButton, ContentControl.ContentProperty, "Assets.Name");
        localization.Bind(DetailsHeaderButton, ContentControl.ContentProperty, "Assets.Details");
        localization.Bind(SizeHeaderButton, ContentControl.ContentProperty, "Assets.Size");
        localization.Bind(NameHeaderButton, AutomationProperties.NameProperty, "Assets.Name");
        localization.Bind(DetailsHeaderButton, AutomationProperties.NameProperty, "Assets.Details");
        localization.Bind(SizeHeaderButton, AutomationProperties.NameProperty, "Assets.Size");
        FileTableBehavior.SetHeader(TreeTable, TreeHeaders);
        FileTableBehavior.SetTreeView(TreeTable, FilesTree);
        FileTableBehavior.SetIsEnabled(TreeTable, true);
        FileTableBehavior.SetSortRequestedHandler(TreeTable, SortTreeSiblings, "Content.DisplayName", ascending: true);
    }

    /// <summary>Refreshes existing controls and retained messages without changing tree, checkbox or player state.</summary>
    /// <param name="strings">The active display catalog, independent of machine and source identifiers.</param>
    internal void RefreshLocalization(IStringCatalog strings)
    {
        ArgumentNullException.ThrowIfNull(strings);
        if (_disposed) return;
        _strings = strings;
        SetLocalizedText(PageTitleText, "Assets.Title");
        SetLocalizedText(PageInstructionsText, "Assets.Instructions");
        SetCaption(LegacyOpenFolderButton, "Assets.OpenFolder");
        GameFolderPathText.PlaceholderText = strings.GetString("Source.EmptyShort");
        SetCaption(CategoriesButton, "Assets.Categories");
        SetLocalizedText(CategoriesDescription, "Assets.CategoriesDescription");
        AutomationProperties.SetName(CategoriesButton, strings.GetString("Assets.CategoriesAutomationName"));
        foreach (var toggle in CategoryToggles())
        {
            var key = "Assets.Category." + (string)toggle.Tag;
            SetCaption(toggle, key);
            AutomationProperties.SetAutomationId(toggle, key);
        }
        SetCaption(_results.SelectVisible, "Assets.SelectAll");
        SetCaption(DeselectAllButton, "Assets.DeselectAll");
        if (_windowServices is null)
        {
            SetCaption(NameHeaderButton, "Assets.Name");
            SetCaption(DetailsHeaderButton, "Assets.Details");
            SetCaption(SizeHeaderButton, "Assets.Size");
        }
        SetAccessibility(DocumentPreview, "Preview.Title", "Assets.DocumentPreview");
        SetLocalizedText(PreviewPlaceholder, "Preview.Empty");
        SetCaption(CancelConvertButton, "Batch.Cancel");
        SetCaption(BatchConvertButton, "Batch.Convert");
        SetLocalizedText(ReplaceExistingOutputsText, "Batch.ReplaceExistingOutputs");
        SetAccessibility(ReplaceExistingOutputsCheckBox, "Batch.ReplaceExistingOutputs", "Assets.ReplaceExistingOutputs");
        SetAccessibility(CancelConvertButton, "Batch.Cancel", "Assets.CancelConversion");
        SetAccessibility(BatchConvertButton, "Batch.Convert", "Assets.BatchConvert");
        SetAccessibility(FilesTree, "Assets.Tree", "Assets.Tree");
        SetAccessibility(ConversionProgress, "Batch.ProgressAutomationName", "Assets.ConversionProgress");
        RefreshMidiLocalization();
        if (_windowServices is { } services)
        {
            ImagePreview.SetLocalization(services.Localization);
        }
        var sizes = SizeStrings();
        foreach (var tile in _thumbnailTiles.Values)
        {
            tile.SetDisplayCatalog(strings, sizes);
        }
    }

    /// <summary>Returns the existing category controls, including those whose flyout has never opened.</summary>
    private CheckBox[] CategoryToggles() =>
    [
        BitmapFilterToggle, RawBitmapFilterToggle, StandardBitmapFilterToggle, CursorFilterToggle,
        IconFilterToggle, EmbeddedWavFilterToggle, StringsFilterToggle, RcDataTextFilterToggle,
        LooseBmpFilterToggle, MidiFilterToggle, WaveFilterToggle
    ];

    /// <summary>Changes a plain content caption and its accessible name without touching selection or tags.</summary>
    private void SetCaption(ContentControl control, string key)
    {
        var text = _strings.GetString(key);
        control.Content = text;
        AutomationProperties.SetName(control, text);
        ToolTipService.SetToolTip(control, text);
    }

    /// <summary>Updates an existing control's display name and tooltip while retaining its invariant automation ID.</summary>
    private void SetAccessibility(DependencyObject control, string key, string automationId)
    {
        var text = _strings.GetString(key);
        AutomationProperties.SetName(control, text);
        AutomationProperties.SetAutomationId(control, automationId);
        ToolTipService.SetToolTip(control, text);
    }

    /// <summary>Registers a deferred message with the common window-owned localization controller.</summary>
    private void SetMessage(TextBlock control, LocalizedMessage message)
    {
        if (_windowServices is { } services)
            services.Localization.Bind(control, TextBlock.TextProperty, message.Render);
        else
            control.Text = message.Render(_strings);
    }

    /// <summary>Retains a localization key and its argument values for a changing caption.</summary>
    private void SetLocalizedText(TextBlock control, string key, params object?[] arguments) =>
        SetMessage(control, LocalizedMessage.FromKey(key, arguments));

    /// <summary>Retains an exact source value without applying localization to its identity or contents.</summary>
    private void SetSourceText(TextBlock control, string text) => SetMessage(control, LocalizedMessage.FromText(text));

    /// <summary>Starts observed cleanup for the native unload event and legacy synchronous owners.</summary>
    public void Dispose() => _ = DisposeAndReportAsync();

    /// <summary>Cancels and drains selected-preview and conversion work before source ownership can retire.</summary>
    /// <returns>The same complete cleanup task for every caller.</returns>
    public ValueTask DisposeAsync()
    {
        if (_disposeTask is null)
        {
            var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
            _disposeTask = completion.Task;
            _ = CompleteDisposalAsync(completion);
        }
        return new ValueTask(_disposeTask);
    }

    /// <summary>Runs cleanup only after publishing its marker to any reentrant unload or owner callback.</summary>
    /// <param name="completion">The retained marker observed by every disposal caller.</param>
    private async Task CompleteDisposalAsync(TaskCompletionSource completion)
    {
        try { await DisposeCoreAsync(); completion.SetResult(); }
        catch (Exception exception) { completion.SetException(exception); }
    }

    /// <summary>Observes errors when cleanup began through an event that cannot await owner retirement.</summary>
    private async Task DisposeAndReportAsync()
    {
        try { await DisposeAsync(); }
        catch (Exception exception) { System.Diagnostics.Trace.TraceError("Asset page cleanup failed: {0}", exception); }
    }

    /// <summary>Drains selected preparation before retiring borrowed controls, then attempts every page-owned resource.</summary>
    private async Task DisposeCoreAsync()
    {
        if (_disposed) return;
        _disposed = true;
        _nativeMedia.Failed -= OnNativeMediaFailed;
        OriginalAssetContents.Failed -= OnOriginalContentsFailed;
        RetireSelection();
        Unloaded -= OnUnloaded;
        FilesTree.SelectionChanged -= FilesTree_SelectionChanged;
        _results.Search.TextChanged -= OnSearchTextChanged;
        _results.SelectVisible.Click -= SelectVisible_Click;
        _browser.Changed -= OnBrowserChanged;
        var failures = new List<Exception>();
        Release(_folders.Dispose, failures);
        Release(() => FileTableBehavior.SetIsEnabled(TreeTable, false), failures);
        Task? nativeRetirement = null;
        Task? batchRetirement = null;
        _batchCancellationRequested = true;
        try { batchRetirement = _conversionJobs.DisposeAsync().AsTask(); }
        catch (Exception exception) { failures.Add(exception); }
        // Close preparation admission and drain all superseded decodes before retiring their borrowed controls.
        _previewToken = default;
        _previewRevision = checked(_previewRevision + 1);
        _previewInputCleanupPending = true;
        try { await _previewJobs.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        _originalContentsCleanupPending = true;
        try { await DisposeOriginalContentsAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        try
        {
            await RetireFailedPreviewInputsAsync();
            _previewInputCleanupPending = false;
        }
        catch (Exception exception) { failures.Add(exception); }
        try { nativeRetirement = _nativeMedia.DisposeAsync().AsTask(); }
        catch (Exception exception)
        {
            _nativeShutdownFailure = exception;
            failures.Add(exception);
        }
        Release(_typeFilter.Dispose, failures);
        try { await DisposeThumbnailBrowserAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        Release(_browser.Dispose, failures);
        Release(DocumentPreview.Dispose, failures);
        Release(ConversionResults.Dispose, failures);
        _treeNodes.Clear();
        _focusedNode = null;
        try { await _views.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        Release(_categoryActivity.Dispose, failures);
        Release(DismissCategories, failures);
        try { await _shutdown.CancelAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        if (nativeRetirement is not null)
        {
            try { await nativeRetirement; }
            catch (Exception exception)
            {
                _nativeShutdownFailure = exception;
                failures.Add(exception);
            }
        }
        if (batchRetirement is not null)
        {
            try { await batchRetirement; }
            catch (Exception exception) { failures.Add(exception); }
        }
        if (_originalExtraction is { } extraction)
        {
            try { await extraction.DisposeAsync(); }
            catch (Exception exception) { failures.Add(exception); }
        }
        await Task.WhenAll(_pageWork.ToArray());
        try { await RetireFailedBatchInputsAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        if (_nativeShutdownFailure is null)
        {
            _nativePreviewCleanupAttempted = true;
            try { NativeAudioPreview.Dispose(); }
            catch (Exception exception)
            {
                _nativeShutdownFailure = exception;
                failures.Add(exception);
            }
        }
        Release(ImagePreview.Clear, failures);
        try { await FilesLayout.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        try { _shutdown.Dispose(); }
        catch (Exception exception) { failures.Add(exception); }
        if (failures.Count > 0) throw new AggregateException("Asset page owner cleanup failed.", failures);
    }

    /// <summary>Gets whether selected preparation still requires a successful post-drain input-cleanup observation.</summary>
    /// <remarks>Conservative during normal presentation; shutdown clears this only after every preparation has drained.</remarks>
    internal bool HasPendingPreviewInputCleanup =>
        _previewInputCleanupPending || _rejectedPreviewInputs.Count != 0;

    /// <summary>Gets whether unfinished page inputs or native retirement still prevent safe coordinated closure.</summary>
    internal bool HasPendingShutdownCleanup =>
        _disposeTask is { IsCompleted: false } || HasPendingPreviewInputCleanup || HasPendingThumbnailCleanup ||
        _failedBatchInputs.Count != 0 || _originalExtraction?.HasPendingCleanup == true || _originalContentsCleanupPending ||
        _conversionJobs.IsRunning || _pageWork.Count != 0 || _nativeShutdownFailure is not null;

    /// <summary>Retries unfinished inputs after initial teardown and retires a previously skipped native view once.</summary>
    /// <returns>Completion only after current preview, batch and native cleanup prerequisites have retired safely.</returns>
    /// <remarks>
    /// Initial disposal and its failure stay unchanged. Native session retry does not restart playback or native
    /// teardown. A native view whose disposal already failed remains blocking because its partially disposed state
    /// cannot safely be resumed; an earlier successful view disposal is never repeated.
    /// </remarks>
    /// <exception cref="InvalidOperationException">Initial page shutdown has not started.</exception>
    /// <exception cref="AggregateException">A current input, native-session prerequisite or native-view cleanup remains unresolved.</exception>
    internal async Task RetryShutdownInputCleanupAsync()
    {
        if (_disposeTask is null)
        {
            throw new InvalidOperationException("Page shutdown must start before input-cleanup retry.");
        }
        // Initial failures remain in the original disposal task and the window's diagnostic report.
        await _disposeTask.ConfigureAwait(ConfigureAwaitOptions.ContinueOnCapturedContext |
                                          ConfigureAwaitOptions.SuppressThrowing);
        List<Exception> failures = [];
        if (HasPendingThumbnailCleanup)
        {
            try { await RetryThumbnailBrowserCleanupAsync(); }
            catch (Exception failure) { failures.Add(failure); }
        }
        if (HasPendingPreviewInputCleanup)
        {
            try
            {
                await RetireFailedPreviewInputsAsync();
                _previewInputCleanupPending = false;
            }
            catch (Exception failure)
            {
                failures.Add(failure);
            }
        }
        try
        {
            await RetireFailedBatchInputsAsync();
        }
        catch (Exception failure)
        {
            failures.Add(failure);
        }
        if (_originalExtraction is { HasPendingCleanup: true } extraction)
        {
            try { await extraction.RetireInputsAsync(); }
            catch (Exception failure) { failures.Add(failure); }
        }
        if (_originalContentsCleanupPending)
        {
            try { await DisposeOriginalContentsAsync(); }
            catch (Exception failure) { failures.Add(failure); }
        }
        if (_nativeShutdownFailure is not null)
        {
            try
            {
                if (!_nativePreviewCleanupAttempted)
                {
                    await _nativeMedia.RetryInputCleanupAsync();
                    // Another caller may have completed or failed view cleanup while joining the same session retry.
                    if (!_nativePreviewCleanupAttempted)
                    {
                        _nativePreviewCleanupAttempted = true;
                        NativeAudioPreview.Dispose();
                        _nativeShutdownFailure = null;
                    }
                }
                if (_nativeShutdownFailure is { } nativeFailure)
                {
                    failures.Add(nativeFailure);
                }
            }
            catch (Exception failure)
            {
                _nativeShutdownFailure = failure;
                failures.Add(failure);
            }
        }
        if (failures.Count > 0)
        {
            throw new AggregateException("Asset page input cleanup remains pending.", failures);
        }
    }

    /// <summary>Attempts one synchronous owner release while retaining failures for the final aggregate.</summary>
    private static void Release(Action release, List<Exception> failures)
    {
        try { release(); }
        catch (Exception exception) { failures.Add(exception); }
    }

    /// <summary>Registers work before invoking callbacks so reentrant shutdown cannot miss an active owner.</summary>
    /// <param name="operation">The UI-context operation that owns its cancellation and source lease.</param>
    private async Task RunPageWorkAsync(Func<Task> operation)
    {
        if (IsWindowClosing || _windowServices is null) return;
        var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        _pageWork.Add(completion.Task);
        try { await operation(); }
        catch (OperationCanceledException) when (IsWindowClosing)
        {
            // Owner retirement intentionally cancels pending preview and conversion work.
        }
        catch (Exception exception)
        {
            if (!IsWindowClosing) SetLocalizedText(PreviewDetailText, "Preview.Error", exception.Message);
            else System.Diagnostics.Trace.TraceError("Retired asset operation failed: {0}", exception);
        }
        finally
        {
            _pageWork.Remove(completion.Task);
            completion.SetResult();
        }
    }

    /// <summary>Closes this page's category popup when its presentation ends, preserving the existing checkboxes.</summary>
    private void DismissCategories()
    {
        CategoriesButton.Flyout?.Hide();
        MidiOptionsButton.Flyout?.Hide();
    }

    private void OnUnloaded(object sender, RoutedEventArgs e)
    {
        Dispose();
    }

    /// <summary>Retires preview state before a new source scan begins.</summary>
    internal void ResetSource(BrowserSnapshot snapshot)
    {
        RetireSelection();
        CancelPreview();
        _snapshot = snapshot;
        _scan = null;
        _focusedNode = null;
        _folders.SetRoot(null, null);
        ResetThumbnailSource();
        _browser.Clear();
        _treeNodes.Clear();
        SetSourceText(SummaryText, string.Empty);
        ClearPreview();
        UpdateSelectionText();
    }

    /// <summary>Publishes only the completed selection attached to this page's current source opening.</summary>
    /// <param name="selection">The adapter created from the exact source-owned catalog.</param>
    internal void SetSelection(ScanCheckSelection selection)
    {
        var snapshot = selection.Checks.Snapshot;
        if (IsWindowClosing || !ReferenceEquals(snapshot, _snapshot) ||
            _session?.IsCurrent(snapshot) != true) return;
        RetireSelection();
        _selection = selection;
        _openFirst = true;
        selection.Checks.Changed += OnChecksChanged;
        var scan = selection.Content.Scan;
        _scan = scan;
        _folders.SetRoot(scan.Root, selection.Checks);
        PrepareThumbnailSource(selection);
        GameFolderPathText.Text = scan.RootPath;
        SetLocalizedText(SummaryText, "Assets.ConvertibleCount", CountConvertible(scan.Root));
        PopulateTree();
        ApplyTypeFilters();
        UpdateSelectionText();
    }

    /// <summary>Detaches page notifications before retiring a catalog or closing its source owner.</summary>
    private void RetireSelection()
    {
        if (_selection is not null) _selection.Checks.Changed -= OnChecksChanged;
        _selection = null;
    }

    /// <summary>Returns checks only for the currently published, nonretired source opening.</summary>
    /// <returns>The current catalog adapter, or null while scanning, retired or disposed.</returns>
    private ScanCheckSelection? CurrentSelection() => !IsWindowClosing && _snapshot is not null &&
        ReferenceEquals(_selection?.Checks.Snapshot, _snapshot) &&
        _session?.IsCurrent(_snapshot) == true ? _selection : null;

    /// <summary>Updates the count once after shared checks and mirrored row states have committed.</summary>
    /// <param name="sender">The shared controller that published the batch.</param>
    /// <param name="args">The final changed-only state batch.</param>
    private void OnChecksChanged(object? sender, AssetChecksChangedEventArgs<ScanNode> args)
    {
        if (!ReferenceEquals(sender, CurrentSelection()?.Checks)) return;
        foreach (var change in args.Changes)
            if (_thumbnailTiles.TryGetValue(change.Node, out var tile)) tile.RefreshExportCheck();
        UpdateSelectionText();
    }

    /// <summary>Attaches original asset rows once; visibility changes reuse their native wrappers.</summary>
    private void PopulateTree()
    {
        if (_scan is null) return;
        _focusedNode = null;
        _treeNodes.Clear();
        foreach (var node in AllNodes())
        {
            if (node.Kind != NodeKind.Folder) _treeNodes.Add(node, new TreeViewNode { Content = node });
        }
        _browser.Attach(_scan);
    }

    /// <summary>Changes only visible membership, leaving the original check tree and preview owner intact.</summary>
    private void OnSearchTextChanged(object sender, TextChangedEventArgs args)
    {
        if (!_disposed)
        {
            _browser.SetQuery(_results.Search.Text);
        }
    }

    /// <summary>Publishes committed search or type-filter results without interpreting them as user selection.</summary>
    private void OnBrowserChanged(object? sender, EventArgs args)
    {
        if (!_disposed) ApplyBrowserProjection();
    }

    /// <summary>Lists another folder, or the same folder with or without its subfolders, starting on its first file.</summary>
    private void OnScopeChanged()
    {
        _openFirst = true;
        ApplyBrowserProjection();
    }

    /// <summary>Publishes the same scoped asset rows in Details and Thumbnails while retaining focus.</summary>
    private void ApplyBrowserProjection()
    {
        _updatingTree = true;
        try
        {
            FilesTree.RootNodes.Clear();
            _visibleThumbnails.Clear();
            _displayedAssets.Clear();
            if (_scan is null) return;
            var scope = _folders.Scope ?? _scan.Root;
            foreach (var asset in _browser.AssetRows(scope, _folders.IncludeSubfolders, GetNodeComparer()))
            {
                FilesTree.RootNodes.Add(_treeNodes[asset]);
                _visibleThumbnails.Add(_thumbnailTiles[asset]);
                _displayedAssets.Add(asset);
            }
            OpenFirstFile();
            SynchronizeThumbnailFocus();
            if (_focusedNode is not null && _displayedAssets.Contains(_focusedNode))
                FilesTree.SelectedNode = _treeNodes[_focusedNode];
        }
        finally
        {
            _updatingTree = false;
            SetLocalizedText(_results.Status, "Assets.Items", _displayedAssets.Count);
            UpdateVisibleCheck();
        }
    }

    /// <summary>Previews the first listed file of a new source or folder unless a listed file is already open.</summary>
    private void OpenFirstFile()
    {
        if (!_openFirst || _displayedAssets.Count == 0)
        {
            return;
        }
        _openFirst = false;
        if (_focusedNode is not null && _displayedAssets.Contains(_focusedNode))
        {
            return;
        }
        if (_displayedAssets.FirstOrDefault(static node => node.Kind is not (NodeKind.Folder or NodeKind.Container)) is { } first)
        {
            // The preview method reports its own failures on the page.
            _focusedNode = first;
            _ = UpdatePreviewAsync(first);
        }
    }

    /// <summary>Updates matching asset selections when a batch category checkbox changes.</summary>
    /// <param name="sender">The category checkbox whose tag identifies the asset kind.</param>
    /// <param name="e">The checkbox click notification.</param>
    private void TypeFilter_Click(object sender, RoutedEventArgs e)
    {
        var selection = CurrentSelection();
        if (selection is null) return;
        if (sender is CheckBox toggle && toggle.Tag is string tagString
                                          && Enum.TryParse<NodeKind>(tagString, out var kind))
        {
            var selected = toggle.IsChecked == true;
            selection.Checks.Apply(_snapshot!, AllNodes().Where(node => node.Kind == kind)
                .Select(node => new AssetCheckChange<ScanNode>(node, selected)));
        }
    }

    /// <summary>Checks every shown item, or clears them when all are checked already.</summary>
    private void SelectVisible_Click(object sender, RoutedEventArgs e)
    {
        var selection = CurrentSelection();
        if (selection is null)
        {
            UpdateVisibleCheck();
            return;
        }
        var shown = _displayedAssets.Where(node => selection.FindOriginal(node) is not null).ToArray();
        var check = !shown.All(static node => node.IsChecked == true);
        selection.Checks.Apply(_snapshot!, shown.Select(node => new AssetCheckChange<ScanNode>(node, check)));
        UpdateVisibleCheck();
    }

    /// <summary>Shows whether none, some or all of the shown items are checked.</summary>
    private void UpdateVisibleCheck()
    {
        var selection = CurrentSelection();
        var shown = selection is null ? [] : _displayedAssets.Where(node => selection.FindOriginal(node) is not null).ToArray();
        _results.SelectVisible.IsEnabled = shown.Length > 0;
        bool? state = null;
        if (shown.Length == 0 || shown.All(static node => node.IsChecked != true))
        {
            state = false;
        }
        else if (shown.All(static node => node.IsChecked == true))
        {
            state = true;
        }
        _results.SelectVisible.IsChecked = state;
    }

    private void SelectFolderContents(ScanNode folder)
    {
        if (CurrentSelection() is { } selection && selection.ContainsCurrentNode(_snapshot, folder))
        {
            selection.Checks.SetChecked(selection.Checks.Snapshot, folder, true);
        }
    }

    private void DeselectAll_Click(object sender, RoutedEventArgs e)
    {
        CurrentSelection()?.Checks.Clear(_snapshot!);
    }

    /// <summary>Initializes mounted rows, including mixed states equal to the attached property's null default.</summary>
    /// <param name="sender">The newly mounted native checkbox.</param>
    /// <param name="e">The native load notification.</param>
    private void NodeCheckBox_Loaded(object sender, RoutedEventArgs e)
    {
        if (sender is CheckBox { DataContext: TreeViewNode { Content: ScanNode node } } checkBox &&
            CurrentSelection()?.ContainsCurrentNode(_snapshot!, node) == true)
        {
            checkBox.IsChecked = node.IsChecked;
        }
        if (sender is FrameworkElement element)
        {
            UpdateNodeMetadata(element);
        }
    }

    /// <summary>Exposes the existing tile's complete metadata on a mounted native list row and its keyboard container.</summary>
    /// <param name="sender">The row whose source occurrence is supplied by its original tree node.</param>
    /// <param name="args">The native load notification, without changing preview or export selection.</param>
    private void NodeMetadata_Loaded(object sender, RoutedEventArgs args)
    {
        if (sender is FrameworkElement element)
        {
            UpdateNodeMetadata(element);
        }
    }

    /// <summary>Rebinds recycled native rows and checkboxes without carrying metadata from the previous occurrence.</summary>
    /// <param name="sender">The native element whose original tree-node context changed.</param>
    /// <param name="args">The native context notification; a retired or unmatched context clears the bindings.</param>
    private void NodeMetadata_DataContextChanged(FrameworkElement sender, DataContextChangedEventArgs args) =>
        UpdateNodeMetadata(sender);

    /// <summary>Releases metadata bindings when a row leaves presentation, ignoring a delayed event after remounting.</summary>
    /// <param name="sender">The row or checkbox being removed from the native presentation.</param>
    /// <param name="args">The native unload notification, without retiring the borrowed source or tile.</param>
    private void NodeMetadata_Unloaded(object sender, RoutedEventArgs args)
    {
        if (sender is FrameworkElement { IsLoaded: false } element)
        {
            UpdateNodeMetadata(element, clear: true);
        }
    }

    /// <summary>Shares one observable metadata source with the row, checkbox and exact native tree-item container.</summary>
    /// <param name="element">The existing row or checkbox, whose source identity and selection remain unchanged.</param>
    /// <param name="clear">Whether the element is retiring and must release its borrowed metadata binding.</param>
    private void UpdateNodeMetadata(FrameworkElement element, bool clear = false)
    {
        var previous = element.GetBindingExpression(AutomationProperties.HelpTextProperty)?.ParentBinding.Source;
        ScanBrowserTile? tile = null;
        if (!clear && element.DataContext is TreeViewNode { Content: ScanNode node } &&
            CurrentSelection()?.ContainsCurrentNode(_snapshot!, node) == true)
        {
            _thumbnailTiles.TryGetValue(node, out tile);
        }
        SetNodeMetadataBindings(element, tile);
        if (element is not Grid || !FileTableBehavior.GetIsRow(element))
        {
            return;
        }

        var parent = VisualTreeHelper.GetParent(element);
        while (parent is not null && parent is not TreeViewItem)
        {
            parent = VisualTreeHelper.GetParent(parent);
        }
        if (parent is not TreeViewItem container)
        {
            return;
        }
        var sameRow = ReferenceEquals(FilesTree.NodeFromContainer(container), element.DataContext);
        if (sameRow || previous is ScanBrowserTile && ReferenceEquals(previous,
                container.GetBindingExpression(AutomationProperties.HelpTextProperty)?.ParentBinding.Source))
        {
            SetNodeMetadataBindings(container, sameRow ? tile : null);
        }
    }

    /// <summary>Binds full metadata and the tree item's display name, retaining live updates and clearing recycled rows.</summary>
    /// <param name="element">The retained native row, checkbox or keyboard-focusable tree item.</param>
    /// <param name="tile">The exact existing source tile, or null to release stale bindings.</param>
    private static void SetNodeMetadataBindings(FrameworkElement element, ScanBrowserTile? tile)
    {
        if (tile is null)
        {
            element.ClearValue(ToolTipService.ToolTipProperty);
            element.ClearValue(AutomationProperties.HelpTextProperty);
            if (element is TreeViewItem)
            {
                element.ClearValue(AutomationProperties.NameProperty);
            }
            return;
        }
        if (element is TreeViewItem)
        {
            element.SetBinding(AutomationProperties.NameProperty, new Binding
            {
                Source = tile,
                Path = new PropertyPath(nameof(ScanBrowserTile.DisplayName)),
                Mode = BindingMode.OneWay
            });
        }
        element.SetBinding(ToolTipService.ToolTipProperty, new Binding
        {
            Source = tile,
            Path = new PropertyPath(nameof(ScanBrowserTile.PresentationMetadata)),
            Mode = BindingMode.OneWay
        });
        element.SetBinding(AutomationProperties.HelpTextProperty, new Binding
        {
            Source = tile,
            Path = new PropertyPath(nameof(ScanBrowserTile.PresentationMetadata)),
            Mode = BindingMode.OneWay
        });
    }

    private void NodeCheckBox_Click(object sender, RoutedEventArgs e)
    {
        if (sender is not CheckBox cb) return;
        if (cb.DataContext is not TreeViewNode tvn) return;
        if (tvn.Content is not ScanNode node) return;

        var selection = CurrentSelection();
        if (selection is null || !selection.ContainsCurrentNode(_snapshot!, node)) return;
        selection.Checks.SetChecked(_snapshot!, node, node.Children.Count > 0 ? cb.IsChecked == true : cb.IsChecked);
        cb.IsChecked = node.IsChecked;
    }

    /// <summary>Focuses the selected source row and requests its preview without changing checked exports.</summary>
    /// <param name="sender">The source tree whose exact selected node owns preview focus.</param>
    /// <param name="args">The current tree selection event; source replacement can invalidate its row.</param>
    private async void FilesTree_SelectionChanged(
        TreeView sender,
        TreeViewSelectionChangedEventArgs args)
    {
        if (_disposed || _updatingTree) return;
        if (args.AddedItems.Count == 0)
        {
            if (FilesTree.SelectedItem is TreeViewNode current && current.Content is ScanNode focused &&
                CurrentSelection()?.ContainsCurrentNode(_snapshot!, focused) == true) return;
            if (_focusedNode is not null && _browser.Contains(_focusedNode) && !_browser.IsVisible(_focusedNode)) return;
            _focusedNode = null;
            SynchronizeThumbnailFocus();
            CancelPreview();
            ClearPreview();
            return;
        }
        if (args.AddedItems[0] is not TreeViewNode tvn) return;
        if (tvn.Content is not ScanNode node) return;
        if (!_browser.Contains(node) || ReferenceEquals(_focusedNode, node)) return;
        _focusedNode = node;
        SynchronizeThumbnailFocus();
        await UpdatePreviewAsync(node);
    }

    /// <summary>Captures the exact selected source and transfers preparation to the shared retained owner before yielding.</summary>
    /// <param name="node">The current scan row, including its original resource-language identity.</param>
    /// <returns>Completion after preparation and its first input release, with current failures reported by this page.</returns>
    private async Task UpdatePreviewAsync(ScanNode node)
    {
        var selection = CurrentSelection();
        if (selection is null || !selection.ContainsCurrentNode(_snapshot!, node))
        {
            return;
        }
        _originalExtraction?.RefreshAvailability();
        var snapshot = selection.Checks.Snapshot;
        var revision = checked(++_previewRevision);
        _previewToken = default;
        MediaInputOwner? inputOwner = null;
        var transferred = false;
        try
        {
            inputOwner = new MediaInputOwner(snapshot.AcquireLease());
            _previewInputCleanupPending = true;
            var preparation = _previewJobs.RunRetainedOnContextAsync(
                token => PrepareSelectedPreviewAsync(node, selection, snapshot, revision, token),
                inputOwner, snapshot.CancellationToken);
            transferred = true;
            await preparation;
        }
        catch (Exception failure)
        {
            if (!transferred && inputOwner is not null)
            {
                // Retain caller-owned rejection before cleanup can yield or reenter shutdown.
                _rejectedPreviewInputs.Add(inputOwner, failure);
                try
                {
                    await inputOwner.DisposeAsync();
                    _rejectedPreviewInputs.Remove(inputOwner);
                }
                catch (Exception cleanup)
                {
                    failure.Data["BatchConverterPage.PreviewInputCleanupFailure"] = cleanup;
                    failure.Data["BatchConverterPage.PreviewInputRetirement"] = inputOwner;
                }
            }
            System.Diagnostics.Trace.TraceError("Selected preview preparation or retirement failed: {0}", failure);
            if (IsCurrentPreview(snapshot, node, revision))
            {
                ClearPreview();
                if (IsCurrentPreview(snapshot, node, revision))
                {
                    SetLocalizedText(PreviewDetailText, "Preview.Error", failure.Message);
                }
            }
        }
    }

    /// <summary>Prepares one newest selection while Shared retains its source and single preparation slot.</summary>
    /// <param name="node">The original selected row; browsing focus never changes export checks.</param>
    /// <param name="selection">The source/check adapter captured before admission; export checks can still change.</param>
    /// <param name="snapshot">The exact source opening retained independently of native playback.</param>
    /// <param name="revision">The page presentation revision captured before cancellation or control callbacks.</param>
    /// <param name="cancellationToken">Shared's selection token, retained until replacement, clear or shutdown.</param>
    private async Task PrepareSelectedPreviewAsync(ScanNode node, ScanCheckSelection selection,
        BrowserSnapshot snapshot, long revision, CancellationToken cancellationToken)
    {
        // Retry old failed owners before beginning another decode; this request's lease is already registered.
        await RetireFailedPreviewInputsAsync();
        await ClearOriginalPreviewAsync();
        cancellationToken.ThrowIfCancellationRequested();
        if (!IsCurrentPreview(snapshot, node, revision))
        {
            return;
        }
        _previewToken = cancellationToken;
        ImagePreview.Clear();
        DocumentPreview.Clear();
        DocumentPreview.Visibility = Visibility.Collapsed;
        PreviewTitleText.Visibility = Visibility.Visible;
        SetSourceText(PreviewTitleText, node.DisplayName);
        SetSourceText(PreviewDetailText, node.Detail);
        PreviewBodyRow.Height = new GridLength(1, GridUnitType.Star);
        if (node.Kind is NodeKind.Folder or NodeKind.Container)
        {
            PreviewKindText.Visibility = Visibility.Collapsed;
            PreviewActionsHost.Visibility = Visibility.Collapsed;
        }
        else
        {
            PreviewKindText.Visibility = Visibility.Visible;
            PreviewActionsHost.Visibility = Visibility.Visible;
            SetLocalizedText(PreviewKindText, "Assets.Category." + node.Kind);
        }
        TeardownMediaPlayer();
        ResetTransportUi();
        cancellationToken.ThrowIfCancellationRequested();
        if (!IsCurrentPreview(snapshot, node, revision))
        {
            return;
        }
        switch (node.Kind)
        {
            case NodeKind.LooseBmp:
                await ShowImagePreviewAsync(node, null, snapshot, cancellationToken);
                break;

            case NodeKind.BitmapDescriptor:
                await ShowImagePreviewAsync(node, BitmapResourceConverter.RenderToPngStream, snapshot, cancellationToken);
                break;

            case NodeKind.RawBitmap:
                await ShowImagePreviewAsync(node, RawBitmapConverter.RenderToPngStream, snapshot, cancellationToken);
                break;

            case NodeKind.Cursor:
                await ShowImagePreviewAsync(node, CursorConverter.RenderToPngStream, snapshot, cancellationToken);
                break;

            case NodeKind.Icon:
                await ShowImagePreviewAsync(node, IconConverter.RenderToPngStream, snapshot, cancellationToken);
                break;

            case NodeKind.StandardBitmap:
                await ShowImagePreviewAsync(node, StandardBitmapConverter.RenderToPngStream, snapshot, cancellationToken);
                break;

            case NodeKind.LooseWav:
            case NodeKind.EmbeddedWav:
                await ShowWavePreviewAsync(node, selection, cancellationToken);
                break;

            case NodeKind.LooseMid:
                await ShowWavePreviewAsync(node, selection, cancellationToken);
                break;

            case NodeKind.StringTable:
            case NodeKind.RcDataText:
                await ShowDocumentPreviewAsync(node, snapshot, cancellationToken);
                break;

            case NodeKind.Unsupported when node.RawOriginal is { } original:
                await ShowOriginalPreviewAsync(original, node, snapshot, revision, cancellationToken);
                break;

            default:
                ClearPreview();
                break;
        }
    }

    private async Task ShowOriginalPreviewAsync(AssetCatalogEntry entry, ScanNode node, BrowserSnapshot snapshot,
        long revision, CancellationToken token)
    {
        AssetContentReader? reader = null;
        try
        {
            reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
            token.ThrowIfCancellationRequested();
            if (!IsCurrentPreview(snapshot, node, revision)) return;
            ImagePreview.Visibility = Visibility.Collapsed;
            AudioTransportPanel.Visibility = Visibility.Collapsed;
            PreviewPlaceholder.Visibility = Visibility.Collapsed;
            OriginalAssetContents.Visibility = Visibility.Visible;
            OriginalAssetContents.SetPresentationActive(true);
            var transferred = reader;
            reader = null;
            await OriginalAssetContents.SetReaderAsync(transferred);
        }
        catch (Exception failure)
        {
            if (failure.Data[CatalogContentPreparation.RetirementDataKey] is MediaInputOwner owner)
                _rejectedPreviewInputs.TryAdd(owner, failure);
            throw;
        }
        finally
        {
            if (reader is not null)
            {
                try { await reader.DisposeAsync(); }
                catch (Exception failure)
                {
                    _rejectedPreviewInputs.Add(new MediaInputOwner(reader), failure);
                    throw;
                }
            }
        }
    }

    private Task ClearOriginalPreviewAsync()
    {
        OriginalAssetContents.Visibility = Visibility.Collapsed;
        OriginalAssetContents.SetPresentationActive(false);
        return OriginalAssetContents.ClearAsync();
    }

    private async Task DisposeOriginalContentsAsync()
    {
        await OriginalAssetContents.DisposeAsync();
        _originalContentsCleanupPending = false;
    }

    private void OnOriginalContentsFailed(object? sender, Exception failure)
    {
        if (!IsWindowClosing && OriginalAssetContents.Visibility == Visibility.Visible)
            SetLocalizedText(PreviewDetailText, "Preview.Error", failure.Message);
    }

    /// <summary>Invalidates visible publication and asks Shared to cancel without releasing an active preparation's input.</summary>
    private void CancelPreview()
    {
        _previewRevision = checked(_previewRevision + 1);
        _previewToken = default;
        _previewJobs.Cancel();
    }

    /// <summary>Rejects delayed admission, completion and failure after logical selection or source replacement.</summary>
    /// <param name="snapshot">The exact source opening captured before the request's first yield.</param>
    /// <param name="node">The selected language-specific catalog row.</param>
    /// <param name="revision">The presentation revision originally admitted by this page.</param>
    /// <returns>Whether the original request still owns the current page presentation.</returns>
    private bool IsCurrentPreview(BrowserSnapshot snapshot, ScanNode node, long revision) =>
        !IsWindowClosing && revision == _previewRevision && ReferenceEquals(_focusedNode, node) &&
        ReferenceEquals(snapshot, _snapshot) && _session?.IsCurrent(snapshot) == true &&
        CurrentSelection()?.ContainsCurrentNode(snapshot, node) == true;

    /// <summary>Retries failed Shared inputs and rejected caller-owned roots without rerunning preparation or playback.</summary>
    /// <returns>Completion after both owner groups are visited, preserving independent cleanup errors.</returns>
    private async Task RetireFailedPreviewInputsAsync()
    {
        List<Exception> failures = [];
        try
        {
            await _previewJobs.RetryRetainedInputCleanupAsync();
        }
        catch (Exception failure)
        {
            failures.Add(failure);
        }
        foreach (var input in _rejectedPreviewInputs.ToArray())
        {
            try
            {
                await input.Key.DisposeAsync();
                _rejectedPreviewInputs.Remove(input.Key);
            }
            catch (Exception failure)
            {
                failures.Add(new AggregateException("Rejected preview input retirement failed.", input.Value, failure));
            }
        }
        if (failures.Count > 0)
        {
            throw new AggregateException("Selected preview input retirement failed.", failures);
        }
    }

    /// <summary>Awaits the selected image's native decode before publishing into the retained shared surface.</summary>
    /// <param name="node">The exact scan row, including resource language and frame-strip identity.</param>
    /// <param name="render">The existing game decoder, or null for a loose bitmap file.</param>
    /// <param name="snapshot">The exact leased source opening that produced this scan row.</param>
    /// <param name="cancellationToken">The linked source, selection and page lifetime.</param>
    private async Task ShowImagePreviewAsync(ScanNode node, Action<ScanNode, Stream, CancellationToken>? render,
        BrowserSnapshot snapshot, CancellationToken cancellationToken)
    {
        ShowImagePreview();
        ImagePreview.SetLoading(true);
        var bitmap = await ImagePreviewDecoder.DecodeAsync(node, render, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        if (IsWindowClosing || _previewToken != cancellationToken || !ReferenceEquals(snapshot, _snapshot) ||
            _session?.IsCurrent(snapshot) != true) return;
        ImagePreview.SetSource(bitmap);
    }

    /// <summary>Adapts original resource text to the shared native inspector after cancellable background preparation.</summary>
    /// <param name="node">The current string-table block or language-specific prose resource.</param>
    /// <param name="snapshot">The source generation retained by the caller's preview lease.</param>
    /// <param name="cancellationToken">Cancels obsolete selection, source or window work before publication.</param>
    private async Task ShowDocumentPreviewAsync(ScanNode node, BrowserSnapshot snapshot,
        CancellationToken cancellationToken)
    {
        if (node.Kind == NodeKind.StringTable && node.ResourceNameId is null)
        {
            ClearPreview();
            SetLocalizedText(PreviewDetailText, "Preview.StringTableUnavailable");
            return;
        }

        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreview.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;

        try
        {
            var document = await ScanDocumentPreparation.PrepareAsync(node, snapshot, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            if (!IsCurrentDocumentPreview(snapshot, cancellationToken)) return;
            DocumentPreview.SetDocument(document, sourceCancellation: snapshot.CancellationToken);
            DocumentPreview.Visibility = Visibility.Visible;
            PreviewTitleText.Visibility = Visibility.Collapsed;
            SetSourceText(PreviewDetailText, string.Empty);
        }
        catch (OperationCanceledException) when (cancellationToken.IsCancellationRequested)
        {
            // The replacement source or selection owns the visible preview.
        }
        catch (Exception ex)
        {
            if (!IsCurrentDocumentPreview(snapshot, cancellationToken)) return;
            DocumentPreview.Clear();
            SetLocalizedText(PreviewDetailText,
                node.Kind == NodeKind.StringTable ? "Preview.StringsError" : "Preview.TextError", ex.Message);
        }
    }

    /// <summary>Rejects delayed resource completion or errors after selection, source replacement or shutdown.</summary>
    /// <param name="snapshot">The source that began resource preparation.</param>
    /// <param name="cancellationToken">The exact selection operation still owning this preview.</param>
    /// <returns>Whether that operation can update the current native inspector.</returns>
    private bool IsCurrentDocumentPreview(BrowserSnapshot snapshot, CancellationToken cancellationToken) =>
        !IsWindowClosing && !cancellationToken.IsCancellationRequested && _previewToken == cancellationToken &&
        ReferenceEquals(snapshot, _snapshot) && _session?.IsCurrent(snapshot) == true;

    private void ShowAudioPreview(ScanNode node)
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreview.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Visible;
        // The player keeps its own height, so Extract this file stands right under it.
        PreviewBodyRow.Height = GridLength.Auto;
    }

    private void ShowImagePreview()
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreview.Visibility = Visibility.Visible;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
    }

    private void ClearPreview()
    {
        _ = RunPageWorkAsync(ClearOriginalPreviewAsync);
        _originalExtraction?.RefreshAvailability();
        TeardownMediaPlayer();
        PreviewPlaceholder.Visibility = Visibility.Visible;
        ImagePreview.Visibility = Visibility.Collapsed;
        ImagePreview.Clear();
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
        DocumentPreview.Clear();
        // With nothing open the pane shows only its placeholder; the tab already says Preview.
        PreviewKindText.Visibility = Visibility.Collapsed;
        PreviewTitleText.Visibility = Visibility.Collapsed;
        PreviewActionsHost.Visibility = Visibility.Collapsed;
        PreviewBodyRow.Height = new GridLength(1, GridUnitType.Star);
        SetSourceText(PreviewDetailText, string.Empty);
        ResetTransportUi();
    }

    /// <summary>Clears the shared transport after the page retires the previous preview source.</summary>
    private void ResetTransportUi()
    {
        NativeAudioPreview.Visibility = Visibility.Collapsed;
    }

    /// <summary>Prepares one exact WAVE or MIDI occurrence through the shared Windows-first player and independent waveform cursor.</summary>
    /// <param name="node">The selected original loose or language-specific embedded resource.</param>
    /// <param name="selection">The current source catalog containing that exact node.</param>
    /// <param name="cancellationToken">The retained selection lifetime; the session independently owns playback inputs.</param>
    private async Task ShowWavePreviewAsync(ScanNode node, ScanCheckSelection selection,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var snapshot = selection.Checks.Snapshot;
        var entry = selection.Content.Catalog.First(item => ReferenceEquals(item.ConvertibleNode, node));
        var reference = new AssetReference(snapshot.Source.Id, entry.Id);
        ShowAudioPreview(node);
        NativeAudioPreview.Visibility = Visibility.Visible;
        // Shared retains this selection token after preparation; playback owns a separate prepared-input/source lease.
        var midiOptions = _midiOptions;
        await _nativeMedia.ReplaceAsync(token => PrepareAudioInputAsync(node, snapshot, reference, midiOptions, token),
            autoPlay: false, cancellationToken: cancellationToken);
    }

    /// <summary>Transfers immutable encoded bytes and a separate source lease to native playback and waveform ownership.</summary>
    /// <param name="node">The original audio node with its resource-language interpretation.</param>
    /// <param name="snapshot">The exact source generation retained through playback and analysis.</param>
    /// <param name="reference">The source catalog identity; display names do not replace occurrence identity.</param>
    /// <param name="cancellationToken">The shared session's current preparation and source lifetime.</param>
    /// <returns>An owned input whose retirement drains readers before deleting staging and releasing its source.</returns>
    /// <param name="midiOptions">The captured bank policy, independent of later controls or jobs.</param>
    private async Task<PreparedMediaInput> PrepareAudioInputAsync(ScanNode node, BrowserSnapshot snapshot,
        AssetReference reference, MidiRenderOptions midiOptions, CancellationToken cancellationToken)
    {
        BrowserLease? lease = snapshot.AcquireLease();
        PreparedMediaFile? prepared = null;
        try
        {
            var isMidi = node.Kind == NodeKind.LooseMid;
            prepared = isMidi ? await ScanMidiPreparation.PrepareAsync(node, cancellationToken)
                : await ScanWavePreparation.PrepareAsync(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var input = new MediaDecoderInput(prepared.FilePath, Path.GetFileName(node.FilePath), reference);
            var owner = new MediaInputOwner(prepared, lease);
            prepared = null;
            lease = null; // WindowsFirstMediaInput owns both prerequisites on entry, including failed admission.
            var decoders = isMidi ? OregonAudioDecoderProviders.ForMidi(midiOptions) : _waveDecoders;
            // A file codec cannot honor a caller-selected synthesis bank. Keep the native player but supply its PCM.
            if (isMidi && (midiOptions.SoundFontPath is not null || midiOptions.DlsPath is not null))
                return await WindowsFirstMediaInput.CreateDecodedAsync(input, owner, decoders, cancellationToken);
            return await WindowsFirstMediaInput.CreateAsync(input, owner, decoders, cancellationToken);
        }
        catch (Exception failure)
        {
            if (lease is not null)
            {
                if (ScanWavePreparation.GetInputRetirement(failure) is { } staging)
                {
                    // Failed staging still depends on this source. Shared retains and reports failed cleanup.
                    failure.Data[WindowsFirstMediaInput.RetirementDataKey] = new MediaInputOwner(staging, lease);
                }
                else
                {
                    var owner = prepared is null ? new MediaInputOwner(lease) : new MediaInputOwner(prepared, lease);
                    try { await owner.DisposeAsync(); }
                    catch (Exception cleanup)
                    {
                        // Retain unfinished prerequisites before Shared suppresses an obsolete preparation error.
                        failure.Data[WindowsFirstMediaInput.RetirementDataKey] = owner;
                        failure.Data[WindowsFirstMediaInput.CleanupFailureDataKey] = cleanup;
                    }
                }
            }
            throw;
        }
    }

    /// <summary>Detaches current playback immediately and observes its asynchronous waveform/input retirement.</summary>
    private void TeardownMediaPlayer() => _ = RunPageWorkAsync(RetireNativeMediaAsync);

    /// <summary>Reports obsolete cleanup failures diagnostically, preserving the newly selected preview's details.</summary>
    /// <returns>Completion after the shared owner attempted retirement; failed owners remain with that session.</returns>
    private async Task RetireNativeMediaAsync()
    {
        try { await _nativeMedia.ClearAsync(); }
        catch (Exception failure)
        {
            System.Diagnostics.Trace.TraceError("Previous audio cleanup failed: {0}", failure);
        }
    }

    /// <summary>Reports a current native source failure without replacing the independently controlled media pane.</summary>
    /// <param name="sender">The retained shared native session.</param>
    /// <param name="message">The current platform or decoder failure description.</param>
    private void OnNativeMediaFailed(object? sender, string message)
    {
        if (!_disposed && NativeAudioPreview.Visibility == Visibility.Visible && CurrentSelection() is not null)
            SetLocalizedText(PreviewDetailText, "Preview.Error", message);
    }

    private void UpdateSelectionText()
    {
        var selection = CurrentSelection();
        var selected = selection?.Checks.SelectedCount ?? 0;
        SetMessage(SelectionText, selected == 1 ? LocalizedMessage.FromKey("Assets.OneSelected")
            : LocalizedMessage.FromKey("Assets.ManySelected", selected));
        BatchConvertButton.IsEnabled = !_batchActive && selection?.HasCheckedConversions == true;
        UpdateVisibleCheck();
        ReplaceExistingOutputsCheckBox.IsEnabled = !_batchActive;
        _originalExtraction?.RefreshAvailability();
    }

    private void ApplyTypeFilters()
    {
        var selection = CurrentSelection();
        if (selection is null) return;
        selection.Checks.Apply(_snapshot!, AllNodes().Where(node => node.IsConvertible)
            .Select(node => new AssetCheckChange<ScanNode>(node, NodePassesFilters(node))));
    }

    private bool NodePassesFilters(ScanNode node)
    {
        return node.Kind switch
        {
            NodeKind.BitmapDescriptor => BitmapFilterToggle.IsChecked == true,
            NodeKind.RawBitmap => RawBitmapFilterToggle.IsChecked == true,
            NodeKind.StandardBitmap => StandardBitmapFilterToggle.IsChecked == true,
            NodeKind.Cursor => CursorFilterToggle.IsChecked == true,
            NodeKind.Icon => IconFilterToggle.IsChecked == true,
            NodeKind.EmbeddedWav => EmbeddedWavFilterToggle.IsChecked == true,
            NodeKind.StringTable => StringsFilterToggle.IsChecked == true,
            NodeKind.RcDataText => RcDataTextFilterToggle.IsChecked == true,
            NodeKind.LooseBmp => LooseBmpFilterToggle.IsChecked == true,
            NodeKind.LooseMid => MidiFilterToggle.IsChecked == true,
            NodeKind.LooseWav => WaveFilterToggle.IsChecked == true,
            _ => true
        };
    }

    private IEnumerable<ScanNode> AllNodes()
    {
        if (_scan is null) yield break;
        yield return _scan.Root;
        foreach (var node in _scan.Root.Descendants())
        {
            yield return node;
        }
    }

    private static int CountConvertible(ScanNode root) =>
        root.Descendants().Count(n => n.IsConvertible) + (root.IsConvertible ? 1 : 0);

    /// <summary>Applies Shared's requested order independently to each visible set of original siblings.</summary>
    /// <param name="property">The invariant native TreeViewNode property path supplied by the selected header.</param>
    /// <param name="ascending">Whether that header requests ascending order within the existing structural groups.</param>
    /// <returns>True when the current page accepted the known sort key without replacing the native tree source.</returns>
    private bool SortTreeSiblings(string property, bool ascending)
    {
        if (IsWindowClosing) return false;
        ScanNodeSortColumn? column = property switch
        {
            "Content.DisplayName" => ScanNodeSortColumn.Name,
            "Content.Detail" => ScanNodeSortColumn.Detail,
            "Content.SizeBytes" => ScanNodeSortColumn.Size,
            _ => null
        };
        if (column is null) return false;
        _sortColumn = column.Value;
        _sortDescending = !ascending;
        ApplyBrowserProjection();
        return true;
    }

    /// <summary>Creates the portable original sibling-order policy for both native tree and thumbnail projection.</summary>
    /// <returns>The comparer using the current user-selected column and direction.</returns>
    private ScanNodeComparer GetNodeComparer() => new(_sortColumn, _sortDescending);
}
