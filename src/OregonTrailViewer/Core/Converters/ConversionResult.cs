namespace OregonTrailViewer.Core.Converters;

public sealed record ConversionResult(
    ScanNode Source,
    string? OutputPath,
    bool Success,
    string? Message)
{
    public static ConversionResult Ok(ScanNode source, string outputPath) =>
        new(source, outputPath, true, null);

    public static ConversionResult Fail(ScanNode source, string message) =>
        new(source, null, false, message);
}
