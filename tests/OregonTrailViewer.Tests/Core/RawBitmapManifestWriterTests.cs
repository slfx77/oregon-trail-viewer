using System.Globalization;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class RawBitmapManifestWriterTests : IDisposable
{
    private readonly string _outputRoot;

    public RawBitmapManifestWriterTests()
    {
        _outputRoot = Path.Combine(Path.GetTempPath(), "OtvManifest_" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_outputRoot);
    }

    public void Dispose()
    {
        if (Directory.Exists(_outputRoot)) Directory.Delete(_outputRoot, recursive: true);
    }

    [Fact]
    public void Write_PeContainer_ClassifiesShopBackdropsAsRegistered()
    {
        var dll = FindContainer("OTWIN32", "OREGON32.DLL");
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var rows = File.ReadAllLines(path);

        // 0x4A56 (Independence, Missouri shop backdrop) is registered + has slug.
        var row = rows.FirstOrDefault(r => r.StartsWith("0x4A56,", StringComparison.Ordinal));
        Assert.NotNull(row);
        Assert.Contains("shop_independence_missouri", row, StringComparison.Ordinal);
        Assert.Contains(",registered,", row, StringComparison.Ordinal);
    }

    [Fact]
    public void Write_PeContainers_FlagReviewCandidateRegistrations()
    {
        // Review-candidate registrations are spread across OREGON32.DLL and
        // Oregon32.exe; whichever binary actually contains a given id should
        // keep the legacy cut_content status with the registry's slug intact.
        var hits = 0;
        var containers = 0;
        foreach (var binary in new[] { "OREGON32.DLL", "Oregon32.exe" })
        {
            var path = FindContainer("OTWIN32", binary);
            if (path is null) continue;
            containers++;
            var manifest = RawBitmapManifestWriter.Write(path, _outputRoot, null, TestContext.Current.CancellationToken);
            var rows = File.ReadAllLines(manifest);

            foreach (var (id, slug) in new (string Id, string Slug)[]
                {
                    ("0x3B11", "travel_transition_frame"),
                    ("0x3C68", "location_independence_rock_autumn_clear"),
                    ("0x3F37", "guidebook_illustration_02"),
                })
            {
                var row = rows.FirstOrDefault(r => r.StartsWith(id + ",", StringComparison.Ordinal));
                if (row is null) continue;
                Assert.Contains(",cut_content,", row, StringComparison.Ordinal);
                Assert.Contains(slug, row, StringComparison.Ordinal);
                hits++;
            }
        }

        // We need to have found at least one review-candidate row across both
        // binaries — otherwise the classifier isn't doing its job.
        Assert.SkipWhen(containers == 0, "The private Oregon Trail PE corpus is not installed.");
        Assert.True(hits > 0, "no cut_content rows surfaced in either PE binary");
    }

    [Fact]
    public void Write_PeContainer_RecognizesDescriptorReferencedBitmaps()
    {
        var dll = FindContainer("OTWIN32", "OREGON32.DLL");
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var rows = File.ReadAllLines(path);

        // At least one descriptor-referenced bitmap should appear.
        Assert.Contains(rows, r => r.Contains(",descriptor,", StringComparison.Ordinal));
    }

    [Fact]
    public void Write_PeContainer_CountsAreReasonable()
    {
        var dll = FindContainer("OTWIN32", "OREGON32.DLL");
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var rows = File.ReadAllLines(path).Skip(1).ToList();

        var counts = rows
            .Select(r => r.Split(',')[3])
            .GroupBy(s => s)
            .ToDictionary(g => g.Key, g => g.Count(), StringComparer.Ordinal);

        // Sanity: all of our tracked statuses should appear, and registered
        // should dominate (the registry is comprehensive on the PE side).
        Assert.True(counts.GetValueOrDefault("registered") > 100,
            $"expected >100 registered rows, got {counts.GetValueOrDefault("registered")}");
        Assert.True(counts.GetValueOrDefault("descriptor") > 0);
        Assert.True(counts.GetValueOrDefault("cut_content") > 0);
    }

    [Fact]
    public void Write_NeContainer_ProducesManifestWithTextRows()
    {
        var dll = FindContainer("OTWIN", "OREGONSP.DLL");
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var rows = File.ReadAllLines(path);

        // OREGONSP.DLL has the trail-guidebook text payloads detected via
        // the IsLikelyTextResource heuristic.
        Assert.Contains(rows, r => r.Contains(",text,", StringComparison.Ordinal));
    }

    [Theory]
    [InlineData("OTWIN32", "Oregon32.exe")]
    [InlineData("OTWIN", "OREGON.EXE")]
    public void Write_AboutDialogText_PromotedWithSlug(string subdir, string filename)
    {
        // Credits + MECC studio address are referenced by OtAboutDlgProc
        // (third_graphics_decompile.c). The classifier should populate slug
        // + category so the manifest distinguishes them from heuristic-only
        // text rows.
        var path = FindContainer(subdir, filename);
        Assert.SkipUnless(path is not null, "The required game corpus fixture is unavailable.");

        var manifest = RawBitmapManifestWriter.Write(path, _outputRoot, null, TestContext.Current.CancellationToken);
        var rows = File.ReadAllLines(manifest);

        var creditsRow = rows.FirstOrDefault(r => r.StartsWith("0x5DC0,", StringComparison.Ordinal));
        if (creditsRow is not null)
        {
            Assert.Contains("credits_page_00", creditsRow, StringComparison.Ordinal);
            Assert.Contains(",About dialog credits,text,", creditsRow, StringComparison.Ordinal);
        }

        var meccRow = rows.FirstOrDefault(r => r.StartsWith("0x7533,", StringComparison.Ordinal));
        if (meccRow is not null)
        {
            Assert.Contains("mecc_studio_address", meccRow, StringComparison.Ordinal);
            Assert.Contains(",About dialog text,text,", meccRow, StringComparison.Ordinal);
        }
    }

    [Theory]
    [InlineData("OTWIN32", "OREGON32.DLL")]
    [InlineData("OTWIN", "OREGONSP.DLL")]
    public void Write_Resource00C8_ClassifiesWaveAudioSupportFlag(string subdir, string filename)
    {
        var dll = FindContainer(subdir, filename);
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var row = File.ReadLines(path).FirstOrDefault(r => r.StartsWith("0x00C8,", StringComparison.Ordinal));

        Assert.NotNull(row);
        Assert.Contains("wave_audio_support_flag", row, StringComparison.Ordinal);
        Assert.Contains(",Audio control,control,", row, StringComparison.Ordinal);
    }

    [Fact]
    public void Write_HeaderRowMatchesSchema()
    {
        var dll = FindContainer("OTWIN32", "OREGON32.DLL");
        Assert.SkipUnless(dll is not null, "The required game corpus fixture is unavailable.");

        var path = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var header = File.ReadLines(path).First();
        Assert.Equal("resource_id,slug,category,status,dimensions,size_bytes", header,
            StringComparer.Ordinal);
    }

    [Fact]
    public void Write_SameStemPeContainers_UseDistinctManifestPaths()
    {
        var dll = FindContainer("OTWIN32", "OREGON32.DLL");
        var exe = FindContainer("OTWIN32", "Oregon32.exe");
        Assert.SkipUnless(dll is not null && exe is not null, "The required PE corpus fixtures are unavailable.");

        var dllManifest = RawBitmapManifestWriter.Write(dll, _outputRoot, null, TestContext.Current.CancellationToken);
        var exeManifest = RawBitmapManifestWriter.Write(exe, _outputRoot, null, TestContext.Current.CancellationToken);

        Assert.NotEqual(dllManifest, exeManifest, StringComparer.OrdinalIgnoreCase);
        Assert.Equal("manifest_OREGON32.DLL.csv", Path.GetFileName(dllManifest));
        Assert.Equal("manifest_Oregon32.exe.csv", Path.GetFileName(exeManifest));
        Assert.True(File.Exists(dllManifest));
        Assert.True(File.Exists(exeManifest));
    }

    private static string? FindContainer(string subdir, string filename)
    {
        var dir = new DirectoryInfo(AppContext.BaseDirectory);
        while (dir is not null)
        {
            var candidate = Path.Combine(dir.FullName, "Sample", "Oregon Trail CD", subdir, filename);
            if (File.Exists(candidate)) return candidate;
            dir = dir.Parent;
        }

        _ = CultureInfo.InvariantCulture; // keep using directive live for any future formatting
        return null;
    }
}
