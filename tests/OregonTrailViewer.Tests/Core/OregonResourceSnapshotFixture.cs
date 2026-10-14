using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Authors small resource modules with independent text, descriptor, pixel and palette expectations.</summary>
internal static class OregonResourceSnapshotFixture
{
    /// <summary>The original first-language text expected independently of the resource reader.</summary>
    internal const string English = "Original English";

    /// <summary>The original German variant expected independently of default-language resolution.</summary>
    internal const string German = "Original Deutsch";

    /// <summary>Builds one NE string block or two exact-language PE blocks.</summary>
    /// <param name="pe">Whether the image uses PE language identities.</param><param name="replacement">Whether the text represents a later file revision.</param>
    /// <returns>A complete module using the existing format fixture builders.</returns>
    internal static byte[] Strings(bool pe, bool replacement = false)
    {
        var first = replacement ? "Replacement English" : English;
        if (!pe)
        {
            return NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(6, 1, StringBlock(first, false))]);
        }
        var entry = new ResourceEntry(ResourceId.FromId(6), ResourceId.FromId(1), 0x409);
        return PeFixtures.Build([(entry, StringBlock(first, true)),
            (entry with { LanguageId = 0x407 }, StringBlock(replacement ? "Replacement Deutsch" : German, true))]);
    }

    /// <summary>Encodes one nonempty first string followed by fifteen empty slots.</summary>
    /// <param name="value">The independently expected text.</param><param name="pe">Whether slots use UTF-16 lengths instead of Pascal bytes.</param>
    /// <returns>The original block payload, excluding any NE allocation padding.</returns>
    private static byte[] StringBlock(string value, bool pe)
    {
        if (!pe)
        {
            return [checked((byte)value.Length), .. Encoding.ASCII.GetBytes(value), .. new byte[15]];
        }
        var result = new byte[32 + value.Length * 2];
        BinaryPrimitives.WriteUInt16LittleEndian(result, checked((ushort)value.Length));
        Encoding.Unicode.GetBytes(value).CopyTo(result, 2);
        return result;
    }

    /// <summary>Creates original descriptors and padded pixels, with each language selecting a distinct palette order.</summary>
    /// <param name="replacement">Whether both languages contain later, visibly different pixels.</param>
    /// <returns>The complete selected descriptor container without a local palette.</returns>
    internal static byte[] Images(bool replacement = false)
    {
        var descriptor = new ResourceEntry(ResourceId.FromId(PeResources.PositionedBitmapType), ResourceId.FromId(1), 0x409);
        var pixels = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(7), 0x409);
        byte[] english = replacement ? [1, 1, 0, 0] : [0, 1, 0, 0];
        byte[] german = replacement ? [0, 0, 0, 0] : [1, 0, 0, 0];
        return PeFixtures.Build([(descriptor, Descriptor()), (descriptor with { LanguageId = 0x407 }, Descriptor()),
            (pixels, english), (pixels with { LanguageId = 0x407 }, german)]);
    }

    /// <summary>Creates a sibling palette with independent, visibly distinct colors for each original language.</summary>
    /// <param name="replacement">Whether the colors describe a later source revision.</param>
    /// <returns>The complete sibling palette container.</returns>
    internal static byte[] Palettes(bool replacement = false)
    {
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.PaletteType), ResourceId.FromId(PeResources.DefaultPaletteId), 0x409);
        return PeFixtures.Build([(entry, Palette(replacement ? (byte)99 : (byte)10)),
            (entry with { LanguageId = 0x407 }, Palette(replacement ? (byte)199 : (byte)40))]);
    }

    /// <summary>Encodes a two-pixel, one-row descriptor pointing to original RCDATA resource seven.</summary>
    /// <returns>The exact ten-byte source descriptor.</returns>
    private static byte[] Descriptor() => [0, 0, 0, 0, 2, 0, 1, 0, 7, 0];

    /// <summary>Encodes two RGB entries with one independently chosen base value.</summary>
    /// <param name="first">The first red component; all other components have explicit offsets.</param>
    /// <returns>The original palette header and two four-byte entries.</returns>
    private static byte[] Palette(byte first)
    {
        var bytes = new byte[0x20];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(0x16), 2);
        bytes[0x18] = first;
        bytes[0x19] = (byte)(first + 1);
        bytes[0x1a] = (byte)(first + 2);
        bytes[0x1c] = (byte)(first + 10);
        bytes[0x1d] = (byte)(first + 11);
        bytes[0x1e] = (byte)(first + 12);
        return bytes;
    }
}
