namespace OregonTrailViewer.Core;

/// <summary>Resolves related resource references in one language, falling back to the neutral/default variant.</summary>
internal sealed class LanguageResourceContainer(IResourceContainer source, ushort language, bool ownsSource = false)
    : IResourceContainer
{
    private readonly HashSet<ResourceEntry> _entries = source.EnumerateResources().ToHashSet();
    public ContainerFormat Format => source.Format;
    public ushort? PreferredLanguage => language;
    public IReadOnlyList<ResourceEntry> EnumerateResources() => source.EnumerateResources();
    public byte[] LoadResource(ushort typeId, ushort nameId) => LoadResourceBytesById(
        new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));
    public uint GetResourceSize(ushort typeId, ushort nameId) => GetResourceSize(
        new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));
    public uint GetResourceSize(ResourceEntry entry) => source.GetResourceSize(Resolve(entry));
    public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes) => LoadResourcePreview(
        new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)), maxBytes);
    public byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes) => source.LoadResourcePreview(Resolve(entry), maxBytes);
    public byte[] LoadResourceBytesById(ResourceEntry entry) => source.LoadResourceBytesById(Resolve(entry));

    /// <summary>Forwards the established language resolution to the source's original resource stream.</summary>
    /// <param name="entry">The original identity, optionally carrying an explicit language.</param>
    /// <param name="cancellationToken">The unchanged cursor admission token; reads accept their own tokens.</param>
    /// <returns>A source cursor without adding a complete-resource buffer.</returns>
    /// <remarks>The caller retains this wrapper and its source until the cursor is closed.</remarks>
    public Stream OpenResourceRead(ResourceEntry entry, CancellationToken cancellationToken = default)
    {
        cancellationToken.ThrowIfCancellationRequested();
        return source.OpenResourceRead(Resolve(entry), cancellationToken);
    }

    public void Dispose() { if (ownsSource) source.Dispose(); }

    private ResourceEntry Resolve(ResourceEntry entry)
    {
        if (entry.LanguageId is not null) return entry;
        var candidate = entry with { LanguageId = language };
        return _entries.Contains(candidate) ? candidate : entry;
    }
}
