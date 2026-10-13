using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
///     Decodes RT_RCDATA resources that hold plain ASCII prose (Windows-1252)
///     — the trail-guidebook entries (0x5654..0x569C), the developer credits
///     (0x5DC0..0x5DCD), the MECC studio address (0x7533), and the in-game
///     intro paragraphs (0x7D01..0x7D03), all of which the engine ships as
///     RT_RCDATA rather than RT_STRING. The container-level batch consolidates
///     every text payload into a single multi-line CSV so consumers don't have
///     to chase 80+ tiny .txt files.
/// </summary>
public static class RcDataTextConverter
{
    static RcDataTextConverter() => Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, default);

    /// <summary>Exports one original RCDATA text payload with cancellation through capture, decoding and CSV writing.</summary>
    /// <param name="node">The original resource node, including its language and named or numeric identity.</param>
    /// <param name="outputRoot">The existing export root.</param>
    /// <param name="cancellationToken">Cancels preparation and writing without changing the output format.</param>
    /// <returns>The existing conversion result; caller cancellation and pending retirement failures propagate.</returns>
    public static ConversionResult Convert(ScanNode node, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        var batch = ConvertContainer([node], outputRoot, cancellationToken);
        return batch[0];
    }

    public static IReadOnlyList<ConversionResult> ConvertContainer(
        IReadOnlyList<ScanNode> nodes, string outputRoot) => ConvertContainer(nodes, outputRoot, default);

    /// <summary>Writes the existing combined RCDATA CSV with cancellation between resource and output rows.</summary>
    /// <param name="nodes">The original nodes from one container, retained in the existing ordering policy.</param>
    /// <param name="outputRoot">The existing export root.</param>
    /// <param name="cancellationToken">Cancels capture, decoding and output boundaries.</param>
    /// <returns>One existing-format result per input node; cancellation and pending retirement failures propagate.</returns>
    public static IReadOnlyList<ConversionResult> ConvertContainer(
        IReadOnlyList<ScanNode> nodes, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(nodes);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();
        if (nodes.Count == 0) return [];

        if (nodes.Any(n => n.Kind != NodeKind.RcDataText))
        {
            cancellationToken.ThrowIfCancellationRequested();
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Not an RCDATA text payload"))];
        }

        var first = nodes[0];
        if (nodes.Any(n => !string.Equals(n.FilePath, first.FilePath, StringComparison.OrdinalIgnoreCase)))
        {
            cancellationToken.ThrowIfCancellationRequested();
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Mixed containers in batch"))];
        }

        try
        {
            var rows = LoadAllText(nodes, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(first.FilePath);
            var outDir = Path.Combine(outputRoot, "text");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"{container}.csv");

            cancellationToken.ThrowIfCancellationRequested();
            using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
            writer.WriteLine("resource_id,label,text");
            foreach (var (id, label, text) in rows)
            {
                cancellationToken.ThrowIfCancellationRequested();
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{CsvEscape(id)},{CsvEscape(label)},{CsvEscape(text)}"));
                cancellationToken.ThrowIfCancellationRequested();
            }

            writer.Flush();
            cancellationToken.ThrowIfCancellationRequested();
            return [.. nodes.Select(n => ConversionResult.Ok(n, outPath))];
        }
        catch (Exception ex) when (!ResourceContainer.HasPendingRetirement(ex)
            && (ex is not OperationCanceledException || !cancellationToken.IsCancellationRequested))
        {
            return [.. nodes.Select(n => ConversionResult.Fail(n, ex.Message))];
        }
    }

    public static string LoadText(ScanNode node) => LoadText(node, default);

    /// <summary>Decodes the exact original resource as Windows-1252 while retaining its existing trailing-NUL policy.</summary>
    /// <param name="node">The original RCDATA resource identity and optional language.</param>
    /// <param name="cancellationToken">Cancels capture and checks the synchronous text-decoding boundaries.</param>
    /// <returns>The original decoded text without formatting or whitespace changes.</returns>
    public static string LoadText(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.RcDataText)
        {
            throw new InvalidOperationException("Not an RCDATA text payload");
        }

        if (node.ResourceIdentity is null)
        {
            throw new InvalidOperationException("Missing resource type/name ids");
        }

        cancellationToken.ThrowIfCancellationRequested();
        using var module = ResourceContainer.Load(node.FilePath, node.ResourceLanguageId, cancellationToken);
        return DecodeText(module, node.ResourceIdentity!.Value, cancellationToken);
    }

    /// <summary>Loads original text rows in the existing resource-name order with cancellation between payloads.</summary>
    /// <param name="nodes">The validated nodes from one container.</param>
    /// <param name="cancellationToken">Cancellation for module capture and each decoded row.</param>
    /// <returns>The original identifiers, labels and decoded text.</returns>
    private static List<(string Id, string Label, string Text)> LoadAllText(IReadOnlyList<ScanNode> nodes,
        CancellationToken cancellationToken)
    {
        using var module = ResourceContainer.Load(nodes[0].FilePath, nodes[0].ResourceLanguageId, cancellationToken);
        var rows = new List<(string Id, string Label, string Text)>();
        foreach (var node in nodes.OrderBy(n => n.ResourceNameId ?? 0))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (node.ResourceIdentity is null)
            {
                continue;
            }

            var text = DecodeText(module, node.ResourceIdentity!.Value, cancellationToken);
            rows.Add((node.ResourceNameString ?? $"0x{node.ResourceNameId:X4}", node.DisplayName, text));
        }

        cancellationToken.ThrowIfCancellationRequested();
        return rows;
    }

    /// <summary>Preserves the legacy byte decoding while checking cancellation around reads and decoding.</summary>
    /// <param name="module">The retained captured module.</param>
    /// <param name="entry">The exact resource identity.</param>
    /// <param name="cancellationToken">Cancellation for this payload's bounded checks.</param>
    /// <returns>Windows-1252 text with only the original trailing zero bytes removed.</returns>
    private static string DecodeText(IResourceContainer module, ResourceEntry entry, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var bytes = module.LoadResourceBytesById(entry);
        cancellationToken.ThrowIfCancellationRequested();
        // Trim trailing zeros (NE allocations always pad up to a sector
        // boundary; the engine treats the first NUL as end-of-string).
        var len = bytes.Length;
        while (len > 0 && bytes[len - 1] == 0)
        {
            if ((len & 4095) == 0) cancellationToken.ThrowIfCancellationRequested();
            len--;
        }
        cancellationToken.ThrowIfCancellationRequested();
        var text = Encoding.GetEncoding(1252).GetString(bytes, 0, len);
        cancellationToken.ThrowIfCancellationRequested();
        return text;
    }

    private static string CsvEscape(string value)
    {
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }
}
