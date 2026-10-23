// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using System.Globalization;
using OregonTrailViewer.Core;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;
using AuditProgram = OregonTrailViewer.AssetAudit.Program;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises the real audit after its original closes and its pathname changes or disappears.</summary>
public sealed class AssetAuditSourceLifetimeTests : IDisposable
{
    private const string ImageName = "BMP_SNAKE_RIVERSNOW";
    private readonly string _parent = Path.GetFullPath("TestOutput");
    private readonly string _root;

    /// <summary>Creates only this case's owned input and output tree.</summary>
    public AssetAuditSourceLifetimeTests()
    {
        _root = Path.Combine(_parent, nameof(AssetAuditSourceLifetimeTests) + "-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(_root);
    }

    /// <summary>Checks the resolved absolute owned path before retiring test outputs.</summary>
    public void Dispose()
    {
        var resolved = Path.GetFullPath(_root);
        Assert.StartsWith(_parent + Path.DirectorySeparatorChar, resolved, StringComparison.OrdinalIgnoreCase);
        Directory.Delete(resolved, recursive: true);
    }

    /// <summary>Both format adapters keep original strings after closing the sole admitted input.</summary>
    /// <param name="pe">Whether exact PE language variants must also survive.</param>
    /// <param name="replace">Whether the original path is replaced rather than removed.</param>
    [Theory]
    [InlineData(false, false)]
    [InlineData(false, true)]
    [InlineData(true, false)]
    [InlineData(true, true)]
    public void StringsAndManifestUseOneOriginalAfterPathRetires(bool pe, bool replace)
    {
        var original = OregonResourceSnapshotFixture.Strings(pe);
        var replacement = OregonResourceSnapshotFixture.Strings(pe, replacement: true);
        var path = Path.Combine(_root, pe ? "sample.dll" : "sample.ne");
        File.WriteAllBytes(path, original);
        var opens = 0;
        var source = new AuditInputTestStream(original, () =>
        {
            if (replace) File.WriteAllBytes(path, replacement);
            else File.Delete(path);
        });

        var (exit, _, error) = Run(path, admitted =>
        {
            Assert.Equal(path, admitted);
            opens++;
            return source;
        });

        Assert.Equal(0, exit);
        Assert.Empty(error);
        Assert.Equal(1, opens);
        Assert.Equal(1, source.DisposeCalls);
        Assert.False(source.CanRead);
        var key = pe ? "sample_dll" : "sample_ne";
        var strings = File.ReadAllText(Output($"strings_{key}.csv"));
        Assert.Contains(pe ? OregonResourceSnapshotFixture.German : OregonResourceSnapshotFixture.English,
            strings, StringComparison.Ordinal);
        Assert.DoesNotContain("Replacement", strings, StringComparison.Ordinal);
        if (pe)
        {
            var languages = File.ReadAllText(Output("strings_sample_dll_languages.csv"));
            Assert.Contains(OregonResourceSnapshotFixture.English, languages, StringComparison.Ordinal);
            Assert.Contains(OregonResourceSnapshotFixture.German, languages, StringComparison.Ordinal);
            Assert.DoesNotContain("Replacement", languages, StringComparison.Ordinal);
        }
        Assert.True(File.Exists(Output($"manifest_sample.{(pe ? "dll" : "ne")}.csv")));
        Assert.Equal(replace, File.Exists(path));
        if (replace) Assert.Equal(replacement, File.ReadAllBytes(path));
    }

    /// <summary>Manifest classification, numeric/named images and both language palettes share the admitted original.</summary>
    /// <param name="replace">Whether the original path is replaced instead of removed before outputs start.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task ImagesKeepOriginalPixelsAndLanguagesAfterSourceCloses(bool replace)
    {
        var token = TestContext.Current.CancellationToken;
        var original = Images();
        var path = Path.Combine(_root, "sample.dll");
        await File.WriteAllBytesAsync(path, original, token);
        var opens = 0;
        var source = new AuditInputTestStream(original, () =>
        {
            if (replace) File.WriteAllBytes(path, OregonResourceSnapshotFixture.Strings(true, replacement: true));
            else File.Delete(path);
        });

        var (exit, _, error) = Run(path, _ => { opens++; return source; });

        Assert.Equal(0, exit);
        Assert.Empty(error);
        Assert.Equal(1, opens);
        Assert.Equal(1, source.DisposeCalls);
        Assert.False(source.CanRead);
        var manifest = await File.ReadAllTextAsync(Output("manifest_sample.dll.csv"), token);
        Assert.Contains("0x3B11,travel_transition_frame,", manifest, StringComparison.Ordinal);
        Assert.Contains(",cut_content,", manifest, StringComparison.Ordinal);
        var numeric = await File.ReadAllLinesAsync(Output("unreferenced_assets_languages.csv"), token);
        var named = await File.ReadAllLinesAsync(Output("named_assets_for_review_languages.csv"), token);
        Assert.Equal(3, numeric.Length);
        Assert.Equal(3, named.Length);
        Assert.Contains("0x0407", numeric[1], StringComparison.Ordinal);
        Assert.Contains("0x0409", numeric[2], StringComparison.Ordinal);
        Assert.Contains("0x0407", named[1], StringComparison.Ordinal);
        Assert.Contains("0x0409", named[2], StringComparison.Ordinal);
        foreach (var (language, color) in new[] { ((ushort)0x407, new Rgba32(10, 11, 12, 255)),
                     ((ushort)0x409, new Rgba32(90, 91, 92, 255)) })
        {
            var extra = language == 0x407 ? string.Empty : "language_0409";
            var numericPath = Path.Combine(Output("extracted_for_review"), extra, "images", "sample.dll", "travel_transition_frame_3b11.png");
            var namedPath = Path.Combine(Output("named_assets_for_review"), "sample.dll", extra, ImageName + ".png");
            using var small = await Image.LoadAsync<Rgba32>(numericPath, TestContext.Current.CancellationToken);
            using var large = await Image.LoadAsync<Rgba32>(namedPath, TestContext.Current.CancellationToken);
            Assert.Equal(67, small.Width);
            Assert.Equal(25, small.Height);
            Assert.Equal(300, large.Width);
            Assert.Equal(177, large.Height);
            Assert.Equal(color, small[0, 0]);
            Assert.Equal(color, large[0, 0]);
        }
    }

    /// <summary>An admitted source I/O fault remains a processing error and closes the original once.</summary>
    [Fact]
    public void OriginalReadFailureIsNotUnsupportedFormatAndClosesInput()
    {
        var path = Path.Combine(_root, "sample.ne");
        File.WriteAllBytes(path, NeMetadataFixture.Headers());
        var original = new AuditInputTestStream(NeMetadataFixture.Headers());
        var fault = new ResourceReadTestStream(original, (_, _) => throw new IOException("admitted source read failed"));

        var (exit, _, error) = Run(path, _ => fault);

        Assert.Equal(1, exit);
        Assert.Contains("admitted source read failed", error, StringComparison.Ordinal);
        Assert.DoesNotContain("Not a PE or NE", error, StringComparison.Ordinal);
        Assert.Equal(1, original.DisposeCalls);
        Assert.False(original.CanRead);
        Assert.False(File.Exists(Output("manifest_sample.ne.csv")));
    }

    /// <summary>A simultaneous close failure stays diagnostic and cannot replace the original read error.</summary>
    [Fact]
    public void ReadAndCloseFailuresPreserveOriginalErrorAndRetryOwner()
    {
        var path = Path.Combine(_root, "sample.ne");
        File.WriteAllBytes(path, NeMetadataFixture.Headers());
        var readError = new IOException("original admitted read failed");
        var closeError = new IOException("original admitted close failed");
        var attempts = 0;
        var original = new AuditInputTestStream(NeMetadataFixture.Headers(), () =>
        {
            if (++attempts == 1) throw closeError;
        });
        var fault = new ResourceReadTestStream(original, (_, _) => throw readError);

        var (exit, _, error) = Run(path, _ => fault);

        Assert.Equal(1, exit);
        Assert.Contains("original admitted read failed", error, StringComparison.Ordinal);
        Assert.DoesNotContain("original admitted close failed", error, StringComparison.Ordinal);
        Assert.Same(closeError, readError.Data[ResourceContainer.InputCleanupFailureDataKey]);
        Assert.Same(fault, readError.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.True(ResourceContainer.HasPendingRetirement(readError));
        fault.Dispose();
        Assert.Equal(2, attempts);
    }

    /// <summary>Failure while closing an admitted source cannot publish successful audit output.</summary>
    [Fact]
    public void OriginalCloseFailureReturnsProcessingFailure()
    {
        var path = Path.Combine(_root, "sample.ne");
        var image = OregonResourceSnapshotFixture.Strings(false);
        File.WriteAllBytes(path, image);
        var original = new AuditInputTestStream(image, () => throw new IOException("admitted source close failed"));

        var (exit, output, error) = Run(path, _ => original);

        Assert.Equal(1, exit);
        Assert.Empty(output);
        Assert.Contains("admitted source close failed", error, StringComparison.Ordinal);
        Assert.Equal(1, original.DisposeCalls);
        Assert.False(original.CanRead);
        Assert.False(File.Exists(Output("manifest_sample.ne.csv")));
    }

    /// <summary>Preserves the metadata rows written before an original payload read fails.</summary>
    [Fact]
    public void PayloadFailureRetainsEarlierSectionRowsAndClosesOriginal()
    {
        var path = Path.Combine(_root, "sample.ne");
        var image = new byte[0x4050];
        NeMetadataFixture.Headers().CopyTo(image, 0);
        File.WriteAllBytes(path, image);
        var original = new AuditInputTestStream(image);
        var fault = new ResourceReadTestStream(original, (offset, _) =>
        {
            if (offset >= 0x1000) throw new IOException("original payload read failed");
        });

        var (exit, _, error) = Run(path, _ => fault);

        Assert.Equal(1, exit);
        Assert.Contains("original payload read failed", error, StringComparison.Ordinal);
        Assert.Equal(3, File.ReadAllLines(Output("binary_sections.csv")).Length);
        Assert.Equal(1, original.DisposeCalls);
        Assert.False(original.CanRead);
    }

    /// <summary>Builds small numeric and named images with two independently specified palette variants.</summary>
    /// <returns>The complete synthetic PE image; its source path is irrelevant after capture.</returns>
    private static byte[] Images()
    {
        var resources = new List<(ResourceEntry Entry, byte[] Bytes)>();
        foreach (var language in new ushort[] { 0x407, 0x409 })
        {
            var type = ResourceId.FromId(PeResources.RtRcData);
            resources.Add((new ResourceEntry(type, ResourceId.FromId(0x3b11), language), new byte[68 * 25]));
            resources.Add((new ResourceEntry(type, ResourceId.FromName(ImageName), language), new byte[300 * 177]));
            var palette = new byte[0x1C];
            BinaryPrimitives.WriteUInt16LittleEndian(palette.AsSpan(0x16), 1);
            palette[0x18] = language == 0x407 ? (byte)10 : (byte)90;
            palette[0x19] = (byte)(palette[0x18] + 1);
            palette[0x1A] = (byte)(palette[0x18] + 2);
            resources.Add((new ResourceEntry(ResourceId.FromId(PeResources.PaletteType),
                ResourceId.FromId(PeResources.DefaultPaletteId), language), palette));
        }
        return PeFixtures.Build(resources, capacity: 0x40000);
    }

    /// <summary>Invokes the production CLI with one supplied source-admission factory.</summary>
    /// <param name="path">The existing original path used for diagnostics and naming.</param>
    /// <param name="openInput">The original opener observed by this case.</param>
    /// <returns>The unchanged exit code and captured diagnostic streams.</returns>
    private (int Exit, string Output, string Error) Run(string path, Func<string, Stream> openInput)
    {
        using var output = new StringWriter(CultureInfo.InvariantCulture);
        using var error = new StringWriter(CultureInfo.InvariantCulture);
        var exit = AuditProgram.Run(["--binary", path, "--output", Output(string.Empty)], output, error, openInput);
        return (exit, output.ToString(), error.ToString());
    }

    /// <summary>Resolves a private output path without copying source media or retaining fixtures.</summary>
    /// <param name="name">The output basename or relative directory.</param>
    /// <returns>The test-owned output location.</returns>
    private string Output(string name) => Path.Combine(_root, "output", name);
}
