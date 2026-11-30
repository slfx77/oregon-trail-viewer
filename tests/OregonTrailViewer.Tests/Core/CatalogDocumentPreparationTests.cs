using System.Globalization;
using System.Text.Json;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Localization;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks exact metadata, occurrence identity and borrowed lifetime without a resource payload.</summary>
public sealed class CatalogDocumentPreparationTests
{
    private static readonly JsonSerializerOptions OriginalOutputJson = new() { WriteIndented = true };
    private static readonly string[] ExpectedResourceLanguages = ["none", "none", "0", "1033"];

    /// <summary>Localized labels leave original JSON, ignored fields and all invariant values unchanged.</summary>
    [Fact]
    public async Task OriginalJsonAndPropertyValuesRemainExactAcrossDisplayCatalogs()
    {
        await using var session = new BrowserSession();
        await session.ReplaceAsync(new MetadataOnlySource(), TestContext.Current.CancellationToken);
        var entry = new AssetCatalogEntry("  {identity}\r\n", "folder/Ω.dll", "Resource", 123456789,
            new ResourceEntry(ResourceId.FromName("  TYPE {0}  "), ResourceId.FromId(12), 0x409),
            "unopened-source-path", new ScanNode(NodeKind.RcDataText, "ignored node", "unopened-node-path"));
        var document = CatalogDocumentPreparation.Create(entry, session.Current!);
        var english = new LabelCatalog(CultureInfo.GetCultureInfo("en-US"), "English:");
        var german = new LabelCatalog(CultureInfo.GetCultureInfo("de-DE"), "Deutsch:");
        var expectedJson = JsonSerializer.Serialize(entry, OriginalOutputJson);
        Assert.Equal(expectedJson, document.Text!.Resolve(english));
        Assert.Equal(expectedJson, document.Text.Resolve(german));
        Assert.DoesNotContain(nameof(AssetCatalogEntry.SourcePath), expectedJson, StringComparison.Ordinal);
        Assert.DoesNotContain(nameof(AssetCatalogEntry.ConvertibleNode), expectedJson, StringComparison.Ordinal);
        string[] expectedValues =
        [
            entry.Id, entry.RelativePath, entry.Kind, "123456789", "true", "name:  TYPE {0}  ", "id:12", "1033"
        ];
        Assert.Equal(expectedValues, document.Properties.Select(property => property.Value.Resolve(english)));
        Assert.Equal(expectedValues, document.Properties.Select(property => property.Value.Resolve(german)));
        string[] keys =
        [
            "Data.Property.Identity", "Data.Property.RelativePath", "Data.Property.Kind", "Data.Property.SizeBytes",
            "Data.Property.CanConvert", "Data.Property.ResourceType", "Data.Property.ResourceName",
            "Data.Property.ResourceLanguage"
        ];
        Assert.Equal(keys.Select(english.GetString), document.Properties.Select(property => property.Name.Resolve(english)));
        Assert.Equal(keys.Select(german.GetString), document.Properties.Select(property => property.Name.Resolve(german)));
        Assert.Equal("English:Data.Metadata.Title", document.Title.Resolve(english));
        Assert.Equal("Deutsch:Data.Metadata.Title", document.Title.Resolve(german));
        AssertIdentity(document, session.Current!, entry);
    }

    /// <summary>Equal labels cannot merge numeric, named, absent-language or neutral-language occurrences.</summary>
    [Fact]
    public async Task ResourceDiscriminatorsAndLanguagesKeepDistinctOccurrenceIdentities()
    {
        await using var session = new BrowserSession();
        await session.ReplaceAsync(new MetadataOnlySource(), TestContext.Current.CancellationToken);
        var numeric = new ResourceEntry(ResourceId.FromId(3), ResourceId.FromId(12));
        var entry = new AssetCatalogEntry("same", "same.dll", "Resource", 0, numeric, "unopened", null);
        AssetCatalogEntry[] entries =
        [
            entry,
            entry with { Resource = new ResourceEntry(ResourceId.FromName("3"), ResourceId.FromName("12")) },
            entry with { Resource = numeric with { LanguageId = 0 } },
            entry with { Resource = numeric with { LanguageId = 0x409 } }
        ];
        var documents = entries.Select(item => CatalogDocumentPreparation.Create(item, session.Current!)).ToArray();
        var labels = new LabelCatalog(CultureInfo.InvariantCulture, "");
        Assert.Equal("id:3", Value(documents[0], "Data.Property.ResourceType", labels));
        Assert.Equal("name:3", Value(documents[1], "Data.Property.ResourceType", labels));
        Assert.Equal("id:12", Value(documents[0], "Data.Property.ResourceName", labels));
        Assert.Equal("name:12", Value(documents[1], "Data.Property.ResourceName", labels));
        Assert.Equal(ExpectedResourceLanguages,
            documents.Select(document => Value(document, "Data.Property.ResourceLanguage", labels)));
        Assert.All(documents, document => Assert.Equal("false", Value(document, "Data.Property.CanConvert", labels)));
        for (var index = 0; index < entries.Length; index++)
        {
            AssertIdentity(documents[index], session.Current!, entries[index]);
            if (index > 0) Assert.NotSame(documents[0].Domain.CatalogIdentity, documents[index].Domain.CatalogIdentity);
        }
    }

    /// <summary>Metadata preparation neither changes conversion state nor reads or retains the source payload.</summary>
    [Fact]
    public async Task CopiesValuesWithoutMutatingNodesReadingPayloadsOrRetainingSourceOwnership()
    {
        await using var session = new BrowserSession();
        var source = new MetadataOnlySource();
        await session.ReplaceAsync(source, TestContext.Current.CancellationToken);
        var snapshot = session.Current!;
        var node = new ScanNode(NodeKind.LooseBmp, "original", "not-a-readable-file")
        {
            IsChecked = true,
            Detail = "original detail"
        };
        var entry = new AssetCatalogEntry("original.bmp", "original.bmp", "File", 7, null, node.FilePath, node);
        var originalJson = JsonSerializer.Serialize(entry, OriginalOutputJson);
        var document = CatalogDocumentPreparation.Create(entry, snapshot);
        Assert.True(node.IsChecked);
        Assert.Equal("original detail", node.Detail);
        Assert.Empty(node.Children);
        Assert.Equal(originalJson, JsonSerializer.Serialize(entry, OriginalOutputJson));
        Assert.Equal(5, document.Properties.Count);
        node.IsChecked = false;
        node.Detail = "changed after preparation";
        await session.ReplaceAsync(new MetadataOnlySource(), TestContext.Current.CancellationToken);
        Assert.Equal(1, source.DisposeCount);
        var labels = new LabelCatalog(CultureInfo.InvariantCulture, "");
        Assert.Equal(originalJson, document.Text!.Resolve(labels));
        Assert.Equal("true", Value(document, "Data.Property.CanConvert", labels));
        AssertIdentity(document, snapshot, entry);
    }

    /// <summary>A retired generation cannot publish metadata and a replacement keeps its new source identity.</summary>
    [Fact]
    public async Task RetiredSnapshotIsRejectedBeforePublication()
    {
        await using var session = new BrowserSession();
        await session.ReplaceAsync(new MetadataOnlySource(), TestContext.Current.CancellationToken);
        var original = session.Current!;
        var entry = new AssetCatalogEntry("same", "same", "File", 0, null, "unopened", null);
        var before = CatalogDocumentPreparation.Create(entry, original);
        await session.ReplaceAsync(new MetadataOnlySource(), TestContext.Current.CancellationToken);
        var failure = Assert.ThrowsAny<OperationCanceledException>(() => CatalogDocumentPreparation.Create(entry, original));
        Assert.Equal(original.CancellationToken, failure.CancellationToken);
        var after = CatalogDocumentPreparation.Create(entry, session.Current!);
        Assert.NotSame(before.Domain.SourceIdentity, after.Domain.SourceIdentity);
        Assert.NotEqual(before.Domain.SourceGeneration, after.Domain.SourceGeneration);
        AssertIdentity(after, session.Current!, entry);
    }

    /// <summary>Looks up one resource-labeled property without depending on application translations.</summary>
    /// <param name="document">The prepared metadata document.</param>
    /// <param name="key">The invariant field-label key.</param>
    /// <param name="catalog">The display catalog used to resolve the label and value.</param>
    /// <returns>The sole matching property's resolved value.</returns>
    private static string Value(StructuredDocument document, string key, IStringCatalog catalog) =>
        Assert.Single(document.Properties, property => property.Name.Resolve(catalog) == catalog.GetString(key))
            .Value.Resolve(catalog);

    /// <summary>Requires borrowed source and catalog references instead of equal paths or serialized labels.</summary>
    /// <param name="document">The prepared metadata document.</param>
    /// <param name="snapshot">The exact expected source generation.</param>
    /// <param name="entry">The original catalog occurrence.</param>
    private static void AssertIdentity(StructuredDocument document, BrowserSnapshot snapshot, AssetCatalogEntry entry)
    {
        Assert.Same(snapshot.Source, document.Domain.SourceIdentity);
        Assert.Equal(snapshot.Generation, document.Domain.SourceGeneration);
        Assert.Same(entry, document.Domain.CatalogIdentity);
        Assert.Same(typeof(CatalogDocumentPreparation), document.Domain.ProviderIdentity);
        Assert.Same(typeof(AssetCatalogEntry), document.Domain.GranularityIdentity);
        Assert.Equal(1, document.Domain.TargetCount);
        Assert.NotNull(document.Target);
        Assert.Same(document.Domain, document.Target.Domain);
        Assert.Equal(0, document.Target.OccurrenceIndex);
    }

    /// <summary>Changes every label while leaving raw source text and invariant scalars observable.</summary>
    /// <param name="culture">The display culture for formatted resource arguments.</param>
    /// <param name="prefix">The visible marker distinguishing this display catalog.</param>
    private sealed class LabelCatalog(CultureInfo culture, string prefix) : IStringCatalog
    {
        /// <summary>Gets the test's display culture.</summary>
        public CultureInfo Culture => culture;

        /// <summary>Marks a resolved label so literal keys cannot satisfy localization assertions.</summary>
        /// <param name="key">The invariant resource key.</param>
        /// <returns>The catalog marker followed by the unchanged key.</returns>
        public string GetString(string key) => prefix + key;

        /// <summary>Formats a marked label using this catalog's display culture.</summary>
        /// <param name="key">The invariant composite-format resource key.</param>
        /// <param name="arguments">The values substituted into the resolved label.</param>
        /// <returns>The formatted marked label.</returns>
        public string Format(string key, params object?[] arguments) => string.Format(Culture, GetString(key), arguments);
    }

    /// <summary>Rejects both catalog enumeration and payload reads so metadata cannot acquire an I/O dependency.</summary>
    private sealed class MetadataOnlySource : IAssetSource
    {
        /// <summary>Gets a shared textual ID that cannot distinguish source object identities.</summary>
        public string Id => "metadata-only";

        /// <summary>Gets the source's test display label.</summary>
        public string DisplayName => "Metadata only";

        /// <summary>Gets the source's invariant path comparison policy.</summary>
        public StringComparer PathComparer => StringComparer.Ordinal;

        /// <summary>Gets the number of completed source retirement calls.</summary>
        public int DisposeCount { get; private set; }

        /// <summary>Rejects unexpected catalog access during metadata preparation.</summary>
        /// <param name="prefix">The unused requested directory.</param>
        /// <param name="cancellationToken">The unused enumeration token.</param>
        /// <returns>No result; every invocation fails.</returns>
        /// <exception cref="InvalidOperationException">Metadata preparation attempted source enumeration.</exception>
        public IAsyncEnumerable<AssetEntry> EnumerateAsync(string? prefix = null,
            CancellationToken cancellationToken = default) => throw new InvalidOperationException("Metadata must not enumerate the source.");

        /// <summary>Rejects unexpected payload access during metadata preparation.</summary>
        /// <param name="reference">The unused requested asset identity.</param>
        /// <param name="cancellationToken">The unused payload-read token.</param>
        /// <returns>No result; every invocation fails.</returns>
        /// <exception cref="InvalidOperationException">Metadata preparation attempted to open a payload.</exception>
        public ValueTask<Stream> OpenReadAsync(AssetReference reference, CancellationToken cancellationToken = default) =>
            throw new InvalidOperationException("Metadata must not open a payload.");

        /// <summary>Records source retirement so an accidentally retained lease remains observable.</summary>
        /// <returns>An already completed retirement operation.</returns>
        public ValueTask DisposeAsync()
        {
            DisposeCount++;
            return ValueTask.CompletedTask;
        }
    }
}
