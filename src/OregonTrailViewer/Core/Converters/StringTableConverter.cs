using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

public static class StringTableConverter
{
    static StringTableConverter()
    {
        // NE string tables decode with Windows-1252, which is not bundled
        // with .NET on non-Windows TFMs; the CodePages provider backfills it.
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    }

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

        if (nodes.Any(n => n.Kind != NodeKind.StringTable))
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Not a string table"))];
        }

        var first = nodes[0];
        if (nodes.Any(n => !string.Equals(n.FilePath, first.FilePath, StringComparison.OrdinalIgnoreCase)))
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Mixed containers in batch"))];
        }

        try
        {
            var rows = LoadAllStrings(nodes);
            var container = OutputPathNames.ContainerKey(first.FilePath);
            var outDir = Path.Combine(outputRoot, "strings");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"{container}.csv");

            using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
            writer.WriteLine("block_id,string_id,value");
            foreach (var (blockId, id, value) in rows)
            {
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{blockId},{id},{CsvEscape(value)}"));
            }

            return [.. nodes.Select(n => ConversionResult.Ok(n, outPath))];
        }
        catch (Exception ex)
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, ex.Message))];
        }
    }

    public static IReadOnlyList<(int Id, string Value)> ParseStringBlock(
        byte[] bytes, int blockId, StringTableLayout layout = StringTableLayout.Utf16Block16)
    {
        ArgumentNullException.ThrowIfNull(bytes);
        return layout switch
        {
            StringTableLayout.NePascalAscii => ParseNePascalBlock(bytes, blockId),
            _ => ParseUtf16Block16(bytes, blockId)
        };
    }

    private static List<(int BlockId, int Id, string Value)> LoadAllStrings(IReadOnlyList<ScanNode> nodes)
    {
        using var module = ResourceContainer.Load(nodes[0].FilePath, nodes[0].ResourceLanguageId);
        var rows = new List<(int BlockId, int Id, string Value)>();
        foreach (var node in nodes.OrderBy(n => n.ResourceNameId ?? 0))
        {
            if (node.ResourceNameId is not int blockId) continue;
            var layout = node.StringTableLayout ?? StringTableLayout.Utf16Block16;
            var bytes = module.LoadResource(PeResources.RtString, (ushort)blockId);
            foreach (var (id, value) in ParseStringBlock(bytes, blockId, layout))
            {
                rows.Add((blockId, id, value));
            }
        }

        return rows;
    }

    private static List<(int Id, string Value)> ParseUtf16Block16(byte[] bytes, int blockId)
    {
        var results = new List<(int Id, string Value)>();
        var baseId = (blockId - 1) * 16;
        var offset = 0;
        for (var i = 0; i < 16 && offset + 2 <= bytes.Length; i++)
        {
            var length = bytes[offset] | (bytes[offset + 1] << 8);
            offset += 2;
            if (length == 0) continue;
            var byteCount = length * 2;
            if (offset + byteCount > bytes.Length) break;
            var value = Encoding.Unicode.GetString(bytes, offset, byteCount);
            offset += byteCount;
            results.Add((baseId + i, value));
        }

        return results;
    }

    private static List<(int Id, string Value)> ParseNePascalBlock(byte[] bytes, int blockId)
    {
        // NE RT_STRING uses the same 16-slot block model as PE, but each slot
        // is a Pascal ASCII (u8 length + Windows-1252 bytes) record — not a
        // u16 length + UTF-16 payload. Windows-1252 is the right decoder for
        // the US-English Oregon Trail CD; Encoding.GetEncoding(1252) is always
        // available in .NET for Windows releases.
        var results = new List<(int Id, string Value)>();
        var ansi = Encoding.GetEncoding(1252);
        var baseId = (blockId - 1) * 16;
        var offset = 0;
        for (var i = 0; i < 16 && offset < bytes.Length; i++)
        {
            int length = bytes[offset];
            offset += 1;
            if (length == 0) continue;
            if (offset + length > bytes.Length) break;
            var value = ansi.GetString(bytes, offset, length);
            offset += length;
            results.Add((baseId + i, value));
        }

        return results;
    }

    private static string CsvEscape(string value)
    {
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }
}
