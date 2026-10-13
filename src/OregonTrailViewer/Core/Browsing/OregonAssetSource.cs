using System.Runtime.CompilerServices;
using Slfx77.Multitool.Core.Assets;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Exposes original loose files and exact PE/NE resource identities through a shared source.</summary>
public sealed class OregonAssetSource : IAssetSource
{
    private readonly object _gate = new();
    private Task<ExploreContent>? _content;
    private bool _disposed;

    public OregonAssetSource(string input)
    {
        Input = Path.GetFullPath(input);
        if (!File.Exists(Input) && !Directory.Exists(Input)) throw new FileNotFoundException("The source does not exist.", Input);
        Id = new Uri(Input.TrimEnd(Path.DirectorySeparatorChar) + (Directory.Exists(Input) ? Path.DirectorySeparatorChar.ToString() : "")).AbsoluteUri;
        DisplayName = Path.GetFileName(Path.TrimEndingDirectorySeparator(Input));
    }

    public string Input { get; }
    public string Id { get; }
    public string DisplayName { get; }
    public StringComparer PathComparer => StringComparer.Ordinal;

    /// <summary>Scans once for both the metadata inspector and the existing converter tree.</summary>
    public Task<ExploreContent> LoadAsync(CancellationToken cancellationToken = default)
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            return _content ??= Task.Run(() =>
            {
                var scan = GameFolderScanner.Scan(Input, cancellationToken);
                var catalog = AssetCatalog.Scan(Input, null, scan, cancellationToken);
                return new ExploreContent(scan, catalog);
            }, cancellationToken);
        }
    }

    public async IAsyncEnumerable<AssetEntry> EnumerateAsync(string? prefix = null,
        [EnumeratorCancellation] CancellationToken cancellationToken = default)
    {
        var directory = AssetPath.Normalize(prefix ?? "");
        var content = await LoadAsync(cancellationToken).WaitAsync(cancellationToken).ConfigureAwait(false);
        foreach (var entry in content.Catalog)
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (AssetPath.IsWithin(entry.Id, directory, PathComparer))
                yield return new AssetEntry(new AssetReference(Id, entry.Id), entry.SizeBytes, entry.Kind, entry.RelativePath);
        }
    }

    /// <summary>Opens one exact original with an independent cursor, transferring its resource capture when embedded.</summary>
    /// <param name="reference">The original source and catalog occurrence identity.</param>
    /// <param name="cancellationToken">Cancellation during admission and resource preparation.</param>
    /// <returns>A caller-owned loose-file stream or resource stream that retires its captured module.</returns>
    public async ValueTask<Stream> OpenReadAsync(AssetReference reference, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(reference);
        if (!StringComparer.Ordinal.Equals(reference.SourceId, Id)) throw new ArgumentException("The asset belongs to another source.", nameof(reference));
        var content = await LoadAsync(cancellationToken).WaitAsync(cancellationToken).ConfigureAwait(false);
        var entry = content.Catalog.FirstOrDefault(entry => entry.Id == reference.Path)
            ?? throw new FileNotFoundException("Unknown asset identity.", reference.Path);
        cancellationToken.ThrowIfCancellationRequested();
        if (entry.Resource is { } resource)
        {
            return ResourceContainer.OpenRead(entry.SourcePath, resource, cancellationToken);
        }
        return new FileStream(entry.SourcePath, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
            FileOptions.Asynchronous | FileOptions.SequentialScan);
    }

    public ValueTask DisposeAsync()
    {
        lock (_gate) { _disposed = true; }
        return ValueTask.CompletedTask;
    }
}

/// <summary>The original catalog and conversion tree built from the same source scan.</summary>
public sealed record ExploreContent(ScanResult Scan, IReadOnlyList<AssetCatalogEntry> Catalog);
