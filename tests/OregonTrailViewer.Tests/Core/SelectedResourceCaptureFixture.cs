using System.Buffers.Binary;
using OregonTrailViewer.Core;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Relocates tiny existing PE/NE fixtures into sparse payload ranges without allocating unrelated resources.</summary>
internal static class SelectedResourceCaptureFixture
{
    /// <summary>The selected payload's original absolute position, well beyond every fixture metadata record.</summary>
    internal const long SelectedOffset = 1024 * 1024;

    /// <summary>Authors complete metadata with one selected resource and one much larger unrelated resource.</summary>
    /// <param name="format">PE32, PE64 or NE, using the existing fixture builders.</param>
    /// <returns>Physical metadata, expected selected bytes and the independent sparse image extents.</returns>
    internal static (byte[] Metadata, byte[] Selected, ResourceEntry Entry, long UnrelatedOffset, long Length) Sparse(string format)
    {
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7));
        if (format == "NE")
        {
            var bytes = NeFixtures.BuildMinimalNe(8,
                [new NeFixtures.ResourceSpec(10, 7, [9, 8, 7, 6, 5]), new NeFixtures.ResourceSpec(10, 8, [0xCC])]);
            U16(bytes, 0x8a, checked((ushort)(SelectedOffset >> 8)));
            U16(bytes, 0x96, 4 * 1024 * 1024 >> 8);
            U16(bytes, 0x98, 8 * 1024 * 1024 >> 8);
            var padded = new byte[256];
            ReadOnlySpan<byte> prefix = [9, 8, 7, 6, 5];
            prefix.CopyTo(padded);
            return (bytes[..0x100], padded, entry, 4L * 1024 * 1024, 16L * 1024 * 1024);
        }

        var pe64 = format == "PE64";
        var metadata = PeFixtures.Build([(entry with { LanguageId = 0 }, [9, 8, 7, 6, 5]),
            (entry with { Name = ResourceId.FromId(8), LanguageId = 0 }, [0xCC])], pe64);
        const uint imageLength = 128 * 1024 * 1024;
        var section = 0x98 + (pe64 ? 240 : 224);
        PeFixtures.U32(metadata, section + 8, imageLength - PeFixtures.ResourceOffset);
        PeFixtures.U32(metadata, section + 16, imageLength - PeFixtures.ResourceOffset);
        SetPePayload(metadata, 0, SelectedOffset, 5);
        SetPePayload(metadata, 1, 16 * 1024 * 1024, 64 * 1024 * 1024);
        return (metadata, [9, 8, 7, 6, 5], entry, 16L * 1024 * 1024, imageLength);
    }

    /// <summary>Changes only one original leaf's payload address and declared size in a two-name numeric PE fixture.</summary>
    /// <param name="bytes">The existing fixture's complete metadata.</param><param name="nameIndex">Zero-based source name occurrence.</param>
    /// <param name="offset">The new absolute physical payload offset.</param><param name="length">The declared payload size.</param>
    internal static void SetPePayload(byte[] bytes, int nameIndex, long offset, uint length)
    {
        var data = PeDataEntry(bytes, nameIndex);
        PeFixtures.U32(bytes, data, checked((uint)(offset - PeFixtures.ResourceOffset + PeFixtures.ResourceRva)));
        PeFixtures.U32(bytes, data + 4, length);
    }

    /// <summary>Finds the authored data descriptor using the existing fixture's fixed numeric hierarchy.</summary>
    /// <param name="bytes">The original fixture.</param><param name="nameIndex">The source-ordered name occurrence.</param>
    /// <returns>The absolute descriptor position for fixture mutation.</returns>
    internal static int PeDataEntry(byte[] bytes, int nameIndex)
    {
        var type = Target(bytes, PeFixtures.ResourceOffset + 20);
        var name = Target(bytes, type + 20 + nameIndex * 8);
        return Target(bytes, name + 20);
    }

    /// <summary>Writes one original NE table field without altering other metadata.</summary>
    /// <param name="bytes">The fixture metadata.</param><param name="offset">The exact field offset.</param><param name="value">The raw field value.</param>
    internal static void U16(byte[] bytes, int offset, ushort value)
        => BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(offset), value);

    /// <summary>Resolves one fixture-authored directory-relative pointer, excluding its directory marker.</summary>
    /// <param name="bytes">The known complete fixture.</param><param name="offset">The pointer field.</param>
    /// <returns>The pointer's absolute original position.</returns>
    private static int Target(byte[] bytes, int offset)
        => PeFixtures.ResourceOffset + checked((int)(BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(offset)) & 0x7FFFFFFF));
}
