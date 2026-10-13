namespace OregonTrailViewer.Core.Converters;

/// <summary>Converts explicitly selected nodes with independent results and collision-safe output paths.</summary>
public sealed class BatchConverter
{
    public BatchConverter(string outputRoot) => OutputRoot = Path.GetFullPath(outputRoot);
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

    /// <summary>Stages each source/language group before installing output; existing files require explicit overwrite.</summary>
    public async Task<IReadOnlyList<ConversionResult>> RunAsync(IEnumerable<ScanNode> selected, ConversionOptions options,
        IProgress<ConversionProgress>? progress = null, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(selected);
        ArgumentNullException.ThrowIfNull(options);
        var items = selected.Where(n => n.IsConvertible).Distinct().ToArray();
        return await Task.Run<IReadOnlyList<ConversionResult>>(() =>
        {
            var results = new List<ConversionResult>(items.Length);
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
                                pending.Add(ConvertOne(node, stage, options.Midi ?? new MidiRenderOptions(), cancellationToken));
                            }
                    }

                    foreach (var outputGroup in pending.GroupBy(r => r.OutputPath))
                    {
                        cancellationToken.ThrowIfCancellationRequested();
                        if (outputGroup.Key is not { } staged)
                        {
                            results.AddRange(outputGroup);
                            continue;
                        }
                        var output = Path.Combine(destination, Path.GetRelativePath(stage, staged));
                        try
                        {
                            Directory.CreateDirectory(Path.GetDirectoryName(output)!);
                            File.Move(staged, output, options.Overwrite);
                            results.AddRange(outputGroup.Select(r => r with { OutputPath = output }));
                        }
                        catch (IOException ex)
                        {
                            results.AddRange(outputGroup.Select(r => ConversionResult.Fail(r.Source, ex.Message)));
                        }
                    }
                    if (nodes.Any(n => n.ResourceIdentity is not null))
                    {
                        try
                        {
                            var manifest = RawBitmapManifestWriter.Write(group.Key.Item1, stage, group.Key.ResourceLanguageId, cancellationToken);
                            Directory.CreateDirectory(destination);
                            File.Move(manifest, Path.Combine(destination, Path.GetFileName(manifest)), options.Overwrite);
                        }
                        catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex) &&
                            (ex is IOException or InvalidOperationException or UnauthorizedAccessException))
                        {
                            // Resource manifests are supplemental; per-item conversion results remain authoritative.
                        }
                    }
                }
                finally
                {
                    Directory.Delete(stage, true);
                }
            }
            progress?.Report(new ConversionProgress(items.Length, items.Length, null));
            return results;
        }, cancellationToken).ConfigureAwait(false);
    }

    private static ConversionResult ConvertOne(ScanNode node, string output, MidiRenderOptions midi, CancellationToken token) => node.Kind switch
    {
        NodeKind.BitmapDescriptor => BitmapResourceConverter.Convert(node, output, token),
        NodeKind.RawBitmap => RawBitmapConverter.Convert(node, output, token),
        NodeKind.StandardBitmap => StandardBitmapConverter.Convert(node, output, token),
        NodeKind.Cursor => CursorConverter.Convert(node, output, token),
        NodeKind.Icon => IconConverter.Convert(node, output, token),
        NodeKind.EmbeddedWav => EmbeddedWaveConverter.Convert(node, output, token),
        NodeKind.LooseBmp => LooseBmpConverter.Convert(node, output, token),
        NodeKind.LooseMid => MidiToWavConverter.Convert(node, output, midi, token),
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
