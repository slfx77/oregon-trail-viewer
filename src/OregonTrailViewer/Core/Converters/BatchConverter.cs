namespace OregonTrailViewer.Core.Converters;

public sealed class BatchConverter
{
    public BatchConverter(string outputRoot)
    {
        OutputRoot = outputRoot;
    }

    public string OutputRoot { get; }

    public async Task<IReadOnlyList<ConversionResult>> RunAsync(
        IEnumerable<ScanNode> selected,
        IProgress<ConversionProgress>? progress = null,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(selected);

        var items = selected.Where(n => n.IsConvertible && n.IsChecked == true).ToList();
        var results = new List<ConversionResult>(items.Count);

        BitmapResourceConverter.ClearPaletteCache();

        await Task.Run(() =>
        {
            var stringGroups = GroupByContainer(items, NodeKind.StringTable);
            var textGroups = GroupByContainer(items, NodeKind.RcDataText);
            var stringCache = new Dictionary<string, IReadOnlyDictionary<ScanNode, ConversionResult>>(
                StringComparer.OrdinalIgnoreCase);
            var textCache = new Dictionary<string, IReadOnlyDictionary<ScanNode, ConversionResult>>(
                StringComparer.OrdinalIgnoreCase);

            for (var i = 0; i < items.Count; i++)
            {
                cancellationToken.ThrowIfCancellationRequested();
                var node = items[i];
                progress?.Report(new ConversionProgress(i, items.Count, node));

                var result = node.Kind switch
                {
                    NodeKind.BitmapDescriptor => BitmapResourceConverter.Convert(node, OutputRoot),
                    NodeKind.RawBitmap => RawBitmapConverter.Convert(node, OutputRoot),
                    NodeKind.StandardBitmap => StandardBitmapConverter.Convert(node, OutputRoot),
                    NodeKind.Cursor => CursorConverter.Convert(node, OutputRoot),
                    NodeKind.Icon => IconConverter.Convert(node, OutputRoot),
                    NodeKind.EmbeddedWav => EmbeddedWaveConverter.Convert(node, OutputRoot),
                    NodeKind.StringTable => ResolveGroup(node, stringGroups, stringCache,
                        StringTableConverter.ConvertContainer),
                    NodeKind.RcDataText => ResolveGroup(node, textGroups, textCache,
                        RcDataTextConverter.ConvertContainer),
                    NodeKind.LooseBmp => LooseBmpConverter.Convert(node, OutputRoot),
                    NodeKind.LooseMid => MidiToWavConverter.Convert(node, OutputRoot),
                    NodeKind.LooseWav => WaveAudioConverter.Convert(node, OutputRoot),
                    _ => ConversionResult.Fail(node, $"Unsupported node kind: {node.Kind}")
                };
                results.Add(result);
            }

            EmitManifests(items);
            progress?.Report(new ConversionProgress(items.Count, items.Count, null));
        }, cancellationToken).ConfigureAwait(false);

        return results;
    }

    private void EmitManifests(IEnumerable<ScanNode> items)
    {
        // Per-container manifest CSV beside the batch output. We emit one for
        // every container that contributed at least one bitmap-shaped node so
        // the user always has the "what's in this binary, what's classified"
        // index after a batch convert.
        var containers = items
            .Where(n => n.Kind is NodeKind.BitmapDescriptor or NodeKind.RawBitmap or NodeKind.RcDataText
                or NodeKind.EmbeddedWav or NodeKind.StringTable or NodeKind.StandardBitmap)
            .Select(n => n.FilePath)
            .Distinct(StringComparer.OrdinalIgnoreCase);

        foreach (var containerPath in containers)
        {
            try
            {
                RawBitmapManifestWriter.Write(containerPath, OutputRoot);
            }
            catch
            {
                // A failed manifest write shouldn't fail the batch — the
                // converted PNGs/CSVs are still on disk.
            }
        }
    }

    private static Dictionary<string, IReadOnlyList<ScanNode>> GroupByContainer(
        IEnumerable<ScanNode> nodes, NodeKind kind) => nodes
            .Where(n => n.Kind == kind)
            .GroupBy(n => n.FilePath, StringComparer.OrdinalIgnoreCase)
            .ToDictionary(g => g.Key, g => (IReadOnlyList<ScanNode>)g.ToList(), StringComparer.OrdinalIgnoreCase);

    private ConversionResult ResolveGroup(
        ScanNode node,
        Dictionary<string, IReadOnlyList<ScanNode>> groups,
        Dictionary<string, IReadOnlyDictionary<ScanNode, ConversionResult>> cache,
        Func<IReadOnlyList<ScanNode>, string, IReadOnlyList<ConversionResult>> convert)
    {
        if (!cache.TryGetValue(node.FilePath, out var resolved))
        {
            var batch = convert(groups[node.FilePath], OutputRoot);
            resolved = batch.ToDictionary(r => r.Source);
            cache[node.FilePath] = resolved;
        }

        return resolved[node];
    }
}

public sealed record ConversionProgress(int Completed, int Total, ScanNode? Current);
