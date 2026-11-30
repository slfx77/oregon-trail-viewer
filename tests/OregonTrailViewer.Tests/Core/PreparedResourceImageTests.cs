using System.Buffers.Binary;
using System.Runtime.InteropServices;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Slfx77.Multitool.Core.Media;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies that prepared image identity and rendering use the same retained source and palette.</summary>
public sealed class PreparedResourceImageTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvPreparedImages-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private directory for original synthetic resource containers.</summary>
    public PreparedResourceImageTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture's generated files after all prepared images have been inspected.</summary>
    public void Dispose() => Directory.Delete(_root, recursive: true);

    /// <summary>Replacement and deletion cannot mix an exact-language payload with a later sibling palette.</summary>
    [Fact]
    public async Task RawPreparationRetainsExactResourceAndSiblingPaletteAfterReplacementAndDeletion()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "target.dll");
        var donor = Path.Combine(_root, "palette.dll");
        var red = new PaletteColor(220, 30, 40);
        var green = new PaletteColor(20, 210, 50);
        await WriteRawSourcesAsync(path, donor, [1, 0, 0, 0, 0, 1, 0, 0], [red, green]);
        var node = new ScanNode(NodeKind.RawBitmap, "named German image", path)
        {
            ResourceTypeId = PeResources.RtRcData,
            ResourceNameId = 0,
            ResourceNameString = "tile",
            ResourceLanguageId = 0x407,
            BitmapWidth = 2,
            BitmapHeight = 2
        };
        var original = RawBitmapConverter.PrepareImage(node, token);
        var originalDigest = original.ComputeDigest(token);

        var blue = new PaletteColor(10, 40, 230);
        var yellow = new PaletteColor(240, 200, 20);
        await WriteRawSourcesAsync(path, donor, [1, 1, 0, 0, 0, 0, 0, 0], [blue, yellow]);
        var replacement = RawBitmapConverter.PrepareImage(node, token);
        var replacementDigest = replacement.ComputeDigest(token);
        File.Delete(path);
        File.Delete(donor);

        Assert.Equal(originalDigest, original.ComputeDigest(token));
        Assert.Equal(replacementDigest, replacement.ComputeDigest(token));
        Assert.NotEqual(originalDigest, replacementDigest);
        var originalImage = original.RenderIndexed(token);
        AssertPixels(originalImage, 2, 2, [Opaque(red), Opaque(green), Opaque(green), Opaque(red)]);
        var replacementImage = replacement.RenderIndexed(token);
        AssertPixels(replacementImage, 2, 2, [Opaque(blue), Opaque(blue), Opaque(yellow), Opaque(yellow)]);
        await AssertPngPixelsAsync(original, 2, 2, [Opaque(red), Opaque(green), Opaque(green), Opaque(red)]);
        await AssertPngPixelsAsync(replacement, 2, 2, [Opaque(blue), Opaque(blue), Opaque(yellow), Opaque(yellow)]);
    }

    /// <summary>Palette list edits after preparation cannot change the retained colors or their content identity.</summary>
    [Fact]
    public void MutablePaletteIsSnapshottedBeforeHashingOrRendering()
    {
        var token = TestContext.Current.CancellationToken;
        var red = new PaletteColor(200, 20, 30);
        var green = new PaletteColor(10, 210, 40);
        var palette = new List<PaletteColor> { red, green };
        var prepared = PreparedResourceImage.TakeIndexed([0, 1, 0, 0], 2, 1, palette);
        var expected = PreparedResourceImage.TakeIndexed([0, 1, 0, 0], 2, 1, [red, green]);

        palette[0] = new PaletteColor(5, 30, 240);
        palette.Clear();

        Assert.Equal(expected.ComputeDigest(token), prepared.ComputeDigest(token));
        Assert.Equal("541B6E87F367EF834F81BE98313F8B290FEDC86B07A81D32BE22996EAA280D7B", Convert.ToHexString(prepared.ComputeDigest(token)));
        var image = prepared.RenderIndexed(token);
        AssertPixels(image, 2, 1, [Opaque(red), Opaque(green)]);
    }

    /// <summary>Both indexed dimensions and otherwise invisible source padding participate in retained identity.</summary>
    [Fact]
    public void IndexedDimensionsAndSourcePaddingHaveDistinctDigests()
    {
        var token = TestContext.Current.CancellationToken;
        var color = new PaletteColor(40, 90, 180);
        var square = PreparedResourceImage.TakeIndexed(new byte[8], 2, 2, [color]);
        var narrow = PreparedResourceImage.TakeIndexed(new byte[8], 1, 2, [color]);
        var shortImage = PreparedResourceImage.TakeIndexed(new byte[8], 2, 1, [color]);
        var padded = PreparedResourceImage.TakeIndexed([0, 0, 37, 91, 0, 0, 18, 72], 2, 2, [color]);
        var digest = square.ComputeDigest(token);

        Assert.NotEqual(digest, narrow.ComputeDigest(token));
        Assert.NotEqual(digest, shortImage.ComputeDigest(token));
        Assert.NotEqual(digest, padded.ComputeDigest(token));
        var squarePixels = square.RenderIndexed(token);
        var paddedPixels = padded.RenderIndexed(token);
        AssertPixels(squarePixels, 2, 2, [Opaque(color), Opaque(color), Opaque(color), Opaque(color)]);
        AssertPixels(paddedPixels, 2, 2, [Opaque(color), Opaque(color), Opaque(color), Opaque(color)]);
    }

    /// <summary>Changing only a resolved palette color changes the digest and the corresponding rendered pixel.</summary>
    [Fact]
    public void ResolvedPaletteColorsParticipateInDigest()
    {
        var token = TestContext.Current.CancellationToken;
        var red = new PaletteColor(230, 20, 40);
        var blue = new PaletteColor(20, 40, 230);
        var first = PreparedResourceImage.TakeIndexed([0, 0, 0, 0], 1, 1, [red]);
        var second = PreparedResourceImage.TakeIndexed([0, 0, 0, 0], 1, 1, [blue]);

        Assert.NotEqual(first.ComputeDigest(token), second.ComputeDigest(token));
        var firstImage = first.RenderIndexed(token);
        var secondImage = second.RenderIndexed(token);
        AssertPixels(firstImage, 1, 1, [Opaque(red)]);
        AssertPixels(secondImage, 1, 1, [Opaque(blue)]);
    }

    /// <summary>The same retained bytes keep separate identities and interpretations as a BMP and an icon mask.</summary>
    [Fact]
    public async Task BitmapAndMaskModesRetainDistinctDigestsAndOriginalPixels()
    {
        var token = TestContext.Current.CancellationToken;
        var bytes = await ReadBitmapFixtureAsync("two-rows.bmp", 2);
        bytes[54] = 40;
        bytes[55] = 30;
        bytes[56] = 220;
        var bitmap = PreparedResourceImage.TakeBitmap((byte[])bytes.Clone());
        var mask = PreparedResourceImage.TakeMask(bytes, 14);

        Assert.NotEqual(bitmap.ComputeDigest(token), mask.ComputeDigest(token));
        var maskImage = mask.RenderMask(token);
        await AssertPngPixelsAsync(bitmap, 1, 2, [new Rgba32(0, 0, 0, 255), new Rgba32(220, 30, 40, 255)]);
        AssertPixels(maskImage, 1, 1, [new Rgba32(220, 30, 40, 255)]);
        await AssertPngPixelsAsync(mask, 1, 1, [new Rgba32(220, 30, 40, 255)]);
    }

    /// <summary>A different header offset selects a different valid image within identical retained source bytes.</summary>
    [Fact]
    public async Task MaskHeaderOffsetParticipatesInDigestAndSelectsOriginalPixels()
    {
        var token = TestContext.Current.CancellationToken;
        var red = new PaletteColor(220, 30, 40);
        var blue = new PaletteColor(20, 40, 230);
        var firstBytes = MaskBytes(red);
        byte[] bytes = [.. firstBytes, .. MaskBytes(blue)];
        var first = PreparedResourceImage.TakeMask((byte[])bytes.Clone(), 0);
        var second = PreparedResourceImage.TakeMask(bytes, firstBytes.Length);

        Assert.NotEqual(first.ComputeDigest(token), second.ComputeDigest(token));
        var firstImage = first.RenderMask(token);
        var secondImage = second.RenderMask(token);
        AssertPixels(firstImage, 2, 1, [Opaque(red), new Rgba32(0, 0, 0, 0)]);
        AssertPixels(secondImage, 2, 1, [Opaque(blue), new Rgba32(0, 0, 0, 0)]);
        await AssertPngPixelsAsync(second, 2, 1, [Opaque(blue), new Rgba32(0, 0, 0, 0)]);
    }

    /// <summary>Complete BMP source bytes remain part of identity even when a padding change leaves pixels unchanged.</summary>
    [Fact]
    public async Task BitmapSourcePaddingChangesDigestWithoutChangingRenderedPixels()
    {
        var token = TestContext.Current.CancellationToken;
        var bytes = await ReadBitmapFixtureAsync("padding.bmp", 1);
        var changed = (byte[])bytes.Clone();
        changed[^1] = 71;
        var first = PreparedResourceImage.TakeBitmap(bytes);
        var second = PreparedResourceImage.TakeBitmap(changed);

        Assert.NotEqual(first.ComputeDigest(token), second.ComputeDigest(token));
        await AssertPngPixelsAsync(first, 1, 1, [new Rgba32(0, 0, 0, 255)]);
        await AssertPngPixelsAsync(second, 1, 1, [new Rgba32(0, 0, 0, 255)]);
    }

    /// <summary>Consumers may mutate returned storage without changing the next digest or rendered image.</summary>
    [Fact]
    public void ReturnedDigestAndImageAreOwnedByTheCaller()
    {
        var token = TestContext.Current.CancellationToken;
        var color = new PaletteColor(12, 34, 56);
        var prepared = PreparedResourceImage.TakeIndexed([0, 0, 0, 0], 1, 1, [color]);
        var digest = prepared.ComputeDigest(token);
        var expectedDigest = (byte[])digest.Clone();
        digest[0] ^= 0xff;
        var first = prepared.RenderIndexed(token);
        Assert.True(MemoryMarshal.TryGetArray(first.Pixels, out var owned));
        owned.AsSpan().Fill(0);

        Assert.Equal(expectedDigest, prepared.ComputeDigest(token));
        var second = prepared.RenderIndexed(token);
        AssertPixels(second, 1, 1, [Opaque(color)]);
    }

    /// <summary>Literal top-down pixels distinguish padding, row reversal, missing indices and missing palette colors.</summary>
    [Fact]
    public async Task IndexedPixelsRetainPaddingFallbacksAndSourceBytes()
    {
        var token = TestContext.Current.CancellationToken;
        byte[] source = [1, 9, 0, 251, 0, 1];
        PaletteColor[] palette = [new(220, 30, 40), new(20, 210, 50)];
        Rgba32[] expected = [new(220, 30, 40, 255), new(20, 210, 50, 255), new(220, 30, 40, 255),
            new(20, 210, 50, 255), new(0, 0, 0, 255), new(220, 30, 40, 255)];
        var prepared = PreparedResourceImage.TakeIndexed(source, 3, 2, palette);
        var digest = prepared.ComputeDigest(token);

        AssertPixels(prepared.RenderIndexed(token), 3, 2, expected);
        await AssertPngPixelsAsync(prepared, 3, 2, expected);
        AssertPixels(PalettedImageRenderer.RenderRgba([], 1, 1, [], token), 1, 1, [new(0, 0, 0, 255)]);
        Assert.Equal(new byte[] { 1, 9, 0, 251, 0, 1 }, source);
        Assert.Equal(digest, prepared.ComputeDigest(token));
    }

    /// <summary>An unrepresentable owned RGBA extent is rejected before allocating or traversing pixels.</summary>
    [Fact]
    public void IndexedOwnedExtentOverflowIsRejected()
    {
        Assert.Throws<OverflowException>(() => PalettedImageRenderer.RenderRgba([], int.MaxValue, 2, [],
            TestContext.Current.CancellationToken));
    }

    /// <summary>Actual raw and descriptor converters retain pixels, density, overwrite behavior and borrowed output ownership.</summary>
    /// <param name="kind">The original indexed-resource workflow.</param>
    [Theory]
    [InlineData(NodeKind.RawBitmap)]
    [InlineData(NodeKind.BitmapDescriptor)]
    public async Task IndexedConvertersRetainFileAndStreamOutputPolicies(NodeKind kind)
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "indexed.dll");
        var pixels = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(7), 0x407);
        var descriptor = new ResourceEntry(ResourceId.FromId(PeResources.PositionedBitmapType), ResourceId.FromId(1), 0x407);
        var palette = new ResourceEntry(ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), 0x407);
        var original = PeFixtures.Build([(pixels, new byte[] { 1, 9, 0, 251, 0, 1 }),
            (descriptor, new byte[] { 0, 0, 0, 0, 3, 0, 2, 0, 7, 0 }),
            (palette, PaletteBytes([new(220, 30, 40), new(20, 210, 50)]))]);
        await File.WriteAllBytesAsync(path, original, token);
        var node = new ScanNode(kind, "indexed", path)
        {
            ResourceTypeId = kind == NodeKind.RawBitmap ? PeResources.RtRcData : PeResources.PositionedBitmapType,
            ResourceNameId = kind == NodeKind.RawBitmap ? 7 : 1,
            ResourceLanguageId = 0x407,
            BitmapWidth = 3,
            BitmapHeight = 2
        };
        Rgba32[] expected = [new(220, 30, 40, 255), new(20, 210, 50, 255), new(220, 30, 40, 255),
            new(20, 210, 50, 255), new(0, 0, 0, 255), new(220, 30, 40, 255)];
        Action<Stream, CancellationToken> write = kind == NodeKind.RawBitmap
            ? (destination, cancellation) => RawBitmapConverter.RenderToPngStream(node, destination, cancellation)
            : (destination, cancellation) => BitmapResourceConverter.RenderToPngStream(node, destination, cancellation);
        ConversionResult Convert(string root, CancellationToken cancellation) => kind == NodeKind.RawBitmap
            ? RawBitmapConverter.Convert(node, root, cancellation) : BitmapResourceConverter.Convert(node, root, cancellation);

        using var stream = new MemoryStream();
        write(stream, token);
        Assert.True(stream.CanWrite);
        AssertIndexedPng(stream.ToArray(), 3, 2, expected);
        var outputRoot = Path.Combine(_root, "output");
        var result = Convert(outputRoot, token);
        Assert.True(result.Success, result.Message);
        AssertIndexedPng(await File.ReadAllBytesAsync(result.OutputPath!, token), 3, 2, expected);
        await File.WriteAllBytesAsync(result.OutputPath!, new byte[4096], token);
        var overwritten = Convert(outputRoot, token);
        Assert.True(overwritten.Success, overwritten.Message);
        Assert.Equal(result.OutputPath, overwritten.OutputPath);
        AssertIndexedPng(await File.ReadAllBytesAsync(overwritten.OutputPath!, token), 3, 2, expected);

        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        var canceledRoot = Path.Combine(_root, "canceled");
        Assert.ThrowsAny<OperationCanceledException>(() => Convert(canceledRoot, cancellation.Token));
        Assert.False(Directory.Exists(canceledRoot));
        using var untouched = new MemoryStream();
        Assert.ThrowsAny<OperationCanceledException>(() => write(untouched, cancellation.Token));
        Assert.Equal(0, untouched.Length);
        Assert.True(untouched.CanWrite);
        Assert.Equal(original, await File.ReadAllBytesAsync(path, token));
    }

    /// <summary>Every retained mode propagates caller cancellation before hashing, rendering, or writing a PNG.</summary>
    /// <param name="mode">The original renderer representation exercised by the prepared image.</param>
    [Theory]
    [InlineData("indexed")]
    [InlineData("bitmap")]
    [InlineData("mask")]
    public async Task CanceledOperationsPreserveTokenAndDoNotWriteOutput(string mode)
    {
        var token = TestContext.Current.CancellationToken;
        var prepared = mode switch
        {
            "indexed" => PreparedResourceImage.TakeIndexed([0, 0, 0, 0], 1, 1, [new PaletteColor(10, 20, 30)]),
            "bitmap" => PreparedResourceImage.TakeBitmap(await ReadBitmapFixtureAsync("cancel.bmp", 1)),
            "mask" => PreparedResourceImage.TakeMask(MaskBytes(new PaletteColor(10, 20, 30)), 0),
            _ => throw new ArgumentOutOfRangeException(nameof(mode))
        };
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        using var destination = new MemoryStream();

        var hashFailure = Assert.ThrowsAny<OperationCanceledException>(() => prepared.ComputeDigest(cancellation.Token));
        var renderFailure = mode switch
        {
            "mask" => Assert.ThrowsAny<OperationCanceledException>(() => prepared.RenderMask(cancellation.Token)),
            "indexed" => Assert.ThrowsAny<OperationCanceledException>(() => prepared.RenderIndexed(cancellation.Token)),
            _ => Assert.ThrowsAny<OperationCanceledException>(() => prepared.RenderToPngStream(destination, cancellation.Token))
        };
        var pngFailure = Assert.ThrowsAny<OperationCanceledException>(() => prepared.RenderToPngStream(destination, cancellation.Token));

        Assert.Equal(cancellation.Token, hashFailure.CancellationToken);
        Assert.Equal(cancellation.Token, renderFailure.CancellationToken);
        Assert.Equal(cancellation.Token, pngFailure.CancellationToken);
        Assert.Equal(0L, destination.Length);
        Assert.True(destination.CanWrite);
        Assert.NotEmpty(prepared.ComputeDigest(token));
        if (mode == "mask")
        {
            Assert.True(prepared.RenderMask(token).Width > 0);
        }
        else if (mode == "indexed")
        {
            Assert.True(prepared.RenderIndexed(token).Width > 0);
        }
        else
        {
            prepared.RenderToPngStream(destination, token);
            Assert.True(destination.Length > 0);
        }
    }

    /// <summary>Cancellation after a real PNG write is preserved, including a destination's original exception.</summary>
    /// <param name="mode">The retained representation whose PNG writer must preserve cancellation.</param>
    /// <param name="throwFromDestination">Whether the destination also throws when it requests cancellation.</param>
    [Theory]
    [InlineData("indexed", false)]
    [InlineData("indexed", true)]
    [InlineData("mask", false)]
    [InlineData("mask", true)]
    public void PngCancellationAfterOutputBeginsPropagates(string mode, bool throwFromDestination)
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        var original = new OperationCanceledException(cancellation.Token);
        var prepared = mode switch
        {
            "indexed" => PreparedResourceImage.TakeIndexed([0, 0, 0, 0], 1, 1, [new PaletteColor(10, 20, 30)]),
            "mask" => PreparedResourceImage.TakeMask(MaskBytes(new PaletteColor(10, 20, 30)), 0),
            _ => throw new ArgumentOutOfRangeException(nameof(mode))
        };
        using var destination = new ConverterCancellationTestStream(() =>
        {
            cancellation.Cancel();
            if (throwFromDestination) throw original;
        });

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => prepared.RenderToPngStream(destination, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        if (throwFromDestination) Assert.Same(original, failure);
        Assert.NotEmpty(destination.ToArray());
        Assert.True(destination.CanWrite);
    }

    /// <summary>Writes distinct named resource and palette language variants so fallback would produce different pixels.</summary>
    /// <param name="path">The target container with no local palette.</param>
    /// <param name="donor">The sibling palette container.</param>
    /// <param name="pixels">The exact German RAW pixel resource.</param>
    /// <param name="palette">The exact German resolved palette colors.</param>
    private static async Task WriteRawSourcesAsync(string path, string donor, byte[] pixels, IReadOnlyList<PaletteColor> palette)
    {
        var token = TestContext.Current.CancellationToken;
        var raw = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName("tile"), 0x407);
        var colors = new ResourceEntry(ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), 0x407);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (raw, pixels), (raw with { LanguageId = 0x409 }, new byte[8])
        ]), token);
        await File.WriteAllBytesAsync(donor, PeFixtures.Build([
            (colors, PaletteBytes(palette)),
            (colors with { LanguageId = 0x409 }, PaletteBytes([new PaletteColor(150, 10, 180), new PaletteColor(170, 60, 10)]))
        ]), token);
    }

    /// <summary>Creates independently authored palette bytes using the game's original four-byte entry format.</summary>
    /// <param name="colors">The declared RGB color table.</param>
    /// <returns>The complete resource header and color entries.</returns>
    private static byte[] PaletteBytes(IReadOnlyList<PaletteColor> colors)
    {
        var bytes = new byte[0x18 + colors.Count * 4];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x16), (ushort)colors.Count);
        for (var index = 0; index < colors.Count; index++)
        {
            var offset = 0x18 + index * 4;
            bytes[offset] = colors[index].R;
            bytes[offset + 1] = colors[index].G;
            bytes[offset + 2] = colors[index].B;
        }
        return bytes;
    }

    /// <summary>Builds a two-pixel direct-color icon whose second pixel is hidden by the AND mask.</summary>
    /// <param name="color">The independently selected first pixel color.</param>
    /// <returns>A complete one-row icon DIB without a cursor hotspot prefix.</returns>
    private static byte[] MaskBytes(PaletteColor color)
    {
        var bytes = new byte[52];
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, 40);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(4), 2);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(8), 2);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(12), 1);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(14), 24);
        bytes[40] = color.B;
        bytes[41] = color.G;
        bytes[42] = color.R;
        bytes[43] = 100;
        bytes[44] = 110;
        bytes[45] = 120;
        bytes[48] = 0x40;
        return bytes;
    }

    /// <summary>Reads a complete original BMP fixture through the test's cancellation token.</summary>
    /// <param name="name">The private fixture filename.</param>
    /// <param name="height">The independently specified BMP row count.</param>
    /// <returns>The complete encoded one-pixel-wide BMP.</returns>
    private async Task<byte[]> ReadBitmapFixtureAsync(string name, int height) =>
        await File.ReadAllBytesAsync(HeaderFixtures.WriteBitmap(_root, name, 1, height, 24), TestContext.Current.CancellationToken);

    /// <summary>Decodes actual PNG output and checks the borrowed stream remains usable.</summary>
    /// <param name="prepared">The retained source to encode without any further file access.</param>
    /// <param name="width">The independently expected width.</param>
    /// <param name="height">The independently expected height.</param>
    /// <param name="expected">Expected pixels in top-down row order.</param>
    private static async Task AssertPngPixelsAsync(PreparedResourceImage prepared, int width, int height, Rgba32[] expected)
    {
        using var destination = new MemoryStream();
        prepared.RenderToPngStream(destination, TestContext.Current.CancellationToken);
        Assert.True(destination.CanWrite);
        destination.Position = 0;
        using var decoded = await Image.LoadAsync<Rgba32>(destination, TestContext.Current.CancellationToken);
        AssertPixels(decoded, width, height, expected);
    }

    /// <summary>Checks independently decoded pixels and the exact default 96-dpi PNG density chunk.</summary>
    private static void AssertIndexedPng(byte[] png, int width, int height, Rgba32[] expected)
    {
        using var decoded = Image.Load<Rgba32>(png);
        AssertPixels(decoded, width, height, expected);
        byte[]? density = null;
        var offset = 8;
        while (offset + 12 <= png.Length)
        {
            var length = checked((int)BinaryPrimitives.ReadUInt32BigEndian(png.AsSpan(offset)));
            if (png.AsSpan(offset + 4, 4).SequenceEqual("pHYs"u8))
            {
                Assert.Null(density);
                density = png.AsSpan(offset + 8, length).ToArray();
            }
            offset = checked(offset + length + 12);
        }
        Assert.Equal(png.Length, offset);
        Assert.Equal(new byte[] { 0, 0, 14, 196, 0, 0, 14, 196, 1 }, density);
    }

    /// <summary>Checks actual image dimensions and all RGBA pixels in top-down row order.</summary>
    /// <param name="image">The independently decoded or rendered image.</param>
    /// <param name="width">The expected width.</param>
    /// <param name="height">The expected height.</param>
    /// <param name="expected">The complete expected pixel sequence.</param>
    private static void AssertPixels(Image<Rgba32> image, int width, int height, Rgba32[] expected)
    {
        Assert.Equal(width, image.Width);
        Assert.Equal(height, image.Height);
        var actual = new Rgba32[width * height];
        image.CopyPixelDataTo(actual);
        Assert.Equal(expected, actual);
    }

    /// <summary>Checks the complete owned RGBA surface against independently specified pixel colors.</summary>
    /// <param name="image">The rendered owned pixel surface.</param>
    /// <param name="width">The expected width.</param>
    /// <param name="height">The expected height.</param>
    /// <param name="expected">The complete expected pixel sequence.</param>
    private static void AssertPixels(DecodedImage image, int width, int height, Rgba32[] expected)
    {
        Assert.Equal(width, image.Width);
        Assert.Equal(height, image.Height);
        var actual = new Rgba32[width * height];
        var pixels = image.Pixels.Span;
        for (var index = 0; index < actual.Length; index++)
        {
            var offset = index * 4;
            actual[index] = new Rgba32(pixels[offset], pixels[offset + 1], pixels[offset + 2], pixels[offset + 3]);
        }
        Assert.Equal(expected, actual);
    }

    /// <summary>Expresses the original indexed renderer's opaque RGB behavior in expected pixel values.</summary>
    /// <param name="color">The expected RGB channels.</param>
    /// <returns>The corresponding fully opaque RGBA pixel.</returns>
    private static Rgba32 Opaque(PaletteColor color) => new(color.R, color.G, color.B, 255);
}
