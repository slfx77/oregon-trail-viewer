namespace OregonTrailViewer;

public static class Program
{
#if WINDOWS10_0_19041_0_OR_GREATER
    [STAThread]
    public static int Main(string[] args)
    {
        _ = args;
        return GuiEntryPoint.Run();
    }
#else
    public static int Main(string[] args)
    {
        _ = args;
        Console.Error.WriteLine("OregonTrailViewer is a Windows GUI application and cannot run on this platform.");
        return 1;
    }
#endif
}
