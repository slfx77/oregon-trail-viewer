// SPDX-License-Identifier: 0BSD
namespace OregonTrailViewer.Core;

/// <summary>Describes one original NE table occurrence without owning or validating its payload.</summary>
/// <param name="Entry">The original numeric or named identity, with no NE language ID.</param>
/// <param name="RawOffset">The original unsigned sector-shifted file offset.</param>
/// <param name="SizeBytes">The declared sector-rounded size, including source padding.</param>
/// <param name="Flags">The unchanged NAMEINFO flags.</param>
public readonly record struct NeResourceMetadata(ResourceEntry Entry, uint RawOffset, uint SizeBytes, ushort Flags);
