using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Layouts;

namespace OregonTrailViewer.Data;

/// <summary>Publishes retained Guide Book resources to the Shared Layouts catalog.</summary>
internal sealed class GuideBookLayoutProvider : ILayoutProvider
{
    private readonly IReadOnlyDictionary<string, GuideBookLayout> _books;

    internal GuideBookLayoutProvider(IReadOnlyList<GuideBookLayout> books)
    {
        _books = books.ToDictionary(book => book.RecordId, StringComparer.Ordinal);
        Entries = books.Select(book => new LayoutEntry(Kind, book.RecordId, book.Dialog.Title, book.Module,
            RecordId: book.RecordId)).ToArray();
    }

    public string Kind => "OregonGuideBook";

    public IReadOnlyList<LayoutEntry> Entries { get; }

    public ILayoutDocument Open(LayoutEntry entry, IAssetSource source, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        return new GuideBookDocument(_books[entry.Id]);
    }
}
