using System.Runtime.ExceptionServices;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Automation.Peers;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;
using Slfx77.Multitool.Core.Workflows;
using Slfx77.Multitool.WinUI.Layout;
using Slfx77.Multitool.WinUI.Operations;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Workflows;
using Slfx77.Multitool.WinUI.Workspaces;

namespace OregonTrailViewer.Data;

/// <summary>Owns original-asset extraction commands and their retained input leases.</summary>
internal sealed class CatalogExtractionPanel(BrowserSession session, IWindowWorkflowServices windowServices,
    Func<AssetCatalogEntry?> selectedOriginal, Func<int> checkedCount,
    Func<BrowserSnapshot, IReadOnlyList<AssetCatalogEntry>> captureChecked,
    Func<BrowserSnapshot?> currentSnapshot, Func<bool> isClosing, string automationPrefix = "Explore")
{
    private readonly Button _extractOriginal = new() { HorizontalAlignment = HorizontalAlignment.Stretch, IsEnabled = false };
    private readonly Button _extractChecked = new() { HorizontalAlignment = HorizontalAlignment.Stretch, IsEnabled = false };
    private readonly Button _cancelExtraction = new() { Visibility = Visibility.Collapsed, HorizontalAlignment = HorizontalAlignment.Stretch };
    private readonly CheckBox _replaceExtraction = new();
    private readonly TextBox _outputFolder = new() { MinWidth = 0 };
    private readonly Button _browseOutput = new();
    private Button? _extractOpened;
    private readonly TextBlock _extractionStatus = new() { TextWrapping = TextWrapping.Wrap, IsTextSelectionEnabled = true };
    private readonly TextBlock _extractionContext = new()
    { TextWrapping = TextWrapping.Wrap, IsTextSelectionEnabled = true, Visibility = Visibility.Collapsed };
    private readonly TextBlock _checkedOriginals = new() { TextWrapping = TextWrapping.Wrap };
    private readonly HashSet<IAsyncDisposable> _failedExtractionInputs = [];
    private ExportJobPresenter<AssetExtractionRequest, OperationAttempt<string>>? _extractionJobs;
    private ExclusiveWorkflowOperation? _extractionAction;
    private Exception? _extractionInputFailure;

    internal bool HasPendingCleanup => _failedExtractionInputs.Count != 0;
    private LocalizationController Localization => windowServices.Localization;

    /// <summary>Mounts native original-byte actions beside the catalog and delegates job status to Shared.</summary>
    /// <returns>The responsive contextual command stack, independent of conversion checkboxes.</returns>
    /// <summary>Mounts the commands on a page's output line: the folder, Browse, Replace and the two extractions.</summary>
    /// <param name="output">The page's output line.</param>
    /// <returns>The progress and the last extraction's status, for the page to place.</returns>
    internal StackPanel BuildOutput(OutputBar output)
    {
        var commands = BuildCommands(showCount: false);
        var actions = (ResponsiveCommandPanel)commands.Children[0];
        actions.Children.Clear();
        commands.Children.RemoveAt(0);
        Localization.Bind(_outputFolder, TextBox.PlaceholderTextProperty, "Data.OutputHint");
        Localization.Bind(_browseOutput, ContentControl.ContentProperty, "Data.Browse");
        AutomationProperties.SetAutomationId(_outputFolder, automationPrefix + ".OutputFolder");
        AutomationProperties.SetAutomationId(_browseOutput, automationPrefix + ".BrowseOutput");
        _browseOutput.Click += BrowseOutput_Click;
        foreach (var button in new[] { _extractOriginal, _extractChecked, _cancelExtraction })
        {
            button.HorizontalAlignment = HorizontalAlignment.Left;
        }
        output.Show(Localization, catalog => catalog.GetString("Data.Output"), _outputFolder, _browseOutput, _replaceExtraction,
            _extractOriginal, _extractChecked, _cancelExtraction);
        return commands;
    }

    private async void BrowseOutput_Click(object sender, RoutedEventArgs args)
    {
        if (await windowServices.PickFolderAsync() is { Length: > 0 } folder && !isClosing())
        {
            _outputFolder.Text = folder;
        }
    }

    internal StackPanel BuildCommands(bool showCount = true)
    {
        BindExtractionCaption(_extractOriginal, "Data.Extract", automationPrefix + ".ExtractOriginal");
        BindExtractionCaption(_extractChecked, "Data.ExtractChecked", automationPrefix + ".ExtractChecked");
        BindExtractionCaption(_cancelExtraction, "Data.CancelExtraction", automationPrefix + ".CancelExtraction");
        BindExtractionCaption(_replaceExtraction, "Data.ReplaceOriginal", automationPrefix + ".ReplaceOriginal");
        AutomationProperties.SetAutomationId(_extractionStatus, automationPrefix + ".ExtractionStatus");
        var progress = new ProgressBar { Visibility = Visibility.Collapsed };
        AutomationProperties.SetAutomationId(progress, automationPrefix + ".ExtractionProgress");
        Localization.Bind(progress, AutomationProperties.NameProperty, "Data.ExtractionProgress");
        _extractOriginal.Click += ExtractOriginal_Click;
        _extractChecked.Click += ExtractChecked_Click;
        _cancelExtraction.Click += CancelExtraction_Click;
        var extraction = new RecoverableOperation<AssetExtractionRequest, string>(
            new OregonOperations(CaptureExtractionInputFailure),
            AssetExtractionOperation.IsRecoverableFailure);
        _extractionJobs = new ExportJobPresenter<AssetExtractionRequest, OperationAttempt<string>>(extraction,
            progress, _extractionStatus, _cancelExtraction, Localization, static result => result.IsSuccess);
        _extractionAction = new ExclusiveWorkflowOperation(RefreshAvailability,
            RefreshAvailabilityIfOpen, ReportExtractionFailure);
        var commands = new StackPanel { Spacing = 4 };
        if (showCount)
        {
            AutomationProperties.SetAutomationId(_checkedOriginals, automationPrefix + ".CheckedOriginalCount");
            AutomationProperties.SetLiveSetting(_checkedOriginals, AutomationLiveSetting.Polite);
            Localization.Bind(_checkedOriginals, TextBlock.TextProperty, "Data.CheckedCount", checkedCount());
            commands.Children.Add(_checkedOriginals);
        }
        var actions = new ResponsiveCommandPanel();
        actions.Children.Add(_extractOriginal);
        actions.Children.Add(_extractChecked);
        actions.Children.Add(_replaceExtraction);
        actions.Children.Add(_cancelExtraction);
        commands.Children.Add(actions);
        commands.Children.Add(progress);
        var resultText = new StackPanel { Spacing = 4 };
        AutomationProperties.SetAutomationId(_extractionContext, automationPrefix + ".ExtractionContext");
        resultText.Children.Add(_extractionContext);
        resultText.Children.Add(_extractionStatus);
        var statusArea = new ScrollViewer
        {
            Content = resultText,
            MaxHeight = 96,
            IsTabStop = true,
            VerticalScrollBarVisibility = ScrollBarVisibility.Auto,
            HorizontalScrollBarVisibility = ScrollBarVisibility.Disabled,
            HorizontalScrollMode = ScrollMode.Disabled
        };
        AutomationProperties.SetAutomationId(statusArea, automationPrefix + ".ExtractionStatusScroll");
        Localization.Bind(statusArea, AutomationProperties.NameProperty, "Data.ExtractionStatus");
        commands.Children.Add(statusArea);
        return commands;
    }

    /// <summary>Binds wrapping native captions and accessible names to the existing live catalog.</summary>
    /// <param name="control">The retained button or checkbox.</param>
    /// <param name="key">The application string key.</param>
    /// <param name="automationId">The stable automation identifier.</param>
    /// <summary>A second Extract command for the file's preview, where the designs place "Extract this file" under it.</summary>
    /// <returns>A button that extracts the opened original, enabled with the panel's own Extract.</returns>
    internal Button BuildExtractOpened()
    {
        if (_extractOpened is { } existing)
        {
            return existing;
        }
        _extractOpened = new Button { IsEnabled = false };
        BindExtractionCaption(_extractOpened, "Files.ExtractThisFile", automationPrefix + ".ExtractOpened");
        _extractOpened.Click += ExtractOriginal_Click;
        RefreshAvailability();
        return _extractOpened;
    }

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
    private async void ExtractOriginal_Click(object sender, RoutedEventArgs args) => await BeginExtractionAsync(false);

    /// <summary>Captures the checked originals without changing the current preview selection.</summary>
    /// <param name="sender">The checked original-byte extraction button.</param>
    /// <param name="args">The native click notification.</param>
    private async void ExtractChecked_Click(object sender, RoutedEventArgs args) => await BeginExtractionAsync(true);

    /// <summary>Delegates complete picker and export admission to Shared without changing captured source ownership.</summary>
    /// <param name="checkedOnly">True to capture checked entries; false to keep the focused-entry action.</param>
    /// <returns>The admitted action and callbacks, or immediate completion while busy or closing.</returns>
    private Task BeginExtractionAsync(bool checkedOnly)
    {
        if (isClosing() || _extractionAction is not { } action || _extractionJobs is null)
            return Task.CompletedTask;
        return action.RunAsync(() => ExtractOriginalAsync(checkedOnly));
    }

    /// <summary>Refreshes idle command availability only while its original window presentation remains live.</summary>
    internal void RefreshAvailabilityIfOpen()
    {
        if (!isClosing()) RefreshAvailability();
    }

    /// <summary>Captures original catalog occurrences and options before the picker, retaining their source through drain.</summary>
    /// <param name="checkedOnly">Selects independent checked originals or the one preview-focused original.</param>
    private async Task ExtractOriginalAsync(bool checkedOnly)
    {
        if (isClosing() || currentSnapshot() is not { } snapshot) return;
        BrowserLease? lease = session.AcquireCurrent();
        if (lease is null) return;
        BrowserLease? jobLease = null;
        Func<Task> execute = async () =>
        {
            if (!ReferenceEquals(lease.Snapshot, snapshot) || snapshot.Source is not OregonAssetSource source) return;
            IReadOnlyList<AssetCatalogEntry> entries;
            if (checkedOnly) entries = captureChecked(snapshot);
            else entries = selectedOriginal() is { } entry ? [entry] : Array.Empty<AssetCatalogEntry>();
            if (entries.Count == 0) return;
            var sourceRoot = source.SourceRoot;
            var overwrite = _replaceExtraction.IsChecked == true;
            await RetireInputsAsync();
            if (isClosing()) return;
            // The folder on the output line, or one picked now and kept there.
            var outputRoot = _outputFolder.Text.Trim();
            if (outputRoot.Length == 0)
            {
                outputRoot = await windowServices.PickFolderAsync() ?? string.Empty;
                if (outputRoot.Length > 0)
                {
                    _outputFolder.Text = outputRoot;
                }
            }
            if (isClosing() || string.IsNullOrEmpty(outputRoot)) return;
            var requests = entries.Select(item => new AssetExtractionRequest(item, sourceRoot, outputRoot, overwrite, source));
            var plan = new SequentialOperationRequest<AssetExtractionRequest, OperationAttempt<string>>(requests);
            var status = RecoverableExportStatus.Create<AssetExtractionRequest, string>(static _ => true,
                static request => request.Entry.Id);
            Localization.Bind(_extractionContext, TextBlock.TextProperty, "Data.ExtractionContext", sourceRoot, outputRoot);
            _extractionContext.Visibility = Visibility.Visible;
            jobLease = snapshot.AcquireLease();
            Interlocked.Exchange(ref _extractionInputFailure, null);
            var run = _extractionJobs!.RunAsync(plan, status, inputOwner: jobLease);
            jobLease = null; // Shared owns this independent lease; the outer lease protects late failure projection.
            var result = await run;
            var inputFailure = RetainExtractionFailureInput(ref lease);
            if (result.Operation.FailedInputOwner is { } failedOwner) _failedExtractionInputs.Add(failedOwner);
            try
            {
                result.ThrowIfUnreportedFailure();
            }
            catch (Exception failure) when (inputFailure is not null && result.Operation.ExecutionFailure is null)
            {
                throw new AggregateException("Original extraction and presentation failed.", inputFailure, failure);
            }
            if (inputFailure is not null && result.Operation.ExecutionFailure is null)
            {
                ExceptionDispatchInfo.Capture(inputFailure).Throw();
            }
            if (!isClosing() && result.Operation.Outcome == OperationJobOutcome.Completed &&
                !checkedOnly && result.Operation.Results.Single().Result is { IsSuccess: true } attempt)
            {
                var message = LocalizedMessage.FromKey("Data.Extracted", attempt.Value);
                Localization.Bind(_extractionStatus, TextBlock.TextProperty, message.Render);
            }
        };
        ExceptionDispatchInfo? executionFailure = null;
        try
        {
            await execute();
        }
        catch (Exception failure)
        {
            executionFailure = ExceptionDispatchInfo.Capture(failure);
        }
        try
        {
            RetainExtractionFailureInput(ref lease);
            if (jobLease is not null)
            {
                _failedExtractionInputs.Add(jobLease);
            }
            if (lease is not null)
            {
                _failedExtractionInputs.Add(lease);
            }
            if (jobLease is not null || lease is not null)
            {
                await RetireInputsAsync();
            }
        }
        catch (Exception cleanupFailure)
        {
            if (executionFailure is not null)
            {
                throw new AggregateException("Original extraction and input cleanup failed.",
                    executionFailure.SourceException, cleanupFailure);
            }
            throw;
        }
        executionFailure?.Throw();
    }

    /// <summary>Captures the worker's exact marked failure before cooperative cancellation can hide its marker.</summary>
    /// <param name="failure">The completed original extraction failure, retained without touching native controls.</param>
    private void CaptureExtractionInputFailure(Exception failure) =>
        Interlocked.Exchange(ref _extractionInputFailure, failure);

    /// <summary>Transfers late cursor cleanup before its independent source lease and any presentation callbacks.</summary>
    /// <param name="lease">The outer source lease, cleared only after its ordered owner is registered.</param>
    /// <returns>The original marked failure for reporting even when Shared classifies it as cooperative cancellation.</returns>
    /// <remarks>Called after the job drains, including exceptional presenter completion; no decoder or job is replayed.</remarks>
    private Exception? RetainExtractionFailureInput(ref BrowserLease? lease)
    {
        var failure = Interlocked.Exchange(ref _extractionInputFailure, null);
        if (failure is null || AssetExtractionOperation.GetRetirement(failure) is not { } retirement)
        {
            return null;
        }
        var owner = lease is not null ? new MediaInputOwner(retirement, lease) : new MediaInputOwner(retirement);
        _failedExtractionInputs.Add(owner);
        lease = null;
        return failure;
    }

    /// <summary>Enables capture only for the currently displayed source and keeps admitted options fixed.</summary>
    internal void RefreshAvailability()
    {
        var idle = !isClosing() && _extractionAction?.IsBusy != true;
        _extractOriginal.IsEnabled = idle && selectedOriginal() is not null
            && currentSnapshot() is { } snapshot && session.IsCurrent(snapshot);
        if (_extractOpened is { } opened)
        {
            opened.IsEnabled = _extractOriginal.IsEnabled;
        }
        _extractChecked.IsEnabled = idle && checkedCount() > 0
            && currentSnapshot() is { } checkedSnapshot && session.IsCurrent(checkedSnapshot);
        _replaceExtraction.IsEnabled = idle;
        _outputFolder.IsEnabled = idle;
        _browseOutput.IsEnabled = idle;
        Localization.Bind(_checkedOriginals, TextBlock.TextProperty, "Data.CheckedCount", checkedCount());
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
        if (isClosing()) return;
        var message = LocalizedMessage.FromKey("Data.ExtractionFailed", error.Message);
        Localization.Bind(_extractionStatus, TextBlock.TextProperty, message.Render);
    }

    /// <summary>Retries every retained failed input release, removing only successfully retired owners.</summary>
    internal async Task RetireInputsAsync()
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
    internal async Task DisposeAsync()
    {
        _extractOriginal.Click -= ExtractOriginal_Click;
        _extractChecked.Click -= ExtractChecked_Click;
        _cancelExtraction.Click -= CancelExtraction_Click;
        _browseOutput.Click -= BrowseOutput_Click;
        List<Exception> failures = [];
        // Close admission before cancellation can reenter, then drain the same complete picker/action.
        var actionDrain = _extractionAction?.DisposeAsync() ?? ValueTask.CompletedTask;
        try { if (_extractionJobs is not null) await _extractionJobs.DisposeAsync(); }
        catch (Exception error) { failures.Add(error); }
        try { await actionDrain; }
        catch (Exception error) { failures.Add(error); }
        try { await RetireInputsAsync(); }
        catch (Exception error) { failures.Add(error); }
        if (failures.Count > 0) throw new AggregateException("Original extraction cleanup failed.", failures);
    }
}
