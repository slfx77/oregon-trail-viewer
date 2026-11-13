// SPDX-License-Identifier: 0BSD
using OregonTrailViewer.Core;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Supplies an exact resource read and an independently failing close for ownership checks.</summary>
/// <param name="read">The original resource read or failure.</param>
/// <param name="close">The close callback receiving its one-based attempt number.</param>
internal sealed class ResourceRetirementTestContainer(Func<byte[]> read, Action<int>? close = null) : IResourceContainer
{
    /// <summary>Gets the number of original payload reads.</summary>
    public int ReadCalls { get; private set; }

    /// <summary>Gets the number of attempted module retirements.</summary>
    public int CloseAttempts { get; private set; }

    /// <summary>Gets whether an attempted retirement completed successfully.</summary>
    public bool Closed { get; private set; }

    /// <summary>Gets the fixture's resource-container family.</summary>
    public ContainerFormat Format => ContainerFormat.Pe;

    /// <summary>Returns the one synthetic resource identity.</summary>
    /// <returns>The fixed numeric resource identity.</returns>
    public IReadOnlyList<ResourceEntry> EnumerateResources() =>
        [new(ResourceId.FromId(10), ResourceId.FromId(1))];

    /// <summary>Reads the same independently supplied payload for the fixture's numeric identity.</summary>
    /// <param name="typeId">The caller's numeric resource type.</param>
    /// <param name="nameId">The caller's numeric resource name.</param>
    /// <returns>The exact callback result.</returns>
    public byte[] LoadResource(ushort typeId, ushort nameId) =>
        LoadResourceBytesById(new ResourceEntry(ResourceId.FromId(typeId), ResourceId.FromId(nameId)));

    /// <summary>Gets the independently supplied payload's length.</summary>
    /// <param name="typeId">The caller's numeric resource type.</param>
    /// <param name="nameId">The caller's numeric resource name.</param>
    /// <returns>The supplied payload length.</returns>
    public uint GetResourceSize(ushort typeId, ushort nameId) => (uint)LoadResource(typeId, nameId).Length;

    /// <summary>Returns the requested prefix of the supplied payload.</summary>
    /// <param name="typeId">The caller's numeric resource type.</param>
    /// <param name="nameId">The caller's numeric resource name.</param>
    /// <param name="maxBytes">The largest prefix to return.</param>
    /// <returns>The bounded payload prefix.</returns>
    public byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes) =>
        LoadResource(typeId, nameId).Take(Math.Max(0, maxBytes)).ToArray();

    /// <summary>Invokes the original payload callback while counting read attempts.</summary>
    /// <param name="entry">The resource identity supplied by the production reader.</param>
    /// <returns>The exact callback result.</returns>
    public byte[] LoadResourceBytesById(ResourceEntry entry)
    {
        ObjectDisposedException.ThrowIf(Closed, this);
        ReadCalls++;
        return read();
    }

    /// <summary>Attempts the independently supplied close without claiming success when it throws.</summary>
    public void Dispose()
    {
        CloseAttempts++;
        close?.Invoke(CloseAttempts);
        Closed = true;
    }
}
