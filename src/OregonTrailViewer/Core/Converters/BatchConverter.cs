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
                    NodeKind.PeBitmapDescriptor => BitmapResourceConverter.Convert(node, OutputRoot),
                    NodeKind.PeRawBitmap => RawBitmapConverter.Convert(node, OutputRoot),
                    NodeKind.PeCursor => CursorConverter.Convert(node, OutputRoot),
                    NodeKind.PeEmbeddedWav => EmbeddedWaveConverter.Convert(node, OutputRoot),
                    NodeKind.PeStringTable => StringTableConverter.Convert(node, OutputRoot),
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