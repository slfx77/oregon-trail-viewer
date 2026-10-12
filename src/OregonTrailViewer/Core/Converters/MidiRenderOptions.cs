namespace OregonTrailViewer.Core.Converters;

/// <summary>Selects a local SoundFont or DLS bank for portable MIDI rendering.</summary>
public sealed record MidiRenderOptions(string? SoundFontPath = null, string? DlsPath = null);
