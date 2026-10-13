using System.Runtime.InteropServices;

namespace OregonTrailViewer.Core;

/// <summary>
///     Format-agnostic view over an executable's resource section. Implemented
///     by both <see cref="PeResources.PeModule" /> (PE/LoadLibraryEx) and
///     <see cref="NeResources.NeModule" /> (16-bit NE parsed from file bytes).
/// </summary>
public interface IResourceContainer : IDisposable
{
    ContainerFormat Format { get; }

    /// <summary>The preferred language for references to related resources.</summary>
    ushort? PreferredLanguage => null;

    IReadOnlyList<ResourceEntry> EnumerateResources();

    byte[] LoadResource(ushort typeId, ushort nameId);

    uint GetResourceSize(ushort typeId, ushort nameId);

    /// <summary>Returns the size of an exact resource identity.</summary>
    uint GetResourceSize(ResourceEntry entry) => (uint)LoadResourceBytesById(entry).Length;

    byte[] LoadResourcePreview(ushort typeId, ushort nameId, int maxBytes);

    /// <summary>Reads at most the requested number of bytes from an exact resource identity.</summary>
    byte[] LoadResourcePreview(ResourceEntry entry, int maxBytes) => maxBytes <= 0
        ? [] : LoadResourceBytesById(entry).Take(maxBytes).ToArray();

    byte[] LoadResourceBytesById(ResourceEntry entry);

    /// <summary>Opens original resource bytes, with a buffered compatibility fallback for existing implementations.</summary>
    /// <param name="entry">The original type, name, and optional language identity.</param>
    /// <param name="cancellationToken">Cancels admission; implementations may also observe it during reads.</param>
    /// <returns>A caller-owned read-only stream for the resolved original resource.</returns>
    /// <remarks>The caller must retain this module until the returned stream is closed.</remarks>
    Stream OpenResourceRead(ResourceEntry entry, CancellationToken cancellationToken = default)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var bytes = LoadResourceBytesById(entry);
        cancellationToken.ThrowIfCancellationRequested();
        return new MemoryStream(bytes, writable: false);
    }
}

public enum ContainerFormat
{
    Pe,
    Ne
}

public readonly record struct ResourceId(bool IsName, ushort Id, string? Name)
{
    public static ResourceId FromIntPtr(IntPtr raw)
    {
        var value = raw.ToInt64();
        if (value >> 16 == 0)
        {
            return new ResourceId(false, (ushort)(value & 0xFFFF), null);
        }

        var name = Marshal.PtrToStringUni(raw) ?? string.Empty;
        return new ResourceId(true, 0, name);
    }

    public static ResourceId FromId(ushort id) => new(false, id, null);

    public static ResourceId FromName(string name) => new(true, 0, name);

    public override string ToString() => IsName ? Name ?? string.Empty : $"0x{Id:X4}";
}

public readonly record struct ResourceEntry(ResourceId Type, ResourceId Name, ushort? LanguageId = null);
