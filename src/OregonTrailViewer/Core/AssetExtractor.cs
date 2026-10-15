using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;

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
        StagedStreamExport.WriteGeneratedAsync(output,
            (destination, token) => CopyOriginalAsync(entry, openSource, destination, token),
            StagedStreamPublicationPolicy.Move, overwrite, cancellationToken: cancellationToken).GetAwaiter().GetResult();
        return output;
    }

    /// <summary>Copies the admitted original to EOF and retires its cursor before Shared may publish output.</summary>
    /// <param name="entry">The exact original resource or loose-file occurrence.</param>
    /// <param name="openSource">The optional caller-retained source adapter, or null for existing path opening.</param>
    /// <param name="destination">Shared's borrowed temporary output; it remains owned by Shared.</param>
    /// <param name="cancellationToken">The unchanged independent extraction token.</param>
    /// <returns>Completion only after copying and synchronous source retirement succeed.</returns>
    /// <remarks>Read/cancellation failures stay primary. Failed close retains the exact cursor for explicit retry.</remarks>
    private static async Task CopyOriginalAsync(AssetCatalogEntry entry, Func<CancellationToken, Stream>? openSource,
        Stream destination, CancellationToken cancellationToken)
    {
        var source = openSource is not null ? openSource(cancellationToken) : OpenOriginal(entry, cancellationToken);
        try
        {
            await source.CopyToAsync(destination, 65536, cancellationToken).ConfigureAwait(false);
        }
        catch (Exception failure)
        {
            ResourceContainer.RetireFailedInput(source, failure);
            throw;
        }
        CloseOriginal(source);
    }

    /// <summary>Preserves the original synchronous close policy and retains an unsuccessful first close without retrying it.</summary>
    /// <param name="source">The exact cursor whose complete payload was copied before publication.</param>
    private static void CloseOriginal(Stream source)
    {
        try
        {
            source.Dispose();
        }
        catch (Exception failure)
        {
            failure.Data[ResourceContainer.InputRetirementDataKey] = source;
            throw;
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
