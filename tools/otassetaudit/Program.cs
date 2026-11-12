using System.Buffers.Binary;
using System.Globalization;
using System.Reflection.PortableExecutable;
using System.Runtime.ExceptionServices;
using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Media.Images;

namespace OregonTrailViewer.AssetAudit;

internal static class Program
{
    private const string UnreferencedHeader = "binary,resource_id,category,slug,dimensions,size_bytes,extracted_file,purpose_guess,notes";
    private const string NamedHeader = "binary,name,kind,dimensions,size_bytes,extracted_file,purpose_guess,notes";

    /// <summary>Runs the existing audit command with the process console streams.</summary>
    /// <param name="args">The unchanged command-line options.</param>
    /// <returns>The existing success, processing-failure or argument-failure exit code.</returns>
    private static int Main(string[] args) => Run(args, Console.Out, Console.Error);

    /// <summary>Runs the portable audit through supplied diagnostic streams without loading executable code.</summary>
    /// <param name="args">The existing --binary and --output options.</param>
    /// <param name="output">Receives the existing successful-output message.</param>
    /// <param name="errorOutput">Receives argument usage or the existing processing-failure message.</param>
    /// <returns>Zero on success, one after a processing failure, or two after invalid arguments.</returns>
    internal static int Run(string[] args, TextWriter output, TextWriter errorOutput) =>
        Run(args, output, errorOutput, File.OpenRead);

    /// <summary>Runs the same audit with one owning input admission per original binary.</summary>
    /// <param name="args">The unchanged binary and output options.</param>
    /// <param name="output">Receives the existing success message.</param>
    /// <param name="errorOutput">Receives existing argument or processing failures.</param>
    /// <param name="openInput">Opens the whole original exactly once; the audit closes it after capture.</param>
    /// <returns>The unchanged CLI exit convention.</returns>
    internal static int Run(string[] args, TextWriter output, TextWriter errorOutput, Func<string, Stream> openInput)
    {
        if (!TryParseArgs(args, out var options, out var error))
        {
            errorOutput.WriteLine(error);
            PrintUsage(errorOutput);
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
            using var unreferencedLanguagesWriter = new StreamWriter(
                Path.Combine(options.OutputDir, "unreferenced_assets_languages.csv"), false, new UTF8Encoding(true));
            using var namedLanguagesWriter = new StreamWriter(
                Path.Combine(options.OutputDir, "named_assets_for_review_languages.csv"), false, new UTF8Encoding(true));

            sectionWriter.WriteLine(
                "binary,format,range_kind,name,class,rva_start,rva_end,raw_start,raw_end,size_bytes,notes");
            unreferencedWriter.WriteLine(UnreferencedHeader);
            namedAssetsWriter.WriteLine(NamedHeader);
            unreferencedLanguagesWriter.WriteLine(UnreferencedHeader + ",language_id");
            namedLanguagesWriter.WriteLine(NamedHeader + ",language_id");

            foreach (var binary in options.BinaryPaths)
            {
                AuditBinary(binary, options.OutputDir, sectionWriter, unreferencedWriter, namedAssetsWriter,
                    unreferencedLanguagesWriter, namedLanguagesWriter, openInput);
            }

            output.WriteLine($"Wrote audit output to {options.OutputDir}");
            return 0;
        }
        catch (Exception ex)
        {
            errorOutput.WriteLine($"otassetaudit failed: {ex.Message}");
            return 1;
        }
    }

    private static void AuditBinary(
        string binaryPath,
        string outputDir,
        TextWriter sectionWriter,
        TextWriter unreferencedWriter,
        TextWriter namedAssetsWriter,
        TextWriter unreferencedLanguagesWriter,
        TextWriter namedLanguagesWriter,
        Func<string, Stream> openInput)
    {
        if (!File.Exists(binaryPath))
        {
            throw new FileNotFoundException("Binary not found", binaryPath);
        }

        var prepared = PrepareBinary(binaryPath, openInput, sectionWriter);
        using var module = prepared.Module;
        var format = module.Format;
        var binaryName = Path.GetFileName(binaryPath);
        var containerKey = MakeFileStem(binaryName);
        var resources = prepared.Resources;
        var manifestPath = RawBitmapManifestWriter.Write(module, binaryPath, outputDir, null, default);
        var manifestRows = ReadManifestRows(manifestPath);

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

        WriteStrings(outputDir, containerKey, format, resources, module);
        ExtractUnreferencedReviewAssets(
            binaryPath,
            outputDir,
            resources,
            manifestRows,
            unreferencedWriter,
            unreferencedLanguagesWriter,
            module);
        ExtractNamedReviewAssets(binaryPath, outputDir, resources, namedAssetsWriter, namedLanguagesWriter, module);
    }

    /// <summary>Publishes the original range rows, then captures resources from that same handle before closing it.</summary>
    /// <param name="binaryPath">The original diagnostic and output identity.</param>
    /// <param name="openInput">The owning input factory; its returned stream is closed once.</param>
    /// <param name="sectionWriter">Receives existing range rows before payload capture, preserving partial-failure output.</param>
    /// <returns>One captured module plus resource metadata from the same admitted image.</returns>
    private static (IResourceContainer Module, IReadOnlyList<ResourceRecord> Resources)
        PrepareBinary(string binaryPath, Func<string, Stream> openInput, TextWriter sectionWriter)
    {
        var input = openInput(binaryPath);
        IResourceContainer module;
        IReadOnlyList<ResourceRecord> resources;
        try
        {
            var format = ResourceContainer.DetectFormat(input, default)
                ?? throw new InvalidOperationException($"Not a PE or NE resource container: {binaryPath}");
            resources = format == ContainerFormat.Pe ? EnumeratePeResources(input) : EnumerateNeResources(input);
            var ranges = format == ContainerFormat.Pe ? EnumeratePeSections(input) : EnumerateNeSegments(input);
            foreach (var range in ranges)
                WriteRangeRow(sectionWriter, Path.GetFileName(binaryPath), format, range);
            module = ResourceContainer.Load(input, binaryPath, format);
        }
        catch (Exception failure)
        {
            ResourceContainer.RetireFailedInput(input, failure);
            throw;
        }
        try { input.Dispose(); }
        catch (Exception failure)
        {
            failure.Data[ResourceContainer.InputRetirementDataKey] = input;
            ResourceContainer.RetireFailedInput(module, failure);
            throw;
        }
        return (module, resources);
    }

    /// <summary>Writes deterministic default strings and, for PE, every exact language variant.</summary>
    /// <param name="outputDir">The existing audit output directory.</param>
    /// <param name="containerKey">The existing per-container file-name stem.</param>
    /// <param name="format">The original PE or NE string-block interpretation.</param>
    /// <param name="resources">The validated original resource identities and ranges.</param>
    /// <param name="module">The same captured input used by metadata, manifest and image output.</param>
    private static void WriteStrings(
        string outputDir,
        string containerKey,
        ContainerFormat format,
        IReadOnlyList<ResourceRecord> resources,
        IResourceContainer module)
    {
        var stringResources = resources
            .Where(r => r.TypeId == PeResources.RtString && r.NameId.HasValue)
            .OrderBy(r => r.NameId!.Value)
            .ThenBy(r => r.Language.HasId ? r.Language.Id : 0)
            .ToList();
        if (stringResources.Count == 0) return;

        var outputPath = Path.Combine(outputDir, $"strings_{containerKey}.csv");
        using var writer = new StreamWriter(outputPath, false, new UTF8Encoding(true));
        writer.WriteLine("block_id,string_id,value");
        using var languageWriter = format == ContainerFormat.Pe
            ? new StreamWriter(Path.Combine(outputDir, $"strings_{containerKey}_languages.csv"), false, new UTF8Encoding(true))
            : null;
        languageWriter?.WriteLine("block_id,string_id,language_id,value");

        var layout = format == ContainerFormat.Ne
            ? StringTableLayout.NePascalAscii
            : StringTableLayout.Utf16Block16;
        foreach (var block in stringResources.GroupBy(resource => resource.NameId!.Value))
        {
            // Neutral sorts before other languages; without neutral, the lowest language is the established default.
            var defaultResource = block.First();
            foreach (var resource in block)
            {
                byte[] bytes;
                try
                {
                    bytes = module.LoadResourceBytesById(ToResourceEntry(resource));
                }
                catch
                {
                    continue;
                }
                foreach (var (id, value) in StringTableConverter.ParseStringBlock(bytes, block.Key, layout))
                {
                    if (format == ContainerFormat.Ne || ReferenceEquals(resource, defaultResource))
                    {
                        writer.WriteLine(string.Create(CultureInfo.InvariantCulture,
                            $"{block.Key},0x{id:X4},{Csv(value)}"));
                    }
                    languageWriter?.WriteLine(string.Create(CultureInfo.InvariantCulture,
                        $"{block.Key},0x{id:X4},{resource.LanguageIdText},{Csv(value)}"));
                }
            }
        }
    }

    /// <summary>Preserves an audited type, name and explicit PE language for captured resource reads.</summary>
    /// <param name="resource">The validated original metadata row.</param>
    /// <returns>The same exact identity; NE keeps its existing absent language.</returns>
    private static ResourceEntry ToResourceEntry(ResourceRecord resource) => new(
        resource.Type.HasId ? ResourceId.FromId(resource.Type.Id) : ResourceId.FromName(resource.Type.Name),
        resource.Name.HasId ? ResourceId.FromId(resource.Name.Id) : ResourceId.FromName(resource.Name.Name),
        resource.Language.HasId ? resource.Language.Id : null);

    /// <summary>Exports every eligible image language while preserving the default variant's legacy row and path.</summary>
    /// <param name="binaryPath">The original module supplying the numeric raw bitmap resources.</param>
    /// <param name="outputDir">The existing audit destination.</param>
    /// <param name="resources">Exact metadata identities, including explicit PE languages.</param>
    /// <param name="manifestRows">The existing default-language classification, unchanged by this export.</param>
    /// <param name="writer">Receives one compatible default-language row per resource.</param>
    /// <param name="languageWriter">Receives every language row with its explicit language identifier.</param>
    /// <param name="module">The borrowed audit capture, including every original language variant.</param>
    private static void ExtractUnreferencedReviewAssets(
        string binaryPath,
        string outputDir,
        IReadOnlyList<ResourceRecord> resources,
        IReadOnlyDictionary<ushort, ManifestRow> manifestRows,
        TextWriter writer,
        TextWriter languageWriter,
        IResourceContainer module)
    {
        var format = module.Format;
        var registry = format == ContainerFormat.Ne
            ? NeRawBitmapRegistry.Instance
            : PeRawBitmapRegistry.Instance;
        var reviewRoot = Path.Combine(outputDir, "extracted_for_review");
        var candidates = resources.Where(r => r.TypeId == PeResources.RtRcData && r.NameId.HasValue)
            .OrderBy(r => r.NameId!.Value).ThenBy(r => r.Language.HasId ? r.Language.Id : 0).ToArray();
        var defaults = candidates.GroupBy(r => r.Name).ToDictionary(group => group.Key, group => group.First());

        foreach (var resource in candidates)
        {
            var id = resource.NameId!.Value;
            if (!manifestRows.TryGetValue(id, out var manifest) || manifest.Status != "cut_content") continue;
            var isDefault = ReferenceEquals(resource, defaults[resource.Name]);
            if (!registry.TryGet(id, out var definition))
            {
                var missing = string.Create(CultureInfo.InvariantCulture,
                    $"{Csv(Path.GetFileName(binaryPath))},0x{id:X4},,,,{resource.Size},{Csv(string.Empty)},{Csv(string.Empty)},{Csv("cut_content row has no registry definition")}");
                WriteReviewRow(writer, languageWriter, missing, resource, isDefault);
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
                    ResourceLanguageId = resource.Language.HasId ? resource.Language.Id : null,
                    SizeBytes = resource.Size,
                    BitmapWidth = width > 0 ? width : definition.FixedWidth,
                    BitmapHeight = definition.Height,
                    FileNameSlug = definition.FileNameSlug,
                    Detail = dimensions
                };
                var targetRoot = isDefault ? reviewRoot : Path.Combine(reviewRoot, LanguageDirectory(resource));
                var result = RawBitmapConverter.Convert(node, targetRoot, module, default);
                outputPath = result.Success ? result.OutputPath ?? string.Empty : string.Empty;
                notes = result.Success ? string.Empty : result.Message ?? string.Empty;
            }
            catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex))
            {
                outputPath = string.Empty;
                notes = ex.Message;
            }

            var row = string.Create(CultureInfo.InvariantCulture,
                $"{Csv(Path.GetFileName(binaryPath))},0x{id:X4},{Csv(definition.Category)},{Csv(definition.FileNameSlug ?? string.Empty)},{Csv(dimensions)},{resource.Size},{Csv(outputPath)},{Csv(GuessPurpose(definition))},{Csv(notes)}");
            WriteReviewRow(writer, languageWriter, row, resource, isDefault);
        }
    }

    /// <summary>Renders named resources with matching language palettes and collision-free per-container filenames.</summary>
    /// <param name="binaryPath">The original module captured once for named pixels and palette views.</param>
    /// <param name="outputDir">The existing named-image destination root.</param>
    /// <param name="resources">Exact named resource identities and languages.</param>
    /// <param name="writer">Receives the compatible default-language rows in name order.</param>
    /// <param name="languageWriter">Receives every original variant and its language identifier.</param>
    /// <param name="module">The borrowed original capture, retained until all audit output completes.</param>
    private static void ExtractNamedReviewAssets(
        string binaryPath,
        string outputDir,
        IReadOnlyList<ResourceRecord> resources,
        TextWriter writer,
        TextWriter languageWriter,
        IResourceContainer module)
    {
        var candidates = resources.Where(r => r.TypeId == PeResources.RtRcData && !r.NameId.HasValue
                && r.NameText.StartsWith("BMP_", StringComparison.OrdinalIgnoreCase))
            .OrderBy(r => r.NameText).ThenBy(r => r.Language.HasId ? r.Language.Id : 0).ToArray();
        if (candidates.Length == 0) return;
        var defaults = candidates.GroupBy(r => r.Name).ToDictionary(group => group.Key, group => group.First());
        var names = NamedOutputFiles(candidates);
        var rows = new Dictionary<ResourceRecord, string>();
        Exception? firstPaletteFailure = null;

        // One borrowed view and palette per language; no duplicate payload capture per variant.
        foreach (var language in candidates.GroupBy(r => r.Language))
        {
            using var view = language.Key.HasId ? new LanguageResourceContainer(module, language.Key.Id) : null;
            IReadOnlyList<PaletteColor>? palette = null;
            string? paletteError = null;
            try
            {
                palette = PalettedImageRenderer.GetPalette((IResourceContainer?)view ?? module, binaryPath);
            }
            catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error))
            {
                firstPaletteFailure ??= error;
                paletteError = error.Message;
            }
            foreach (var resource in language)
            {
                var (width, height) = GuessNamedBitmapDimensions(resource);
                var dimensions = width > 0 && height > 0 ? $"{width}x{height}" : string.Empty;
                string outputPath;
                string notes;
                try
                {
                    if (width <= 0 || height <= 0) throw new InvalidDataException("unknown named bitmap dimensions");
                    if (palette is null) throw new InvalidDataException(paletteError);
                    var pixels = module.LoadResourceBytesById(ToResourceEntry(resource));
                    var image = PalettedImageRenderer.RenderRgba(pixels, width, height, palette, CancellationToken.None);
                    var dir = Path.Combine(outputDir, "named_assets_for_review", MakeSafeFileName(Path.GetFileName(binaryPath)));
                    if (!ReferenceEquals(resource, defaults[resource.Name])) dir = Path.Combine(dir, LanguageDirectory(resource));
                    Directory.CreateDirectory(dir);
                    outputPath = Path.Combine(dir, names[resource.Name]);
                    using (var destination = File.Create(outputPath))
                    {
                        PngExporter.WriteAsync(image, destination).GetAwaiter().GetResult();
                    }
                    notes = string.Empty;
                }
                catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex))
                {
                    outputPath = string.Empty;
                    notes = ex.Message;
                }
                rows.Add(resource, string.Create(CultureInfo.InvariantCulture,
                    $"{Csv(Path.GetFileName(binaryPath))},{Csv(resource.NameText)},named_rcdata_raw_bitmap,{Csv(dimensions)},{resource.Size},{Csv(outputPath)},{Csv(GuessNamedPurpose(resource))},{Csv(notes)}"));
            }
        }
        foreach (var resource in candidates)
            WriteReviewRow(writer, languageWriter, rows[resource], resource, ReferenceEquals(resource, defaults[resource.Name]));
        // Preserve the original palette-failure exit policy after publishing every successful variant's row.
        if (firstPaletteFailure is not null) ExceptionDispatchInfo.Capture(firstPaletteFailure).Throw();
    }

    /// <summary>Preserves ordinary names and reserves all original stems before disambiguating portable collisions.</summary>
    /// <param name="resources">Named candidates from one original container.</param>
    /// <returns>A stable filename for each exact name, unique even on a case-insensitive filesystem.</returns>
    private static Dictionary<ResourceToken, string> NamedOutputFiles(IEnumerable<ResourceRecord> resources)
    {
        var originals = resources.Select(r => r.Name).Distinct().ToDictionary(name => name,
            name => OutputPathNames.SafeSegment(name.Name) + ".png");
        var reserved = new HashSet<string>(originals.Values, StringComparer.OrdinalIgnoreCase);
        var assigned = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        var result = new Dictionary<ResourceToken, string>();
        foreach (var name in originals.Keys.OrderBy(name => name.Name, StringComparer.Ordinal))
        {
            var file = originals[name];
            if (!assigned.Add(file))
            {
                var stem = Path.GetFileNameWithoutExtension(file);
                var suffix = 0;
                do
                {
                    suffix++;
                    file = string.Create(CultureInfo.InvariantCulture, $"{stem}__{suffix}.png");
                } while (reserved.Contains(file) || !assigned.Add(file));
            }
            result.Add(name, file);
        }
        return result;
    }

    /// <summary>Writes the default row once and appends exact language identity to the separate variant catalog.</summary>
    /// <param name="writer">The existing CSV with unchanged columns.</param>
    /// <param name="languageWriter">The new CSV with one additional final language column.</param>
    /// <param name="row">The already escaped compatible row.</param>
    /// <param name="resource">The original resource language identity.</param>
    /// <param name="isDefault">Whether this is the neutral or lowest-language variant for its name.</param>
    private static void WriteReviewRow(TextWriter writer, TextWriter languageWriter, string row,
        ResourceRecord resource, bool isDefault)
    {
        if (isDefault) writer.WriteLine(row);
        languageWriter.WriteLine(row + "," + resource.LanguageIdText);
    }

    /// <summary>Uses a portable invariant directory for a nondefault resource language.</summary>
    /// <param name="resource">The original explicit language, or the absent NE language.</param>
    /// <returns>The stable language directory component without any display-name-derived identity.</returns>
    private static string LanguageDirectory(ResourceRecord resource) => resource.Language.HasId
        ? string.Create(CultureInfo.InvariantCulture, $"language_{resource.Language.Id:x4}") : "language_none";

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

    /// <summary>Projects framework-validated PE section headers without reading the complete executable.</summary>
    /// <param name="input">The borrowed whole PE stream whose position and lifetime remain unchanged.</param>
    /// <returns>The existing section CSV ranges and classification fields.</returns>
    private static List<RangeRecord> EnumeratePeSections(Stream input)
    {
        using var headersInput = new BorrowedReadOnlyRangeStream(input, 0, Math.Min(input.Length, int.MaxValue));
        using var reader = new PEReader(headersInput, PEStreamOptions.LeaveOpen);
        var sections = new List<RangeRecord>();
        foreach (var section in reader.PEHeaders.SectionHeaders)
        {
            var virtualSize = unchecked((uint)section.VirtualSize);
            var virtualAddress = unchecked((uint)section.VirtualAddress);
            var rawSize = unchecked((uint)section.SizeOfRawData);
            var rawPointer = unchecked((uint)section.PointerToRawData);
            var characteristics = (uint)section.SectionCharacteristics;
            var size = Math.Max(virtualSize, rawSize);
            sections.Add(new RangeRecord(
                "section",
                section.Name,
                ClassifyPeSection(section.Name, characteristics),
                virtualAddress,
                virtualAddress + (size == 0 ? 0 : size - 1),
                rawPointer,
                rawPointer + (rawSize == 0 ? 0 : rawSize - 1),
                rawSize,
                $"characteristics=0x{characteristics:X8}"));
        }
        return sections;
    }

    /// <summary>Reads only NE segment metadata while preserving the original sector, size and flag interpretation.</summary>
    /// <param name="input">The borrowed whole NE image; its position and lifetime remain unchanged.</param>
    /// <returns>Original table-order segment CSV ranges, including the 64 KiB zero-length convention.</returns>
    internal static List<RangeRecord> EnumerateNeSegments(Stream input)
    {
        using var source = new BorrowedReadOnlyRangeStream(input, 0, input.Length);
        var reader = new BorrowedBinaryReader(source);
        var ne = GetNeHeaderOffset(reader);
        var segmentCount = ReadU16(reader, (long)ne + 0x1C);
        var segmentTableOffset = ReadU16(reader, (long)ne + 0x22);
        var alignShift = ReadU16(reader, (long)ne + 0x32);
        var segmentTable = (long)ne + segmentTableOffset;
        var segments = new List<RangeRecord>();
        Span<byte> record = stackalloc byte[8];

        for (var index = 0; index < segmentCount; index++)
        {
            var offset = segmentTable + index * 8;
            if (offset > reader.Length - record.Length) break;
            reader.Read(offset, record);
            var sectorOffset = BinaryPrimitives.ReadUInt16LittleEndian(record);
            var length = BinaryPrimitives.ReadUInt16LittleEndian(record[2..]);
            var flags = BinaryPrimitives.ReadUInt16LittleEndian(record[4..]);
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

    /// <summary>Projects the application's strict metadata-only PE reader into the existing audit CSV model.</summary>
    /// <param name="input">The borrowed whole PE stream, never owned or repositioned by this projection.</param>
    /// <returns>All original numeric/named identities, exact languages and file-backed data locations.</returns>
    private static IReadOnlyList<ResourceRecord> EnumeratePeResources(Stream input) => PeResources.ReadMetadata(input)
        .Select(resource => new ResourceRecord(
            ToResourceToken(resource.Entry.Type),
            ToResourceToken(resource.Entry.Name),
            resource.Entry.LanguageId is { } language ? ResourceToken.FromId(language) : ResourceToken.None,
            resource.DataRva,
            resource.RawOffset,
            (uint)resource.SizeBytes)).ToArray();

    /// <summary>Preserves the numeric-versus-named distinction in the existing audit token representation.</summary>
    /// <param name="id">The exact identity validated by the portable resource reader.</param>
    /// <returns>The unchanged numeric ID or original name.</returns>
    private static ResourceToken ToResourceToken(ResourceId id) => id.IsName
        ? ResourceToken.FromName(id.Name ?? string.Empty) : ResourceToken.FromId(id.Id);

    /// <summary>Projects the application's metadata-only NE parser without a second resource grammar or complete image copy.</summary>
    /// <param name="input">The borrowed whole NE image, retained by the audit while metadata is read.</param>
    /// <returns>Every original resource occurrence with exact name, order, sector-expanded range and absent NE language.</returns>
    private static IReadOnlyList<ResourceRecord> EnumerateNeResources(Stream input) => NeResources.ReadMetadata(input)
        .Select(resource => new ResourceRecord(ToResourceToken(resource.Entry.Type),
            ToResourceToken(resource.Entry.Name), ResourceToken.None, 0, resource.RawOffset, resource.SizeBytes)).ToArray();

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

    /// <summary>Validates the original minimum MZ and NE signature fields through fixed-size metadata reads.</summary>
    /// <param name="reader">The borrowed whole-image metadata reader.</param>
    /// <returns>The original positive NE header offset.</returns>
    private static int GetNeHeaderOffset(BorrowedBinaryReader reader)
    {
        Span<byte> header = stackalloc byte[0x40];
        if (reader.Length < header.Length)
        {
            throw new InvalidDataException("Missing MZ header");
        }
        reader.Read(0, header);
        if (header[0] != 'M' || header[1] != 'Z') throw new InvalidDataException("Missing MZ header");
        var ne = BinaryPrimitives.ReadInt32LittleEndian(header[0x3C..]);
        if (ne <= 0 || ne > reader.Length - 2)
        {
            throw new InvalidDataException("Missing NE header");
        }
        reader.Read(ne, header[..2]);
        if (header[0] != 'N' || header[1] != 'E') throw new InvalidDataException("Missing NE header");

        return ne;
    }

    /// <summary>Preserves the audit's zero fallback for absent optional NE header words.</summary>
    /// <param name="reader">The borrowed whole-image metadata reader.</param>
    /// <param name="offset">The absolute word location.</param>
    /// <returns>The original little-endian word, or zero when outside the image.</returns>
    private static ushort ReadU16(BorrowedBinaryReader reader, long offset)
    {
        if (offset < 0 || offset > reader.Length - 2) return 0;
        Span<byte> word = stackalloc byte[2];
        reader.Read(offset, word);
        return BinaryPrimitives.ReadUInt16LittleEndian(word);
    }

    private static string Hex(uint value) => $"0x{value:X8}";

    /// <summary>Formats a validated resource file offset without narrowing large PE image locations.</summary>
    /// <param name="value">The original nonnegative file offset.</param>
    /// <returns>The existing hexadecimal representation, widened only when the original offset requires it.</returns>
    private static string Hex(long value) => $"0x{value:X8}";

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

    internal sealed record RangeRecord(
        string Kind,
        string Name,
        string Class,
        uint RvaStart,
        uint RvaEnd,
        uint RawStart,
        uint RawEnd,
        uint Size,
        string Notes);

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
        long RawOffset,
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
