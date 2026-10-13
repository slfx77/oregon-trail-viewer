using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Adapts a fixed original-asset catalog to Shared checks independently of conversion checks and preview focus.</summary>
/// <remarks>
/// Entries and source identity are borrowed. The caller validates that the entries belong to the supplied snapshot,
/// retains the source during attachment and captures, and holds its own lease for admitted extraction work.
/// This adapter copies catalog membership, reads no payloads and owns no browser session or source lease.
/// </remarks>
public sealed class CatalogCheckSelection
{
    private readonly Dictionary<string, AssetCatalogEntry> _exportEntries = new(StringComparer.Ordinal);

    /// <summary>Copies the original catalog order and attaches initially unchecked original entries.</summary>
    /// <param name="snapshot">The caller-retained source opening that owns these entries.</param>
    /// <param name="entries">The complete fixed catalog, including assets without converters.</param>
    /// <exception cref="ArgumentNullException">The snapshot or catalog is null.</exception>
    /// <exception cref="ArgumentException">An entry is null or its export identity is repeated or invalid.</exception>
    /// <exception cref="InvalidOperationException">The source opening has retired before attachment completes.</exception>
    public CatalogCheckSelection(BrowserSnapshot snapshot, IReadOnlyList<AssetCatalogEntry> entries)
    {
        ArgumentNullException.ThrowIfNull(snapshot);
        ArgumentNullException.ThrowIfNull(entries);
        var captured = entries.ToArray();
        foreach (var entry in captured)
        {
            if (entry is null) throw new ArgumentException("The catalog cannot contain null entries.", nameof(entries));
            var identity = new AssetReference(snapshot.Source.Id, entry.Id);
            if (!_exportEntries.TryAdd(identity.Path, entry))
                throw new ArgumentException("Every catalog entry must have a unique original export identity.", nameof(entries));
        }
        Entries = Array.AsReadOnly(captured);
        Checks = new AssetCheckSelection<AssetCatalogEntry>(snapshot, Entries,
            static _ => Array.Empty<AssetCatalogEntry>(), entry => new AssetReference(snapshot.Source.Id, entry.Id));
    }

    /// <summary>Gets copied immutable membership in the original supplied catalog order.</summary>
    public IReadOnlyList<AssetCatalogEntry> Entries { get; }

    /// <summary>Gets the Shared controller whose checks never mutate a convertible node or preview selection.</summary>
    public AssetCheckSelection<AssetCatalogEntry> Checks { get; }

    /// <summary>Captures checked original entries in fixed catalog order under Shared's exact-snapshot guard.</summary>
    /// <param name="currentSnapshot">The current source opening already retained by the extraction caller.</param>
    /// <returns>A copied list of exact original entries unaffected by later checks or source replacement.</returns>
    /// <exception cref="InvalidOperationException">The snapshot is foreign or the attached source has retired.</exception>
    public IReadOnlyList<AssetCatalogEntry> CaptureSelected(BrowserSnapshot currentSnapshot) =>
        Array.AsReadOnly(Checks.CaptureSelected(currentSnapshot).Select(identity => _exportEntries[identity.Path]).ToArray());
}
