using System.Buffers.Binary;
using System.Text;
using Slfx77.Multitool.Core.IO;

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
    /// <summary>Reads every original NE resource-table occurrence without capturing or validating payload bytes.</summary>
    /// <param name="input">The borrowed readable, seekable whole module; its position and lifetime remain unchanged.</param>
    /// <param name="cancellationToken">Cancels bounded metadata reads using the caller's original token.</param>
    /// <returns>Table-order numeric and named identities, including duplicates and their declared sector-rounded locations.</returns>
    /// <remarks>Payload overruns retain the module reader's deferred validation policy.</remarks>
    /// <exception cref="InvalidDataException">The existing complete MZ/NE header admission fails.</exception>
    /// <exception cref="OperationCanceledException">The caller cancels before metadata publication.</exception>
    public static IReadOnlyList<NeResourceMetadata> ReadMetadata(Stream input,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        using var source = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
        var reader = new BorrowedBinaryReader(source, cancellationToken);
        var metadata = new List<NeResourceMetadata>();
        _ = ReadResourceTable(reader, "NE stream", metadata);
        cancellationToken.ThrowIfCancellationRequested();
        return metadata;
    }

    /// <summary>Shares the module reader's existing header and permissive resource-table grammar with metadata-only callers.</summary>
    /// <param name="reader">The borrowed whole-module reader, including its original cancellation token.</param>
    /// <param name="path">The source label used in established module diagnostics.</param>
    /// <param name="metadata">An optional location sink; absent for the existing payload-capture path.</param>
    /// <returns>The parsed table, or null when no resource table is declared or its alignment word is absent.</returns>
    private static NeResourceReader? ReadResourceTable(BorrowedBinaryReader reader, string path,
        ICollection<NeResourceMetadata>? metadata = null)
    {
        if (reader.Length < 0x40)
        {
            throw new InvalidDataException($"'{path}' is too small to be an NE binary");
        }

        Span<byte> header = stackalloc byte[0x40];
        reader.Read(0, header);
        if (header[0] != (byte)'M' || header[1] != (byte)'Z')
        {
            throw new InvalidDataException($"'{path}' lacks an MZ DOS header");
        }

        var neHeader = BinaryPrimitives.ReadInt32LittleEndian(header[0x3C..]);
        if (neHeader <= 0 || neHeader > reader.Length - header.Length)
        {
            throw new InvalidDataException($"'{path}' has an invalid e_lfanew offset");
        }

        reader.Read(neHeader, header);
        if (header[0] != (byte)'N' || header[1] != (byte)'E')
        {
            throw new InvalidDataException($"'{path}' is not an NE binary (missing NE signature)");
        }

        var rsrcOffset = BinaryPrimitives.ReadUInt16LittleEndian(header[0x24..]);
        var rsrcAbs = (long)neHeader + rsrcOffset;
        return rsrcOffset != 0 && rsrcAbs <= reader.Length - 2
            ? new NeResourceReader(reader, rsrcAbs, metadata) : null;
    }

    /// <summary>Reads NE metadata and captures indexed original payloads before closing the source file.</summary>
    /// <param name="path">The original NE module path.</param>
    /// <returns>A module owning immutable resource payloads independently of the source file.</returns>
    public static NeModule Load(string path) => Load(path, default);

    /// <summary>Captures indexed NE payloads while observing the caller's metadata and copy cancellation.</summary>
    /// <param name="path">The original NE module path, closed before the module is returned.</param>
    /// <param name="cancellationToken">Cancels metadata reads and compact payload capture.</param>
    /// <returns>An independent resource index and payload owner.</returns>
    public static NeModule Load(string path, CancellationToken cancellationToken) => Load(path, null, cancellationToken);

    /// <summary>Captures a complete NE module within an optional source-session payload memory allowance.</summary>
    /// <param name="path">The original module path, retained in parser diagnostics.</param>
    /// <param name="budget">The aggregate retained-payload allowance, or null for the existing per-store policy.</param>
    /// <param name="cancellationToken">Cancels metadata parsing and bounded payload capture.</param>
    /// <returns>An independent caller-owned module after the original file is closed.</returns>
    internal static NeModule Load(string path, ResourceCaptureBudget? budget, CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        cancellationToken.ThrowIfCancellationRequested();
        NeModule? captured = null;
        try
        {
            using (var input = File.OpenRead(path))
            {
                captured = NeModule.Parse(input, path, budget, cancellationToken);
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

    /// <summary>Retains the original resource index and compact immutable payload capture for one NE module.</summary>
    public sealed class NeModule : IResourceContainer
    {
        private readonly ResourcePayloadStore _payloads;
        private readonly long _sourceLength;
        private readonly Dictionary<(ResourceId Type, ResourceId Name), NeResource> _index;
        private readonly IReadOnlyList<ResourceEntry> _entries;

        /// <summary>Accepts the completed payload capture and the parser's original resource identities.</summary>
        /// <param name="payloads">The immutable payload owner transferred to this module.</param>
        /// <param name="sourceLength">The original file extent used for deferred resource-overrun diagnostics.</param>
        /// <param name="index">The last occurrence of each numeric or named resource identity.</param>
        /// <param name="entries">All enumerated occurrences, including named resources and duplicates.</param>
        private NeModule(
            ResourcePayloadStore payloads,
            long sourceLength,
            Dictionary<(ResourceId Type, ResourceId Name), NeResource> index,
            IReadOnlyList<ResourceEntry> entries)
        {
            _payloads = payloads;
            _sourceLength = sourceLength;
            _index = index;
            _entries = entries;
        }

        /// <summary>Gets the retained module's NE format.</summary>
        public ContainerFormat Format => ContainerFormat.Ne;

        /// <summary>Releases the compact resource payload capture.</summary>
        public void Dispose() => _payloads.Dispose();

        /// <summary>Returns resource occurrences in their original table order, including duplicate and named entries.</summary>
        /// <returns>The original resource enumeration.</returns>
        public IReadOnlyList<ResourceEntry> EnumerateResources() => _entries;

        /// <summary>Copies the last indexed numeric resource, retaining its complete sector-rounded length.</summary>
        /// <param name="typeId">The numeric resource type.</param>
        /// <param name="nameId">The numeric resource name.</param>
        /// <returns>The unchanged original resource bytes, including sector padding.</returns>
        /// <exception cref="InvalidOperationException">The numeric identity was not indexed.</exception>
        /// <exception cref="InvalidDataException">The requested resource extends beyond the original file.</exception>
        public byte[] LoadResource(ushort typeId, ushort nameId)
        {
            return LoadResourceBytesById(new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));
        }

        /// <summary>Returns the declared sector-rounded size without reading or validating the payload.</summary>
        /// <param name="typeId">The numeric resource type.</param>
        /// <param name="nameId">The numeric resource name.</param>
        /// <returns>The indexed size, or zero when the identity is missing.</returns>
        public uint GetResourceSize(ushort typeId, ushort nameId)
        {
            return _index.TryGetValue((ResourceId.FromId(typeId), ResourceId.FromId(nameId)), out var res) ? res.Length : 0u;
        }

        /// <summary>Validates the declared size of an exact resource without opening the payload.</summary>
        /// <param name="entry">The resource identity returned by enumeration; NE does not distinguish languages.</param>
        /// <returns>The indexed sector-rounded size.</returns>
        public uint GetResourceSize(ResourceEntry entry)
        {
            var resource = ResolveResource(_index, entry);
            ValidateResourceRange(resource, (int)resource.Length, _sourceLength);
            return resource.Length;
        }

        /// <summary>Copies at most the requested prefix while retaining deferred full-resource range validation.</summary>
        /// <param name="typeId">The numeric resource type.</param>
        /// <param name="nameId">The numeric resource name.</param>
        /// <param name="maxBytes">The maximum prefix length.</param>
        /// <returns>The requested original prefix, or empty bytes for a missing or nonpositive request.</returns>
        public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes)
        {
            if (maxBytes <= 0) return [];
            if (!_index.TryGetValue((ResourceId.FromId(typeId), ResourceId.FromId(nameId)), out var res)) return [];
            var count = Math.Min(maxBytes, (int)res.Length);
            return count <= 0 ? [] : CopyResourceBytes(res, count);
        }

        /// <summary>Loads an exact numeric or named resource identity.</summary>
        /// <param name="entry">The resource identity returned by enumeration.</param>
        /// <returns>The complete sector-rounded resource bytes.</returns>
        public byte[] LoadResourceBytesById(ResourceEntry entry)
        {
            var res = ResolveResource(_index, entry);
            return CopyResourceBytes(res, (int)res.Length);
        }

        /// <summary>Copies a bounded prefix while retaining the exact-entry API's full extent validation.</summary>
        /// <param name="entry">The original numeric or named resource.</param>
        /// <param name="maxBytes">The maximum prefix length.</param>
        /// <returns>The requested original prefix.</returns>
        public byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes)
        {
            if (maxBytes <= 0) return [];
            var res = ResolveResource(_index, entry);
            var length = (int)res.Length;
            ValidateResourceRange(res, length, _sourceLength);
            return _payloads.Read(res.Offset, Math.Min(maxBytes, length));
        }

        /// <summary>Opens an original resource cursor after the same identity and extent checks as the full byte API.</summary>
        /// <param name="entry">The original numeric or named resource identity.</param>
        /// <param name="cancellationToken">Cancels cursor admission; subsequent reads accept their own tokens.</param>
        /// <returns>A read-only cursor borrowing this module's captured sector-rounded payload.</returns>
        /// <remarks>The caller must retain this module until the cursor is closed.</remarks>
        public Stream OpenResourceRead(ResourceEntry entry, CancellationToken cancellationToken = default)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var resource = ResolveResource(_index, entry);
            var count = (int)resource.Length;
            ValidateResourceRange(resource, count, _sourceLength);
            return _payloads.OpenRead(resource.Offset, count, cancellationToken);
        }

        /// <summary>Resolves the final occurrence of an exact identity.</summary>
        /// <param name="index">The original resource index.</param>
        /// <param name="entry">The selected resource identity; language remains irrelevant for NE.</param>
        /// <returns>The last indexed resource range.</returns>
        private static NeResource ResolveResource(Dictionary<(ResourceId Type, ResourceId Name), NeResource> index,
            ResourceEntry entry)
        {
            if (!index.TryGetValue((entry.Type, entry.Name), out var resource))
            {
                throw new InvalidOperationException($"Resource not found type={entry.Type} name={entry.Name}");
            }
            return resource;
        }

        /// <summary>Checks the original file extent before reading a clipped immutable payload capture.</summary>
        /// <param name="res">The indexed resource range.</param>
        /// <param name="count">The original requested byte count.</param>
        /// <returns>An independent copy of the captured bytes.</returns>
        /// <exception cref="InvalidDataException">The requested range extends beyond the original file.</exception>
        /// <exception cref="OverflowException">The shifted resource size exceeds the original array-length envelope.</exception>
        private byte[] CopyResourceBytes(NeResource res, int count)
        {
            ValidateResourceRange(res, count, _sourceLength);
            return _payloads.Read(res.Offset, count);
        }

        /// <summary>Preserves the original unsigned extent check and oversized-array failure before any payload access.</summary>
        /// <param name="res">The original indexed resource range.</param>
        /// <param name="count">The original requested count, including a shifted length's unchecked integer conversion.</param>
        /// <param name="sourceLength">The original complete module extent captured with its metadata.</param>
        /// <exception cref="InvalidDataException">The requested range extends beyond the original file.</exception>
        /// <exception cref="OverflowException">The requested count cannot represent the original result array length.</exception>
        private static void ValidateResourceRange(NeResource res, int count, long sourceLength)
        {
            if (res.Offset > (ulong)sourceLength || res.Offset + (ulong)count > (ulong)sourceLength)
            {
                throw new InvalidDataException(
                    $"Resource at offset 0x{res.Offset:X} extends past end of file");
            }

            // Preserve the former negative array-length failure after the original unsigned extent check.
            if (count < 0)
            {
                throw new OverflowException();
            }
        }

        /// <summary>Parses existing bytes through the same bounded metadata and payload-capture path as files.</summary>
        /// <param name="bytes">The borrowed original module bytes.</param>
        /// <param name="path">The original path used in established parser diagnostics.</param>
        /// <returns>A module independent of the borrowed array after capture completes.</returns>
        internal static NeModule Parse(byte[] bytes, string path) => Parse(bytes, path, default);

        /// <summary>Captures resources from borrowed NE bytes while observing the caller's cancellation.</summary>
        /// <param name="bytes">The original borrowed module bytes.</param>
        /// <param name="path">The original path used in parser diagnostics.</param>
        /// <param name="cancellationToken">Cancels metadata parsing and compact payload capture.</param>
        /// <returns>A module independent of the borrowed bytes after capture.</returns>
        internal static NeModule Parse(byte[] bytes, string path, CancellationToken cancellationToken)
        {
            cancellationToken.ThrowIfCancellationRequested();
            using var input = new MemoryStream(bytes, writable: false);
            return Parse(input, path, cancellationToken);
        }

        /// <summary>Parses an entire borrowed seekable module while preserving its position and ownership.</summary>
        /// <param name="input">The original module stream; offsets are absolute from its beginning.</param>
        /// <param name="path">The original path used in established parser diagnostics.</param>
        /// <returns>A module owning only captured indexed payload ranges and resource metadata.</returns>
        /// <remarks>The caller retains and serializes access to the source until capture finishes.</remarks>
        internal static NeModule Parse(Stream input, string path) => Parse(input, path, default);

        /// <summary>Parses and captures a borrowed NE module under the exact caller token without changing its position.</summary>
        /// <param name="input">The whole seekable module, retained and serialized by its caller.</param>
        /// <param name="path">The original path used in parser diagnostics.</param>
        /// <param name="cancellationToken">Cancels every bounded metadata read and payload capture.</param>
        /// <returns>An independent resource index and compact immutable payload owner.</returns>
        /// <exception cref="OperationCanceledException">The caller canceled metadata parsing or payload capture.</exception>
        internal static NeModule Parse(Stream input, string path, CancellationToken cancellationToken) =>
            Parse(input, path, null, cancellationToken);

        /// <summary>Parses and captures a whole borrowed NE module within an optional aggregate memory allowance.</summary>
        /// <param name="input">The borrowed image; its incoming position and lifetime remain caller-owned.</param>
        /// <param name="path">The original path used in established parser diagnostics.</param>
        /// <param name="budget">The source-session payload allowance, or null for the original policy.</param>
        /// <param name="cancellationToken">Cancels metadata parsing and payload capture.</param>
        /// <returns>An independent captured module owning any successful memory reservation.</returns>
        internal static NeModule Parse(Stream input, string path, ResourceCaptureBudget? budget,
            CancellationToken cancellationToken) => ParseCore(input, path, null, budget, cancellationToken);

        /// <summary>Parses the complete original NE table and captures only the final selected occurrence.</summary>
        /// <param name="input">The borrowed whole image; its incoming position and ownership remain unchanged.</param>
        /// <param name="path">The original path used in established parser diagnostics.</param>
        /// <param name="entry">The selected numeric or named identity.</param>
        /// <param name="cancellationToken">Cancels metadata parsing, selected capture, and cursor admission.</param>
        /// <returns>An independent owning stream retaining the original sector-rounded payload.</returns>
        internal static Stream OpenRead(Stream input, string path, ResourceEntry entry,
            CancellationToken cancellationToken = default) =>
            ResourceContainer.OpenCaptured(ParseCore(input, path, entry, null, cancellationToken), entry, cancellationToken);

        /// <summary>Shares the existing permissive metadata grammar between complete and selected capture.</summary>
        /// <param name="input">The borrowed whole module, retained and serialized by its caller.</param>
        /// <param name="path">The original path used in parser diagnostics.</param>
        /// <param name="selectedEntry">The sole resource to capture, or null for all indexed resources.</param>
        /// <param name="budget">The optional aggregate allowance used by complete-module capture.</param>
        /// <param name="cancellationToken">The unchanged metadata and capture cancellation token.</param>
        /// <returns>A private module containing the requested independent payload capture.</returns>
        private static NeModule ParseCore(Stream input, string path, ResourceEntry? selectedEntry, ResourceCaptureBudget? budget,
            CancellationToken cancellationToken)
        {
            ArgumentNullException.ThrowIfNull(input);
            cancellationToken.ThrowIfCancellationRequested();
            using var source = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            var reader = new BorrowedBinaryReader(source, cancellationToken);
            var resources = ReadResourceTable(reader, path);
            Dictionary<(ResourceId Type, ResourceId Name), NeResource> index = resources?.Index ?? [];
            IReadOnlyList<ResourceEntry> entries = resources is null ? [] : resources.Entries;

            cancellationToken.ThrowIfCancellationRequested();
            var payloads = CapturePayloads(input, reader.Length, index, selectedEntry, budget, cancellationToken);
            try
            {
                cancellationToken.ThrowIfCancellationRequested();
                return new NeModule(payloads, reader.Length, index, entries);
            }
            catch (Exception failure)
            {
                ResourceContainer.RetireFailedInput(payloads, failure);
                throw;
            }
        }

        /// <summary>Captures requested ranges while retaining deferred extent checks for unselected NE resources.</summary>
        /// <param name="input">The borrowed original image.</param>
        /// <param name="sourceLength">The original module extent used for selected-resource validation.</param>
        /// <param name="index">The complete parsed resource index.</param>
        /// <param name="selectedEntry">The sole selected resource, or null for full-module capture.</param>
        /// <param name="budget">The optional aggregate allowance for complete-module capture.</param>
        /// <param name="cancellationToken">Cancels bounded payload capture.</param>
        /// <returns>An independent owner of the selected payload or the complete indexed range union.</returns>
        private static ResourcePayloadStore CapturePayloads(Stream input, long sourceLength,
            Dictionary<(ResourceId Type, ResourceId Name), NeResource> index, ResourceEntry? selectedEntry,
            ResourceCaptureBudget? budget, CancellationToken cancellationToken)
        {
            if (selectedEntry is not { } entry)
            {
                return ResourcePayloadStore.Capture(input,
                    index.Values.Select(static resource => ((long)resource.Offset, (long)resource.Length)), budget, cancellationToken);
            }
            var resource = ResolveResource(index, entry);
            var count = (int)resource.Length;
            ValidateResourceRange(resource, count, sourceLength);
            return ResourcePayloadStore.Capture(input, [((long)resource.Offset, (long)count)], cancellationToken);
        }
    }

    /// <summary>Reads the original permissive NE resource-table grammar through bounded metadata buffers.</summary>
    private sealed class NeResourceReader
    {
        private readonly ICollection<NeResourceMetadata>? _metadata;
        internal readonly Dictionary<(ResourceId Type, ResourceId Name), NeResource> Index = new();
        internal readonly List<ResourceEntry> Entries = new();

        /// <summary>Enumerates table entries and indexes numeric and named identities, retaining the last duplicate.</summary>
        /// <param name="reader">The borrowed metadata reader covering the whole module.</param>
        /// <param name="resourceTableOffset">The absolute table offset relative to the NE module's beginning.</param>
        /// <param name="metadata">The metadata-only sink, or null to retain the original index and entry lists.</param>
        internal NeResourceReader(BorrowedBinaryReader reader, long resourceTableOffset,
            ICollection<NeResourceMetadata>? metadata = null)
        {
            _metadata = metadata;
            Span<byte> record = stackalloc byte[8];
            reader.Read(resourceTableOffset, record[..2]);
            var shift = BinaryPrimitives.ReadUInt16LittleEndian(record);
            var cursor = resourceTableOffset + 2;
            while (cursor <= reader.Length - record.Length)
            {
                reader.Read(cursor, record);
                var rtTypeRaw = BinaryPrimitives.ReadUInt16LittleEndian(record);
                if (rtTypeRaw == 0) break;
                var count = BinaryPrimitives.ReadUInt16LittleEndian(record[2..]);
                // cursor + 4..8 is rtReserved (u32), ignored.
                var typeId = ResolveId(reader, rtTypeRaw, resourceTableOffset);
                cursor += 8;
                cursor = ReadNameInfos(reader, cursor, count, shift, typeId, resourceTableOffset);
                if (cursor < 0) break;
            }
        }

        /// <summary>Reads complete NAMEINFO records and preserves the already parsed prefix when the table ends early.</summary>
        /// <param name="reader">The borrowed whole-module metadata reader.</param>
        /// <param name="cursor">The next absolute NAMEINFO offset.</param>
        /// <param name="count">The declared number of entries for this type.</param>
        /// <param name="shift">The original table alignment shift, retaining the existing unsigned shift behavior.</param>
        /// <param name="typeId">The original numeric or named type identity.</param>
        /// <param name="resourceTableOffset">The base used for resource-name string offsets.</param>
        /// <returns>The next table offset, or minus one when a partial NAMEINFO ends parsing.</returns>
        private long ReadNameInfos(
            BorrowedBinaryReader reader, long cursor, int count, int shift, ResourceId typeId, long resourceTableOffset)
        {
            const int NameInfoBytes = 12;
            Span<byte> record = stackalloc byte[NameInfoBytes];
            for (var i = 0; i < count; i++)
            {
                if (cursor > reader.Length - NameInfoBytes) return -1;
                reader.Read(cursor, record);
                var rnOffset = BinaryPrimitives.ReadUInt16LittleEndian(record);
                var rnLength = BinaryPrimitives.ReadUInt16LittleEndian(record[2..]);
                var rnFlags = BinaryPrimitives.ReadUInt16LittleEndian(record[4..]);
                var rnIdRaw = BinaryPrimitives.ReadUInt16LittleEndian(record[6..]);
                cursor += NameInfoBytes;

                var nameId = ResolveId(reader, rnIdRaw, resourceTableOffset);
                var absOffset = (uint)rnOffset << shift;
                var absLength = (uint)rnLength << shift;

                var entry = new ResourceEntry(typeId, nameId);
                if (_metadata is not null)
                {
                    _metadata.Add(new NeResourceMetadata(entry, absOffset, absLength, rnFlags));
                }
                else
                {
                    Entries.Add(entry);
                    Index[(typeId, nameId)] = new NeResource(absOffset, absLength, rnFlags);
                }
            }

            return cursor;
        }

        /// <summary>Resolves low-15-bit numeric IDs or table-relative Pascal ASCII names using the existing fallback rules.</summary>
        /// <param name="reader">The borrowed whole-module metadata reader.</param>
        /// <param name="raw">The original NE identifier or relative string offset.</param>
        /// <param name="resourceTableOffset">The base of table-relative names.</param>
        /// <returns>The original identity, or an empty named identity when its Pascal string is invalid.</returns>
        private static ResourceId ResolveId(BorrowedBinaryReader reader, ushort raw, long resourceTableOffset)
        {
            // High bit set → integer id in the low 15 bits.
            if ((raw & 0x8000) != 0)
            {
                return ResourceId.FromId((ushort)(raw & 0x7FFF));
            }

            // Otherwise 'raw' is a byte offset from the start of the resource
            // table to a Pascal string (u8 length + ASCII bytes).
            var stringOffset = resourceTableOffset + raw;
            if (stringOffset <= 0 || stringOffset >= reader.Length)
            {
                return ResourceId.FromName(string.Empty);
            }

            Span<byte> nameBytes = stackalloc byte[byte.MaxValue];
            reader.Read(stringOffset, nameBytes[..1]);
            int length = nameBytes[0];
            if (length == 0 || length > reader.Length - stringOffset - 1)
            {
                return ResourceId.FromName(string.Empty);
            }

            reader.Read(stringOffset + 1, nameBytes[..length]);
            var name = Encoding.ASCII.GetString(nameBytes[..length]);
            return ResourceId.FromName(name);
        }
    }

    /// <summary>Retains the original sector-expanded range and flags for a resource.</summary>
    /// <param name="Offset">The original unsigned, shifted payload offset.</param>
    /// <param name="Length">The original unsigned, shifted payload length.</param>
    /// <param name="Flags">The unchanged NE resource flags.</param>
    private sealed record NeResource(uint Offset, uint Length, ushort Flags);
}
