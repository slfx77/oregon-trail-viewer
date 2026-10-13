using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class EmbeddedWaveConverterTests : IDisposable
{
    private readonly string _outputRoot;

    public EmbeddedWaveConverterTests()
    {
        _outputRoot = Path.Combine(Path.GetTempPath(), "OtvEmbedWav_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_outputRoot);
    }

    public void Dispose()
    {
        if (Directory.Exists(_outputRoot)) Directory.Delete(_outputRoot, recursive: true);
    }

    [Fact]
    public void Convert_RealEmbeddedWav_WritesValidRiffFile()
    {
        var dll = FindOregon32Dll();
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        // 0x09C4 is the smallest embedded WAV in OREGON32.DLL (~4.6 KB).
        var node = new ScanNode(NodeKind.EmbeddedWav, "Embedded WAV 0x09C4", dll)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0x09C4
        };

        var result = EmbeddedWaveConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);

        Assert.True(result.Success, result.Message);
        Assert.NotNull(result.OutputPath);
        var bytes = File.ReadAllBytes(result.OutputPath!);
        Assert.True(bytes.Length > 44, "WAV file should have at least a header + some data");
        Assert.Equal((byte)'R', bytes[0]);
        Assert.Equal((byte)'I', bytes[1]);
        Assert.Equal((byte)'F', bytes[2]);
        Assert.Equal((byte)'F', bytes[3]);
        Assert.Equal((byte)'W', bytes[8]);
        Assert.Equal((byte)'A', bytes[9]);
        Assert.Equal((byte)'V', bytes[10]);
        Assert.Equal((byte)'E', bytes[11]);
    }

    [Fact]
    public void Convert_WrongKind_Fails()
    {
        var node = new ScanNode(NodeKind.LooseBmp, "bogus", Path.Combine(_outputRoot, "nowhere.bmp"));
        var result = EmbeddedWaveConverter.Convert(node, _outputRoot, TestContext.Current.CancellationToken);
        Assert.False(result.Success);
    }

    private static string? FindOregon32Dll()
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(
                dir.FullName, "Sample", "Oregon Trail CD", "OTWIN32", "OREGON32.DLL");
            if (File.Exists(candidate)) return candidate;
            dir = dir.Parent;
        }

        return null;
    }
}
