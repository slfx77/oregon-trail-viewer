using System.Diagnostics.CodeAnalysis;

namespace OregonTrailViewer.Core;

/// <summary>Exposes a session-owned resource module without transferring its captured payload ownership.</summary>
/// <param name="source">The captured module or its nonowning language view.</param>
/// <remarks>The source session must outlive all borrowed facades and their resource cursors.</remarks>
internal sealed class BorrowedResourceContainer(IResourceContainer source) : IResourceContainer
{
    /// <summary>Borrows the session-owned module until this facade is closed.</summary>
    [SuppressMessage("Usage", "CA2213", Justification =
        "The source session owns this module; disposing the borrowed facade must only clear its local reference.")]
    private IResourceContainer? _source = source;

    /// <summary>Gets the original format without changing resource ownership.</summary>
    public ContainerFormat Format => Source.Format;

    /// <summary>Gets the original language preference for related resource references.</summary>
    public ushort? PreferredLanguage => Source.PreferredLanguage;

    /// <summary>Returns the captured module's original resource identities.</summary>
    /// <returns>The original resource enumeration.</returns>
    public IReadOnlyList<ResourceEntry> EnumerateResources() => Source.EnumerateResources();

    /// <summary>Copies an original numeric payload using the established language preference.</summary>
    /// <param name="typeId">The original resource type.</param>
    /// <param name="nameId">The original resource name.</param>
    /// <returns>The selected payload bytes.</returns>
    public byte[] LoadResource(ushort typeId, ushort nameId) => Source.LoadResource(typeId, nameId);

    /// <summary>Gets a numeric resource's declared size.</summary>
    /// <param name="typeId">The original resource type.</param>
    /// <param name="nameId">The original resource name.</param>
    /// <returns>The original declared size.</returns>
    public uint GetResourceSize(ushort typeId, ushort nameId) => Source.GetResourceSize(typeId, nameId);

    /// <summary>Gets an exact resource's declared size.</summary>
    /// <param name="entry">The original resource identity.</param>
    /// <returns>The original declared size.</returns>
    public uint GetResourceSize(ResourceEntry entry) => Source.GetResourceSize(entry);

    /// <summary>Copies the requested numeric resource prefix.</summary>
    /// <param name="typeId">The original resource type.</param>
    /// <param name="nameId">The original resource name.</param>
    /// <param name="maxBytes">The existing maximum prefix size.</param>
    /// <returns>The original payload prefix.</returns>
    public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes) =>
        Source.LoadResourcePreview(typeId, nameId, maxBytes);

    /// <summary>Copies the requested exact resource prefix.</summary>
    /// <param name="entry">The original resource identity.</param>
    /// <param name="maxBytes">The existing maximum prefix size.</param>
    /// <returns>The original payload prefix.</returns>
    public byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes) => Source.LoadResourcePreview(entry, maxBytes);

    /// <summary>Copies one captured resource using the original identity resolution.</summary>
    /// <param name="entry">The original resource identity.</param>
    /// <returns>The selected original payload.</returns>
    public byte[] LoadResourceBytesById(ResourceEntry entry) => Source.LoadResourceBytesById(entry);

    /// <summary>Opens an independent cursor without copying the captured resource.</summary>
    /// <param name="entry">The original resource identity.</param>
    /// <param name="cancellationToken">Cancels cursor admission without being retained by the facade.</param>
    /// <returns>A cursor borrowing the session-owned immutable payload.</returns>
    public Stream OpenResourceRead(ResourceEntry entry, CancellationToken cancellationToken = default) =>
        Source.OpenResourceRead(entry, cancellationToken);

    /// <summary>Closes this facade while leaving the original captured module owned by its source session.</summary>
    public void Dispose() => _source = null;

    /// <summary>Rejects access through a facade whose local lifetime has ended.</summary>
    private IResourceContainer Source
    {
        get
        {
            var current = _source;
            ObjectDisposedException.ThrowIf(current is null, this);
            return current;
        }
    }
}
