using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class StringTableConverterTests
{
    static StringTableConverterTests()
    {
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    }

    [Fact]
    public void ParseStringBlock_DecodesUtf16Strings()
    {
        var bytes = BuildBlock([("Hello", true), ("", false), ("World!", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, 1, StringTableLayout.Utf16Block16, TestContext.Current.CancellationToken);

        Assert.Equal(2, strings.Count);
        Assert.Equal((0, "Hello"), strings[0]);
        Assert.Equal((2, "World!"), strings[1]);
    }

    [Fact]
    public void ParseStringBlock_CalculatesBaseIdFromBlockId()
    {
        var bytes = BuildBlock([("First", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, 3, StringTableLayout.Utf16Block16, TestContext.Current.CancellationToken);

        Assert.Single(strings);
        Assert.Equal(32, strings[0].Id);
    }

    [Fact]
    public void ParseStringBlock_StopsAtTruncation()
    {
        var valid = BuildBlock([("Full", true)]);
        var truncated = valid[..6];

        var strings = StringTableConverter.ParseStringBlock(truncated, 1, StringTableLayout.Utf16Block16, TestContext.Current.CancellationToken);

        Assert.Empty(strings);
    }

    [Fact]
    public void ParseStringBlock_NePascalAscii_DecodesPascalStrings()
    {
        // January + February + empty slot + March
        var bytes = BuildPascalBlock([("January", true), ("February", true), ("", false), ("March", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, 1, StringTableLayout.NePascalAscii, TestContext.Current.CancellationToken);

        Assert.Equal(3, strings.Count);
        Assert.Equal((0, "January"), strings[0]);
        Assert.Equal((1, "February"), strings[1]);
        Assert.Equal((3, "March"), strings[2]);
    }

    [Fact]
    public void ParseStringBlock_NePascalAscii_StopsOnOverflowingLength()
    {
        // Length byte says 20 but only 3 payload bytes remain.
        var bytes = new byte[] { 20, (byte)'A', (byte)'B', (byte)'C' };

        var strings = StringTableConverter.ParseStringBlock(bytes, 1, StringTableLayout.NePascalAscii, TestContext.Current.CancellationToken);

        Assert.Empty(strings);
    }

    [Fact]
    public void ParseStringBlock_NePascalAscii_CalculatesBaseIdFromBlockId()
    {
        var bytes = BuildPascalBlock([("Entry", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, 3, StringTableLayout.NePascalAscii, TestContext.Current.CancellationToken);

        Assert.Single(strings);
        Assert.Equal(32, strings[0].Id);
    }

    private static byte[] BuildBlock(IReadOnlyList<(string Text, bool Include)> entries)
    {
        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);
        for (var i = 0; i < 16; i++)
        {
            if (i >= entries.Count || !entries[i].Include)
            {
                writer.Write((ushort)0);
                continue;
            }

            var text = entries[i].Text;
            writer.Write((ushort)text.Length);
            writer.Write(Encoding.Unicode.GetBytes(text));
        }

        return ms.ToArray();
    }

    private static byte[] BuildPascalBlock(IReadOnlyList<(string Text, bool Include)> entries)
    {
        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);
        var ansi = Encoding.GetEncoding(1252);
        for (var i = 0; i < 16; i++)
        {
            if (i >= entries.Count || !entries[i].Include)
            {
                writer.Write((byte)0);
                continue;
            }

            var bytes = ansi.GetBytes(entries[i].Text);
            writer.Write((byte)bytes.Length);
            writer.Write(bytes);
        }

        return ms.ToArray();
    }
}