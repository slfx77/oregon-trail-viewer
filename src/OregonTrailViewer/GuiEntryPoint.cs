#if WINDOWS10_0_19041_0_OR_GREATER
using Microsoft.UI.Dispatching;
using Microsoft.UI.Xaml;
using WinRT;

namespace OregonTrailViewer;

internal static class GuiEntryPoint
{
    public static int Run()
    {
        ComWrappersSupport.InitializeComWrappers();
        Application.Start(p =>
        {
            _ = p;
            var context = new DispatcherQueueSynchronizationContext(
                DispatcherQueue.GetForCurrentThread());
            SynchronizationContext.SetSynchronizationContext(context);
            _ = new App();
        });
        return 0;
    }
}
#endif
