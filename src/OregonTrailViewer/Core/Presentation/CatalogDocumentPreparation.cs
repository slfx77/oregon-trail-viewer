using System.Globalization;
using System.Text.Json;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Inspection;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Copies original catalog metadata into shared property rows and preserves its invariant JSON.</summary>
/// <remarks>
/// The caller verifies exact catalog membership and retains the source while creating the document.
/// The result borrows identity markers and owns immutable display values, without opening payloads or acquiring leases.
/// </remarks>
public static class CatalogDocumentPreparation
{
    private static readonly JsonSerializerOptions MetadataJson = new() { WriteIndented = true };

    /// <summary>Creates localized field labels over exact catalog values without reading the resource.</summary>
    /// <param name="entry">The caller-validated original catalog occurrence.</param>
    /// <param name="snapshot">The borrowed source generation that owns the occurrence.</param>
    /// <returns>Copied property values and the original indented JSON, bound to one exact occurrence.</returns>
    /// <exception cref="ArgumentNullException">The entry or snapshot is null.</exception>
    /// <exception cref="OperationCanceledException">The source generation has retired before publication.</exception>
    public static StructuredDocument Create(AssetCatalogEntry entry, BrowserSnapshot snapshot)
    {
        ArgumentNullException.ThrowIfNull(entry);
        ArgumentNullException.ThrowIfNull(snapshot);
        snapshot.CancellationToken.ThrowIfCancellationRequested();
        var domain = new InspectionDomain(snapshot.Source, snapshot.Generation, entry,
            typeof(CatalogDocumentPreparation), typeof(AssetCatalogEntry), 1);
        List<DocumentProperty> properties =
        [
            Property("Data.Property.Identity", entry.Id),
            Property("Data.Property.RelativePath", entry.RelativePath),
            Property("Data.Property.Kind", entry.Kind),
            Property("Data.Property.SizeBytes", entry.SizeBytes.ToString(CultureInfo.InvariantCulture)),
            Property("Data.Property.CanConvert", entry.CanConvert ? "true" : "false")
        ];
        if (entry.Resource is { } resource)
        {
            properties.Add(Property("Data.Property.ResourceType", ResourceValue(resource.Type)));
            properties.Add(Property("Data.Property.ResourceName", ResourceValue(resource.Name)));
            properties.Add(Property("Data.Property.ResourceLanguage",
                resource.LanguageId?.ToString(CultureInfo.InvariantCulture) ?? "none"));
        }
        var document = new StructuredDocument(domain, DocumentText.Resource("Data.Metadata.Title"),
            new InspectionTarget(domain, 0), properties: properties,
            text: DocumentText.Raw(JsonSerializer.Serialize(entry, MetadataJson)));
        snapshot.CancellationToken.ThrowIfCancellationRequested();
        return document;
    }

    /// <summary>Keeps application-local display labels separate from already formatted invariant values.</summary>
    /// <param name="key">The existing window catalog's field-label key.</param>
    /// <param name="value">The exact source value or invariant scalar representation.</param>
    /// <returns>An immutable row that can be relabeled without changing its value.</returns>
    private static DocumentProperty Property(string key, string value) =>
        new(DocumentText.Resource(key), DocumentText.Raw(value));

    /// <summary>Distinguishes numeric and named identifiers even when their displayed characters would collide.</summary>
    /// <param name="identity">The original numeric-or-named resource identifier.</param>
    /// <returns>An invariant discriminator followed by the numeric ID or unchanged resource name.</returns>
    private static string ResourceValue(ResourceId identity) => identity.IsName
        ? "name:" + identity.Name
        : "id:" + identity.Id.ToString(CultureInfo.InvariantCulture);
}
