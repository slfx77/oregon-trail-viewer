namespace OregonTrailViewer;

public static class Program
{
    [STAThread]
    public static int Main(string[] args)
    {
#if WINDOWS
        if (args.Length == 0) return GuiEntryPoint.Run();
        if (args[0] == "--gui")
        {
            if (args.Length > 2 || (args.Length == 2 && !File.Exists(args[1]) && !Directory.Exists(args[1])))
            { Console.Error.WriteLine("--gui accepts one existing source file or folder."); return 2; }
            App.StartupSource = args.Length == 2 ? args[1] : null;
            return GuiEntryPoint.Run();
        }
#endif
        using var cancellation = new CancellationTokenSource();
        ConsoleCancelEventHandler handler = (_, e) => { e.Cancel = true; cancellation.Cancel(); };
        Console.CancelKeyPress += handler;
        try { return CLI.ViewerCli.RunAsync(args, Console.Out, Console.Error, cancellation.Token).GetAwaiter().GetResult(); }
        finally { Console.CancelKeyPress -= handler; }
    }
}
