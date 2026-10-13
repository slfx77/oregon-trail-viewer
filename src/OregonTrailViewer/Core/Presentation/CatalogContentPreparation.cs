using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Assets;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Admits an exact catalog occurrence to a leased original-byte reader without changing source ownership.</summary>
/// <remarks>
/// The reader opens the retained source on a worker and owns its independent snapshot lease until cleanup completes.
/// Shared bounds page and search buffers; embedded streams retain a compact immutable resource capture until disposal.
/// Module capture bounds payload memory and spills larger resource ranges to Shared's private temporary storage.
/// No bytes are opened during reader construction, and no new source session or converted payload is created.
/// </remarks>
public static class CatalogContentPreparation
{
    /// <summary>The exception-data key retaining incomplete admission cleanup for an explicit retry.</summary>
    public const string RetirementDataKey = "CatalogContentPreparation.Retirement";

    /// <summary>Validates exact catalog membership and transfers an independently acquired source lease to a lazy reader.</summary>
    /// <param name="snapshot">The existing Oregon source generation that owns the catalog.</param>
    /// <param name="entry">The original entry object from that exact source's completed catalog.</param>
    /// <param name="ct">Cancels admission without retiring the source or an already returned reader.</param>
    /// <returns>A reader owned by the caller until transferred to a content view or disposed.</returns>
    /// <exception cref="ArgumentNullException">The snapshot or entry is null.</exception>
    /// <exception cref="ArgumentException">The source is not Oregon or the entry is not an exact catalog member.</exception>
    /// <exception cref="OperationCanceledException">Admission or the captured source generation was canceled.</exception>
    /// <exception cref="InvalidOperationException">The source retired before its independent lease could be acquired.</exception>
    /// <exception cref="AggregateException">Admission and cleanup failed; unfinished ownership remains in <see cref="RetirementDataKey"/>.</exception>
    public static async Task<AssetContentReader> CreateAsync(BrowserSnapshot snapshot, AssetCatalogEntry entry,
        CancellationToken ct)
    {
        ArgumentNullException.ThrowIfNull(snapshot);
        ArgumentNullException.ThrowIfNull(entry);
        ct.ThrowIfCancellationRequested();
        snapshot.CancellationToken.ThrowIfCancellationRequested();
        if (snapshot.Source is not OregonAssetSource source)
            throw new ArgumentException("Content inspection requires an Oregon source catalog.", nameof(snapshot));

        var owner = new MediaInputOwner(snapshot.AcquireLease());
        try
        {
            var content = await source.LoadAsync(snapshot.CancellationToken).WaitAsync(ct).ConfigureAwait(false);
            ct.ThrowIfCancellationRequested();
            snapshot.CancellationToken.ThrowIfCancellationRequested();
            if (!content.Catalog.Any(candidate => ReferenceEquals(candidate, entry)))
                throw new ArgumentException("The entry does not belong to this exact source catalog.", nameof(entry));
            var reference = new AssetReference(source.Id, entry.Id);
            return new AssetContentReader(token => OpenReadOnWorkerAsync(source, reference, token), owner,
                reference, entry.SizeBytes, snapshot.CancellationToken);
        }
        catch (Exception failure)
        {
            try { await owner.DisposeAsync().ConfigureAwait(false); }
            catch (Exception cleanup)
            {
                var combined = new AggregateException(failure, cleanup);
                combined.Data[RetirementDataKey] = owner;
                throw combined;
            }
            throw;
        }
    }

    /// <summary>Runs the original source's identity-checked opening away from the native presentation thread.</summary>
    /// <param name="source">The source retained by the reader's transferred snapshot lease.</param>
    /// <param name="reference">The exact catalog identity validated during admission.</param>
    /// <param name="ct">Cancels opening while the reader retains and drains its source owner.</param>
    /// <returns>An independently positioned original stream owned by the reader.</returns>
    private static async ValueTask<Stream> OpenReadOnWorkerAsync(OregonAssetSource source, AssetReference reference,
        CancellationToken ct) =>
        await Task.Run(async () => await source.OpenReadAsync(reference, ct).ConfigureAwait(false), ct)
            .ConfigureAwait(false);
}
