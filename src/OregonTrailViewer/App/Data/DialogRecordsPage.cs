using System.Globalization;
using Microsoft.UI.Xaml;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.Core.Records;
using Slfx77.Multitool.WinUI.Data;
using Slfx77.Multitool.WinUI.Records;

namespace OregonTrailViewer.Data;

internal sealed class DialogRecordsPage(LocalizationController localization, Func<string, int, Task> showInLayouts)
    : IAsyncDisposable
{
    private RecordBrowserView? _view;

    internal UIElement CreateView()
    {
        var view = new RecordBrowserView();
        view.Initialize(localization);
        view.SelectionChanged += OnSelectionChanged;
        view.LinkInvoked += OnLinkInvoked;
        _view = view;
        return view;
    }

    internal async Task FillAsync(IAssetSource source, IReadOnlyList<AssetCatalogEntry> catalog,
        DataTabFillContext context, CancellationToken token)
    {
        var records = await Task.Run(async () =>
        {
            var dialogs = await ReadDialogsAsync(source, catalog, token).ConfigureAwait(false);
            var books = await GuideBookLayout.ReadAsync(source, catalog, token).ConfigureAwait(false);
            return (Dialogs: dialogs, Books: books);
        }, token);
        token.ThrowIfCancellationRequested();
        if (records.Dialogs.Count == 0 && records.Books.Count == 0)
        {
            context.MarkEmpty(DocumentText.Resource("Data.Dialog.None"));
        }

        _view!.SetRecords(records.Dialogs.Select(ToRecordNode).Concat(records.Books.Select(ToBookNode)).ToArray());
    }

    internal void Clear() => _view?.SetRecords([]);

    public async ValueTask DisposeAsync()
    {
        if (_view is not null)
        {
            _view.SelectionChanged -= OnSelectionChanged;
            _view.LinkInvoked -= OnLinkInvoked;
            await _view.DisposeAsync();
            _view = null;
        }
    }

    private static async Task<IReadOnlyList<DialogRecord>> ReadDialogsAsync(IAssetSource source,
        IReadOnlyList<AssetCatalogEntry> catalog, CancellationToken token)
    {
        var entries = new List<DialogRecord>();
        foreach (var entry in catalog.Where(Win32DialogRecords.IsDialog))
        {
            token.ThrowIfCancellationRequested();
            try
            {
                var template = await Win32DialogRecords.ReadAsync(source, entry, token).ConfigureAwait(false);
                entries.Add(new DialogRecord(entry, template));
            }
            catch (Exception ex) when (ex is InvalidDataException or EndOfStreamException)
            {
                // Keep the source identity visible even if this one template cannot be interpreted.
                entries.Add(new DialogRecord(entry, null));
            }
        }

        return entries;
    }

    private static RecordNode ToRecordNode(DialogRecord record) => new(record.Entry.Id, record.Title)
    {
        Id = record.Resource.Name.ToString(),
        Detail = record.Entry.RelativePath,
        Count = record.Template?.Controls.Count,
        Data = record
    };

    private void OnSelectionChanged(object? sender, RecordSelection? selection)
    {
        if (sender is RecordBrowserView view && selection is not null)
        {
            switch (selection.Record.Data)
            {
                case DialogRecord dialog:
                    view.ShowRecord(selection, CreateDocument(dialog));
                    break;
                case GuidePageRecord page:
                    view.ShowRecord(selection, CreateGuidePageDocument(page));
                    break;
            }
        }
    }

    private async void OnLinkInvoked(object? sender, RecordLinkInvokedEventArgs e)
    {
        if (e.LinkTarget is GuidePageRecord page)
        {
            await showInLayouts(page.BookId, page.Index);
        }
    }

    private RecordNode ToBookNode(GuideBookLayout book)
    {
        var nodes = book.Pages.Select((page, index) =>
        {
            var record = new GuidePageRecord(book.RecordId, index, book.Pages.Count, page);
            return new RecordNode(page.Entry.Id, PageTitle(record))
            {
                Id = $"0x{page.Entry.Resource!.Value.Name.Id:X4}",
                Kind = Text("Data.GuideBook.Entry"),
                Detail = Text("Data.GuideBook.Page", index + 1, book.Pages.Count),
                Data = record
            };
        }).ToArray();
        return new RecordNode($"{book.RecordId}/pages", Text("Data.GuideBook.Entries"))
        {
            Detail = book.Module,
            Count = nodes.Length,
            LoadChildrenAsync = token =>
            {
                token.ThrowIfCancellationRequested();
                return ValueTask.FromResult<IReadOnlyList<RecordNode>>(nodes);
            }
        };
    }

    private string PageTitle(GuidePageRecord record) => string.IsNullOrWhiteSpace(record.Page.Title)
        ? Text("Data.GuideBook.Page", record.Index + 1, record.Count)
        : record.Page.Title;

    private RecordDocument CreateGuidePageDocument(GuidePageRecord record)
    {
        var resource = record.Page.Entry.Resource!.Value;
        RecordSection[] sections =
        [
            new(Text("Data.GuideBook.Entry"), [
                new RecordField("", Text("Data.GuideBook.ViewInLayouts")) { LinkTarget = record },
                new RecordField("", record.Page.Body)
            ]),
            new(Text("Data.GuideBook.Source"), [
                Field("Data.Property.RelativePath", record.Page.Entry.RelativePath),
                Field("Data.Property.ResourceName", $"RT_RCDATA 0x{resource.Name.Id:X4}"),
                Field("Data.Property.ResourceLanguage", $"0x{resource.LanguageId:X4}")
            ])
        ];
        return new RecordDocument(PageTitle(record), Text("Data.GuideBook.Page", record.Index + 1, record.Count), sections);
    }

    private RecordDocument CreateDocument(DialogRecord record)
    {
        var fields = new List<RecordField>
        {
            Field("Data.Property.ResourceName", record.Resource.Name.ToString()),
            Field("Data.Property.RelativePath", record.Entry.RelativePath),
            Field("Data.Property.ResourceLanguage", $"0x{record.Resource.LanguageId:X4}")
        };
        if (record.Template is not { } template)
        {
            fields.Add(Field("Data.Dialog.Template", Text("Data.Dialog.Invalid")));
            var section = new RecordSection(Text("Data.Dialog.Template"), fields);
            return new RecordDocument(record.Title, null, new[] { section });
        }

        fields.Add(Field("Data.Dialog.Bounds", Bounds(template.Bounds)));
        fields.Add(Field("Data.Dialog.Style", $"0x{template.Style:X8}"));
        fields.Add(Field("Data.Dialog.ExtendedStyle", $"0x{template.ExtendedStyle:X8}"));
        AddResourceField(fields, "Data.Dialog.Menu", template.Menu);
        AddResourceField(fields, "Data.Dialog.Class", template.Class);
        if (template.Typeface is not null)
        {
            fields.Add(Field("Data.Dialog.Font", Text("Data.Dialog.FontValue", template.Typeface, template.PointSize)));
        }

        var controls = template.Controls.Select(control =>
        {
            var properties = new List<RecordField>
            {
                Field("Data.Dialog.Bounds", Bounds(control.Bounds)),
                Field("Data.Dialog.Style", $"0x{control.Style:X8}"),
                Field("Data.Dialog.ExtendedStyle", $"0x{control.ExtendedStyle:X8}")
            };
            AddResourceField(properties, "Data.Dialog.Class", control.Class);
            AddResourceField(properties, "Data.Dialog.Title", control.Title);
            return new RecordField($"0x{control.Id:X4}", control.Title?.ToString() ?? control.Class?.ToString() ?? "")
            {
                Children = properties
            };
        }).ToArray();
        RecordSection[] sections =
        [
            new(Text("Data.Dialog.Template"), fields),
            new(Text("Data.Dialog.Controls"), controls) { Count = controls.Length }
        ];
        return new RecordDocument(record.Title, null, sections);
    }

    private void AddResourceField(List<RecordField> fields, string key, ResourceId? id)
    {
        if (id is { } value)
        {
            fields.Add(Field(key, value.ToString()));
        }
    }

    private RecordField Field(string key, string value) => new(Text(key), value);

    private string Text(string key, params object?[] args) => localization.Language.Format(key, args);

    private static string Bounds(DialogBounds bounds) =>
        string.Create(CultureInfo.InvariantCulture, $"({bounds.X}, {bounds.Y}) {bounds.Width} × {bounds.Height}");

    private sealed record DialogRecord(AssetCatalogEntry Entry, Win32DialogTemplate? Template)
    {
        internal ResourceEntry Resource => Entry.Resource!.Value;

        internal string Title => Template is { Title.Length: > 0 } template ? template.Title : Resource.Name.ToString();
    }

    private sealed record GuidePageRecord(string BookId, int Index, int Count, GuideBookPage Page);
}
