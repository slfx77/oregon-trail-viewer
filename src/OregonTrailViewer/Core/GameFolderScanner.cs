using System.Collections.Concurrent;
using System.Globalization;

namespace OregonTrailViewer.Core;

public static class GameFolderScanner
{
    private static readonly byte[] PeDosSignature = [(byte)'M', (byte)'Z'];

    private static readonly ConcurrentDictionary<string, bool>
        SiblingPaletteCache = new(StringComparer.OrdinalIgnoreCase);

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
        return node.Children.Any(HasConvertibleDescendant);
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
                Detail = DescribeBitmap(path)
            };
        }

        if (ext is ".mid" or ".midi")
        {
            return new ScanNode(NodeKind.LooseMid, info.Name, path)
            {
                SizeBytes = info.Length,
                Detail = DescribeMidi(path)
            };
        }

        if (ext is ".wav" or ".m" or ".s")
        {
            var detail = DescribeWave(path);
            if (string.IsNullOrEmpty(detail)) return null;

            return new ScanNode(NodeKind.LooseWav, info.Name, path)
            {
                SizeBytes = info.Length,
                Detail = detail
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
        var channelText = DescribeChannels(h.Channels);
        return $"{durationText}, {h.SampleRate} Hz, {channelText}";
    }

    private static string DescribeChannels(int channels) => channels switch
    {
        1 => "mono",
        2 => "stereo",
        _ => $"{channels}ch"
    };

    private static string DescribeMidi(string path)
    {
        var header = MidiHeader.TryRead(path);
        if (header is not { } h) return string.Empty;
        var trackWord = h.TrackCount == 1 ? "track" : "tracks";
        return $"format {h.Format}, {h.TrackCount} {trackWord}";
    }

    private static readonly (NodeKind Kind, string Label)[] ContainerSummaryLabels =
    [
        (NodeKind.PeBitmapDescriptor, "descriptors"),
        (NodeKind.PeRawBitmap, "raw bitmaps"),
        (NodeKind.PeCursor, "cursors"),
        (NodeKind.PeEmbeddedWav, "WAVs"),
        (NodeKind.PeStringTable, "string blocks")
    ];

    private static ScanNode? BuildPeContainerNode(string path, FileInfo info)
    {
        if (!OperatingSystem.IsWindows()) return null;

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
                                 !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.PaletteType)
                             || SiblingPeHasPalette(path);

            var container = new ScanNode(NodeKind.PeContainer, info.Name, path)
            {
                SizeBytes = info.Length
            };

            foreach (var entry in entries.OrderBy(e => e.Type.ToString()).ThenBy(e => e.Name.ToString()))
            {
                if (entry.Type.IsName || entry.Name.IsName) continue;
                var child = TryBuildChildNode(module, entry, path, hasPalette);
                if (child is not null) container.AddChild(child);
            }

            if (container.Children.Count == 0) return null;

            container.Detail = BuildContainerDetail(container);
            return container;
        }
    }

    private static ScanNode? TryBuildChildNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath,
        bool hasPalette)
    {
        return entry.Type.Id switch
        {
            PeResources.PositionedBitmapType when hasPalette =>
                BuildDescriptorNode(module, entry, containerPath),
            PeResources.RtString =>
                BuildStringTableNode(module, entry, containerPath),
            PeResources.RtRcData =>
                BuildRcDataNode(module, entry, containerPath, hasPalette),
            PeResources.RtGroupCursor =>
                BuildCursorNode(module, entry, containerPath),
            _ => null
        };
    }

    private static ScanNode? BuildDescriptorNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath)
    {
        if (!TryReadDescriptor(module, entry.Name.Id, out var descriptor)) return null;
        return new ScanNode(
            NodeKind.PeBitmapDescriptor,
            $"Bitmap descriptor 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            SizeBytes = descriptor.PixelBytes,
            Detail = $"{descriptor.Width}x{descriptor.Height}, 8bpp"
        };
    }

    private static ScanNode BuildStringTableNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath)
    {
        var firstId = (entry.Name.Id - 1) * 16;
        var size = PeResources.GetResourceSize(module, entry.Type.Id, entry.Name.Id);
        return new ScanNode(
            NodeKind.PeStringTable,
            $"String table block {entry.Name.Id}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            SizeBytes = size,
            Detail = $"strings {firstId}..{firstId + 15}"
        };
    }

    private static ScanNode? BuildRcDataNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath,
        bool hasPalette)
    {
        // WAV detection is palette-independent: an embedded WAV in the DLL
        // with no sibling palette still extracts cleanly.
        if (IsRiffWaveResource(module, entry))
        {
            return BuildEmbeddedWavNode(module, entry, containerPath);
        }

        if (!hasPalette) return null;
        if (!PeRawBitmapRegistry.TryGet(entry.Name.Id, out var definition)) return null;
        return BuildRawBitmapNode(module, entry, definition, containerPath);
    }

    private static string BuildContainerDetail(ScanNode container)
    {
        var countsByKind = container.Children
            .GroupBy(c => c.Kind)
            .ToDictionary(g => g.Key, g => g.Count());
        var parts = new List<string>();
        foreach (var (kind, label) in ContainerSummaryLabels)
        {
            if (countsByKind.TryGetValue(kind, out var n) && n > 0)
            {
                parts.Add($"{n} {label}");
            }
        }

        return string.Join(", ", parts);
    }

    private static ScanNode? BuildRawBitmapNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        PeRawBitmapDefinition definition,
        string containerPath)
    {
        var size = PeResources.GetResourceSize(module, entry.Type.Id, entry.Name.Id);
        if (size == 0) return null;

        int width;
        var height = definition.Height;
        if (definition.FixedWidth is int fixedWidth)
        {
            width = fixedWidth;
        }
        else
        {
            // Filmstrip: recover the strip width from the payload size.
            // Reject payloads that don't divide cleanly — likely not the
            // format we expect.
            if (size % (uint)height != 0) return null;
            width = (int)(size / (uint)height);
        }

        var prefix = definition.DisplayPrefix ?? definition.Category;
        return new ScanNode(
            NodeKind.PeRawBitmap,
            $"{prefix} 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            SizeBytes = size,
            BitmapWidth = width,
            BitmapHeight = height,
            Detail = $"{width}x{height}, 8bpp"
        };
    }

    private static bool IsRiffWaveResource(PeResources.PeModule module, PeResources.ResourceEntry entry)
    {
        var header = PeResources.LoadResourcePreview(module, entry.Type.Id, entry.Name.Id, 12);
        if (header.Length < 12) return false;
        return header[0] == (byte)'R' && header[1] == (byte)'I' && header[2] == (byte)'F' && header[3] == (byte)'F'
            && header[8] == (byte)'W' && header[9] == (byte)'A' && header[10] == (byte)'V' && header[11] == (byte)'E';
    }

    private static ScanNode? BuildEmbeddedWavNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath)
    {
        var size = PeResources.GetResourceSize(module, entry.Type.Id, entry.Name.Id);
        if (size == 0) return null;

        return new ScanNode(
            NodeKind.PeEmbeddedWav,
            $"Embedded WAV 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            SizeBytes = size,
            Detail = "RIFF/WAVE"
        };
    }

    private static ScanNode? BuildCursorNode(
        PeResources.PeModule module,
        PeResources.ResourceEntry entry,
        string containerPath)
    {
        // Peek at the GROUP_CURSOR entry to surface the cursor dimensions
        // in the tree without fully decoding it at scan time.
        try
        {
            var group = PeResources.LoadResource(module, entry.Type.Id, entry.Name.Id);
            if (group.Length < 6 + 14) return null;
            var count = (ushort)(group[4] | (group[5] << 8));
            if (count == 0) return null;

            var firstEntry = group.AsSpan(6, 14);
            int width = firstEntry[0] == 0 ? 256 : firstEntry[0];
            int heightStacked = firstEntry[1] == 0 ? 256 : firstEntry[1];
            var cursorId = (ushort)(firstEntry[12] | (firstEntry[13] << 8));
            var pixelSize = PeResources.GetResourceSize(module, PeResources.RtCursor, cursorId);
            if (pixelSize == 0) return null;

            // The stacked height in the directory entry is XOR + AND (so the
            // displayed height is half). Round toward the visible image.
            var visibleHeight = heightStacked / 2;
            var suffix = count > 1 ? $" (+{count - 1} more)" : string.Empty;

            return new ScanNode(
                NodeKind.PeCursor,
                $"Cursor 0x{entry.Name.Id:X4}{suffix}",
                containerPath)
            {
                ResourceTypeId = entry.Type.Id,
                ResourceNameId = entry.Name.Id,
                SizeBytes = pixelSize,
                BitmapWidth = width,
                BitmapHeight = visibleHeight,
                Detail = $"{width}x{visibleHeight} cursor"
            };
        }
        catch
        {
            return null;
        }
    }

    private static bool TryReadDescriptor(
        PeResources.PeModule module, ushort descriptorId, out DescriptorInfo info)
    {
        info = default;
        try
        {
            var bytes = PeResources.LoadResource(module, PeResources.PositionedBitmapType, descriptorId);
            if (bytes.Length < 10) return false;
            var width = (short)(bytes[4] | (bytes[5] << 8));
            var height = (short)(bytes[6] | (bytes[7] << 8));
            var bitmapId = (short)(bytes[8] | (bytes[9] << 8));
            if (width <= 0 || height <= 0 || bitmapId <= 0) return false;

            // Verify the referenced RT_RCDATA payload actually exists in this
            // container. Some PE entries point at bitmap ids that were removed
            // or belong to a sibling module; those cannot be converted here.
            var pixelBytes = PeResources.GetResourceSize(module, PeResources.RtRcData, (ushort)bitmapId);
            if (pixelBytes == 0) return false;

            info = new DescriptorInfo(width, height, pixelBytes);
            return true;
        }
        catch
        {
            return false;
        }
    }

    private static bool SiblingPeHasPalette(string containerPath)
    {
        if (!OperatingSystem.IsWindows()) return false;
        var dir = Path.GetDirectoryName(containerPath);
        if (string.IsNullOrEmpty(dir)) return false;
        return SiblingPaletteCache.GetOrAdd(dir, d =>
        {
            foreach (var sibling in Directory.EnumerateFiles(d))
            {
                if (string.Equals(sibling, containerPath, StringComparison.OrdinalIgnoreCase)) continue;
                var ext = Path.GetExtension(sibling);
                if (!string.Equals(ext, ".exe", StringComparison.OrdinalIgnoreCase)
                    && !string.Equals(ext, ".dll", StringComparison.OrdinalIgnoreCase))
                {
                    continue;
                }

                if (!LooksLikePe(sibling)) continue;
                try
                {
                    using var sibMod = PeResources.Load(sibling);
                    var sibEntries = PeResources.EnumerateResources(sibMod);
                    foreach (var e in sibEntries)
                    {
                        if (!e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.PaletteType)
                        {
                            return true;
                        }
                    }
                }
                catch
                {
                    // Try the next sibling
                }
            }

            return false;
        });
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

    private readonly record struct DescriptorInfo(int Width, int Height, uint PixelBytes);
}

public sealed record ScanResult(string RootPath, ScanNode Root);