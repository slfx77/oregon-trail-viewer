namespace OregonTrailViewer.Tests.Core;

/// <summary>Fails the CLI's result publication with the exact caller-supplied error.</summary>
/// <param name="failure">The original output failure, optionally carrying an unfinished input owner.</param>
internal sealed class CliSourceFailureWriter(Exception failure) : StringWriter
{
    /// <summary>Rejects a result line without replacing its original error or cleanup markers.</summary>
    /// <param name="value">The otherwise publishable result line.</param>
    /// <returns>The original failed write task.</returns>
    public override Task WriteLineAsync(string? value) => Task.FromException(failure);
}
