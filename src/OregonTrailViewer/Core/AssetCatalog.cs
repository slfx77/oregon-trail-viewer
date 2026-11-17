namespace OregonTrailViewer.Core;

/// <summary>Indexes loose files and every original PE/NE resource for GUI-independent selection.</summary>
public static class AssetCatalog
{
    /// <summary>Builds deterministic identities; unreadable containers fail explicitly instead of disappearing.</summary>
    /// <param name="input">The selected original file or directory.</param>
    /// <param name="cancellationToken">Cancels discovery and catalog construction.</param>
    /// <returns>The sorted original-asset catalog.</returns>
    public static IReadOnlyList<AssetCatalogEntry> Scan(string input, CancellationToken cancellationToken = default) => Scan(input, null, cancellationToken);

    /// <summary>Scans source assets while excluding a conversion/extraction output directory.</summary>
    /// <param name="input">The selected original file or directory.</param>
    /// <param name="excludedDirectory">The optional output subtree to omit.</param>
    /// <param name="cancellationToken">Cancels discovery and catalog construction.</param>
    /// <returns>The sorted original-asset catalog.</returns>
    public static IReadOnlyList<AssetCatalogEntry> Scan(string input, string? excludedDirectory, CancellationToken cancellationToken)
        => Scan(input, excludedDirectory, null, cancellationToken);

    /// <summary>Builds original resource metadata while reusing an existing conversion scan.</summary>
    /// <param name="input">The original source whose relative identities are retained.</param>
    /// <param name="excludedDirectory">The optional output subtree to omit.</param>
    /// <param name="existingScan">A compatible conversion tree, or null to scan the input.</param>
    /// <param name="cancellationToken">Cancels discovery and catalog construction.</param>
    /// <returns>The sorted catalog with matching convertible nodes.</returns>
    internal static IReadOnlyList<AssetCatalogEntry> Scan(string input, string? excludedDirectory, ScanResult? existingScan, CancellationToken cancellationToken) =>
        Scan(input, excludedDirectory, existingScan, null, cancellationToken);

    /// <summary>Uses the conversion scan's source-owned captures for exact original resource catalog metadata.</summary>
    /// <param name="input">The original selected file or directory.</param>
    /// <param name="excludedDirectory">The output directory omitted from discovery.</param>
    /// <param name="existingScan">The existing conversion tree, or null to scan it now.</param>
    /// <param name="inputs">The source-session capture owner, or null for the existing path-based catalog.</param>
    /// <param name="cancellationToken">Cancels discovery, resource capture, and catalog publication.</param>
    /// <returns>The complete original resource catalog borrowing the supplied source owner.</returns>
    internal static IReadOnlyList<AssetCatalogEntry> Scan(string input, string? excludedDirectory, ScanResult? existingScan,
        OregonResourceInputs? inputs, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var full = Path.GetFullPath(input);
        var root = SourceRoot(full);
        var scan = existingScan ?? GameFolderScanner.Scan(full, excludedDirectory, inputs, cancellationToken);
        var nodes = new[] { scan.Root }.Concat(scan.Root.Descendants()).Where(n => n.IsConvertible)
            .ToDictionary(n => Identity(root, n.FilePath, n.ResourceIdentity), StringComparer.Ordinal);
        var excluded = excludedDirectory is null ? null : Path.GetFullPath(excludedDirectory);
        var files = File.Exists(full) ? [full] : EnumerateFiles(full, excluded, cancellationToken).ToArray();
        var output = new List<AssetCatalogEntry>();
        foreach (var file in files.Order(StringComparer.Ordinal))
        {
            cancellationToken.ThrowIfCancellationRequested();
            var relative = Path.GetRelativePath(root, file).Replace('\\', '/');
            var knownLoose = inputs is not null && inputs.TryGetLooseLength(file, out _);
            if ((inputs is not null && inputs.TryGetFormat(file, out _))
                || (!knownLoose && ResourceContainer.DetectFormat(file, cancellationToken) is not null))
            {
                // AppendModuleEntries transfers this owner to ReadOwned, which disposes it or retains
                // the exact failed owner for explicit retry. A caller-side close would retry it implicitly.
#pragma warning disable CA2000 // Immediate ownership transfer through AppendModuleEntries to ResourceContainer.ReadOwned.
                var module = inputs is null ? ResourceContainer.Load(file, null, cancellationToken)
                    : inputs.Load(file, null, cancellationToken);
#pragma warning restore CA2000
                AppendModuleEntries(module, root, file, relative, nodes, output, cancellationToken);
            }
            else
            {
                var id = Identity(root, file, null);
                nodes.TryGetValue(id, out var node);
                long length;
                if (inputs is null) length = new FileInfo(file).Length;
                else
                {
                    using var original = inputs.OpenLooseRead(file, cancellationToken);
                    length = original.Length;
                }
                output.Add(new AssetCatalogEntry(id, relative, node?.Kind.ToString() ?? "File", length, null, file, node));
            }
        }
        cancellationToken.ThrowIfCancellationRequested();
        return output.OrderBy(e => e.Id, StringComparer.Ordinal).ToArray();
    }

    /// <summary>Appends original module metadata and retires the transferred module before returning to the scan.</summary>
    /// <param name="module">The owned module or source-owned facade transferred on entry.</param>
    /// <param name="root">The original naming root.</param>
    /// <param name="file">The original module path.</param>
    /// <param name="relative">The already captured source-relative display path.</param>
    /// <param name="nodes">The borrowed conversion-node lookup.</param>
    /// <param name="output">The scan-private catalog receiving entries in module enumeration order.</param>
    /// <param name="cancellationToken">Checked before each metadata entry is appended.</param>
    /// <remarks>Failure may leave partial entries in the private list, but Scan publishes no catalog. Failed close retains the exact module for retry.</remarks>
    internal static void AppendModuleEntries(IResourceContainer module, string root, string file, string relative,
        IReadOnlyDictionary<string, ScanNode> nodes, List<AssetCatalogEntry> output, CancellationToken cancellationToken)
    {
        ResourceContainer.ReadOwned(module, captured =>
        {
            foreach (var resource in captured.EnumerateResources())
            {
                cancellationToken.ThrowIfCancellationRequested();
                var id = Identity(root, file, resource);
                nodes.TryGetValue(id, out var node);
                output.Add(new AssetCatalogEntry(id, relative, node?.Kind.ToString() ?? "Resource",
                    captured.GetResourceSize(resource), resource, file, node));
            }
            return true;
        });
    }

    /// <summary>Returns the selected folder, or a selected file's parent folder.</summary>
    /// <param name="input">The path classified using its current filesystem existence.</param>
    /// <returns>The absolute naming root; this lookup does not retain an input handle.</returns>
    public static string SourceRoot(string input) => File.Exists(input)
        ? Path.GetDirectoryName(Path.GetFullPath(input))!
        : Path.GetFullPath(input);

    /// <summary>Distinguishes named/numeric resources and every language without depending on discovery order.</summary>
    /// <param name="root">The retained naming root.</param>
    /// <param name="file">The original file path.</param>
    /// <param name="resource">The complete resource occurrence, or null for a loose file.</param>
    /// <returns>An escaped, ordinal source-relative identifier.</returns>
    public static string Identity(string root, string file, ResourceEntry? resource)
    {
        var path = Uri.EscapeDataString(Path.GetRelativePath(root, file).Replace('\\', '/'));
        return resource is { } entry
            ? $"{path}#type={Token(entry.Type)}&name={Token(entry.Name)}&language={entry.LanguageId?.ToString("x4", System.Globalization.CultureInfo.InvariantCulture) ?? "none"}"
            : path;
    }

    /// <summary>Encodes a named or numeric resource token without merging their namespaces.</summary>
    /// <param name="id">The original resource token.</param>
    /// <returns>The escaped name or invariant hexadecimal identifier with its kind prefix.</returns>
    private static string Token(ResourceId id) => id.IsName ? "name:" + Uri.EscapeDataString(id.Name ?? "") : $"id:{id.Id:x4}";

    /// <summary>Walks original files lazily, skipping reparse points and the exact excluded subtree.</summary>
    /// <param name="directory">The current directory in the recursive walk.</param>
    /// <param name="excludedDirectory">The normalized subtree root to omit, or null.</param>
    /// <param name="cancellationToken">Checked between discovered entries.</param>
    /// <returns>Original file paths; enumeration and attribute failures propagate.</returns>
    private static IEnumerable<string> EnumerateFiles(string directory, string? excludedDirectory, CancellationToken cancellationToken)
    {
        foreach (var file in Directory.EnumerateFiles(directory))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if ((File.GetAttributes(file) & FileAttributes.ReparsePoint) == 0) yield return file;
        }
        foreach (var child in Directory.EnumerateDirectories(directory))
        {
            cancellationToken.ThrowIfCancellationRequested();
            if ((File.GetAttributes(child) & FileAttributes.ReparsePoint) != 0) continue;
            if (string.Equals(Path.GetFullPath(child), excludedDirectory, OperatingSystem.IsWindows() ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal)) continue;
            foreach (var file in EnumerateFiles(child, excludedDirectory, cancellationToken)) yield return file;
        }
    }
}
