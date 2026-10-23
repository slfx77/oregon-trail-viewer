using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Playback;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Stages an original loose or embedded WAVE in an independently owned immutable preview file.</summary>
/// <remarks>
/// The caller validates catalog membership and retains its exact source snapshot lease throughout preparation
/// and playback. Both loose and captured resource streams use bounded shared-file staging. Attached nodes borrow
/// their source's retained inputs; legacy nodes capture by path. This helper neither decodes nor validates WAVE samples.
/// </remarks>
public static class ScanWavePreparation
{
    /// <summary>The exception-data key retaining unfinished input and prepared-file cleanup for an explicit retry.</summary>
    public const string RetirementDataKey = "ScanWavePreparation.Retirement";

    /// <summary>Finds failed staging or earlier source admission cleanup without retrying either.</summary>
    /// <param name="failure">The completed preview preparation failure, including source opening before staging starts.</param>
    /// <returns>The existing ordered staging owner, or the exact source-opening prerequisites, to retain before its lease.</returns>
    internal static IAsyncDisposable? GetInputRetirement(Exception failure)
    {
        ArgumentNullException.ThrowIfNull(failure);
        return failure.Data[RetirementDataKey] as IAsyncDisposable ?? AssetExtractionOperation.GetRetirement(failure);
    }

    /// <summary>Copies one original WAVE payload without changing its resource name, language or encoded bytes.</summary>
    /// <param name="node">The current source's loose WAVE or fully identified embedded WAVE occurrence.</param>
    /// <param name="cancellationToken">Cancels resource capture, bounded staging and ownership transfer.</param>
    /// <returns>An independent file owner that the caller transfers to playback or disposes.</returns>
    /// <exception cref="ArgumentException">The source path or embedded resource identity is missing or invalid.</exception>
    /// <exception cref="NotSupportedException">The node is not an existing WAVE kind.</exception>
    /// <exception cref="OperationCanceledException">Preparation was canceled before ownership returned.</exception>
    /// <exception cref="AggregateException">Preparation and cleanup both fail; unfinished owners remain in <see cref="RetirementDataKey"/>.</exception>
    public static async Task<PreparedMediaFile> PrepareAsync(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind is not (NodeKind.LooseWav or NodeKind.EmbeddedWav))
            throw new NotSupportedException("The selected node is not a WAVE asset.");
        ArgumentException.ThrowIfNullOrWhiteSpace(node.FilePath);
        if (node.Kind == NodeKind.EmbeddedWav &&
            (node.ResourceIdentity is null || node.ResourceTypeId is < 0 or > ushort.MaxValue ||
             node.ResourceNameId is < 0 or > ushort.MaxValue || node.ResourceNameString is { Length: 0 }))
            throw new ArgumentException("The embedded WAVE requires a complete resource identity.", nameof(node));
        cancellationToken.ThrowIfCancellationRequested();

        if (node.Kind == NodeKind.LooseWav)
            return await PrepareLooseAsync(node, cancellationToken).ConfigureAwait(false);

        var input = await Task.Run(() => EmbeddedWaveConverter.OpenRead(node, cancellationToken), cancellationToken)
            .ConfigureAwait(false);
        return await PrepareLooseAsync(input, static (source, token) => PreparedMediaFile.CreateAsync(source, ".wav",
            source.Length, cancellationToken: token), cancellationToken).ConfigureAwait(false);
    }

    /// <summary>Closes the independent source cursor before transferring the independently prepared file.</summary>
    /// <param name="node">The original loose WAVE, borrowing its retained input when attached.</param>
    /// <param name="cancellationToken">Cancels the shared exact-length staging operation.</param>
    /// <returns>The completed file owner; the caller continues to own its original source lease.</returns>
    private static Task<PreparedMediaFile> PrepareLooseAsync(ScanNode node, CancellationToken cancellationToken)
    {
        var input = node.OpenLooseRead(cancellationToken);
        return PrepareLooseAsync(input, static (source, token) => PreparedMediaFile.CreateAsync(source, ".wav",
            source.Length, cancellationToken: token), cancellationToken);
    }

    /// <summary>Transfers one loose or captured resource input through staging, retaining unfinished prerequisites if cleanup fails.</summary>
    /// <param name="input">The exclusive original stream, owned on entry and retired before a successful return.</param>
    /// <param name="prepare">The awaited shared-file staging operation borrowing the stream until it returns.</param>
    /// <param name="cancellationToken">Cancels staging or adoption after the original stream has closed.</param>
    /// <returns>The completed file owner; failed cleanup is retained on the thrown exception for an explicit retry.</returns>
    internal static async Task<PreparedMediaFile> PrepareLooseAsync(Stream input,
        Func<Stream, CancellationToken, Task<PreparedMediaFile>> prepare, CancellationToken cancellationToken)
    {
        var inputOwner = new MediaInputOwner(input);
        PreparedMediaFile? prepared = null;
        try
        {
            cancellationToken.ThrowIfCancellationRequested();
            prepared = await prepare(input, cancellationToken).ConfigureAwait(false);
            await inputOwner.DisposeAsync().ConfigureAwait(false);
            cancellationToken.ThrowIfCancellationRequested();
            return prepared;
        }
        catch (Exception failure)
        {
            if (PreparedMediaFile.GetInputRetirement(failure) is { } staging)
            {
                // Shared already attempted storage cleanup. Keep it ahead of the original cursor without retrying here.
                failure.Data[RetirementDataKey] = new MediaInputOwner(staging, inputOwner);
                throw;
            }
            var retirement = prepared is null ? inputOwner : new MediaInputOwner(inputOwner, prepared);
            try { await retirement.DisposeAsync().ConfigureAwait(false); }
            catch (Exception cleanup)
            {
                var combined = new AggregateException(failure, cleanup);
                combined.Data[RetirementDataKey] = retirement;
                throw combined;
            }
            throw;
        }
    }
}
