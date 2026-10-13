using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Operations;
using Slfx77.Multitool.WinUI.Operations;

namespace OregonTrailViewer;

public sealed partial class MainWindow
{
    private readonly Button _extractOriginal = new() { HorizontalAlignment = HorizontalAlignment.Stretch, IsEnabled = false };
    private readonly Button _cancelExtraction = new() { Visibility = Visibility.Collapsed, HorizontalAlignment = HorizontalAlignment.Stretch };
    private readonly CheckBox _replaceExtraction = new();
    private readonly TextBlock _extractionStatus = new() { TextWrapping = TextWrapping.Wrap, IsTextSelectionEnabled = true };
    private readonly HashSet<IAsyncDisposable> _failedExtractionInputs = [];
    private ExportJobPresenter<AssetExtractionRequest, string>? _extractionJobs;
    private Task? _extractionAction;

    /// <summary>Mounts native original-byte actions beside the catalog and delegates job status to Shared.</summary>
    /// <returns>The responsive contextual command stack, independent of conversion checkboxes.</returns>
    private StackPanel BuildExtractionCommands()
    {
        BindExtractionCaption(_extractOriginal, "Data.Extract", "Explore.ExtractOriginal");
        BindExtractionCaption(_cancelExtraction, "Data.CancelExtraction", "Explore.CancelExtraction");
        BindExtractionCaption(_replaceExtraction, "Data.ReplaceOriginal", "Explore.ReplaceOriginal");
        AutomationProperties.SetAutomationId(_extractionStatus, "Explore.ExtractionStatus");
        var progress = new ProgressBar { Visibility = Visibility.Collapsed };
        AutomationProperties.SetAutomationId(progress, "Explore.ExtractionProgress");
        Localization.Bind(progress, AutomationProperties.NameProperty, "Data.ExtractionProgress");
        _extractOriginal.Click += ExtractOriginal_Click;
        _cancelExtraction.Click += CancelExtraction_Click;
        _extractionJobs = new ExportJobPresenter<AssetExtractionRequest, string>(new OregonOperations(),
            progress, _extractionStatus, _cancelExtraction, Localization, static _ => true);
        var commands = new StackPanel { Spacing = 4 };
        commands.Children.Add(_extractOriginal);
        commands.Children.Add(_replaceExtraction);
        commands.Children.Add(_cancelExtraction);
        commands.Children.Add(progress);
        var statusArea = new ScrollViewer
        {
            Content = _extractionStatus, MaxHeight = 96, IsTabStop = true,
            VerticalScrollBarVisibility = ScrollBarVisibility.Auto,
            HorizontalScrollBarVisibility = ScrollBarVisibility.Disabled,
            HorizontalScrollMode = ScrollMode.Disabled
        };
        AutomationProperties.SetAutomationId(statusArea, "Explore.ExtractionStatusScroll");
        Localization.Bind(statusArea, AutomationProperties.NameProperty, "Data.ExtractionStatus");
        commands.Children.Add(statusArea);
        return commands;
    }

    /// <summary>Binds wrapping native captions and accessible names to the existing live catalog.</summary>
    /// <param name="control">The retained button or checkbox.</param>
    /// <param name="key">The application string key.</param>
    /// <param name="automationId">The stable automation identifier.</param>
    private void BindExtractionCaption(ContentControl control, string key, string automationId)
    {
        var caption = new TextBlock { TextWrapping = TextWrapping.Wrap };
        control.Content = caption;
        Localization.Bind(caption, TextBlock.TextProperty, key);
        Localization.Bind(control, AutomationProperties.NameProperty, key);
        AutomationProperties.SetAutomationId(control, automationId);
    }

    /// <summary>Tracks the picker and complete export before callbacks can begin window retirement.</summary>
    /// <param name="sender">The original-byte extraction button.</param>
    /// <param name="args">The native click notification.</param>
    private async void ExtractOriginal_Click(object sender, RoutedEventArgs args)
    {
        if (_closed || _lifetime.IsClosing || _extractionAction is not null || _extractionJobs is null) return;
        var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        _extractionAction = completion.Task;
        RefreshExtractionAvailability();
        try { await ExtractOriginalAsync(); }
        catch (Exception error) { ReportExtractionFailure(error); }
        finally
        {
            _extractionAction = null;
            completion.TrySetResult();
            if (!_closed && !_lifetime.IsClosing) RefreshExtractionAvailability();
        }
    }

    /// <summary>Captures the original catalog occurrence and options before the picker, retaining its source through drain.</summary>
    private async Task ExtractOriginalAsync()
    {
        if (_closed || _lifetime.IsClosing || _catalog.SelectedItem is not AssetCatalogEntry entry ||
            _dataSnapshot is not { } snapshot) return;
        BrowserLease? lease = Workspace.Session.AcquireCurrent();
        if (lease is null) return;
        try
        {
            if (!ReferenceEquals(lease.Snapshot, snapshot) || snapshot.Source is not OregonAssetSource source) return;
            var sourceRoot = AssetCatalog.SourceRoot(source.Input);
            var overwrite = _replaceExtraction.IsChecked == true;
            await RetireExtractionInputsAsync();
            if (_closed || _lifetime.IsClosing) return;
            var outputRoot = await _windowServices.PickFolderAsync();
            if (_closed || _lifetime.IsClosing || string.IsNullOrEmpty(outputRoot)) return;
            var request = new AssetExtractionRequest(entry, sourceRoot, outputRoot, overwrite);
            var plan = new SequentialOperationRequest<AssetExtractionRequest, string>([request]);
            var run = _extractionJobs!.RunAsync(plan, inputOwner: lease);
            lease = null; // Successful admission transfers the source owner, including failed retirement accounting.
            var result = await run;
            if (result.Operation.FailedInputOwner is { } failedOwner) _failedExtractionInputs.Add(failedOwner);
            result.ThrowIfUnreportedFailure();
            if (!_closed && !_lifetime.IsClosing && result.Operation.Outcome == OperationJobOutcome.Completed)
            {
                var message = LocalizedMessage.FromKey("Data.Extracted", result.Operation.Results.Single().Result);
                Localization.Bind(_extractionStatus, TextBlock.TextProperty, message.Render);
            }
        }
        finally
        {
            if (lease is not null)
            {
                _failedExtractionInputs.Add(lease);
                await RetireExtractionInputsAsync();
            }
        }
    }

    /// <summary>Enables capture only for the currently displayed source and keeps admitted options fixed.</summary>
    private void RefreshExtractionAvailability()
    {
        var idle = !_closed && !_lifetime.IsClosing && _extractionAction is null;
        _extractOriginal.IsEnabled = idle && _catalog.SelectedItem is AssetCatalogEntry
            && _dataSnapshot is { } snapshot && Workspace.Session.IsCurrent(snapshot);
        _replaceExtraction.IsEnabled = idle;
    }

    /// <summary>Requests Shared cancellation while retaining the active input and completed output.</summary>
    /// <param name="sender">The contextual cancel button.</param>
    /// <param name="args">The native click notification.</param>
    private void CancelExtraction_Click(object sender, RoutedEventArgs args) => _extractionJobs?.Cancel();

    /// <summary>Reports extraction or retirement failures without replacing the current preview or conversion status.</summary>
    /// <param name="error">The original failure or aggregate of independent failures.</param>
    private void ReportExtractionFailure(Exception error)
    {
        System.Diagnostics.Trace.TraceError("Original extraction failed: {0}", error);
        if (_closed || _lifetime.IsClosing) return;
        var message = LocalizedMessage.FromKey("Data.ExtractionFailed", error.Message);
        Localization.Bind(_extractionStatus, TextBlock.TextProperty, message.Render);
    }

    /// <summary>Retries every retained failed input release, removing only successfully retired owners.</summary>
    private async Task RetireExtractionInputsAsync()
    {
        List<Exception> failures = [];
        foreach (var owner in _failedExtractionInputs.ToArray())
        {
            try { await owner.DisposeAsync(); _failedExtractionInputs.Remove(owner); }
            catch (Exception error) { failures.Add(error); }
        }
        if (failures.Count > 0) throw new AggregateException("Original extraction input cleanup failed.", failures);
    }

    /// <summary>Stops presentation and drains the job and pending picker before the window releases its sources.</summary>
    private async Task DisposeExtractionAsync()
    {
        _extractOriginal.Click -= ExtractOriginal_Click;
        _cancelExtraction.Click -= CancelExtraction_Click;
        List<Exception> failures = [];
        try { if (_extractionJobs is not null) await _extractionJobs.DisposeAsync(); }
        catch (Exception error) { failures.Add(error); }
        if (_extractionAction is { } action) await action;
        try { await RetireExtractionInputsAsync(); }
        catch (Exception error) { failures.Add(error); }
        if (failures.Count > 0) throw new AggregateException("Original extraction cleanup failed.", failures);
    }
}
