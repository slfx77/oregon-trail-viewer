using System.Runtime.ExceptionServices;
using MeltySynth;
using OregonTrailViewer.Core.Operations;
using OregonTrailViewer.Core.Playback;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Converters;

/// <summary>Converts explicitly selected nodes with independent results and collision-safe output paths.</summary>
public sealed class BatchConverter
{
    /// <summary>Names a secondary staging cleanup failure attached to the original execution failure.</summary>
    public const string StagingCleanupFailureDataKey = "BatchConverter.StagingCleanupFailure";

    /// <summary>Names the same unfinished Shared owner retained for explicit staging cleanup retry.</summary>
    public const string StagingRetirementDataKey = "BatchConverter.StagingRetirement";

    private readonly BatchConversionRetirement? _stagingRetirement;

    /// <summary>Creates a reusable converter with an absolute destination root and unchanged output policy.</summary>
    /// <param name="outputRoot">The caller-selected root resolved against the current directory.</param>
    public BatchConverter(string outputRoot) : this(outputRoot, null) { }

    /// <summary>Uses one opt-in retirement bridge already retained by the enclosing job's input owner.</summary>
    /// <param name="outputRoot">The unchanged destination root.</param>
    /// <param name="stagingRetirement">A single-execution bridge, or null for the reusable public converter contract.</param>
    internal BatchConverter(string outputRoot, BatchConversionRetirement? stagingRetirement)
    {
        OutputRoot = Path.GetFullPath(outputRoot);
        _stagingRetirement = stagingRetirement;
    }
    public string OutputRoot { get; }

    /// <summary>Converts supplied nodes; checkbox state belongs to the caller and is not read here.</summary>
    public Task<IReadOnlyList<ConversionResult>> RunAsync(IEnumerable<ScanNode> selected,
        IProgress<ConversionProgress>? progress = null, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(selected);
        var items = selected.ToArray();
        var sourceRoot = CommonRoot(items);
        return RunAsync(items, new ConversionOptions(sourceRoot), progress, cancellationToken);
    }

    /// <summary>Captures one MIDI bank, then stages each source/language group before installing output.</summary>
    /// <param name="selected">Borrowed source nodes whose captured membership ignores checkbox changes.</param>
    /// <param name="options">The existing output policy and explicit or default MIDI bank selection.</param>
    /// <param name="progress">A borrowed sink notified only after any required bank preparation.</param>
    /// <param name="cancellationToken">Cancels bank capture, group processing and bounded synthesis.</param>
    /// <returns>Original per-item results; ordinary bank errors affect MIDI items only.</returns>
    /// <remarks>Existing files require explicit overwrite. The parsed bank is private to this execution.</remarks>
    public Task<IReadOnlyList<ConversionResult>> RunAsync(IEnumerable<ScanNode> selected, ConversionOptions options,
        IProgress<ConversionProgress>? progress = null, CancellationToken cancellationToken = default) =>
        RunAsync(selected, options, progress, null, cancellationToken);

    /// <summary>Reports immutable output-group results once their final installation or ordinary failure is confirmed.</summary>
    /// <param name="selected">Borrowed source nodes whose captured membership ignores checkbox changes.</param>
    /// <param name="options">The existing output policy and explicit or default MIDI bank selection.</param>
    /// <param name="progress">A borrowed sink retaining its original dispatch behavior.</param>
    /// <param name="confirmedResults">An optional borrowed observer called synchronously on the conversion worker.</param>
    /// <param name="cancellationToken">Cancels preparation and processing without removing installed output.</param>
    /// <returns>The complete original per-item results when the batch finishes normally.</returns>
    /// <remarks>
    /// Each observed chunk has fixed membership and retains the original borrowed source nodes. The caller must keep
    /// those nodes and the observer valid until this task finishes. Every identity sharing an installed output appears
    /// together, before another cancellation check. Observer exceptions stop processing without translation or retry.
    /// No staged success is published. Failed staging cleanup preserves the execution exception and attaches its
    /// secondary diagnostic and retry owner. Cleanup-only failures still fail the batch after confirmed output.
    /// </remarks>
    internal async Task<IReadOnlyList<ConversionResult>> RunAsync(IEnumerable<ScanNode> selected, ConversionOptions options,
        IProgress<ConversionProgress>? progress, Action<IReadOnlyList<ConversionResult>>? confirmedResults,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(selected);
        ArgumentNullException.ThrowIfNull(options);
        var items = selected.Where(n => n.IsConvertible).Distinct().ToArray();
        return await Task.Run<IReadOnlyList<ConversionResult>>(async () =>
        {
            var results = new List<ConversionResult>(items.Length);
            var midiOptions = options.Midi ?? new MidiRenderOptions();
            Func<SoundFont>? loadMidiBank;
            try { loadMidiBank = PrepareMidiBank(items, midiOptions, cancellationToken); }
            catch (Exception failure)
            {
                RetainFailedPrerequisites(failure);
                throw;
            }
            BitmapResourceConverter.ClearPaletteCache();
            foreach (var group in items.GroupBy(n => (Path.GetFullPath(n.FilePath), n.ResourceLanguageId)))
            {
                cancellationToken.ThrowIfCancellationRequested();
                var nodes = group.ToArray();
                var relative = OutputPathNames.SourceDirectory(options.SourceRoot, group.Key.Item1);
                var destination = Path.Combine(OutputRoot, relative,
                    group.Key.ResourceLanguageId is { } language ? $"language-{language:x4}" : "default");
                var stage = Path.Combine(Path.GetTempPath(), "OtvConvert-" + Guid.NewGuid().ToString("N"));
                Directory.CreateDirectory(stage);
                var stageOwner = new MediaInputOwner(new BatchConversionStage(stage, _stagingRetirement?.DeleteDirectory));
                ExceptionDispatchInfo? executionFailure = null;
                try
                {
                    var pending = new List<ConversionResult>();
                    foreach (var kindGroup in nodes.GroupBy(n => n.Kind))
                    {
                        cancellationToken.ThrowIfCancellationRequested();
                        var sameKind = kindGroup.ToArray();
                        progress?.Report(new ConversionProgress(results.Count + pending.Count, items.Length, sameKind[0]));
                        if (kindGroup.Key == NodeKind.StringTable)
                            pending.AddRange(StringTableConverter.ConvertContainer(sameKind, stage, cancellationToken));
                        else if (kindGroup.Key == NodeKind.RcDataText)
                            pending.AddRange(RcDataTextConverter.ConvertContainer(sameKind, stage, cancellationToken));
                        else
                            foreach (var node in sameKind)
                            {
                                cancellationToken.ThrowIfCancellationRequested();
                                pending.Add(ConvertOne(node, stage, midiOptions, loadMidiBank, cancellationToken));
                            }
                    }

                    foreach (var outputGroup in pending.GroupBy(r => r.OutputPath))
                    {
                        cancellationToken.ThrowIfCancellationRequested();
                        if (outputGroup.Key is not { } staged)
                        {
                            ConfirmResults(outputGroup.ToArray(), results, confirmedResults);
                            continue;
                        }
                        var output = Path.Combine(destination, Path.GetRelativePath(stage, staged));
                        ConversionResult[] confirmed;
                        try
                        {
                            Directory.CreateDirectory(Path.GetDirectoryName(output)!);
                            await PublishPreparedOutputAsync(File.OpenRead(staged), output, options.Overwrite,
                                cancellationToken).ConfigureAwait(false);
                            confirmed = outputGroup.Select(r => r with { OutputPath = output }).ToArray();
                        }
                        catch (IOException ex) when (!ResourceContainer.HasPendingRetirement(ex))
                        {
                            confirmed = outputGroup.Select(r => ConversionResult.Fail(r.Source, ex.Message)).ToArray();
                        }
                        ConfirmResults(confirmed, results, confirmedResults);
                    }
                    if (nodes.Any(n => n.ResourceIdentity is not null))
                    {
                        try
                        {
                            var manifest = RawBitmapManifestWriter.Write(
                                nodes.First(n => n.ResourceIdentity is not null), stage, cancellationToken);
                            Directory.CreateDirectory(destination);
                            await PublishPreparedOutputAsync(File.OpenRead(manifest),
                                Path.Combine(destination, Path.GetFileName(manifest)), options.Overwrite,
                                cancellationToken).ConfigureAwait(false);
                        }
                        catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex) &&
                            (ex is IOException or InvalidOperationException or UnauthorizedAccessException))
                        {
                            // Resource manifests are supplemental; per-item conversion results remain authoritative.
                        }
                    }
                }
                catch (Exception failure)
                {
                    executionFailure = ExceptionDispatchInfo.Capture(failure);
                    if (RetainFailedPrerequisites(failure, stageOwner)) executionFailure.Throw();
                }
                try { await stageOwner.DisposeAsync().ConfigureAwait(false); }
                catch (Exception cleanupFailure)
                {
                    var failure = executionFailure?.SourceException ?? cleanupFailure;
                    RetainStage(failure, cleanupFailure, stageOwner);
                    if (executionFailure is null) throw;
                    failure.Data[StagingCleanupFailureDataKey] = cleanupFailure;
                }
                executionFailure?.Throw();
            }
            progress?.Report(new ConversionProgress(items.Length, items.Length, null));
            return results;
        }, cancellationToken).ConfigureAwait(false);
    }

    /// <summary>Publishes one complete prepared file through Shared's destination-sibling staging and original move policy.</summary>
    /// <param name="ownedPreparedInput">The exact prepared cursor, transferred here even on cancellation or invalid output.</param>
    /// <param name="destination">The original final output path.</param>
    /// <param name="overwrite">The unchanged caller-selected replacement policy.</param>
    /// <param name="cancellationToken">Cancels bounded copying and the final prepublication boundary.</param>
    /// <returns>Completion only after the prepared cursor closes and the final file is installed.</returns>
    /// <remarks>
    /// System-temporary group preparation is unchanged. The additional copy uses fixed scratch and one destination-side
    /// temporary. Failed output cleanup precedes the retained prepared cursor, private group directory and source lease.
    /// </remarks>
    internal static async Task PublishPreparedOutputAsync(Stream ownedPreparedInput, string destination, bool overwrite,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(ownedPreparedInput);
        var retirementAttempted = false;
        try
        {
            await StagedStreamExport.WriteGeneratedAsync(destination,
                (output, token) => ownedPreparedInput.CopyToAsync(output, 65536, token),
                StagedStreamPublicationPolicy.Move, overwrite, validateBeforePublish: () =>
                {
                    retirementAttempted = true;
                    ClosePreparedInput(ownedPreparedInput);
                }, cancellationToken: cancellationToken).ConfigureAwait(false);
        }
        catch (Exception failure)
        {
            if (!retirementAttempted)
            {
                if (StagedStreamExport.GetOutputRetirement(failure) is not null)
                {
                    failure.Data[ResourceContainer.InputRetirementDataKey] = ownedPreparedInput;
                }
                else
                {
                    ResourceContainer.RetireFailedInput(ownedPreparedInput, failure);
                }
            }
            throw;
        }
    }

    /// <summary>Retires the completed prepared cursor before publication without hiding an unsuccessful close.</summary>
    /// <param name="input">The exact cursor whose payload has already reached a closed sibling temporary.</param>
    private static void ClosePreparedInput(Stream input)
    {
        try
        {
            input.Dispose();
        }
        catch (Exception failure)
        {
            failure.Data[ResourceContainer.InputRetirementDataKey] = input;
            throw;
        }
    }

    /// <summary>Retains failed output and input cleanup before the private directory without attempting either again.</summary>
    /// <param name="failure">The completed inner failure whose declared cleanup remains unfinished.</param>
    /// <param name="stageOwner">The exact private directory owner, or null before a group has been created.</param>
    /// <returns>Whether cleanup ownership was transferred to the enclosing job's existing bridge.</returns>
    private bool RetainFailedPrerequisites(Exception failure, MediaInputOwner? stageOwner = null)
    {
        if (AssetExtractionOperation.GetRetirement(failure) is not { } prerequisites) return false;
        var retirement = stageOwner is null ? new MediaInputOwner(prerequisites)
            : new MediaInputOwner(prerequisites, stageOwner);
        RetainStage(failure, failure, retirement);
        return true;
    }

    /// <summary>Publishes the final ordered owner before execution drains and the source lease becomes eligible.</summary>
    /// <param name="failure">The unchanged original execution or cleanup failure.</param>
    /// <param name="cleanupFailure">The already observed cleanup diagnostic reported once by the job bridge.</param>
    /// <param name="retirement">Output, input and private-directory retirement in their required order.</param>
    private void RetainStage(Exception failure, Exception cleanupFailure, MediaInputOwner retirement)
    {
        failure.Data[StagingRetirementDataKey] = retirement;
        // Complete the app's derived projection after adding the outer directory; original Shared markers remain intact.
        failure.Data[AssetExtractionOperation.InputRetirementDataKey] = retirement;
        _stagingRetirement?.Retain(cleanupFailure, retirement);
    }

    /// <summary>Records a final output group and synchronously publishes it without checking cancellation.</summary>
    /// <param name="confirmed">Private final results whose array is never mutated after publication.</param>
    /// <param name="results">The execution's accumulated final results.</param>
    /// <param name="observer">A borrowed worker-thread callback whose exceptions propagate without translation or retry.</param>
    private static void ConfirmResults(ConversionResult[] confirmed, List<ConversionResult> results,
        Action<IReadOnlyList<ConversionResult>>? observer)
    {
        results.AddRange(confirmed);
        observer?.Invoke(Array.AsReadOnly(confirmed));
    }

    /// <summary>Admits one private parsed bank before progress and replays ordinary failures for each MIDI item.</summary>
    /// <param name="items">The complete filtered batch used to avoid bank access when no MIDI is selected.</param>
    /// <param name="options">The original explicit bank selection or Windows default policy.</param>
    /// <param name="token">Cancellation checked by captured input and synchronous parser boundaries.</param>
    /// <returns>A cached bank accessor, or null when this batch has no MIDI.</returns>
    /// <remarks>Cancellation and failed input retirement escape; per-item conversion handles ordinary bank failures.</remarks>
    private static Func<SoundFont>? PrepareMidiBank(ScanNode[] items, MidiRenderOptions options, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        if (!items.Any(node => node.Kind == NodeKind.LooseMid)) return null;
        var bank = new Lazy<SoundFont>(() => MidiSoundBank.Load(options, long.MaxValue, token).Bank);
        try { _ = bank.Value; }
        catch (Exception error) when (error is not OperationCanceledException && !ResourceContainer.HasPendingRetirement(error))
        {
            // Lazy retains the original failure; each MIDI reports it without suppressing other formats' outputs.
        }
        return () => bank.Value;
    }

    /// <summary>Uses the original converter for each kind and the execution's captured bank for MIDI.</summary>
    /// <param name="node">The exact original selected node.</param>
    /// <param name="output">The private staging directory for its source/language group.</param>
    /// <param name="midi">The unchanged MIDI options, including their validation contract.</param>
    /// <param name="loadMidiBank">The prepared bank accessor, present whenever MIDI occurs in the batch.</param>
    /// <param name="token">The job's independent cancellation token.</param>
    /// <returns>The original converter result without changing output names or quantization.</returns>
    private static ConversionResult ConvertOne(ScanNode node, string output, MidiRenderOptions midi,
        Func<SoundFont>? loadMidiBank, CancellationToken token) => node.Kind switch
        {
            NodeKind.BitmapDescriptor => BitmapResourceConverter.Convert(node, output, token),
            NodeKind.RawBitmap => RawBitmapConverter.Convert(node, output, token),
            NodeKind.StandardBitmap => StandardBitmapConverter.Convert(node, output, token),
            NodeKind.Cursor => CursorConverter.Convert(node, output, token),
            NodeKind.Icon => IconConverter.Convert(node, output, token),
            NodeKind.EmbeddedWav => EmbeddedWaveConverter.Convert(node, output, token),
            NodeKind.LooseBmp => LooseBmpConverter.Convert(node, output, token),
            NodeKind.LooseMid => MidiToWavConverter.Convert(node, output, midi, loadMidiBank!, token),
            NodeKind.LooseWav => WaveAudioConverter.Convert(node, output, token),
            _ => ConversionResult.Fail(node, $"Unsupported node kind: {node.Kind}")
        };

    private static string CommonRoot(ScanNode[] nodes)
    {
        if (nodes.Length == 0) return Directory.GetCurrentDirectory();
        var root = Path.GetDirectoryName(Path.GetFullPath(nodes[0].FilePath))!;
        foreach (var node in nodes.Skip(1))
        {
            while (Path.GetRelativePath(root, Path.GetFullPath(node.FilePath)) is var relative &&
                   (Path.IsPathRooted(relative) || relative == ".." || relative.StartsWith(".." + Path.DirectorySeparatorChar, StringComparison.Ordinal)))
                root = Path.GetDirectoryName(root) ?? throw new ArgumentException("Selected sources must share a filesystem root.", nameof(nodes));
        }
        return root;
    }
}

/// <summary>Reports completed items and the source currently being converted.</summary>
public sealed record ConversionProgress(int Completed, int Total, ScanNode? Current);
