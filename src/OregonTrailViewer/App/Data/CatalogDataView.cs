using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Concurrency;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Documents.Hex;
using Slfx77.Multitool.Core.Layouts;
using Slfx77.Multitool.Core.Localization;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Presentation.DataTabs;
using Slfx77.Multitool.WinUI.Data;
using Slfx77.Multitool.WinUI.Documents;
using Slfx77.Multitool.WinUI.Documents.Hex;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Layouts;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Workflows;
using Slfx77.Multitool.WinUI.Workspaces;

namespace OregonTrailViewer.Data;

/// <summary>Owns the retained catalog, original-byte preview, metadata, and extraction presentation.</summary>
internal sealed class CatalogDataView
{
    private readonly CatalogTableView _catalog = new();
    private readonly StructuredDetailsView _metadata = new();
    // The selected asset's bytes in Shared's hex reader, as the Overview design draws them.
    private readonly HexView _assetContents = HexView.CreateDocumentView();
    private readonly ScanWorkspace _browser;
    private readonly ComboBox _kinds = new() { HorizontalAlignment = HorizontalAlignment.Stretch };
    private readonly Button _copyId = new();
    private string[] _kindKeys = [];
    private ReaderPane? _reader;
    private readonly DataTabHost _tabs = new();
    private readonly DialogRecordsPage _dialogRecords;
    private readonly OregonReportsPage _reports;
    private LayoutsView? _layouts;
    private LayoutCatalog _layoutCatalog = LayoutCatalog.Empty;
    private IReadOnlyList<AssetCatalogEntry> _entries = [];
    private bool _presentationActive;
    private readonly HashSet<IAsyncDisposable> _unsubmittedOwners = [];
    private readonly BrowserSession _session;
    private readonly WindowWorkflowServices _windowServices;
    private readonly CatalogExtractionPanel _extraction;
    private BrowserSnapshot? _dataSnapshot;
    private readonly LatestOnlyJob _dataJobs = new(1);
    private bool _dataShutdownStarted;
    private bool _dataShutdownCompleted;
    private bool _dataReaderCleanupPending;
    private bool _dataPreparationCleanupPending;
    private bool _dataShutdownUnmappedFailure;
    private long _dataRevision;

    internal CatalogDataView(BrowserSession session, WindowWorkflowServices windowServices, Func<bool> isClosing)
    {
        _session = session;
        _windowServices = windowServices;
        _extraction = new CatalogExtractionPanel(session, windowServices, () => _catalog.SelectedItem,
            () => _catalog.SelectedCount, _catalog.CaptureChecked, () => _dataSnapshot, isClosing);
        _browser = BuildDataView();
        _dialogRecords = new DialogRecordsPage(Localization, ShowGuideBookPageAsync);
        _reports = new OregonReportsPage(windowServices);
        _tabs.Initialize(Localization);
        _tabs.SelectionChanged += OnDataTabChanged;
        DataTabSpec[] tabs =
        [
            new(DataTabKeys.Overview, DataTabKeys.CaptionKey(DataTabKeys.Overview), () => _browser),
            new(DataTabKeys.Records, DataTabKeys.CaptionKey(DataTabKeys.Records), _dialogRecords.CreateView, FillRecordsAsync),
            new(DataTabKeys.Layouts, DataTabKeys.CaptionKey(DataTabKeys.Layouts), CreateLayoutsView, FillLayoutsAsync),
            new(DataTabKeys.Reports, DataTabKeys.CaptionKey(DataTabKeys.Reports), _reports.CreateView, FillReportsAsync)
        ];
        _tabs.SetTabs(tabs);
    }

    internal FrameworkElement View => _tabs;

    /// <summary>Shows a Data tab by its key, such as Records.</summary>
    /// <param name="key">The tab's key.</param>
    /// <returns>True when the tab is present.</returns>
    internal bool SelectTab(string key) => _tabs.TrySelect(key);
    internal bool HasUnmappedShutdownFailure => _dataShutdownUnmappedFailure;
    private LocalizationController Localization => _windowServices.Localization;

    internal void SetPresentationActive(bool active)
    {
        _presentationActive = active;
        UpdateAssetPresentation();
    }

    private void OnDataTabChanged(object? sender, string? key) => UpdateAssetPresentation();

    private void UpdateAssetPresentation()
    {
        _assetContents.SetPresentationActive(_presentationActive && _tabs.SelectedKey == DataTabKeys.Overview);
        _reports.SetPresentationActive(_presentationActive && _tabs.SelectedKey == DataTabKeys.Reports);
    }

    internal void SetCatalog(BrowserSnapshot snapshot, IReadOnlyList<AssetCatalogEntry> entries)
    {
        _dataSnapshot = snapshot;
        _entries = entries;
        _catalog.SetSource(new CatalogCheckSelection(snapshot, entries));
        FillKinds();
        _catalog.SelectFirst();
        _tabs.MarkSourceReady();
    }

    // "All kinds (1,129)", then each kind with its count.
    private void FillKinds()
    {
        var language = Localization.Language;
        var groups = _entries.GroupBy(entry => entry.Kind).OrderBy(group => group.Key, StringComparer.Ordinal).ToArray();
        _kindKeys = [.. groups.Select(group => group.Key)];
        _kinds.ItemsSource = new[] { language.Format("Data.Kinds.All", _entries.Count) }
            .Concat(groups.Select(group => language.Format("Data.Kinds.One", group.Key, group.Count()))).ToArray();
        _kinds.SelectedIndex = 0;
        Filter();
    }

    private void Filter()
    {
        var kind = _kinds.SelectedIndex > 0 && _kinds.SelectedIndex <= _kindKeys.Length ? _kindKeys[_kinds.SelectedIndex - 1] : null;
        _catalog.SetQuery(_browser.Search.Text, kind);
        Count();
    }

    private void Count()
    {
        var (visible, total) = _catalog.Counts;
        _browser.Count = Localization.Language.Format("Data.CatalogCount", visible, total, _catalog.SelectedCount);
    }

    private async Task FillRecordsAsync(DataTabFillContext context)
    {
        if (_dataSnapshot is not { } snapshot || !_session.IsCurrent(snapshot))
        {
            return;
        }

        await using var lease = snapshot.AcquireLease();
        using var linked = CancellationTokenSource.CreateLinkedTokenSource(context.Token, snapshot.CancellationToken);
        await _dialogRecords.FillAsync(snapshot.Source, _entries, context, linked.Token);
    }

    private UIElement CreateLayoutsView()
    {
        _layouts = new LayoutsView();
        _layouts.Initialize(Localization);
        return _layouts;
    }

    private async Task FillLayoutsAsync(DataTabFillContext context)
    {
        if (_dataSnapshot is not { } snapshot || !_session.IsCurrent(snapshot))
        {
            return;
        }

        var entries = _entries;
        await using var lease = snapshot.AcquireLease();
        using var linked = CancellationTokenSource.CreateLinkedTokenSource(context.Token, snapshot.CancellationToken);
        var books = await Task.Run(() => GuideBookLayout.ReadAsync(snapshot.Source, entries, linked.Token), linked.Token);
        linked.Token.ThrowIfCancellationRequested();
        if (books.Count == 0)
        {
            context.MarkEmpty(DocumentText.Resource("Data.Layout.GuideBookAbsent"));
            return;
        }

        _layoutCatalog = new LayoutCatalog([new GuideBookLayoutProvider(books)]);
        _layouts!.SetSource(snapshot, _layoutCatalog);
    }

    private async Task ShowGuideBookPageAsync(string bookId, int page)
    {
        if (_dataSnapshot is not { } snapshot || !_session.IsCurrent(snapshot))
        {
            return;
        }

        var fill = await _tabs.SelectAndFillAsync(DataTabKeys.Layouts);
        if (fill.Outcome == DataTabFillOutcome.Filled && _tabs.SelectedKey == DataTabKeys.Layouts &&
            ReferenceEquals(snapshot, _dataSnapshot) && _session.IsCurrent(snapshot) &&
            _layoutCatalog.FindForRecord(bookId) is { } layout)
        {
            _layouts!.Show(layout, page);
        }
    }

    private Task FillReportsAsync(DataTabFillContext context) =>
        _dataSnapshot is { } snapshot && _session.IsCurrent(snapshot)
            ? _reports.FillAsync(snapshot, _entries, context) : Task.CompletedTask;

    internal void RefreshLocalization(DisplayLanguage language)
    {
        if (_entries.Count > 0)
        {
            var index = _kinds.SelectedIndex;
            FillKinds();
            _kinds.SelectedIndex = index;
        }
        AutomationProperties.SetName(_catalog, language.GetString("Data.Catalog"));
        AutomationProperties.SetName(_metadata, language.GetString("Data.Metadata"));
    }

    /// <summary>Composes Shared's scan layout: the source assets, the selected asset's bytes, its details and the output line.</summary>
    /// <returns>The page.</returns>
    private ScanWorkspace BuildDataView()
    {
        _catalog.Initialize(Localization);
        _catalog.UseOuterSearch();
        AutomationProperties.SetAutomationId(_catalog, "Explore.CatalogHost");
        AutomationProperties.SetAutomationId(_metadata, "Explore.Metadata");
        AutomationProperties.SetAutomationId(_kinds, "Explore.Catalog.Kinds");
        AutomationProperties.SetAutomationId(_copyId, "Explore.Content.CopyId");
        Slfx77.Multitool.WinUI.Localization.Localization.SetContext(_metadata, Localization);
        Localization.Bind(_kinds, AutomationProperties.NameProperty, "Data.Column.Kind");
        Localization.Bind(_copyId, ContentControl.ContentProperty, "Data.CopyId");
        _assetContents.Initialize(Localization, "Explore.Content");
        _assetContents.Failed += OnDataContentFailed;
        _catalog.SelectionChanged += OnCatalogSelectionChanged;
        _catalog.CheckedSelectionChanged += OnCatalogChecksChanged;
        var details = new StackPanel { Spacing = 8 };
        details.Children.Add(_metadata);
        var reader = new ReaderPane(_assetContents, _copyId);
        _reader = reader;
        var page = new ScanWorkspace(Localization, new ScanWorkspaceParts
        {
            Table = _catalog,
            ListTitle = catalog => catalog.GetString("Data.Catalog"),
            ListCommand = _catalog.ClearChecks,
            Kinds = _kinds,
            Stage = reader,
            Details = details,
            SearchHint = catalog => catalog.GetString("Data.SearchCatalog"),
            Sizes = new WorkspaceColumnSizes(List: 440, Panel: 249, Main: 374, ListMinimum: 260, MainMinimum: 260, PanelMinimum: 220)
        }, "Explore.Data");
        details.Children.Add(_extraction.BuildOutput(page.Output));
        page.Search.TextChanged += (_, _) => Filter();
        _kinds.SelectionChanged += (_, _) => Filter();
        _copyId.IsEnabled = false;
        _copyId.Click += (_, _) =>
        {
            if (_catalog.SelectedItem is { } entry)
            {
                var package = new Windows.ApplicationModel.DataTransfer.DataPackage();
                package.SetText(entry.Id);
                Windows.ApplicationModel.DataTransfer.Clipboard.SetContent(package);
            }
        };
        return page;
    }

    /// <summary>Presents exact catalog metadata while replacing only the selected raw-byte dependency.</summary>
    /// <param name="sender">The retained catalog list.</param>
    /// <param name="args">The native selection-change notification.</param>
    private void OnCatalogSelectionChanged(object? sender, EventArgs args)
    {
        if (_dataShutdownStarted) return;
        var entry = _catalog.SelectedItem;
        _reader?.ShowName(entry?.Id ?? string.Empty);
        _copyId.IsEnabled = entry is not null;
        _metadata.Clear();
        if (entry is not null && _dataSnapshot is { } snapshot && _session.IsCurrent(snapshot))
        {
            try
            {
                _metadata.SetDocument(CatalogDocumentPreparation.Create(entry, snapshot),
                    sourceCancellation: snapshot.CancellationToken);
            }
            catch (OperationCanceledException) when (snapshot.CancellationToken.IsCancellationRequested)
            {
                // The replacement source owns the next metadata publication.
            }
        }
        QueueDataContent(_dataSnapshot, entry);
        _extraction.RefreshAvailability();
    }

    private void OnCatalogChecksChanged(object? sender, EventArgs args)
    {
        _extraction.RefreshAvailabilityIfOpen();
        Count();
    }

    /// <summary>Invalidates the old catalog and immediately cancels its reader before asynchronous scanning begins.</summary>
    internal Task ClearCatalogAsync()
    {
        _dataSnapshot = null;
        _entries = [];
        _catalog.SetSource(null);
        _metadata.Clear();
        QueueDataContent(null, null);
        _extraction.RefreshAvailability();
        var drained = _tabs.ResetSourceAsync();
        _dialogRecords.Clear();
        _layoutCatalog = LayoutCatalog.Empty;
        _layouts?.SetSource(null, null);
        return Task.WhenAll(drained, _reports.ClearAsync());
    }

    /// <summary>Admits the newest exact selection while its original preparation lease is captured before clearance callbacks.</summary>
    /// <param name="snapshot">The generation paired with the displayed catalog, or null to clear it.</param>
    /// <param name="entry">The exact original catalog object selected by the user.</param>
    private void QueueDataContent(BrowserSnapshot? snapshot, AssetCatalogEntry? entry)
    {
        var revision = ++_dataRevision;
        _ = RunDataContentBindingAsync(snapshot, entry, revision);
    }

    /// <summary>Captures a preparation source before immediate clear, then transfers it to Shared before the first yield.</summary>
    /// <param name="snapshot">The original source opening, retained independently of the lazy reader.</param>
    /// <param name="entry">The exact resource-language occurrence, or null for clearance only.</param>
    /// <param name="revision">The presentation revision captured before any cancellation or clearance callbacks.</param>
    /// <returns>Observed completion of preparation, its initial source release and the independent content-view clear.</returns>
    private async Task RunDataContentBindingAsync(BrowserSnapshot? snapshot, AssetCatalogEntry? entry, long revision)
    {
        BrowserLease? lease = null;
        MediaInputOwner? inputOwner = null;
        var admitted = false;
        var clearanceStarted = false;
        Task clearance = Task.CompletedTask;
        try
        {
            if (snapshot is not null && entry is not null && IsCurrentData(snapshot, entry, revision))
            {
                lease = snapshot.AcquireLease();
                inputOwner = new MediaInputOwner(lease);
                lease = null;
                // Reentrant shutdown can find this caller-owned root before any control or cancellation callback.
                _unsubmittedOwners.Add(inputOwner);
                _dataPreparationCleanupPending = true;
            }
            _dataJobs.Cancel();
            clearanceStarted = true;
            clearance = _assetContents.ClearAsync();
            var preparation = _dataJobs.RunRetainedOnContextAsync(
                token => BindDataContentAsync(clearance, snapshot, entry, revision, inputOwner, token),
                inputOwner, snapshot?.CancellationToken ?? CancellationToken.None);
            admitted = true;
            if (inputOwner is not null)
            {
                _unsubmittedOwners.Remove(inputOwner);
            }
            await Task.WhenAll(preparation, clearance);
        }
        catch (Exception failure)
        {
            if (!admitted)
            {
                if (inputOwner is not null)
                {
                    _unsubmittedOwners.Add(inputOwner);
                }
                else if (lease is not null)
                {
                    _unsubmittedOwners.Add(lease);
                }
                // Even failed source capture must invalidate the old selection and clear its visible bytes.
                if (!clearanceStarted)
                {
                    _dataJobs.Cancel();
                    try { clearance = _assetContents.ClearAsync(); }
                    catch (Exception cleanup) { failure.Data["CatalogContent.ClearanceFailure"] = cleanup; }
                }
                try { await RetireUnsubmittedOwnersAsync(); }
                catch (Exception cleanup) { failure.Data["CatalogContent.AdmissionCleanupFailure"] = cleanup; }
            }
            // A rejected or never-started action still has an independently owned immediate clear to observe.
            try { await clearance; }
            catch (Exception cleanup)
            {
                if (!ReferenceEquals(failure, cleanup))
                {
                    failure.Data["CatalogContent.ClearanceFailure"] = cleanup;
                }
            }
            if (!_dataShutdownStarted && revision == _dataRevision)
            {
                _windowServices.SetStatusResource("Preview.Error", failure.Message);
            }
            System.Diagnostics.Trace.TraceError("Catalog content transition failed: {0}", failure);
        }
    }

    /// <summary>Creates one lease-bearing reader in Shared's serial slot and transfers only a still-current result.</summary>
    /// <param name="clearance">The content view's immediate old-reader retirement, awaited before a new factory.</param>
    /// <param name="snapshot">The original source opening, or null for clearance only.</param>
    /// <param name="entry">The exact original catalog object, including resource language.</param>
    /// <param name="revision">The selection generation that may publish a result or diagnostic.</param>
    /// <param name="inputOwner">The exact preparation root transferred to Shared, or null for clearance only.</param>
    /// <param name="token">Shared's source-linked selection token; the returned reader owns its separate source lease.</param>
    /// <returns>Completion after factory work and any stale untransferred reader retirement.</returns>
    private async Task BindDataContentAsync(Task clearance, BrowserSnapshot? snapshot,
        AssetCatalogEntry? entry, long revision, MediaInputOwner? inputOwner, CancellationToken token)
    {
        if (inputOwner is not null)
        {
            // A synchronously started action is already admitted before its caller receives the returned task.
            _unsubmittedOwners.Remove(inputOwner);
        }
        // The outer observer owns clearance diagnostics, including a canceled request whose action never starts.
        await clearance;
        AssetContentReader? reader = null;
        try
        {
            token.ThrowIfCancellationRequested();
            await _dataJobs.RetryRetainedInputCleanupAsync();
            await RetireUnsubmittedOwnersAsync();
            if (snapshot is null || entry is null || !IsCurrentData(snapshot, entry, revision))
            {
                return;
            }
            reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
            if (!IsCurrentData(snapshot, entry, revision) || token.IsCancellationRequested)
            {
                return;
            }
            var transferred = reader;
            reader = null; // Shared takes ownership immediately, including rejection or failed retirement.
#pragma warning disable CA2000 // Immediate ownership transfer: the hex view disposes the source, and the source its reader.
            await _assetContents.SetSourceAsync(new AssetContentByteSource(transferred));
#pragma warning restore CA2000
        }
        catch (Exception error)
        {
            if (error.Data[CatalogContentPreparation.RetirementDataKey] is IAsyncDisposable owner)
            {
                // Capture the original marker before a canceled or obsolete request suppresses presentation.
                _unsubmittedOwners.Add(owner);
            }
            if (error is not OperationCanceledException ||
                (!token.IsCancellationRequested && snapshot?.CancellationToken.IsCancellationRequested != true))
            {
                if (!_dataShutdownStarted && revision == _dataRevision)
                {
                    _windowServices.SetStatusResource("Preview.Error", error.Message);
                }
                System.Diagnostics.Trace.TraceError("Catalog content preparation failed: {0}", error);
            }
        }
        finally
        {
            if (reader is not null)
            {
                _unsubmittedOwners.Add(reader);
                try { await RetireUnsubmittedOwnersAsync(); }
                catch (Exception error) { System.Diagnostics.Trace.TraceError("Catalog content retirement failed: {0}", error); }
            }
        }
    }

    /// <summary>Rejects stale selection results even when two source generations contain equal paths.</summary>
    /// <param name="snapshot">The source captured before preparation.</param>
    /// <param name="entry">The exact original catalog object.</param>
    /// <param name="revision">The selection generation admitted by the request.</param>
    /// <returns>Whether the open window still displays that exact source and selection.</returns>
    private bool IsCurrentData(BrowserSnapshot snapshot, AssetCatalogEntry entry, long revision) =>
        !_dataShutdownStarted && revision == _dataRevision && _session.IsCurrent(snapshot)
        && ReferenceEquals(snapshot, _dataSnapshot) && ReferenceEquals(entry, _catalog.SelectedItem);

    /// <summary>Retries failed stale-reader cleanup before another factory can retain additional resources.</summary>
    /// <returns>Completion after each successfully retired owner is forgotten; a failed owner stays available for retry.</returns>
    private async Task RetireUnsubmittedOwnersAsync()
    {
        foreach (var reader in _unsubmittedOwners.ToArray())
        {
            await reader.DisposeAsync();
            _unsubmittedOwners.Remove(reader);
        }
    }

    /// <summary>Reports the shared control's current binding failure through the existing localized status owner.</summary>
    /// <param name="sender">The shared content view.</param>
    /// <param name="error">The current read or retirement failure.</param>
    private void OnDataContentFailed(object? sender, Exception error)
    {
        if (!_dataShutdownStarted && _dataSnapshot is { } snapshot && _session.IsCurrent(snapshot))
            _windowServices.SetStatusResource("Preview.Error", error.Message);
    }

    /// <summary>Gets whether Data still has known pending inputs or an unmapped initial shutdown failure.</summary>
    /// <remarks>Historical initial disposal failure alone does not keep closure blocked after input-only retry succeeds.</remarks>
    internal bool HasPendingCleanup =>
        _extraction.HasPendingCleanup ||
        !_dataShutdownCompleted || _dataReaderCleanupPending || _dataPreparationCleanupPending ||
        _unsubmittedOwners.Count != 0 ||
        _dataShutdownUnmappedFailure;

    /// <summary>Retries only stale factory inputs and the content view's documented failed-reader retirement.</summary>
    /// <returns>Completion after retryable Data inputs retire, with all current cleanup failures preserved.</returns>
    /// <exception cref="InvalidOperationException">Initial Data teardown has not completed.</exception>
    /// <remarks>The factory scheduler, metadata, catalog, extraction action and layout teardown never replay.</remarks>
    internal async Task RetryInputCleanupAsync()
    {
        if (!_dataShutdownStarted || !_dataShutdownCompleted)
        {
            throw new InvalidOperationException("Data teardown must complete before input-cleanup retry.");
        }
        List<Exception> failures = [];
        try
        {
            await _dataJobs.RetryRetainedInputCleanupAsync();
            _dataPreparationCleanupPending = false;
        }
        catch (Exception error) { failures.Add(error); }
        try { await RetireUnsubmittedOwnersAsync(); }
        catch (Exception error) { failures.Add(error); }
        if (_dataReaderCleanupPending)
        {
            try { await RetireDataReaderAsync(); }
            catch (Exception error) { failures.Add(error); }
        }
        try { await _extraction.RetireInputsAsync(); }
        catch (Exception error) { failures.Add(error); }
        if (failures.Count > 0)
        {
            throw new AggregateException("Catalog input cleanup remains pending.", failures);
        }
    }

    /// <summary>Awaits one fresh attempt of the existing content view's retryable reader retirement.</summary>
    /// <returns>Completion after the content view has drained native reads and released its retained reader inputs.</returns>
    private async Task RetireDataReaderAsync()
    {
        await _assetContents.DisposeAsync();
        _dataReaderCleanupPending = false;
    }

    /// <summary>Cancels and drains factories and native reads before window source and localization retirement.</summary>
    /// <returns>The initial ordered teardown result; retryable reader inputs remain reachable independently of that history.</returns>
    internal async Task DisposeAsync()
    {
        _dataShutdownStarted = true;
        ++_dataRevision;
        _dataSnapshot = null;
        _entries = [];
        _tabs.SelectionChanged -= OnDataTabChanged;
        _catalog.SelectionChanged -= OnCatalogSelectionChanged;
        _catalog.CheckedSelectionChanged -= OnCatalogChecksChanged;
        _assetContents.Failed -= OnDataContentFailed;
        List<Exception> failures = [];
        try
        {
            // Start all existing owner drains before awaiting, retaining the original independent shutdown order.
            var preparation = _dataJobs.DisposeAsync().AsTask();
            _dataReaderCleanupPending = true;
            var retirement = RetireDataReaderAsync();
            var extraction = _extraction.DisposeAsync();
            var catalog = _catalog.DisposeAsync().AsTask();
            try { await _tabs.ResetSourceAsync(); }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            try { await _dialogRecords.DisposeAsync(); }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            try { await _reports.DisposeAsync(); }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            if (_layouts is not null)
            {
                try { await _layouts.DisposeAsync(); }
                catch (Exception error)
                {
                    _dataShutdownUnmappedFailure = true;
                    failures.Add(error);
                }
            }
            try { await preparation; }
            catch (Exception error)
            {
                // Shared reports historical errors only after actions and cancellation callbacks have drained.
                // No Data resource ownership is inferred from this error; failed inputs are explicitly retried below.
                failures.Add(error);
            }
            try { await retirement; }
            catch (Exception error) { failures.Add(error); }
            try { await extraction; }
            catch (Exception error)
            {
                // The action/job cancellation boundary has no complete cleanup-only state mapping in this slice.
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            try { await catalog; }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            try
            {
                await _dataJobs.RetryRetainedInputCleanupAsync();
                _dataPreparationCleanupPending = false;
            }
            catch (Exception error) { failures.Add(error); }
            try { await RetireUnsubmittedOwnersAsync(); }
            catch (Exception error) { failures.Add(error); }
            try { _metadata.Dispose(); }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
            try { await _browser.DisposeAsync(); }
            catch (Exception error)
            {
                _dataShutdownUnmappedFailure = true;
                failures.Add(error);
            }
        }
        catch (Exception error)
        {
            // Unexpected synchronous drain setup failures cannot be declared repaired by retrying reader inputs.
            _dataShutdownUnmappedFailure = true;
            failures.Add(error);
        }
        finally
        {
            _dataShutdownCompleted = true;
        }
        if (failures.Count > 0)
        {
            throw new AggregateException("Catalog content cleanup failed.", failures);
        }
    }
}
