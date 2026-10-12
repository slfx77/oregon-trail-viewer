using OregonTrailViewer.CLI;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Localization;
using Slfx77.Multitool.Core.Settings;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class ViewerPreferencesTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvPreferences-" + Guid.NewGuid().ToString("N"));
    public ViewerPreferencesTests() => Directory.CreateDirectory(_root);
    public void Dispose() => Directory.Delete(_root, true);

    [Fact]
    public async Task GuiAndCliShareValidatedPreferencesWithoutOverwritingOnInvalidInput()
    {
        var token = TestContext.Current.CancellationToken;
        using var store = new PreferencesStore(Path.Combine(_root, "preferences.json"));
        await ViewerPreferences.UpdateAsync(store, "dark", "en-US", token);
        Assert.Equal(new ApplicationPreferences(ThemeMode.Dark, "en-US"), await store.LoadAsync(token));
        await Assert.ThrowsAsync<ArgumentException>(() => ViewerPreferences.UpdateAsync(store, "blue", "system", token));
        await Assert.ThrowsAsync<ArgumentException>(() => ViewerPreferences.UpdateAsync(store, "system", "unknown", token));
        Assert.Equal(new ApplicationPreferences(ThemeMode.Dark, "en-US"), await ViewerPreferences.UpdateAsync(store, null, null, token));
        await ViewerPreferences.UpdateAsync(store, "system", "system", token);
        Assert.Equal(new ApplicationPreferences(), await store.LoadAsync(token));
        Assert.Equal("Oregon Trail Viewer", AppStrings.Create().GetString("Application.Title"));
    }

    [Fact]
    public async Task PreferencesRejectsUnrelatedOperationOptionsBeforeAccessingTheUserStore()
    {
        var output = new StringWriter(); var error = new StringWriter();
        Assert.Equal(2, await ViewerCli.RunAsync(["preferences", "--output", _root], output, error, TestContext.Current.CancellationToken));
        Assert.Equal(2, await ViewerCli.RunAsync(["scan", _root, "--theme", "dark"], output, error, TestContext.Current.CancellationToken));
    }
}
