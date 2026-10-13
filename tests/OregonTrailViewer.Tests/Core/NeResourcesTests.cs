using System.Text;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class NeResourcesTests
{
    [Fact]
    public void Parse_MinimalNe_EnumeratesExpectedResources()
    {
        var hello = Encoding.ASCII.GetBytes("HELLO");
        var ping = Encoding.ASCII.GetBytes("PING");
        var bytes = NeFixtures.BuildMinimalNe(
            rscAlignShift: 2,
            resources: [
                new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 0x1234, hello),
                new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 0x5678, ping)
            ]);

        using var module = ParseInMemory(bytes);
        var entries = module.EnumerateResources();

        Assert.Equal(2, entries.Count);
        Assert.All(entries, e =>
        {
            Assert.False(e.Type.IsName);
            Assert.False(e.Name.IsName);
            Assert.Equal(NeFixtures.RtRcData, e.Type.Id);
        });
    }

    [Fact]
    public void LoadResource_ReturnsSectorRoundedBytes()
    {
        const byte filler = 0xAB;
        var payload = Enumerable.Range(0, 5).Select(_ => filler).ToArray();
        var bytes = NeFixtures.BuildMinimalNe(
            rscAlignShift: 4, // 16-byte sectors
            resources: [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 0x1000, payload)]);

        using var module = ParseInMemory(bytes);
        var loaded = module.LoadResource(NeFixtures.RtRcData, 0x1000);

        // Sector-aligned length = 16 bytes; first 5 are the payload, rest zeros.
        Assert.Equal(16, loaded.Length);
        Assert.Equal(filler, loaded[0]);
        Assert.Equal(filler, loaded[4]);
        Assert.Equal(0, loaded[5]);
    }

    [Fact]
    public void GetResourceSize_ReturnsSectorLength()
    {
        var payload = new byte[100];
        var bytes = NeFixtures.BuildMinimalNe(
            rscAlignShift: 9, // 512-byte sectors — matches OREGON.EXE
            resources: [new NeFixtures.ResourceSpec(NeFixtures.RtBitmap, 0x0001, payload)]);

        using var module = ParseInMemory(bytes);

        Assert.Equal(512u, module.GetResourceSize(NeFixtures.RtBitmap, 0x0001));
        Assert.Equal(0u, module.GetResourceSize(NeFixtures.RtBitmap, 0xFFFF));
    }

    [Fact]
    public void LoadResourcePreview_CapsAtMaxBytes()
    {
        var payload = Enumerable.Range(0, 200).Select(i => (byte)i).ToArray();
        var bytes = NeFixtures.BuildMinimalNe(
            rscAlignShift: 9,
            resources: [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 0x0042, payload)]);

        using var module = ParseInMemory(bytes);
        var preview = module.LoadResourcePreview(NeFixtures.RtRcData, 0x0042, 16);

        Assert.Equal(16, preview.Length);
        Assert.Equal(0, preview[0]);
        Assert.Equal(15, preview[15]);
    }

    [Fact]
    public void ResourceContainer_DetectFormat_IdentifiesNeFixture()
    {
        var bytes = NeFixtures.BuildMinimalNe(
            rscAlignShift: 2,
            resources: [new NeFixtures.ResourceSpec(NeFixtures.RtRcData, 0x0001, [0x00])]);
        var tempPath = Path.Combine(Path.GetTempPath(), $"OtvNe_{Guid.NewGuid():N}.bin");
        try
        {
            File.WriteAllBytes(tempPath, bytes);
            var format = ResourceContainer.DetectFormat(tempPath, TestContext.Current.CancellationToken);
            Assert.Equal(ContainerFormat.Ne, format);

            using var container = ResourceContainer.Load(tempPath, TestContext.Current.CancellationToken);
            Assert.Equal(ContainerFormat.Ne, container.Format);
            Assert.Single(container.EnumerateResources());
        }
        finally
        {
            if (File.Exists(tempPath)) File.Delete(tempPath);
        }
    }

    [Fact]
    public void Load_NonNeFile_Throws()
    {
        var tempPath = Path.Combine(Path.GetTempPath(), $"OtvNotNe_{Guid.NewGuid():N}.bin");
        try
        {
            File.WriteAllBytes(tempPath, [0x00, 0x01, 0x02, 0x03]);
            Assert.ThrowsAny<Exception>(() => NeResources.Load(tempPath, TestContext.Current.CancellationToken));
        }
        finally
        {
            if (File.Exists(tempPath)) File.Delete(tempPath);
        }
    }

    private static NeResources.NeModule ParseInMemory(byte[] bytes)
    {
        var tempPath = Path.Combine(Path.GetTempPath(), $"OtvNe_{Guid.NewGuid():N}.bin");
        File.WriteAllBytes(tempPath, bytes);
        try
        {
            return NeResources.Load(tempPath);
        }
        finally
        {
            if (File.Exists(tempPath)) File.Delete(tempPath);
        }
    }
}
