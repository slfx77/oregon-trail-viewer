using System.Globalization;
using Slfx77.Multitool.Core.Presentation.Reports;

namespace OregonTrailViewer.Core.Presentation;

/// <summary>Builds reports directly from the current source's original asset catalog.</summary>
internal static class OregonReportCatalog
{
    internal static IReadOnlyList<ReportEntry> Create(IReadOnlyList<AssetCatalogEntry> assets) => assets.Count == 0
        ? []
        :
        [
            Sized(new("original-assets", "original-assets.csv", "CSV", (writer, token) => WriteAssets(writer, assets, token))),
            Sized(new("resource-summary", "resource-summary.csv", "CSV", (writer, token) => WriteResources(writer, assets, token)))
        ];

    // The reports list shows each report's size; writing it once to a counter keeps nothing in memory or on disk.
    private static ReportEntry Sized(ReportEntry entry)
    {
        using var counter = new ByteCounter();
        ReportContent.WriteUtf8(entry, counter);
        return entry with { SizeBytes = counter.Length };
    }

    private static void WriteAssets(TextWriter writer, IReadOnlyList<AssetCatalogEntry> assets, CancellationToken token)
    {
        WriteRow(writer, "Path", "Kind", "Bytes", "Resource type", "Resource name", "Language");
        foreach (var asset in assets)
        {
            token.ThrowIfCancellationRequested();
            var resource = asset.Resource;
            WriteRow(writer, asset.RelativePath, asset.Kind, asset.SizeBytes.ToString(CultureInfo.InvariantCulture),
                resource?.Type.ToString() ?? "", resource?.Name.ToString() ?? "", Language(resource?.LanguageId));
        }
    }

    private static void WriteResources(TextWriter writer, IReadOnlyList<AssetCatalogEntry> assets, CancellationToken token)
    {
        var totals = new Dictionary<(string Path, string Type, ushort? Language), (int Count, long Bytes)>();
        foreach (var asset in assets)
        {
            token.ThrowIfCancellationRequested();
            if (asset.Resource is not { } resource) continue;
            var key = (asset.RelativePath, resource.Type.ToString(), resource.LanguageId);
            var previous = totals.GetValueOrDefault(key);
            totals[key] = (previous.Count + 1, checked(previous.Bytes + asset.SizeBytes));
        }

        WriteRow(writer, "Container", "Resource type", "Language", "Count", "Bytes");
        foreach (var (key, total) in totals.OrderBy(item => item.Key.Path, StringComparer.Ordinal)
                     .ThenBy(item => item.Key.Type, StringComparer.Ordinal).ThenBy(item => item.Key.Language))
        {
            token.ThrowIfCancellationRequested();
            WriteRow(writer, key.Path, key.Type, Language(key.Language), total.Count.ToString(CultureInfo.InvariantCulture),
                total.Bytes.ToString(CultureInfo.InvariantCulture));
        }
    }

    private static string Language(ushort? id) => id is { } value
        ? string.Create(CultureInfo.InvariantCulture, $"0x{value:X4}") : "";

    private sealed class ByteCounter : Stream
    {
        private long _length;

        public override bool CanRead => false;
        public override bool CanSeek => false;
        public override bool CanWrite => true;
        public override long Length => _length;

        public override long Position
        {
            get => _length;
            set => throw new NotSupportedException();
        }

        public override void Flush()
        {
        }

        public override int Read(byte[] buffer, int offset, int count) => throw new NotSupportedException();
        public override long Seek(long offset, SeekOrigin origin) => throw new NotSupportedException();
        public override void SetLength(long value) => throw new NotSupportedException();
        public override void Write(byte[] buffer, int offset, int count) => _length += count;
        public override void Write(ReadOnlySpan<byte> buffer) => _length += buffer.Length;
    }

    private static void WriteRow(TextWriter writer, params string[] fields)
    {
        for (var index = 0; index < fields.Length; index++)
        {
            if (index > 0) writer.Write(',');
            var field = fields[index];
            if (field.AsSpan().IndexOfAny(",\"\r\n") >= 0)
            {
                writer.Write('"');
                writer.Write(field.Replace("\"", "\"\"", StringComparison.Ordinal));
                writer.Write('"');
            }
            else writer.Write(field);
        }

        writer.Write("\r\n");
    }
}
