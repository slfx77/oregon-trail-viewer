namespace OregonTrailViewer.Core;

/// <summary>Describes one exact PE resource and its validated original file location without owning payload bytes.</summary>
/// <param name="Entry">The original numeric or named type and name, with its exact language ID.</param>
/// <param name="DataRva">The original data-entry relative virtual address.</param>
/// <param name="RawOffset">The absolute original image offset of the file-backed resource payload.</param>
/// <param name="SizeBytes">The validated nonnegative payload length.</param>
public readonly record struct PeResourceMetadata(ResourceEntry Entry, uint DataRva, long RawOffset, int SizeBytes);
