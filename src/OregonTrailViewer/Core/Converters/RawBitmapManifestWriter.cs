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
    /// <summary>Writes the original per-container CSV with the existing optional language selection.</summary>
    public static string Write(string containerPath, string outputRoot, ushort? languageId = null) =>
        Write(containerPath, outputRoot, languageId, default);

    /// <summary>Writes the original manifest while canceling resource capture, classification and CSV row processing.</summary>
    /// <param name="containerPath">The original PE or NE resource container.</param>
    /// <param name="outputRoot">The existing directory for the manifest CSV.</param>
    /// <param name="languageId">The same preferred resource language used by the existing manifest selection.</param>
    /// <param name="cancellationToken">Cancels preparation and checks between synchronous output operations.</param>
    /// <returns>The unchanged manifest output path.</returns>
    public static string Write(string containerPath, string outputRoot, ushort? languageId,
        CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(containerPath);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        using var module = ResourceContainer.Load(containerPath, languageId, cancellationToken);
        return Write(module, containerPath, outputRoot, languageId, cancellationToken);
    }

    /// <summary>Writes a batch manifest from the same retained module as its converted resources.</summary>
    /// <param name="node">A resource occurrence supplying the borrowed module and preferred language.</param>
    /// <param name="outputRoot">The batch's existing staging directory.</param>
    /// <param name="cancellationToken">Cancels resource classification and CSV row processing.</param>
    /// <returns>The original manifest path and contents; legacy nodes retain path-based loading.</returns>
    internal static string Write(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();
        using var module = node.OpenResources(cancellationToken);
        return Write(module, node.FilePath, outputRoot, node.ResourceLanguageId, cancellationToken);
    }

    /// <summary>Classifies an already opened module without taking ownership or resolving its original path again.</summary>
    /// <param name="module">The borrowed original resource and language view.</param>
    /// <param name="containerPath">The original path used only for output naming.</param>
    /// <param name="outputRoot">The existing manifest directory.</param>
    /// <param name="languageId">The preferred language used by the original selection policy.</param>
    /// <param name="cancellationToken">Cancels resource classification and CSV row processing.</param>
    /// <returns>The unchanged manifest output path.</returns>
    internal static string Write(IResourceContainer module, string containerPath, string outputRoot,
        ushort? languageId, CancellationToken cancellationToken)
    {
        var registry = module.Format == ContainerFormat.Ne
            ? NeRawBitmapRegistry.Instance
            : PeRawBitmapRegistry.Instance;
        var entries = module.EnumerateResources().GroupBy(e => (e.Type, e.Name))
            .Select(group => group.OrderBy(e => LanguageRank(e.LanguageId, languageId))
                .ThenBy(e => e.LanguageId).First()).ToArray();
        cancellationToken.ThrowIfCancellationRequested();

        var descriptorReferencedIds = CollectDescriptorReferencedIds(module, entries, cancellationToken);
        var rcdataEntries = entries
            .Where(e => !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.RtRcData)
            .OrderBy(e => e.Name.Id)
            .ToList();
        var namedRcdataEntries = entries
            .Where(e => !e.Type.IsName && e.Name.IsName && e.Type.Id == PeResources.RtRcData)
            .OrderBy(e => e.Name.Name, StringComparer.OrdinalIgnoreCase)
            .ToList();
        cancellationToken.ThrowIfCancellationRequested();

        var container = OutputPathNames.ContainerKey(containerPath);
        Directory.CreateDirectory(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();
        var outPath = Path.Combine(outputRoot, $"manifest_{container}.csv");

        using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
        cancellationToken.ThrowIfCancellationRequested();
        writer.WriteLine("resource_id,slug,category,status,dimensions,size_bytes");

        foreach (var entry in rcdataEntries)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var row = ClassifyEntry(module, entry, registry, descriptorReferencedIds, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            writer.WriteLine(string.Create(CultureInfo.InvariantCulture,
                $"0x{entry.Name.Id:X4},{CsvEscape(row.Slug)},{CsvEscape(row.Category)},{row.Status},{row.Dimensions},{row.SizeBytes}"));
        }

        foreach (var entry in namedRcdataEntries)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var row = ClassifyNamedEntry(module, entry, registry, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            writer.WriteLine(string.Create(CultureInfo.InvariantCulture,
                $"{CsvEscape(entry.Name.Name ?? string.Empty)},{CsvEscape(row.Slug)},{CsvEscape(row.Category)},{row.Status},{row.Dimensions},{row.SizeBytes}"));
        }

        cancellationToken.ThrowIfCancellationRequested();
        writer.Flush();
        cancellationToken.ThrowIfCancellationRequested();
        return outPath;
    }

    private static int LanguageRank(ushort? actual, ushort? preferred)
    {
        if (actual == preferred) return 0;
        return actual == 0 ? 1 : 2;
    }

    /// <summary>Preserves named-resource registry classification and its original byte-count source.</summary>
    /// <param name="module">The original module and selected language.</param>
    /// <param name="entry">The exact named resource occurrence.</param>
    /// <param name="registry">The existing format-specific image registry.</param>
    /// <param name="cancellationToken">Checks both sides of the synchronous resource read.</param>
    /// <returns>The unchanged named-resource manifest fields.</returns>
    private static ManifestRow ClassifyNamedEntry(
        IResourceContainer module,
        ResourceEntry entry,
        IRawBitmapRegistry registry,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var size = (uint)module.LoadResourceBytesById(entry).Length;
        cancellationToken.ThrowIfCancellationRequested();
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

    /// <summary>Collects the same readable descriptor targets without treating cancellation as malformed input.</summary>
    /// <param name="module">The selected original module.</param>
    /// <param name="entries">The same language-resolved resource enumeration.</param>
    /// <param name="cancellationToken">Cancels descriptor traversal and checks after each resource read.</param>
    /// <returns>The original set of positive bitmap references.</returns>
    private static HashSet<ushort> CollectDescriptorReferencedIds(
        IResourceContainer module, IReadOnlyList<ResourceEntry> entries, CancellationToken cancellationToken)
    {
        var referenced = new HashSet<ushort>();
        foreach (var entry in entries)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (entry.Type.IsName || entry.Name.IsName) continue;
            if (entry.Type.Id != PeResources.PositionedBitmapType) continue;
            try
            {
                var bytes = module.LoadResource(entry.Type.Id, entry.Name.Id);
                cancellationToken.ThrowIfCancellationRequested();
                if (bytes.Length < 10) continue;
                var bitmapId = (short)(bytes[8] | (bytes[9] << 8));
                if (bitmapId > 0) referenced.Add((ushort)bitmapId);
            }
            catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error)
                                          && !(error is OperationCanceledException && cancellationToken.IsCancellationRequested))
            {
                // Skip unreadable descriptors — they don't pin a target.
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return referenced;
    }

    /// <summary>Preserves numeric-resource classification order and checks cancellation around existing probes.</summary>
    /// <param name="module">The original module and selected language.</param>
    /// <param name="entry">The numeric resource occurrence.</param>
    /// <param name="registry">The existing format-specific image registry.</param>
    /// <param name="descriptorReferencedIds">The original readable descriptor targets.</param>
    /// <param name="cancellationToken">Cancels between synchronous resource metadata and content probes.</param>
    /// <returns>The unchanged numeric-resource manifest fields.</returns>
    private static ManifestRow ClassifyEntry(
        IResourceContainer module,
        ResourceEntry entry,
        IRawBitmapRegistry registry,
        HashSet<ushort> descriptorReferencedIds,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var size = module.GetResourceSize(entry);
        cancellationToken.ThrowIfCancellationRequested();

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

        var isWave = GameFolderScanner.IsRiffWaveResource(module, entry);
        cancellationToken.ThrowIfCancellationRequested();
        if (isWave)
        {
            return new ManifestRow("", "", "wav", "", size);
        }

        if (KnownTextResources.TryGetValue(entry.Name.Id, out var known))
        {
            // Verified referenced text — slug + category populated so it's
            // visibly distinct from the heuristic-only `text` row below.
            return new ManifestRow(known.Slug, known.Category, "text", "", size);
        }

        cancellationToken.ThrowIfCancellationRequested();
        var isText = GameFolderScanner.IsLikelyTextResource(module, entry);
        cancellationToken.ThrowIfCancellationRequested();
        if (isText)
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
