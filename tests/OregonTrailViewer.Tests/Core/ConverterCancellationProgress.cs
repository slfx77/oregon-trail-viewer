using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Observes conversion boundaries synchronously, without scheduling or timing assumptions.</summary>
/// <param name="report">The assertion and cancellation callback executed before conversion resumes.</param>
internal sealed class ConverterCancellationProgress(Action<ConversionProgress> report) : IProgress<ConversionProgress>
{
    /// <summary>Completes the test's observation on the converter's reporting thread.</summary>
    /// <param name="value">The original converter progress value.</param>
    public void Report(ConversionProgress value) => report(value);
}
