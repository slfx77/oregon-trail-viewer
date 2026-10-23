// SPDX-License-Identifier: 0BSD
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks that failed original and captured owners remain in the existing ordered retry mechanism.</summary>
public sealed class ResourceInputCleanupTests
{
    /// <summary>A single failed cleanup retains its original diagnostic and exact synchronous owner.</summary>
    [Fact]
    public void SingleFailureRetainsExactOwnerAndDiagnostic()
    {
        var failure = new IOException("original read failure");
        var cleanup = new IOException("original close failure");
        var attempts = 0;
        var owner = new AuditInputTestStream([], () => { if (++attempts == 1) throw cleanup; });

        ResourceContainer.RetireFailedInput(owner, failure);

        Assert.Same(cleanup, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
        Assert.Same(owner, failure.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.True(ResourceContainer.HasPendingRetirement(failure));
        owner.Dispose();
        Assert.Equal(2, attempts);
    }

    /// <summary>Two failed owners retry in original order without losing the earlier owner or either diagnostic.</summary>
    [Fact]
    public async Task MultipleFailuresKeepOrderedRetryOwners()
    {
        var failure = new IOException("original preparation failure");
        var firstError = new IOException("captured input close failure");
        var secondError = new IOException("original input close failure");
        var firstAttempts = 0;
        var secondAttempts = 0;
        var order = new List<string>();
        var first = new AuditInputTestStream([], () =>
        {
            order.Add("first");
            if (++firstAttempts == 1) throw firstError;
        });
        var second = new AuditInputTestStream([], () =>
        {
            order.Add("second");
            if (++secondAttempts == 1) throw secondError;
        });

        ResourceContainer.RetireFailedInput(first, failure);
        ResourceContainer.RetireFailedInput(second, failure);

        var errors = Assert.IsType<AggregateException>(failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
        Assert.Equal(new Exception[] { firstError, secondError }, errors.InnerExceptions);
        var retirement = Assert.IsAssignableFrom<IAsyncDisposable>(failure.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.True(ResourceContainer.HasPendingRetirement(failure));
        await retirement.DisposeAsync();
        await retirement.DisposeAsync();
        Assert.Collection(order,
            value => Assert.Equal("first", value),
            value => Assert.Equal("second", value),
            value => Assert.Equal("first", value),
            value => Assert.Equal("second", value));
        Assert.Equal(2, firstAttempts);
        Assert.Equal(2, secondAttempts);
    }

    /// <summary>Repeated cleanup failure on the same owner cannot duplicate its later successful release.</summary>
    [Fact]
    public void RepeatedFailureRetainsOneOriginalOwner()
    {
        var failure = new IOException("original failure");
        var attempts = 0;
        var owner = new AuditInputTestStream([], () => { if (++attempts <= 2) throw new IOException("close failed"); });

        ResourceContainer.RetireFailedInput(owner, failure);
        ResourceContainer.RetireFailedInput(owner, failure);

        Assert.Same(owner, failure.Data[ResourceContainer.InputRetirementDataKey]);
        owner.Dispose();
        Assert.Equal(3, attempts);
    }
}
