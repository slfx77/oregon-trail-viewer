namespace OregonTrailViewer.Core.Browsing;

/// <summary>The original catalog and conversion tree built from the same source scan.</summary>
/// <param name="Scan">The application conversion tree with borrowed captured-resource inputs.</param>
/// <param name="Catalog">The exact original resource and loose-file identities from that scan.</param>
public sealed record ExploreContent(ScanResult Scan, IReadOnlyList<AssetCatalogEntry> Catalog);
