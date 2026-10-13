using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Automation;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Playback;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Playback;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Playback;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Playback;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage : UserControl, IDisposable, IAsyncDisposable
{
    private IStringCatalog _strings = AppStrings.Create();
    private MidiPlaybackSession? _midiSession;
    private readonly NativeMediaSession _nativeMedia;
    private readonly DecodedMediaProviderChain _waveDecoders = new([]);
    private readonly MediaWaveformCacheOptions? _waveformCache =
        MediaWaveformCacheOptions.ForApplication(ViewerPreferences.ApplicationId);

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
    private CancellationTokenSource? _previewCts;
    private CancellationTokenSource? _batchCts;
    private bool _disposed;
    private Task? _disposeTask;
    private readonly HashSet<Task> _pageWork = [];
    private SortColumn _sortColumn = SortColumn.Name;
    private bool _sortDescending;

    public BatchConverterPage()
    {
        InitializeComponent();
        _nativeMedia = new NativeMediaSession(NativeAudioPreview);
        _nativeMedia.Failed += OnNativeMediaFailed;
        BrowserFilters.SearchChanged += OnSearchChanged;
        _browser.Changed += OnBrowserChanged;
        _categoryActivity = new PresentationActivity(this, DismissCategories);
        SetLocalizedText(PreviewTitleText, "Preview.Title");
        UpdateSelectionText();
        RefreshLocalization(_strings);
        Unloaded += OnUnloaded;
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
        SetCaption(SelectAllButton, "Assets.SelectAll");
        SetCaption(DeselectAllButton, "Assets.DeselectAll");
        SetLocalizedText(NameHeaderText, "Assets.Name");
        SetLocalizedText(DetailsHeaderText, "Assets.Details");
        SetLocalizedText(SizeHeaderText, "Assets.Size");
        SetAccessibility(NameHeaderButton, "Assets.Name", "Assets.Sort.Name");
        SetAccessibility(DetailsHeaderButton, "Assets.Details", "Assets.Sort.Detail");
        SetAccessibility(SizeHeaderButton, "Assets.Size", "Assets.Sort.Size");
        SetAccessibility(DocumentPreview, "Preview.Title", "Assets.DocumentPreview");
        SetLocalizedText(PreviewPlaceholder, "Preview.Empty");
        SetCaption(CancelConvertButton, "Batch.Cancel");
        SetCaption(BatchConvertButton, "Batch.Convert");
        SetAccessibility(CancelConvertButton, "Batch.Cancel", "Assets.CancelConversion");
        SetAccessibility(BatchConvertButton, "Batch.Convert", "Assets.BatchConvert");
        SetAccessibility(FilesTree, "Assets.Tree", "Assets.Tree");
        SetAccessibility(ConversionProgress, "Batch.ProgressAutomationName", "Assets.ConversionProgress");
        AudioTransport.RefreshLocalization(PlaybackStrings.Create(strings.Culture,
            strings is DisplayLanguage { IsPseudoLocalized: true } or StringCatalog { PseudoLocalize: true }));
        if (MainWindow.Instance is { } window)
        {
            ImagePreview.SetLocalization(window.Localization);
            PreviewPanels.Initialize(window.Localization, "Assets.Tree", null, "Assets");
        }
        foreach (var tile in _thumbnailTiles.Values) tile.SetDisplayCatalog(strings);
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
        if (MainWindow.Instance is { } window)
            window.Localization.Bind(control, TextBlock.TextProperty, message.Render);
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

    /// <summary>Retires all active work and attempts every page-owned resource even if another cleanup fails.</summary>
    private async Task DisposeCoreAsync()
    {
        if (_disposed) return;
        _disposed = true;
        _nativeMedia.Failed -= OnNativeMediaFailed;
        RetireSelection();
        Unloaded -= OnUnloaded;
        FilesTree.SelectionChanged -= FilesTree_SelectionChanged;
        BrowserFilters.SearchChanged -= OnSearchChanged;
        _browser.Changed -= OnBrowserChanged;
        var failures = new List<Exception>();
        Task? nativeRetirement = null;
        try { nativeRetirement = _nativeMedia.DisposeAsync().AsTask(); }
        catch (Exception exception) { failures.Add(exception); }
        Release(VisibilityFilters.Dispose, failures);
        try { await DisposeThumbnailBrowserAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        Release(_browser.Dispose, failures);
        Release(DocumentPreview.Dispose, failures);
        _treeNodes.Clear();
        _focusedNode = null;
        try { await BrowserFilters.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        Release(_categoryActivity.Dispose, failures);
        Release(DismissCategories, failures);
        try { await _shutdown.CancelAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        if (nativeRetirement is not null)
        {
            try { await nativeRetirement; }
            catch (Exception exception) { failures.Add(exception); }
        }
        Release(TeardownMidiPlayer, failures);
        await Task.WhenAll(_pageWork.ToArray());
        Release(AudioTransport.Dispose, failures);
        Release(NativeAudioPreview.Dispose, failures);
        Release(ImagePreview.Clear, failures);
        Release(PreviewPanels.Dispose, failures);
        try { _shutdown.Dispose(); }
        catch (Exception exception) { failures.Add(exception); }
        if (failures.Count > 0) throw new AggregateException("Asset page owner cleanup failed.", failures);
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
        if (_disposed) return;
        var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        _pageWork.Add(completion.Task);
        try { await operation(); }
        catch (OperationCanceledException) when (_disposed)
        {
            // Owner retirement intentionally cancels pending preview and conversion work.
        }
        catch (Exception exception)
        {
            if (!_disposed) SetLocalizedText(PreviewDetailText, "Preview.Error", exception.Message);
            else System.Diagnostics.Trace.TraceError("Retired asset operation failed: {0}", exception);
        }
        finally
        {
            _pageWork.Remove(completion.Task);
            completion.SetResult();
        }
    }

    /// <summary>Closes this page's category popup when its presentation ends, preserving the existing checkboxes.</summary>
    private void DismissCategories() => CategoriesButton.Flyout?.Hide();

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
        if (_disposed || !ReferenceEquals(snapshot, _snapshot) ||
            MainWindow.Instance?.Workspace.Session.IsCurrent(snapshot) != true) return;
        RetireSelection();
        _selection = selection;
        selection.Checks.Changed += OnChecksChanged;
        var scan = selection.Content.Scan;
        _scan = scan;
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
    private ScanCheckSelection? CurrentSelection() => !_disposed && _snapshot is not null &&
        ReferenceEquals(_selection?.Checks.Snapshot, _snapshot) &&
        MainWindow.Instance?.Workspace.Session.IsCurrent(_snapshot) == true ? _selection : null;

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

    /// <summary>Attaches original source nodes once; visibility changes reuse their native wrappers and expansion.</summary>
    private void PopulateTree()
    {
        if (_scan is null) return;
        _focusedNode = null;
        _treeNodes.Clear();
        foreach (var node in AllNodes())
        {
            _treeNodes.Add(node, new TreeViewNode
            {
                Content = node,
                IsExpanded = node.Kind is NodeKind.Folder or NodeKind.Container
            });
        }
        _browser.Attach(_scan);
    }

    /// <summary>Changes only visible membership, leaving the original check tree and preview owner intact.</summary>
    private void OnSearchChanged(object? sender, EventArgs args)
    {
        if (!_disposed) _browser.SetQuery(BrowserFilters.Query);
    }

    /// <summary>Publishes committed search or type-filter results without interpreting them as user selection.</summary>
    private void OnBrowserChanged(object? sender, EventArgs args)
    {
        if (!_disposed) ApplyBrowserProjection();
    }

    /// <summary>Reuses source wrappers, sorting visible siblings while retaining focus and session-only expansion.</summary>
    private void ApplyBrowserProjection()
    {
        var expansion = _treeNodes.Values.Select(node => (Node: node, Expanded: node.IsExpanded)).ToArray();
        _updatingTree = true;
        try
        {
            FilesTree.RootNodes.Clear();
            foreach (var node in _treeNodes.Values) node.Children.Clear();
            if (_scan is null) return;
            var comparer = GetNodeComparer();
            foreach (var source in _browser.VisibleItems)
            {
                if (ReferenceEquals(source, _scan.Root) && source.Kind == NodeKind.Folder) continue;
                var wrapper = _treeNodes[source];
                foreach (var child in source.Children.Where(_browser.IsVisible).OrderBy(node => node, comparer))
                    wrapper.Children.Add(_treeNodes[child]);
            }
            var roots = _scan.Root.Kind == NodeKind.Folder ? _scan.Root.Children.AsEnumerable() : [_scan.Root];
            foreach (var root in roots.Where(_browser.IsVisible).OrderBy(node => node, comparer))
                FilesTree.RootNodes.Add(_treeNodes[root]);
            if (_focusedNode is not null && _browser.IsVisible(_focusedNode))
                FilesTree.SelectedNode = _treeNodes[_focusedNode];
            ApplyThumbnailProjection();
        }
        finally
        {
            foreach (var entry in expansion) entry.Node.IsExpanded = entry.Expanded;
            _updatingTree = false;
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

    private void SelectAll_Click(object sender, RoutedEventArgs e)
    {
        var selection = CurrentSelection();
        if (selection is null) return;
        selection.Checks.Apply(_snapshot!, AllNodes().Where(node => node.IsConvertible && NodePassesFilters(node))
            .Select(node => new AssetCheckChange<ScanNode>(node, true)));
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
            checkBox.IsChecked = node.IsChecked;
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
        await RunPageWorkAsync(() => UpdatePreviewAsync(node));
    }

    private async Task UpdatePreviewAsync(ScanNode node)
    {
        var selection = CurrentSelection();
        if (selection is null || !selection.ContainsCurrentNode(_snapshot!, node)) return;
        var snapshot = selection.Checks.Snapshot;
        await using var sourceLease = snapshot.AcquireLease();
        using var operation = CancellationTokenSource.CreateLinkedTokenSource(snapshot.CancellationToken, _shutdown.Token);
        CancelPreview();
        _previewCts = operation;
        var cancellationToken = operation.Token;
        ImagePreview.Clear();
        DocumentPreview.Clear();
        DocumentPreview.Visibility = Visibility.Collapsed;
        PreviewTitleText.Visibility = Visibility.Visible;
        SetSourceText(PreviewTitleText, node.DisplayName);
        SetSourceText(PreviewDetailText, node.Detail);
        TeardownMediaPlayer();
        TeardownMidiPlayer();
        ResetTransportUi();

        try
        {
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
                    ShowAudioPreview(node);
                    _midiSession = new MidiPlaybackSession(node.FilePath, DispatcherQueue);
                    AudioTransport.Visibility = Visibility.Visible;
                    AudioTransport.Session = _midiSession;
                    break;

                case NodeKind.StringTable:
                case NodeKind.RcDataText:
                    await ShowDocumentPreviewAsync(node, snapshot, cancellationToken);
                    break;

                default:
                    ClearPreview();
                    break;
            }
        }
        catch (OperationCanceledException) when (cancellationToken.IsCancellationRequested)
        {
            // The superseding source or selection owns the preview now.
        }
        catch (Exception ex)
        {
            if (!cancellationToken.IsCancellationRequested && !_disposed &&
                ReferenceEquals(_previewCts, operation) && MainWindow.Instance?.Workspace.Session.IsCurrent(snapshot) == true)
            {
                ClearPreview();
                SetLocalizedText(PreviewDetailText, "Preview.Error", ex.Message);
            }
        }
        finally { if (ReferenceEquals(_previewCts, operation)) _previewCts = null; }
    }

    private void CancelPreview() => _previewCts?.Cancel();

    /// <summary>Awaits the selected image's native decode before publishing into the retained shared surface.</summary>
    /// <param name="node">The exact scan row, including resource language and frame-strip identity.</param>
    /// <param name="render">The existing game decoder, or null for a loose bitmap file.</param>
    /// <param name="snapshot">The exact leased source opening that produced this scan row.</param>
    /// <param name="cancellationToken">The linked source, selection and page lifetime.</param>
    private async Task ShowImagePreviewAsync(ScanNode node, Action<ScanNode, Stream>? render,
        BrowserSnapshot snapshot, CancellationToken cancellationToken)
    {
        ShowImagePreview();
        ImagePreview.SetLoading(true);
        var bitmap = await ImagePreviewDecoder.DecodeAsync(node, render, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        if (_disposed || _previewCts?.Token != cancellationToken || !ReferenceEquals(snapshot, _snapshot) ||
            MainWindow.Instance?.Workspace.Session.IsCurrent(snapshot) != true) return;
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
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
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
        !_disposed && !cancellationToken.IsCancellationRequested && _previewCts?.Token == cancellationToken &&
        ReferenceEquals(snapshot, _snapshot) && MainWindow.Instance?.Workspace.Session.IsCurrent(snapshot) == true;

    private void ShowAudioPreview(ScanNode node)
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreview.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
        AudioPreviewPanel.Visibility = Visibility.Visible;
        AudioTransportPanel.Visibility = Visibility.Visible;
        SetSourceText(AudioPreviewInfoText, string.IsNullOrEmpty(node.Detail)
            ? node.DisplayName
            : $"{node.DisplayName}  ·  {node.Detail}");
    }

    private void ShowImagePreview()
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreview.Visibility = Visibility.Visible;
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
    }

    private void ClearPreview()
    {
        TeardownMediaPlayer();
        TeardownMidiPlayer();
        PreviewPlaceholder.Visibility = Visibility.Visible;
        ImagePreview.Visibility = Visibility.Collapsed;
        ImagePreview.Clear();
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        DocumentPreview.Visibility = Visibility.Collapsed;
        DocumentPreview.Clear();
        PreviewTitleText.Visibility = Visibility.Visible;
        SetLocalizedText(PreviewTitleText, "Preview.Title");
        SetSourceText(PreviewDetailText, string.Empty);
        ResetTransportUi();
    }

    /// <summary>Clears the shared transport after the page retires the previous preview source.</summary>
    private void ResetTransportUi()
    {
        AudioTransport.Session = null;
        AudioTransport.Visibility = Visibility.Collapsed;
        NativeAudioPreview.Visibility = Visibility.Collapsed;
    }

    /// <summary>Releases only the MIDI session owned by the previous selected source.</summary>
    private void TeardownMidiPlayer()
    {
        if (_midiSession is null) return;
        if (ReferenceEquals(AudioTransport.Session, _midiSession)) AudioTransport.Session = null;
        _midiSession.Dispose();
        _midiSession = null;
    }

    /// <summary>Prepares one exact WAVE occurrence through the shared Windows-first player and independent waveform cursor.</summary>
    /// <param name="node">The selected original loose or language-specific embedded resource.</param>
    /// <param name="selection">The current source catalog containing that exact node.</param>
    /// <param name="cancellationToken">Cancels obsolete selection work before the shared session assumes ownership.</param>
    private async Task ShowWavePreviewAsync(ScanNode node, ScanCheckSelection selection,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var snapshot = selection.Checks.Snapshot;
        var entry = selection.Content.Catalog.First(item => ReferenceEquals(item.ConvertibleNode, node));
        var reference = new AssetReference(snapshot.Source.Id, entry.Id);
        ShowAudioPreview(node);
        NativeAudioPreview.Visibility = Visibility.Visible;
        // Selection changes call ClearAsync; the snapshot token remains alive after this method's preview lease ends.
        await _nativeMedia.ReplaceAsync(token => PrepareWaveInputAsync(node, snapshot, reference, token),
            autoPlay: false, cancellationToken: snapshot.CancellationToken);
    }

    /// <summary>Transfers immutable encoded bytes and a separate source lease to native playback and waveform ownership.</summary>
    /// <param name="node">The original WAVE node with its resource-language interpretation.</param>
    /// <param name="snapshot">The exact source generation retained through playback and analysis.</param>
    /// <param name="reference">The source catalog identity; display names do not replace occurrence identity.</param>
    /// <param name="cancellationToken">The shared session's current preparation and source lifetime.</param>
    /// <returns>An owned input whose retirement drains readers before deleting staging and releasing its source.</returns>
    private async Task<PreparedMediaInput> PrepareWaveInputAsync(ScanNode node, BrowserSnapshot snapshot,
        AssetReference reference, CancellationToken cancellationToken)
    {
        BrowserLease? lease = snapshot.AcquireLease();
        PreparedMediaFile? prepared = null;
        try
        {
            prepared = await ScanWavePreparation.PrepareAsync(node, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var input = new MediaDecoderInput(prepared.FilePath, Path.GetFileName(node.FilePath), reference);
            var owner = new MediaInputOwner(prepared, lease);
            prepared = null;
            lease = null; // WindowsFirstMediaInput owns both prerequisites on entry, including failed admission.
            return await WindowsFirstMediaInput.CreateAsync(input, owner, _waveDecoders, _waveformCache,
                cancellationToken);
        }
        catch (Exception failure)
        {
            if (lease is not null)
            {
                if (failure.Data[ScanWavePreparation.RetirementDataKey] is IAsyncDisposable staging)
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

    private async void BatchConvert_Click(object sender, RoutedEventArgs e) => await RunPageWorkAsync(ConvertSelectedAsync);

    /// <summary>Runs the existing explicit checked-item conversion under the page's tracked lifetime.</summary>
    private async Task ConvertSelectedAsync()
    {
        var selection = CurrentSelection();
        if (selection is null || _batchCts is not null) return;
        var workspace = MainWindow.Instance?.Workspace;
        if (workspace is null) return;
        await using var lease = workspace.Session.AcquireCurrent();
        if (lease is null || !ReferenceEquals(lease.Snapshot, selection.Checks.Snapshot)) return;
        var selected = selection.CaptureSelected(lease.Snapshot);
        if (selected.Count == 0) return;
        var sourceRoot = AssetCatalog.SourceRoot(selection.Content.Scan.RootPath);
        using var operation = CancellationTokenSource.CreateLinkedTokenSource(_shutdown.Token);
        _batchCts = operation;
        UpdateSelectionText();
        try
        {
            var outputRoot = await FolderPickerHelper.PickFolderAsync();
            if (string.IsNullOrEmpty(outputRoot)) return;
            operation.Token.ThrowIfCancellationRequested();
            ConversionProgress.Visibility = Visibility.Visible;
            ConversionProgress.Value = 0;
            CancelConvertButton.Visibility = Visibility.Visible;
            var converter = new BatchConverter(outputRoot);
            var progress = new Progress<ConversionProgress>(OnProgress);
            var results = await converter.RunAsync(selected, new ConversionOptions(sourceRoot), progress, operation.Token);
            if (_disposed) return;
            var failures = results.Count(r => !r.Success);
            var summary = failures == 0 ? LocalizedMessage.FromKey("Batch.Completed", results.Count, outputRoot)
                : LocalizedMessage.FromKey("Batch.Partial", results.Count - failures, results.Count, failures, outputRoot);
            MainWindow.Instance?.SetStatus(summary);
            SetMessage(ProgressText, summary);
        }
        catch (OperationCanceledException) when (operation.IsCancellationRequested)
        { if (!_disposed) SetLocalizedText(ProgressText, "Batch.Canceled"); }
        catch (Exception ex)
        {
            if (!_disposed)
            {
                var error = LocalizedMessage.FromKey("Batch.Error", ex.Message);
                MainWindow.Instance?.SetStatus(error);
                SetMessage(ProgressText, error);
            }
        }
        finally
        {
            _batchCts = null;
            if (!_disposed)
            {
                ConversionProgress.Visibility = Visibility.Collapsed;
                CancelConvertButton.Visibility = Visibility.Collapsed;
                UpdateSelectionText();
            }
        }
    }

    private void CancelConvert_Click(object sender, RoutedEventArgs e) => _batchCts?.Cancel();

    private void OnProgress(ConversionProgress progress)
    {
        if (_disposed) return;
        var percent = progress.Total == 0 ? 0 : (double)progress.Completed / progress.Total * 100;
        ConversionProgress.Value = percent;
        SetMessage(ProgressText, progress.Current is not null
            ? LocalizedMessage.FromKey("Batch.Converting", progress.Completed, progress.Total, progress.Current.DisplayName)
            : LocalizedMessage.FromKey("Batch.Progress", progress.Completed, progress.Total));
    }

    private void UpdateSelectionText()
    {
        var selected = CurrentSelection()?.Checks.SelectedCount ?? 0;
        SetMessage(SelectionText, selected == 1 ? LocalizedMessage.FromKey("Assets.OneSelected")
            : LocalizedMessage.FromKey("Assets.ManySelected", selected));
        BatchConvertButton.IsEnabled = selected > 0 && _batchCts is null;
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

    private void SortHeader_Click(object sender, RoutedEventArgs e)
    {
        if (sender is not Button btn || btn.Tag is not string tag) return;
        if (!Enum.TryParse<SortColumn>(tag, out var col)) return;

        if (_sortColumn == col)
        {
            _sortDescending = !_sortDescending;
        }
        else
        {
            _sortColumn = col;
            _sortDescending = false;
        }

        ApplyBrowserProjection();
        UpdateSortIndicators();
    }

    private ScanNodeComparer GetNodeComparer() => new(_sortColumn, _sortDescending);

    private void UpdateSortIndicators()
    {
        const string ChevronUp = "\uE70E";
        const string ChevronDown = "\uE70D";
        var glyph = _sortDescending ? ChevronDown : ChevronUp;

        SortGlyphName.Visibility = _sortColumn == SortColumn.Name ? Visibility.Visible : Visibility.Collapsed;
        SortGlyphDetail.Visibility = _sortColumn == SortColumn.Detail ? Visibility.Visible : Visibility.Collapsed;
        SortGlyphSize.Visibility = _sortColumn == SortColumn.Size ? Visibility.Visible : Visibility.Collapsed;

        if (_sortColumn == SortColumn.Name) SortGlyphName.Glyph = glyph;
        else if (_sortColumn == SortColumn.Detail) SortGlyphDetail.Glyph = glyph;
        else if (_sortColumn == SortColumn.Size) SortGlyphSize.Glyph = glyph;
    }

    private enum SortColumn
    {
        Name,
        Detail,
        Size
    }

    private sealed class ScanNodeComparer : IComparer<ScanNode>
    {
        private readonly SortColumn _column;
        private readonly bool _descending;

        public ScanNodeComparer(SortColumn column, bool descending)
        {
            _column = column;
            _descending = descending;
        }

        public int Compare(ScanNode? x, ScanNode? y)
        {
            if (ReferenceEquals(x, y)) return 0;
            if (x is null) return -1;
            if (y is null) return 1;

            // Folders and PE containers always sort before leaves within the same parent.
            var xContainer = x.Children.Count > 0;
            var yContainer = y.Children.Count > 0;
            if (xContainer != yContainer) return xContainer ? -1 : 1;

            var result = _column switch
            {
                SortColumn.Size => x.SizeBytes.CompareTo(y.SizeBytes),
                SortColumn.Detail => string.Compare(x.Detail, y.Detail, StringComparison.OrdinalIgnoreCase),
                _ => string.Compare(x.DisplayName, y.DisplayName, StringComparison.OrdinalIgnoreCase)
            };
            if (result == 0 && _column != SortColumn.Name)
            {
                result = string.Compare(x.DisplayName, y.DisplayName, StringComparison.OrdinalIgnoreCase);
            }

            return _descending ? -result : result;
        }
    }
}
