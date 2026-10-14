using System.Globalization;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Slfx77.Multitool.Core.Inspection;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Prepares shared document rows from the original string-table and RCDATA text readers.</summary>
/// <remarks>
/// The caller verifies exact catalog membership and retains its source snapshot lease until preparation completes.
/// Documents borrow identity markers and own copied display values, without acquiring a source lease or session.
/// Resource reads borrow the source's retained inputs when present. Legacy path loading and resource parsing remain
/// synchronous and buffer individual resources on the preparation worker.
/// </remarks>
public static class ScanDocumentPreparation
{
    /// <summary>Reads one original resource on a worker and rejects canceled or retired results before returning it.</summary>
    /// <param name="node">The current source's exact string-table or RCDATA text node.</param>
    /// <param name="snapshot">The caller-retained source generation to identify in the document.</param>
    /// <param name="cancellationToken">Cancels queued work and publication around the legacy synchronous reader.</param>
    /// <returns>An immutable document with one target for the original node and unformatted source text.</returns>
    /// <exception cref="ArgumentException">A string-table node has no block identifier.</exception>
    /// <exception cref="NotSupportedException">The node has no existing text-document preview.</exception>
    /// <exception cref="OperationCanceledException">The request or its original source has retired.</exception>
    public static async Task<StructuredDocument> PrepareAsync(ScanNode node, BrowserSnapshot snapshot,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentNullException.ThrowIfNull(snapshot);
        if (node.Kind is not (NodeKind.StringTable or NodeKind.RcDataText))
            throw new NotSupportedException("The selected node has no text-document preview.");
        if (node.Kind == NodeKind.StringTable && node.ResourceNameId is null)
            throw new ArgumentException("The string table requires its original block identifier.", nameof(node));
        ThrowIfCanceled(snapshot, cancellationToken);
        var document = await Task.Run(() => CreateDocument(node, snapshot, cancellationToken), cancellationToken)
            .ConfigureAwait(false);
        ThrowIfCanceled(snapshot, cancellationToken);
        return document;
    }

    /// <summary>Preserves the existing resource identity, layout and parser order while copying immutable display values.</summary>
    /// <param name="node">The validated original resource node.</param>
    /// <param name="snapshot">The borrowed source identity and generation.</param>
    /// <param name="cancellationToken">Cancellation checked before starting the synchronous resource reader.</param>
    /// <returns>The prepared source document, with localized notes separate from raw resource strings.</returns>
    private static StructuredDocument CreateDocument(ScanNode node, BrowserSnapshot snapshot,
        CancellationToken cancellationToken)
    {
        ThrowIfCanceled(snapshot, cancellationToken);
        var domain = new InspectionDomain(snapshot.Source, snapshot.Generation, node,
            typeof(ScanDocumentPreparation), typeof(ScanNode), 1);
        var target = new InspectionTarget(domain, 0);
        var title = DocumentText.Raw(node.DisplayName);
        var caption = DocumentText.Raw(node.Detail);
        if (node.Kind == NodeKind.RcDataText)
            return new StructuredDocument(domain, title, target, caption,
                text: DocumentText.Raw(RcDataTextConverter.LoadText(node, cancellationToken)));

        var blockId = node.ResourceNameId!.Value;
        using var module = node.OpenResources(cancellationToken);
        var bytes = node.ResourceIdentity is { } identity ? module.LoadResourceBytesById(identity)
            : module.LoadResource(PeResources.RtString, (ushort)blockId);
        ThrowIfCanceled(snapshot, cancellationToken);
        var rows = StringTableConverter.ParseStringBlock(bytes, blockId,
            node.StringTableLayout ?? StringTableLayout.Utf16Block16, cancellationToken);
        ThrowIfCanceled(snapshot, cancellationToken);
        return new StructuredDocument(domain, title, target, caption,
            properties: rows.Select(row => new DocumentProperty(
                DocumentText.Raw(row.Id.ToString(CultureInfo.InvariantCulture)), DocumentText.Raw(row.Value))),
            note: rows.Count == 0 ? DocumentText.Resource("Preview.StringBlockEmpty")
                : DocumentText.Resource("Preview.StringBlockCount", rows.Count, blockId));
    }

    /// <summary>Prevents queued or completed work from publishing after its request or exact source has retired.</summary>
    /// <param name="snapshot">The caller-retained source generation.</param>
    /// <param name="cancellationToken">The current selected-preview request.</param>
    private static void ThrowIfCanceled(BrowserSnapshot snapshot, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        snapshot.CancellationToken.ThrowIfCancellationRequested();
    }
}
