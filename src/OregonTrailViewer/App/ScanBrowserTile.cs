using System.Diagnostics.CodeAnalysis;
using System.Globalization;
using OregonTrailViewer.Core;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Presentation;
using Slfx77.Multitool.WinUI.Images;

namespace OregonTrailViewer;

/// <summary>Adapts an original scan occurrence to shared thumbnails without owning preview or export selection.</summary>
internal sealed class ScanBrowserTile : ThumbnailItem<ScanNode>
{
    private IStringCatalog _catalog;
    private IStringCatalog _sizes;

    /// <summary>Retains the exact source occurrence and its original display name.</summary>
    /// <param name="node">The original scanned node, including its native resource and language identity.</param>
    /// <param name="catalog">The owning window's current application display catalog.</param>
    /// <param name="sizes">Shared's texts in the same language, for the file's size.</param>
    /// <exception cref="ArgumentNullException">The source node or a catalog is null.</exception>
    [SetsRequiredMembers]
    internal ScanBrowserTile(ScanNode node, IStringCatalog catalog, IStringCatalog sizes)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(catalog);
        ArgumentNullException.ThrowIfNull(sizes);
        Reference = node;
        DisplayName = node.DisplayName;
        _catalog = catalog;
        _sizes = sizes;
        RefreshMetadata(catalog);
    }

    /// <summary>Shows inspected audio duration, known image dimensions, "Module" for a module, or the original source detail.</summary>
    public override string Caption
    {
        get
        {
            if (Reference.Kind == NodeKind.Container)
            {
                return _catalog.GetString("Files.Tile.Module");
            }
            if (IsAudio)
                return MediaMetadata?.Duration is { } duration
                    ? FormatDuration(duration) : _catalog.GetString("Assets.DurationUnknown");
            if (IsImage)
            {
                if (Reference.BitmapWidth is > 0 and var width && Reference.BitmapHeight is > 0 and var height)
                    return FormatDimensions(width, height);
                if (MediaMetadata is { VideoWidth: > 0 and var mediaWidth, VideoHeight: > 0 and var mediaHeight })
                    return FormatDimensions(mediaWidth, mediaHeight);
            }
            return Reference.Detail;
        }
    }

    /// <summary>Preserves the original detail and size alongside the compact caption in the shared list fallback.</summary>
    public override string ListCaption => string.Join(" · ",
        new[] { Caption, Reference.Detail, Reference.SizeDisplay }
            .Where(static value => !string.IsNullOrEmpty(value)).Distinct(StringComparer.Ordinal));

    /// <summary>Requests work only for image or audio occurrences supported by the application producer.</summary>
    public override bool CanRequestThumbnail => IsImage || IsAudio;

    /// <summary>Uses native folder, container, text, image and audio markers without implying successful decoding.</summary>
    public override string NoArtworkGlyph => Reference.Kind switch
    {
        NodeKind.Folder => "\uE8B7",
        NodeKind.Container => "\uE8F1",
        NodeKind.StringTable or NodeKind.RcDataText => "\uE8A5",
        _ when IsAudio => "\uE8D6",
        _ when IsImage => "\uE91B",
        _ => "\uE7C3"
    };

    /// <summary>A module shows as a box named by its file type, as the designs draw DLL and EXE files.</summary>
    public override bool IsContainer => Reference.Kind == NodeKind.Container;

    /// <summary>The module's file type, such as DLL; other files show their picture or glyph.</summary>
    public override string TypeLabel => Reference.Kind == NodeKind.Container
        ? Path.GetExtension(Reference.DisplayName).TrimStart('.').ToUpperInvariant()
        : string.Empty;

    /// <summary>The file's size at the end of the caption line; folders and modules show none.</summary>
    public override string Detail => Reference.Kind is NodeKind.Folder or NodeKind.Container || Reference.SizeBytes <= 0
        ? string.Empty
        : SizeText.Format(Reference.SizeBytes, _sizes);

    /// <summary>No provenance or operation badge is inferred from a source kind.</summary>
    public override string Badge => string.Empty;

    /// <summary>Retains every original list field, full path and native resource identity for tooltips and accessibility.</summary>
    public override string Metadata => string.Join(Environment.NewLine, new[]
    {
        Field("Assets.Name", Reference.DisplayName),
        Field("Assets.Details", Reference.Detail),
        Field("Assets.Size", Reference.SizeDisplay),
        Caption,
        Reference.FilePath,
        Reference.Kind.ToString(),
        "SizeBytes=" + Reference.SizeBytes.ToString(CultureInfo.InvariantCulture),
        Reference.ResourceTypeId is { } type ? "ResourceTypeId=" + FormatResourceNumber(type) : string.Empty,
        Reference.ResourceNameId is { } name ? "ResourceNameId=" + FormatResourceNumber(name) : string.Empty,
        Reference.ResourceNameString is { } text ? "ResourceNameString=" + text : string.Empty,
        Reference.ResourceLanguageId is { } language
            ? Field("Assets.ResourceLanguage", FormatResourceNumber(language)) : string.Empty
    }.Where(static value => !string.IsNullOrEmpty(value)).Distinct(StringComparer.Ordinal));

    /// <summary>Whether this source occurrence has an application image decoder.</summary>
    private bool IsImage => Reference.Kind is NodeKind.BitmapDescriptor or NodeKind.RawBitmap
        or NodeKind.StandardBitmap or NodeKind.Cursor or NodeKind.Icon or NodeKind.LooseBmp;

    /// <summary>Whether this source occurrence has an application audio decoder.</summary>
    private bool IsAudio => Reference.Kind is NodeKind.LooseWav or NodeKind.EmbeddedWav or NodeKind.LooseMid;

    /// <summary>Refreshes only display bindings while retaining source identity, artwork and borrowed check callbacks.</summary>
    /// <param name="catalog">The owning window's replacement application catalog.</param>
    /// <param name="sizes">Shared's texts in the same language, for the file's size.</param>
    /// <exception cref="ArgumentNullException">A catalog is null.</exception>
    internal void SetDisplayCatalog(IStringCatalog catalog, IStringCatalog sizes)
    {
        ArgumentNullException.ThrowIfNull(catalog);
        ArgumentNullException.ThrowIfNull(sizes);
        _catalog = catalog;
        _sizes = sizes;
        RefreshMetadata(catalog);
    }

    /// <summary>Labels an original metadata value without shortening or translating its source contents.</summary>
    /// <param name="key">The application's display-label resource key.</param>
    /// <param name="value">The complete original value, or empty when unavailable.</param>
    /// <returns>A localized field label followed by the original value, or an empty field.</returns>
    private string Field(string key, string value) => value.Length == 0 ? string.Empty
        : _catalog.GetString(key) + ": " + value;

    /// <summary>Formats complete elapsed hours or minutes without wrapping a duration at one day.</summary>
    /// <param name="duration">The nonnegative inspected media duration.</param>
    /// <returns>Invariant minutes and seconds, with complete hours when at least one hour is known.</returns>
    private static string FormatDuration(TimeSpan duration)
    {
        var seconds = duration.Ticks / TimeSpan.TicksPerSecond;
        return seconds >= 3600
            ? string.Create(CultureInfo.InvariantCulture, $"{seconds / 3600}:{seconds / 60 % 60:00}:{seconds % 60:00}")
            : string.Create(CultureInfo.InvariantCulture, $"{seconds / 60}:{seconds % 60:00}");
    }

    /// <summary>Formats known source dimensions independently of thumbnail display size.</summary>
    /// <param name="width">The positive original width in pixels.</param>
    /// <param name="height">The positive original height in pixels.</param>
    /// <returns>The invariant source width and height.</returns>
    private static string FormatDimensions(int width, int height) =>
        string.Create(CultureInfo.InvariantCulture, $"{width} × {height}");

    /// <summary>Formats a native numeric resource identity without applying display-language digit formatting.</summary>
    /// <param name="value">The original resource type, name or language number.</param>
    /// <returns>A hexadecimal identity with at least four digits.</returns>
    private static string FormatResourceNumber(int value) => "0x" + value.ToString("X4", CultureInfo.InvariantCulture);
}
