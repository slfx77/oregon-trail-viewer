using Microsoft.UI.Xaml;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Operations;
using Slfx77.Multitool.Core.Presentation.Reports;
using Slfx77.Multitool.WinUI.Data;
using Slfx77.Multitool.WinUI.Reports;
using Slfx77.Multitool.WinUI.Workflows;

namespace OregonTrailViewer.Data;

internal sealed class OregonReportsPage(WindowWorkflowServices window) : IAsyncDisposable
{
    private ReportsView? _view;

    internal UIElement CreateView() =>
        _view = new ReportsView(window.Localization, ExportAsync, useReader: true) { ExportFocusedWhenUnchecked = true };

    internal Task FillAsync(BrowserSnapshot snapshot, IReadOnlyList<AssetCatalogEntry> assets, DataTabFillContext context)
    {
        context.Token.ThrowIfCancellationRequested();
        var reports = OregonReportCatalog.Create(assets);
        if (reports.Count == 0) context.MarkEmpty(DocumentText.Resource("Data.Reports.Empty"));
        var first = reports.OrderBy(static report => report.FileName, StringComparer.OrdinalIgnoreCase).FirstOrDefault();
        return _view!.SetReportsAsync(snapshot, reports, first);
    }

    internal void SetPresentationActive(bool active) => _view?.SetPresentationActive(active);
    internal Task ClearAsync() => _view?.SetReportsAsync(null, []) ?? Task.CompletedTask;
    public ValueTask DisposeAsync() => _view?.DisposeAsync() ?? ValueTask.CompletedTask;

    private async Task ExportAsync(BrowserSnapshot snapshot, IReadOnlyList<ReportEntry> reports, CancellationToken token)
    {
        var folder = await window.PickFolderAsync();
        token.ThrowIfCancellationRequested();
        if (string.IsNullOrEmpty(folder)) return;

        foreach (var report in reports)
        {
            var target = Path.Combine(folder, report.FileName);
            await StagedStreamExport.WriteGeneratedAsync(target,
                (output, current) => Task.Run(() => ReportContent.WriteUtf8(report, output, current), current),
                cancellationToken: token);
        }

        if (!snapshot.CancellationToken.IsCancellationRequested)
        {
            window.SetStatusResource("Data.Reports.Exported", reports.Count, folder);
        }
    }
}
