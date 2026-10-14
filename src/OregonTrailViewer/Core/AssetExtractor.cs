using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Core;

/// <summary>Copies selected originals without conversion or filename collisions.</summary>
public static class AssetExtractor
{
    /// <summary>Extracts one resource or loose file; existing output requires an explicit overwrite request.</summary>
    public static string Extract(AssetCatalogEntry entry, string sourceRoot, string outputRoot, bool overwrite = false,
        CancellationToken cancellationToken = default)
        => Extract(entry, sourceRoot, outputRoot, overwrite, null, cancellationToken);

    /// <summary>Uses an admitted original-byte provider without changing staging, naming or overwrite behavior.</summary>
    /// <param name="entry">The original catalog occurrence used for output identity.</param>
    /// <param name="sourceRoot">The original root retained for relative output naming.</param>
    /// <param name="outputRoot">The destination root.</param>
    /// <param name="overwrite">Whether the caller permits replacement.</param>
    /// <param name="openSource">An optional provider whose returned stream transfers here; null retains direct path behavior.</param>
    /// <param name="cancellationToken">Cancels opening, copying and output installation.</param>
    /// <returns>The installed output path.</returns>
    internal static string Extract(AssetCatalogEntry entry, string sourceRoot, string outputRoot, bool overwrite,
        Func<CancellationToken, Stream>? openSource, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(entry);
        cancellationToken.ThrowIfCancellationRequested();
        var directory = Path.Combine(Path.GetFullPath(outputRoot), OutputPathNames.SourceDirectory(sourceRoot, entry.SourcePath));
        var name = entry.Resource is { } resource
            ? $"{ResourceSegment(resource.Type)}/{ResourceSegment(resource.Name)}/{resource.LanguageId?.ToString("x4", System.Globalization.CultureInfo.InvariantCulture) ?? "none"}.bin"
            : "original" + Path.GetExtension(entry.SourcePath);
        var output = Path.Combine(directory, name.Replace('/', Path.DirectorySeparatorChar));
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        var temporary = output + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            using (var destination = new FileStream(temporary, FileMode.CreateNew, FileAccess.Write))
            {
                using var source = openSource is not null ? openSource(cancellationToken)
                    : OpenOriginal(entry, cancellationToken);
                var buffer = new byte[81920];
                int count;
                while ((count = source.Read(buffer)) != 0)
                {
                    cancellationToken.ThrowIfCancellationRequested();
                    destination.Write(buffer.AsSpan(0, count));
                }
            }
            cancellationToken.ThrowIfCancellationRequested();
            File.Move(temporary, output, overwrite);
            return output;
        }
        finally
        {
            if (File.Exists(temporary)) File.Delete(temporary);
        }
    }

    /// <summary>Opens the original path using the established embedded-resource or loose-file policy.</summary>
    /// <param name="entry">The original catalog selection.</param>
    /// <param name="cancellationToken">Cancels embedded resource capture.</param>
    /// <returns>A caller-owned original-byte stream.</returns>
    private static Stream OpenOriginal(AssetCatalogEntry entry, CancellationToken cancellationToken) =>
        entry.Resource is { } identity
            ? ResourceContainer.OpenRead(entry.SourcePath, identity, cancellationToken)
            : File.OpenRead(entry.SourcePath);

    /// <summary>Creates a safe, unambiguous path segment distinguishing named from numeric resource identities.</summary>
    /// <param name="token">The original resource type or name.</param>
    /// <returns>The existing escaped output segment with its identity-kind suffix.</returns>
    private static string ResourceSegment(ResourceId token) => OutputPathNames.SafeSegment(token.ToString()) + (token.IsName ? "-name" : "-id");
}
