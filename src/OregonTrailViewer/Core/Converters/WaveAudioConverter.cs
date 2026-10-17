using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core.Converters;

public static class WaveAudioConverter
{
    public static ConversionResult Convert(ScanNode node, string outputRoot)
        => Convert(node, outputRoot, default);

    /// <summary>Copies a retained loose WAVE through its original cursor, preserving the legacy native-copy route for unattached nodes.</summary>
    /// <param name="node">The original loose WAVE file.</param>
    /// <param name="outputRoot">The conversion output or batch staging root.</param>
    /// <param name="cancellationToken">Cancels retained reads and copy boundaries; the legacy native copy is synchronous.</param>
    /// <returns>The original output path or ordinary per-item failure.</returns>
    /// <exception cref="OperationCanceledException">The caller canceled before copying completed.</exception>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind != NodeKind.LooseWav)
        {
            return ConversionResult.Fail(node, "Not a loose WAVE audio file");
        }

        Stream? input = null;
        string outPath;
        try
        {
            input = node.ResourceInputs is null ? null : node.OpenLooseRead(cancellationToken);
            var header = input is null ? WaveHeader.TryRead(node.FilePath) : WaveHeader.TryRead(input, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            if (header is null)
            {
                if (input is not null)
                {
                    var invalidInput = input;
                    input = null;
                    CloseInput(invalidInput);
                }
                return ConversionResult.Fail(node, "WAVE header could not be read");
            }

            var outDir = Path.Combine(outputRoot, "audio", "wave");
            Directory.CreateDirectory(outDir);
            outPath = Path.Combine(outDir, BuildOutputFileName(node.FilePath));

            cancellationToken.ThrowIfCancellationRequested();
            if (input is null)
            {
                File.Copy(node.FilePath, outPath, true);
                cancellationToken.ThrowIfCancellationRequested();
                return ConversionResult.Ok(node, outPath);
            }
        }
        catch (Exception failure)
        {
            if (input is not null) ResourceContainer.RetireFailedInput(input, failure);
            if (ResourceContainer.HasPendingRetirement(failure) ||
                failure is OperationCanceledException && cancellationToken.IsCancellationRequested) throw;
            return ConversionResult.Fail(node, failure.Message);
        }
        return PublishRetained(node, input, outPath, cancellationToken);
    }

    /// <summary>Copies an owning WAVE cursor to Shared's stage and closes it before any destination replacement.</summary>
    /// <param name="node">The unchanged loose or embedded occurrence returned in the conversion result.</param>
    /// <param name="input">The admitted original cursor, transferred here even if staging cannot start.</param>
    /// <param name="output">The existing converter's planned destination and original path spelling.</param>
    /// <param name="cancellationToken">Cancels bounded reads and the final prepublication boundary.</param>
    /// <returns>The existing success or ordinary per-item failure result.</returns>
    /// <remarks>Marked input-retirement and independent staging-cleanup failures propagate for explicit recovery.</remarks>
    internal static ConversionResult PublishRetained(ScanNode node, Stream input, string output,
        CancellationToken cancellationToken)
    {
        var admitted = false;
        Exception? generationFailure = null;
        try
        {
            StagedStreamExport.WriteGeneratedAsync(output, async (destination, token) =>
            {
                admitted = true;
                try
                {
                    await CopyAndCloseInputAsync(input, destination, token).ConfigureAwait(false);
                }
                catch (Exception failure)
                {
                    generationFailure = failure;
                    throw;
                }
            }, overwrite: true, cancellationToken: cancellationToken).GetAwaiter().GetResult();
            return ConversionResult.Ok(node, output);
        }
        catch (Exception failure)
        {
            if (!admitted) ResourceContainer.RetireFailedInput(input, failure);
            if (ResourceContainer.HasPendingRetirement(failure) ||
                failure is OperationCanceledException && cancellationToken.IsCancellationRequested ||
                failure is AggregateException && !ReferenceEquals(failure, generationFailure)) throw;
            return ConversionResult.Fail(node, failure.Message);
        }
    }

    /// <summary>Finishes bounded copying and synchronous input retirement before Shared may publish its temporary.</summary>
    /// <param name="input">The exact owning original cursor.</param>
    /// <param name="destination">Shared's borrowed temporary output, which remains open and owned by Shared.</param>
    /// <param name="cancellationToken">The unchanged conversion token.</param>
    /// <returns>Completion after both copying and the first close attempt succeed.</returns>
    private static async Task CopyAndCloseInputAsync(Stream input, Stream destination,
        CancellationToken cancellationToken)
    {
        try
        {
            using var cursor = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            await cursor.CopyToAsync(destination, 65536, cancellationToken).ConfigureAwait(false);
        }
        catch (Exception failure)
        {
            ResourceContainer.RetireFailedInput(input, failure);
            throw;
        }
        CloseInput(input);
    }

    /// <summary>Attempts the original synchronous close once and retains a failed owner for an explicit retry.</summary>
    /// <param name="input">The exact cursor whose complete payload is prepared or whose header was rejected.</param>
    private static void CloseInput(Stream input)
    {
        try { input.Dispose(); }
        catch (Exception failure)
        {
            failure.Data[ResourceContainer.InputRetirementDataKey] = input;
            throw;
        }
    }

    private static string BuildOutputFileName(string path)
    {
        var baseName = Path.GetFileNameWithoutExtension(path);
        var extension = Path.GetExtension(path);
        if (extension.Equals(".wav", StringComparison.OrdinalIgnoreCase))
        {
            return baseName + ".wav";
        }

        var sourceExtension = extension.TrimStart('.').ToLowerInvariant();
        return string.IsNullOrEmpty(sourceExtension)
            ? baseName + ".wav"
            : $"{baseName}.{sourceExtension}.wav";
    }
}
