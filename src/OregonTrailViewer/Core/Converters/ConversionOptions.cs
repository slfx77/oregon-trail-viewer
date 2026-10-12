namespace OregonTrailViewer.Core.Converters;

/// <summary>Defines output identity, overwrite behavior, and MIDI bank selection for a batch.</summary>
public sealed record ConversionOptions(string SourceRoot, bool Overwrite = false, MidiRenderOptions? Midi = null);
