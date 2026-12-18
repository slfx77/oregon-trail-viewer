using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Operations;

namespace OregonTrailViewer;

public static class Program
{
    private static readonly string[] CleanupFailureKeys =
        [ResourceContainer.InputCleanupFailureDataKey, "SeekableInputSnapshot.InputCleanupFailure",
            AssetExtractionOperation.InputCleanupFailureDataKey];

    /// <summary>Runs the existing native or console entry point with one process-owned cancellation boundary.</summary>
    /// <param name="args">The unchanged GUI or portable command-line arguments.</param>
    /// <returns>The existing exit code, including 1 for unresolved original input or aggregate cleanup failure.</returns>
    /// <exception cref="ArgumentNullException"><paramref name="args"/> is null.</exception>
    [STAThread]
    public static int Main(string[] args)
    {
        ArgumentNullException.ThrowIfNull(args);
#if WINDOWS
        if (args.Length == 0) return GuiEntryPoint.Run();
        if (args[0] == "--gui")
        {
            App.Picture = PagePicture.Parse(args);
            var sources = PagePicture.Sources(args[1..]);
            if (sources.Length > 1 || (sources.Length == 1 && !File.Exists(sources[0]) && !Directory.Exists(sources[0])))
            { Console.Error.WriteLine("--gui accepts one existing source file or folder."); return 2; }
            App.StartupSource = sources.Length == 1 ? sources[0] : null;
            return GuiEntryPoint.Run();
        }
#endif
        using var cancellation = new CancellationTokenSource();
        ConsoleCancelEventHandler handler = (_, e) => { e.Cancel = true; cancellation.Cancel(); };
        Console.CancelKeyPress += handler;
        try { return CLI.ViewerCli.RunAsync(args, Console.Out, Console.Error, cancellation.Token).GetAwaiter().GetResult(); }
        catch (Exception failure) when (failure is AggregateException || ResourceContainer.HasPendingRetirement(failure))
        {
            ReportTerminalFailure(failure);
            return 1;
        }
        finally { Console.CancelKeyPress -= handler; }
    }

    /// <summary>Writes each distinct terminal cause and declared cleanup diagnostic without omitting Exception.Data failures.</summary>
    /// <param name="failure">The original hosted-command failure, unchanged for ownership and cancellation accounting.</param>
    /// <remarks>Only type, message and stack are reported; this does not retry or release any owner.</remarks>
    private static void ReportTerminalFailure(Exception failure)
    {
        List<Exception> failures = [failure];
        var visited = new HashSet<Exception>(ReferenceEqualityComparer.Instance) { failure };
        for (var index = 0; index < failures.Count; index++)
        {
            var current = failures[index];
            Console.Error.WriteLine($"{current.GetType().FullName}: {current.Message}");
            if (current.StackTrace is { } stackTrace)
            {
                Console.Error.WriteLine(stackTrace);
            }
            if (current is AggregateException aggregate)
            {
                foreach (var inner in aggregate.InnerExceptions.Where(visited.Add))
                {
                    failures.Add(inner);
                }
            }
            else if (current.InnerException is { } inner && visited.Add(inner))
            {
                failures.Add(inner);
            }
            foreach (var key in CleanupFailureKeys)
            {
                if (current.Data[key] is Exception cleanup && visited.Add(cleanup))
                {
                    failures.Add(cleanup);
                }
            }
        }
    }

}
