using System.Buffers.Binary;
using System.Reflection.PortableExecutable;
using System.Text;

namespace OregonTrailViewer.Core;

/// <summary>Reads PE resource directories from file bytes without loading executable code.</summary>
public static class PeResources
{
    public const ushort RtRcData = 10;
    public const ushort RtString = 6;
    public const ushort RtBitmap = 2;
    public const ushort RtCursor = 1;
    public const ushort RtIcon = 3;
    public const ushort RtGroupCursor = 12;
    public const ushort RtGroupIcon = 14;
    public const ushort PositionedBitmapType = 0x07d2;
    public const ushort PaletteType = 0x07d8;
    public const ushort DefaultPaletteId = 0x0258;

    /// <summary>Opens a PE32 or PE32+ file and validates its complete resource directory.</summary>
    public static PeModule Load(string path) => PeModule.Parse(File.ReadAllBytes(path));

    /// <summary>An immutable resource index retaining type, name, and language identity.</summary>
    public sealed class PeModule : IResourceContainer
    {
        private readonly byte[] _bytes;
        private readonly Dictionary<ResourceEntry, (int Offset, int Length)> _resources = [];
        private readonly Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry> _defaults = [];

        private PeModule(byte[] bytes) => _bytes = bytes;

        public ContainerFormat Format => ContainerFormat.Pe;

        /// <summary>Parses resource tables, rejecting truncated, cyclic, or incorrectly nested directories.</summary>
        internal static PeModule Parse(byte[] bytes)
        {
            ArgumentNullException.ThrowIfNull(bytes);
            try
            {
                using var stream = new MemoryStream(bytes, false);
                using var reader = new PEReader(stream);
                var headers = reader.PEHeaders;
                var header = headers.PEHeader ?? throw new InvalidDataException("Missing PE optional header.");
                var module = new PeModule(bytes);
                var directory = header.ResourceTableDirectory;
                if (directory.RelativeVirtualAddress == 0 || directory.Size == 0) return module;
                if (directory.Size < 16) throw new InvalidDataException("Truncated PE resource directory.");

                var root = MapRva((uint)directory.RelativeVirtualAddress, directory.Size, headers, bytes.Length);
                var visited = new HashSet<int>();
                module.ReadDirectory(root, directory.Size, 0, [], headers, visited);
                foreach (var entry in module._resources.Keys.OrderBy(e => e.LanguageId))
                    module._defaults.TryAdd((entry.Type, entry.Name), entry);
                return module;
            }
            catch (Exception ex) when (ex is BadImageFormatException or OverflowException or ArgumentOutOfRangeException)
            {
                throw new InvalidDataException("Invalid PE resource structure.", ex);
            }
        }

        /// <summary>Returns every language variant in resource-directory order.</summary>
        public IReadOnlyList<ResourceEntry> EnumerateResources() => _resources.Keys.ToArray();

        /// <summary>Loads the neutral language, or the lowest language ID if neutral is absent.</summary>
        public byte[] LoadResource(ushort typeId, ushort nameId) => LoadResourceBytesById(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));

        public uint GetResourceSize(ushort typeId, ushort nameId) => GetResourceSize(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));

        public uint GetResourceSize(ResourceEntry entry) => TryResolve(entry, out var location) ? (uint)location.Length : 0;

        public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes) => LoadResourcePreview(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)), maxBytes);

        public byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes)
        {
            if (maxBytes <= 0 || !TryResolve(entry, out var location)) return [];
            return _bytes.AsSpan(location.Offset, Math.Min(maxBytes, location.Length)).ToArray();
        }

        /// <summary>Loads one exact language variant; omitted language selects the deterministic default.</summary>
        public byte[] LoadResourceBytesById(ResourceEntry entry)
        {
            if (!TryResolve(entry, out var location)) throw new InvalidOperationException($"Resource not found: {entry}.");
            return _bytes.AsSpan(location.Offset, location.Length).ToArray();
        }

        /// <summary>Releases no unmanaged resources.</summary>
        public void Dispose() { }

        private bool TryResolve(ResourceEntry entry, out (int Offset, int Length) location)
        {
            if (entry.LanguageId is null && _defaults.TryGetValue((entry.Type, entry.Name), out var selected)) entry = selected;
            return _resources.TryGetValue(entry, out location);
        }

        private void ReadDirectory(int root, int length, int relative, IReadOnlyList<ResourceId> path,
            PEHeaders headers, HashSet<int> visited)
        {
            if (path.Count > 2 || !visited.Add(relative)) throw new InvalidDataException("Cyclic or nested PE resource directory.");
            var table = Slice(root, length, relative, 16);
            var count = BinaryPrimitives.ReadUInt16LittleEndian(table[12..]) + BinaryPrimitives.ReadUInt16LittleEndian(table[14..]);
            var entries = checked(relative + 16);
            _ = Slice(root, length, entries, checked(count * 8));
            for (var i = 0; i < count; i++)
            {
                var row = Slice(root, length, checked(entries + i * 8), 8);
                var token = ReadToken(root, length, BinaryPrimitives.ReadUInt32LittleEndian(row));
                var target = BinaryPrimitives.ReadUInt32LittleEndian(row[4..]);
                if ((target & 0x80000000u) != 0)
                {
                    if (path.Count == 2) throw new InvalidDataException("Language entry points to a directory.");
                    ReadDirectory(root, length, checked((int)(target & 0x7fffffffu)), [.. path, token], headers, visited);
                    continue;
                }
                if (path.Count != 2 || token.IsName) throw new InvalidDataException("Invalid PE resource language entry.");
                var data = Slice(root, length, checked((int)target), 16);
                var rva = BinaryPrimitives.ReadUInt32LittleEndian(data);
                var size = checked((int)BinaryPrimitives.ReadUInt32LittleEndian(data[4..]));
                var offset = MapRva(rva, size, headers, _bytes.Length);
                if (!_resources.TryAdd(new ResourceEntry(path[0], path[1], token.Id), (offset, size)))
                    throw new InvalidDataException("Duplicate PE resource identity.");
            }
        }

        private ResourceId ReadToken(int root, int length, uint raw)
        {
            if ((raw & 0x80000000u) == 0)
            {
                if (raw > ushort.MaxValue) throw new InvalidDataException("Resource ID exceeds 16 bits.");
                return ResourceId.FromId((ushort)raw);
            }
            var offset = checked((int)(raw & 0x7fffffffu));
            var count = BinaryPrimitives.ReadUInt16LittleEndian(Slice(root, length, offset, 2));
            return ResourceId.FromName(Encoding.Unicode.GetString(Slice(root, length, checked(offset + 2), count * 2)));
        }

        private ReadOnlySpan<byte> Slice(int root, int length, int offset, int count)
        {
            if (offset < 0 || count < 0 || offset > length - count) throw new InvalidDataException("Resource directory extends beyond its declared bounds.");
            return _bytes.AsSpan(checked(root + offset), count);
        }

        private static int MapRva(uint rva, int count, PEHeaders headers, int fileLength)
        {
            foreach (var section in headers.SectionHeaders)
            {
                var delta = (long)rva - section.VirtualAddress;
                if (delta < 0 || delta > (long)section.SizeOfRawData - count) continue;
                var offset = (long)section.PointerToRawData + delta;
                if (offset < 0 || offset > (long)fileLength - count) break;
                return checked((int)offset);
            }
            throw new InvalidDataException("Resource RVA is outside file-backed PE sections.");
        }
    }
}
