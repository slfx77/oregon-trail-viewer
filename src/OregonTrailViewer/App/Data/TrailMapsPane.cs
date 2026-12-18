using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Controls.Primitives;
using Microsoft.UI.Xaml.Media;
using Microsoft.UI.Xaml.Shapes;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using TrailMapLayer = Slfx77.Multitool.Core.Maps.MapLayer;
using Slfx77.Multitool.Core.Worlds;
using Slfx77.Multitool.WinUI.Workflows;
using Slfx77.Multitool.WinUI.Worlds;

namespace OregonTrailViewer.Data;

/// <summary>Retains the map viewer and reports the detected edition to the shared source header.</summary>
internal sealed class TrailMapsPane
{
    private readonly WorldViewerHost _host = new() { ShowCatalogPane = false };
    private readonly ComboBox _editions = new() { DisplayMemberPath = nameof(WorldEntry.Label), Visibility = Visibility.Collapsed };
    private readonly Grid _view = new() { RowSpacing = 8, Margin = new Thickness(4) };
    private readonly Grid _timeline = new() { ColumnSpacing = 8, Visibility = Visibility.Collapsed };
    private readonly Slider _distance = new() { StepFrequency = TrailMapGeometry.MilesPerPoint, IsThumbToolTipEnabled = false };
    private readonly TextBlock _miles = new() { VerticalAlignment = VerticalAlignment.Center, MinWidth = 72, TextAlignment = TextAlignment.Right };
    private readonly Button _previousStop = new();
    private readonly Button _nextStop = new();
    private readonly Canvas _progressCover = new() { IsHitTestVisible = false };
    private readonly Ellipse _progress = new()
    {
        Width = 14,
        Height = 14,
        StrokeThickness = 3,
        Fill = new SolidColorBrush(Microsoft.UI.Colors.White),
        Stroke = new SolidColorBrush(Microsoft.UI.Colors.Black),
        Visibility = Visibility.Collapsed
    };
    private readonly WindowWorkflowServices _services;
    private readonly Action<BrowserSnapshot, string?> _editionDetected;
    private readonly TrailMapPreview _detail;
    private BrowserSnapshot? _snapshot;
    private TrailMapSource? _source;
    private WorldEntry? _previewEntry;
    private TrailMapLayer? _previewRoute;
    private bool _updatingEditions;

    internal TrailMapsPane(WindowWorkflowServices services, Action<BrowserSnapshot, string?> editionDetected)
    {
        _services = services;
        _editionDetected = editionDetected;
        _detail = new TrailMapPreview(services);
        AutomationProperties.SetAutomationId(_host, "Oregon.Maps.Viewer");
        AutomationProperties.SetAutomationId(_editions, "Oregon.Maps.Edition");
        services.Localization.Bind(_editions, AutomationProperties.NameProperty, "Maps.Edition");
        _view.RowDefinitions.Add(new RowDefinition { Height = GridLength.Auto });
        _view.RowDefinitions.Add(new RowDefinition { Height = new GridLength(1, GridUnitType.Star) });
        _view.RowDefinitions.Add(new RowDefinition { Height = GridLength.Auto });
        _view.RowDefinitions.Add(new RowDefinition { Height = GridLength.Auto });
        _view.Children.Add(_editions);
        Grid.SetRow(_host, 1);
        _view.Children.Add(_host);
        _timeline.ColumnDefinitions.Add(new ColumnDefinition { Width = GridLength.Auto });
        _timeline.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(1, GridUnitType.Star) });
        _timeline.ColumnDefinitions.Add(new ColumnDefinition { Width = GridLength.Auto });
        _timeline.ColumnDefinitions.Add(new ColumnDefinition { Width = GridLength.Auto });
        _timeline.Children.Add(_previousStop);
        Grid.SetColumn(_distance, 1);
        _timeline.Children.Add(_distance);
        Grid.SetColumn(_nextStop, 2);
        _timeline.Children.Add(_nextStop);
        Grid.SetColumn(_miles, 3);
        _timeline.Children.Add(_miles);
        AutomationProperties.SetAutomationId(_previousStop, "Oregon.Maps.PreviousStop");
        AutomationProperties.SetAutomationId(_nextStop, "Oregon.Maps.NextStop");
        services.Localization.Bind(_previousStop, ContentControl.ContentProperty, "Maps.PreviousStop");
        services.Localization.Bind(_nextStop, ContentControl.ContentProperty, "Maps.NextStop");
        _previousStop.Click += OnPreviousStop;
        _nextStop.Click += OnNextStop;
        Grid.SetRow(_timeline, 2);
        _view.Children.Add(_timeline);
        Grid.SetRow(_detail.View, 3);
        _view.Children.Add(_detail.View);
        AutomationProperties.SetAutomationId(_distance, "Oregon.Maps.Distance");
        services.Localization.Bind(_distance, AutomationProperties.NameProperty, "Maps.Scrub");
        _distance.ValueChanged += OnDistanceChanged;
        _progressCover.Children.Add(_progress);
        _host.Map.SetViewportCover(_progressCover);
        _host.Map.DocumentChanged += OnMapDocumentChanged;
        _host.Map.VisibilityChanged += OnMapVisibilityChanged;
        _host.Map.ViewChanged += OnMapViewChanged;
        _editions.SelectionChanged += OnEditionChanged;
        _host.EntryChanged += OnEntryChanged;
        _host.SelectionChanged += OnMarkerSelected;
        _host.SetPresentationActive(false);
    }

    internal FrameworkElement View => _view;
    internal void SetPresentationActive(bool active) => _host.SetPresentationActive(active);

    internal async Task SetSourceAsync(BrowserSnapshot snapshot, IReadOnlyList<AssetCatalogEntry> assets)
    {
        var source = new TrailMapSource(snapshot, assets);
        _snapshot = snapshot;
        _source = source;
        _updatingEditions = true;
        try
        {
            _editions.ItemsSource = source.Entries;
            _editions.Visibility = source.Entries.Count > 1 ? Visibility.Visible : Visibility.Collapsed;
        }
        finally
        {
            _updatingEditions = false;
        }

        _editionDetected(snapshot, source.Entries.FirstOrDefault()?.Label);
        if (source.Entries.Count > 0)
        {
            await _host.SetSourceAsync(source, snapshot.CancellationToken);
        }
    }

    internal Task ClearSourceAsync()
    {
        _snapshot = null;
        _source = null;
        _detail.SetEntry(null, null, null);
        _editions.ItemsSource = null;
        _editions.Visibility = Visibility.Collapsed;
        return _host.ClearSourceAsync();
    }

    internal async ValueTask DisposeAsync()
    {
        _snapshot = null;
        _source = null;
        _editions.SelectionChanged -= OnEditionChanged;
        _distance.ValueChanged -= OnDistanceChanged;
        _previousStop.Click -= OnPreviousStop;
        _nextStop.Click -= OnNextStop;
        _host.EntryChanged -= OnEntryChanged;
        _host.SelectionChanged -= OnMarkerSelected;
        _host.Map.DocumentChanged -= OnMapDocumentChanged;
        _host.Map.VisibilityChanged -= OnMapVisibilityChanged;
        _host.Map.ViewChanged -= OnMapViewChanged;
        try { await _detail.DisposeAsync(); }
        finally { await _host.DisposeAsync(); }
    }

    private TrailMapLayer? VisibleRoute => _host.Map.Document?.Layers.FirstOrDefault(layer =>
        layer.ExclusiveGroupId == TrailMapGeometry.RouteGroup && layer.Shapes.Count > 0 &&
        _host.Map.VisibleLayers.Contains(layer.Id));

    private void OnMapDocumentChanged(object? sender, EventArgs args)
    {
        _previewEntry = null;
        _distance.Value = 0;
        RefreshTimeline();
    }

    private void OnMapVisibilityChanged(object? sender, EventArgs args) => RefreshTimeline();
    private void OnMapViewChanged(object? sender, EventArgs args) => PlaceProgress();

    private void OnDistanceChanged(object sender, RangeBaseValueChangedEventArgs args)
    {
        PlaceProgress();
        UpdateTravelPosition();
    }

    private void RefreshTimeline()
    {
        var route = VisibleRoute;
        var entry = _host.CurrentEntry;
        if (!ReferenceEquals(_previewRoute, route) || !ReferenceEquals(_previewEntry, entry))
        {
            _previewRoute = route;
            _previewEntry = entry;
            _detail.SetStops(entry is null ? [] : _source?.PreviewStops(entry, route) ?? []);
        }

        _timeline.Visibility = route is null ? Visibility.Collapsed : Visibility.Visible;
        if (route is not null)
        {
            _distance.Maximum = (route.Shapes[0].Points.Count - 1) * TrailMapGeometry.MilesPerPoint;
        }
        PlaceProgress();
        UpdateTravelPosition();
    }

    private void UpdateTravelPosition()
    {
        var miles = (int)_distance.Value;
        var progress = _host.CurrentEntry is { } entry && VisibleRoute is { } route
            ? _source?.RouteProgress(entry, route, miles) : null;
        _detail.SetDistance(miles, progress?.NextStop, progress?.HuntStop);
        var stops = StopMiles();
        _previousStop.IsEnabled = stops.Any(stop => stop < miles);
        _nextStop.IsEnabled = stops.Any(stop => stop > miles && stop <= _distance.Maximum);
    }

    /// <summary>The miles at which the shown route reaches each of its stops.</summary>
    private IReadOnlyList<int> StopMiles() => _host.CurrentEntry is { } entry && VisibleRoute is { } route
        ? _source?.StopMiles(entry, route) ?? [] : [];

    /// <summary>Moves back to the last stop before the current distance.</summary>
    private void OnPreviousStop(object sender, RoutedEventArgs args)
    {
        var miles = (int)_distance.Value;
        var stops = StopMiles().Where(stop => stop < miles).ToArray();
        _distance.Value = stops.Length == 0 ? 0 : stops.Max();
    }

    /// <summary>Moves on to the next stop after the current distance.</summary>
    private void OnNextStop(object sender, RoutedEventArgs args)
    {
        var miles = (int)_distance.Value;
        var stops = StopMiles().Where(stop => stop > miles && stop <= _distance.Maximum).ToArray();
        if (stops.Length > 0)
        {
            _distance.Value = stops.Min();
        }
    }

    private void PlaceProgress()
    {
        _progress.Visibility = Visibility.Collapsed;
        if (_timeline.Visibility != Visibility.Visible || VisibleRoute is not { } route || _host.Map.ViewState is not { } view)
        {
            return;
        }
        var miles = (int)_distance.Value;
        var points = route.Shapes[0].Points;
        var position = view.ToScreen(points[Math.Min(miles / TrailMapGeometry.MilesPerPoint, points.Count - 1)]);
        Canvas.SetLeft(_progress, position.X - _progress.Width / 2);
        Canvas.SetTop(_progress, position.Y - _progress.Height / 2);
        _progress.Visibility = Visibility.Visible;
        _services.Localization.Bind(_miles, TextBlock.TextProperty, "Maps.Distance", miles);
    }

    private void OnEntryChanged(object? sender, WorldEntryChangedEventArgs args)
    {
        if (args.Entry is { } entry && _snapshot is { } snapshot && _source?.Entries.Contains(entry) == true)
        {
            _editionDetected(snapshot, entry.Label);
        }
        _updatingEditions = true;
        try { _editions.SelectedItem = args.Entry; }
        finally { _updatingEditions = false; }
        _detail.SetEntry(_snapshot, _source, args.Entry);
        _previewEntry = null;
        _previewRoute = null;
        RefreshTimeline();
    }

    private void OnMarkerSelected(object? sender, WorldViewerSelectionEventArgs args)
    {
        if (args.ElementId is { } marker && _source?.GetStop(args.Entry, marker) is { } stop)
        {
            _detail.SelectStop(stop);
        }
    }

    private async void OnEditionChanged(object sender, SelectionChangedEventArgs args)
    {
        if (_updatingEditions || _snapshot is not { } snapshot || _editions.SelectedItem is not WorldEntry entry)
        {
            return;
        }
        try { await _host.SelectEntryAsync(entry.Id, cancellationToken: snapshot.CancellationToken); }
        catch (OperationCanceledException) when (snapshot.CancellationToken.IsCancellationRequested) { }
        catch (Exception failure) { _services.ReportFailure(nameof(TrailMapsPane), failure); }
    }
}
