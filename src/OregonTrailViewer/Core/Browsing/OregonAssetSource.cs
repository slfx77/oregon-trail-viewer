using System.Diagnostics.CodeAnalysis;
using System.Runtime.CompilerServices;
using Slfx77.Multitool.Core.Assets;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Exposes original loose files and exact PE/NE resource identities through a shared source.</summary>
public sealed class OregonAssetSource : IAssetSource
{
    private readonly object _gate = new();
    private readonly CancellationTokenSource _lifetime = new();
    /// <summary>Owns captured inputs until the awaited, retryable source retirement drains them.</summary>
    [SuppressMessage("Usage", "CA2213", Justification =
        "RetireAsync awaits Task.Run(_resources.Dispose) after the scan drains; failed cleanup retains this owner for retry.")]
    private readonly OregonResourceInputs _resources = new();
    private readonly string? _excludedDirectory;
    private Task<ExploreContent>? _content;
    private Task? _retirement;
    private bool _disposed;

    /// <summary>Identifies an existing original source without starting its resource scan.</summary>
    /// <param name="input">The selected original file or folder.</param>
    /// <exception cref="FileNotFoundException">The selected source does not exist.</exception>
    public OregonAssetSource(string input) : this(input, null)
    {
    }

    /// <summary>Captures a command's output exclusion without changing the source's original naming root.</summary>
    /// <param name="input">The selected original file or folder.</param>
    /// <param name="excludedDirectory">The optional output subtree omitted from both discovery and the original catalog.</param>
    /// <exception cref="FileNotFoundException">The selected source does not exist.</exception>
    internal OregonAssetSource(string input, string? excludedDirectory)
    {
        Input = Path.GetFullPath(input);
        _excludedDirectory = excludedDirectory is null ? null : Path.GetFullPath(excludedDirectory);
        var isDirectory = Directory.Exists(Input);
        if (!File.Exists(Input) && !isDirectory) throw new FileNotFoundException("The source does not exist.", Input);
        SourceRoot = isDirectory ? Input : Path.GetDirectoryName(Input)!;
        Id = new Uri(Input.TrimEnd(Path.DirectorySeparatorChar) + (isDirectory ? Path.DirectorySeparatorChar.ToString() : "")).AbsoluteUri;
        DisplayName = Path.GetFileName(Path.TrimEndingDirectorySeparator(Input));
    }

    public string Input { get; }
    /// <summary>The original naming root captured before source paths can be renamed or removed.</summary>
    public string SourceRoot { get; }
    public string Id { get; }
    public string DisplayName { get; }
    public StringComparer PathComparer => StringComparer.Ordinal;

    /// <summary>Scans once and retains captured modules for the inspector, converter tree and admitted jobs.</summary>
    /// <param name="cancellationToken">Cancels the initial scan; later callers may separately cancel their wait.</param>
    /// <returns>The same scan task for this source opening, including any original scan failure.</returns>
    /// <exception cref="ObjectDisposedException">Source retirement has begun.</exception>
    public Task<ExploreContent> LoadAsync(CancellationToken cancellationToken = default)
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            return _content ??= Task.Run(() => ScanContent(cancellationToken));
        }
    }

    /// <summary>Uses one captured resource owner throughout metadata construction and seals it before publication.</summary>
    /// <param name="cancellationToken">The initial caller's scan cancellation, linked to source retirement.</param>
    /// <returns>The original scan tree and exact catalog backed by the retained resource inputs.</returns>
    private ExploreContent ScanContent(CancellationToken cancellationToken)
    {
        using var scanLifetime = CancellationTokenSource.CreateLinkedTokenSource(cancellationToken, _lifetime.Token);
        var token = scanLifetime.Token;
        try
        {
            token.ThrowIfCancellationRequested();
            var scan = GameFolderScanner.Scan(Input, _excludedDirectory, _resources, token);
            var catalog = AssetCatalog.Scan(Input, _excludedDirectory, scan, _resources, token);
            ScanOriginalAssets.Attach(scan, catalog, token);
            token.ThrowIfCancellationRequested();
            _resources.Seal();
            return new ExploreContent(scan, catalog);
        }
        catch (OperationCanceledException failure) when (cancellationToken.IsCancellationRequested &&
            failure.CancellationToken == token)
        {
            throw new OperationCanceledException(failure.Message, failure, cancellationToken);
        }
    }

    /// <summary>Enumerates the original catalog identities without reopening captured modules.</summary>
    /// <param name="prefix">The optional virtual path prefix.</param>
    /// <param name="cancellationToken">Cancels scanning, waiting and catalog iteration.</param>
    /// <returns>Original catalog entries with exact embedded language identity in their path.</returns>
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

    /// <summary>Opens an original catalog occurrence through its captured module or retained loose handle.</summary>
    /// <param name="reference">The original source and catalog occurrence identity.</param>
    /// <param name="cancellationToken">Cancellation during admission and resource preparation.</param>
    /// <returns>A caller-owned cursor; callers retain their source lease until all reads and disposal finish.</returns>
    /// <remarks>Original paths are never reopened after admission. Retained loose handles do not prevent external Unix in-place writes.</remarks>
    public async ValueTask<Stream> OpenReadAsync(AssetReference reference, CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(reference);
        if (!StringComparer.Ordinal.Equals(reference.SourceId, Id)) throw new ArgumentException("The asset belongs to another source.", nameof(reference));
        if (reference.OccurrenceId is not null)
            throw new ArgumentException("This source has no separate occurrence tokens.", nameof(reference));
        var content = await LoadAsync(cancellationToken).WaitAsync(cancellationToken).ConfigureAwait(false);
        var entry = content.Catalog.FirstOrDefault(entry => entry.Id == reference.Path)
            ?? throw new FileNotFoundException("Unknown asset identity.", reference.Path);
        cancellationToken.ThrowIfCancellationRequested();
        if (entry.Resource is { } resource)
        {
            using var module = _resources.Load(entry.SourcePath, null, cancellationToken);
            return module.OpenResourceRead(resource, cancellationToken);
        }
        return _resources.OpenLooseRead(entry.SourcePath, cancellationToken);
    }

    /// <summary>Closes admission, drains the original scan and retires its captured modules.</summary>
    /// <returns>The shared retirement attempt; a failed cleanup may be retried on this same source.</returns>
    /// <remarks>BrowserSession defers this call until all existing source leases are released.</remarks>
    public ValueTask DisposeAsync()
    {
        lock (_gate)
        {
            _disposed = true;
            if (_retirement is null || _retirement.IsFaulted || _retirement.IsCanceled)
                _retirement = RetireAsync(_content);
            return new ValueTask(_retirement);
        }
    }

    /// <summary>Waits for scan activity before releasing resources, preserving the scan task's original outcome.</summary>
    /// <param name="content">The initial scan task, or null if scanning never began.</param>
    /// <returns>Completion of captured-resource retirement, with failed cleanup retained for a later retry.</returns>
    private async Task RetireAsync(Task<ExploreContent>? content)
    {
        await Task.Yield();
        await _lifetime.CancelAsync().ConfigureAwait(false);
        if (content is not null)
        {
            // LoadAsync retains the scan outcome. Retirement must still drain inputs after canceled or failed scans.
            await ((Task)content).ConfigureAwait(ConfigureAwaitOptions.SuppressThrowing);
        }
        await Task.Run(_resources.Dispose).ConfigureAwait(false);
        _lifetime.Dispose();
    }
}
