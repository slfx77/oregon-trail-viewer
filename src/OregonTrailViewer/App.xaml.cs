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

    /// <summary>A developer request to draw one page into a file outside the desktop, or null for an ordinary start.</summary>
    internal static PagePicture? Picture { get; set; }

    protected override void OnLaunched(LaunchActivatedEventArgs args)
    {
        MainWindow = new MainWindow();
        if (Picture is null)
        {
            MainWindow.Activate();
        }
        else
        {
            Slfx77.Multitool.WinUI.Shell.WindowPicture.ShowOutsideDesktop(MainWindow);
        }
    }

    private static void App_UnhandledException(object sender, UnhandledExceptionEventArgs e)
    {
        System.Diagnostics.Debug.WriteLine($"[CRASH] {e.Exception}");
        e.Handled = false;
    }
}
