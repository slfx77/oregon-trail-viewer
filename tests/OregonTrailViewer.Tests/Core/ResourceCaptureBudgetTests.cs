using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks aggregate payload admission through actual compact captures and PE/NE readers.</summary>
public sealed class ResourceCaptureBudgetTests
{
    /// <summary>Both module readers spill a second capture when the first consumes the shared allowance.</summary>
    /// <param name="pe">Selects PE rather than NE resource parsing.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void ModuleCapturesShareAllowanceWithoutChangingBytes(bool pe)
    {
        var token = TestContext.Current.CancellationToken;
        byte[] payload = [1, 2, 3, 4, 5, 6, 7, 8];
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(1), pe ? (ushort)0x409 : null);
        var image = pe ? PeFixtures.Build([(entry, payload)])
            : NeFixtures.BuildMinimalNe(0, [new NeFixtures.ResourceSpec(10, 1, payload)]);
        using var input = new MemoryStream(image, writable: false);
        var budget = new ResourceCaptureBudget(8);
        using IResourceContainer first = pe ? PeResources.PeModule.Parse(input, budget, token)
            : NeResources.NeModule.Parse(input, "first.ne", budget, token);
        Assert.Equal(8, budget.ReservedBytes);
        using IResourceContainer second = pe ? PeResources.PeModule.Parse(input, budget, token)
            : NeResources.NeModule.Parse(input, "second.ne", budget, token);
        Assert.Equal(8, budget.ReservedBytes);
        Array.Fill(image, (byte)0);
        Assert.Equal(payload, first.LoadResourceBytesById(entry));
        Assert.Equal(payload, second.LoadResourceBytesById(entry));
        first.Dispose();
        Assert.Equal(0, budget.ReservedBytes);
        Assert.Equal(payload, second.LoadResourceBytesById(entry));
    }

    /// <summary>Only the union of overlapping ranges consumes allowance, and completed stores refund it.</summary>
    [Fact]
    public void CompactUnionControlsMemoryAdmission()
    {
        var token = TestContext.Current.CancellationToken;
        using var input = new MemoryStream(new byte[] { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 });
        var budget = new ResourceCaptureBudget(6);
        using var first = ResourcePayloadStore.Capture(input, [(2L, 4L), (4L, 4L)], budget, token);
        Assert.Equal(6, first.StoredLength);
        Assert.Equal(6, budget.ReservedBytes);
        using var spilled = ResourcePayloadStore.Capture(input, [(2L, 6L)], budget, token);
        Assert.Equal(6, budget.ReservedBytes);
        Assert.Equal(new byte[] { 2, 3, 4, 5, 6, 7 }, spilled.Read(2, 6));
        first.Dispose();
        first.Dispose();
        Assert.Equal(0, budget.ReservedBytes);
        using var reused = ResourcePayloadStore.Capture(input, [(2L, 6L)], budget, token);
        Assert.Equal(6, budget.ReservedBytes);
    }

    /// <summary>A short borrowed input cannot consume capacity after its failed capture.</summary>
    [Fact]
    public void FailedCaptureRefundsItsReservation()
    {
        var token = TestContext.Current.CancellationToken;
        var budget = new ResourceCaptureBudget(8);
        using var truncated = new ResourceCaptureTestStream(8) { ReadableLength = 3 };
        Assert.Throws<EndOfStreamException>(() => ResourcePayloadStore.Capture(truncated, [(0L, 8L)], budget, token));
        Assert.Equal(0, budget.ReservedBytes);
        Assert.True(truncated.CanRead);
        using var complete = new MemoryStream(new byte[8]);
        using var captured = ResourcePayloadStore.Capture(complete, [(0L, 8L)], budget, token);
        Assert.Equal(8, budget.ReservedBytes);
    }
}
