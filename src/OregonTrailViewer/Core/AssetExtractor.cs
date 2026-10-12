using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer.Core;

/// <summary>Copies selected originals without conversion or filename collisions.</summary>
public static class AssetExtractor
{
    /// <summary>Extracts one resource or loose file; existing output requires an explicit overwrite request.</summary>
    public static string Extract(AssetCatalogEntry entry, string sourceRoot, string outputRoot, bool overwrite = false,
        CancellationToken cancellationToken = default)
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
                if (entry.Resource is { } identity)
                {
                    using var container = ResourceContainer.Load(entry.SourcePath);
                    destination.Write(container.LoadResourceBytesById(identity));
                }
                else
                {
                    using var source = File.OpenRead(entry.SourcePath);
                    var buffer = new byte[81920];
                    int count;
                    while ((count = source.Read(buffer)) != 0)
                    {
                        cancellationToken.ThrowIfCancellationRequested();
                        destination.Write(buffer.AsSpan(0, count));
                    }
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

    private static string ResourceSegment(ResourceId token) => OutputPathNames.SafeSegment(token.ToString()) + (token.IsName ? "-name" : "-id");
}
