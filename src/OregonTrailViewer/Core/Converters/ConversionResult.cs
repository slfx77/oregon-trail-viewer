namespace OregonTrailViewer.Core.Converters;

public sealed record ConversionResult(
    ScanNode Source,
    string? OutputPath,
    bool Success,
    string? Message)
{
    public static ConversionResult Ok(ScanNode source, string outputPath)
    {
        return new ConversionResult(source, outputPath, true, null);
    }

    public static ConversionResult Fail(ScanNode source, string message)
    {
        return new ConversionResult(source, null, false, message);
    }
}