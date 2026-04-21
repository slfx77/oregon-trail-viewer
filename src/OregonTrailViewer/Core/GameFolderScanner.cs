using System.Globalization;

namespace OregonTrailViewer.Core;

public static class GameFolderScanner
{
    private static readonly byte[] PeDosSignature = [(byte)'M', (byte)'Z'];

    public static ScanResult Scan(string rootPath)
    {
        ArgumentException.ThrowIfNullOrEmpty(rootPath);
        if (!Directory.Exists(rootPath))
        {
            throw new DirectoryNotFoundException($"Game folder does not exist: {rootPath}");
        }

        var root = BuildFolderNode(rootPath, rootPath);
        return new ScanResult(rootPath, root);
    }

    private static ScanNode BuildFolderNode(string path, string displayRoot)
    {
        var name = Path.GetFileName(path.TrimEnd(Path.DirectorySeparatorChar, Path.AltDirectorySeparatorChar));
        if (string.IsNullOrEmpty(name)) name = path;

        var node = new ScanNode(NodeKind.Folder, name, path);

        foreach (var dir in Directory.EnumerateDirectories(path).OrderBy(p => p, StringComparer.OrdinalIgnoreCase))
        {
            var childFolder = BuildFolderNode(dir, displayRoot);
            if (HasConvertibleDescendant(childFolder))
            {
                node.AddChild(childFolder);
            }
        }

        foreach (var file in Directory.EnumerateFiles(path).OrderBy(p => p, StringComparer.OrdinalIgnoreCase))
        {
            var child = ClassifyFile(file);
            if (child is not null)
            {
                node.AddChild(child);
            }
        }

        return node;
    }

    private static bool HasConvertibleDescendant(ScanNode node)
    {
        if (node.IsConvertible || node.Kind == NodeKind.LooseWav) return true;
        foreach (var child in node.Children)
        {
            if (HasConvertibleDescendant(child)) return true;
        }
        return false;
    }

    private static ScanNode? ClassifyFile(string path)
    {
        var info = new FileInfo(path);
        var ext = Path.GetExtension(path).ToLowerInvariant();

        if (ext is ".bmp")
        {
            return new ScanNode(NodeKind.LooseBmp, info.Name, path)
            {
                SizeBytes = info.Length,
                Detail = DescribeBitmap(path),
            };
        }

        if (ext is ".mid" or ".midi")
        {
            return new ScanNode(NodeKind.LooseMid, info.Name, path)
            {
                SizeBytes = info.Length,
                Detail = DescribeMidi(path),
            };
        }

        if (ext is ".wav" or ".m" or ".s")
        {
            var detail = DescribeWave(path);
            if (string.IsNullOrEmpty(detail)) return null;

            return new ScanNode(NodeKind.LooseWav, info.Name, path)
            {
                SizeBytes = info.Length,
                Detail = detail,
            };
        }

        if (ext is ".exe" or ".dll")
        {
            if (!LooksLikePe(path)) return null;
            return BuildPeContainerNode(path, info);
        }

        return null;
    }

    private static string DescribeBitmap(string path)
    {
        var header = BitmapHeader.TryRead(path);
        return header is { } h ? $"{h.Width}x{h.Height}, {h.BitsPerPixel}bpp" : string.Empty;
    }

    private static string DescribeWave(string path)
    {
        var header = WaveHeader.TryRead(path);
        if (header is not { } h) return string.Empty;
        var duration = TimeSpan.FromMilliseconds(h.DurationMs);
        var durationText = duration.TotalHours >= 1
            ? duration.ToString(@"h\:mm\:ss", CultureInfo.InvariantCulture)
            : duration.ToString(@"m\:ss", CultureInfo.InvariantCulture);
        var channelText = h.Channels == 1 ? "mono" : h.Channels == 2 ? "stereo" : $"{h.Channels}ch";
        return $"{durationText}, {h.SampleRate} Hz, {channelText}";
    }

    private static string DescribeMidi(string path)
    {
        var header = MidiHeader.TryRead(path);
        if (header is not { } h) return string.Empty;
        var trackWord = h.TrackCount == 1 ? "track" : "tracks";
        return $"format {h.Format}, {h.TrackCount} {trackWord}";
    }

    private static ScanNode? BuildPeContainerNode(string path, FileInfo info)
    {
        if (!OperatingSystem.IsWindows())
        {
            return null;
        }

        PeResources.PeModule? module;
        try
        {
            module = PeResources.Load(path);
        }
        catch
        {
            return null;
        }

        using (module)
        {
            IReadOnlyList<PeResources.ResourceEntry> entries;
            try
            {
                entries = PeResources.EnumerateResources(module);
            }
            catch
            {
                return null;
            }

            var hasPalette = entries.Any(e =>
                !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.PaletteType);

            var container = new ScanNode(NodeKind.PeContainer, info.Name, path)
            {
                SizeBytes = info.Length,
            };

            var descriptorCount = 0;
            var stringTableCount = 0;

            foreach (var entry in entries.OrderBy(e => e.Type.ToString()).ThenBy(e => e.Name.ToString()))
            {
                if (entry.Type.IsName || entry.Name.IsName) continue;

                if (entry.Type.Id == PeResources.PositionedBitmapType)
                {
                    if (!hasPalette) continue;
                    descriptorCount++;
                    var detail = DescribePeDescriptor(module, entry.Name.Id);
                    var child = new ScanNode(
                        NodeKind.PeBitmapDescriptor,
                        $"Bitmap descriptor 0x{entry.Name.Id:X4}",
                        path)
                    {
                        ResourceTypeId = entry.Type.Id,
                        ResourceNameId = entry.Name.Id,
                        Detail = detail,
                    };
                    container.AddChild(child);
                }
                else if (entry.Type.Id == PeResources.RtString)
                {
                    stringTableCount++;
                    var firstId = (entry.Name.Id - 1) * 16;
                    var child = new ScanNode(
                        NodeKind.PeStringTable,
                        $"String table block {entry.Name.Id}",
                        path)
                    {
                        ResourceTypeId = entry.Type.Id,
                        ResourceNameId = entry.Name.Id,
                        Detail = $"strings {firstId}..{firstId + 15}",
                    };
                    container.AddChild(child);
                }
            }

            if (container.Children.Count == 0) return null;

            var parts = new List<string>();
            if (descriptorCount > 0) parts.Add($"{descriptorCount} descriptors");
            if (stringTableCount > 0) parts.Add($"{stringTableCount} string blocks");
            container.Detail = string.Join(", ", parts);
            return container;
        }
    }

    private static string DescribePeDescriptor(PeResources.PeModule module, ushort descriptorId)
    {
        try
        {
            var bytes = PeResources.LoadResource(module, PeResources.PositionedBitmapType, descriptorId);
            if (bytes.Length < 10) return string.Empty;
            var width = (short)(bytes[4] | (bytes[5] << 8));
            var height = (short)(bytes[6] | (bytes[7] << 8));
            if (width <= 0 || height <= 0) return string.Empty;
            return $"{width}x{height}, 8bpp";
        }
        catch
        {
            return string.Empty;
        }
    }

    private static bool LooksLikePe(string path)
    {
        try
        {
            using var stream = File.OpenRead(path);
            Span<byte> header = stackalloc byte[2];
            if (stream.Read(header) != 2) return false;
            return header[0] == PeDosSignature[0] && header[1] == PeDosSignature[1];
        }
        catch
        {
            return false;
        }
    }
}

public sealed record ScanResult(string RootPath, ScanNode Root);
