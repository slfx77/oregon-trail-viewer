using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class RcDataTextConverterTests : IDisposable
{
    private readonly string _outputRoot;

    public RcDataTextConverterTests()
    {
        _outputRoot = Path.Combine(Path.GetTempPath(), "OtvRcText_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_outputRoot);
    }

    public void Dispose()
    {
        if (Directory.Exists(_outputRoot)) Directory.Delete(_outputRoot, recursive: true);
    }

    [Fact]
    public void Convert_TrailGuideEntry_WritesAsciiText()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var dll = Path.Combine(otwin, "OREGONSP.DLL");
        Assert.SkipUnless(File.Exists(dll), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        // 0x5654 is the very first trail-guide entry (Alcove Spring blurb).
        var node = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.RcDataText
            && string.Equals(Path.GetFileName(n.FilePath), "OREGONSP.DLL", StringComparison.OrdinalIgnoreCase)
            && n.ResourceNameId == 0x5654);
        Assert.NotNull(node);

        var result = RcDataTextConverter.Convert(node!, _outputRoot, TestContext.Current.CancellationToken);
        Assert.True(result.Success, result.Message);
        var text = File.ReadAllText(result.OutputPath!);
        Assert.Contains("Alcove Spring", text, StringComparison.Ordinal);
        Assert.Contains("Big Blue", text, StringComparison.Ordinal);
    }

    [Fact]
    public void Convert_CreditsPage_IncludesDeveloperName()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        // 0x5DC0 is "Programmed By:" — recognisable, unlikely to drift.
        var node = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.RcDataText
            && string.Equals(Path.GetFileName(n.FilePath), "OREGON.EXE", StringComparison.OrdinalIgnoreCase)
            && n.ResourceNameId == 0x5DC0);
        Assert.NotNull(node);

        var result = RcDataTextConverter.Convert(node!, _outputRoot, TestContext.Current.CancellationToken);
        Assert.True(result.Success, result.Message);
        var text = File.ReadAllText(result.OutputPath!);
        Assert.Contains("Programmed By", text, StringComparison.Ordinal);
        Assert.Contains("Ethy Cannon", text, StringComparison.Ordinal);
    }

    [Fact]
    public void Convert_WrongKind_Fails()
    {
        var node = new ScanNode(NodeKind.LooseBmp, "bogus", Path.Combine(_outputRoot, "x.bmp"));
        var result = RcDataTextConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);
        Assert.False(result.Success);
    }

    private static string? FindOtwinFolder()
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(dir.FullName, "Sample", "Oregon Trail CD", "OTWIN");
            if (Directory.Exists(candidate)) return candidate;
            dir = dir.Parent;
        }

        return null;
    }
}
