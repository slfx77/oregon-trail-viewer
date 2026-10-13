using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.WinUI.Documents;
using Slfx77.Multitool.WinUI.Layout;

namespace OregonTrailViewer;

public sealed partial class MainWindow
{
    private readonly AssetContentView _assetContents = new();
    private readonly HashSet<IAsyncDisposable> _unsubmittedOwners = [];
    private BrowserWorkspace? _dataPanels;
    private BrowserSnapshot? _dataSnapshot;
    private CancellationTokenSource? _dataRequest;
    private Task _dataTransition = Task.CompletedTask;
    private long _dataRevision;

    /// <summary>Composes the original catalog and metadata with Shared's retained native byte inspector.</summary>
    /// <returns>The shared two-pane layout with session-only widths and collapse state.</returns>
    private BrowserWorkspace BuildDataView()
    {
        _catalog.Initialize(Localization);
        AutomationProperties.SetAutomationId(_catalog, "Explore.CatalogHost");
        AutomationProperties.SetAutomationId(_metadata, "Explore.Metadata");
        Slfx77.Multitool.WinUI.Localization.Localization.SetContext(_metadata, Localization);
        _metadata.MaxHeight = 260;
        var metadata = new Expander
        {
            Content = _metadata, HorizontalAlignment = HorizontalAlignment.Stretch,
            HorizontalContentAlignment = HorizontalAlignment.Stretch
        };
        AutomationProperties.SetAutomationId(metadata, "Explore.MetadataPanel");
        Localization.Bind(metadata, Expander.HeaderProperty, "Data.Metadata");
        Localization.Bind(metadata, AutomationProperties.NameProperty, "Data.Metadata");
        var browser = new Grid { RowSpacing = 8, Margin = new Thickness(4) };
        browser.RowDefinitions.Add(new RowDefinition { Height = new GridLength(1, GridUnitType.Star) });
        browser.RowDefinitions.Add(new RowDefinition { Height = GridLength.Auto });
        browser.RowDefinitions.Add(new RowDefinition { Height = GridLength.Auto });
        browser.Children.Add(_catalog);
        Grid.SetRow(metadata, 1);
        browser.Children.Add(metadata);
        var extraction = BuildExtractionCommands();
        Grid.SetRow(extraction, 2);
        browser.Children.Add(extraction);
        _assetContents.Initialize(Localization, "Explore.Content");
        _assetContents.Failed += OnDataContentFailed;
        _catalog.SelectionChanged += OnCatalogSelectionChanged;
        _catalog.CheckedSelectionChanged += OnCatalogChecksChanged;
        _dataPanels = new BrowserWorkspace
        {
            HasInspector = false, BrowserContent = browser, PreviewContent = _assetContents,
            InitialBrowserWidth = new GridLength(420), BrowserMinimumWidth = 240,
            PreviewMinimumWidth = 400
        };
        _dataPanels.Initialize(Localization, "Data.Catalog", null, "Explore.Data");
        return _dataPanels;
    }

    /// <summary>Presents exact catalog metadata while replacing only the selected raw-byte dependency.</summary>
    /// <param name="sender">The retained catalog list.</param>
    /// <param name="args">The native selection-change notification.</param>
    private void OnCatalogSelectionChanged(object? sender, EventArgs args)
    {
        if (_closed) return;
        var entry = _catalog.SelectedItem;
        _metadata.Clear();
        if (entry is not null && _dataSnapshot is { } snapshot && Workspace.Session.IsCurrent(snapshot))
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
        RefreshExtractionAvailability();
    }

    /// <summary>Invalidates the old catalog and immediately cancels its reader before asynchronous scanning begins.</summary>
    private void ClearDataCatalog()
    {
        _dataSnapshot = null;
        _catalog.SetSource(null);
        _metadata.Clear();
        QueueDataContent(null, null);
        RefreshExtractionAvailability();
    }

    /// <summary>Serializes factories while Shared immediately cancels and retains the previous content reader.</summary>
    /// <param name="snapshot">The generation paired with the displayed catalog, or null to clear it.</param>
    /// <param name="entry">The exact original catalog object selected by the user.</param>
    private void QueueDataContent(BrowserSnapshot? snapshot, AssetCatalogEntry? entry)
    {
        _dataRequest?.Cancel();
        var cancellation = new CancellationTokenSource();
        _dataRequest = cancellation;
        var revision = ++_dataRevision;
        var clearance = _assetContents.ClearAsync();
        _dataTransition = BindDataContentAsync(_dataTransition, clearance, snapshot, entry, revision, cancellation);
    }

    /// <summary>Admits only the current selection and transfers its lease-bearing reader to the shared view.</summary>
    /// <param name="previous">The previous tracked factory, including stale-result retirement.</param>
    /// <param name="clearance">The immediately started cancellation and retirement of the displayed reader.</param>
    /// <param name="snapshot">The catalog's original generation.</param>
    /// <param name="entry">The original selected entry, or null for clearance only.</param>
    /// <param name="revision">The selection generation that may publish a result or diagnostic.</param>
    /// <param name="cancellation">This request's cancellation owner, disposed after its factory drains.</param>
    private async Task BindDataContentAsync(Task previous, Task clearance, BrowserSnapshot? snapshot,
        AssetCatalogEntry? entry, long revision, CancellationTokenSource cancellation)
    {
        AssetContentReader? reader = null;
        var token = cancellation.Token;
        try
        {
            await Task.WhenAll(previous, clearance);
            token.ThrowIfCancellationRequested();
            await RetireUnsubmittedOwnersAsync();
            if (snapshot is null || entry is null || !IsCurrentData(snapshot, entry, revision)) return;
            reader = await CatalogContentPreparation.CreateAsync(snapshot, entry, token);
            if (!IsCurrentData(snapshot, entry, revision) || token.IsCancellationRequested) return;
            var transferred = reader;
            reader = null; // Shared takes ownership immediately, including rejection or failed retirement.
            await _assetContents.SetReaderAsync(transferred);
        }
        catch (OperationCanceledException) when (token.IsCancellationRequested ||
                                                snapshot?.CancellationToken.IsCancellationRequested == true)
        {
            // Selection or source retirement invalidates this result without replacing the current status.
        }
        catch (Exception error)
        {
            if (error.Data[CatalogContentPreparation.RetirementDataKey] is IAsyncDisposable owner)
                _unsubmittedOwners.Add(owner);
            if (!_closed && revision == _dataRevision) SetLocalizedStatus("Preview.Error", error.Message);
            System.Diagnostics.Trace.TraceError("Catalog content preparation failed: {0}", error);
        }
        finally
        {
            if (reader is not null)
            {
                _unsubmittedOwners.Add(reader);
                try { await RetireUnsubmittedOwnersAsync(); }
                catch (Exception error) { System.Diagnostics.Trace.TraceError("Catalog content retirement failed: {0}", error); }
            }
            if (ReferenceEquals(_dataRequest, cancellation)) _dataRequest = null;
            cancellation.Dispose();
        }
    }

    /// <summary>Rejects stale selection results even when two source generations contain equal paths.</summary>
    /// <param name="snapshot">The source captured before preparation.</param>
    /// <param name="entry">The exact original catalog object.</param>
    /// <param name="revision">The selection generation admitted by the request.</param>
    /// <returns>Whether the open window still displays that exact source and selection.</returns>
    private bool IsCurrentData(BrowserSnapshot snapshot, AssetCatalogEntry entry, long revision) =>
        !_closed && revision == _dataRevision && Workspace.Session.IsCurrent(snapshot)
        && ReferenceEquals(snapshot, _dataSnapshot) && ReferenceEquals(entry, _catalog.SelectedItem);

    /// <summary>Retries failed stale-reader cleanup before another factory can retain additional resources.</summary>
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
        if (!_closed && _dataSnapshot is { } snapshot && Workspace.Session.IsCurrent(snapshot))
            SetLocalizedStatus("Preview.Error", error.Message);
    }

    /// <summary>Cancels and drains factories and native reads before window source and localization retirement.</summary>
    private async Task DisposeDataAsync()
    {
        ++_dataRevision;
        _dataSnapshot = null;
        _catalog.SelectionChanged -= OnCatalogSelectionChanged;
        _catalog.CheckedSelectionChanged -= OnCatalogChecksChanged;
        _assetContents.Failed -= OnDataContentFailed;
        var cancellation = _dataRequest?.CancelAsync() ?? Task.CompletedTask;
        var retirement = _assetContents.DisposeAsync().AsTask();
        var extraction = DisposeExtractionAsync();
        var catalog = _catalog.DisposeAsync().AsTask();
        List<Exception> failures = [];
        try { await Task.WhenAll(_dataTransition, retirement, cancellation, extraction, catalog); }
        catch (Exception error) { failures.Add(error); }
        try { await RetireUnsubmittedOwnersAsync(); }
        catch (Exception error) { failures.Add(error); }
        try { _metadata.Dispose(); }
        catch (Exception error) { failures.Add(error); }
        _dataPanels?.Dispose();
        if (failures.Count > 0) throw new AggregateException("Catalog content cleanup failed.", failures);
    }
}
