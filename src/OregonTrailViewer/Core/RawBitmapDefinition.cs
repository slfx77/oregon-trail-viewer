namespace OregonTrailViewer.Core;

/// <summary>
///     Description of a raw indexed-bitmap resource (RT_RCDATA payload with no
///     embedded header). Shared between the PE-side registry built from the
///     32-bit Ghidra dumps and the NE-side registry built from the 16-bit
///     pipeline. <see cref="ResourceId"/> is the resource name id within
///     RT_RCDATA for numeric-keyed entries; for named-keyed entries the id is
///     0 and <see cref="ResourceName"/> is set to the resource name string
///     instead. <see cref="Category"/> is the human-readable group name
///     used in the tree. When <see cref="FixedWidth"/> is null the bitmap is
///     a variable-width filmstrip; the scanner computes the strip width as
///     payload_bytes / <see cref="Height"/>. <see cref="DisplayPrefix"/>
///     overrides the default tree label. <see cref="FileNameSlug"/> is the
///     game-level identifier used as the output PNG filename prefix
///     (lowercase_with_underscores, no extension); when null the converter
///     falls back to a generic <c>rcdata_&lt;id&gt;.png</c> name.
///     <see cref="IsUnreferenced"/> marks registrations that currently exist
///     only because asset surveys found the payload. It means "review
///     candidate": no descriptor/table/code reference has been promoted into
///     the registry yet, but the bitmap is real and renderable.
/// </summary>
public sealed record RawBitmapDefinition(
    ushort ResourceId,
    string Category,
    int? FixedWidth,
    int Height,
    string? DisplayPrefix = null,
    string? FileNameSlug = null,
    bool IsUnreferenced = false,
    string? ResourceName = null);

/// <summary>
///     Lookup interface for resource-id → bitmap-dimension. Implemented by
///     <see cref="PeRawBitmapRegistry"/> and <see cref="NeRawBitmapRegistry"/>.
///     The scanner picks the right registry based on the container format.
///     Most assets are keyed by numeric resource id; a small number of named
///     RT_RCDATA payloads (Snake River snowy variants) live in OREGON32.DLL
///     under string resource names and are looked up via the string overload.
/// </summary>
public interface IRawBitmapRegistry
{
    bool TryGet(ushort resourceId, out RawBitmapDefinition definition);

    bool TryGet(string resourceName, out RawBitmapDefinition definition);
}
