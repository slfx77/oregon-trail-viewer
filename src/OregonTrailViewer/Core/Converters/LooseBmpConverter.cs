using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Operations;
using Slfx77.Multitool.Media.Images;

namespace OregonTrailViewer.Core.Converters;

public static class LooseBmpConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
        => Convert(node, outputRoot, default);

    /// <summary>Uses the existing bitmap decoder and PNG encoder with cancellation around reads and library calls.</summary>
    /// <param name="node">The original loose BMP.</param>
    /// <param name="outputRoot">The conversion output or batch staging root.</param>
    /// <param name="cancellationToken">Cancels input reads and completion boundaries.</param>
    /// <returns>The existing PNG output path or ordinary per-item failure.</returns>
    /// <exception cref="OperationCanceledException">The caller canceled the conversion.</exception>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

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

            using var input = node.OpenLooseRead(cancellationToken);
            using var cursor = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            StagedStreamExport.WriteGeneratedAsync(outPath,
                (destination, token) => PngExporter.NormalizeAsync(cursor, destination, token),
                overwrite: true, cancellationToken: cancellationToken).GetAwaiter().GetResult();
            cancellationToken.ThrowIfCancellationRequested();

            return ConversionResult.Ok(node, outPath);
        }
        catch (Exception ex) when (ex is not OperationCanceledException || !cancellationToken.IsCancellationRequested)
        {
            return ConversionResult.Fail(node, ex.Message);
        }
    }
}
