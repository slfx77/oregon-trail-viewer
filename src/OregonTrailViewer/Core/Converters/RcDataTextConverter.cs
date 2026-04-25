using System.Text;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes an RT_RCDATA resource that holds plain ASCII prose (Windows-1252)
///     into a .txt file. Used by the trail-guidebook entries (0x5654..0x569C),
///     the developer credits (0x5DC0..0x5DCD), the MECC studio address
///     (0x7533), and the in-game intro paragraphs (0x7D01..0x7D03), all of
///     which the engine ships as RT_RCDATA rather than RT_STRING.
/// </summary>
public static class RcDataTextConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.RcDataText)
        {
            return ConversionResult.Fail(node, "Not an RCDATA text payload");
        }

        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int nameId)
        {
            return ConversionResult.Fail(node, "Missing resource type/name ids");
        }

        try
        {
            var text = LoadText(node, (ushort)typeId, (ushort)nameId);
            var container = Path.GetFileNameWithoutExtension(node.FilePath);
            var outDir = Path.Combine(outputRoot, "text", container);
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"rcdata_{nameId:x4}.txt");
            File.WriteAllText(outPath, text, new UTF8Encoding(false));
            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }

    public static string LoadText(ScanNode node)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.RcDataText)
        {
            throw new InvalidOperationException("Not an RCDATA text payload");
        }

        if (node.ResourceTypeId is not int typeId || node.ResourceNameId is not int nameId)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        return LoadText(node, (ushort)typeId, (ushort)nameId);
    }

    private static string LoadText(ScanNode node, ushort typeId, ushort nameId)
    {
        using var module = ResourceContainer.Load(node.FilePath);
        var bytes = module.LoadResource(typeId, nameId);
        // Trim trailing zeros (NE allocations always pad up to a sector
        // boundary; the engine treats the first NUL as end-of-string).
        var len = bytes.Length;
        while (len > 0 && bytes[len - 1] == 0) len--;
        return Encoding.GetEncoding(1252).GetString(bytes, 0, len);
    }
}
