using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp;
using SixLabors.ImageSharp.PixelFormats;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks resource mask decoding against literal colors, alpha, row layout and PNG defaults.</summary>
public sealed class IconMaskDecoderTests
{
    /// <summary>Every supported XOR depth preserves odd-width bottom-up rows and ignores padding bytes.</summary>
    /// <param name="depth">The resource XOR bit depth.</param>
    [Theory]
    [InlineData(1)]
    [InlineData(4)]
    [InlineData(8)]
    [InlineData(24)]
    [InlineData(32)]
    public void AllXorDepthsPreserveOddWidthRowsAndLiteralAlpha(int depth)
    {
        var image = IconMaskDecoder.Decode(Mask(depth), 0, TestContext.Current.CancellationToken);

        Assert.Equal((3, 2), (image.Width, image.Height));
        Assert.Equal(ExpectedPixels(), image.Pixels.ToArray());
    }

    /// <summary>The four cursor hotspot bytes are excluded from both the header and decoded colors.</summary>
    [Fact]
    public void CursorHotspotPrefixDoesNotBecomeImagePixels()
    {
        byte[] cursor = [0x34, 0x12, 0x78, 0x56, .. Mask(4)];
        var image = IconMaskDecoder.Decode(cursor, 4, TestContext.Current.CancellationToken);

        Assert.Equal((3, 2), (image.Width, image.Height));
        Assert.Equal(ExpectedPixels(), image.Pixels.ToArray());
    }

    /// <summary>Decoding leaves the caller's resource untouched and retains pixels independently of later source edits.</summary>
    [Fact]
    public void DecodingRetainsOwnedPixelsWithoutChangingSource()
    {
        var payload = Mask(32);
        var original = (byte[])payload.Clone();
        var image = IconMaskDecoder.Decode(payload, 0, TestContext.Current.CancellationToken);

        Assert.Equal(original, payload);
        Array.Fill(payload, (byte)0xff);
        Assert.Equal(ExpectedPixels(), image.Pixels.ToArray());
    }

    /// <summary>Incomplete or impossible image layouts fail before any image-sized output allocation.</summary>
    /// <param name="damage">The independently damaged field or missing resource section.</param>
    [Theory]
    [InlineData("palette")]
    [InlineData("xor")]
    [InlineData("and")]
    [InlineData("width")]
    [InlineData("height")]
    [InlineData("both-dimensions")]
    [InlineData("odd-height")]
    public void MalformedMasksAreRejectedBeforeOutputAllocation(string damage)
    {
        var payload = Mask(32);
        switch (damage)
        {
            case "palette":
                payload = Mask(8)[..47];
                break;
            case "xor":
                payload = payload[..63];
                break;
            case "and":
                payload = payload[..^1];
                break;
            case "width":
                BinaryPrimitives.WriteInt32LittleEndian(payload.AsSpan(4), int.MaxValue);
                break;
            case "height":
                BinaryPrimitives.WriteInt32LittleEndian(payload.AsSpan(8), int.MaxValue - 1);
                break;
            case "both-dimensions":
                BinaryPrimitives.WriteInt32LittleEndian(payload.AsSpan(4), int.MaxValue);
                BinaryPrimitives.WriteInt32LittleEndian(payload.AsSpan(8), int.MaxValue - 1);
                break;
            case "odd-height":
                BinaryPrimitives.WriteInt32LittleEndian(payload.AsSpan(8), 5);
                break;
        }

        var token = TestContext.Current.CancellationToken;
        var before = GC.GetAllocatedBytesForCurrentThread();
        var error = Record.Exception(() => IconMaskDecoder.Decode(payload, 0, token));
        var allocated = GC.GetAllocatedBytesForCurrentThread() - before;

        Assert.IsType<InvalidDataException>(error);
        Assert.InRange(allocated, 0L, 1024L * 1024);
    }

    /// <summary>Caller offsets outside the resource cannot overflow into a seemingly valid header.</summary>
    /// <param name="offset">The invalid caller-supplied header position.</param>
    [Theory]
    [InlineData(-1)]
    [InlineData(int.MaxValue)]
    public void InvalidOffsetsAreRejected(int offset)
    {
        Assert.Throws<InvalidDataException>(() =>
            IconMaskDecoder.Decode(Mask(1), offset, TestContext.Current.CancellationToken));
    }

    /// <summary>Prepared mask export retains default density, exact straight-alpha pixels and no authored metadata.</summary>
    [Fact]
    public void PreparedMaskPngRetainsDefaultsAndLiteralPixels()
    {
        var prepared = PreparedResourceImage.TakeMask(Mask(32), 0);
        using var destination = new MemoryStream();
        prepared.RenderToPngStream(destination, TestContext.Current.CancellationToken);
        Assert.True(destination.CanWrite);

        var png = destination.ToArray();
        var chunks = PngChunks(png);
        var density = Assert.Single(chunks, chunk => chunk.Name == "pHYs");
        Assert.Equal(new byte[] { 0, 0, 14, 196, 0, 0, 14, 196, 1 }, density.Data);
        Assert.DoesNotContain(chunks, chunk => chunk.Name is "eXIf" or "iCCP" or "sRGB" or "gAMA"
            or "cHRM" or "tEXt" or "zTXt" or "iTXt" or "acTL" or "fcTL");
        using var decoded = Image.Load<Rgba32>(png);
        Assert.Equal((3, 2), (decoded.Width, decoded.Height));
        var pixels = new byte[24];
        decoded.CopyPixelDataTo(pixels);
        Assert.Equal(ExpectedPixels(), pixels);
    }

    /// <summary>Returns literal top-down RGBA samples; the masked green pixel must become transparent black.</summary>
    private static byte[] ExpectedPixels() =>
    [
        201, 17, 33, 255, 0, 0, 0, 0, 201, 17, 33, 255,
        19, 203, 37, 255, 201, 17, 33, 255, 19, 203, 37, 255
    ];

    /// <summary>Authors two independently packed resource rows with nonzero padding and reserved palette bytes.</summary>
    /// <param name="depth">One of the five supported XOR bit depths.</param>
    /// <returns>A three-by-two mask resource; the physical bottom row precedes the top row.</returns>
    private static byte[] Mask(int depth)
    {
        var header = new byte[40];
        BinaryPrimitives.WriteUInt32LittleEndian(header, 40);
        BinaryPrimitives.WriteInt32LittleEndian(header.AsSpan(4), 3);
        BinaryPrimitives.WriteInt32LittleEndian(header.AsSpan(8), 4);
        BinaryPrimitives.WriteUInt16LittleEndian(header.AsSpan(12), 1);
        BinaryPrimitives.WriteUInt16LittleEndian(header.AsSpan(14), (ushort)depth);

        var palette = new byte[depth switch { 1 => 8, 4 => 64, 8 => 1024, _ => 0 }];
        if (palette.Length != 0)
        {
            var redIndex = depth switch { 4 => 9, 8 => 129, _ => 0 };
            var greenIndex = depth switch { 4 => 14, 8 => 254, _ => 1 };
            new byte[] { 33, 17, 201, 91 }.CopyTo(palette, redIndex * 4);
            new byte[] { 37, 203, 19, 173 }.CopyTo(palette, greenIndex * 4);
        }

        // These are source-format literals, not rows produced by the decoder's stride or sample helpers.
        byte[] xor = depth switch
        {
            1 => [0xa0, 181, 182, 183, 0x40, 165, 166, 167],
            4 => [0xe9, 0xe1, 182, 183, 0x9e, 0x92, 166, 167],
            8 => [254, 129, 254, 183, 129, 254, 129, 167],
            24 => [37, 203, 19, 33, 17, 201, 37, 203, 19, 181, 182, 183,
                   33, 17, 201, 37, 203, 19, 33, 17, 201, 165, 166, 167],
            32 => [37, 203, 19, 255, 33, 17, 201, 0, 37, 203, 19, 128,
                   33, 17, 201, 0, 37, 203, 19, 127, 33, 17, 201, 1],
            _ => throw new ArgumentOutOfRangeException(nameof(depth))
        };
        return [.. header, .. palette, .. xor, 0, 221, 238, 255, 0x40, 153, 136, 119];
    }

    /// <summary>Reads PNG chunk framing independently so density and absent profiles are checked without decoder normalization.</summary>
    /// <param name="png">The complete encoded output.</param>
    /// <returns>Chunk names and their exact stored data.</returns>
    private static List<(string Name, byte[] Data)> PngChunks(byte[] png)
    {
        Assert.Equal(new byte[] { 137, 80, 78, 71, 13, 10, 26, 10 }, png[..8]);
        var chunks = new List<(string Name, byte[] Data)>();
        var offset = 8;
        while (offset < png.Length)
        {
            Assert.InRange(png.Length - offset, 12, int.MaxValue);
            var length = checked((int)BinaryPrimitives.ReadUInt32BigEndian(png.AsSpan(offset)));
            Assert.InRange(length, 0, png.Length - offset - 12);
            chunks.Add((Encoding.ASCII.GetString(png, offset + 4, 4), png.AsSpan(offset + 8, length).ToArray()));
            offset += length + 12;
        }
        Assert.Equal("IHDR", chunks[0].Name);
        Assert.Equal("IEND", chunks[^1].Name);
        return chunks;
    }
}
