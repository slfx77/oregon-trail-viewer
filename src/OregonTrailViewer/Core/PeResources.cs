using System.Buffers.Binary;
using System.Reflection.PortableExecutable;
using System.Text;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

/// <summary>Reads PE resource directories and captures original payloads without loading executable code.</summary>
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

    /// <summary>Reads validated resource identities and original image locations without capturing payloads.</summary>
    /// <param name="stream">The borrowed readable, seekable whole PE image, retained and serialized by its caller.</param>
    /// <param name="cancellationToken">Cancels bounded header, directory and name reads.</param>
    /// <returns>Every exact language variant in resource-directory order, independent of the input lifetime.</returns>
    /// <exception cref="InvalidDataException">A header, directory, identity or payload extent is invalid.</exception>
    /// <remarks>The incoming position and stream ownership are unchanged. No resource payload bytes are read.</remarks>
    public static IReadOnlyList<PeResourceMetadata> ReadMetadata(Stream stream,
        CancellationToken cancellationToken = default) => PeModule.ReadMetadataCore(stream, cancellationToken).Values.ToArray();

    /// <summary>Opens a PE32 or PE32+ file and validates its complete resource directory.</summary>
    /// <param name="path">The original module, closed after its resource payloads have been captured.</param>
    /// <returns>An independent resource index and payload owner.</returns>
    public static PeModule Load(string path) => Load(path, default);

    /// <summary>Opens and captures a PE module while observing the caller's cancellation token.</summary>
    /// <param name="path">The original module, closed after resource capture finishes.</param>
    /// <param name="cancellationToken">Cancels metadata reads and payload capture.</param>
    /// <returns>An independent resource index and payload owner.</returns>
    public static PeModule Load(string path, CancellationToken cancellationToken) => Load(path, null, cancellationToken);

    /// <summary>Captures a complete PE module within an optional source-session payload memory allowance.</summary>
    /// <param name="path">The original module path.</param>
    /// <param name="budget">The aggregate retained-payload allowance, or null for the existing per-store policy.</param>
    /// <param name="cancellationToken">Cancels metadata validation and bounded payload capture.</param>
    /// <returns>An independent caller-owned module after the original file is closed.</returns>
    internal static PeModule Load(string path, ResourceCaptureBudget? budget, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        PeModule? captured = null;
        try
        {
            using (var stream = File.OpenRead(path))
            {
                captured = PeModule.Parse(stream, budget, cancellationToken);
            }
            return captured;
        }
        catch (Exception failure)
        {
            if (captured is not null)
            {
                ResourceContainer.RetireFailedInput(captured, failure);
            }
            throw;
        }
    }

    /// <summary>An immutable resource index retaining type, name, and language identity.</summary>
    public sealed class PeModule : IResourceContainer
    {
        private readonly ResourcePayloadStore _payloads;
        private readonly Dictionary<ResourceEntry, PeResourceMetadata> _resources;
        private readonly Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry> _defaults;

        /// <summary>Takes the validated metadata and its independent captured resource bytes.</summary>
        /// <param name="payloads">The captured payload owner, transferred to this module.</param>
        /// <param name="resources">All original resource identities in directory order.</param>
        /// <param name="defaults">The deterministic default language for each type and name.</param>
        private PeModule(ResourcePayloadStore payloads, Dictionary<ResourceEntry, PeResourceMetadata> resources,
            Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry> defaults)
        {
            _payloads = payloads;
            _resources = resources;
            _defaults = defaults;
        }

        public ContainerFormat Format => ContainerFormat.Pe;

        /// <summary>Parses resource tables, rejecting truncated, cyclic, or incorrectly nested directories.</summary>
        /// <param name="bytes">The borrowed PE image; only resource payloads are copied into the result.</param>
        /// <returns>An independent resource index and payload owner.</returns>
        internal static PeModule Parse(byte[] bytes) => Parse(bytes, default);

        /// <summary>Parses borrowed PE bytes and captures resources under the caller's cancellation token.</summary>
        /// <param name="bytes">The borrowed PE image.</param>
        /// <param name="cancellationToken">Cancels metadata parsing and payload capture.</param>
        /// <returns>An independent resource index and payload owner.</returns>
        internal static PeModule Parse(byte[] bytes, CancellationToken cancellationToken)
        {
            ArgumentNullException.ThrowIfNull(bytes);
            cancellationToken.ThrowIfCancellationRequested();
            using var stream = new MemoryStream(bytes, false);
            return Parse(stream, cancellationToken);
        }

        /// <summary>Validates a complete borrowed PE image before capturing only its indexed resource payloads.</summary>
        /// <param name="stream">The readable, seekable whole image; its incoming position and lifetime remain caller-owned.</param>
        /// <returns>A module independent of the original stream and any later rewrite of its path.</returns>
        /// <exception cref="InvalidDataException">A PE header, resource directory, identity or payload extent is invalid.</exception>
        /// <remarks>Header and directory reads are bounded; retained metadata scales with actual resource entries and names.</remarks>
        internal static PeModule Parse(Stream stream) => Parse(stream, default);

        /// <summary>Parses and captures a borrowed PE image with cancellation checked through every bounded reader.</summary>
        /// <param name="stream">The readable, seekable whole image; position and ownership remain with the caller.</param>
        /// <param name="cancellationToken">The unchanged metadata and capture cancellation token.</param>
        /// <returns>A module independent of subsequent source mutation or disposal.</returns>
        /// <exception cref="OperationCanceledException">The caller canceled parsing or capture.</exception>
        internal static PeModule Parse(Stream stream, CancellationToken cancellationToken) =>
            Parse(stream, null, cancellationToken);

        /// <summary>Validates and captures a whole borrowed PE module within an optional aggregate memory allowance.</summary>
        /// <param name="stream">The borrowed image; its incoming position and lifetime remain caller-owned.</param>
        /// <param name="budget">The source-session payload allowance, or null for the original policy.</param>
        /// <param name="cancellationToken">Cancels metadata parsing and payload capture.</param>
        /// <returns>An independent captured module owning any successful memory reservation.</returns>
        internal static PeModule Parse(Stream stream, ResourceCaptureBudget? budget, CancellationToken cancellationToken) =>
            ParseCore(stream, null, budget, cancellationToken);

        /// <summary>Validates all PE metadata and captures only one resolved language variant.</summary>
        /// <param name="input">The borrowed whole image; its incoming position and ownership remain unchanged.</param>
        /// <param name="entry">The exact resource identity, or its established neutral/lowest-language default.</param>
        /// <param name="cancellationToken">Cancels metadata parsing, selected capture, and cursor admission.</param>
        /// <returns>An independent owning stream whose cursor retires before its captured payload.</returns>
        internal static Stream OpenRead(Stream input, ResourceEntry entry, CancellationToken cancellationToken = default) =>
            ResourceContainer.OpenCaptured(ParseCore(input, entry, null, cancellationToken), entry, cancellationToken);

        /// <summary>Shares complete metadata validation between full-module and selected-resource capture.</summary>
        /// <param name="stream">The borrowed whole image, retained and serialized by its caller.</param>
        /// <param name="selectedEntry">The sole resource to capture, or null to capture all indexed resources.</param>
        /// <param name="budget">The optional aggregate allowance used by complete-module capture.</param>
        /// <param name="cancellationToken">The unchanged metadata and capture cancellation token.</param>
        /// <returns>A private module containing the requested independent payload capture.</returns>
        private static PeModule ParseCore(Stream stream, ResourceEntry? selectedEntry, ResourceCaptureBudget? budget,
            CancellationToken cancellationToken)
        {
            ArgumentNullException.ThrowIfNull(stream);
            cancellationToken.ThrowIfCancellationRequested();
            try
            {
                var resources = ReadMetadataCore(stream, cancellationToken);
                var defaults = new Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry>();
                foreach (var entry in resources.Keys.OrderBy(e => e.LanguageId))
                {
                    cancellationToken.ThrowIfCancellationRequested();
                    defaults.TryAdd((entry.Type, entry.Name), entry);
                }
                cancellationToken.ThrowIfCancellationRequested();
                var payloads = CapturePayloads(stream, selectedEntry, resources, defaults, budget, cancellationToken);
                try
                {
                    cancellationToken.ThrowIfCancellationRequested();
                    return new PeModule(payloads, resources, defaults);
                }
                catch (Exception failure)
                {
                    ResourceContainer.RetireFailedInput(payloads, failure);
                    throw;
                }
            }
            catch (Exception ex) when (ex is BadImageFormatException or OverflowException or ArgumentOutOfRangeException)
            {
                throw new InvalidDataException("Invalid PE resource structure.", ex);
            }
        }

        /// <summary>Validates complete resource metadata for capture and metadata-only consumers through one traversal.</summary>
        /// <param name="stream">The borrowed whole image; position and ownership remain caller-controlled.</param>
        /// <param name="cancellationToken">Cancels each bounded metadata reader.</param>
        /// <returns>The exact resource identities, data RVAs and validated original payload ranges.</returns>
        /// <exception cref="InvalidDataException">A PE header, directory, identity or payload range is invalid.</exception>
        internal static Dictionary<ResourceEntry, PeResourceMetadata> ReadMetadataCore(Stream stream,
            CancellationToken cancellationToken)
        {
            ArgumentNullException.ThrowIfNull(stream);
            cancellationToken.ThrowIfCancellationRequested();
            try
            {
                using var image = new BorrowedReadOnlyRangeStream(stream, 0, stream.Length, cancellationToken);
                var metadata = new BorrowedBinaryReader(image, cancellationToken);
                // PEReader uses an int-sized image view; resource validation uses the full original extent.
                using var headersInput = new BorrowedReadOnlyRangeStream(stream, 0, Math.Min(image.Length, int.MaxValue),
                    cancellationToken);
                using var reader = new PEReader(headersInput, PEStreamOptions.LeaveOpen);
                var headers = reader.PEHeaders;
                var header = headers.PEHeader ?? throw new InvalidDataException("Missing PE optional header.");
                var resources = new Dictionary<ResourceEntry, PeResourceMetadata>();
                var directory = header.ResourceTableDirectory;
                if (directory.RelativeVirtualAddress != 0 && directory.Size != 0)
                {
                    if (directory.Size < 16) throw new InvalidDataException("Truncated PE resource directory.");
                    var root = MapRva((uint)directory.RelativeVirtualAddress, directory.Size, headers, metadata.Length);
                    ReadDirectory(metadata.Slice(root, directory.Size), 0, [], headers, metadata.Length, [], resources);
                }
                cancellationToken.ThrowIfCancellationRequested();
                return resources;
            }
            catch (Exception ex) when (ex is BadImageFormatException or OverflowException or ArgumentOutOfRangeException)
            {
                throw new InvalidDataException("Invalid PE resource structure.", ex);
            }
        }

        /// <summary>Captures all payloads or only the selected range after complete metadata validation.</summary>
        /// <param name="input">The borrowed original image.</param>
        /// <param name="selectedEntry">The sole requested identity, or null for full-module capture.</param>
        /// <param name="resources">The complete validated resource index.</param>
        /// <param name="defaults">The established default language for each type and name.</param>
        /// <param name="budget">The optional aggregate allowance for complete-module capture.</param>
        /// <param name="cancellationToken">Cancels selected resolution and bounded payload capture.</param>
        /// <returns>An independent owner of the requested payload ranges.</returns>
        private static ResourcePayloadStore CapturePayloads(Stream input, ResourceEntry? selectedEntry,
            Dictionary<ResourceEntry, PeResourceMetadata> resources,
            Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry> defaults, ResourceCaptureBudget? budget,
            CancellationToken cancellationToken)
        {
            if (selectedEntry is not { } entry)
            {
                return ResourcePayloadStore.Capture(input,
                    resources.Values.Select(location => (location.RawOffset, (long)location.SizeBytes)), budget, cancellationToken);
            }
            if (!TryResolve(resources, defaults, entry, out var location))
            {
                throw new InvalidOperationException($"Resource not found: {entry}.");
            }
            return ResourcePayloadStore.Capture(input, [(location.RawOffset, (long)location.SizeBytes)], cancellationToken);
        }

        /// <summary>Returns every language variant in resource-directory order.</summary>
        public IReadOnlyList<ResourceEntry> EnumerateResources() => _resources.Keys.ToArray();

        /// <summary>Loads the neutral language, or the lowest language ID if neutral is absent.</summary>
        public byte[] LoadResource(ushort typeId, ushort nameId) => LoadResourceBytesById(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));

        public uint GetResourceSize(ushort typeId, ushort nameId) => GetResourceSize(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));

        public uint GetResourceSize(ResourceEntry entry) => TryResolve(entry, out var location) ? (uint)location.SizeBytes : 0;

        public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes) => LoadResourcePreview(
            new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)), maxBytes);

        public byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes)
        {
            if (maxBytes <= 0 || !TryResolve(entry, out var location)) return [];
            return _payloads.Read(location.RawOffset, Math.Min(maxBytes, location.SizeBytes));
        }

        /// <summary>Loads one exact language variant; omitted language selects the deterministic default.</summary>
        public byte[] LoadResourceBytesById(ResourceEntry entry)
        {
            if (!TryResolve(entry, out var location)) throw new InvalidOperationException($"Resource not found: {entry}.");
            return _payloads.Read(location.RawOffset, location.SizeBytes);
        }

        /// <summary>Opens an independent cursor for an exact language or the established neutral/lowest default.</summary>
        /// <param name="entry">The original type, name, and optional language identity.</param>
        /// <param name="cancellationToken">Cancels cursor admission; subsequent reads accept their own tokens.</param>
        /// <returns>A read-only cursor borrowing this module's captured payload storage.</returns>
        /// <remarks>The caller must retain this module until the returned cursor is closed.</remarks>
        public Stream OpenResourceRead(ResourceEntry entry, CancellationToken cancellationToken = default)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (!TryResolve(entry, out var location)) throw new InvalidOperationException($"Resource not found: {entry}.");
            return _payloads.OpenRead(location.RawOffset, location.SizeBytes, cancellationToken);
        }

        /// <summary>Releases the independent captured payload storage without touching the original input.</summary>
        public void Dispose() => _payloads.Dispose();

        /// <summary>Resolves an explicit language or the same deterministic neutral/lowest-language default.</summary>
        /// <param name="entry">The original type, name and optional language identity.</param>
        /// <param name="location">The original image offset and byte length when found.</param>
        /// <returns>Whether the indexed resource exists.</returns>
        private bool TryResolve(ResourceEntry entry, out PeResourceMetadata location) =>
            TryResolve(_resources, _defaults, entry, out location);

        /// <summary>Resolves one identity identically for selected capture and already captured modules.</summary>
        /// <param name="resources">The complete original resource index.</param>
        /// <param name="defaults">The deterministic default languages.</param>
        /// <param name="entry">The original type, name, and optional language identity.</param>
        /// <param name="location">The original payload range when found.</param>
        /// <returns>Whether the requested resource exists.</returns>
        private static bool TryResolve(Dictionary<ResourceEntry, PeResourceMetadata> resources,
            Dictionary<(ResourceId Type, ResourceId Name), ResourceEntry> defaults, ResourceEntry entry,
            out PeResourceMetadata location)
        {
            if (entry.LanguageId is null && defaults.TryGetValue((entry.Type, entry.Name), out var selected))
            {
                entry = selected;
            }
            return resources.TryGetValue(entry, out location);
        }

        /// <summary>Reads fixed-size metadata rows while preserving directory order and duplicate/cycle rejection.</summary>
        /// <param name="directory">The bounded original resource-directory extent.</param>
        /// <param name="relative">The current table offset within that extent.</param>
        /// <param name="path">The original type and name ancestors.</param>
        /// <param name="headers">The parsed section mappings.</param>
        /// <param name="fileLength">The full original image extent.</param>
        /// <param name="visited">Directory offsets already visited across the complete tree.</param>
        /// <param name="resources">The original resource identities and validated payload ranges.</param>
        private static void ReadDirectory(BorrowedBinaryReader directory, int relative, IReadOnlyList<ResourceId> path,
            PEHeaders headers, long fileLength, HashSet<int> visited,
            Dictionary<ResourceEntry, PeResourceMetadata> resources)
        {
            if (path.Count > 2 || !visited.Add(relative)) throw new InvalidDataException("Cyclic or nested PE resource directory.");
            Span<byte> table = stackalloc byte[16];
            Slice(directory, relative, table.Length).Read(0, table);
            var count = BinaryPrimitives.ReadUInt16LittleEndian(table[12..]) + BinaryPrimitives.ReadUInt16LittleEndian(table[14..]);
            var entries = checked(relative + 16);
            _ = Slice(directory, entries, checked(count * 8));
            Span<byte> row = stackalloc byte[8];
            Span<byte> data = stackalloc byte[16];
            for (var i = 0; i < count; i++)
            {
                Slice(directory, checked(entries + i * 8), row.Length).Read(0, row);
                var token = ReadToken(directory, BinaryPrimitives.ReadUInt32LittleEndian(row));
                var target = BinaryPrimitives.ReadUInt32LittleEndian(row[4..]);
                if ((target & 0x80000000u) != 0)
                {
                    if (path.Count == 2) throw new InvalidDataException("Language entry points to a directory.");
                    ReadDirectory(directory, checked((int)(target & 0x7fffffffu)), [.. path, token], headers,
                        fileLength, visited, resources);
                    continue;
                }
                if (path.Count != 2 || token.IsName) throw new InvalidDataException("Invalid PE resource language entry.");
                Slice(directory, checked((int)target), data.Length).Read(0, data);
                var rva = BinaryPrimitives.ReadUInt32LittleEndian(data);
                var size = checked((int)BinaryPrimitives.ReadUInt32LittleEndian(data[4..]));
                var offset = MapRva(rva, size, headers, fileLength);
                var entry = new ResourceEntry(path[0], path[1], token.Id);
                if (!resources.TryAdd(entry, new PeResourceMetadata(entry, rva, offset, size)))
                    throw new InvalidDataException("Duplicate PE resource identity.");
            }
        }

        /// <summary>Reads numeric identities or one length-prefixed UTF-16 name using its original decoding policy.</summary>
        /// <param name="directory">The bounded original resource directory.</param>
        /// <param name="raw">The original numeric ID or high-bit-tagged string offset.</param>
        /// <returns>The unchanged numeric or named identity.</returns>
        private static ResourceId ReadToken(BorrowedBinaryReader directory, uint raw)
        {
            if ((raw & 0x80000000u) == 0)
            {
                if (raw > ushort.MaxValue) throw new InvalidDataException("Resource ID exceeds 16 bits.");
                return ResourceId.FromId((ushort)raw);
            }
            var offset = checked((int)(raw & 0x7fffffffu));
            Span<byte> size = stackalloc byte[2];
            Slice(directory, offset, size.Length).Read(0, size);
            var count = BinaryPrimitives.ReadUInt16LittleEndian(size);
            var text = Slice(directory, checked(offset + 2), count * 2);
            var bytes = new byte[count * 2]; // A PE name is bounded by its original 16-bit character count.
            text.Read(0, bytes);
            return ResourceId.FromName(Encoding.Unicode.GetString(bytes));
        }

        /// <summary>Validates a metadata range with the original malformed-directory failure before reading it.</summary>
        /// <param name="directory">The bounded original resource directory.</param>
        /// <param name="offset">The original directory-relative byte offset.</param>
        /// <param name="count">The required metadata byte count.</param>
        /// <returns>A borrowed range without reading or allocating the requested extent.</returns>
        private static BorrowedBinaryReader Slice(BorrowedBinaryReader directory, int offset, int count)
        {
            if (offset < 0 || count < 0 || offset > directory.Length - count) throw new InvalidDataException("Resource directory extends beyond its declared bounds.");
            return directory.Slice(offset, count);
        }

        /// <summary>Maps a resource RVA only into a complete file-backed section range.</summary>
        /// <param name="rva">The original virtual resource address.</param>
        /// <param name="count">The validated nonnegative metadata or payload length.</param>
        /// <param name="headers">The original PE section headers.</param>
        /// <param name="fileLength">The complete original stream extent.</param>
        /// <returns>The original absolute file offset without narrowing to a whole-file array index.</returns>
        private static long MapRva(uint rva, int count, PEHeaders headers, long fileLength)
        {
            foreach (var section in headers.SectionHeaders)
            {
                var delta = (long)rva - section.VirtualAddress;
                if (delta < 0 || delta > (long)section.SizeOfRawData - count) continue;
                var offset = (long)section.PointerToRawData + delta;
                if (offset < 0 || offset > fileLength - count) break;
                return offset;
            }
            throw new InvalidDataException("Resource RVA is outside file-backed PE sections.");
        }
    }
}
