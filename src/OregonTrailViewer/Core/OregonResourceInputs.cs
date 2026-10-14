using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Core;

/// <summary>Owns one immutable resource capture per original module for an Oregon source session.</summary>
/// <remarks>
/// The source drains readers before retirement. Borrowed facades do not acquire leases or copy payloads.
    /// Existing resource capture bounds each module's payload memory and spills larger unions to private snapshot storage.
/// Sealing prevents later discovery from silently opening a replacement file under an uncaptured path.
/// </remarks>
internal sealed class OregonResourceInputs : IDisposable
{
    private readonly Lock _gate = new();
    private readonly Dictionary<string, (IResourceContainer Module, long Length)> _modules = new(PathComparer);
    private readonly Dictionary<string, string[]> _siblings = new(PathComparer);
    private readonly List<IAsyncDisposable> _owners = [];
    private readonly HashSet<object> _retained = new(ReferenceEqualityComparer.Instance);
    private MediaInputOwner? _retirement;
    private bool _sealed;
    private bool _disposed;
    private bool _retired;

    /// <summary>Compares canonical paths using the host filesystem's existing case policy.</summary>
    private static StringComparer PathComparer => OperatingSystem.IsWindows()
        ? StringComparer.OrdinalIgnoreCase : StringComparer.Ordinal;

    /// <summary>Gets captured module paths in original sibling-probe order where that order was observed.</summary>
    /// <returns>An independent ordered path list, with each captured module represented once.</returns>
    internal IReadOnlyList<string> GetPaths()
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            return _siblings.Values.SelectMany(paths => paths).Where(_modules.ContainsKey)
                .Concat(_modules.Keys).Distinct(PathComparer).ToArray();
        }
    }

    /// <summary>Captures a module once and returns an independently disposable, nonowning language facade.</summary>
    /// <param name="path">The original diagnostic path, canonicalized only for captured identity.</param>
    /// <param name="language">The established preferred language for related resource references.</param>
    /// <param name="cancellationToken">Cancels admission and first capture without being retained by the result.</param>
    /// <returns>A borrowed module whose disposal never releases session-owned payloads.</returns>
    internal IResourceContainer Load(string path, ushort? language, CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        cancellationToken.ThrowIfCancellationRequested();
        var canonical = Path.GetFullPath(path);
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            cancellationToken.ThrowIfCancellationRequested();
            if (!_modules.TryGetValue(canonical, out var captured))
            {
                if (_sealed)
                {
                    throw new InvalidOperationException($"The resource module was not captured by this source: '{path}'.");
                }
                var length = new FileInfo(canonical).Length;
                IResourceContainer module;
                try
                {
                    module = ResourceContainer.Load(path, null, cancellationToken);
                }
                catch (Exception failure)
                {
                    RetainFailedInputs(failure);
                    throw;
                }
                RetainOwner(module);
                captured = (module, length);
                _modules.Add(canonical, captured);
            }
            cancellationToken.ThrowIfCancellationRequested();
            IResourceContainer scoped = language is { } preferred
                ? new LanguageResourceContainer(captured.Module, preferred) : captured.Module;
            cancellationToken.ThrowIfCancellationRequested();
            return new BorrowedResourceContainer(scoped);
        }
    }

    /// <summary>Gets an already captured format without probing a changed or deleted original path.</summary>
    /// <param name="path">The original module path.</param>
    /// <param name="format">The format of a previously captured module.</param>
    /// <returns>Whether the path belongs to a captured module.</returns>
    internal bool TryGetFormat(string path, out ContainerFormat format)
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            if (_modules.TryGetValue(Path.GetFullPath(path), out var captured))
            {
                format = captured.Module.Format;
                return true;
            }
            format = default;
            return false;
        }
    }

    /// <summary>Returns the original file length recorded with a successfully captured module.</summary>
    /// <param name="path">The original captured module path.</param>
    /// <returns>The original module length, without reopening its path.</returns>
    internal long GetLength(string path)
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            return _modules[Path.GetFullPath(path)].Length;
        }
    }

    /// <summary>Retains the original sibling enumeration used by palette discovery for this source.</summary>
    /// <param name="containerPath">The module whose parent directory is probed.</param>
    /// <param name="cancellationToken">Cancels admission and directory enumeration.</param>
    /// <returns>The original paths in their filesystem enumeration order.</returns>
    internal IReadOnlyList<string> GetSiblingPaths(string containerPath, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var directory = Path.GetDirectoryName(Path.GetFullPath(containerPath))!;
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            if (!_siblings.TryGetValue(directory, out var paths))
            {
                if (_sealed)
                {
                    throw new InvalidOperationException($"Sibling paths were not captured by this source: '{directory}'.");
                }
                var discovered = new List<string>();
                foreach (var path in Directory.EnumerateFiles(directory))
                {
                    cancellationToken.ThrowIfCancellationRequested();
                    discovered.Add(path);
                }
                cancellationToken.ThrowIfCancellationRequested();
                paths = discovered.ToArray();
                _siblings.Add(directory, paths);
            }
            cancellationToken.ThrowIfCancellationRequested();
            return Array.AsReadOnly(paths);
        }
    }

    /// <summary>Closes discovery while preserving access to all previously captured original modules.</summary>
    internal void Seal()
    {
        lock (_gate)
        {
            ObjectDisposedException.ThrowIf(_disposed, this);
            _sealed = true;
        }
    }

    /// <summary>Closes admission and retries unfinished owners after all source readers have drained.</summary>
    /// <remarks>Completed owners are not disposed again; callers retain this object when retirement fails.</remarks>
    public void Dispose()
    {
        MediaInputOwner retirement;
        lock (_gate)
        {
            if (_retired)
            {
                return;
            }
            _disposed = true;
            _retirement ??= new MediaInputOwner(_owners.AsEnumerable().Reverse().ToArray());
            retirement = _retirement;
        }
        var task = SynchronizationContext.Current is null && TaskScheduler.Current == TaskScheduler.Default
            ? RetireAsync(retirement) : Task.Run(() => RetireAsync(retirement));
        task.GetAwaiter().GetResult();
        lock (_gate)
        {
            _modules.Clear();
            _siblings.Clear();
            _owners.Clear();
            _retained.Clear();
            _retirement = null;
            _retired = true;
        }
    }

    /// <summary>Completes existing ordered retirement without capturing a caller's synchronization context.</summary>
    /// <param name="retirement">The same owner reused after any failed attempt.</param>
    /// <returns>Completion of the current retirement attempt.</returns>
    private static async Task RetireAsync(MediaInputOwner retirement) =>
        await retirement.DisposeAsync().ConfigureAwait(false);

    /// <summary>Retains known capture-failure owners before propagating the unchanged preparation exception.</summary>
    /// <param name="failure">The failure whose original resource and snapshot markers remain authoritative.</param>
    private void RetainFailedInputs(Exception failure)
    {
        var failures = new Stack<Exception>();
        var visited = new HashSet<Exception>(ReferenceEqualityComparer.Instance);
        failures.Push(failure);
        while (failures.TryPop(out var current))
        {
            if (!visited.Add(current))
            {
                continue;
            }
            RetainOwner(current.Data[ResourceContainer.InputRetirementDataKey]);
            RetainOwner(current.Data["SeekableInputSnapshot.InputRetirement"]);
            if (current is AggregateException aggregate)
            {
                foreach (var inner in aggregate.InnerExceptions)
                {
                    failures.Push(inner);
                }
            }
            else if (current.InnerException is { } inner)
            {
                failures.Push(inner);
            }
        }
    }

    /// <summary>Adapts each exact captured or failed owner once to Shared's ordered retirement.</summary>
    /// <param name="owner">A declared resource owner, or an absent marker.</param>
    private void RetainOwner(object? owner)
    {
        if (owner is IDisposable synchronous && _retained.Add(owner))
        {
            _owners.Add(new OregonSynchronousInput(synchronous));
        }
        else if (owner is IAsyncDisposable asynchronous && _retained.Add(owner))
        {
            _owners.Add(asynchronous);
        }
    }

}
