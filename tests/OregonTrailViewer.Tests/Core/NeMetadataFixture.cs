// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Authors literal NE tables with independent resource and segment alignment fields.</summary>
internal static class NeMetadataFixture
{
    /// <summary>Builds only headers and tables; every declared payload lies outside the physical fixture.</summary>
    /// <returns>Four ordered resources and two segment records in a 288-byte image prefix.</returns>
    internal static byte[] Headers()
    {
        var bytes = new byte[0x120];
        bytes[0] = (byte)'M';
        bytes[1] = (byte)'Z';
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C), 0x40);
        bytes[0x40] = (byte)'N';
        bytes[0x41] = (byte)'E';
        Word(bytes, 0x5C, 2); // Segment count.
        Word(bytes, 0x62, 0xC0); // Segment table at absolute0x100.
        Word(bytes, 0x64, 0x40); // Resource table at absolute0x80.
        Word(bytes, 0x72, 8); // Segment alignment differs from resource alignment.
        Word(bytes, 0x80, 4);
        Word(bytes, 0x82, 0x800A);
        Word(bytes, 0x84, 3);
        NameInfo(bytes, 0x8A, 0x100, 2, 0x1234, 0x8007);
        NameInfo(bytes, 0x96, 0x200, 3, 0x0040, 0x8007);
        NameInfo(bytes, 0xA2, 0x300, 4, 0x0001, 0x0060);
        Word(bytes, 0xAE, 0x0050);
        Word(bytes, 0xB0, 1);
        NameInfo(bytes, 0xB6, 0x400, 5, 0x8000, 0x8009);
        // The zero TYPEINFO terminator begins at0xC2.
        bytes[0xD0] = 6;
        "CUSTOM"u8.CopyTo(bytes.AsSpan(0xD1));
        bytes[0xE0] = 5;
        "TRAIL"u8.CopyTo(bytes.AsSpan(0xE1));
        Word(bytes, 0x100, 5);
        Word(bytes, 0x102, 0); // NE zero segment size means64KiB.
        Word(bytes, 0x104, 0);
        Word(bytes, 0x108, 0x1234);
        Word(bytes, 0x10A, 19);
        Word(bytes, 0x10C, 1);
        return bytes;
    }

    /// <summary>Writes the literal fields of one complete NAMEINFO without invoking a production writer.</summary>
    /// <param name="bytes">The fixture prefix.</param>
    /// <param name="offset">The absolute table-record offset.</param>
    /// <param name="sector">The literal resource sector offset.</param>
    /// <param name="length">The literal sector-rounded length.</param>
    /// <param name="flags">The literal resource flags.</param>
    /// <param name="name">The literal numeric identifier or Pascal-name offset.</param>
    private static void NameInfo(byte[] bytes, int offset, ushort sector, ushort length, ushort flags, ushort name)
    {
        Word(bytes, offset, sector);
        Word(bytes, offset + 2, length);
        Word(bytes, offset + 4, flags);
        Word(bytes, offset + 6, name);
    }

    /// <summary>Writes one explicitly located little-endian word.</summary>
    /// <param name="bytes">The fixture prefix.</param>
    /// <param name="offset">The literal word offset.</param>
    /// <param name="value">The literal field value.</param>
    private static void Word(byte[] bytes, int offset, ushort value) =>
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(offset), value);
}
