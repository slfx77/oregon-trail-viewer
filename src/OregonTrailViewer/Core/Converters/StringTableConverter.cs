using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

public static class StringTableConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.PeStringTable)
        {
            return ConversionResult.Fail(node, "Not a PE string table");
        }

        if (!OperatingSystem.IsWindows())
        {
            return ConversionResult.Fail(node, "PE resource extraction requires Windows");
        }

        if (node.ResourceNameId is not int blockId)
        {
            return ConversionResult.Fail(node, "Missing block id");
        }

        try
        {
            using var module = PeResources.Load(node.FilePath);
            var bytes = PeResources.LoadResource(module, PeResources.RtString, (ushort)blockId);
            var strings = ParseStringBlock(bytes, blockId);

            var container = Path.GetFileNameWithoutExtension(node.FilePath);
            var outDir = Path.Combine(outputRoot, "strings");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"{container}_block_{blockId:0000}.csv");

            using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
            writer.WriteLine("string_id,value");
            foreach (var (id, value) in strings)
            {
                writer.WriteLine(
                    string.Create(CultureInfo.InvariantCulture, $"{id},{CsvEscape(value)}"));
            }

            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    public static IReadOnlyList<(int Id, string Value)> ParseStringBlock(byte[] bytes, int blockId)
    {
        ArgumentNullException.ThrowIfNull(bytes);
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

    private static string CsvEscape(string value)
    {
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }
}