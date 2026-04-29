using System.Buffers.Binary;
using System.Globalization;
using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using SixLabors.ImageSharp;

namespace OregonTrailViewer.AssetAudit;

internal static class Program
{
    private static int Main(string[] args)
    {
        if (!TryParseArgs(args, out var options, out var error))
        {
            Console.Error.WriteLine(error);
            PrintUsage(Console.Error);
            return 2;
        }

        Directory.CreateDirectory(options.OutputDir);

        try
        {
            var sectionPath = Path.Combine(options.OutputDir, "binary_sections.csv");
            var unreferencedPath = Path.Combine(options.OutputDir, "unreferenced_assets.csv");
            var namedAssetsPath = Path.Combine(options.OutputDir, "named_assets_for_review.csv");
            using var sectionWriter = new StreamWriter(sectionPath, false, new UTF8Encoding(true));
            using var unreferencedWriter = new StreamWriter(unreferencedPath, false, new UTF8Encoding(true));
            using var namedAssetsWriter = new StreamWriter(namedAssetsPath, false, new UTF8Encoding(true));

            sectionWriter.WriteLine(
                "binary,format,range_kind,name,class,rva_start,rva_end,raw_start,raw_end,size_bytes,notes");
            unreferencedWriter.WriteLine(
                "binary,resource_id,category,slug,dimensions,size_bytes,extracted_file,purpose_guess,notes");
            namedAssetsWriter.WriteLine(
                "binary,name,kind,dimensions,size_bytes,extracted_file,purpose_guess,notes");

            foreach (var binary in options.BinaryPaths)
            {
                AuditBinary(binary, options.OutputDir, sectionWriter, unreferencedWriter, namedAssetsWriter);
            }

            Console.WriteLine($"Wrote audit output to {options.OutputDir}");
            return 0;
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"otassetaudit failed: {ex.Message}");
            return 1;
        }
    }

    private static void AuditBinary(
        string binaryPath,
        string outputDir,
        TextWriter sectionWriter,
        TextWriter unreferencedWriter,
        TextWriter namedAssetsWriter)
    {
        if (!File.Exists(binaryPath))
        {
            throw new FileNotFoundException("Binary not found", binaryPath);
        }

        var format = ResourceContainer.DetectFormat(binaryPath)
            ?? throw new InvalidOperationException($"Not a PE or NE resource container: {binaryPath}");
        var bytes = File.ReadAllBytes(binaryPath);
        var binaryName = Path.GetFileName(binaryPath);
        var containerKey = MakeFileStem(binaryName);

        var ranges = format == ContainerFormat.Pe
            ? EnumeratePeSections(bytes).ToList()
            : EnumerateNeSegments(bytes).ToList();
        foreach (var range in ranges)
        {
            WriteRangeRow(sectionWriter, binaryName, format, range);
        }

        var manifestPath = RawBitmapManifestWriter.Write(binaryPath, outputDir);
        var manifestRows = ReadManifestRows(manifestPath);

        var resources = format == ContainerFormat.Pe
            ? EnumeratePeResources(bytes).ToList()
            : EnumerateNeResources(bytes).ToList();

        var resourcePath = Path.Combine(outputDir, $"resources_{containerKey}.csv");
        using (var resourceWriter = new StreamWriter(resourcePath, false, new UTF8Encoding(true)))
        {
            resourceWriter.WriteLine(
                "binary,format,type_id,type_name,name_id,name,language_id,class,rva,raw_offset,size_bytes,manifest_status");
            foreach (var resource in resources.OrderBy(r => r.TypeSort).ThenBy(r => r.NameSort).ThenBy(r => r.LanguageSort))
            {
                var status = string.Empty;
                if (resource.TypeId == PeResources.RtRcData
                    && resource.NameId is ushort id
                    && manifestRows.TryGetValue(id, out var row))
                {
                    status = row.Status;
                }

                WriteResourceRow(resourceWriter, binaryName, format, resource, status);
            }
        }

        WriteStrings(binaryPath, outputDir, containerKey, format, resources);
        ExtractUnreferencedReviewAssets(
            binaryPath,
            outputDir,
            resources,
            manifestRows,
            unreferencedWriter);
        ExtractNamedReviewAssets(binaryPath, outputDir, resources, namedAssetsWriter);
    }

    private static void WriteStrings(
        string binaryPath,
        string outputDir,
        string containerKey,
        ContainerFormat format,
        IReadOnlyList<ResourceRecord> resources)
    {
        var stringResources = resources
            .Where(r => r.TypeId == PeResources.RtString && r.NameId.HasValue)
            .OrderBy(r => r.NameId!.Value)
            .ToList();
        if (stringResources.Count == 0) return;

        var outputPath = Path.Combine(outputDir, $"strings_{containerKey}.csv");
        using var module = ResourceContainer.Load(binaryPath);
        using var writer = new StreamWriter(outputPath, false, new UTF8Encoding(true));
        writer.WriteLine("block_id,string_id,value");

        var layout = format == ContainerFormat.Ne
            ? StringTableLayout.NePascalAscii
            : StringTableLayout.Utf16Block16;
        foreach (var resource in stringResources)
        {
            var blockId = resource.NameId!.Value;
            byte[] bytes;
            try
            {
                bytes = module.LoadResource(PeResources.RtString, blockId);
            }
            catch
            {
                continue;
            }

            foreach (var (id, value) in StringTableConverter.ParseStringBlock(bytes, blockId, layout))
            {
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{blockId},0x{id:X4},{Csv(value)}"));
            }
        }
    }

    private static void ExtractUnreferencedReviewAssets(
        string binaryPath,
        string outputDir,
        IReadOnlyList<ResourceRecord> resources,
        IReadOnlyDictionary<ushort, ManifestRow> manifestRows,
        TextWriter writer)
    {
        var format = ResourceContainer.DetectFormat(binaryPath)
            ?? throw new InvalidOperationException($"Not a PE or NE resource container: {binaryPath}");
        var registry = format == ContainerFormat.Ne
            ? NeRawBitmapRegistry.Instance
            : PeRawBitmapRegistry.Instance;
        var reviewRoot = Path.Combine(outputDir, "extracted_for_review");

        foreach (var resource in resources
                     .Where(r => r.TypeId == PeResources.RtRcData && r.NameId.HasValue)
                     .OrderBy(r => r.NameId!.Value))
        {
            var id = resource.NameId!.Value;
            if (!manifestRows.TryGetValue(id, out var manifest) || manifest.Status != "cut_content")
            {
                continue;
            }

            if (!registry.TryGet(id, out var definition))
            {
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{Csv(Path.GetFileName(binaryPath))},0x{id:X4},,,,{resource.Size},{Csv(string.Empty)},{Csv(string.Empty)},{Csv("cut_content row has no registry definition")}"));
                continue;
            }

            var width = definition.FixedWidth ?? ResolveDynamicWidth(resource.Size, definition.Height);
            var dimensions = width > 0 ? $"{width}x{definition.Height}" : manifest.Dimensions;
            string outputPath;
            string notes;

            try
            {
                var node = new ScanNode(NodeKind.RawBitmap, definition.DisplayPrefix ?? definition.Category, binaryPath)
                {
                    ResourceTypeId = PeResources.RtRcData,
                    ResourceNameId = id,
                    SizeBytes = resource.Size,
                    BitmapWidth = width > 0 ? width : definition.FixedWidth,
                    BitmapHeight = definition.Height,
                    FileNameSlug = definition.FileNameSlug,
                    Detail = dimensions
                };
                var result = RawBitmapConverter.Convert(node, reviewRoot);
                outputPath = result.Success ? result.OutputPath ?? string.Empty : string.Empty;
                notes = result.Success ? string.Empty : result.Message ?? string.Empty;
            }
            catch (Exception ex)
            {
                outputPath = string.Empty;
                notes = ex.Message;
            }

            writer.WriteLine(string.Create(
                CultureInfo.InvariantCulture,
                $"{Csv(Path.GetFileName(binaryPath))},0x{id:X4},{Csv(definition.Category)},{Csv(definition.FileNameSlug ?? string.Empty)},{Csv(dimensions)},{resource.Size},{Csv(outputPath)},{Csv(GuessPurpose(definition))},{Csv(notes)}"));
        }
    }

    private static void ExtractNamedReviewAssets(
        string binaryPath,
        string outputDir,
        IReadOnlyList<ResourceRecord> resources,
        TextWriter writer)
    {
        var candidates = resources
            .Where(r => r.TypeId == PeResources.RtRcData
                        && !r.NameId.HasValue
                        && r.NameText.StartsWith("BMP_", StringComparison.OrdinalIgnoreCase))
            .OrderBy(r => r.NameText)
            .ToList();
        if (candidates.Count == 0) return;

        using var module = ResourceContainer.Load(binaryPath);
        var palette = PalettedImageRenderer.GetPalette(module, binaryPath);
        using var file = File.OpenRead(binaryPath);

        foreach (var resource in candidates)
        {
            var (width, height) = GuessNamedBitmapDimensions(resource);
            var dimensions = width > 0 && height > 0 ? $"{width}x{height}" : string.Empty;
            string outputPath;
            string notes;

            try
            {
                if (width <= 0 || height <= 0)
                {
                    throw new InvalidDataException("unknown named bitmap dimensions");
                }

                if (resource.RawOffset + resource.Size > file.Length)
                {
                    throw new InvalidDataException("resource data extends past end of file");
                }

                var pixels = new byte[resource.Size];
                file.Position = resource.RawOffset;
                var totalRead = 0;
                while (totalRead < pixels.Length)
                {
                    var read = file.Read(pixels, totalRead, pixels.Length - totalRead);
                    if (read == 0) throw new EndOfStreamException();
                    totalRead += read;
                }

                using var image = PalettedImageRenderer.Render(pixels, width, height, palette);
                var dir = Path.Combine(outputDir, "named_assets_for_review", MakeSafeFileName(Path.GetFileName(binaryPath)));
                Directory.CreateDirectory(dir);
                outputPath = Path.Combine(dir, $"{MakeSafeFileName(resource.NameText)}.png");
                image.Save(outputPath);
                notes = string.Empty;
            }
            catch (Exception ex)
            {
                outputPath = string.Empty;
                notes = ex.Message;
            }

            writer.WriteLine(string.Create(
                CultureInfo.InvariantCulture,
                $"{Csv(Path.GetFileName(binaryPath))},{Csv(resource.NameText)},named_rcdata_raw_bitmap,{Csv(dimensions)},{resource.Size},{Csv(outputPath)},{Csv(GuessNamedPurpose(resource))},{Csv(notes)}"));
        }
    }

    private static (int Width, int Height) GuessNamedBitmapDimensions(ResourceRecord resource)
    {
        if (resource.NameText.StartsWith("BMP_SNAKE_RIVER", StringComparison.OrdinalIgnoreCase)
            && resource.Size == 300u * 177u)
        {
            return (300, 177);
        }

        return (0, 0);
    }

    private static string GuessNamedPurpose(ResourceRecord resource)
    {
        if (resource.NameText.StartsWith("BMP_SNAKE_RIVER", StringComparison.OrdinalIgnoreCase))
        {
            return "Named Snake River snowy location-background variant; raw indexed pixels despite BMP_ prefix; no recovered code reference found.";
        }

        return "Named RT_RCDATA bitmap-like asset skipped by numeric resource manifests.";
    }

    private static int ResolveDynamicWidth(long size, int height)
    {
        if (height <= 0 || size <= 0 || size % height != 0) return 0;
        return (int)(size / height);
    }

    private static string GuessPurpose(RawBitmapDefinition definition)
    {
        var slug = definition.FileNameSlug ?? string.Empty;
        if (slug.StartsWith("splash_", StringComparison.Ordinal))
        {
            return "Likely title/about splash illustration rotation.";
        }

        if (slug.StartsWith("guidebook_illustration_", StringComparison.Ordinal))
        {
            return "Likely guidebook illustration paired with trail guide text entries.";
        }

        if (slug == "trail_tragedy_scene")
        {
            return "Larger trail incident illustration adjacent to burying-and-mourning event panels.";
        }

        if (slug == "travel_transition_frame")
        {
            return "Extra overland wagon/ox transition frame in the travel animation gap.";
        }

        if (slug.StartsWith("location_independence_rock_extra_", StringComparison.Ordinal))
        {
            return "Extra Independence Rock location background variant not selected by route data.";
        }

        if (slug == "cut_winter_hunter_event")
        {
            return "Unused winter hunting/accident event panel.";
        }

        if (slug == "cut_dead_ox_storm_event")
        {
            return "Unused dead-ox storm event panel.";
        }

        if (slug.StartsWith("cut_help_from_indian_alt", StringComparison.Ordinal))
        {
            return "Alternate help-from-Indian event portrait/background variant.";
        }

        if (slug.StartsWith("cut_", StringComparison.Ordinal))
        {
            return "Trail event art in an ID gap with no recovered event descriptor reference.";
        }

        if (slug is "hunt_bg_terrain9_v4" or "hunt_bg_terrain9_v5")
        {
            return "Extra terrain 9 hunt background variant outside the recovered selector/spawn-table range.";
        }

        return "Unreferenced raw bitmap registration; needs visual review.";
    }

    private static Dictionary<ushort, ManifestRow> ReadManifestRows(string manifestPath)
    {
        var rows = new Dictionary<ushort, ManifestRow>();
        foreach (var line in File.ReadLines(manifestPath).Skip(1))
        {
            if (string.IsNullOrWhiteSpace(line)) continue;
            var parts = SplitSimpleCsv(line);
            if (parts.Count < 6) continue;
            if (!TryParseHexU16(parts[0], out var id)) continue;
            rows[id] = new ManifestRow(parts[1], parts[2], parts[3], parts[4],
                uint.TryParse(parts[5], NumberStyles.Integer, CultureInfo.InvariantCulture, out var size) ? size : 0);
        }

        return rows;
    }

    private static IReadOnlyList<string> SplitSimpleCsv(string line)
    {
        var fields = new List<string>();
        var current = new StringBuilder();
        var quoted = false;
        for (var i = 0; i < line.Length; i++)
        {
            var ch = line[i];
            if (quoted)
            {
                if (ch == '"' && i + 1 < line.Length && line[i + 1] == '"')
                {
                    current.Append('"');
                    i++;
                }
                else if (ch == '"')
                {
                    quoted = false;
                }
                else
                {
                    current.Append(ch);
                }
                continue;
            }

            if (ch == '"')
            {
                quoted = true;
            }
            else if (ch == ',')
            {
                fields.Add(current.ToString());
                current.Clear();
            }
            else
            {
                current.Append(ch);
            }
        }

        fields.Add(current.ToString());
        return fields;
    }

    private static bool TryParseHexU16(string text, out ushort value)
    {
        if (text.StartsWith("0x", StringComparison.OrdinalIgnoreCase))
        {
            return ushort.TryParse(text[2..], NumberStyles.HexNumber, CultureInfo.InvariantCulture, out value);
        }

        return ushort.TryParse(text, NumberStyles.Integer, CultureInfo.InvariantCulture, out value);
    }

    private static List<RangeRecord> EnumeratePeSections(byte[] bytes)
    {
        var pe = GetPeHeaderOffset(bytes);
        var coff = pe + 4;
        var sectionCount = ReadU16(bytes, coff + 2);
        var optionalHeaderSize = ReadU16(bytes, coff + 16);
        var sectionTable = coff + 20 + optionalHeaderSize;
        var sections = new List<RangeRecord>();

        for (var index = 0; index < sectionCount; index++)
        {
            var offset = sectionTable + index * 40;
            if (offset + 40 > bytes.Length) break;

            var name = ReadAsciiZ(bytes, offset, 8);
            var virtualSize = ReadU32(bytes, offset + 8);
            var virtualAddress = ReadU32(bytes, offset + 12);
            var rawSize = ReadU32(bytes, offset + 16);
            var rawPointer = ReadU32(bytes, offset + 20);
            var characteristics = ReadU32(bytes, offset + 36);
            var size = Math.Max(virtualSize, rawSize);

            sections.Add(new RangeRecord(
                "section",
                name,
                ClassifyPeSection(name, characteristics),
                virtualAddress,
                virtualAddress + (size == 0 ? 0 : size - 1),
                rawPointer,
                rawPointer + (rawSize == 0 ? 0 : rawSize - 1),
                rawSize,
                $"characteristics=0x{characteristics:X8}"));
        }

        return sections;
    }

    private static List<RangeRecord> EnumerateNeSegments(byte[] bytes)
    {
        var ne = GetNeHeaderOffset(bytes);
        var segmentCount = ReadU16(bytes, ne + 0x1C);
        var segmentTableOffset = ReadU16(bytes, ne + 0x22);
        var alignShift = ReadU16(bytes, ne + 0x32);
        var segmentTable = ne + segmentTableOffset;
        var segments = new List<RangeRecord>();

        for (var index = 0; index < segmentCount; index++)
        {
            var offset = segmentTable + index * 8;
            if (offset + 8 > bytes.Length) break;
            var sectorOffset = ReadU16(bytes, offset);
            var length = ReadU16(bytes, offset + 2);
            var flags = ReadU16(bytes, offset + 4);
            var rawOffset = (uint)sectorOffset << alignShift;
            var rawSize = length == 0 ? 0x10000u : length;
            var kind = (flags & 0x0001) == 0 ? "code" : "data";

            segments.Add(new RangeRecord(
                "segment",
                $"segment_{index + 1:000}",
                kind,
                0,
                0,
                rawOffset,
                rawOffset + rawSize - 1,
                rawSize,
                $"flags=0x{flags:X4}, align_shift={alignShift}"));
        }

        return segments;
    }

    private static IReadOnlyList<ResourceRecord> EnumeratePeResources(byte[] bytes)
    {
        var sections = ReadPeSectionHeaders(bytes);
        var pe = GetPeHeaderOffset(bytes);
        var optional = pe + 4 + 20;
        var magic = ReadU16(bytes, optional);
        var dataDirectory = magic switch
        {
            0x10B => optional + 96,
            0x20B => optional + 112,
            _ => throw new InvalidDataException($"Unsupported PE optional-header magic 0x{magic:X4}")
        };
        var resourceRva = ReadU32(bytes, dataDirectory + 2 * 8);
        if (resourceRva == 0) return [];

        var resourceRoot = RvaToOffset(resourceRva, sections);
        var records = new List<ResourceRecord>();
        WalkPeResourceDirectory(bytes, sections, resourceRoot, resourceRoot, [], records);
        return records;
    }

    private static void WalkPeResourceDirectory(
        byte[] bytes,
        IReadOnlyList<PeSectionHeader> sections,
        uint resourceRoot,
        uint directoryOffset,
        IReadOnlyList<ResourceToken> path,
        List<ResourceRecord> records)
    {
        if (directoryOffset + 16 > bytes.Length) return;
        var namedCount = ReadU16(bytes, (int)directoryOffset + 12);
        var idCount = ReadU16(bytes, (int)directoryOffset + 14);
        var count = namedCount + idCount;
        var entries = directoryOffset + 16;

        for (var i = 0; i < count; i++)
        {
            var entryOffset = entries + (uint)i * 8;
            if (entryOffset + 8 > bytes.Length) break;
            var nameRaw = ReadU32(bytes, (int)entryOffset);
            var dataRaw = ReadU32(bytes, (int)entryOffset + 4);
            var token = ParsePeResourceToken(bytes, resourceRoot, nameRaw);

            if ((dataRaw & 0x80000000u) != 0)
            {
                var childDirectory = resourceRoot + (dataRaw & 0x7FFFFFFFu);
                WalkPeResourceDirectory(bytes, sections, resourceRoot, childDirectory,
                    [.. path, token], records);
                continue;
            }

            if (path.Count < 2) continue;
            var dataEntry = resourceRoot + dataRaw;
            if (dataEntry + 16 > bytes.Length) continue;
            var dataRva = ReadU32(bytes, (int)dataEntry);
            var size = ReadU32(bytes, (int)dataEntry + 4);
            var rawOffset = RvaToOffset(dataRva, sections);

            records.Add(new ResourceRecord(
                path[0],
                path[1],
                token,
                dataRva,
                rawOffset,
                size));
        }
    }

    private static ResourceToken ParsePeResourceToken(byte[] bytes, uint resourceRoot, uint raw)
    {
        if ((raw & 0x80000000u) == 0)
        {
            return ResourceToken.FromId((ushort)(raw & 0xFFFF));
        }

        var nameOffset = resourceRoot + (raw & 0x7FFFFFFFu);
        if (nameOffset + 2 > bytes.Length) return ResourceToken.FromName(string.Empty);
        var length = ReadU16(bytes, (int)nameOffset);
        var byteLength = length * 2;
        if (nameOffset + 2 + byteLength > bytes.Length) return ResourceToken.FromName(string.Empty);
        return ResourceToken.FromName(Encoding.Unicode.GetString(bytes, (int)nameOffset + 2, byteLength));
    }

    private static IReadOnlyList<ResourceRecord> EnumerateNeResources(byte[] bytes)
    {
        var ne = GetNeHeaderOffset(bytes);
        var resourceTableOffset = ne + ReadU16(bytes, ne + 0x24);
        if (resourceTableOffset + 2 > bytes.Length) return [];

        var shift = ReadU16(bytes, resourceTableOffset);
        var cursor = resourceTableOffset + 2;
        var records = new List<ResourceRecord>();
        while (cursor + 8 <= bytes.Length)
        {
            var typeRaw = ReadU16(bytes, cursor);
            if (typeRaw == 0) break;
            var count = ReadU16(bytes, cursor + 2);
            var type = ResolveNeResourceToken(bytes, typeRaw, resourceTableOffset);
            cursor += 8;

            for (var i = 0; i < count; i++)
            {
                if (cursor + 12 > bytes.Length) return records;
                var rnOffset = ReadU16(bytes, cursor);
                var rnLength = ReadU16(bytes, cursor + 2);
                var nameRaw = ReadU16(bytes, cursor + 6);
                var name = ResolveNeResourceToken(bytes, nameRaw, resourceTableOffset);
                var rawOffset = (uint)rnOffset << shift;
                var size = (uint)rnLength << shift;
                records.Add(new ResourceRecord(type, name, ResourceToken.None, 0, rawOffset, size));
                cursor += 12;
            }
        }

        return records;
    }

    private static ResourceToken ResolveNeResourceToken(byte[] bytes, ushort raw, int resourceTableOffset)
    {
        if ((raw & 0x8000) != 0)
        {
            return ResourceToken.FromId((ushort)(raw & 0x7FFF));
        }

        var stringOffset = resourceTableOffset + raw;
        if (stringOffset <= 0 || stringOffset >= bytes.Length) return ResourceToken.FromName(string.Empty);
        var length = bytes[stringOffset];
        if (length == 0 || stringOffset + 1 + length > bytes.Length) return ResourceToken.FromName(string.Empty);
        return ResourceToken.FromName(Encoding.ASCII.GetString(bytes, stringOffset + 1, length));
    }

    private static IReadOnlyList<PeSectionHeader> ReadPeSectionHeaders(byte[] bytes)
    {
        var pe = GetPeHeaderOffset(bytes);
        var coff = pe + 4;
        var sectionCount = ReadU16(bytes, coff + 2);
        var optionalHeaderSize = ReadU16(bytes, coff + 16);
        var sectionTable = coff + 20 + optionalHeaderSize;
        var sections = new List<PeSectionHeader>();

        for (var index = 0; index < sectionCount; index++)
        {
            var offset = sectionTable + index * 40;
            if (offset + 40 > bytes.Length) break;
            sections.Add(new PeSectionHeader(
                ReadAsciiZ(bytes, offset, 8),
                ReadU32(bytes, offset + 8),
                ReadU32(bytes, offset + 12),
                ReadU32(bytes, offset + 16),
                ReadU32(bytes, offset + 20)));
        }

        return sections;
    }

    private static uint RvaToOffset(uint rva, IReadOnlyList<PeSectionHeader> sections)
    {
        foreach (var section in sections)
        {
            var size = Math.Max(section.VirtualSize, section.RawSize);
            if (rva >= section.VirtualAddress && rva < section.VirtualAddress + size)
            {
                return section.RawPointer + (rva - section.VirtualAddress);
            }
        }

        return rva;
    }

    private static string ClassifyPeSection(string name, uint characteristics)
    {
        if (string.Equals(name, ".rsrc", StringComparison.OrdinalIgnoreCase)) return "resources";
        if ((characteristics & 0x00000020u) != 0 || (characteristics & 0x20000000u) != 0) return "code";
        if (string.Equals(name, ".rdata", StringComparison.OrdinalIgnoreCase)) return "read_only_data_strings_imports";
        if (string.Equals(name, ".data", StringComparison.OrdinalIgnoreCase)) return "mutable_data";
        if (string.Equals(name, ".reloc", StringComparison.OrdinalIgnoreCase)) return "relocations";
        return "data";
    }

    private static string ClassifyResource(ResourceRecord resource, string manifestStatus)
    {
        if (resource.TypeId is not ushort typeId) return "named_resource";
        if (typeId == PeResources.RtString) return "string_table";
        if (typeId == PeResources.RtRcData)
        {
            if (!resource.NameId.HasValue
                && resource.NameText.StartsWith("BMP_", StringComparison.OrdinalIgnoreCase))
            {
                return "rcdata_named_raw_bitmap";
            }

            return string.IsNullOrEmpty(manifestStatus) ? "rcdata" : $"rcdata_{manifestStatus}";
        }

        return typeId switch
        {
            PeResources.RtCursor => "cursor_pixels",
            PeResources.RtBitmap => "standard_bitmap",
            PeResources.RtIcon => "icon_pixels",
            PeResources.RtGroupCursor => "cursor_group",
            PeResources.RtGroupIcon => "icon_group",
            0x0004 => "menu",
            0x0005 => "dialog",
            0x0010 => "version",
            PeResources.PositionedBitmapType => "positioned_bitmap_descriptor",
            0x07D3 => "landmark_display_descriptor",
            0x07D6 => "composite_asset_descriptor",
            0x07D7 => "travel_viewport_descriptor",
            PeResources.PaletteType => "palette",
            0x07D9 => "point_list",
            0x07DA => "rectangle_descriptor",
            0x01F4 => "route_descriptor",
            0x03E8 => "trail_event_descriptor",
            _ => "resource"
        };
    }

    private static string DescribeResourceType(ResourceRecord resource)
    {
        if (resource.TypeId is not ushort typeId) return resource.TypeName;
        return typeId switch
        {
            PeResources.RtCursor => "RT_CURSOR",
            PeResources.RtBitmap => "RT_BITMAP",
            PeResources.RtIcon => "RT_ICON",
            0x0004 => "RT_MENU",
            0x0005 => "RT_DIALOG",
            PeResources.RtString => "RT_STRING",
            PeResources.RtRcData => "RT_RCDATA",
            PeResources.RtGroupCursor => "RT_GROUP_CURSOR",
            PeResources.RtGroupIcon => "RT_GROUP_ICON",
            0x0010 => "RT_VERSION",
            PeResources.PositionedBitmapType => "OT_POSITIONED_BITMAP",
            0x07D3 => "OT_LANDMARK_DISPLAY",
            0x07D6 => "OT_COMPOSITE_ASSET",
            0x07D7 => "OT_TRAVEL_VIEWPORT",
            PeResources.PaletteType => "OT_PALETTE",
            0x07D9 => "OT_POINT_LIST",
            0x07DA => "OT_RECTANGLE",
            0x01F4 => "OT_ROUTE_DESCRIPTOR",
            0x03E8 => "OT_EVENT_DESCRIPTOR",
            _ => $"TYPE_0x{typeId:X4}"
        };
    }

    private static void WriteRangeRow(
        TextWriter writer,
        string binaryName,
        ContainerFormat format,
        RangeRecord range)
    {
        writer.WriteLine(string.Create(
            CultureInfo.InvariantCulture,
            $"{Csv(binaryName)},{format},{range.Kind},{Csv(range.Name)},{Csv(range.Class)},{Hex(range.RvaStart)},{Hex(range.RvaEnd)},{Hex(range.RawStart)},{Hex(range.RawEnd)},{range.Size},{Csv(range.Notes)}"));
    }

    private static void WriteResourceRow(
        TextWriter writer,
        string binaryName,
        ContainerFormat format,
        ResourceRecord resource,
        string manifestStatus)
    {
        writer.WriteLine(string.Create(
            CultureInfo.InvariantCulture,
            $"{Csv(binaryName)},{format},{Csv(resource.TypeIdText)},{Csv(DescribeResourceType(resource))},{Csv(resource.NameIdText)},{Csv(resource.NameText)},{Csv(resource.LanguageIdText)},{Csv(ClassifyResource(resource, manifestStatus))},{Hex(resource.Rva)},{Hex(resource.RawOffset)},{resource.Size},{Csv(manifestStatus)}"));
    }

    private static int GetPeHeaderOffset(byte[] bytes)
    {
        if (bytes.Length < 0x40 || bytes[0] != 'M' || bytes[1] != 'Z')
        {
            throw new InvalidDataException("Missing MZ header");
        }

        var pe = BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(0x3C));
        if (pe <= 0 || pe + 4 > bytes.Length || bytes[pe] != 'P' || bytes[pe + 1] != 'E')
        {
            throw new InvalidDataException("Missing PE header");
        }

        return pe;
    }

    private static int GetNeHeaderOffset(byte[] bytes)
    {
        if (bytes.Length < 0x40 || bytes[0] != 'M' || bytes[1] != 'Z')
        {
            throw new InvalidDataException("Missing MZ header");
        }

        var ne = BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(0x3C));
        if (ne <= 0 || ne + 2 > bytes.Length || bytes[ne] != 'N' || bytes[ne + 1] != 'E')
        {
            throw new InvalidDataException("Missing NE header");
        }

        return ne;
    }

    private static ushort ReadU16(byte[] bytes, int offset)
    {
        if (offset < 0 || offset + 2 > bytes.Length) return 0;
        return BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(offset, 2));
    }

    private static uint ReadU32(byte[] bytes, int offset)
    {
        if (offset < 0 || offset + 4 > bytes.Length) return 0;
        return BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(offset, 4));
    }

    private static string ReadAsciiZ(byte[] bytes, int offset, int maxLength)
    {
        var length = 0;
        while (length < maxLength && offset + length < bytes.Length && bytes[offset + length] != 0)
        {
            length++;
        }

        return Encoding.ASCII.GetString(bytes, offset, length);
    }

    private static string Hex(uint value) => $"0x{value:X8}";

    private static string Csv(string? value)
    {
        value ??= string.Empty;
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }

    private static string MakeFileStem(string path)
    {
        var stem = Path.GetFileNameWithoutExtension(path);
        var ext = Path.GetExtension(path).TrimStart('.');
        return string.IsNullOrEmpty(ext) ? stem : $"{stem}_{ext}";
    }

    private static string MakeSafeFileName(string text)
    {
        var invalid = Path.GetInvalidFileNameChars();
        var builder = new StringBuilder(text.Length);
        foreach (var ch in text)
        {
            builder.Append(invalid.Contains(ch) ? '_' : ch);
        }

        return builder.ToString();
    }

    private static bool TryParseArgs(string[] args, out Options options, out string error)
    {
        options = new Options();
        error = string.Empty;
        for (var i = 0; i < args.Length; i++)
        {
            switch (args[i])
            {
                case "-h":
                case "--help":
                    error = string.Empty;
                    return false;
                case "--output":
                    if (++i >= args.Length)
                    {
                        error = "--output requires a value";
                        return false;
                    }
                    options.OutputDir = args[i];
                    break;
                case "--binary":
                    if (++i >= args.Length)
                    {
                        error = "--binary requires a value";
                        return false;
                    }
                    options.BinaryPaths.Add(args[i]);
                    break;
                default:
                    error = $"Unknown argument: {args[i]}";
                    return false;
            }
        }

        if (string.IsNullOrEmpty(options.OutputDir))
        {
            error = "--output is required";
            return false;
        }

        if (options.BinaryPaths.Count == 0)
        {
            error = "At least one --binary is required";
            return false;
        }

        return true;
    }

    private static void PrintUsage(TextWriter writer)
    {
        writer.WriteLine("usage: otassetaudit --output <dir> --binary <path> [--binary <path> ...]");
    }

    private sealed class Options
    {
        public string OutputDir { get; set; } = string.Empty;
        public List<string> BinaryPaths { get; } = [];
    }

    private sealed record RangeRecord(
        string Kind,
        string Name,
        string Class,
        uint RvaStart,
        uint RvaEnd,
        uint RawStart,
        uint RawEnd,
        uint Size,
        string Notes);

    private sealed record PeSectionHeader(
        string Name,
        uint VirtualSize,
        uint VirtualAddress,
        uint RawSize,
        uint RawPointer);

    private readonly record struct ManifestRow(
        string Slug,
        string Category,
        string Status,
        string Dimensions,
        uint SizeBytes);

    private readonly record struct ResourceToken(bool HasId, ushort Id, string Name)
    {
        public static ResourceToken None => new(false, 0, string.Empty);
        public static ResourceToken FromId(ushort id) => new(true, id, string.Empty);
        public static ResourceToken FromName(string name) => new(false, 0, name);
        public string IdText => HasId ? $"0x{Id:X4}" : string.Empty;
        public string NameText => HasId ? $"0x{Id:X4}" : Name;
        public string SortText => HasId ? $"0x{Id:X4}" : Name;
    }

    private sealed record ResourceRecord(
        ResourceToken Type,
        ResourceToken Name,
        ResourceToken Language,
        uint Rva,
        uint RawOffset,
        uint Size)
    {
        public ushort? TypeId => Type.HasId ? Type.Id : null;
        public ushort? NameId => Name.HasId ? Name.Id : null;
        public string TypeName => Type.NameText;
        public string NameText => Name.NameText;
        public string TypeIdText => Type.IdText;
        public string NameIdText => Name.IdText;
        public string LanguageIdText => Language.IdText;
        public string TypeSort => Type.SortText;
        public string NameSort => Name.SortText;
        public string LanguageSort => Language.SortText;
    }
}
