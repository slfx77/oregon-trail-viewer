namespace OregonTrailViewer.Core.Presentation;

/// <summary>Copies a completed conversion's identity and outcome without retaining its source node or reader.</summary>
/// <param name="Identity">The original catalog identity, including numeric or named resource and language identity.</param>
/// <param name="RelativePath">The original path relative to the captured job's source root.</param>
/// <param name="Success">Whether the converter published the item successfully.</param>
/// <param name="OutputPath">The original published output path, or null when none was reported.</param>
/// <param name="Message">The original item error, or null when no error was reported.</param>
public sealed record ConversionResultRow(string Identity, string RelativePath, bool Success, string? OutputPath,
    string? Message);
