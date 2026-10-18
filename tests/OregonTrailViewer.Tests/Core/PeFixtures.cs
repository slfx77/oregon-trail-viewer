using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Builds PE files containing synthetic resource trees without copyrighted game fixtures.</summary>
internal static class PeFixtures
{
    internal const int ResourceOffset = 0x200;
    internal const int ResourceRva = 0x1000;

    /// <summary>Builds the original tiny PE layout or an explicitly bounded larger resource section.</summary>
    /// <param name="resources">The exact original resource identities and payload bytes.</param>
    /// <param name="pe64">Whether to write the existing PE32+ optional-header layout.</param>
    /// <param name="capacity">The file capacity; the default preserves every byte of the original fixture layout.</param>
    /// <returns>A synthetic PE image containing the requested resources without loading executable code.</returns>
    /// <exception cref="ArgumentOutOfRangeException">The capacity is outside 16 KiB through 1 MiB or is not file-aligned.</exception>
    internal static byte[] Build(IReadOnlyList<(ResourceEntry Entry, byte[] Bytes)> resources, bool pe64 = false,
        int capacity = 0x4000)
    {
        if (capacity is < 0x4000 or > 0x100000 || capacity % 0x200 != 0)
        {
            throw new ArgumentOutOfRangeException(nameof(capacity), "Fixture capacity must be file-aligned and between 16 KiB and 1 MiB.");
        }
        var resourceSize = capacity == 0x4000 ? 0x3000 : capacity - ResourceOffset;
        var imageSize = capacity == 0x4000 ? 0x5000 : (ResourceRva + resourceSize + 0xfff) & ~0xfff;
        var bytes = new byte[capacity];
        bytes[0] = (byte)'M'; bytes[1] = (byte)'Z';
        U32(bytes, 0x3c, 0x80);
        bytes[0x80] = (byte)'P'; bytes[0x81] = (byte)'E';
        U16(bytes, 0x84, pe64 ? (ushort)0x8664 : (ushort)0x14c);
        U16(bytes, 0x86, 1);
        var optionalSize = pe64 ? 240 : 224;
        U16(bytes, 0x94, (ushort)optionalSize);
        var optional = 0x98;
        U16(bytes, optional, pe64 ? (ushort)0x20b : (ushort)0x10b);
        U32(bytes, optional + 32, 0x1000);
        U32(bytes, optional + 36, 0x200);
        U32(bytes, optional + 56, (uint)imageSize);
        U32(bytes, optional + 60, 0x200);
        U32(bytes, optional + (pe64 ? 108 : 92), 16);
        var directories = optional + (pe64 ? 112 : 96);
        U32(bytes, directories + 16, ResourceRva);
        U32(bytes, directories + 20, (uint)resourceSize);
        var section = optional + optionalSize;
        Encoding.ASCII.GetBytes(".rsrc").CopyTo(bytes, section);
        U32(bytes, section + 8, (uint)resourceSize);
        U32(bytes, section + 12, ResourceRva);
        U32(bytes, section + 16, (uint)resourceSize);
        U32(bytes, section + 20, ResourceOffset);

        var cursor = 0;
        int Allocate(int count) { var offset = cursor; cursor += count; return offset; }
        uint Token(ResourceId token)
        {
            if (!token.IsName) return token.Id;
            var text = Encoding.Unicode.GetBytes(token.Name!);
            var relative = Allocate(text.Length + 2);
            U16(bytes, ResourceOffset + relative, (ushort)(text.Length / 2));
            text.CopyTo(bytes, ResourceOffset + relative + 2);
            return (uint)relative | 0x80000000u;
        }
        int Directory(IReadOnlyList<(ResourceEntry Entry, byte[] Bytes)> items, int depth)
        {
            ResourceId Key(ResourceEntry e) => depth switch { 0 => e.Type, 1 => e.Name, _ => ResourceId.FromId(e.LanguageId ?? 0) };
            var groups = items.GroupBy(r => Key(r.Entry)).OrderByDescending(g => g.Key.IsName).ThenBy(g => g.Key.ToString(), StringComparer.Ordinal).ToArray();
            var relative = Allocate(16 + groups.Length * 8);
            U16(bytes, ResourceOffset + relative + 12, (ushort)groups.Count(g => g.Key.IsName));
            U16(bytes, ResourceOffset + relative + 14, (ushort)groups.Count(g => !g.Key.IsName));
            for (var index = 0; index < groups.Length; index++)
            {
                var entry = ResourceOffset + relative + 16 + index * 8;
                U32(bytes, entry, Token(groups[index].Key));
                if (depth < 2) U32(bytes, entry + 4, (uint)Directory(groups[index].ToArray(), depth + 1) | 0x80000000u);
                else
                {
                    var dataEntry = Allocate(16);
                    var payload = groups[index].Single().Bytes;
                    var data = Allocate(payload.Length);
                    U32(bytes, entry + 4, (uint)dataEntry);
                    U32(bytes, ResourceOffset + dataEntry, (uint)(ResourceRva + data));
                    U32(bytes, ResourceOffset + dataEntry + 4, (uint)payload.Length);
                    payload.CopyTo(bytes, ResourceOffset + data);
                }
            }
            return relative;
        }
        Directory(resources, 0);
        return bytes;
    }

    internal static void U32(byte[] bytes, int offset, uint value) => BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(offset), value);
    private static void U16(byte[] bytes, int offset, ushort value) => BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(offset), value);
}
