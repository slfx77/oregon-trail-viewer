using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Media.Imaging;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Concurrency;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Worlds;
using Slfx77.Multitool.WinUI.Images;
using Slfx77.Multitool.WinUI.Workflows;

namespace OregonTrailViewer.Data;

/// <summary>Shows one optional trail preview at a time and retires its reads on source replacement.</summary>
internal sealed class TrailMapPreview : IAsyncDisposable
{
    private const double PictureMaxWidth = 300;
    private const double PictureMaxHeight = 112;
    private const double MinimumHuntingScale = 0.6;

    private enum Detail { Map, Travel, Landmark, Crossing, Hunting }
    private readonly WindowWorkflowServices _window;
    private readonly LatestOnlyJob _load = new(1);
    private readonly ComboBox _mode = new();
    private readonly ComboBox _time = new();
    private readonly ComboBox _weather = new();
    private readonly ComboBox _ford = new();
    private readonly ComboBox _landmark = new() { DisplayMemberPath = nameof(TrailRouteStop.Name) };
    private readonly ComboBox _crossing = new() { DisplayMemberPath = nameof(TrailRouteStop.Name) };
    private readonly TextBlock _title = new()
    {
        VerticalAlignment = VerticalAlignment.Center, TextWrapping = TextWrapping.Wrap, Visibility = Visibility.Collapsed
    };
    private readonly StackPanel _pictures = new() { Orientation = Orientation.Horizontal, Spacing = 8 };
    private readonly ScrollViewer _pictureStrip;
    private BrowserSnapshot? _snapshot;
    private TrailMapSource? _source;
    private WorldEntry? _entry;
    private TrailRouteStop? _nextStop;
    private TrailRouteStop? _huntStop;
    private int _miles;
    private bool _updatingStops;

    internal TrailMapPreview(WindowWorkflowServices window)
    {
        _window = window;
        AddChoices(_mode, "Details", ["Map", "Travel", "Landmark", "Crossing", "Hunting"]);
        AddChoices(_time, "Time", ["Day", "Night"]);
        AddChoices(_weather, "Weather", ["Clear", "PartlyCloudy", "Cloudy", "Rainy", "VeryRainy", "Snowy",
            "VerySnowy", "Thunderstorm", "Blizzard", "Hail", "DustStorm", "Fog"]);
        AddChoices(_ford, "CrossingMode", ["Ford", "Float", "Ferry"]);
        RegisterStops(_landmark, "Landmark");
        RegisterStops(_crossing, "Crossing");
        AutomationProperties.SetAutomationId(_title, "Oregon.Maps.DetailTitle");
        View = new StackPanel { Spacing = 6, Visibility = Visibility.Collapsed, Children = { _mode, _title } };
        View.Children.Add(new StackPanel
        {
            Orientation = Orientation.Horizontal,
            Spacing = 8,
            Children = { _time, _landmark, _crossing, _weather, _ford }
        });
        _pictureStrip = new ScrollViewer
        {
            Content = _pictures,
            HorizontalScrollMode = ScrollMode.Auto,
            HorizontalScrollBarVisibility = ScrollBarVisibility.Auto,
            VerticalScrollMode = ScrollMode.Disabled,
            VerticalScrollBarVisibility = ScrollBarVisibility.Disabled
        };
        _pictureStrip.SizeChanged += (_, args) =>
        {
            if (args.NewSize.Width != args.PreviousSize.Width) FitHuntingPictures();
        };
        View.Children.Add(_pictureStrip);
        SetControlVisibility(Detail.Map);
    }

    internal StackPanel View { get; }

    internal void SetEntry(BrowserSnapshot? snapshot, TrailMapSource? source, WorldEntry? entry)
    {
        _load.Cancel();
        _snapshot = snapshot;
        _source = source;
        _entry = entry;
        _nextStop = null;
        _huntStop = null;
        _miles = 0;
        _mode.SelectedIndex = 0;
        SetStops([]);
        _pictures.Children.Clear();
        _window.Localization.SetRaw(_title, TextBlock.TextProperty, "");
        View.Visibility = entry is null ? Visibility.Collapsed : Visibility.Visible;
    }

    internal void SetDistance(int miles, TrailRouteStop? nextStop, TrailRouteStop? huntStop)
    {
        if (_miles == miles && ReferenceEquals(_nextStop, nextStop) && ReferenceEquals(_huntStop, huntStop)) return;
        var huntChanged = !ReferenceEquals(_huntStop, huntStop)
            || huntStop is { Id: <= 2 }
            && (_miles <= TrailHuntBackdrop.OpeningMileLimit) != (miles <= TrailHuntBackdrop.OpeningMileLimit);
        _miles = miles;
        _nextStop = nextStop;
        _huntStop = huntStop;
        if (_mode.SelectedIndex == (int)Detail.Travel || (_mode.SelectedIndex == (int)Detail.Hunting && huntChanged))
            _ = RefreshAsync();
    }

    internal void SelectStop(TrailRouteStop stop)
    {
        _updatingStops = true;
        try
        {
            (stop.IsCrossing ? _crossing : _landmark).SelectedItem = stop;
            _mode.SelectedIndex = (int)(stop.IsCrossing ? Detail.Crossing : Detail.Landmark);
        }
        finally { _updatingStops = false; }

        _ = RefreshAsync();
    }

    internal void SetStops(IReadOnlyList<TrailRouteStop> stops)
    {
        _updatingStops = true;
        try
        {
            SetStopChoices(_landmark, stops.Where(static stop => !stop.IsCrossing).ToArray());
            SetStopChoices(_crossing, stops.Where(static stop => stop.IsCrossing).ToArray());
        }
        finally { _updatingStops = false; }

        if (_mode.SelectedIndex is (int)Detail.Landmark or (int)Detail.Crossing) _ = RefreshAsync();
    }

    public async ValueTask DisposeAsync()
    {
        SetEntry(null, null, null);
        await _load.DisposeAsync();
    }

    private void AddChoices(ComboBox box, string name, IReadOnlyList<string> choices)
    {
        AutomationProperties.SetAutomationId(box, $"Oregon.Maps.{name}");
        _window.Localization.Bind(box, AutomationProperties.NameProperty, $"Maps.{name}");
        foreach (var choice in choices)
        {
            var item = new ComboBoxItem();
            _window.Localization.BindChoice(item, $"Maps.{name}.{choice}");
            box.Items.Add(item);
        }
        box.SelectedIndex = 0;
        box.SelectionChanged += OnChoiceChanged;
    }

    private void RegisterStops(ComboBox box, string name)
    {
        AutomationProperties.SetAutomationId(box, $"Oregon.Maps.Stop.{name}");
        _window.Localization.Bind(box, AutomationProperties.NameProperty, $"Maps.Details.{name}");
        box.SelectionChanged += OnChoiceChanged;
    }

    private void OnChoiceChanged(object sender, SelectionChangedEventArgs args)
    {
        if (!_updatingStops) _ = RefreshAsync();
    }

    private static void SetStopChoices(ComboBox box, IReadOnlyList<TrailRouteStop> choices)
    {
        var previous = box.SelectedItem as TrailRouteStop;
        box.ItemsSource = choices;
        box.SelectedItem = choices.FirstOrDefault(stop => stop.Id == previous?.Id) ?? choices.FirstOrDefault();
    }

    private async Task RefreshAsync()
    {
        var detail = (Detail)_mode.SelectedIndex;
        var stop = detail switch
        {
            Detail.Travel => _nextStop,
            Detail.Landmark => _landmark.SelectedItem as TrailRouteStop,
            Detail.Crossing => _crossing.SelectedItem as TrailRouteStop,
            Detail.Hunting => _huntStop,
            _ => null
        };
        SetControlVisibility(detail);
        _pictures.Children.Clear();
        _title.Visibility = detail == Detail.Travel && stop is not null ? Visibility.Visible : Visibility.Collapsed;
        if (detail == Detail.Travel && stop is not null)
            _window.Localization.Bind(_title, TextBlock.TextProperty, "Maps.Next", stop.Name);
        else
            _window.Localization.SetRaw(_title, TextBlock.TextProperty, "");
        if (detail == Detail.Map || _snapshot is not { } snapshot || _source is not { } source || _entry is not { } entry)
        {
            _load.Cancel();
            return;
        }

        var weather = _weather.SelectedIndex;
        var night = _time.SelectedIndex == 1;
        var crossingMode = _ford.SelectedIndex;
        var miles = _miles;
        try
        {
            await _load.RunOnContextAsync(async token =>
            {
                token.ThrowIfCancellationRequested();
                await using var lease = snapshot.AcquireLease();
                return await Task.Run(() => LoadPictures(source, entry, detail, stop, miles, weather, night,
                    crossingMode, token), token);
            }, images =>
            {
                foreach (var image in images)
                {
                    _pictures.Children.Add(new Image
                    {
                        Source = BitmapHelper.CreateFromRgba(image.Width, image.Height, image.Pixels.Span),
                        MaxWidth = PictureMaxWidth,
                        MaxHeight = PictureMaxHeight
                    });
                }

                FitHuntingPictures();
            }, snapshot.CancellationToken);
        }
        catch (Exception failure)
        {
            if (ReferenceEquals(_snapshot, snapshot)) _window.ReportFailure(nameof(TrailMapPreview), failure);
        }
    }

    private void FitHuntingPictures()
    {
        if (_mode.SelectedIndex != (int)Detail.Hunting || _pictures.Children.Count == 0 || _pictureStrip.ActualWidth <= 0)
            return;

        var pictures = _pictures.Children.OfType<Image>().ToArray();
        var fullWidth = pictures.Sum(static picture => picture.Source is BitmapSource { PixelHeight: > 0 } bitmap
            ? Math.Min(PictureMaxWidth, PictureMaxHeight * bitmap.PixelWidth / bitmap.PixelHeight)
            : PictureMaxWidth);
        // Leave one DIP per image for layout rounding. Keep the strip scrollable below the readable scale.
        var space = _pictures.Spacing * (pictures.Length - 1) + pictures.Length;
        var scale = Math.Clamp((_pictureStrip.ActualWidth - space) / fullWidth, MinimumHuntingScale, 1);
        foreach (var picture in pictures)
        {
            picture.MaxWidth = PictureMaxWidth * scale;
            picture.MaxHeight = PictureMaxHeight * scale;
        }
    }

    private void SetControlVisibility(Detail detail)
    {
        _time.Visibility = detail == Detail.Travel ? Visibility.Visible : Visibility.Collapsed;
        _landmark.Visibility = detail == Detail.Landmark ? Visibility.Visible : Visibility.Collapsed;
        _crossing.Visibility = detail == Detail.Crossing ? Visibility.Visible : Visibility.Collapsed;
        _weather.Visibility = detail is Detail.Travel or Detail.Landmark or Detail.Crossing or Detail.Hunting
            ? Visibility.Visible : Visibility.Collapsed;
        _ford.Visibility = detail == Detail.Crossing ? Visibility.Visible : Visibility.Collapsed;
    }

    private static IReadOnlyList<DecodedImage> LoadPictures(TrailMapSource source, WorldEntry entry, Detail detail,
        TrailRouteStop? stop, int miles, int weather, bool night, int crossingMode, CancellationToken token)
    {
        var images = new List<DecodedImage>();
        var snow = weather is 5 or 6 or 8;
        if (detail == Detail.Travel && source.FindArtwork(entry, 0x3B2E, "travel_") is { } background &&
            source.FindArtwork(entry, 0x3B2F, "travel_") is { } foreground &&
            source.FindArtwork(entry, 0x3AFE + miles / 10 % 5, "travel_frame_") is { } wagon)
        {
            images.Add(TrailMapArt.ComposeTravel(TrailMapArt.DecodeMap(background, token),
                TrailMapArt.DecodeMap(foreground, token), TrailMapArt.DecodeWagon(wagon, token), miles, night, weather >= 2));
            Add(0x3CF1 + weather, "weather_");
        }
        if (detail is Detail.Travel or Detail.Landmark or Detail.Crossing && stop is not null)
        {
            var variant = snow ? 4 : 0;
            Add(stop.Illustrations[variant + (weather == 0 ? 0 : 1)], "location_");
        }
        if (detail == Detail.Crossing)
        {
            var id = crossingMode switch { 1 => 0x4E2A, 2 => 0x4E2C, _ => 0x4E2F };
            if (source.FindArtwork(entry, id, "river_") is { } river) images.Add(TrailMapArt.DecodeRiverWagon(river, token));
        }
        if (detail == Detail.Hunting)
        {
            foreach (var id in TrailHuntBackdrop.ResourceCandidates(stop, miles, snow))
            {
                if (source.FindArtwork(entry, id, "hunt_bg_") is not { } backdrop) continue;
                images.Add(TrailMapArt.DecodeMap(backdrop, token));
                break;
            }
            foreach (var id in new[] { 0x07D3, 0x07D5, 0x07D0, 0x07D4 })
            {
                if (source.FindArtwork(entry, id, "hunt_target_") is { } hunt) images.Add(TrailMapArt.DecodeHuntTarget(hunt, token));
            }
        }
        return images;

        void Add(int id, string prefix)
        {
            if (source.FindArtwork(entry, id, prefix) is { } node) images.Add(TrailMapArt.DecodeMap(node, token));
        }
    }
}
