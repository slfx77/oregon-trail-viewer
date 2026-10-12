using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes RT_RCDATA resources that hold plain ASCII prose (Windows-1252)
///     — the trail-guidebook entries (0x5654..0x569C), the developer credits
///     (0x5DC0..0x5DCD), the MECC studio address (0x7533), and the in-game
///     intro paragraphs (0x7D01..0x7D03), all of which the engine ships as
///     RT_RCDATA rather than RT_STRING. The container-level batch consolidates
///     every text payload into a single multi-line CSV so consumers don't have
///     to chase 80+ tiny .txt files.
/// </summary>
public static class RcDataTextConverter
{
    static RcDataTextConverter() => Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        var batch = ConvertContainer([node], outputRoot);
        return batch[0];
    }

    public static IReadOnlyList<ConversionResult> ConvertContainer(
        IReadOnlyList<ScanNode> nodes, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(nodes);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        if (nodes.Count == 0) return [];

        if (nodes.Any(n => n.Kind != NodeKind.RcDataText))
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Not an RCDATA text payload"))];
        }

        var first = nodes[0];
        if (nodes.Any(n => !string.Equals(n.FilePath, first.FilePath, StringComparison.OrdinalIgnoreCase)))
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Mixed containers in batch"))];
        }

        try
        {
            var rows = LoadAllText(nodes);
            var container = OutputPathNames.ContainerKey(first.FilePath);
            var outDir = Path.Combine(outputRoot, "text");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"{container}.csv");

            using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
            writer.WriteLine("resource_id,label,text");
            foreach (var (id, label, text) in rows)
            {
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{CsvEscape(id)},{CsvEscape(label)},{CsvEscape(text)}"));
            }

            return [.. nodes.Select(n => ConversionResult.Ok(n, outPath))];
        }
        catch (Exception ex)
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, ex.Message))];
        }
    }

    public static string LoadText(ScanNode node)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.RcDataText)
        {
            throw new InvalidOperationException("Not an RCDATA text payload");
        }

        if (node.ResourceIdentity is null)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId);
        return DecodeText(module, node.ResourceIdentity!.Value);
    }

    private static List<(string Id, string Label, string Text)> LoadAllText(IReadOnlyList<ScanNode> nodes)
    {
        using var module = ResourceContainer.Load(nodes[0].FilePath, nodes[0].ResourceLanguageId);
        var rows = new List<(string Id, string Label, string Text)>();
        foreach (var node in nodes.OrderBy(n => n.ResourceNameId ?? 0))
        {
            if (node.ResourceIdentity is null)
            {
                continue;
            }

            var text = DecodeText(module, node.ResourceIdentity!.Value);
            rows.Add((node.ResourceNameString ?? $"0x{node.ResourceNameId:X4}", node.DisplayName, text));
        }

        return rows;
    }

    private static string DecodeText(IResourceContainer module, ResourceEntry entry)
    {
        var bytes = module.LoadResourceBytesById(entry);
        // Trim trailing zeros (NE allocations always pad up to a sector
        // boundary; the engine treats the first NUL as end-of-string).
        var len = bytes.Length;
        while (len > 0 && bytes[len - 1] == 0) len--;
        return Encoding.GetEncoding(1252).GetString(bytes, 0, len);
    }

    private static string CsvEscape(string value)
    {
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }
}
