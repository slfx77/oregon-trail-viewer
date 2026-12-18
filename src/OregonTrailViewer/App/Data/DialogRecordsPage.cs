using System.Globalization;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.Core.Records;
using Slfx77.Multitool.WinUI.Data;
using Slfx77.Multitool.WinUI.Workspaces;

namespace OregonTrailViewer.Data;

/// <summary>The Records tab: Shared's Records page over the Guide Book's entries and the dialog templates.</summary>
internal sealed class DialogRecordsPage(LocalizationController localization, Func<string, int, Task> showInLayouts)
    : IAsyncDisposable
{
    private readonly Border _host = new();
    private RecordsPage? _page;

    internal UIElement CreateView() => _host;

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
            return;
        }

        var data = new OregonRecordSource([.. records.Books.SelectMany(GuideRecords)], [.. records.Dialogs.Select(DialogRecord)],
            localization, OpenLinkAsync);
        var page = await RecordsPage.CreateAsync(data, localization, _page?.View.SelectedType);
        if (token.IsCancellationRequested)
        {
            await page.DisposeAsync();
            token.ThrowIfCancellationRequested();
        }
        await RetireAsync();
        _page = page;
        _host.Child = page.View;
    }

    internal async void Clear() => await RetireAsync();

    public ValueTask DisposeAsync() => RetireAsync();

    private ValueTask RetireAsync()
    {
        var page = _page;
        _page = null;
        _host.Child = null;
        return page?.DisposeAsync() ?? ValueTask.CompletedTask;
    }

    private async Task OpenLinkAsync(object target)
    {
        if (target is GuidePageRecord page)
        {
            await showInLayouts(page.BookId, page.Index);
        }
    }

    private static async Task<IReadOnlyList<DialogEntry>> ReadDialogsAsync(IAssetSource source,
        IReadOnlyList<AssetCatalogEntry> catalog, CancellationToken token)
    {
        var entries = new List<DialogEntry>();
        foreach (var entry in catalog.Where(Win32DialogRecords.IsDialog))
        {
            token.ThrowIfCancellationRequested();
            try
            {
                var template = await Win32DialogRecords.ReadAsync(source, entry, token).ConfigureAwait(false);
                entries.Add(new DialogEntry(entry, template));
            }
            catch (Exception ex) when (ex is InvalidDataException or EndOfStreamException)
            {
                // Keep the source identity visible even if this one template cannot be interpreted.
                entries.Add(new DialogEntry(entry, null));
            }
        }

        return entries;
    }

    // One row per page: its ID, place in the book and the start of its text, compared in the table.
    private IEnumerable<WorkspaceRecord> GuideRecords(GuideBookLayout book) => book.Pages.Select((page, index) =>
    {
        var record = new GuidePageRecord(book.RecordId, index, book.Pages.Count, page);
        var resource = page.Entry.Resource!.Value;
        var id = $"0x{resource.Name.Id:X4}";
        var place = Text("Data.GuideBook.Page", index + 1, book.Pages.Count);
        var line = string.Join(' ', page.Body.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries));
        RecordSection[] sections =
        [
            new(Text("Data.GuideBook.Entry"), [
                new RecordField("", Text("Data.GuideBook.ViewInLayouts")) { LinkTarget = record },
                new RecordField("", page.Body)
            ]),
            new(Text("Data.GuideBook.Source"), [
                Field("Data.Property.RelativePath", page.Entry.RelativePath),
                Field("Data.Property.ResourceName", $"RT_RCDATA {id}"),
                Field("Data.Property.ResourceLanguage", $"0x{resource.LanguageId:X4}")
            ])
        ];
        var fields = new Dictionary<string, string>(StringComparer.Ordinal)
        {
            [Text("Data.Records.Id")] = id,
            [Text("Data.Records.Page")] = (index + 1).ToString(CultureInfo.CurrentCulture),
            [Text("Data.Records.Text")] = line.Length > 48 ? line[..47] + "…" : line
        };
        var name = string.IsNullOrWhiteSpace(page.Title) ? place : page.Title;
        return new WorkspaceRecord(page.Entry.Id, name, $"{Text("Data.GuideBook.Entry")} · {place}", sections, fields)
        {
            Editor = id
        };
    });

    private WorkspaceRecord DialogRecord(DialogEntry record)
    {
        var module = Path.GetFileName(record.Entry.RelativePath);
        var fields = new Dictionary<string, string>(StringComparer.Ordinal)
        {
            [Text("Data.Records.Id")] = record.Resource.Name.ToString(),
            [Text("Data.Records.Module")] = module,
            [Text("Data.Property.ResourceLanguage")] = $"0x{record.Resource.LanguageId:X4}"
        };
        if (record.Template is { } template)
        {
            fields[Text("Data.Dialog.Controls")] = template.Controls.Count.ToString(CultureInfo.CurrentCulture);
            fields[Text("Data.Records.Bounds")] = Bounds(template.Bounds);
            fields[Text("Data.Dialog.Style")] = $"0x{template.Style:X8}";
            fields[Text("Data.Dialog.ExtendedStyle")] = $"0x{template.ExtendedStyle:X8}";
        }
        return new WorkspaceRecord(record.Entry.Id, record.Title, $"{Text("Data.Dialog.Template")} · {module}",
            CreateDocument(record), fields)
        {
            Editor = record.Resource.Name.ToString()
        };
    }

    private RecordSection[] CreateDocument(DialogEntry record)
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
            return [new RecordSection(Text("Data.Dialog.Template"), fields)];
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
        return
        [
            new(Text("Data.Dialog.Template"), fields),
            new(Text("Data.Dialog.Controls"), controls) { Count = controls.Length }
        ];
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

    private sealed record DialogEntry(AssetCatalogEntry Entry, Win32DialogTemplate? Template)
    {
        internal ResourceEntry Resource => Entry.Resource!.Value;

        internal string Title => Template is { Title.Length: > 0 } template ? template.Title : Resource.Name.ToString();
    }

    private sealed record GuidePageRecord(string BookId, int Index, int Count, GuideBookPage Page);
}
