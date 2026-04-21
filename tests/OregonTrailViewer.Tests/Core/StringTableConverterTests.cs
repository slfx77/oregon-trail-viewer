using System.Text;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class StringTableConverterTests
{
    [Fact]
    public void ParseStringBlock_DecodesUtf16Strings()
    {
        var bytes = BuildBlock([("Hello", true), ("", false), ("World!", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, blockId: 1);

        Assert.Equal(2, strings.Count);
        Assert.Equal((0, "Hello"), strings[0]);
        Assert.Equal((2, "World!"), strings[1]);
    }

    [Fact]
    public void ParseStringBlock_CalculatesBaseIdFromBlockId()
    {
        var bytes = BuildBlock([("First", true)]);

        var strings = StringTableConverter.ParseStringBlock(bytes, blockId: 3);

        Assert.Single(strings);
        Assert.Equal(32, strings[0].Id);
    }

    [Fact]
    public void ParseStringBlock_StopsAtTruncation()
    {
        var valid = BuildBlock([("Full", true)]);
        var truncated = valid[..6];

        var strings = StringTableConverter.ParseStringBlock(truncated, blockId: 1);

        Assert.Empty(strings);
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
}
