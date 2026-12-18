using Slfx77.Multitool.WinUI.Browsing;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Settings;
using Slfx77.Multitool.WinUI.Workflows;
using System.Globalization;
using Windows.Graphics;
using Microsoft.UI.Windowing;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Input;
using UiLocalization = Slfx77.Multitool.WinUI.Localization.Localization;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Data;
using OregonTrailViewer.Core.Localization;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Settings;
using Slfx77.Multitool.WinUI.Controls;

namespace OregonTrailViewer;

public sealed partial class MainWindow : Window, IAsyncDisposable
{
    private Slfx77.Multitool.WinUI.Shell.WindowChrome? _windowChrome;

    /// <summary>The shared navigation owning implemented application destinations.</summary>
    private NavigationView NavView => ApplicationFrame.Navigation;
    /// <summary>The retained root used for theme and lifecycle bindings.</summary>
    private FrameworkElement WindowRoot => ApplicationFrame;
    /// <summary>The shared status display for the application's current operation.</summary>
    private TextBlock GlobalStatusTextBlock => ApplicationFrame.StatusElement;


    private SettingsView? _sharedSettings;
    private readonly ApplicationThumbnailCache _thumbnailCache = new(ViewerPreferences.ApplicationId);
    private readonly DisplayLanguage _displayLanguage = new(AppStrings.Create);
    private readonly CatalogDataView _catalogData;
    private readonly TrailMapsPane _trailMaps;
    private Slfx77.Multitool.WinUI.Workspaces.SourceBar? _sourceBar;
    private string? _platform;
    private ExploreShell? _shell;
    private FrameworkElement? _settingsPage;
    private NavigationViewItem? _settingsItem;
    private Button? _refreshButton;
    private ContentDialog? _keyboardShortcutsDialog;
    private bool _closed;
    private Exception? _dataShutdownFailure;
    private bool _workspaceCleanupPending;
    private readonly Slfx77.Multitool.WinUI.Shell.WindowLifetime _lifetime;
    private readonly WindowWorkflowServices _windowServices;
    public ExploreWorkspace Workspace { get; } = new();
    /// <summary>The display service owned by this window.</summary>
    public DisplayLanguage DisplayLanguage => _displayLanguage;
    /// <summary>The common controller shared by this window's persistent controls.</summary>
    public LocalizationController Localization { get; }
    /// <summary>Creates the shared shell, source workspace and coordinated native-window lifetime.</summary>
    public MainWindow()
    {
        Localization = new LocalizationController(_displayLanguage);
        InitializeComponent();
        ApplicationFrame.BindLocalization(Localization);
        UiLocalization.SetContext(WindowRoot, Localization);
        UiLocalization.Bind(KeyboardShortcutsButton, AutomationProperties.NameProperty, "KeyboardShortcuts.Title");
        UiLocalization.Bind(KeyboardShortcutsButton, ToolTipService.ToolTipProperty, "KeyboardShortcuts.Hint");

        var appWindow = AppWindow;
        appWindow.Resize(new SizeInt32(1280, 820));

        if (appWindow.Presenter is OverlappedPresenter presenter)
        {
            presenter.PreferredMinimumWidth = 800;
            presenter.PreferredMinimumHeight = 520;
        }

        var displayArea = DisplayArea.GetFromWindowId(appWindow.Id, DisplayAreaFallback.Nearest);
        if (displayArea is not null)
        {
            appWindow.Move(new PointInt32(
                (displayArea.WorkArea.Width - appWindow.Size.Width) / 2,
                (displayArea.WorkArea.Height - appWindow.Size.Height) / 2));
        }

        _windowChrome = new Slfx77.Multitool.WinUI.Shell.WindowChrome(this, ApplicationFrame);

        _lifetime = new Slfx77.Multitool.WinUI.Shell.WindowLifetime(
            this, ApplicationFrame, DisposeCoreAsync,
            exception => System.Diagnostics.Trace.TraceError("Window cleanup failed: {0}", exception),
            canCloseAfterShutdown: CanCloseAfterShutdown, retryCleanup: RetryWindowInputCleanupAsync);
        _windowServices = new WindowWorkflowServices(this, Localization, SetStatus, SetLocalizedStatus,
            static (workflow, exception) => System.Diagnostics.Trace.TraceError(
                "Window workflow '{0}' failed: {1}", workflow, exception));
        BatchConverterPageContent.ConfigureWindow(Workspace.Session, _windowServices, () => _closed || _lifetime.IsClosing);
        _catalogData = new CatalogDataView(Workspace.Session, _windowServices, () => _closed || _lifetime.IsClosing);
        _trailMaps = new TrailMapsPane(_windowServices, OnTrailEditionDetected);
        BuildShell();
        var workflowPath = Path.Combine(Path.GetDirectoryName(SettingsLocation.ForApplication(ViewerPreferences.ApplicationId))!, "workflow.json");
        BatchConverterPageContent.ConfigureThumbnailBrowser(Localization,
            new BrowserViewSettings(new WorkflowSettingsStore(workflowPath), "Assets"),
            _thumbnailCache);
        _displayLanguage.Changed += OnDisplayLanguageChanged;
        RefreshLocalization();
        Workspace.Changed += OnSourceChanged;
        WindowRoot.Loaded += OnLoaded;
    }

    /// <summary>Displays an exact caller-provided value that is not a localization key.</summary>
    public void SetStatus(string message) => SetStatus(LocalizedMessage.FromText(message));

    /// <summary>Retains a display message so a language change can update an existing status.</summary>
    internal void SetStatus(LocalizedMessage message)
    {
        Localization.Bind(GlobalStatusTextBlock, TextBlock.TextProperty, message.Render);
    }

    /// <summary>Displays a resource-keyed status with stable source values supplied as arguments.</summary>
    private void SetLocalizedStatus(string key, params object?[] arguments) =>
        SetStatus(LocalizedMessage.FromKey(key, arguments));

    /// <summary>Mounts persistent Explore views in left navigation with one source toolbar.</summary>
    private void BuildShell()
    {
        Title = _displayLanguage.GetString("Application.Title");
        ApplicationFrame.Title = Title;
        ShellHost.Children.Remove(BatchConverterPageContent);
        var workspace = new Grid();
        workspace.Children.Add(_catalogData.View);
        workspace.Children.Add(BatchConverterPageContent);
        workspace.Children.Add(_trailMaps.View);
        var shell = new ExploreShell { WorkspaceContent = workspace };
        _shell = shell;
        shell.RegisterPane(new ExplorePaneRegistration("Catalog", () => _catalogData.View,
            _catalogData.SetPresentationActive));
        shell.RegisterPane(new ExplorePaneRegistration("Converter", () => BatchConverterPageContent));
        shell.RegisterPane(new ExplorePaneRegistration("TrailMaps", () => _trailMaps.View, _trailMaps.SetPresentationActive));
        shell.RegisterRoute(new ExploreRouteRegistration("catalog", "data", new ExplorePresentation("Catalog"),
            IsDefault: true));
        shell.RegisterRoute(new ExploreRouteRegistration("converter", "assets", new ExplorePresentation("Converter"),
            IsDefault: true));
        shell.RegisterRoute(new ExploreRouteRegistration("trail", "maps", new ExplorePresentation("TrailMaps"),
            IsDefault: true));
        _sourceBar = new Slfx77.Multitool.WinUI.Workspaces.SourceBar(Localization, "Source.Empty");
        _sourceBar.AddCommand("Source.OpenFile", "Explore.OpenFile", OpenFile_Click);
        _sourceBar.AddCommand("Source.OpenFolder", "Explore.OpenFolder", OpenFolder_Click);
        _refreshButton = _sourceBar.AddCommand("Source.Refresh", "Explore.Refresh", Refresh_Click, "\uE72C");
        _refreshButton.IsEnabled = false;
        shell.SourceHeader = _sourceBar;
        ShellHost.Children.Add(shell);
        ApplicationFrame.MountExploreNavigation(shell);
        _settingsItem = ApplicationFrame.SettingsNavigationItem;
        _settingsPage = BuildSettingsPage();
        _settingsPage.Visibility = Visibility.Collapsed;
        ShellHost.Children.Add(_settingsPage);
        NavView.SelectionChanged += OnNavigationChanged;
        NavView.SelectedItem = shell.SelectedNavigationItem;
    }

    /// <summary>Shows the selected persistent view without recreating previews or changing the source.</summary>
    private async void OnNavigationChanged(NavigationView sender, NavigationViewSelectionChangedEventArgs args)
    {
        if (_shell is null || _settingsPage is null) return;
        if (_shell.TrySelectNavigationItem(args.SelectedItem))
        {
            _shell.Visibility = Visibility.Visible;
            _settingsPage.Visibility = Visibility.Collapsed;
            _shell.SetHostActive(true);
        }
        else if (ReferenceEquals(args.SelectedItem, _settingsItem))
        {
            _shell.SetHostActive(false);
            _shell.Visibility = Visibility.Collapsed;
            _settingsPage.Visibility = Visibility.Visible;
        }
        if (ReferenceEquals(args.SelectedItem, _settingsItem) && _sharedSettings is not null && !_closed && !_lifetime.IsClosing)
        {
            try { await _sharedSettings.RefreshAsync(); }
            catch (Exception ex) { if (!_closed && !_lifetime.IsClosing) SetLocalizedStatus("Settings.Error", ex.Message); }
        }
    }

    /// <summary>Loads persisted preferences and applies the display language to the mounted controls.</summary>
    private async void OnLoaded(object sender, RoutedEventArgs args)
    {
        WindowRoot.Loaded -= OnLoaded;
        try
        {
            if (_sharedSettings is not null) await _sharedSettings.InitializeAsync();
            if (_closed) return;
            if (App.StartupSource is { } input) await Workspace.OpenAsync(input);
        }
        catch (Exception ex) { if (!_closed) SetLocalizedStatus("Settings.Error", ex.Message); }
        if (App.Picture is { } picture && !_closed)
        {
            await TakePictureAsync(picture);
        }
    }

    /// <summary>Opens the requested page, lets it fill, writes its picture and closes the window.</summary>
    /// <param name="request">The page, the window size and the file.</param>
    /// <returns>Completion after the picture is written and the window starts closing.</returns>
    private async Task TakePictureAsync(PagePicture request)
    {
        Slfx77.Multitool.WinUI.Shell.WindowPicture.Resize(this, request.Width, request.Height);
        if (string.Equals(request.Page, "settings", StringComparison.OrdinalIgnoreCase))
        {
            NavView.SelectedItem = _settingsItem;
        }
        else if (_shell is not null)
        {
            // "catalog/Records" opens a Data tab once the source has filled it.
            var parts = request.Page.Split('/', 2);
            _shell.SelectRoute(parts[0]);
            NavView.SelectedItem = _shell.SelectedNavigationItem;
            if (parts.Length == 2)
            {
                await Task.Delay(TimeSpan.FromSeconds(2));
                _catalogData.SelectTab(parts[1]);
            }
        }
        await Task.Delay(request.Wait);
        await Slfx77.Multitool.WinUI.Shell.WindowPicture.SaveAsync(ApplicationFrame, request.Path, request.Width);
        Console.WriteLine($"[OregonTrailViewer] Picture of {request.Page}: {request.Path}");
        await _lifetime.CloseAsync();
    }

    private async void OpenFolder_Click(object sender, RoutedEventArgs args)
    {
        if (_closed || _lifetime.IsClosing) return;
        try
        {
            var path = await _windowServices.PickFolderAsync();
            if (path is not null && !_closed && !_lifetime.IsClosing) await Workspace.OpenAsync(path, refresh: true);
        }
        catch (Exception ex) { if (!_closed && !_lifetime.IsClosing) SetLocalizedStatus("Source.Error", ex.Message); }
    }

    private async void OpenFile_Click(object sender, RoutedEventArgs args)
    {
        if (_closed || _lifetime.IsClosing) return;
        try
        {
            var path = await _windowServices.PickFileAsync(["*"]);
            if (path is not null && !_closed && !_lifetime.IsClosing) await Workspace.OpenAsync(path, refresh: true);
        }
        catch (Exception ex) { if (!_closed && !_lifetime.IsClosing) SetLocalizedStatus("Source.Error", ex.Message); }
    }

    private async void Refresh_Click(object sender, RoutedEventArgs args)
    {
        try { if (Workspace.Input is { } path) await Workspace.OpenAsync(path, refresh: true); }
        catch (Exception ex) { if (!_closed) SetLocalizedStatus("Source.Error", ex.Message); }
    }

    private async void OnSourceChanged(object? sender, EventArgs args)
    {
        await using var lease = Workspace.Session.AcquireCurrent();
        if (lease is null) return;
        var snapshot = lease.Snapshot;
        try
        {
            _sourceBar?.SourcePath = Workspace.Input ?? "";
            SetSourceDetection(null);
            if (_refreshButton is not null) _refreshButton.IsEnabled = true;
            var oldData = _catalogData.ClearCatalogAsync();
            var oldMaps = _trailMaps.ClearSourceAsync();
            BatchConverterPageContent.ResetSource(snapshot);
            SetLocalizedStatus("Source.Scanning");
            var scan = ScanCheckSelection.CreateAsync(snapshot, snapshot.CancellationToken);
            await Task.WhenAll(oldData, oldMaps, scan);
            var selection = await scan;
            if (_closed || !Workspace.Session.IsCurrent(snapshot)) return;
            var content = selection.Content;
            _catalogData.SetCatalog(snapshot, content.Catalog);
            BatchConverterPageContent.SetSelection(selection);
            SetLocalizedStatus("Source.Loaded", content.Catalog.Count);
            await _trailMaps.SetSourceAsync(snapshot, content.Catalog);
        }
        catch (OperationCanceledException) when (snapshot.CancellationToken.IsCancellationRequested) { return; }
        catch (Exception ex) { if (!_closed && Workspace.Session.IsCurrent(snapshot)) SetLocalizedStatus("Source.Error", ex.Message); }
    }

    private void OnTrailEditionDetected(BrowserSnapshot snapshot, string? platform)
    {
        if (!_closed && Workspace.Session.IsCurrent(snapshot)) SetSourceDetection(platform);
    }

    private void SetSourceDetection(string? platform)
    {
        _platform = platform;
        _sourceBar?.SetDetection(platform is null ? null : _displayLanguage.GetString("Maps.GameTitle"), platform);
    }

    /// <summary>Drains retained owners through the shared window lifetime before native destruction.</summary>
    public ValueTask DisposeAsync() => _lifetime.DisposeAsync();
    /// <summary>Drains page operations before its source, then attempts settings and presentation owner cleanup.</summary>
    private async Task DisposeCoreAsync()
    {
        _closed = true;
        _keyboardShortcutsDialog?.Hide();
        Workspace.Changed -= OnSourceChanged;
        _displayLanguage.Changed -= OnDisplayLanguageChanged;
        List<Exception> failures = [];
        try { await _trailMaps.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        try { await _catalogData.DisposeAsync(); }
        catch (Exception exception)
        {
            _dataShutdownFailure = exception;
            failures.Add(exception);
        }
        try { await BatchConverterPageContent.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        _workspaceCleanupPending = true;
        try
        {
            await Workspace.DisposeAsync();
            _workspaceCleanupPending = false;
        }
        catch (Exception exception) { failures.Add(exception); }
        try { if (_sharedSettings is not null) await _sharedSettings.DisposeAsync(); }
        catch (Exception exception) { failures.Add(exception); }
        try { _windowChrome?.Dispose(); }
        catch (Exception exception) { failures.Add(exception); }
        try { Localization.Dispose(); }
        catch (Exception exception) { failures.Add(exception); }
        if (failures.Count > 0) throw new AggregateException("Window owner cleanup failed.", failures);
    }
    /// <summary>Retains the mounted native window while page inputs, source cleanup or unmapped Data owners remain unresolved.</summary>
    /// <returns>True only after the known input-owner groups have retired successfully.</returns>
    private bool CanCloseAfterShutdown() =>
        !BatchConverterPageContent.HasPendingShutdownCleanup && !_workspaceCleanupPending &&
        !_catalogData.HasPendingCleanup;

    /// <summary>Retries unfinished input owners in source-last order without rerunning initial window or page teardown.</summary>
    /// <returns>Completion after every cleanup group is attempted; historical first-dispose faults remain unchanged.</returns>
    private async Task RetryWindowInputCleanupAsync()
    {
        List<Exception> failures = [];
        try
        {
            await _catalogData.RetryInputCleanupAsync();
        }
        catch (Exception failure)
        {
            failures.Add(failure);
        }
        try
        {
            await BatchConverterPageContent.RetryShutdownInputCleanupAsync();
        }
        catch (Exception failure)
        {
            failures.Add(failure);
        }
        try
        {
            // ExploreWorkspace caches its disposed state; BrowserSession retains and retries failed source roots.
            await Workspace.Session.DisposeAsync();
            _workspaceCleanupPending = false;
        }
        catch (Exception failure)
        {
            _workspaceCleanupPending = true;
            failures.Add(failure);
        }
        if (_catalogData.HasUnmappedShutdownFailure && _dataShutdownFailure is { } dataFailure)
        {
            // Input-only retries cannot clear unrelated initial Data teardown failures; preserve their historical report.
            failures.Add(dataFailure);
        }
        if (failures.Count > 0)
        {
            throw new AggregateException("Window input cleanup remains pending.", failures);
        }
    }

    /// <summary>Mounts the same settings control used by all Multitool windows.</summary>
    /// <returns>The retained common settings view.</returns>
    private SettingsView BuildSettingsPage()
        => _sharedSettings = new SettingsView(Localization, ViewerPreferences.ApplicationId, WindowRoot)
            .UseExploreLayout()
            .AddRestoreDefaults()
            .AddAppearance()
            .AddLanguage()
            .AddThumbnailCache(_thumbnailCache);

    private async void KeyboardHelp_Click(object sender, RoutedEventArgs args) =>
        await ShowKeyboardShortcutsAsync();

    private async void KeyboardHelp_Invoked(KeyboardAccelerator sender, KeyboardAcceleratorInvokedEventArgs args)
    {
        args.Handled = true;
        await ShowKeyboardShortcutsAsync();
    }

    private async Task ShowKeyboardShortcutsAsync()
    {
        if (_closed || _keyboardShortcutsDialog is not null || WindowRoot.XamlRoot is not { } root)
        {
            return;
        }

        var dialog = KeyboardShortcutsDialog.Create(root, _displayLanguage);
        _keyboardShortcutsDialog = dialog;
        try
        {
            await dialog.ShowAsync();
        }
        finally
        {
            _keyboardShortcutsDialog = null;
        }
    }

    /// <summary>Refreshes existing labels when the display-language controller publishes a new catalog.</summary>
    private void OnDisplayLanguageChanged(object? sender, EventArgs args)
    {
        if (!_closed) RefreshLocalization();
    }

    /// <summary>Updates captions and accessibility text while retaining views, source, selections and preview players.</summary>
    private void RefreshLocalization()
    {
        Title = _displayLanguage.GetString("Application.Title");
        ApplicationFrame.Title = Title;
        var shared = SharedStrings.Create(_displayLanguage.Culture, _displayLanguage.IsPseudoLocalized);
        _shell?.RefreshLocalization(shared);
        ApplicationFrame.ExploreNavigationItem.Content = shared.GetString("Explore.Title");
        _sourceBar?.SourcePath = Workspace.Input ?? "";
        SetSourceDetection(_platform);
        _catalogData.RefreshLocalization(_displayLanguage);
        BatchConverterPageContent.RefreshLocalization(_displayLanguage);
    }

}
