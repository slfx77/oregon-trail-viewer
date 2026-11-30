using System.Buffers.Binary;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks real BMP conversions against independent literal pixels and the former complete-image encoder.</summary>
public sealed class BitmapNormalizationTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvBitmapNormalization-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates the private source and output directory.</summary>
    public BitmapNormalizationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture's files after borrowed streams and sources are closed.</summary>
    public void Dispose() => Directory.Delete(_root, recursive: true);

    /// <summary>Loose, prepared and exact-language resource outputs retain samples, alpha and physical density.</summary>
    /// <param name="layout">The independently constructed BMP header and pixel representation.</param>
    [Theory]
    [InlineData("bgr24-default-density")]
    [InlineData("bgr24-top-down")]
    [InlineData("indexed8")]
    [InlineData("rgb32-reserved-zero")]
    [InlineData("rgb32-reserved-mixed")]
    [InlineData("v4-rgba32")]
    [InlineData("v4-rgb565")]
    public async Task CompleteBitmapRoutesRetainPixelsMetadataAndSource(string layout)
    {
        var token = TestContext.Current.CancellationToken;
        var bmp = Bitmap(layout);
        var original = (byte[])bmp.Clone();
        var loosePath = Path.Combine(_root, "original.bmp");
        await File.WriteAllBytesAsync(loosePath, bmp, token);
        var modulePath = Path.Combine(_root, "images.dll");
        var german = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(7), 0x407);
        var english = german with { LanguageId = 0x409 };
        var moduleBytes = PeFixtures.Build([(english, Bitmap("bgr24-top-down")[14..]), (german, bmp[14..])]);
        await File.WriteAllBytesAsync(modulePath, moduleBytes, token);
        var resource = ResourceNode(modulePath);
        var prepared = StandardBitmapConverter.PrepareImage(resource, token);
        var digest = prepared.ComputeDigest(token);

        using var preparedOutput = new MemoryStream();
        prepared.RenderToPngStream(preparedOutput, token);
        using var resourceOutput = new MemoryStream();
        StandardBitmapConverter.RenderToPngStream(resource, resourceOutput, token);
        var loose = LooseBmpConverter.Convert(new ScanNode(NodeKind.LooseBmp, "original", loosePath),
            Path.Combine(_root, "loose-output"), token);
        var converted = StandardBitmapConverter.Convert(resource, Path.Combine(_root, "resource-output"), token);

        Assert.True(loose.Success, loose.Message);
        Assert.True(converted.Success, converted.Message);
        Assert.True(preparedOutput.CanWrite);
        Assert.True(resourceOutput.CanWrite);
        var outputs = new[] { preparedOutput.ToArray(), resourceOutput.ToArray(),
            await File.ReadAllBytesAsync(loose.OutputPath!, token),
            await File.ReadAllBytesAsync(converted.OutputPath!, token) };
        using var originalDecoded = Image.Load<Rgba32>(bmp);
        using var originalPng = new MemoryStream();
        originalDecoded.SaveAsPng(originalPng);
        var expectedDensity = Chunk(originalPng.ToArray(), "pHYs");
        Assert.NotNull(expectedDensity);
        foreach (var encoded in outputs)
        {
            using var decoded = Image.Load<Rgba32>(encoded);
            Assert.Equal(3, decoded.Width);
            Assert.Equal(2, decoded.Height);
            for (var y = 0; y < decoded.Height; y++)
                for (var x = 0; x < decoded.Width; x++)
                    Assert.Equal(originalDecoded[x, y], decoded[x, y]);
            if (layout == "bgr24-default-density") Assert.Equal(new Rgba32(220, 110, 40, 255), decoded[0, 0]);
            if (layout == "bgr24-top-down") Assert.Equal(new Rgba32(220, 30, 40, 255), decoded[0, 0]);
            if (layout == "indexed8") Assert.Equal(new Rgba32(20, 210, 50, 255), decoded[0, 0]);
            Assert.Equal(expectedDensity, Chunk(encoded, "pHYs"));
        }
        Assert.Equal(original, bmp);
        Assert.Equal(original, await File.ReadAllBytesAsync(loosePath, token));
        Assert.Equal(moduleBytes, await File.ReadAllBytesAsync(modulePath, token));
        Assert.Equal(digest, prepared.ComputeDigest(token));
    }

    /// <summary>Failed replacement retains an already-published PNG rather than truncating it before decode.</summary>
    /// <param name="resource">Whether input is the selected PE DIB or a loose BMP file.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task MalformedReplacementPreservesPreviousOutput(bool resource)
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, resource ? "original.dll" : "original.bmp");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(7), 0x407);
        var bytes = Bitmap("bgr24-top-down");
        await File.WriteAllBytesAsync(path, resource ? PeFixtures.Build([(entry, bytes[14..])]) : bytes, token);
        var node = resource ? ResourceNode(path) : new ScanNode(NodeKind.LooseBmp, "original", path);
        var output = Path.Combine(_root, "output");
        var first = Convert();
        Assert.True(first.Success, first.Message);
        byte[] retained = [17, 29, 41];
        await File.WriteAllBytesAsync(first.OutputPath!, retained, token);
        byte[] malformed = [66, 77, 0, 0, 0];
        await File.WriteAllBytesAsync(path, resource ? PeFixtures.Build([(entry, malformed)]) : malformed, token);

        var failed = Convert();

        Assert.False(failed.Success);
        Assert.Null(failed.OutputPath);
        Assert.NotEmpty(failed.Message!);
        Assert.Equal(retained, await File.ReadAllBytesAsync(first.OutputPath!, token));
        Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories));

        ConversionResult Convert() => resource
            ? StandardBitmapConverter.Convert(node, output, token)
            : LooseBmpConverter.Convert(node, output, token);
    }

    /// <summary>A prepared DIB keeps its selected language and complete source after pathname replacement and deletion.</summary>
    [Fact]
    public async Task PreparedBitmapRetainsExactLanguageAfterSourceDeletion()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "retained.dll");
        var german = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(7), 0x407);
        var source = Bitmap("bgr24-default-density");
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (german with { LanguageId = 0x409 }, Bitmap("bgr24-top-down")[14..]), (german, source[14..])]), token);
        var prepared = StandardBitmapConverter.PrepareImage(ResourceNode(path), token);
        var digest = prepared.ComputeDigest(token);
        await File.WriteAllBytesAsync(path, [0, 1, 2], token);
        File.Delete(path);

        using var destination = new MemoryStream();
        prepared.RenderToPngStream(destination, token);

        Assert.Equal(digest, prepared.ComputeDigest(token));
        using var actual = Image.Load<Rgba32>(destination.ToArray());
        using var expected = Image.Load<Rgba32>(source);
        Assert.Equal(expected[0, 0], actual[0, 0]);
        Assert.Equal(expected[2, 1], actual[2, 1]);
    }

    /// <summary>Creates the resource occurrence whose German payload must win over an English alternative.</summary>
    private static ScanNode ResourceNode(string path) => new(NodeKind.StandardBitmap, "bitmap", path)
    {
        ResourceTypeId = PeResources.RtBitmap,
        ResourceNameId = 7,
        ResourceLanguageId = 0x407
    };

    /// <summary>Builds padded RGB, indexed or V4 bitfield BMPs without using either decoder or an encoder.</summary>
    private static byte[] Bitmap(string layout)
    {
        const int width = 3, height = 2;
        var v4 = layout.StartsWith("v4-", StringComparison.Ordinal);
        var indexed = layout == "indexed8";
        var bits = indexed ? 8 : layout == "v4-rgb565" ? 16 : layout.Contains("32", StringComparison.Ordinal) ? 32 : 24;
        var headerBytes = v4 ? 108 : 40;
        var offset = 14 + headerBytes + (indexed ? 8 : 0);
        var stride = ((width * bits + 31) / 32) * 4;
        var bytes = new byte[offset + stride * height];
        bytes[0] = (byte)'B'; bytes[1] = (byte)'M';
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(2), bytes.Length);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(10), offset);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(14), headerBytes);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(18), width);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(22), layout == "bgr24-top-down" ? -height : height);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(26), 1);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(28), (ushort)bits);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(30), v4 ? 3u : 0u);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(34), stride * height);
        if (layout != "bgr24-default-density")
        {
            BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(38), 5906);
            BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(42), 11811);
        }
        if (v4)
        {
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(54), bits == 16 ? 0xf800u : 0x00ff0000u);
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(58), bits == 16 ? 0x07e0u : 0x0000ff00u);
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(62), bits == 16 ? 0x001fu : 0x000000ffu);
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(66), bits == 16 ? 0u : 0xff000000u);
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(70), 0x73524742); // LCS_sRGB.
        }
        if (indexed)
        {
            BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(46), 2);
            new byte[] { 40, 30, 220, 0, 50, 210, 20, 0 }.CopyTo(bytes, 14 + headerBytes);
        }
        for (var row = 0; row < height; row++)
        {
            for (var col = 0; col < width; col++)
            {
                var target = offset + row * stride + col * (bits / 8);
                if (indexed) bytes[target] = (byte)((row + col) % 2);
                else if (bits == 16)
                    BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(target), (ushort)(col switch { 0 => 0xf800, 1 => 0x07e0, _ => 0x8410 }));
                else
                {
                    bytes[target] = (byte)(40 + col * 30);
                    bytes[target + 1] = (byte)(30 + row * 80);
                    bytes[target + 2] = (byte)(220 - col * 50);
                    if (bits == 32) bytes[target + 3] = layout == "rgb32-reserved-zero" ? (byte)0 : (byte)(col * 127);
                }
            }
            for (var pad = width * bits / 8; pad < stride; pad++) bytes[offset + row * stride + pad] = 191;
        }
        return bytes;
    }

    /// <summary>Reads one PNG metadata payload independently of image decoding.</summary>
    private static byte[]? Chunk(byte[] encoded, string type)
    {
        var position = 8;
        while (position <= encoded.Length - 12)
        {
            var length = checked((int)BinaryPrimitives.ReadUInt32BigEndian(encoded.AsSpan(position, 4)));
            Assert.InRange(length, 0, encoded.Length - position - 12);
            if (System.Text.Encoding.ASCII.GetString(encoded, position + 4, 4) == type)
                return encoded.AsSpan(position + 8, length).ToArray();
            position += length + 12;
        }
        return null;
    }
}
