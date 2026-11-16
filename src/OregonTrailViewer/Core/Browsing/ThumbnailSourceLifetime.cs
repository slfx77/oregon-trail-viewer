using Slfx77.Multitool.Core.Lifetime;

namespace OregonTrailViewer.Core.Browsing;

/// <summary>Owns the current thumbnail loader and retains detached input cleanup until an explicit retry succeeds.</summary>
/// <typeparam name="TLoader">The application's source-owned loader, independent of its presentation technology.</typeparam>
/// <remarks>Calls belong to the browser's owning context. Cleanup callbacks may reenter it. This owns no workers,
/// source catalog or gallery; the supplied loader drains its users before releasing its original input.</remarks>
internal sealed class ThumbnailSourceLifetime<TLoader> : IAsyncDisposable where TLoader : class, IAsyncDisposable
{
    private readonly RetainedAsyncDisposal _inputs = new();
    private Task _retirement = Task.CompletedTask;
    private Task? _disposal;

    /// <summary>Gets the admitted loader, or null after it has been transferred to retained cleanup.</summary>
    internal TLoader? Current { get; private set; }

    /// <summary>Gets the current detached-input generation, including its original failure until retry succeeds.</summary>
    internal Task Retirement => _retirement;

    /// <summary>Gets whether shutdown has permanently closed loader admission.</summary>
    internal bool IsClosed => _disposal is not null;

    /// <summary>Gets whether detached owners or their unobserved failed generation still require cleanup.</summary>
    internal bool HasPendingRetirement => _inputs.HasPending || !_retirement.IsCompletedSuccessfully;

    /// <summary>Accepts one prepared loader only after earlier detached inputs have retired.</summary>
    /// <param name="loader">The exact loader whose ownership transfers only when this method succeeds.</param>
    /// <exception cref="ObjectDisposedException">Shutdown has closed admission.</exception>
    /// <exception cref="InvalidOperationException">A current loader or unfinished detached input still owns admission.</exception>
    internal void Adopt(TLoader loader)
    {
        ArgumentNullException.ThrowIfNull(loader);
        ObjectDisposedException.ThrowIf(IsClosed, this);
        if (Current is not null || !_retirement.IsCompletedSuccessfully)
        {
            throw new InvalidOperationException("Previous thumbnail input cleanup must complete before admitting a loader.");
        }
        Current = loader;
    }

    /// <summary>Registers and detaches the current loader before any disposal callback can reenter the browser.</summary>
    internal void Detach()
    {
        var cleanup = _inputs.Own(Current);
        Current = null;
        if (cleanup is not null)
        {
            BeginRetirement(cleanup);
        }
    }

    /// <summary>Retains an unadmitted loader or source lease after construction failed.</summary>
    /// <param name="owner">The exact rejected owner, which must not be the live current loader.</param>
    /// <exception cref="ArgumentException">The owner is still current or already retained.</exception>
    internal void RetireRejected(IAsyncDisposable owner)
    {
        ArgumentNullException.ThrowIfNull(owner);
        if (ReferenceEquals(owner, Current))
        {
            throw new ArgumentException("The current loader must be detached before retirement.", nameof(owner));
        }
        BeginRetirement(_inputs.Own(owner)!);
    }

    /// <summary>Waits for every generation appended during the wait, preserving the first failed cleanup outcome.</summary>
    /// <returns>Completion after all observed initial cleanup attempts succeed.</returns>
    internal async Task WaitAsync()
    {
        Task retirement;
        do
        {
            retirement = _retirement;
            await retirement;
        } while (!ReferenceEquals(retirement, _retirement));
    }

    /// <summary>Retries failed detached inputs after their initial attempts drain, without touching the current loader.</summary>
    /// <returns>Completion after the current detached inputs retire and admission can resume unless closed.</returns>
    /// <remarks>A new retirement appended during retry must also drain before admission can reopen.
    /// Failed retries retain their exact owners; earlier faulted tasks remain unchanged.</remarks>
    internal async Task RetryAsync()
    {
        Task retirement;
        do
        {
            retirement = _retirement;
            await retirement.ConfigureAwait(ConfigureAwaitOptions.ContinueOnCapturedContext |
                                            ConfigureAwaitOptions.SuppressThrowing);
            await _inputs.RetryFailedAsync();
        } while (!ReferenceEquals(retirement, _retirement));
        _retirement = Task.CompletedTask;
    }

    /// <summary>Closes admission and detaches the current loader once; subsequent calls retain this initial outcome.</summary>
    /// <returns>The original shutdown attempt. Use <see cref="RetryAsync"/> for unfinished input cleanup.</returns>
    public ValueTask DisposeAsync()
    {
        if (_disposal is null)
        {
            var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
            _disposal = completion.Task;
            _ = CompleteDisposalAsync(completion);
        }
        return new ValueTask(_disposal);
    }

    /// <summary>Publishes the drain marker before invoking an already registered cleanup handle.</summary>
    /// <param name="cleanup">The shared handle retaining the exact owner through failure.</param>
    private void BeginRetirement(IAsyncDisposable cleanup)
    {
        var completion = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        _retirement = Task.WhenAll(_retirement, completion.Task);
        _ = CompleteRetirementAsync(cleanup, completion);
    }

    /// <summary>Observes the exact initial cleanup result without losing the retained retry owner.</summary>
    /// <param name="cleanup">The shared handle whose initial disposal is attempted once.</param>
    /// <param name="completion">The already published retirement marker.</param>
    /// <returns>Completion after the initial outcome has been reported through its marker.</returns>
    private static async Task CompleteRetirementAsync(IAsyncDisposable cleanup, TaskCompletionSource completion)
    {
        try
        {
            await cleanup.DisposeAsync();
            completion.SetResult();
        }
        catch (Exception failure)
        {
            completion.SetException(failure);
        }
    }

    /// <summary>Detaches after shutdown is observable, retaining its original cleanup failure for the caller.</summary>
    /// <param name="completion">The already published initial shutdown marker.</param>
    /// <returns>Completion after the initial shutdown outcome has been reported.</returns>
    private async Task CompleteDisposalAsync(TaskCompletionSource completion)
    {
        try
        {
            Detach();
            await WaitAsync();
            completion.SetResult();
        }
        catch (Exception failure)
        {
            completion.SetException(failure);
        }
    }
}
