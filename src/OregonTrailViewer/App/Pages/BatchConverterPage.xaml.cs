using System.Globalization;
using Windows.Media.Core;
using Windows.Media.Playback;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Controls.Primitives;
using Microsoft.UI.Xaml.Media.Imaging;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage : UserControl, IDisposable
{
    private const int TimerIntervalMs = 200;
    private readonly McidiPlayer _midiPlayer = new();
    private MediaPlayer? _mediaPlayer;
    private int _midiLengthMs;
    private DispatcherTimer? _positionTimer;
    private PreviewMode _previewMode = PreviewMode.None;

    private ScanResult? _scan;
    private SortColumn _sortColumn = SortColumn.Name;
    private bool _sortDescending;
    private bool _updatingSlider;

    public BatchConverterPage()
    {
        InitializeComponent();
        UpdateSelectionText();
        Unloaded += OnUnloaded;
    }

    public void Dispose()
    {
        StopPositionTimer();
        TeardownMediaPlayer();
        _midiPlayer.Dispose();
    }

    private void OnUnloaded(object sender, RoutedEventArgs e)
    {
        Dispose();
    }

    private async void OpenGameFolder_Click(object sender, RoutedEventArgs e)
    {
        var path = await FolderPickerHelper.PickFolderAsync();
        if (string.IsNullOrEmpty(path)) return;

        try
        {
            MainWindow.Instance?.SetStatus($"Scanning {path}...");
            _scan = await Task.Run(() => GameFolderScanner.Scan(path));
            GameFolderPathText.Text = path;

            var convertibleCount = CountConvertible(_scan.Root);
            SummaryText.Text = $"{convertibleCount} convertible items";
            MainWindow.Instance?.SetStatus($"Scanned {path} — {convertibleCount} convertible items");

            PopulateTree();
            ApplyTypeFilters();
            UpdateSelectionText();
            ClearPreview();
        }
        catch (Exception ex)
        {
            _scan = null;
            GameFolderPathText.Text = path;
            SummaryText.Text = "Scan failed";
            MainWindow.Instance?.SetStatus($"Error: {ex.Message}");
        }
    }

    private void PopulateTree()
    {
        FilesTree.RootNodes.Clear();
        if (_scan is null) return;

        var comparer = GetNodeComparer();
        foreach (var child in _scan.Root.Children.OrderBy(c => c, comparer))
        {
            FilesTree.RootNodes.Add(BuildTreeNode(child, comparer));
        }
    }

    private static TreeViewNode BuildTreeNode(ScanNode node, IComparer<ScanNode> comparer)
    {
        var tvn = new TreeViewNode
        {
            Content = node,
            IsExpanded = node.Kind is NodeKind.Folder or NodeKind.Container
        };
        foreach (var child in node.Children.OrderBy(c => c, comparer))
        {
            tvn.Children.Add(BuildTreeNode(child, comparer));
        }

        return tvn;
    }

    private void TypeFilter_Click(object sender, RoutedEventArgs e)
    {
        if (sender is ToggleButton toggle && toggle.Tag is string tagString
                                          && Enum.TryParse<NodeKind>(tagString, out var kind))
        {
            var selected = toggle.IsChecked == true;
            foreach (var node in AllNodes())
            {
                if (node.Kind == kind)
                {
                    node.IsChecked = selected;
                    node.RecomputeAncestorCheckStates();
                }
            }

            UpdateSelectionText();
        }
    }

    private void SelectAll_Click(object sender, RoutedEventArgs e)
    {
        if (_scan is null) return;
        foreach (var node in AllNodes())
        {
            if (node.IsConvertible && NodePassesFilters(node))
            {
                node.IsChecked = true;
            }
        }

        RecomputeAllContainerStates();
        UpdateSelectionText();
    }

    private void DeselectAll_Click(object sender, RoutedEventArgs e)
    {
        if (_scan is null) return;
        foreach (var node in AllNodes())
        {
            node.IsChecked = false;
        }

        UpdateSelectionText();
    }

    private void NodeCheckBox_Click(object sender, RoutedEventArgs e)
    {
        if (sender is not CheckBox cb) return;
        if (cb.DataContext is not TreeViewNode tvn) return;
        if (tvn.Content is not ScanNode node) return;

        if (node.Children.Count > 0)
        {
            var target = cb.IsChecked == true;
            node.SetCheckedRecursive(target);
        }

        node.RecomputeAncestorCheckStates();
        UpdateSelectionText();
    }

    private async void FilesTree_SelectionChanged(
        TreeView sender,
        TreeViewSelectionChangedEventArgs args)
    {
        if (args.AddedItems.Count == 0) return;
        if (args.AddedItems[0] is not TreeViewNode tvn) return;
        if (tvn.Content is not ScanNode node) return;
        await UpdatePreviewAsync(node);
    }

    private async Task UpdatePreviewAsync(ScanNode node)
    {
        PreviewTitleText.Text = node.DisplayName;
        PreviewDetailText.Text = node.Detail;
        TeardownMediaPlayer();
        _midiPlayer.Stop();
        StopPositionTimer();
        ResetTransportUi();

        try
        {
            switch (node.Kind)
            {
                case NodeKind.LooseBmp:
                    ShowImagePreview();
                    PreviewImage.Source = new BitmapImage(new Uri(node.FilePath));
                    break;

                case NodeKind.BitmapDescriptor:
                    await ShowImagePreviewAsync(node, BitmapResourceConverter.RenderToPngStream);
                    break;

                case NodeKind.RawBitmap:
                    await ShowImagePreviewAsync(node, RawBitmapConverter.RenderToPngStream);
                    break;

                case NodeKind.Cursor:
                    await ShowImagePreviewAsync(node, CursorConverter.RenderToPngStream);
                    break;

                case NodeKind.Icon:
                    await ShowImagePreviewAsync(node, IconConverter.RenderToPngStream);
                    break;

                case NodeKind.StandardBitmap:
                    await ShowImagePreviewAsync(node, StandardBitmapConverter.RenderToPngStream);
                    break;

                case NodeKind.LooseWav:
                    ShowAudioPreview(node, PreviewMode.Wav);
                    SetupMediaPlayer(node.FilePath);
                    break;

                case NodeKind.EmbeddedWav:
                    await ShowEmbeddedWavPreviewAsync(node);
                    break;

                case NodeKind.LooseMid:
                    ShowAudioPreview(node, PreviewMode.Midi);
                    break;

                case NodeKind.StringTable:
                    ShowStringsPreview(node);
                    break;

                case NodeKind.RcDataText:
                    ShowRcDataTextPreview(node);
                    break;

                default:
                    ClearPreview();
                    break;
            }
        }
        catch (Exception ex)
        {
            ClearPreview();
            PreviewDetailText.Text = $"Preview failed: {ex.Message}";
        }
    }

    private async Task ShowImagePreviewAsync(ScanNode node, Action<ScanNode, Stream> render)
    {
        var pngBytes = await Task.Run(() =>
        {
            using var ms = new MemoryStream();
            render(node, ms);
            return ms.ToArray();
        });

        using var raStream = new Windows.Storage.Streams.InMemoryRandomAccessStream();
        var writer = new Windows.Storage.Streams.DataWriter(raStream);
        writer.WriteBytes(pngBytes);
        await writer.StoreAsync();
        await writer.FlushAsync();
        writer.DetachStream();
        raStream.Seek(0);

        var bitmap = new BitmapImage();
        await bitmap.SetSourceAsync(raStream);

        ShowImagePreview();
        PreviewImage.Source = bitmap;
    }

    private void ShowStringsPreview(ScanNode node)
    {
        if (node.ResourceNameId is not int blockId)
        {
            ClearPreview();
            PreviewDetailText.Text = "String table preview unavailable";
            return;
        }

        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreviewScroll.Visibility = Visibility.Collapsed;
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        TextPreviewScroll.Visibility = Visibility.Collapsed;
        StringsPreviewList.Visibility = Visibility.Visible;
        _previewMode = PreviewMode.Strings;

        try
        {
            using var module = ResourceContainer.Load(node.FilePath);
            var bytes = module.LoadResource(PeResources.RtString, (ushort)blockId);
            var layout = node.StringTableLayout ?? StringTableLayout.Utf16Block16;
            var strings = StringTableConverter.ParseStringBlock(bytes, blockId, layout);
            var rows = strings.Select(s => new StringPreviewRow(s.Id, s.Value)).ToList();
            StringsPreviewList.ItemsSource = rows;
            PreviewDetailText.Text = rows.Count == 0
                ? "(block is empty)"
                : $"{rows.Count} strings in block {blockId}";
        }
        catch (Exception ex)
        {
            StringsPreviewList.ItemsSource = Array.Empty<StringPreviewRow>();
            PreviewDetailText.Text = $"Failed to read strings: {ex.Message}";
        }
    }

    private void ShowRcDataTextPreview(ScanNode node)
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreviewScroll.Visibility = Visibility.Collapsed;
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        StringsPreviewList.Visibility = Visibility.Collapsed;
        TextPreviewScroll.Visibility = Visibility.Visible;
        _previewMode = PreviewMode.Strings;

        try
        {
            TextPreviewBlock.Text = RcDataTextConverter.LoadText(node);
            PreviewDetailText.Text = string.IsNullOrEmpty(node.Detail)
                ? node.DisplayName
                : $"{node.DisplayName}  ·  {node.Detail}";
        }
        catch (Exception ex)
        {
            TextPreviewBlock.Text = string.Empty;
            PreviewDetailText.Text = $"Failed to read text: {ex.Message}";
        }
    }

    private void ShowAudioPreview(ScanNode node, PreviewMode mode)
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreviewScroll.Visibility = Visibility.Collapsed;
        StringsPreviewList.Visibility = Visibility.Collapsed;
        TextPreviewScroll.Visibility = Visibility.Collapsed;
        AudioPreviewPanel.Visibility = Visibility.Visible;
        AudioTransportPanel.Visibility = Visibility.Visible;
        AudioPreviewInfoText.Text = string.IsNullOrEmpty(node.Detail)
            ? node.DisplayName
            : $"{node.DisplayName}  ·  {node.Detail}";
        _previewMode = mode;
        PlayPauseButton.IsEnabled = true;
        StopButton.IsEnabled = false;
        PlaybackSlider.Value = 0;
        CurrentTimeText.Text = "0:00";
        TotalTimeText.Text = "0:00";
        PlayPauseIcon.Glyph = "\uE768";
    }

    private void ShowImagePreview()
    {
        PreviewPlaceholder.Visibility = Visibility.Collapsed;
        ImagePreviewScroll.Visibility = Visibility.Visible;
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        StringsPreviewList.Visibility = Visibility.Collapsed;
        TextPreviewScroll.Visibility = Visibility.Collapsed;
        _previewMode = PreviewMode.Image;
    }

    private void ClearPreview()
    {
        TeardownMediaPlayer();
        _midiPlayer.Stop();
        StopPositionTimer();
        PreviewPlaceholder.Visibility = Visibility.Visible;
        ImagePreviewScroll.Visibility = Visibility.Collapsed;
        PreviewImage.Source = null;
        AudioPreviewPanel.Visibility = Visibility.Collapsed;
        AudioTransportPanel.Visibility = Visibility.Collapsed;
        StringsPreviewList.Visibility = Visibility.Collapsed;
        StringsPreviewList.ItemsSource = null;
        TextPreviewScroll.Visibility = Visibility.Collapsed;
        TextPreviewBlock.Text = string.Empty;
        PreviewTitleText.Text = "Preview";
        PreviewDetailText.Text = string.Empty;
        _previewMode = PreviewMode.None;
        ResetTransportUi();
    }

    private void ResetTransportUi()
    {
        _updatingSlider = true;
        PlaybackSlider.Value = 0;
        _updatingSlider = false;
        CurrentTimeText.Text = "0:00";
        TotalTimeText.Text = "0:00";
        PlayPauseButton.IsEnabled = false;
        StopButton.IsEnabled = false;
        PlayPauseIcon.Glyph = "\uE768";
    }

    private void SetupMediaPlayer(string filePath)
    {
        TeardownMediaPlayer();
        _mediaPlayer = new MediaPlayer { Source = MediaSource.CreateFromUri(new Uri(filePath)) };
        _mediaPlayer.MediaEnded += MediaPlayer_MediaEnded;
        _mediaPlayer.MediaFailed += MediaPlayer_MediaFailed;
    }

    private async Task ShowEmbeddedWavPreviewAsync(ScanNode node)
    {
        var bytes = await Task.Run(() => EmbeddedWaveConverter.LoadBytes(node));

        TeardownMediaPlayer();
        var raStream = new Windows.Storage.Streams.InMemoryRandomAccessStream();
        var writer = new Windows.Storage.Streams.DataWriter(raStream);
        writer.WriteBytes(bytes);
        await writer.StoreAsync();
        await writer.FlushAsync();
        writer.DetachStream();
        raStream.Seek(0);

        ShowAudioPreview(node, PreviewMode.Wav);
        _mediaPlayer = new MediaPlayer { Source = MediaSource.CreateFromStream(raStream, "audio/wav") };
        _mediaPlayer.MediaEnded += MediaPlayer_MediaEnded;
        _mediaPlayer.MediaFailed += MediaPlayer_MediaFailed;
    }

    private void TeardownMediaPlayer()
    {
        if (_mediaPlayer is null) return;
        _mediaPlayer.MediaEnded -= MediaPlayer_MediaEnded;
        _mediaPlayer.MediaFailed -= MediaPlayer_MediaFailed;
        try
        {
            _mediaPlayer.Pause();
        }
        catch (Exception)
        {
            // Pause can throw if the playback session is already torn down
            // (common during navigation / unload); we're about to Dispose
            // the player anyway, so swallow and proceed.
        }

        _mediaPlayer.Source = null;
        _mediaPlayer.Dispose();
        _mediaPlayer = null;
    }

    private void MediaPlayer_MediaEnded(MediaPlayer sender, object args)
    {
        DispatcherQueue.TryEnqueue(() =>
        {
            PlayPauseIcon.Glyph = "\uE768";
            StopButton.IsEnabled = false;
        });
    }

    private void MediaPlayer_MediaFailed(MediaPlayer sender, MediaPlayerFailedEventArgs args)
    {
        DispatcherQueue.TryEnqueue(() =>
        {
            PreviewDetailText.Text = $"Playback error: {args.ErrorMessage}";
            PlayPauseButton.IsEnabled = false;
            StopButton.IsEnabled = false;
        });
    }

    private void StartPositionTimer()
    {
        _positionTimer ??= new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(TimerIntervalMs) };
        _positionTimer.Tick -= PositionTimer_Tick;
        _positionTimer.Tick += PositionTimer_Tick;
        _positionTimer.Start();
    }

    private void StopPositionTimer()
    {
        _positionTimer?.Stop();
    }

    private void PositionTimer_Tick(object? sender, object e)
    {
        switch (_previewMode)
        {
            case PreviewMode.Wav when _mediaPlayer is not null:
                UpdateWavTransport();
                break;
            case PreviewMode.Midi:
                UpdateMidiTransport();
                break;
        }
    }

    private void UpdateWavTransport()
    {
        if (_mediaPlayer is null) return;
        var session = _mediaPlayer.PlaybackSession;
        var durationMs = session.NaturalDuration.TotalMilliseconds;
        var positionMs = session.Position.TotalMilliseconds;

        if (durationMs > 0)
        {
            _updatingSlider = true;
            PlaybackSlider.Value = positionMs / durationMs * 100;
            _updatingSlider = false;
        }

        CurrentTimeText.Text = FormatTime((int)positionMs);
        TotalTimeText.Text = FormatTime((int)durationMs);

        if (session.PlaybackState == MediaPlaybackState.Playing)
        {
            PlayPauseIcon.Glyph = "\uE769";
            StopButton.IsEnabled = true;
        }
        else
        {
            PlayPauseIcon.Glyph = "\uE768";
        }
    }

    private void UpdateMidiTransport()
    {
        var positionMs = _midiPlayer.GetPositionMs();
        var mode = _midiPlayer.GetMode();

        if (_midiLengthMs > 0)
        {
            _updatingSlider = true;
            PlaybackSlider.Value = Math.Clamp(positionMs / (double)_midiLengthMs * 100, 0, 100);
            _updatingSlider = false;
        }

        CurrentTimeText.Text = FormatTime(positionMs);
        TotalTimeText.Text = FormatTime(_midiLengthMs);

        if (mode == "playing")
        {
            PlayPauseIcon.Glyph = "\uE769";
            StopButton.IsEnabled = true;
        }
        else
        {
            PlayPauseIcon.Glyph = "\uE768";
            if (mode == "stopped")
            {
                StopButton.IsEnabled = false;
                StopPositionTimer();
            }
        }
    }

    private void PlayPauseButton_Click(object sender, RoutedEventArgs e)
    {
        switch (_previewMode)
        {
            case PreviewMode.Wav:
                PlayPauseWav();
                break;
            case PreviewMode.Midi:
                PlayPauseMidi();
                break;
        }
    }

    private void PlayPauseWav()
    {
        if (_mediaPlayer is null) return;
        var session = _mediaPlayer.PlaybackSession;
        if (session.PlaybackState == MediaPlaybackState.Playing)
        {
            _mediaPlayer.Pause();
            PlayPauseIcon.Glyph = "\uE768";
        }
        else
        {
            _mediaPlayer.Play();
            PlayPauseIcon.Glyph = "\uE769";
            StopButton.IsEnabled = true;
            StartPositionTimer();
        }
    }

    private void PlayPauseMidi()
    {
        var mode = _midiPlayer.IsOpen ? _midiPlayer.GetMode() : "stopped";
        try
        {
            if (mode == "playing")
            {
                _midiPlayer.Pause();
                PlayPauseIcon.Glyph = "\uE768";
            }
            else if (mode == "paused")
            {
                _midiPlayer.Resume();
                PlayPauseIcon.Glyph = "\uE769";
                StopButton.IsEnabled = true;
                StartPositionTimer();
            }
            else
            {
                var path = GetCurrentMidiPath();
                if (string.IsNullOrEmpty(path)) return;
                _midiPlayer.Play(path);
                _midiLengthMs = Math.Max(0, _midiPlayer.GetLengthMs());
                PlayPauseIcon.Glyph = "\uE769";
                StopButton.IsEnabled = true;
                StartPositionTimer();
            }
        }
        catch (Exception ex)
        {
            PreviewDetailText.Text = $"MIDI playback failed: {ex.Message}";
        }
    }

    private string? GetCurrentMidiPath()
    {
        if (FilesTree.SelectedItem is TreeViewNode tvn && tvn.Content is ScanNode node
                                                       && node.Kind == NodeKind.LooseMid)
        {
            return node.FilePath;
        }

        return null;
    }

    private void StopButton_Click(object sender, RoutedEventArgs e)
    {
        switch (_previewMode)
        {
            case PreviewMode.Wav:
                if (_mediaPlayer is not null)
                {
                    _mediaPlayer.Pause();
                    _mediaPlayer.PlaybackSession.Position = TimeSpan.Zero;
                }

                break;
            case PreviewMode.Midi:
                _midiPlayer.Stop();
                _midiLengthMs = 0;
                break;
        }

        StopPositionTimer();
        _updatingSlider = true;
        PlaybackSlider.Value = 0;
        _updatingSlider = false;
        CurrentTimeText.Text = "0:00";
        PlayPauseIcon.Glyph = "\uE768";
        StopButton.IsEnabled = false;
    }

    private void PlaybackSlider_ValueChanged(object sender, RangeBaseValueChangedEventArgs e)
    {
        if (_updatingSlider) return;
        switch (_previewMode)
        {
            case PreviewMode.Wav:
                if (_mediaPlayer is null) return;
                var duration = _mediaPlayer.PlaybackSession.NaturalDuration;
                if (duration.TotalMilliseconds > 0)
                {
                    _mediaPlayer.PlaybackSession.Position = TimeSpan.FromMilliseconds(
                        e.NewValue / 100.0 * duration.TotalMilliseconds);
                }

                break;
            case PreviewMode.Midi:
                if (_midiLengthMs > 0 && _midiPlayer.IsOpen)
                {
                    var ms = (int)(e.NewValue / 100.0 * _midiLengthMs);
                    _midiPlayer.Seek(ms);
                }

                break;
        }
    }

    private async void BatchConvert_Click(object sender, RoutedEventArgs e)
    {
        if (_scan is null) return;

        var selected = AllNodes().Where(n => n.IsChecked == true && n.IsConvertible).ToList();
        if (selected.Count == 0) return;

        var outputRoot = await FolderPickerHelper.PickFolderAsync();
        if (string.IsNullOrEmpty(outputRoot)) return;

        var converter = new BatchConverter(outputRoot);
        var progress = new Progress<ConversionProgress>(OnProgress);

        ConversionProgress.Visibility = Visibility.Visible;
        ConversionProgress.Value = 0;
        BatchConvertButton.IsEnabled = false;

        try
        {
            if (selected.Any(n => n.Kind == NodeKind.LooseMid)
                && !SoundFontCache.DefaultInstance.IsPrepared)
            {
                const string prepareMessage = "Preparing soundfont from gm.dls...";
                MainWindow.Instance?.SetStatus(prepareMessage);
                ProgressText.Text = prepareMessage;
                await Task.Run(() => SoundFontCache.DefaultInstance.GetOrCreate());
            }

            var results = await converter.RunAsync(selected, progress);
            var failures = results.Count(r => !r.Success);
            var summary = failures == 0
                ? $"Converted {results.Count} items to {outputRoot}"
                : $"Converted {results.Count - failures} of {results.Count} items ({failures} failed). Output: {outputRoot}";
            MainWindow.Instance?.SetStatus(summary);
            ProgressText.Text = summary;
        }
        catch (Exception ex)
        {
            MainWindow.Instance?.SetStatus($"Batch convert failed: {ex.Message}");
            ProgressText.Text = $"Error: {ex.Message}";
        }
        finally
        {
            ConversionProgress.Visibility = Visibility.Collapsed;
            BatchConvertButton.IsEnabled = true;
            UpdateSelectionText();
        }
    }

    private void OnProgress(ConversionProgress progress)
    {
        var percent = progress.Total == 0 ? 0 : (double)progress.Completed / progress.Total * 100;
        ConversionProgress.Value = percent;
        ProgressText.Text = progress.Current is not null
            ? $"Converting {progress.Completed}/{progress.Total}: {progress.Current.DisplayName}"
            : $"Converted {progress.Completed}/{progress.Total}";
    }

    private void UpdateSelectionText()
    {
        var selected = _scan is null
            ? 0
            : AllNodes().Count(n => n.IsChecked == true && n.IsConvertible);
        SelectionText.Text = selected == 1 ? "1 item selected" : $"{selected} items selected";
        BatchConvertButton.IsEnabled = selected > 0;
    }

    private void ApplyTypeFilters()
    {
        if (_scan is null) return;
        foreach (var node in AllNodes())
        {
            if (node.IsConvertible)
            {
                node.IsChecked = NodePassesFilters(node);
            }
        }

        RecomputeAllContainerStates();
    }

    private void RecomputeAllContainerStates()
    {
        if (_scan is null) return;
        var leaves = AllNodes().Where(n => n.Children.Count == 0).ToList();
        foreach (var leaf in leaves)
        {
            leaf.RecomputeAncestorCheckStates();
        }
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
        foreach (var node in _scan.Root.Descendants())
        {
            yield return node;
        }
    }

    private static int CountConvertible(ScanNode root) =>
        root.Descendants().Count(n => n.IsConvertible);

    private static string FormatTime(int ms)
    {
        var ts = TimeSpan.FromMilliseconds(Math.Max(0, ms));
        return ts.TotalHours >= 1
            ? ts.ToString(@"h\:mm\:ss", CultureInfo.InvariantCulture)
            : ts.ToString(@"m\:ss", CultureInfo.InvariantCulture);
    }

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

        ApplyTreeSort();
        UpdateSortIndicators();
    }

    private void ApplyTreeSort()
    {
        if (_scan is null) return;
        var selected = FilesTree.SelectedNode;
        var comparer = GetNodeComparer();

        var roots = FilesTree.RootNodes.ToList();
        SortTreeViewNodeList(roots, comparer);
        FilesTree.RootNodes.Clear();
        foreach (var root in roots)
        {
            FilesTree.RootNodes.Add(root);
            SortTreeViewNodeChildren(root, comparer);
        }

        if (selected is not null)
        {
            FilesTree.SelectedNode = selected;
        }
    }

    private static void SortTreeViewNodeList(List<TreeViewNode> items, IComparer<ScanNode> comparer)
    {
        items.Sort((a, b) =>
        {
            if (a.Content is ScanNode sa && b.Content is ScanNode sb) return comparer.Compare(sa, sb);
            return 0;
        });
    }

    private static void SortTreeViewNodeChildren(TreeViewNode node, IComparer<ScanNode> comparer)
    {
        if (node.Children.Count == 0) return;
        var items = node.Children.ToList();
        SortTreeViewNodeList(items, comparer);
        node.Children.Clear();
        foreach (var item in items)
        {
            node.Children.Add(item);
            SortTreeViewNodeChildren(item, comparer);
        }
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

    private enum PreviewMode
    {
        None,
        Image,
        Wav,
        Midi,
        Strings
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

public sealed record StringPreviewRow(int Id, string Value);