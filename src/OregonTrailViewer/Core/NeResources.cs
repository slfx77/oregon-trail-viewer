using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core;

/// <summary>
///     Pure-managed reader for 16-bit NE (New Executable) resource tables.
///     <c>LoadLibraryExW</c> on modern Windows cannot load NE modules, so we
///     parse the file bytes directly: MZ header → e_lfanew → NE header →
///     ne_rsrctab → TYPEINFO/NAMEINFO records. Actual resource bytes live at
///     <c>rnOffset &lt;&lt; rscAlignShift</c> (the shift is the u16 at the
///     start of the resource table — NOT the <c>ne_align</c> header field,
///     which lies in the Oregon Trail binaries).
/// </summary>
public static class NeResources
{
    public static NeModule Load(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var bytes = File.ReadAllBytes(path);
        return NeModule.Parse(bytes, path);
    }

    public sealed class NeModule : IResourceContainer
    {
        private readonly byte[] _bytes;
        private readonly Dictionary<(ushort Type, ushort Name), NeResource> _index;
        private readonly IReadOnlyList<ResourceEntry> _entries;

        private NeModule(
            byte[] bytes,
            Dictionary<(ushort Type, ushort Name), NeResource> index,
            IReadOnlyList<ResourceEntry> entries)
        {
            _bytes = bytes;
            _index = index;
            _entries = entries;
        }

        public ContainerFormat Format => ContainerFormat.Ne;

        public void Dispose() { }

        public IReadOnlyList<ResourceEntry> EnumerateResources() => _entries;

        public byte[] LoadResource(ushort typeId, ushort nameId)
        {
            if (!_index.TryGetValue((typeId, nameId), out var res))
            {
                throw new InvalidOperationException(
                    $"Resource not found type=0x{typeId:X4} name=0x{nameId:X4}");
            }

            return CopyResourceBytes(res, (int)res.Length);
        }

        public uint GetResourceSize(ushort typeId, ushort nameId)
        {
            return _index.TryGetValue((typeId, nameId), out var res) ? res.Length : 0u;
        }

        public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes)
        {
            if (maxBytes <= 0) return [];
            if (!_index.TryGetValue((typeId, nameId), out var res)) return [];
            var count = Math.Min(maxBytes, (int)res.Length);
            return count <= 0 ? [] : CopyResourceBytes(res, count);
        }

        public byte[] LoadResourceBytesById(ResourceEntry entry)
        {
            if (entry.Type.IsName || entry.Name.IsName)
            {
                throw new NotSupportedException("Named resource types/names are not supported here");
            }

            return LoadResource(entry.Type.Id, entry.Name.Id);
        }

        private byte[] CopyResourceBytes(NeResource res, int count)
        {
            if (res.Offset > (ulong)_bytes.Length || res.Offset + (ulong)count > (ulong)_bytes.Length)
            {
                throw new InvalidDataException(
                    $"Resource at offset 0x{res.Offset:X} extends past end of file");
            }

            var bytes = new byte[count];
            Array.Copy(_bytes, (long)res.Offset, bytes, 0, count);
            return bytes;
        }

        internal static NeModule Parse(byte[] bytes, string path)
        {
            if (bytes.Length < 0x40)
            {
                throw new InvalidDataException($"'{path}' is too small to be an NE binary");
            }

            if (bytes[0] != (byte)'M' || bytes[1] != (byte)'Z')
            {
                throw new InvalidDataException($"'{path}' lacks an MZ DOS header");
            }

            var neHeader = BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(0x3C));
            if (neHeader <= 0 || neHeader + 0x40 > bytes.Length)
            {
                throw new InvalidDataException($"'{path}' has an invalid e_lfanew offset");
            }

            if (bytes[neHeader] != (byte)'N' || bytes[neHeader + 1] != (byte)'E')
            {
                throw new InvalidDataException($"'{path}' is not an NE binary (missing NE signature)");
            }

            var rsrcOffset = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(neHeader + 0x24));
            var rsrcAbs = neHeader + rsrcOffset;
            if (rsrcOffset == 0 || rsrcAbs + 2 > bytes.Length)
            {
                // No resource table.
                return new NeModule(bytes,
                    new Dictionary<(ushort, ushort), NeResource>(),
                    []);
            }

            var reader = new NeResourceReader(bytes, rsrcAbs);
            return new NeModule(bytes, reader.Index, reader.Entries);
        }
    }

    private sealed class NeResourceReader
    {
        internal readonly Dictionary<(ushort Type, ushort Name), NeResource> Index = new();
        internal readonly List<ResourceEntry> Entries = new();

        internal NeResourceReader(byte[] bytes, int resourceTableOffset)
        {
            var shift = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(resourceTableOffset));
            var cursor = resourceTableOffset + 2;
            while (cursor + 8 <= bytes.Length)
            {
                var rtTypeRaw = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor));
                if (rtTypeRaw == 0) break;
                var count = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor + 2));
                // cursor + 4..8 is rtReserved (u32), ignored.
                var typeId = ResolveId(bytes, rtTypeRaw, resourceTableOffset);
                cursor += 8;
                cursor = ReadNameInfos(bytes, cursor, count, shift, typeId, resourceTableOffset);
                if (cursor < 0) break;
            }
        }

        private int ReadNameInfos(
            byte[] bytes, int cursor, int count, int shift, ResourceId typeId, int resourceTableOffset)
        {
            const int NameInfoBytes = 12;
            for (var i = 0; i < count; i++)
            {
                if (cursor + NameInfoBytes > bytes.Length) return -1;
                var rnOffset = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor));
                var rnLength = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor + 2));
                var rnFlags = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor + 4));
                var rnIdRaw = BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(cursor + 6));
                cursor += NameInfoBytes;

                var nameId = ResolveId(bytes, rnIdRaw, resourceTableOffset);
                var absOffset = (uint)rnOffset << shift;
                var absLength = (uint)rnLength << shift;

                Entries.Add(new ResourceEntry(typeId, nameId));
                if (!typeId.IsName && !nameId.IsName)
                {
                    Index[(typeId.Id, nameId.Id)] = new NeResource(absOffset, absLength, rnFlags);
                }
            }

            return cursor;
        }

        private static ResourceId ResolveId(byte[] bytes, ushort raw, int resourceTableOffset)
        {
            // High bit set → integer id in the low 15 bits.
            if ((raw & 0x8000) != 0)
            {
                return ResourceId.FromId((ushort)(raw & 0x7FFF));
            }

            // Otherwise 'raw' is a byte offset from the start of the resource
            // table to a Pascal string (u8 length + ASCII bytes).
            var stringOffset = resourceTableOffset + raw;
            if (stringOffset <= 0 || stringOffset >= bytes.Length)
            {
                return ResourceId.FromName(string.Empty);
            }

            int length = bytes[stringOffset];
            if (length == 0 || stringOffset + 1 + length > bytes.Length)
            {
                return ResourceId.FromName(string.Empty);
            }

            var name = Encoding.ASCII.GetString(bytes, stringOffset + 1, length);
            return ResourceId.FromName(name);
        }
    }

    private sealed record NeResource(uint Offset, uint Length, ushort Flags);
}
