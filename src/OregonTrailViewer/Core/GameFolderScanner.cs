using System.Collections.Concurrent;
using System.Globalization;

namespace OregonTrailViewer.Core;

/// <summary>Builds the supported conversion tree from loose metadata and captured resource modules.</summary>
public static class GameFolderScanner
{
    private static readonly ConcurrentDictionary<string, bool>
        SiblingPaletteCache = new(StringComparer.OrdinalIgnoreCase);

    /// <summary>Scans the original source with the standalone path-based policy.</summary>
    /// <param name="rootPath">The original file or directory.</param>
    /// <returns>The naming root and supported conversion tree.</returns>
    public static ScanResult Scan(string rootPath) => Scan(rootPath, default);

    /// <summary>Scans a file or directory with cancellation through resource metadata and payload capture.</summary>
    /// <param name="rootPath">The original file or directory.</param>
    /// <param name="cancellationToken">Cancels discovery and resource preparation.</param>
    /// <returns>The naming root and supported conversion tree.</returns>
    public static ScanResult Scan(string rootPath, CancellationToken cancellationToken) => Scan(rootPath, null, cancellationToken);

    /// <summary>Scans while excluding an output directory from recursive discovery.</summary>
    /// <param name="rootPath">The original file or directory.</param>
    /// <param name="excludedDirectory">The optional output subtree omitted from discovery.</param>
    /// <param name="cancellationToken">Cancels discovery and resource preparation.</param>
    /// <returns>The naming root and supported conversion tree.</returns>
    public static ScanResult Scan(string rootPath, string? excludedDirectory, CancellationToken cancellationToken) =>
        Scan(rootPath, excludedDirectory, null, cancellationToken);

    /// <summary>Scans using one source-owned resource capture for metadata and later embedded reads.</summary>
    /// <param name="rootPath">The original selected file or directory.</param>
    /// <param name="excludedDirectory">The output directory excluded from recursive discovery.</param>
    /// <param name="inputs">The session capture owner, or null for the existing path-based scan.</param>
    /// <param name="cancellationToken">Cancels discovery, metadata, and first resource capture.</param>
    /// <returns>The original conversion tree whose resource nodes borrow the supplied capture owner.</returns>
    internal static ScanResult Scan(string rootPath, string? excludedDirectory, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(rootPath);
        cancellationToken.ThrowIfCancellationRequested();
        rootPath = Path.GetFullPath(rootPath);
        if (File.Exists(rootPath))
        {
            var single = ClassifyFile(rootPath, inputs, cancellationToken) ?? new ScanNode(NodeKind.Unsupported, Path.GetFileName(rootPath), rootPath);
            cancellationToken.ThrowIfCancellationRequested();
            return new ScanResult(Path.GetDirectoryName(rootPath)!, single);
        }
        if (!Directory.Exists(rootPath))
        {
            throw new DirectoryNotFoundException($"Game folder does not exist: {rootPath}");
        }

        if (inputs is null)
        {
            SiblingPaletteCache.Clear();
        }
        var root = BuildFolderNode(rootPath, excludedDirectory is null ? null : Path.GetFullPath(excludedDirectory), inputs, cancellationToken);
        return new ScanResult(rootPath, root);
    }

    /// <summary>Builds a conversion subtree without transferring ownership of retained module captures.</summary>
    /// <param name="path">The original directory path.</param>
    /// <param name="excludedDirectory">The excluded output directory.</param>
    /// <param name="inputs">The optional source-session resource owner.</param>
    /// <param name="cancellationToken">Cancels recursive discovery and resource preparation.</param>
    /// <returns>The original folder node and supported descendants.</returns>
    private static ScanNode BuildFolderNode(string path, string? excludedDirectory, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        var name = Path.GetFileName(path.TrimEnd(Path.DirectorySeparatorChar, Path.AltDirectorySeparatorChar));
        if (string.IsNullOrEmpty(name)) name = path;

        var node = new ScanNode(NodeKind.Folder, name, path);

        foreach (var dir in Directory.EnumerateDirectories(path).OrderBy(p => p, StringComparer.OrdinalIgnoreCase))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if ((File.GetAttributes(dir) & FileAttributes.ReparsePoint) != 0) continue;
            if (string.Equals(Path.GetFullPath(dir), excludedDirectory, OperatingSystem.IsWindows() ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal)) continue;
            var childFolder = BuildFolderNode(dir, excludedDirectory, inputs, cancellationToken);
            if (HasConvertibleDescendant(childFolder))
            {
                node.AddChild(childFolder);
            }
        }

        foreach (var file in Directory.EnumerateFiles(path).OrderBy(p => p, StringComparer.OrdinalIgnoreCase))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if ((File.GetAttributes(file) & FileAttributes.ReparsePoint) != 0) continue;
            var child = ClassifyFile(file, inputs, cancellationToken);
            cancellationToken.ThrowIfCancellationRequested();
            if (child is not null)
            {
                node.AddChild(child);
            }
        }

        cancellationToken.ThrowIfCancellationRequested();
        return node;
    }

    /// <summary>Tests this node and then descendants, stopping at the first supported conversion.</summary>
    /// <param name="node">A scanner-built, acyclic subtree.</param>
    /// <returns>Whether the subtree should remain in the conversion tree.</returns>
    private static bool HasConvertibleDescendant(ScanNode node)
    {
        if (node.IsConvertible || node.Kind == NodeKind.LooseWav) return true;
        return node.Children.Any(HasConvertibleDescendant);
    }

    /// <summary>Classifies one original file and passes scan cancellation into resource capture.</summary>
    /// <param name="path">The original file path.</param>
    /// <param name="inputs">The optional source-owned resource capture cache.</param>
    /// <param name="cancellationToken">The current scan lifetime.</param>
    /// <returns>The existing convertible node or null for an unsupported file.</returns>
    private static ScanNode? ClassifyFile(string path, OregonResourceInputs? inputs, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var info = new FileInfo(path);
        var ext = Path.GetExtension(path).ToLowerInvariant();

        if (ext is ".bmp")
        {
            return BuildLooseNode(NodeKind.LooseBmp, info, inputs, cancellationToken);
        }

        if (ext is ".mid" or ".midi")
        {
            return BuildLooseNode(NodeKind.LooseMid, info, inputs, cancellationToken);
        }

        if (ext is ".wav" or ".m" or ".s")
        {
            return BuildLooseNode(NodeKind.LooseWav, info, inputs, cancellationToken);
        }

        if (ext is ".exe" or ".dll")
        {
            var format = inputs is not null && inputs.TryGetFormat(path, out var capturedFormat)
                ? capturedFormat : ResourceContainer.DetectFormat(path, cancellationToken);
            if (format is null) return null;
            return BuildResourceContainerNode(path, info, format.Value, inputs, cancellationToken);
        }

        return null;
    }

    /// <summary>Classifies loose metadata using the same retained file that later consumers read.</summary>
    /// <param name="kind">The existing extension-based candidate kind.</param>
    /// <param name="info">The original path and name; attached sources obtain size from their retained handle.</param>
    /// <param name="inputs">The source owner, or null for existing standalone path behavior.</param>
    /// <param name="cancellationToken">Cancels file admission and bounded metadata reads.</param>
    /// <returns>The original loose node, or null for an unrecognized WAVE header.</returns>
    private static ScanNode? BuildLooseNode(NodeKind kind, FileInfo info, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        using var original = inputs?.OpenLooseRead(info.FullName, cancellationToken);
        var detail = kind switch
        {
            NodeKind.LooseBmp => DescribeBitmap(info.FullName, original, cancellationToken),
            NodeKind.LooseMid => DescribeMidi(info.FullName, original, cancellationToken),
            _ => DescribeWave(info.FullName, original, cancellationToken)
        };
        if (kind == NodeKind.LooseWav && string.IsNullOrEmpty(detail)) return null;
        return new ScanNode(kind, info.Name, info.FullName)
        {
            SizeBytes = original?.Length ?? info.Length,
            Detail = detail,
            ResourceInputs = inputs
        };
    }

    /// <summary>Formats the existing bitmap dimensions and bit depth.</summary>
    /// <param name="path">The original diagnostic path, opened only by standalone callers.</param>
    /// <param name="original">The retained input cursor, when attached.</param>
    /// <param name="cancellationToken">Cancels borrowed metadata reads.</param>
    /// <returns>The existing metadata label or an empty label for unrecognized input.</returns>
    private static string DescribeBitmap(string path, Stream? original, CancellationToken cancellationToken)
    {
        var header = original is null ? BitmapHeader.TryRead(path) : BitmapHeader.TryRead(original, cancellationToken);
        return header is { } h ? $"{h.Width}x{h.Height}, {h.BitsPerPixel}bpp" : string.Empty;
    }

    /// <summary>Formats the existing WAVE duration, rate and channel label.</summary>
    /// <param name="path">The original path for standalone callers.</param>
    /// <param name="original">The retained input cursor, when attached.</param>
    /// <param name="cancellationToken">Cancels borrowed metadata reads.</param>
    /// <returns>The existing metadata label or an empty label for unrecognized input.</returns>
    private static string DescribeWave(string path, Stream? original, CancellationToken cancellationToken)
    {
        var header = original is null ? WaveHeader.TryRead(path) : WaveHeader.TryRead(original, cancellationToken);
        if (header is not { } h) return string.Empty;
        var duration = TimeSpan.FromMilliseconds(h.DurationMs);
        var durationText = duration.TotalHours >= 1
            ? duration.ToString(@"h\:mm\:ss", CultureInfo.InvariantCulture)
            : duration.ToString(@"m\:ss", CultureInfo.InvariantCulture);
        var channelText = DescribeChannels(h.Channels);
        return $"{durationText}, {h.SampleRate} Hz, {channelText}";
    }

    /// <summary>Formats the established invariant channel-count label.</summary>
    /// <param name="channels">The original channel count.</param>
    /// <returns>The mono, stereo or numeric label.</returns>
    private static string DescribeChannels(int channels) => channels switch
    {
        1 => "mono",
        2 => "stereo",
        _ => $"{channels}ch"
    };

    /// <summary>Formats the existing MIDI format and track count.</summary>
    /// <param name="path">The original path for standalone callers.</param>
    /// <param name="original">The retained input cursor, when attached.</param>
    /// <param name="cancellationToken">Cancels borrowed metadata reads.</param>
    /// <returns>The existing metadata label or an empty label for unrecognized input.</returns>
    private static string DescribeMidi(string path, Stream? original, CancellationToken cancellationToken)
    {
        var header = original is null ? MidiHeader.TryRead(path) : MidiHeader.TryRead(original, cancellationToken);
        if (header is not { } h) return string.Empty;
        var trackWord = h.TrackCount == 1 ? "track" : "tracks";
        return $"format {h.Format}, {h.TrackCount} {trackWord}";
    }

    private static readonly (NodeKind Kind, string Label)[] ContainerSummaryLabels =
    [
        (NodeKind.BitmapDescriptor, "descriptors"),
        (NodeKind.RawBitmap, "raw bitmaps"),
        (NodeKind.StandardBitmap, "DIBs"),
        (NodeKind.Cursor, "cursors"),
        (NodeKind.Icon, "icons"),
        (NodeKind.EmbeddedWav, "WAVs"),
        (NodeKind.StringTable, "string blocks"),
        (NodeKind.RcDataText, "text payloads")
    ];

    /// <summary>Builds the original resource tree while retaining cancellation through capture and bounded scan probes.</summary>
    /// <param name="path">The original module path.</param>
    /// <param name="info">The original module's file metadata.</param>
    /// <param name="format">The detected PE or NE format.</param>
    /// <param name="inputs">The optional source-owned resource capture cache.</param>
    /// <param name="cancellationToken">The scan lifetime, never converted into an unsupported-module result.</param>
    /// <returns>The original resource node or null when no supported children are found.</returns>
    private static ScanNode? BuildResourceContainerNode(string path, FileInfo info, ContainerFormat format,
        OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        IResourceContainer? module;
        try
        {
            module = inputs is null ? ResourceContainer.Load(path, null, cancellationToken)
                : inputs.Load(path, null, cancellationToken);
        }
        catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error)
            && (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested))
        {
            return null;
        }

        return ResourceContainer.ReadOwned<ScanNode?>(module, captured =>
        {
            IReadOnlyList<ResourceEntry> entries;
            try
            {
                cancellationToken.ThrowIfCancellationRequested();
                entries = captured.EnumerateResources();
                cancellationToken.ThrowIfCancellationRequested();
            }
            catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error)
                && (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested))
            {
                return null;
            }

            var hasPalette = entries.Any(e =>
                !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.PaletteType);
            if (inputs is not null || !hasPalette)
            {
                hasPalette |= SiblingContainerHasPalette(path, inputs, cancellationToken);
            }

            var container = new ScanNode(NodeKind.Container, info.Name, path)
            {
                SizeBytes = inputs is null ? info.Length : inputs.GetLength(path),
                ResourceInputs = inputs
            };

            var languages = new Dictionary<ushort, IResourceContainer>();
            foreach (var entry in entries.OrderBy(e => e.Type.ToString(), StringComparer.Ordinal).ThenBy(e => e.Name.ToString(), StringComparer.Ordinal).ThenBy(e => e.LanguageId))
            {
                cancellationToken.ThrowIfCancellationRequested();
                if (entry.Type.IsName || (entry.Name.IsName && entry.Type.Id != PeResources.RtRcData)) continue;
                var scoped = captured;
                if (entry.LanguageId is { } language && !languages.TryGetValue(language, out scoped))
                {
                    scoped = new LanguageResourceContainer(captured, language);
                    languages.Add(language, scoped);
                }
                var child = TryBuildChildNode(scoped, entry, path, hasPalette, format);
                cancellationToken.ThrowIfCancellationRequested();
                if (child is not null)
                {
                    child.ResourceLanguageId = entry.LanguageId;
                    child.ResourceInputs = inputs;
                    container.AddChild(child);
                }
            }

            cancellationToken.ThrowIfCancellationRequested();
            if (container.Children.Count == 0) return null;

            container.Detail = BuildContainerDetail(container, format);
            return container;
        });
    }

    /// <summary>Dispatches one numeric resource type to its existing metadata classifier.</summary>
    /// <param name="module">The borrowed module or language facade.</param>
    /// <param name="entry">The original resource occurrence.</param>
    /// <param name="containerPath">The original module's diagnostic path.</param>
    /// <param name="hasPalette">Whether the existing palette policy admits paletted resource kinds.</param>
    /// <param name="format">The module format used for string-table layout.</param>
    /// <returns>A supported child, or null for an unsupported resource.</returns>
    private static ScanNode? TryBuildChildNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath,
        bool hasPalette,
        ContainerFormat format)
    {
        return entry.Type.Id switch
        {
            PeResources.PositionedBitmapType when hasPalette =>
                BuildDescriptorNode(module, entry, containerPath),
            PeResources.RtString =>
                BuildStringTableNode(module, entry, containerPath, format),
            PeResources.RtRcData =>
                BuildRcDataNode(module, entry, containerPath, hasPalette),
            PeResources.RtBitmap =>
                BuildStandardBitmapNode(module, entry, containerPath),
            PeResources.RtGroupCursor =>
                BuildCursorNode(module, entry, containerPath),
            PeResources.RtGroupIcon =>
                BuildIconNode(module, entry, containerPath),
            _ => null
        };
    }

    /// <summary>Reads a DIB header prefix and records the existing bitmap metadata.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original bitmap occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>A bitmap node, or null when the prefix or dimensions fail admission.</returns>
    private static ScanNode? BuildStandardBitmapNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        // Peek the BITMAPINFOHEADER to surface dimensions in the tree.
        var header = module.LoadResourcePreview(entry, 40);
        if (header.Length < 40) return null;
        var width = System.Buffers.Binary.BinaryPrimitives.ReadInt32LittleEndian(header.AsSpan(4));
        var height = System.Buffers.Binary.BinaryPrimitives.ReadInt32LittleEndian(header.AsSpan(8));
        var bitCount = System.Buffers.Binary.BinaryPrimitives.ReadUInt16LittleEndian(header.AsSpan(14));
        if (width <= 0 || height is 0 or int.MinValue)
        {
            return null;
        }

        var size = module.GetResourceSize(entry);
        return new ScanNode(
            NodeKind.StandardBitmap,
            $"Standard bitmap 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = size,
            BitmapWidth = width,
            BitmapHeight = Math.Abs(height),
            Detail = $"{width}x{Math.Abs(height)}, {bitCount}bpp"
        };
    }

    /// <summary>Inspects the first icon-group entry and its referenced resource size.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original group occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The first icon's metadata, or null under the existing failure fallback.</returns>
    private static ScanNode? BuildIconNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        // Peek the GROUP_ICON directory entry (same 14-byte layout as
        // CURSORDIR) to surface dimensions in the tree.
        try
        {
            var group = module.LoadResourceBytesById(entry);
            if (group.Length < 6 + 14) return null;
            var count = (ushort)(group[4] | (group[5] << 8));
            if (count == 0) return null;

            var firstEntry = group.AsSpan(6, 14);
            int width = firstEntry[0] == 0 ? 256 : firstEntry[0];
            int height = firstEntry[1] == 0 ? 256 : firstEntry[1];
            var iconId = (ushort)(firstEntry[12] | (firstEntry[13] << 8));
            var pixelSize = module.GetResourceSize(PeResources.RtIcon, iconId);
            if (pixelSize == 0) return null;
            var suffix = count > 1 ? $" (+{count - 1} more)" : string.Empty;

            return new ScanNode(
                NodeKind.Icon,
                $"Icon 0x{entry.Name.Id:X4}{suffix}",
                containerPath)
            {
                ResourceTypeId = entry.Type.Id,
                ResourceNameId = entry.Name.Id,
                ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
                SizeBytes = pixelSize,
                BitmapWidth = width,
                BitmapHeight = height,
                Detail = $"{width}x{height} icon"
            };
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Builds positioned-bitmap metadata when its descriptor and pixel reference are present.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The numeric descriptor occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The descriptor node, or null when the descriptor is not admitted.</returns>
    private static ScanNode? BuildDescriptorNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        if (!TryReadDescriptor(module, entry.Name.Id, out var descriptor)) return null;
        return new ScanNode(
            NodeKind.BitmapDescriptor,
            $"Bitmap descriptor 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = descriptor.PixelBytes,
            Detail = $"{descriptor.Width}x{descriptor.Height}, 8bpp"
        };
    }

    /// <summary>Records a string block's extent and format without decoding its strings.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original string-block occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <param name="format">Selects the existing PE or NE string layout.</param>
    /// <returns>The string-block node.</returns>
    private static ScanNode BuildStringTableNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath,
        ContainerFormat format)
    {
        var firstId = (entry.Name.Id - 1) * 16;
        var size = module.GetResourceSize(entry);
        var layout = format == ContainerFormat.Ne
            ? StringTableLayout.NePascalAscii
            : StringTableLayout.Utf16Block16;
        return new ScanNode(
            NodeKind.StringTable,
            $"String table block {entry.Name.Id}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = size,
            StringTableLayout = layout,
            Detail = $"strings {firstId}..{firstId + 15}"
        };
    }

    /// <summary>Classifies raw resource data as WAVE, a registered bitmap, or bounded text.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original raw-data occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <param name="hasPalette">Whether registered paletted bitmaps are eligible.</param>
    /// <returns>The first admitted resource kind, or null.</returns>
    private static ScanNode? BuildRcDataNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath,
        bool hasPalette)
    {
        // WAV detection is palette-independent: an embedded WAV in the DLL
        // with no sibling palette still extracts cleanly.
        if (IsRiffWaveResource(module, entry))
        {
            return BuildEmbeddedWavNode(module, entry, containerPath);
        }

        var registry = module.Format == ContainerFormat.Ne
            ? NeRawBitmapRegistry.Instance
            : PeRawBitmapRegistry.Instance;
        if (hasPalette)
        {
            if (entry.Name.IsName)
            {
                if (registry.TryGet(entry.Name.Name ?? string.Empty, out var namedDefinition))
                {
                    return BuildRawBitmapNode(module, entry, namedDefinition, containerPath);
                }
            }
            else if (registry.TryGet(entry.Name.Id, out var definition))
            {
                return BuildRawBitmapNode(module, entry, definition, containerPath);
            }
        }

        // Some RT_RCDATA payloads are plain ASCII prose stored alongside
        // bitmaps (the trail-guidebook entries, developer credits, the
        // MECC studio address, the game's intro paragraphs). Detect those
        // structurally: small payload, mostly printable, plus the kind of
        // word/space/letter diversity that bitmap palette runs lack.
        if (IsLikelyTextResource(module, entry))
        {
            return BuildRcDataTextNode(module, entry, containerPath);
        }

        return null;
    }

    /// <summary>Counts immediate children and renders the fixed resource-kind summary.</summary>
    /// <param name="container">The newly built container node.</param>
    /// <param name="format">Whether to include the NE format label.</param>
    /// <returns>The existing invariant summary text.</returns>
    private static string BuildContainerDetail(ScanNode container, ContainerFormat format)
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

        var summary = string.Join(", ", parts);
        return format switch
        {
            ContainerFormat.Ne => parts.Count == 0 ? "NE" : $"NE: {summary}",
            _ => summary
        };
    }

    /// <summary>Combines an authored bitmap definition with the original payload extent.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The named or numeric raw-data occurrence.</param>
    /// <param name="definition">The trusted registry dimensions and labels.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The bitmap metadata, or null for an empty or indivisible payload.</returns>
    private static ScanNode? BuildRawBitmapNode(
        IResourceContainer module,
        ResourceEntry entry,
        RawBitmapDefinition definition,
        string containerPath)
    {
        // Named-entry size needs a full load because GetResourceSize only
        // takes a numeric id. There are very few named entries so the extra
        // copy is fine.
        uint size = entry.Name.IsName
            ? (uint)module.LoadResourceBytesById(entry).Length
            : module.GetResourceSize(entry);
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
            // format we expect. NE registry entries always carry an explicit
            // FixedWidth, so this branch only runs on the PE side where the
            // reported size is exact.
            if (size % (uint)height != 0) return null;
            width = (int)(size / (uint)height);
        }

        var prefix = definition.DisplayPrefix ?? definition.Category;
        var label = entry.Name.IsName
            ? $"{prefix} '{entry.Name.Name}'"
            : $"{prefix} 0x{entry.Name.Id:X4}";
        return new ScanNode(NodeKind.RawBitmap, label, containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = size,
            BitmapWidth = width,
            BitmapHeight = height,
            FileNameSlug = definition.FileNameSlug,
            Detail = $"{width}x{height}, 8bpp"
        };
    }

    /// <summary>Checks only the RIFF/WAVE signature in a twelve-byte resource preview.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original occurrence to probe.</param>
    /// <returns>Whether the complete signature is present; this does not validate WAVE chunks.</returns>
    internal static bool IsRiffWaveResource(IResourceContainer module, ResourceEntry entry)
    {
        var header = module.LoadResourcePreview(entry, 12);
        if (header.Length < 12) return false;
        return header[0] == (byte)'R' && header[1] == (byte)'I' && header[2] == (byte)'F' && header[3] == (byte)'F'
            && header[8] == (byte)'W' && header[9] == (byte)'A' && header[10] == (byte)'V' && header[11] == (byte)'E';
    }

    /// <summary>Applies the existing printable-byte and word-diversity heuristic to small resources.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original occurrence to probe.</param>
    /// <returns>Whether a resource of at most 4096 bytes passes its at-most-256-byte preview check.</returns>
    internal static bool IsLikelyTextResource(IResourceContainer module, ResourceEntry entry)
    {
        // Bitmap-shaped RT_RCDATA can pass a simple "high ASCII ratio" test
        // because Oregon Trail's palette has many indices in the printable
        // byte range, producing repetitive runs like "RRRRR" or "44444".
        // Real prose has spaces and a wide alphabet of distinct lowercase
        // letters; bitmap palette runs have neither. Cap at 4 KB since
        // bitmap RCDATA typically far exceeds that and we don't want to
        // pay the load cost on large bitmaps.
        var size = module.GetResourceSize(entry);
        if (size == 0 || size > 4096) return false;

        var preview = module.LoadResourcePreview(entry, 256);
        if (preview.Length < 16) return false;

        var spaces = 0;
        var distinctLower = new HashSet<byte>();
        var nonZero = 0;
        var textBytes = 0;
        foreach (var b in preview)
        {
            if (b == 0) continue;
            nonZero++;
            if (b == 0x20)
            {
                spaces++;
                textBytes++;
            }
            else if ((b >= 0x21 && b < 0x7F) || b == 0x09 || b == 0x0A || b == 0x0D)
            {
                textBytes++;
            }

            if (b >= (byte)'a' && b <= (byte)'z')
            {
                distinctLower.Add(b);
            }
        }

        if (nonZero == 0) return false;
        if ((double)textBytes / nonZero < 0.90) return false;
        // Short credit blurbs ("Programmed By:\n\nEthy Cannon\n...") only
        // contain 3-4 spaces, so the diversity-of-lowercase-letters check
        // does most of the discrimination — bitmap palette runs almost
        // never produce 10+ distinct lowercase byte values.
        return spaces >= 3 && distinctLower.Count >= 10;
    }

    /// <summary>Builds text-resource metadata without decoding or retaining the payload.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original raw-data occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The existing resource label and extent.</returns>
    private static ScanNode BuildRcDataTextNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        var size = module.GetResourceSize(entry);
        var (label, detail) = LabelTextResource(entry.Name.Id, size);
        return new ScanNode(
            NodeKind.RcDataText,
            $"{label} 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = size,
            Detail = detail
        };
    }

    /// <summary>Maps known text-resource identifier ranges to invariant display labels.</summary>
    /// <param name="nameId">The numeric resource identifier used by the existing classifier.</param>
    /// <param name="size">The byte count used by the generic fallback.</param>
    /// <returns>The display label and detail text.</returns>
    private static (string Label, string Detail) LabelTextResource(ushort nameId, uint size)
    {
        // Map the documented id ranges to recognizable labels; everything
        // else falls back to a generic "RCDATA text" label.
        if (nameId >= 0x5654 && nameId <= 0x569C)
        {
            return ("Trail guide entry", $"trail guide #{nameId - 0x5654}");
        }

        if (nameId >= 0x5DC0 && nameId <= 0x5DCD)
        {
            return ("Credits page", $"credits page #{nameId - 0x5DC0}");
        }

        if (nameId == 0x7533)
        {
            return ("MECC studio address", "studio address");
        }

        if (nameId >= 0x7D01 && nameId <= 0x7D03)
        {
            return ("Intro text", $"intro paragraph #{nameId - 0x7D01}");
        }

        return ("RCDATA text", $"text payload, {size} bytes");
    }

    /// <summary>Records a nonempty resource already admitted by the WAVE signature probe.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original WAVE occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The WAVE node, or null for an empty extent.</returns>
    private static ScanNode? BuildEmbeddedWavNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        var size = module.GetResourceSize(entry);
        if (size == 0) return null;

        return new ScanNode(
            NodeKind.EmbeddedWav,
            $"Embedded WAV 0x{entry.Name.Id:X4}",
            containerPath)
        {
            ResourceTypeId = entry.Type.Id,
            ResourceNameId = entry.Name.Id,
            ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
            SizeBytes = size,
            Detail = "RIFF/WAVE"
        };
    }

    /// <summary>Inspects the first cursor-group entry and its referenced resource size.</summary>
    /// <param name="module">The borrowed module.</param>
    /// <param name="entry">The original group occurrence.</param>
    /// <param name="containerPath">The original module path.</param>
    /// <returns>The existing cursor metadata, or null under the existing failure fallback.</returns>
    private static ScanNode? BuildCursorNode(
        IResourceContainer module,
        ResourceEntry entry,
        string containerPath)
    {
        // Peek at the GROUP_CURSOR entry to surface the cursor dimensions
        // in the tree without fully decoding it at scan time.
        try
        {
            var group = module.LoadResourceBytesById(entry);
            if (group.Length < 6 + 14) return null;
            var count = (ushort)(group[4] | (group[5] << 8));
            if (count == 0) return null;

            var firstEntry = group.AsSpan(6, 14);
            var storedWidth = System.Buffers.Binary.BinaryPrimitives.ReadUInt16LittleEndian(firstEntry);
            var storedHeight = System.Buffers.Binary.BinaryPrimitives.ReadUInt16LittleEndian(firstEntry[2..]);
            var width = storedWidth == 0 ? 256 : storedWidth;
            var cursorId = (ushort)(firstEntry[12] | (firstEntry[13] << 8));
            var pixelSize = module.GetResourceSize(PeResources.RtCursor, cursorId);
            if (pixelSize == 0) return null;

            // CURSORDIR uses WORD dimensions, unlike ICONRESDIR's bytes. The
            // original masked cursor's group height matches its stacked DIB height
            // (OREGON32 group 0x0960: 32x64 for a visible 32x32 cursor).
            // Zero is the metadata sentinel for 256 visible pixels; resource
            // writers preserve it instead of doubling it to a stacked height.
            var visibleHeight = storedHeight == 0 ? 256 : storedHeight / 2;
            var suffix = count > 1 ? $" (+{count - 1} more)" : string.Empty;

            return new ScanNode(
                NodeKind.Cursor,
                $"Cursor 0x{entry.Name.Id:X4}{suffix}",
                containerPath)
            {
                ResourceTypeId = entry.Type.Id,
                ResourceNameId = entry.Name.Id,
                ResourceNameString = entry.Name.IsName ? entry.Name.Name : null,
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

    /// <summary>Reads the positioned-bitmap dimensions and verifies its local pixel-resource reference.</summary>
    /// <param name="module">The borrowed module or language facade.</param>
    /// <param name="descriptorId">The numeric descriptor identifier.</param>
    /// <param name="info">The admitted dimensions and pixel extent, or default on failure.</param>
    /// <returns>Whether the descriptor is accepted under the existing failure fallback.</returns>
    private static bool TryReadDescriptor(
        IResourceContainer module, ushort descriptorId, out DescriptorInfo info)
    {
        info = default;
        try
        {
            var bytes = module.LoadResource(PeResources.PositionedBitmapType, descriptorId);
            if (bytes.Length < 10) return false;
            var width = (short)(bytes[4] | (bytes[5] << 8));
            var height = (short)(bytes[6] | (bytes[7] << 8));
            var bitmapId = (short)(bytes[8] | (bytes[9] << 8));
            if (width <= 0 || height <= 0 || bitmapId <= 0) return false;

            // Verify the referenced RT_RCDATA payload actually exists in this
            // container. Some PE entries point at bitmap ids that were removed
            // or belong to a sibling module; those cannot be converted here.
            var pixelBytes = module.GetResourceSize(PeResources.RtRcData, (ushort)bitmapId);
            if (pixelBytes == 0) return false;

            info = new DescriptorInfo(width, height, pixelBytes);
            return true;
        }
        catch
        {
            return false;
        }
    }

    /// <summary>Probes original siblings through the session cache or the existing path-based scan cache.</summary>
    /// <param name="containerPath">The module whose siblings may contain a palette.</param>
    /// <param name="inputs">The optional source-owned resource and sibling-order capture.</param>
    /// <param name="cancellationToken">The current scan lifetime.</param>
    /// <returns>Whether the existing sibling policy finds a palette resource.</returns>
    private static bool SiblingContainerHasPalette(string containerPath, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var dir = Path.GetDirectoryName(containerPath);
        if (string.IsNullOrEmpty(dir)) return false;
        if (inputs is not null)
        {
            var retained = false;
            foreach (var sibling in inputs.GetSiblingPaths(containerPath, cancellationToken))
            {
                // A declared palette can fail decoding; retain later candidates for the existing fallback order.
                retained |= IsSiblingWithPalette(sibling, containerPath, inputs, cancellationToken);
            }
            cancellationToken.ThrowIfCancellationRequested();
            return retained;
        }
        var found = SiblingPaletteCache.GetOrAdd(dir,
            d => Directory.EnumerateFiles(d).Any(s => IsSiblingWithPalette(s, containerPath, null, cancellationToken)));
        cancellationToken.ThrowIfCancellationRequested();
        return found;
    }

    /// <summary>Probes one supported sibling with cancellable resource capture and original failure fallback.</summary>
    /// <param name="sibling">The candidate sibling path.</param>
    /// <param name="containerPath">The original module excluded from sibling discovery.</param>
    /// <param name="inputs">The optional source-owned resource capture cache.</param>
    /// <param name="cancellationToken">The scan lifetime, propagated through capture.</param>
    /// <returns>Whether the sibling contains an original palette resource.</returns>
    private static bool IsSiblingWithPalette(string sibling, string containerPath, OregonResourceInputs? inputs,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var comparison = inputs is not null && !OperatingSystem.IsWindows()
            ? StringComparison.Ordinal : StringComparison.OrdinalIgnoreCase;
        if (string.Equals(sibling, containerPath, comparison)) return false;
        var ext = Path.GetExtension(sibling);
        if (!string.Equals(ext, ".exe", StringComparison.OrdinalIgnoreCase)
            && !string.Equals(ext, ".dll", StringComparison.OrdinalIgnoreCase))
        {
            return false;
        }

        if (!(inputs is not null && inputs.TryGetFormat(sibling, out _))
            && ResourceContainer.DetectFormat(sibling, cancellationToken) is null) return false;
        try
        {
            var sibMod = inputs is null ? ResourceContainer.Load(sibling, null, cancellationToken)
                : inputs.Load(sibling, null, cancellationToken);
            return ResourceContainer.ReadOwned(sibMod, captured =>
            {
                var found = captured.EnumerateResources().Any(e =>
                    !e.Type.IsName && !e.Name.IsName && e.Type.Id == PeResources.PaletteType);
                cancellationToken.ThrowIfCancellationRequested();
                return found;
            });
        }
        catch (Exception error) when (!ResourceContainer.HasPendingRetirement(error)
            && (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested))
        {
            return false;
        }
    }

    private readonly record struct DescriptorInfo(int Width, int Height, uint PixelBytes);
}

public sealed record ScanResult(string RootPath, ScanNode Root);
