// SPDX-License-Identifier: 0BSD
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks failure precedence and retry ownership before captured resource results are published.</summary>
public sealed class ResourceModuleRetirementTests
{
    private static readonly string[] BorrowedCatalogOrder = ["size", "returned"];
    private static readonly string[] OwnedCatalogOrder = ["size", "close", "returned"];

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

    /// <summary>The catalog's real enumeration boundary preserves primary metadata failure or cancellation when close also fails.</summary>
    /// <param name="canceled">Whether cancellation occurs before reading the next entry's extent.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void CatalogEnumerationFailureKeepsExactRetirementOwner(bool canceled)
    {
        var token = canceled ? new CancellationToken(true) : TestContext.Current.CancellationToken;
        var readFailure = new InvalidDataException("catalog resource extent failed");
        var cleanup = new IOException("catalog module close failed");
        using var module = new ResourceRetirementTestContainer(() => throw readFailure,
            attempt =>
            {
                if (attempt == 1)
                {
                    throw cleanup;
                }
            });
        var root = Path.Combine(Path.GetTempPath(), "OtvCatalog");
        var file = Path.Combine(root, "module.dll");
        var earlier = new AssetCatalogEntry("earlier", "earlier.bin", "File", 1, null, file, null);
        var output = new List<AssetCatalogEntry> { earlier };

        var failure = Record.Exception(() => AssetCatalog.AppendModuleEntries(module, root, file, "module.dll",
            new Dictionary<string, ScanNode>(StringComparer.Ordinal), output, token));

        Assert.NotNull(failure);
        if (canceled)
        {
            Assert.Equal(token, Assert.IsType<OperationCanceledException>(failure).CancellationToken);
        }
        else
        {
            Assert.Same(readFailure, failure);
        }
        Assert.Same(cleanup, failure.Data[ResourceContainer.InputCleanupFailureDataKey]);
        Assert.Same(module, failure.Data[ResourceContainer.InputRetirementDataKey]);
        Assert.Equal(canceled ? 0 : 1, module.ReadCalls);
        Assert.Equal(1, module.CloseAttempts);
        Assert.False(module.Closed);
        Assert.Same(earlier, Assert.Single(output));

        Assert.IsAssignableFrom<IDisposable>(failure.Data[ResourceContainer.InputRetirementDataKey]).Dispose();
        Assert.True(module.Closed);
        Assert.Equal(2, module.CloseAttempts);
    }

    /// <summary>Catalog insertion preserves prior entries and node identity while retiring only the transferred ownership.</summary>
    /// <param name="borrowed">Whether the catalog receives a source-session facade instead of the original module.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void CatalogEnumerationPreservesAppendOrderAndBorrowedSource(bool borrowed)
    {
        var order = new List<string>();
        using var original = new ResourceRetirementTestContainer(() =>
        {
            order.Add("size");
            return [3, 5, 8];
        }, _ => order.Add("close"));
        using IResourceContainer? borrowedModule = borrowed ? new BorrowedResourceContainer(original) : null;
        var module = borrowedModule ?? original;
        var root = Path.Combine(Path.GetTempPath(), "OtvCatalog");
        var file = Path.Combine(root, "module.dll");
        const string id = "module.dll#type=id:000a&name=id:0001&language=none";
        var node = new ScanNode(NodeKind.RcDataText, "original text", file);
        var earlier = new AssetCatalogEntry("earlier", "earlier.bin", "File", 1, null, file, null);
        var output = new List<AssetCatalogEntry> { earlier };

        AssetCatalog.AppendModuleEntries(module, root, file, "module.dll",
            new Dictionary<string, ScanNode>(StringComparer.Ordinal) { [id] = node }, output,
            TestContext.Current.CancellationToken);
        order.Add("returned");

        Assert.Equal(borrowed ? BorrowedCatalogOrder : OwnedCatalogOrder, order);
        Assert.Collection(output,
            entry => Assert.Same(earlier, entry),
            entry =>
            {
                Assert.Equal(id, entry.Id);
                Assert.Equal("module.dll", entry.RelativePath);
                Assert.Equal("RcDataText", entry.Kind);
                Assert.Equal(3, entry.SizeBytes);
                Assert.Equal(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(1)), entry.Resource);
                Assert.Equal(file, entry.SourcePath);
                Assert.Same(node, entry.ConvertibleNode);
            });
        Assert.Equal(borrowed ? 0 : 1, original.CloseAttempts);
        Assert.Equal(!borrowed, original.Closed);
        Assert.Throws<ObjectDisposedException>(() => module.LoadResource(10, 1));
    }
}
