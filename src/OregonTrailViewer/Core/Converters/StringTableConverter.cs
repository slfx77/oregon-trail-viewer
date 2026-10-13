using System.Globalization;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

public static class StringTableConverter
{
    static StringTableConverter()
    {
        // NE string tables decode with Windows-1252, which is not bundled
        // with .NET on non-Windows TFMs; the CodePages provider backfills it.
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    }

    public static ConversionResult Convert(ScanNode node, string outputRoot) => Convert(node, outputRoot, default);

    /// <summary>Exports one original string block with cancellation through capture, decoding and CSV writing.</summary>
    /// <param name="node">The original string-table node and its language and layout.</param>
    /// <param name="outputRoot">The existing export root.</param>
    /// <param name="cancellationToken">Cancels preparation and output boundaries.</param>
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

    /// <summary>Writes the existing combined string CSV with cancellation between resource, decoded and output rows.</summary>
    /// <param name="nodes">The original nodes from one container, using the existing block and language policy.</param>
    /// <param name="outputRoot">The existing export root.</param>
    /// <param name="cancellationToken">Cancels capture, parsing and writing.</param>
    /// <returns>One existing-format result per input node; cancellation and pending retirement failures propagate.</returns>
    public static IReadOnlyList<ConversionResult> ConvertContainer(
        IReadOnlyList<ScanNode> nodes, string outputRoot, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(nodes);
        ArgumentException.ThrowIfNullOrEmpty(outputRoot);
        cancellationToken.ThrowIfCancellationRequested();
        if (nodes.Count == 0) return [];

        if (nodes.Any(n => n.Kind != NodeKind.StringTable))
        {
            cancellationToken.ThrowIfCancellationRequested();
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Not a string table"))];
        }

        var first = nodes[0];
        if (nodes.Any(n => !string.Equals(n.FilePath, first.FilePath, StringComparison.OrdinalIgnoreCase)))
        {
            cancellationToken.ThrowIfCancellationRequested();
            return [.. nodes.Select(n => ConversionResult.Fail(n, "Mixed containers in batch"))];
        }

        try
        {
            var rows = LoadAllStrings(nodes, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            var container = OutputPathNames.ContainerKey(first.FilePath);
            var outDir = Path.Combine(outputRoot, "strings");
            Directory.CreateDirectory(outDir);
            var outPath = Path.Combine(outDir, $"{container}.csv");

            cancellationToken.ThrowIfCancellationRequested();
            using var writer = new StreamWriter(outPath, false, new UTF8Encoding(true));
            writer.WriteLine("block_id,string_id,value");
            foreach (var (blockId, id, value) in rows)
            {
                cancellationToken.ThrowIfCancellationRequested();
                writer.WriteLine(string.Create(
                    CultureInfo.InvariantCulture,
                    $"{blockId},{id},{CsvEscape(value)}"));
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

    public static IReadOnlyList<(int Id, string Value)> ParseStringBlock(
        byte[] bytes, int blockId, StringTableLayout layout = StringTableLayout.Utf16Block16) =>
        ParseStringBlock(bytes, blockId, layout, default);

    /// <summary>Parses the original 16-slot block layout with cancellation between decoded slots.</summary>
    /// <param name="bytes">The original captured block bytes.</param>
    /// <param name="blockId">The original numeric block identifier.</param>
    /// <param name="layout">The existing UTF-16 or NE Windows-1252 layout.</param>
    /// <param name="cancellationToken">Cancellation checked around synchronous decoding.</param>
    /// <returns>The original nonempty rows in slot order, retaining malformed-tail handling.</returns>
    internal static IReadOnlyList<(int Id, string Value)> ParseStringBlock(
        byte[] bytes, int blockId, StringTableLayout layout, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(bytes);
        cancellationToken.ThrowIfCancellationRequested();
        var rows = layout switch
        {
            StringTableLayout.NePascalAscii => ParseNePascalBlock(bytes, blockId, cancellationToken),
            _ => ParseUtf16Block16(bytes, blockId, cancellationToken)
        };
        cancellationToken.ThrowIfCancellationRequested();
        return rows;
    }

    /// <summary>Loads original block rows using the established ordering and preferred-language policy.</summary>
    /// <param name="nodes">The validated original nodes from one container.</param>
    /// <param name="cancellationToken">Cancellation passed through capture and each block's decoding.</param>
    /// <returns>The original block identifiers, row identifiers and values.</returns>
    private static List<(int BlockId, int Id, string Value)> LoadAllStrings(IReadOnlyList<ScanNode> nodes,
        CancellationToken cancellationToken)
    {
        using var module = ResourceContainer.Load(nodes[0].FilePath, nodes[0].ResourceLanguageId, cancellationToken);
        var rows = new List<(int BlockId, int Id, string Value)>();
        foreach (var node in nodes.OrderBy(n => n.ResourceNameId ?? 0))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (node.ResourceNameId is not int blockId) continue;
            var layout = node.StringTableLayout ?? StringTableLayout.Utf16Block16;
            var bytes = module.LoadResource(PeResources.RtString, (ushort)blockId);
            foreach (var (id, value) in ParseStringBlock(bytes, blockId, layout, cancellationToken))
            {
                cancellationToken.ThrowIfCancellationRequested();
                rows.Add((blockId, id, value));
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return rows;
    }

    /// <summary>Decodes the original UTF-16 slots without changing empty or truncated-slot handling.</summary>
    /// <param name="bytes">The original block bytes.</param>
    /// <param name="blockId">The numeric block identifier.</param>
    /// <param name="cancellationToken">Cancellation checked between slots and after each decoded value.</param>
    /// <returns>The original nonempty rows in slot order.</returns>
    private static List<(int Id, string Value)> ParseUtf16Block16(byte[] bytes, int blockId,
        CancellationToken cancellationToken)
    {
        var results = new List<(int Id, string Value)>();
        var baseId = (blockId - 1) * 16;
        var offset = 0;
        for (var i = 0; i < 16 && offset + 2 <= bytes.Length; i++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var length = bytes[offset] | (bytes[offset + 1] << 8);
            offset += 2;
            if (length == 0) continue;
            var byteCount = length * 2;
            if (offset + byteCount > bytes.Length) break;
            var value = Encoding.Unicode.GetString(bytes, offset, byteCount);
            cancellationToken.ThrowIfCancellationRequested();
            offset += byteCount;
            results.Add((baseId + i, value));
        }

        return results;
    }

    /// <summary>Decodes the original NE Windows-1252 slots without changing malformed-tail handling.</summary>
    /// <param name="bytes">The original Pascal string block bytes.</param>
    /// <param name="blockId">The numeric block identifier.</param>
    /// <param name="cancellationToken">Cancellation checked between slots and after each decoded value.</param>
    /// <returns>The original nonempty rows in slot order.</returns>
    private static List<(int Id, string Value)> ParseNePascalBlock(byte[] bytes, int blockId,
        CancellationToken cancellationToken)
    {
        // NE RT_STRING uses the same 16-slot block model as PE, but each slot
        // is a Pascal ASCII (u8 length + Windows-1252 bytes) record — not a
        // u16 length + UTF-16 payload. Windows-1252 is the right decoder for
        // the US-English Oregon Trail CD; Encoding.GetEncoding(1252) is always
        // available in .NET for Windows releases.
        var results = new List<(int Id, string Value)>();
        var ansi = Encoding.GetEncoding(1252);
        var baseId = (blockId - 1) * 16;
        var offset = 0;
        for (var i = 0; i < 16 && offset < bytes.Length; i++)
        {
            cancellationToken.ThrowIfCancellationRequested();
            int length = bytes[offset];
            offset += 1;
            if (length == 0) continue;
            if (offset + length > bytes.Length) break;
            var value = ansi.GetString(bytes, offset, length);
            cancellationToken.ThrowIfCancellationRequested();
            offset += length;
            results.Add((baseId + i, value));
        }

        return results;
    }

    private static string CsvEscape(string value)
    {
        if (value.IndexOfAny([',', '"', '\n', '\r']) < 0) return value;
        return "\"" + value.Replace("\"", "\"\"", StringComparison.Ordinal) + "\"";
    }
}
