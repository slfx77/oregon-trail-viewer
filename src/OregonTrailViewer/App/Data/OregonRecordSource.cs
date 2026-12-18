using Slfx77.Multitool.Core.Records;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Workspaces;

namespace OregonTrailViewer.Data;

/// <summary>Oregon Trail's records for Shared's Records page: the Guide Book's entries under Words, the dialog templates under Engine.</summary>
internal sealed class OregonRecordSource : IWorkspaceRecordSource
{
    internal const string Guide = "guide";
    internal const string Dialogs = "dialogs";
    private readonly IReadOnlyList<WorkspaceRecord> _guide;
    private readonly IReadOnlyList<WorkspaceRecord> _dialogs;
    private readonly LocalizationController _localization;
    private readonly Func<object, Task> _openLink;
    private readonly Dictionary<string, string> _typeOf = new(StringComparer.Ordinal);

    /// <param name="guide">The Guide Book's entries, in page order.</param>
    /// <param name="dialogs">The dialog templates of every module.</param>
    /// <param name="localization">The window's display language.</param>
    /// <param name="openLink">Opens a Guide Book entry's page in Layouts.</param>
    internal OregonRecordSource(IReadOnlyList<WorkspaceRecord> guide, IReadOnlyList<WorkspaceRecord> dialogs,
        LocalizationController localization, Func<object, Task> openLink)
    {
        (_guide, _dialogs, _localization, _openLink) = (guide, dialogs, localization, openLink);
        _typeOf[Guide] = Guide;
        _typeOf[Dialogs] = Dialogs;
        foreach (var record in guide)
        {
            _typeOf[record.Id] = Guide;
        }
        foreach (var record in dialogs)
        {
            _typeOf[record.Id] = Dialogs;
        }
    }

    /// <inheritdoc />
    public IReadOnlyList<RecordTypeFamily> Families { get; private set; } = [];

    /// <inheritdoc />
    public string First => _dialogs.FirstOrDefault()?.Id ?? _guide.FirstOrDefault()?.Id ?? string.Empty;

    /// <inheritdoc />
    public IReadOnlyList<string> Orders => [Text("Data.Records.Order.Name"), Text("Data.Records.Order.Id"), Text("Data.Records.Order.Details")];

    /// <inheritdoc />
    public bool HasLinks => false;

    /// <inheritdoc />
    public Task LoadAsync()
    {
        List<RecordTypeFamily> families = [];
        if (_guide.Count > 0)
        {
            families.Add(new(Text("Data.Records.Words"), [new(Guide, Text("Data.GuideBook.Entries"), _guide.Count)]));
        }
        if (_dialogs.Count > 0)
        {
            families.Add(new(Text("Data.Records.Engine"), [new(Dialogs, Text("Data.Dialog.Templates"), _dialogs.Count)]));
        }
        Families = families;
        return Task.CompletedTask;
    }

    /// <inheritdoc />
    public string? TypeOf(string id) => _typeOf.GetValueOrDefault(id);

    /// <inheritdoc />
    public string OrderColumn(string type, int order) =>
        (order, type) switch
        {
            (1, _) => Text("Data.Records.Id"),
            (_, Guide) => Text("Data.Records.Page"),
            _ => Text("Data.Records.Module")
        };

    /// <inheritdoc />
    public string SearchHint(string type) => Text(type == Guide ? "Data.Records.FindGuide" : "Data.Records.FindDialog");

    /// <inheritdoc />
    public (string Name, int Count) Describe(string type) =>
        type == Guide ? (Text("Data.GuideBook.Entries"), _guide.Count) : (Text("Data.Dialog.Templates"), _dialogs.Count);

    /// <inheritdoc />
    public IReadOnlyList<string>? Compared(string type) => type == Guide
        ? [Text("Data.Records.Id"), Text("Data.Records.Page"), Text("Data.Records.Text")]
        : [Text("Data.Records.Id"), Text("Data.Records.Module"), Text("Data.Dialog.Controls"), Text("Data.Records.Bounds")];

    /// <inheritdoc />
    public Task<IReadOnlyList<WorkspaceRecord>> ReadAsync(string type) => Task.FromResult(type == Guide ? _guide : _dialogs);

    /// <inheritdoc />
    public Task OpenLinkAsync(object target) => _openLink(target);

    private string Text(string key) => _localization.Language.GetString(key);
}
