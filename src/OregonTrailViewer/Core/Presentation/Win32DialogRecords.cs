using Slfx77.Multitool.Core.Assets;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Reads original Win32 dialog definitions from the source's retained resource streams.</summary>
internal static class Win32DialogRecords
{
    private const ushort DialogResourceType = 5;

    // RT_DIALOG fits within this bound even with large controls and creation data in the retail release.
    private const int MaxTemplateBytes = 4 * 1024 * 1024;

    internal static bool IsDialog(AssetCatalogEntry entry) =>
        entry.Resource is { Type.IsName: false, Type.Id: DialogResourceType, LanguageId: not null };

    internal static async Task<Win32DialogTemplate> ReadAsync(IAssetSource source, AssetCatalogEntry entry,
        CancellationToken cancellationToken)
    {
        if (!IsDialog(entry))
        {
            throw new ArgumentException("Expected a Win32 dialog resource.", nameof(entry));
        }

        if (entry.SizeBytes < 0 || entry.SizeBytes > MaxTemplateBytes)
        {
            throw new InvalidDataException("Win32 dialog template exceeds the supported size.");
        }

        var bytes = new byte[checked((int)entry.SizeBytes)];
        var asset = new AssetReference(source.Id, entry.Id);
        await using var stream = await source.OpenReadAsync(asset, cancellationToken).ConfigureAwait(false);
        await stream.ReadExactlyAsync(bytes, cancellationToken).ConfigureAwait(false);
        cancellationToken.ThrowIfCancellationRequested();
        return Win32DialogTemplate.Read(bytes);
    }
}
