using Microsoft.UI.Xaml;
using UnhandledExceptionEventArgs = Microsoft.UI.Xaml.UnhandledExceptionEventArgs;

namespace OregonTrailViewer;

public partial class App : Application
{
    public App()
    {
        UnhandledException += App_UnhandledException;
        InitializeComponent();
    }

    public new static App Current => (App)Application.Current;

    public Window? MainWindow { get; private set; }
    public static string? StartupSource { get; set; }

    protected override void OnLaunched(LaunchActivatedEventArgs args)
    {
        MainWindow = new MainWindow();
        MainWindow.Activate();
    }

    private static void App_UnhandledException(object sender, UnhandledExceptionEventArgs e)
    {
        System.Diagnostics.Debug.WriteLine($"[CRASH] {e.Exception}");
        e.Handled = false;
    }
}
