// SPDX-License-Identifier: 0BSD
using System.Globalization;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Adds every original asset to the private source tree before the browser publishes it.</summary>
internal static class ScanOriginalAssets
{
    internal static void Attach(ScanResult scan, IReadOnlyList<AssetCatalogEntry> originals, CancellationToken token)
    {
        var root = scan.Root;
        var comparer = OperatingSystem.IsWindows() ? StringComparer.OrdinalIgnoreCase : StringComparer.Ordinal;
        var folders = new Dictionary<string, ScanNode>(comparer);
        var modules = new Dictionary<string, ScanNode>(comparer);
        foreach (var node in root.Descendants().Prepend(root))
        {
            token.ThrowIfCancellationRequested();
            if (node.Kind == NodeKind.Folder) folders.Add(node.FilePath, node);
            if (node.Kind == NodeKind.Container) modules.Add(node.FilePath, node);
        }

        foreach (var entry in originals)
        {
            token.ThrowIfCancellationRequested();
            if (entry.ConvertibleNode is not null) continue;
            if (root.Kind == NodeKind.Unsupported && comparer.Equals(root.FilePath, entry.SourcePath) &&
                entry.Resource is null)
            {
                root.RawOriginal = entry;
                root.Detail = entry.RelativePath;
                continue;
            }

            var name = Path.GetFileName(entry.SourcePath);
            var owner = root;
            if (!comparer.Equals(root.FilePath, entry.SourcePath))
                owner = FindOrCreateFolder(Path.GetDirectoryName(entry.SourcePath)!, root, folders);
            if (entry.Resource is { } resource)
            {
                if (!modules.TryGetValue(entry.SourcePath, out var module))
                {
                    module = new ScanNode(NodeKind.Container, name, entry.SourcePath);
                    owner.AddChild(module);
                    modules.Add(entry.SourcePath, module);
                }
                owner = module;
                name = resource.Name.ToString();
            }
            owner.AddChild(new ScanNode(NodeKind.Unsupported, name, entry.SourcePath)
            {
                RawOriginal = entry,
                SizeBytes = entry.SizeBytes,
                ResourceNameString = entry.Resource?.Name.Name,
                ResourceLanguageId = entry.Resource?.LanguageId,
                Detail = entry.Resource is { } identity
                    ? identity.Type + (identity.LanguageId is { } language
                        ? " · 0x" + language.ToString("X4", CultureInfo.InvariantCulture) : "")
                    : entry.RelativePath
            });
        }
    }

    private static ScanNode FindOrCreateFolder(string path, ScanNode root, Dictionary<string, ScanNode> folders)
    {
        if (folders.TryGetValue(path, out var existing)) return existing;
        if (folders.Comparer.Equals(root.FilePath, path)) return root;
        var parentPath = Path.GetDirectoryName(path);
        if (parentPath is null) throw new InvalidDataException("An original asset is outside its captured source tree.");
        var parent = FindOrCreateFolder(parentPath, root, folders);
        var folder = new ScanNode(NodeKind.Folder, Path.GetFileName(path), path);
        parent.AddChild(folder);
        folders.Add(path, folder);
        return folder;
    }
}
