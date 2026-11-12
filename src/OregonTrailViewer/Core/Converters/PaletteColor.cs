namespace OregonTrailViewer.Core.Converters;

/// <summary>An immutable source-palette entry, stored in original red, green, blue byte order.</summary>
/// <param name="R">The original red channel.</param>
/// <param name="G">The original green channel.</param>
/// <param name="B">The original blue channel.</param>
public readonly record struct PaletteColor(byte R, byte G, byte B);
