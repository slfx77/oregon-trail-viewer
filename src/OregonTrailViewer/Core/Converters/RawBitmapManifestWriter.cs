using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Emits a per-container manifest CSV that classifies every RT_RCDATA
///     resource the binary contains. The status column distinguishes:
///     <list type="bullet">
///       <item><c>descriptor</c> — referenced by a 0x07D2 positioned-bitmap
///         descriptor (extracted via the descriptor pipeline).</item>
///       <item><c>registered</c> — present in the raw-bitmap registry and
///         loaded by code at runtime (e.g. hunt backgrounds, river crossing
///         sprites). Not descriptor-driven, but referenced.</item>
///       <item><c>cut_content</c> — present in the registry with
///         <see cref="RawBitmapDefinition.IsUnreferenced"/> set: the bitmap
///         exists in the binary but is currently only review-candidate
///         content, pending direct Ghidra reference/decompile evidence.</item>
///       <item><c>text</c> — passes the same prose-detection heuristic the
///         scanner uses (trail-guidebook entries, credits, etc.).</item>
///       <item><c>wav</c> — RIFF/WAVE prefix.</item>
///       <item><c>control</c> — small non-asset control/config payloads
///         known from the decompilation.</item>
///       <item><c>unknown</c> — none of the above; an undocumented
///         RT_RCDATA payload worth investigating.</item>
///     </list>
///     The manifest is a triage view. A <c>cut_content</c> row is not proof of
///     reachability or non-reachability by itself; it must be reconciled with
///     descriptor parsing, Ghidra resource-reference scans, and targeted
///     decompilation before being called truly unused.
/// </summary>
public static class RawBitmapManifestWriter
{
    public static string Write(string containerPath, string outputRoot, ushort? languageId = null)
    {
        ArgumentException.ThrowIfNullOrEmpty(containerPath);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        using var module = ResourceContainer.Load(containerPath, languageId);
        var registry = module.Format == ContainerFormat.Ne
            ? NeRawBitmapRegistry.Instance
            : PeRawBitmapRegistry.Instance;
        var entries = module.EnumerateResources().GroupBy(e => (e.Type, e.Name))
            .Select(group => group.OrderBy(e => LanguageRank(e.LanguageId, languageId))
                .ThenBy(e => e.LanguageId).First()).ToArray();

        var descriptorReferencedIds = CollectDescriptorReferencedIds(module, entries);
        var rcdataEntries = entries
            .Where(e => !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.RtRcData)
            .OrderBy(e => e.Name.Id)
            .ToList();
        var namedRcdataEntries = entries
            .Where(e => !e.Type.IsName && e.Name.IsName && e.Type.Id == PeResources.RtRcData)
            .OrderBy(e => e.Name.Name, StringComparer.OrdinalIgnoreCase)
            .ToList();

        var container = OutputPathNames.ContainerKey(containerPath);
        Directory.CreateDirectory(outputRoot);
        var outPath = Path.Combine(outputRoot, $"manifest_{container}.csv");

        using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
        writer.WriteLine("resource_id,slug,category,status,dimensions,size_bytes");

        foreach (var entry in rcdataEntries)
        {
            var row = ClassifyEntry(module, entry, registry, descriptorReferencedIds);
            writer.WriteLine(string.Create(CultureInfo.InvariantCulture,
                $"0x{entry.Name.Id:X4},{CsvEscape(row.Slug)},{CsvEscape(row.Category)},{row.Status},{row.Dimensions},{row.SizeBytes}"));
        }

        foreach (var entry in namedRcdataEntries)
        {
            var row = ClassifyNamedEntry(module, entry, registry);
            writer.WriteLine(string.Create(CultureInfo.InvariantCulture,
                $"{CsvEscape(entry.Name.Name ?? string.Empty)},{CsvEscape(row.Slug)},{CsvEscape(row.Category)},{row.Status},{row.Dimensions},{row.SizeBytes}"));
        }

        return outPath;
    }

    private static int LanguageRank(ushort? actual, ushort? preferred)
    {
        if (actual == preferred) return 0;
        return actual == 0 ? 1 : 2;
    }

    private static ManifestRow ClassifyNamedEntry(
        IResourceContainer module,
        ResourceEntry entry,
        IRawBitmapRegistry registry)
    {
        var size = (uint)module.LoadResourceBytesById(entry).Length;
        if (registry.TryGet(entry.Name.Name ?? string.Empty, out var def))
        {
            var status = def.IsUnreferenced ? "cut_content" : "registered";
            var dims = def.FixedWidth is int w
                ? $"{w}x{def.Height}"
                : $"strip x{def.Height}";
            return new ManifestRow(def.FileNameSlug ?? "", def.Category, status, dims, size);
        }

        return new ManifestRow("", "", "unknown", "", size);
    }

    private static HashSet<ushort> CollectDescriptorReferencedIds(
        IResourceContainer module, IReadOnlyList<ResourceEntry> entries)
    {
        var referenced = new HashSet<ushort>();
        foreach (var entry in entries)
        {
            if (entry.Type.IsName || entry.Name.IsName) continue;
            if (entry.Type.Id != PeResources.PositionedBitmapType) continue;
            try
            {
                var bytes = module.LoadResource(entry.Type.Id, entry.Name.Id);
                if (bytes.Length < 10) continue;
                var bitmapId = (short)(bytes[8] | (bytes[9] << 8));
                if (bitmapId > 0) referenced.Add((ushort)bitmapId);
            }
            catch
            {
                // Skip unreadable descriptors — they don't pin a target.
            }
        }

        return referenced;
    }

    private static ManifestRow ClassifyEntry(
        IResourceContainer module,
        ResourceEntry entry,
        IRawBitmapRegistry registry,
        HashSet<ushort> descriptorReferencedIds)
    {
        var size = module.GetResourceSize(entry);

        if (descriptorReferencedIds.Contains(entry.Name.Id))
        {
            return new ManifestRow("", "", "descriptor", "", size);
        }

        if (registry.TryGet(entry.Name.Id, out var def))
        {
            var status = def.IsUnreferenced ? "cut_content" : "registered";
            var dims = def.FixedWidth is int w
                ? $"{w}x{def.Height}"
                : $"strip x{def.Height}";
            return new ManifestRow(def.FileNameSlug ?? "", def.Category, status, dims, size);
        }

        if (entry.Name.Id == 0x00C8)
        {
            // Startup loads RT_RCDATA 0x00C8 from the resource module and
            // stores the value in DAT_00439108, the wave-audio support flag.
            return new ManifestRow("wave_audio_support_flag", "Audio control", "control", "", size);
        }

        if (GameFolderScanner.IsRiffWaveResource(module, entry))
        {
            return new ManifestRow("", "", "wav", "", size);
        }

        if (KnownTextResources.TryGetValue(entry.Name.Id, out var known))
        {
            // Verified referenced text — slug + category populated so it's
            // visibly distinct from the heuristic-only `text` row below.
            return new ManifestRow(known.Slug, known.Category, "text", "", size);
        }

        if (GameFolderScanner.IsLikelyTextResource(module, entry))
        {
            return new ManifestRow("", "", "text", "", size);
        }

        return new ManifestRow("", "", "unknown", "", size);
    }

    // RT_RCDATA ids whose game role is confirmed by Ghidra evidence. Same
    // status ("text") as heuristic-only rows but with slug + category set,
    // so a manifest reader can tell verified content from "this looks like
    // prose" guesses.
    private static readonly Dictionary<ushort, (string Slug, string Category)> KnownTextResources =
        BuildKnownTextResources();

    private static Dictionary<ushort, (string Slug, string Category)> BuildKnownTextResources()
    {
        var map = new Dictionary<ushort, (string, string)>
        {
            // OtAboutDlgProc loads 0x7533 into the address-line static control
            // (`SetWindowTextA(GetDlgItem(.., 0x7532), ..)` in
            // tools/ghidra/otwin32/output/third_graphics_decompile.c).
            [0x7533] = ("mecc_studio_address", "About dialog text"),
        };

        // 14 credits pages rotated through the About dialog by a 7-second
        // WM_TIMER (`SetTimer(param_1, 0x7531, 7000, ...)`); the dialog
        // recomputes the bitmap as `&DAT_00005dc0 + DAT_0043bb8c` and copies
        // it into the credits-text static control id 30000.
        for (var i = 0; i <= 0x0D; i++)
        {
            map[(ushort)(0x5DC0 + i)] = ($"credits_page_{i:00}", "About dialog credits");
        }

        return map;
    }

    private static string CsvEscape(string value)
    {
        if (string.IsNullOrEmpty(value)) return string.Empty;
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }

    private readonly record struct ManifestRow(
        string Slug, string Category, string Status, string Dimensions, uint SizeBytes);
}
