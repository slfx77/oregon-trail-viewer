namespace OregonTrailViewer.Core;

/// <summary>
///     Description of a raw indexed-bitmap resource (RT_RCDATA payload with no
///     embedded header). Shared between the PE-side registry built from the
///     32-bit Ghidra dumps and the NE-side registry built from the 16-bit
///     pipeline. <see cref="ResourceId"/> is the resource name id within
///     RT_RCDATA. <see cref="Category"/> is the human-readable group name
///     used in the tree. When <see cref="FixedWidth"/> is null the bitmap is
///     a variable-width filmstrip; the scanner computes the strip width as
///     payload_bytes / <see cref="Height"/>. <see cref="DisplayPrefix"/>
///     overrides the default tree label.
/// </summary>
public sealed record RawBitmapDefinition(
    ushort ResourceId,
    string Category,
    int? FixedWidth,
    int Height,
    string? DisplayPrefix = null);

/// <summary>
///     Lookup interface for resource-id → bitmap-dimension. Implemented by
///     <see cref="PeRawBitmapRegistry"/> and <see cref="NeRawBitmapRegistry"/>.
///     The scanner picks the right registry based on the container format.
/// </summary>
public interface IRawBitmapRegistry
{
    bool TryGet(ushort resourceId, out RawBitmapDefinition definition);
}
