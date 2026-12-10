using System.Text;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class Win32DialogTemplateTests
{
    [Theory]
    [InlineData(false, 0x1234u)]
    [InlineData(true, 0x12345678u)]
    public void ReadsSignedBoundsAndAlignedControls(bool extended, uint firstControlId)
    {
        var template = Win32DialogTemplate.Read(CreateDialog(extended, firstControlId));

        Assert.Equal("Guide é", template.Title);
        Assert.Equal(new DialogBounds(-2, 3, 150, 130), template.Bounds);
        Assert.Equal(0x90c00040u, template.Style);
        Assert.Equal(0x8u, template.ExtendedStyle);
        Assert.Equal(ResourceId.FromId(99), template.Menu);
        Assert.Null(template.Class);
        Assert.Equal("MS Sans Serif", template.Typeface);
        Assert.Equal((ushort)8, template.PointSize);
        Assert.Collection(template.Controls,
            control =>
            {
                Assert.Equal(firstControlId, control.Id);
                Assert.Equal(new DialogBounds(5, 90, 22, 13), control.Bounds);
                Assert.Equal(0x5001000bu, control.Style);
                Assert.Equal(4u, control.ExtendedStyle);
                Assert.Equal(ResourceId.FromId(0x80), control.Class);
                Assert.Equal(ResourceId.FromId(123), control.Title);
            },
            control =>
            {
                Assert.Equal(300u, control.Id);
                Assert.Equal(ResourceId.FromName("Static"), control.Class);
                Assert.Equal(ResourceId.FromName("Close"), control.Title);
            });
    }

    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void RejectsTruncatedCreationDataLength(bool extended)
    {
        var sample = CreateDialog(extended, 1);

        Assert.Throws<InvalidDataException>(() => Win32DialogTemplate.Read(sample.AsSpan(0, sample.Length - 1)));
    }

    private static byte[] CreateDialog(bool extended, uint firstControlId)
    {
        using var output = new MemoryStream();
        using var writer = new BinaryWriter(output);
        if (extended)
        {
            writer.Write(0xffff0001u);
            writer.Write(0u);
        }

        WriteStyles(writer, extended, 0x90c00040u, 8u);
        writer.Write((ushort)2);
        WriteBounds(writer, -2, 3, 150, 130);
        WriteResourceOrdinal(writer, 99);
        writer.Write((ushort)0);
        WriteText(writer, "Guide é");
        writer.Write((ushort)8);
        if (extended)
        {
            writer.Write((ushort)400);
            writer.Write((byte)0);
            writer.Write((byte)1);
        }

        WriteText(writer, "MS Sans Serif");
        BeginControl(writer, extended, firstControlId);
        WriteResourceOrdinal(writer, 0x80);
        WriteResourceOrdinal(writer, 123);
        writer.Write(extended ? (ushort)3 : (ushort)5);
        writer.Write((byte)1);
        writer.Write((byte)2);
        writer.Write((byte)3);

        BeginControl(writer, extended, 300);
        WriteText(writer, "Static");
        WriteText(writer, "Close");
        writer.Write((ushort)0);
        return output.ToArray();
    }

    private static void BeginControl(BinaryWriter writer, bool extended, uint id)
    {
        while (writer.BaseStream.Position % 4 != 0)
        {
            writer.Write((byte)0);
        }

        if (extended)
        {
            writer.Write(0u);
        }

        WriteStyles(writer, extended, 0x5001000bu, 4u);
        WriteBounds(writer, 5, 90, 22, 13);
        if (extended)
        {
            writer.Write(id);
        }
        else
        {
            writer.Write((ushort)id);
        }
    }

    private static void WriteStyles(BinaryWriter writer, bool extended, uint style, uint extendedStyle)
    {
        writer.Write(extended ? extendedStyle : style);
        writer.Write(extended ? style : extendedStyle);
    }

    private static void WriteBounds(BinaryWriter writer, short x, short y, short width, short height)
    {
        writer.Write(x);
        writer.Write(y);
        writer.Write(width);
        writer.Write(height);
    }

    private static void WriteResourceOrdinal(BinaryWriter writer, ushort id)
    {
        writer.Write(ushort.MaxValue);
        writer.Write(id);
    }

    private static void WriteText(BinaryWriter writer, string text)
    {
        writer.Write(Encoding.Unicode.GetBytes(text));
        writer.Write((ushort)0);
    }
}
