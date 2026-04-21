using SixLabors.ImageSharp;

namespace OregonTrailViewer.Core.Converters;

public static class LooseBmpConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);

        if (node.Kind != NodeKind.LooseBmp)
        {
            return ConversionResult.Fail(node, "Not a loose BMP");
        }

        try
        {
            var outDir = Path.Combine(outputRoot, "images", "loose");
            Directory.CreateDirectory(outDir);
            var outName = Path.GetFileNameWithoutExtension(node.FilePath) + ".png";
            var outPath = Path.Combine(outDir, outName);

            using var image = Image.Load(node.FilePath);
            image.Save(outPath);

            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }
}
