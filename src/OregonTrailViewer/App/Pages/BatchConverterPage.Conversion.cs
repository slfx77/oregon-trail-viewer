using Microsoft.UI.Xaml;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Operations;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage
{
    private readonly OwnedSequentialJob<BatchConversionRequest, IReadOnlyList<ConversionResult>> _conversionJobs =
        new(new OregonOperations());
    private readonly HashSet<IAsyncDisposable> _failedBatchInputs = [];
    private BatchConversionRequest? _batchRequest;
    private bool _batchActive;
    private bool _batchCancellationRequested;

    /// <summary>Tracks the complete picker and conversion action in the page's existing shutdown boundary.</summary>
    /// <param name="sender">The existing checked-selection conversion button.</param>
    /// <param name="args">The native click notification.</param>
    private async void BatchConvert_Click(object sender, RoutedEventArgs args) =>
        await RunPageWorkAsync(ConvertSelectedAsync);

    /// <summary>Captures checks and options before the picker, then transfers the source lease to Shared execution.</summary>
    /// <remarks>
    /// The original single-job gate includes the picker. Browser replacement does not cancel an admitted batch;
    /// its independently retained source is released only after execution and cancellation callbacks drain.
    /// </remarks>
    private async Task ConvertSelectedAsync()
    {
        var selection = CurrentSelection();
        if (selection is null || _batchActive || _session is null || _windowServices is not { } services) return;
        BrowserLease? lease = _session.AcquireCurrent();
        if (lease is null) return;
        try
        {
            if (!ReferenceEquals(lease.Snapshot, selection.Checks.Snapshot)) return;
            var selected = selection.CaptureSelected(lease.Snapshot);
            if (selected.Count == 0) return;
            var options = new ConversionOptions(AssetCatalog.SourceRoot(selection.Content.Scan.RootPath),
                Overwrite: ReplaceExistingOutputsCheckBox.IsChecked == true, Midi: _midiOptions);
            _batchActive = true;
            _batchCancellationRequested = false;
            UpdateSelectionText();
            await RetireFailedBatchInputsAsync();
            if (IsWindowClosing) return;
            var outputRoot = await services.PickFolderAsync();
            if (IsWindowClosing || string.IsNullOrEmpty(outputRoot)) return;
            _shutdown.Token.ThrowIfCancellationRequested();
            if (_batchCancellationRequested)
            {
                SetLocalizedText(ProgressText, "Batch.Canceled");
                return;
            }

            ConversionProgress.Visibility = Visibility.Visible;
            ConversionProgress.Value = 0;
            CancelConvertButton.Visibility = Visibility.Visible;
            BatchConversionRequest? request = null;
            long? jobId = null;
            // The converter calls this observer synchronously. Read only after Shared drains execution.
            var retainedResults = new List<ConversionResult>();
            var progress = new Progress<ConversionProgress>(update =>
            {
                if (!IsWindowClosing && !_batchCancellationRequested && ReferenceEquals(_batchRequest, request)
                    && jobId is { } expected && _conversionJobs.CurrentJobId == expected && _conversionJobs.IsRunning)
                    OnConversionProgress(update);
            });
            var stagingRetirement = new BatchConversionRetirement();
            request = new BatchConversionRequest(selected, outputRoot, options, progress, retainedResults.AddRange,
                stagingRetirement);
            _batchRequest = request;
            var plan = new SequentialOperationRequest<BatchConversionRequest, IReadOnlyList<ConversionResult>>([request]);
            var completion = _conversionJobs.RunAsync(plan, new MediaInputOwner(stagingRetirement, lease), _shutdown.Token);
            lease = null; // Successful admission transfers ownership, including cancellation and failed cleanup accounting.
            ConversionResults.Clear();
            jobId = _conversionJobs.CurrentJobId;
            var result = await completion;
            if (result.FailedInputOwner is { } failedOwner) _failedBatchInputs.Add(failedOwner);
            // A returned whole-batch list is authoritative; interrupted execution supplies confirmed receipts.
            IReadOnlyList<ConversionResult> results = result.Results.Count == 0
                ? retainedResults : result.Results.Single().Result;
            CancelConvertButton.Visibility = Visibility.Collapsed;
            if (!IsWindowClosing)
            {
                try
                {
                    var rows = await Task.Run(() => ConversionResultPreparation.Create(request, results, _shutdown.Token),
                        _shutdown.Token);
                    if (!IsWindowClosing)
                        ConversionResults.SetResults(rows, request.Options.SourceRoot, request.OutputRoot);
                }
                catch (OperationCanceledException) when (_shutdown.IsCancellationRequested)
                {
                    // Closing can retire presentation, but an independent operation failure still needs reporting.
                }
                catch (Exception error) when (result.Outcome == OperationJobOutcome.Faulted)
                {
                    throw new AggregateException("Conversion and result presentation failed.", BatchFailure(result), error);
                }
            }
            if (result.Outcome == OperationJobOutcome.Faulted)
                throw BatchFailure(result);
            if (IsWindowClosing) return;
            if (result.Outcome == OperationJobOutcome.Canceled || _batchCancellationRequested)
            {
                SetLocalizedText(ProgressText, "Batch.Canceled");
                return;
            }
            var failures = results.Count(item => !item.Success);
            var summary = failures == 0 ? LocalizedMessage.FromKey("Batch.Completed", results.Count, outputRoot)
                : LocalizedMessage.FromKey("Batch.Partial", results.Count - failures, results.Count, failures, outputRoot);
            if (failures == 0) services.SetStatusResource("Batch.Completed", results.Count, outputRoot);
            else services.SetStatusResource("Batch.Partial", results.Count - failures, results.Count, failures, outputRoot);
            SetMessage(ProgressText, summary);
        }
        catch (OperationCanceledException) when (_shutdown.IsCancellationRequested || _batchCancellationRequested)
        {
            if (!IsWindowClosing) SetLocalizedText(ProgressText, "Batch.Canceled");
        }
        catch (Exception error)
        {
            ReportBatchFailure(error);
        }
        finally
        {
            _batchRequest = null;
            if (lease is not null)
            {
                _failedBatchInputs.Add(lease);
                try { await RetireFailedBatchInputsAsync(); }
                catch (Exception error) { ReportBatchFailure(error); }
            }
            _batchActive = false;
            if (!_disposed)
            {
                ConversionProgress.Visibility = Visibility.Collapsed;
                CancelConvertButton.Visibility = Visibility.Collapsed;
                UpdateSelectionText();
            }
        }
    }

    /// <summary>Reports independent execution, cancellation or retirement failures without discarding successful files.</summary>
    /// <param name="result">The terminal accounting returned by Shared.</param>
    /// <returns>The original single failure or an aggregate retaining all independent failures.</returns>
    private static Exception BatchFailure(OperationJobResult<BatchConversionRequest, IReadOnlyList<ConversionResult>> result)
    {
        var failures = new[] { result.ExecutionFailure, result.CancellationFailure, result.CleanupFailure }
            .OfType<Exception>().Distinct<Exception>(ReferenceEqualityComparer.Instance).ToArray();
        return failures.Length == 1 ? failures[0] : new AggregateException("Conversion job failed.", failures);
    }

    /// <summary>Publishes the existing localized batch error only while the page remains alive.</summary>
    /// <param name="error">The operation or source-retirement failure.</param>
    private void ReportBatchFailure(Exception error)
    {
        if (IsWindowClosing)
        {
            System.Diagnostics.Trace.TraceError("Retired conversion failed: {0}", error);
            return;
        }
        var message = LocalizedMessage.FromKey("Batch.Error", error.Message);
        _windowServices?.SetStatusResource("Batch.Error", error.Message);
        SetMessage(ProgressText, message);
    }

    /// <summary>Retries retained failed input cleanup before new admission and during page shutdown.</summary>
    private async Task RetireFailedBatchInputsAsync()
    {
        List<Exception> failures = [];
        foreach (var owner in _failedBatchInputs.ToArray())
        {
            try
            {
                await owner.DisposeAsync();
                _failedBatchInputs.Remove(owner);
            }
            catch (Exception error) { failures.Add(error); }
        }
        if (failures.Count > 0) throw new AggregateException("Conversion input cleanup failed.", failures);
    }

    /// <summary>Stops queued progress immediately and asks Shared to cancel without releasing active inputs.</summary>
    /// <param name="sender">The existing batch cancellation button.</param>
    /// <param name="args">The native click notification.</param>
    private void CancelConvert_Click(object sender, RoutedEventArgs args)
    {
        if (!_batchActive || !_conversionJobs.IsRunning) return;
        _batchCancellationRequested = true;
        _conversionJobs.Cancel();
    }

    /// <summary>Displays original per-node progress after the calling callback validates its exact active job.</summary>
    /// <param name="progress">The converter's unchanged completed count and current source.</param>
    private void OnConversionProgress(ConversionProgress progress)
    {
        ConversionProgress.Value = progress.Total == 0 ? 0 : (double)progress.Completed / progress.Total * 100;
        SetMessage(ProgressText, progress.Current is not null
            ? LocalizedMessage.FromKey("Batch.Converting", progress.Completed, progress.Total, progress.Current.DisplayName)
            : LocalizedMessage.FromKey("Batch.Progress", progress.Completed, progress.Total));
    }
}
