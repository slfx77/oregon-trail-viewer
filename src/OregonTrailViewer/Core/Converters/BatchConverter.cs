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
                    NodeKind.StringTable => StringTableConverter.Convert(node, OutputRoot),
                    NodeKind.RcDataText => RcDataTextConverter.Convert(node, OutputRoot),
                    NodeKind.LooseBmp => LooseBmpConverter.Convert(node, OutputRoot),
                    NodeKind.LooseMid => MidiToWavConverter.Convert(node, OutputRoot),
                    NodeKind.LooseWav => WaveAudioConverter.Convert(node, OutputRoot),
                    _ => ConversionResult.Fail(node, $"Unsupported node kind: {node.Kind}")
                };
                results.Add(result);
            }

            progress?.Report(new ConversionProgress(items.Count, items.Count, null));
        }, cancellationToken).ConfigureAwait(false);

        return results;
    }
}

public sealed record ConversionProgress(int Completed, int Total, ScanNode? Current);