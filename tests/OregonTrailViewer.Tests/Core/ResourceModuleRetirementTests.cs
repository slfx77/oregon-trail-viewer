// SPDX-License-Identifier: 0BSD
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks failure precedence and retry ownership before captured resource results are published.</summary>
public sealed class ResourceModuleRetirementTests
{
    /// <summary>A successful read is published only after the module has closed exactly once.</summary>
    [Fact]
    public void SuccessfulReadClosesBeforePublishingIndependentBytes()
    {
        byte[] expected = [3, 5, 8];
        var module = new ResourceRetirementTestContainer(() => expected);

        var actual = ResourceContainer.ReadOwned(module, captured => captured.LoadResource(10, 1));

        Assert.Same(expected, actual);
        Assert.True(module.Closed);
        Assert.Equal(1, module.ReadCalls);
        Assert.Equal(1, module.CloseAttempts);
    }

    /// <summary>Retiring a source-session facade never disposes the original module borrowed behind it.</summary>
    [Fact]
    public void SuccessfulReadRetiresOnlyTheBorrowedFacade()
    {
        using var original = new ResourceRetirementTestContainer(() => [13, 21]);
        var facade = new BorrowedResourceContainer(original);

        var result = ResourceContainer.ReadOwned(facade, captured => captured.LoadResource(10, 1));

        Assert.Equal(new byte[] { 13, 21 }, result);
        Assert.False(original.Closed);
        Assert.Equal(0, original.CloseAttempts);
        Assert.Throws<ObjectDisposedException>(() => facade.LoadResource(10, 1));
    }

    /// <summary>An ordinary malformed resource remains eligible for existing fallback when retirement succeeds.</summary>
    [Fact]
    public void ReadFailureWithSuccessfulCloseRetainsOrdinaryFallback()
    {
        var expected = new InvalidDataException("malformed palette");
        var module = new ResourceRetirementTestContainer(() => throw expected);

        var failure = Assert.Throws<InvalidDataException>(() =>
            ResourceContainer.ReadOwned(module, captured => captured.LoadResource(10, 1)));

        Assert.Same(expected, failure);
        Assert.False(ResourceContainer.HasPendingRetirement(failure));
        Assert.True(module.Closed);
        Assert.Equal(1, module.CloseAttempts);
    }

    /// <summary>Read failure or cancellation remains primary when closing also fails, with an exact retryable module.</summary>
    /// <param name="canceled">Whether the primary failure carries the original cancellation token.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void PrimaryFailureSurvivesFailedCloseAndOwnerCanRetry(bool canceled)
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();
        Exception expected = canceled ? new OperationCanceledException(cancellation.Token)
            : new InvalidDataException("malformed palette");
        var cleanup = new IOException("captured module close failed");
        var module = new ResourceRetirementTestContainer(() => throw expected,
            attempt => { if (attempt == 1) throw cleanup; });

        var failure = Record.Exception(() => ResourceContainer.ReadOwned(module, captured => captured.LoadResource(10, 1)));

        Assert.NotNull(failure);
        Assert.Same(expected, failure);
        Assert.Same(cleanup, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
        Assert.Same(module, failure.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.True(ResourceContainer.HasPendingRetirement(failure));
        Assert.False(module.Closed);
        Assert.Equal(1, module.CloseAttempts);
        if (canceled) Assert.Equal(cancellation.Token, Assert.IsType<OperationCanceledException>(failure).CancellationToken);

        Assert.IsAssignableFrom<IDisposable>(failure.Data[ResourceContainer.InputRetirementDataKey]).Dispose();

        Assert.True(module.Closed);
        Assert.Equal(2, module.CloseAttempts);
        Assert.Equal(1, module.ReadCalls);
    }

    /// <summary>Failed close after a successful read stops fallback and publication without retrying disposal implicitly.</summary>
    [Fact]
    public void SuccessfulReadCannotHideCloseFailureAsMissingResource()
    {
        var expected = new IOException("captured module close failed");
        var module = new ResourceRetirementTestContainer(() => [1, 2, 3],
            attempt => { if (attempt == 1) throw expected; });

        var failure = Assert.Throws<IOException>(() =>
            ResourceContainer.ReadOwned(module, captured => captured.LoadResource(10, 1)));

        Assert.Same(expected, failure);
        Assert.True(ResourceContainer.HasPendingRetirement(failure));
        Assert.Same(module, failure.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.False(module.Closed);
        Assert.Equal(1, module.ReadCalls);
        Assert.Equal(1, module.CloseAttempts);
        module.Dispose();
        Assert.True(module.Closed);
        Assert.Equal(2, module.CloseAttempts);
    }

    /// <summary>A close failure's earlier retained owner remains first in the existing ordered retry mechanism.</summary>
    [Fact]
    public async Task CloseFailurePreservesExistingRetirementOwner()
    {
        var order = new List<string>();
        var earlier = new ResourceRetirementTestContainer(() => [], _ => order.Add("earlier"));
        var expected = new IOException("outer module close failed");
        expected.Data[ResourceContainer.InputRetirementDataKey] = earlier;
        var module = new ResourceRetirementTestContainer(() => [5], attempt =>
        {
            if (attempt == 1) throw expected;
            order.Add("module");
        });

        var failure = Assert.Throws<IOException>(() =>
            ResourceContainer.ReadOwned(module, captured => captured.LoadResource(10, 1)));
        var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(failure.Data[ResourceContainer.InputRetirementDataKey]);
        await retirement.DisposeAsync();
        await retirement.DisposeAsync();

        Assert.Same(expected, failure);
        Assert.Equal(new[] { "earlier", "module" }, order);
        Assert.Equal(1, earlier.CloseAttempts);
        Assert.Equal(2, module.CloseAttempts);
    }
}
