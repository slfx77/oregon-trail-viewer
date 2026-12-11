using System.Collections.ObjectModel;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Media;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Settings;
using Slfx77.Multitool.WinUI.Browsing;
using Slfx77.Multitool.WinUI.Images;
using Slfx77.Multitool.WinUI.Localization;

namespace OregonTrailViewer;

/// <summary>Wires the generated native page to shared gallery, cache and worker owners.</summary>
/// <remarks>This GUI partial keeps thumbnail events beside their source retirement; the existing page owns preview focus.</remarks>
public sealed partial class BatchConverterPage
{
    private readonly Dictionary<ScanNode, ScanBrowserTile> _thumbnailTiles = new(ReferenceEqualityComparer.Instance);
    private readonly ObservableCollection<ScanBrowserTile> _visibleThumbnails = [];
    private ApplicationThumbnailCache? _thumbnailCache;
    private readonly ThumbnailSourceLifetime<ThumbnailLoader<ScanNode>> _thumbnailSources = new();
    private bool _thumbnailGalleryCleanupAttempted;
    private Exception? _thumbnailGalleryCleanupFailure;
    private double _treeScrollOffset;
    private bool _waitingForThumbnailRetirement;
    private double _thumbnailLoaderScale;

    /// <summary>Connects window-owned services once and restores only the browser's saved view preference.</summary>
    /// <param name="localization">The existing window's live display bindings.</param>
    /// <param name="settings">The workflow-only view-mode preference, independent of session panel widths.</param>
    /// <param name="cache">The application's lazy, bounded persistent artwork cache.</param>
    internal void ConfigureThumbnailBrowser(LocalizationController localization, BrowserViewSettings settings,
        ApplicationThumbnailCache cache)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(localization);
        ArgumentNullException.ThrowIfNull(settings);
        ArgumentNullException.ThrowIfNull(cache);
        if (_browserInitialized) throw new InvalidOperationException("The asset browser is already configured.");
        _browserInitialized = true;
        _thumbnailCache = cache;
        AssetThumbnails.ItemsView.ItemsSource = _visibleThumbnails;
        AssetThumbnails.ViewModeChanged += OnBrowserViewModeChanged;
        AssetThumbnails.ThumbnailScaleChanged += OnThumbnailScaleChanged;
        AssetThumbnails.ThumbnailRequested += OnThumbnailRequested;
        AssetThumbnails.ItemsView.SelectionChanged += OnThumbnailSelectionChanged;
        BrowserFilters.SettingsFailed += OnBrowserSettingsFailed;
        VisibilityFilters.Initialize(_browser.Types, localization, "Assets.Visibility");
        _ = RunPageWorkAsync(() => BrowserFilters.InitializeAsync(AssetThumbnails, localization, settings));
    }

    /// <summary>Reports persisted view-mode failures without changing the active source or preview.</summary>
    private void OnBrowserSettingsFailed(object? sender, Exception error)
    {
        if (!_disposed) SetLocalizedText(PreviewDetailText, "Settings.Error", error.Message);
    }

    /// <summary>Rebinds only thumbnail artwork when the shared gallery moves to another display scale.</summary>
    /// <param name="sender">The retained asset gallery.</param>
    /// <param name="args">The changed display scale.</param>
    private void OnThumbnailScaleChanged(object? sender, EventArgs args)
    {
        if (!_disposed)
        {
            _ = RunPageWorkAsync(RebindThumbnailScaleAsync);
        }
    }

    /// <summary>Retains the catalog and native rows while obsolete pixel work drains through its existing owner.</summary>
    /// <returns>The existing retirement/resume operation, or immediate completion when no replacement is needed.</returns>
    private Task RebindThumbnailScaleAsync()
    {
        if (_disposed || CurrentSelection() is not { } selection ||
            (_thumbnailSources.Current is not null && _thumbnailLoaderScale == AssetThumbnails.ThumbnailScale))
        {
            return Task.CompletedTask;
        }

        _thumbnailSources.Detach();
        foreach (var tile in _thumbnailTiles.Values.ToArray())
        {
            if (_disposed || !ReferenceEquals(selection, CurrentSelection()))
            {
                return Task.CompletedTask;
            }

            tile.Reset();
        }

        if (_disposed || !ReferenceEquals(selection, CurrentSelection()) || _waitingForThumbnailRetirement)
        {
            return Task.CompletedTask;
        }

        _waitingForThumbnailRetirement = true;
        return ResumeThumbnailsAfterRetirementAsync();
    }

    /// <summary>Creates exact-occurrence tiles and borrows the existing recursive check owner.</summary>
    /// <param name="selection">The accepted current source catalog and original scan tree.</param>
    private void PrepareThumbnailSource(ScanCheckSelection selection)
    {
        ResetThumbnailSource();
        var snapshot = selection.Checks.Snapshot;
        foreach (var node in selection.Content.Scan.Root.Descendants().Prepend(selection.Content.Scan.Root))
        {
            var tile = new ScanBrowserTile(node, _strings);
            if (node.IsCheckable)
                tile.BindExportGroupCheck(() => node.IsChecked, value =>
                {
                    if (ReferenceEquals(selection, CurrentSelection()) && selection.ContainsCurrentNode(snapshot, node))
                        selection.Checks.SetChecked(snapshot, node, value);
                });
            _thumbnailTiles.Add(node, tile);
        }
    }

    /// <summary>Copies visible native tree order into retained shared tiles without changing any export check.</summary>
    private void ApplyThumbnailProjection()
    {
        _visibleThumbnails.Clear();
        _displayedAssets.Clear();
        var pending = new Stack<TreeViewNode>(FilesTree.RootNodes.Reverse());
        while (pending.TryPop(out var node))
        {
            if (node.Content is ScanNode source && _thumbnailTiles.TryGetValue(source, out var tile))
            {
                _displayedAssets.Add(source);
                _visibleThumbnails.Add(tile);
            }
            for (var index = node.Children.Count - 1; index >= 0; index--) pending.Push(node.Children[index]);
        }
        SynchronizeThumbnailFocus();
    }

    /// <summary>Mirrors logical preview focus without opening another decoder or initiating playback.</summary>
    private void SynchronizeThumbnailFocus()
    {
        var previous = _updatingTree;
        _updatingTree = true;
        try
        {
            AssetThumbnails.ItemsView.SelectedItem = _focusedNode is not null && _displayedAssets.Contains(_focusedNode)
                && _thumbnailTiles.TryGetValue(_focusedNode, out var tile) ? tile : null;
        }
        finally { _updatingTree = previous; }
    }

    /// <summary>Admits one current user-focused tile into the existing tree preview owner.</summary>
    private async void OnThumbnailSelectionChanged(object sender, SelectionChangedEventArgs args)
    {
        if (_disposed || _updatingTree || AssetThumbnails.ItemsView.SelectedItem is not ScanBrowserTile tile ||
            ReferenceEquals(_focusedNode, tile.Reference) || !_browser.Contains(tile.Reference)) return;
        if (CurrentSelection()?.ContainsCurrentNode(_snapshot!, tile.Reference) != true) return;
        _focusedNode = tile.Reference;
        _updatingTree = true;
        try { FilesTree.SelectedNode = _treeNodes[tile.Reference]; }
        finally { _updatingTree = false; }
        await UpdatePreviewAsync(tile.Reference);
    }

    /// <summary>Switches between retained tree and thumbnail presentations, preserving separate scroll positions.</summary>
    private void OnBrowserViewModeChanged(object? sender, EventArgs args)
    {
        if (_disposed) return;
        var thumbnails = AssetThumbnails.ViewMode == BrowserViewMode.Thumbnails;
        if (thumbnails) _treeScrollOffset = FindTreeScrollViewer(FilesTree)?.VerticalOffset ?? _treeScrollOffset;
        var previous = _updatingTree;
        _updatingTree = true;
        try
        {
            FilesTree.Visibility = TreeHeaders.Visibility = thumbnails ? Visibility.Collapsed : Visibility.Visible;
            AssetThumbnails.Visibility = thumbnails ? Visibility.Visible : Visibility.Collapsed;
            SynchronizeThumbnailFocus();
        }
        finally { _updatingTree = previous; }
        if (!thumbnails)
        {
            var snapshot = _snapshot;
            DispatcherQueue.TryEnqueue(() =>
            {
                if (!_disposed && ReferenceEquals(snapshot, _snapshot) && AssetThumbnails.ViewMode == BrowserViewMode.List)
                    FindTreeScrollViewer(FilesTree)?.ChangeView(null, _treeScrollOffset, null, true);
            });
        }
    }

    /// <summary>Finds the native tree's scroll owner without maintaining a second scrolling implementation.</summary>
    /// <param name="root">The retained tree or one of its template elements.</param>
    /// <returns>The native scrolling element, or null before its template is mounted.</returns>
    private static ScrollViewer? FindTreeScrollViewer(DependencyObject root)
    {
        if (root is ScrollViewer scroll) return scroll;
        for (var index = 0; index < VisualTreeHelper.GetChildrenCount(root); index++)
            if (FindTreeScrollViewer(VisualTreeHelper.GetChild(root, index)) is { } child) return child;
        return null;
    }

    /// <summary>Queues a realized current tile through the shared bounded worker, retaining its source until drain.</summary>
    [System.Diagnostics.CodeAnalysis.SuppressMessage("Reliability", "CA2000:Dispose objects before losing scope",
        Justification = "CreateThumbnailLoader returns a borrowed loader after _thumbnailSources.Adopt; construction failures retain the loader or lease through RetireRejected. The page drains that owner during reset or shutdown.")]
    private void OnThumbnailRequested(object? sender, ThumbnailTile requested)
    {
        if (_disposed || requested is not ScanBrowserTile tile || !tile.CanRequestThumbnail ||
            CurrentSelection() is not { } selection || !selection.ContainsCurrentNode(_snapshot!, tile.Reference) ||
            !_thumbnailTiles.TryGetValue(tile.Reference, out var current) || !ReferenceEquals(current, tile)) return;
        if (!_thumbnailSources.Retirement.IsCompletedSuccessfully)
        {
            if (!_waitingForThumbnailRetirement)
            {
                _waitingForThumbnailRetirement = true;
                _ = RunPageWorkAsync(ResumeThumbnailsAfterRetirementAsync);
            }
            return;
        }
        try { (_thumbnailSources.Current ?? CreateThumbnailLoader(selection)).Request(tile); }
        catch (Exception error) when (!_disposed)
        {
            SetLocalizedText(PreviewDetailText, "Preview.Error", error.Message);
        }
    }

    /// <summary>Waits for obsolete work once, then queues only realized tiles from the latest source.</summary>
    /// <returns>Completion after prior owners drain and current visible requests are admitted.</returns>
    private async Task ResumeThumbnailsAfterRetirementAsync()
    {
        try
        {
            if (_thumbnailSources.Retirement.IsFaulted || _thumbnailSources.Retirement.IsCanceled)
            {
                await _thumbnailSources.RetryAsync();
            }
            else
            {
                await _thumbnailSources.WaitAsync();
            }
        }
        finally { _waitingForThumbnailRetirement = false; }
        if (_disposed || AssetThumbnails.ViewMode != BrowserViewMode.Thumbnails ||
            CurrentSelection() is not { } selection)
        {
            return;
        }

        foreach (var tile in _visibleThumbnails.ToArray())
        {
            if (_disposed || !ReferenceEquals(selection, CurrentSelection()) ||
                AssetThumbnails.ViewMode != BrowserViewMode.Thumbnails)
            {
                return;
            }

            if (tile.IsRealized)
            {
                OnThumbnailRequested(this, tile);
            }
        }
    }

    /// <summary>Transfers the exact source lease to the shared loader, which retires it after all decoder work.</summary>
    /// <param name="selection">The catalog still owned by this page's source snapshot.</param>
    /// <returns>The loader whose decoder uses application format interpretation and shared media processing.</returns>
    private ThumbnailLoader<ScanNode> CreateThumbnailLoader(ScanCheckSelection selection)
    {
        var snapshot = selection.Checks.Snapshot;
        BrowserLease? lease = snapshot.AcquireLease();
        ThumbnailLoader<ScanNode>? loader = null;
        try
        {
            var scale = AssetThumbnails.ThumbnailScale;
            var producer = new ScanThumbnailProducer(snapshot.Source.Id, selection.Content.Catalog,
                _thumbnailCache ?? throw new InvalidOperationException("Thumbnail services are not configured."));
            loader = new ThumbnailLoader<ScanNode>(DispatcherQueue,
                Math.Max(1, (int)Math.Round(ThumbnailGallery.ThumbnailCellDips * scale)), scale, inputOwner: lease);
            lease = null;
            loader.BeginContentSession((node, pixels, token) => ProduceThumbnail(producer, node, pixels, token),
                snapshot.CancellationToken);
            _thumbnailSources.Adopt(loader);
            _thumbnailLoaderScale = scale;
            return loader;
        }
        catch
        {
            _thumbnailSources.RetireRejected(loader is not null ? loader : lease!);
            throw;
        }
    }

    /// <summary>Adapts portable image or audio metadata to shared tile publication without invoking playback.</summary>
    private static ThumbnailContent? ProduceThumbnail(ScanThumbnailProducer producer, ScanNode node, int pixels,
        CancellationToken cancellationToken)
    {
        try
        {
            var audio = producer.InspectAudio(node, cancellationToken);
            if (audio is not null) return new ThumbnailContent(null, mediaMetadata: audio);
            try
            {
                var image = producer.ProduceImage(node, pixels, cancellationToken);
                return image is not null ? new ThumbnailContent(image) : null;
            }
            catch (InvalidDataException error)
            {
                throw new InvalidDataException("The image could not be decoded for its thumbnail.", error);
            }
        }
        catch (NotSupportedException error)
        {
            return ThumbnailContent.Declined(DocumentText.Resource("Assets.ThumbnailDeclined", error.Message));
        }
    }

    /// <summary>Detaches old presentation immediately and retains every asynchronous drain through page shutdown.</summary>
    private void ResetThumbnailSource()
    {
        _thumbnailSources.Detach();
        foreach (var tile in _thumbnailTiles.Values) tile.ClearExportCheck();
        _thumbnailTiles.Clear();
        _visibleThumbnails.Clear();
        _displayedAssets.Clear();
        _treeScrollOffset = 0;
        AssetThumbnails.ResetScrollPositions();
    }

    /// <summary>Gets whether detached inputs or incomplete native gallery cleanup still prevent safe window closure.</summary>
    private bool HasPendingThumbnailCleanup =>
        _thumbnailSources.HasPendingRetirement ||
        (_disposed && (!_thumbnailSources.IsClosed || !_thumbnailGalleryCleanupAttempted ||
                       _thumbnailGalleryCleanupFailure is not null));

    /// <summary>Retries failed thumbnail inputs after initial teardown and releases a previously skipped gallery once.</summary>
    /// <returns>Completion after retryable inputs and the gallery retire; partially failed gallery disposal remains blocking.</returns>
    /// <exception cref="InvalidOperationException">Initial thumbnail detachment did not complete.</exception>
    private async Task RetryThumbnailBrowserCleanupAsync()
    {
        if (!_thumbnailSources.IsClosed)
        {
            throw new InvalidOperationException("Initial thumbnail teardown must complete before input-cleanup retry.");
        }
        await _thumbnailSources.RetryAsync();
        DisposeThumbnailGallery();
    }

    /// <summary>Releases the native gallery once, retaining a partial disposal failure instead of replaying native teardown.</summary>
    private void DisposeThumbnailGallery()
    {
        if (_thumbnailGalleryCleanupAttempted)
        {
            if (_thumbnailGalleryCleanupFailure is { } failure)
                System.Runtime.ExceptionServices.ExceptionDispatchInfo.Capture(failure).Throw();
            return;
        }
        _thumbnailGalleryCleanupAttempted = true;
        try { AssetThumbnails.Dispose(); }
        catch (Exception failure)
        {
            _thumbnailGalleryCleanupFailure = failure;
            throw;
        }
    }

    /// <summary>Drains source-owned decoders before disposing the shared gallery and its native subscriptions.</summary>
    private async Task DisposeThumbnailBrowserAsync()
    {
        BrowserFilters.SettingsFailed -= OnBrowserSettingsFailed;
        AssetThumbnails.ViewModeChanged -= OnBrowserViewModeChanged;
        AssetThumbnails.ThumbnailScaleChanged -= OnThumbnailScaleChanged;
        AssetThumbnails.ThumbnailRequested -= OnThumbnailRequested;
        AssetThumbnails.ItemsView.SelectionChanged -= OnThumbnailSelectionChanged;
        ResetThumbnailSource();
        await _thumbnailSources.DisposeAsync();
        DisposeThumbnailGallery();
    }
}
