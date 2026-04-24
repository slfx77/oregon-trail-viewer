using System.Buffers.Binary;

namespace OregonTrailViewer.Tests.Core;

/// <summary>
///     Builds a minimal, valid 16-bit NE binary in memory: MZ stub → NE header
///     at <c>e_lfanew</c> → resource table at <c>ne_rsrctab</c> → resource
///     payloads aligned to the sector boundary dictated by <c>rscAlignShift</c>.
///     Used by <c>NeResourcesTests</c> to exercise the parser without checking
///     in actual 16-bit binaries.
/// </summary>
internal static class NeFixtures
{
    public const ushort RtBitmap = 2;
    public const ushort RtString = 6;
    public const ushort RtRcData = 10;

    public static byte[] BuildMinimalNe(ushort rscAlignShift, IReadOnlyList<ResourceSpec> resources)
    {
        // We lay out the file in this order:
        //   [0x00..0x40)   MZ stub
        //   [0x40..0x80)   NE header (64 bytes)
        //   [0x80..)       Resource table
        //   [sector-aligned) Resource payloads
        const int NeHeaderOffset = 0x40;
        const int ResourceTableOffset = NeHeaderOffset + 0x40;

        var typeGroups = resources
            .GroupBy(r => r.TypeId)
            .ToArray();
        // Resource table = 2 (rscAlignShift) + sum(typeinfo header=8 + count*12) + 2 (terminator)
        var resourceTableBytes = 2
            + typeGroups.Sum(g => 8 + g.Count() * 12)
            + 2;

        var headersEnd = ResourceTableOffset + resourceTableBytes;
        var sector = 1u << rscAlignShift;
        var payloadStart = RoundUp((uint)headersEnd, sector);

        // Compute per-resource absolute offsets.
        var abs = new Dictionary<int, uint>();
        var cursor = payloadStart;
        for (var i = 0; i < resources.Count; i++)
        {
            abs[i] = cursor;
            var allocated = RoundUp((uint)resources[i].Data.Length, sector);
            cursor += allocated;
        }

        var total = (int)cursor;
        var bytes = new byte[total];

        // MZ stub with e_lfanew pointing at NE header.
        bytes[0] = (byte)'M';
        bytes[1] = (byte)'Z';
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C, 4), NeHeaderOffset);

        // NE header: signature + ne_rsrctab at +0x24.
        bytes[NeHeaderOffset] = (byte)'N';
        bytes[NeHeaderOffset + 1] = (byte)'E';
        BinaryPrimitives.WriteUInt16LittleEndian(
            bytes.AsSpan(NeHeaderOffset + 0x24, 2),
            (ushort)(ResourceTableOffset - NeHeaderOffset));

        // Resource table.
        var ptr = ResourceTableOffset;
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr, 2), rscAlignShift);
        ptr += 2;

        var resIndex = 0;
        foreach (var group in typeGroups)
        {
            // rtTypeID with high bit set for predefined type.
            BinaryPrimitives.WriteUInt16LittleEndian(
                bytes.AsSpan(ptr, 2), (ushort)(group.Key | 0x8000));
            BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr + 2, 2), (ushort)group.Count());
            BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(ptr + 4, 4), 0);
            ptr += 8;

            foreach (var r in group)
            {
                var absOffset = abs[resIndex];
                var rnOffset = (ushort)(absOffset >> rscAlignShift);
                var rnLength = (ushort)(RoundUp((uint)r.Data.Length, sector) >> rscAlignShift);
                BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr, 2), rnOffset);
                BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr + 2, 2), rnLength);
                BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr + 4, 2), 0);
                BinaryPrimitives.WriteUInt16LittleEndian(
                    bytes.AsSpan(ptr + 6, 2), (ushort)(r.NameId | 0x8000));
                BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr + 8, 2), 0);
                BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(ptr + 10, 2), 0);
                ptr += 12;
                resIndex++;
            }
        }

        // Terminator u16 zero is already zeroed by array init at [ptr..ptr+2].

        // Copy payloads at their sector-aligned offsets.
        for (var i = 0; i < resources.Count; i++)
        {
            Array.Copy(resources[i].Data, 0, bytes, (int)abs[i], resources[i].Data.Length);
        }

        return bytes;
    }

    private static uint RoundUp(uint value, uint step) => (value + step - 1) / step * step;

    public sealed record ResourceSpec(ushort TypeId, ushort NameId, byte[] Data);
}
