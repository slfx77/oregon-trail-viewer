using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Presentation;

internal sealed record GuideBookPage(AssetCatalogEntry Entry, string Title, string Body);

internal sealed record GuideBookButton(uint ControlId, DecodedImage Image);

/// <summary>The original Guide Book material retained independently of the current Oregon source.</summary>
internal sealed record GuideBookLayout(string RecordId, string Module, Win32DialogTemplate Dialog,
    IReadOnlyList<GuideBookPage> Pages, IReadOnlyList<GuideBookButton> Buttons)
{
    internal const uint BodyControl = 23000;
    internal const uint Play = 306;
    internal const uint Stop = 307;
    internal const uint Previous = 315;
    internal const uint Next = 316;

    private const ushort GuideBookDialog = 250;
    private const ushort FirstPageData = 0x5654;
    private const int FirstPageTitle = 2000;
    private const int PageCount = 73;

    private static readonly (uint ControlId, ushort ResourceId)[] ButtonResources =
    [
        (300, 0x2826), (Play, 0x282c), (Stop, 0x282e),
        (Previous, 0x2830), (Next, 0x2832), (310, 0x2834)
    ];

    internal static bool IsGuideBook(AssetCatalogEntry entry) =>
        Win32DialogRecords.IsDialog(entry) &&
        entry.Resource is { Name.IsName: false, Name.Id: GuideBookDialog } &&
        Path.GetFileName(entry.RelativePath).Equals("Oregon32.dll", StringComparison.OrdinalIgnoreCase);

    /// <summary>Reads the dialog, archived page text and executable's original unpressed button artwork.</summary>
    internal static async Task<IReadOnlyList<GuideBookLayout>> ReadAsync(IAssetSource source,
        IReadOnlyList<AssetCatalogEntry> catalog, CancellationToken token)
    {
        var result = new List<GuideBookLayout>();
        foreach (var template in catalog.Where(IsGuideBook))
        {
            token.ThrowIfCancellationRequested();
            var folder = Path.GetDirectoryName(template.RelativePath);
            var language = template.Resource!.Value.LanguageId!.Value;
            var library = catalog.Where(entry => entry.Resource is { LanguageId: not null } &&
                StringComparer.Ordinal.Equals(entry.RelativePath, template.RelativePath)).ToArray();
            var executable = catalog.Where(entry => entry.Resource is { LanguageId: not null } &&
                Path.GetFileName(entry.RelativePath).Equals("Oregon32.exe", StringComparison.OrdinalIgnoreCase) &&
                StringComparer.Ordinal.Equals(Path.GetDirectoryName(entry.RelativePath), folder)).ToArray();

            var pageEntries = Enumerable.Range(FirstPageData, PageCount)
                .Select(id => FindResource(library, PeResources.RtRcData, (ushort)id, language))
                .OfType<AssetCatalogEntry>()
                .Where(entry => entry.ConvertibleNode?.Kind == NodeKind.RcDataText).ToArray();
            var buttonNodes = ButtonResources.Select(button =>
                (button.ControlId, Node: FindResource(executable, PeResources.PositionedBitmapType,
                    button.ResourceId, language)?.ConvertibleNode)).ToArray();
            if (pageEntries.Length != PageCount || buttonNodes.Any(button => button.Node?.Kind != NodeKind.BitmapDescriptor))
            {
                continue;
            }

            var dialog = await Win32DialogRecords.ReadAsync(source, template, token).ConfigureAwait(false);
            if (!dialog.Controls.Any(control => control.Id == BodyControl) ||
                ButtonResources.Any(button => !dialog.Controls.Any(control => control.Id == button.ControlId)))
            {
                continue;
            }

            var titles = await ReadPageTitlesAsync(source, library, language, token).ConfigureAwait(false);
            var pages = new GuideBookPage[PageCount];
            for (var index = 0; index < pages.Length; index++)
            {
                var body = RcDataTextConverter.LoadText(pageEntries[index].ConvertibleNode!, token);
                var end = body.IndexOf('\0');
                if (end >= 0)
                {
                    body = body[..end];
                }

                pages[index] = new GuideBookPage(pageEntries[index], titles.GetValueOrDefault(FirstPageTitle + index, ""), body);
            }

            var buttons = buttonNodes.Select(button => new GuideBookButton(button.ControlId,
                BitmapResourceConverter.PrepareImage(button.Node!, token).RenderIndexed(token))).ToArray();
            result.Add(new GuideBookLayout(template.Id, template.RelativePath, dialog, pages, buttons));
        }

        token.ThrowIfCancellationRequested();
        return result;
    }

    private static AssetCatalogEntry? FindResource(IEnumerable<AssetCatalogEntry> entries, ushort type, ushort id,
        ushort language)
    {
        AssetCatalogEntry? neutral = null;
        foreach (var entry in entries)
        {
            if (entry.Resource is not { Type.IsName: false, Name.IsName: false } identity ||
                identity.Type.Id != type || identity.Name.Id != id)
            {
                continue;
            }

            if (identity.LanguageId == language)
            {
                return entry;
            }

            if (identity.LanguageId == 0)
            {
                neutral = entry;
            }
        }

        return neutral;
    }

    private static async Task<Dictionary<int, string>> ReadPageTitlesAsync(IAssetSource source,
        AssetCatalogEntry[] library, ushort language, CancellationToken token)
    {
        var titles = new Dictionary<int, string>();
        const int firstBlock = FirstPageTitle / 16 + 1;
        const int lastBlock = (FirstPageTitle + PageCount - 1) / 16 + 1;
        for (var block = firstBlock; block <= lastBlock; block++)
        {
            token.ThrowIfCancellationRequested();
            if (FindResource(library, PeResources.RtString, (ushort)block, language) is not { } entry)
            {
                continue;
            }

            if (entry.SizeBytes > 16 * (ushort.MaxValue + 1L) * sizeof(char))
            {
                throw new InvalidDataException("The Guide Book title block is too large.");
            }

            var bytes = new byte[checked((int)entry.SizeBytes)];
            await using var input = await source.OpenReadAsync(new AssetReference(source.Id, entry.Id), token)
                .ConfigureAwait(false);
            await input.ReadExactlyAsync(bytes, token).ConfigureAwait(false);
            foreach (var (id, value) in StringTableConverter.ParseStringBlock(bytes, block,
                         StringTableLayout.Utf16Block16, token))
            {
                titles[id] = value;
            }
        }

        return titles;
    }
}
