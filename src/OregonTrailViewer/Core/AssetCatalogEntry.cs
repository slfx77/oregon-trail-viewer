using System.Text.Json.Serialization;

namespace OregonTrailViewer.Core;

/// <summary>A stable source-relative identity with optional original resource and conversion metadata.</summary>
public sealed record AssetCatalogEntry(string Id, string RelativePath, string Kind, long SizeBytes,
    ResourceEntry? Resource, [property: JsonIgnore] string SourcePath, [property: JsonIgnore] ScanNode? ConvertibleNode)
{
    public bool CanConvert => ConvertibleNode is not null;
}
