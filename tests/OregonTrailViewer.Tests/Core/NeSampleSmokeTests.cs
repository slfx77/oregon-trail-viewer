using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>
///     End-to-end smoke test for the 16-bit NE binaries shipped with the
///     Oregon Trail CD. Validates that the NE parser resolves the resource
///     table and the scanner dispatches all expected node kinds.
/// </summary>
public sealed class NeSampleSmokeTests
{
    [Fact]
    public void ResourceContainer_DetectsNe_ForBothOregonBinaries()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        var dll = Path.Combine(otwin, "OREGONSP.DLL");
        Assert.SkipUnless(File.Exists(exe) && File.Exists(dll), "The required NE corpus fixtures are unavailable.");

        Assert.Equal(ContainerFormat.Ne, ResourceContainer.DetectFormat(exe, TestContext.Current.CancellationToken));
        Assert.Equal(ContainerFormat.Ne, ResourceContainer.DetectFormat(dll, TestContext.Current.CancellationToken));
    }

    [Fact]
    public void NeResources_Load_OregonExe_ExposesKnownResourceTypes()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        using var module = ResourceContainer.Load(exe, TestContext.Current.CancellationToken);
        var entries = module.EnumerateResources();
        var byType = entries
            .Where(e => !e.Type.IsName)
            .GroupBy(e => e.Type.Id)
            .ToDictionary(g => g.Key, g => g.Count());

        // From the recon report.
        Assert.Equal(2, byType[PeResources.RtBitmap]);
        Assert.Equal(46, byType[PeResources.RtString]);
        Assert.Equal(187, byType[PeResources.RtRcData]);
        Assert.Equal(122, byType[PeResources.PositionedBitmapType]);
        Assert.Equal(1, byType[PeResources.PaletteType]);
    }

    [Fact]
    public void Scanner_Scan_OtwinFolder_PopulatesNeContainers()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var containers = scan.Root.Descendants()
            .Where(n => n.Kind == NodeKind.Container)
            .ToDictionary(n => n.DisplayName, StringComparer.OrdinalIgnoreCase);

        Assert.True(containers.ContainsKey("OREGON.EXE"),
            "OREGON.EXE should appear as a scanned NE container");
        Assert.True(containers.ContainsKey("OREGONSP.DLL"),
            "OREGONSP.DLL should appear as a scanned NE container");

        var oregon = containers["OREGON.EXE"];
        Assert.Contains("NE", oregon.Detail);
        Assert.True(oregon.Children.Any(c => c.Kind == NodeKind.BitmapDescriptor),
            "OREGON.EXE should expose 0x07D2 bitmap descriptors");
        Assert.True(oregon.Children.Any(c => c.Kind == NodeKind.EmbeddedWav),
            "OREGON.EXE should expose RIFF/WAVE RCDATA entries");
        Assert.True(oregon.Children.Any(c => c.Kind == NodeKind.StringTable),
            "OREGON.EXE should expose RT_STRING blocks");
    }

    [Fact]
    public void EmbeddedWaveConverter_ExtractsRiffPayload_FromOregonExe()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var wavNode = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.EmbeddedWav
            && string.Equals(Path.GetFileName(n.FilePath), "OREGON.EXE", StringComparison.OrdinalIgnoreCase));
        Assert.NotNull(wavNode);

        var outputRoot = Path.Combine(Path.GetTempPath(), $"OtvNeWav_{Guid.NewGuid():N}");
        Directory.CreateDirectory(outputRoot);
        try
        {
            var result = EmbeddedWaveConverter.Convert(wavNode, outputRoot, TestContext.Current.CancellationToken);
            Assert.True(result.Success, result.Message);
            var bytes = File.ReadAllBytes(result.OutputPath!);
            Assert.True(bytes.Length > 44);
            Assert.Equal((byte)'R', bytes[0]);
            Assert.Equal((byte)'I', bytes[1]);
            Assert.Equal((byte)'F', bytes[2]);
            Assert.Equal((byte)'F', bytes[3]);
            Assert.Equal((byte)'W', bytes[8]);
            Assert.Equal((byte)'A', bytes[9]);
            Assert.Equal((byte)'V', bytes[10]);
            Assert.Equal((byte)'E', bytes[11]);
        }
        finally
        {
            if (Directory.Exists(outputRoot)) Directory.Delete(outputRoot, recursive: true);
        }
    }

    [Fact]
    public void StringTableConverter_ExtractsMonthNames_FromOregonExe()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var firstStringBlock = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.StringTable
            && string.Equals(Path.GetFileName(n.FilePath), "OREGON.EXE", StringComparison.OrdinalIgnoreCase)
            && n.ResourceNameId == 1);
        Assert.NotNull(firstStringBlock);

        Assert.Equal(StringTableLayout.NePascalAscii, firstStringBlock.StringTableLayout);

        var outputRoot = Path.Combine(Path.GetTempPath(), $"OtvNeStr_{Guid.NewGuid():N}");
        Directory.CreateDirectory(outputRoot);
        try
        {
            var result = StringTableConverter.Convert(firstStringBlock, outputRoot, TestContext.Current.CancellationToken);
            Assert.True(result.Success, result.Message);
            var csv = File.ReadAllText(result.OutputPath!);
            // The first RT_STRING block in OREGON.EXE starts with month names.
            Assert.Contains("January", csv, StringComparison.Ordinal);
            Assert.Contains("February", csv, StringComparison.Ordinal);
        }
        finally
        {
            if (Directory.Exists(outputRoot)) Directory.Delete(outputRoot, recursive: true);
        }
    }

    [Fact]
    public void IconConverter_ExtractsPng_FromOregonExe()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var exe = Path.Combine(otwin, "OREGON.EXE");
        Assert.SkipUnless(File.Exists(exe), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var iconNode = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.Icon
            && string.Equals(Path.GetFileName(n.FilePath), "OREGON.EXE", StringComparison.OrdinalIgnoreCase));
        Assert.NotNull(iconNode);

        var outputRoot = Path.Combine(Path.GetTempPath(), $"OtvNeIcon_{Guid.NewGuid():N}");
        Directory.CreateDirectory(outputRoot);
        try
        {
            var result = IconConverter.Convert(iconNode, outputRoot, TestContext.Current.CancellationToken);
            Assert.True(result.Success, result.Message);
            Assert.True(new FileInfo(result.OutputPath!).Length > 0);
        }
        finally
        {
            if (Directory.Exists(outputRoot)) Directory.Delete(outputRoot, recursive: true);
        }
    }

    [Fact]
    public void CursorConverter_ExtractsPng_FromOregonspDll()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var dll = Path.Combine(otwin, "OREGONSP.DLL");
        Assert.SkipUnless(File.Exists(dll), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var cursorNode = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.Cursor
            && string.Equals(Path.GetFileName(n.FilePath), "OREGONSP.DLL", StringComparison.OrdinalIgnoreCase));
        Assert.NotNull(cursorNode);

        var outputRoot = Path.Combine(Path.GetTempPath(), $"OtvNeCursor_{Guid.NewGuid():N}");
        Directory.CreateDirectory(outputRoot);
        try
        {
            var result = CursorConverter.Convert(cursorNode, outputRoot, TestContext.Current.CancellationToken);
            Assert.True(result.Success, result.Message);
            Assert.True(new FileInfo(result.OutputPath!).Length > 0);
        }
        finally
        {
            if (Directory.Exists(outputRoot)) Directory.Delete(outputRoot, recursive: true);
        }
    }

    [Fact]
    public void Scanner_OregonspHuntTarget0x07D4_HasExplicitNeRegistryDimensions()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var dll = Path.Combine(otwin, "OREGONSP.DLL");
        Assert.SkipUnless(File.Exists(dll), "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var node = scan.Root.Descendants().FirstOrDefault(n =>
            n.Kind == NodeKind.RawBitmap
            && string.Equals(Path.GetFileName(n.FilePath), "OREGONSP.DLL", StringComparison.OrdinalIgnoreCase)
            && n.ResourceNameId == 0x07D4);

        // The NE registry carries explicit (504x47) dimensions for hunt
        // target 4 primary, derived from the 16-bit Ghidra pipeline. Without
        // this the scanner would compute the wrong stride from the sector-
        // padded RT_RCDATA size and render a diagonally-sheared image.
        Assert.NotNull(node);
        Assert.Equal(47, node!.BitmapHeight);
        Assert.Equal(504, node.BitmapWidth);
    }

    [Fact]
    public void Scanner_NeRegistry_SurfacesAllExpectedCategories()
    {
        var otwin = FindOtwinFolder();
        Assert.SkipUnless(otwin is not null, "The required game corpus fixture is unavailable.");

        var scan = GameFolderScanner.Scan(otwin, TestContext.Current.CancellationToken);
        var rawBitmaps = scan.Root.Descendants()
            .Where(n => n.Kind == NodeKind.RawBitmap)
            .ToLookup(n => Path.GetFileName(n.FilePath), StringComparer.OrdinalIgnoreCase);

        // OREGONSP.DLL holds the bulk of the paletted asset bitmaps.
        var dllNodes = rawBitmaps["OREGONSP.DLL"].ToList();
        Assert.True(dllNodes.Count >= 220,
            $"Expected OREGONSP.DLL to expose 220+ raw bitmaps, got {dllNodes.Count}.");
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x07D4); // hunt target
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x4B00); // hunt background
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x3CD2); // event image
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x3C28); // location background
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x4A56); // shop backdrop
        Assert.Contains(dllNodes, n => n.ResourceNameId == 0x0BB8); // rafting

        // OREGON.EXE owns the trail-map / overland-travel / pointer assets.
        var exeNodes = rawBitmaps["OREGON.EXE"].ToList();
        Assert.True(exeNodes.Count >= 25,
            $"Expected OREGON.EXE to expose 25+ raw bitmaps, got {exeNodes.Count}.");
        Assert.Contains(exeNodes, n => n.ResourceNameId == 0x3B60); // trail map
        Assert.Contains(exeNodes, n => n.ResourceNameId == 0x3CF1); // pointer frame 0
        Assert.Contains(exeNodes, n => n.ResourceNameId == 0x3AFE); // overland travel frame 0
        Assert.Contains(exeNodes, n => n.ResourceNameId == 0x4E36); // river crossing backdrop
        Assert.Contains(exeNodes, n => n.ResourceNameId == 0x4E2F); // river ford wagon

        // RcDataText entries should also surface (developer credits in the
        // EXE, trail-guide prose in the DLL).
        var rcText = scan.Root.Descendants()
            .Where(n => n.Kind == NodeKind.RcDataText)
            .ToLookup(n => Path.GetFileName(n.FilePath), StringComparer.OrdinalIgnoreCase);
        Assert.Contains(rcText["OREGONSP.DLL"], n => n.ResourceNameId == 0x5654);
        Assert.Contains(rcText["OREGON.EXE"], n => n.ResourceNameId == 0x5DC0);
        Assert.Contains(rcText["OREGON.EXE"], n => n.ResourceNameId == 0x7D01);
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
