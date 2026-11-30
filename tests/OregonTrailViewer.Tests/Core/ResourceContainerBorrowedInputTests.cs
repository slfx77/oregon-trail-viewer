// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks borrowed format admission and independent capture through the existing PE/NE loaders.</summary>
public sealed class ResourceContainerBorrowedInputTests
{
    /// <summary>A fragmented original keeps its cursor and lifetime while the returned payload owns an independent copy.</summary>
    /// <param name="pe">Whether to use PE language identities instead of NE sector ranges.</param>
    /// <param name="fragmentBytes">The largest physical read fragment supplied by the source.</param>
    [Theory]
    [InlineData(false, 1)]
    [InlineData(false, 3)]
    [InlineData(false, 64)]
    [InlineData(true, 1)]
    [InlineData(true, 3)]
    [InlineData(true, 64)]
    public void ProbeAndCaptureKeepBorrowedCursorAndIndependentPayload(bool pe, int fragmentBytes)
    {
        byte[] payload = [7, 8, 9];
        var image = pe ? PeFixtures.Build([(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7)), payload)])
            : NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(10, 7, payload)]);
        using var input = new ResourceCaptureTestStream(image.Length, (0, image))
        {
            FragmentBytes = fragmentBytes,
            Position = 17
        };
        var token = TestContext.Current.CancellationToken;

        var format = ResourceContainer.DetectFormat(input, token);
        using (var module = ResourceContainer.Load(input, "unused-path.bin", format!.Value, token))
        {
            Assert.Equal(pe ? ContainerFormat.Pe : ContainerFormat.Ne, format);
            Assert.Equal(17, input.Position);
            Assert.True(input.CanRead);
            image.AsSpan().Clear();
            Assert.Equal(payload, module.LoadResource(10, 7)[..payload.Length]);
        }
        Assert.Equal(17, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Pre-cancellation publishes the original token and performs no source read or retirement.</summary>
    [Fact]
    public void PreCancellationDoesNotReadOrCloseInput()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();
        using var input = new ResourceCaptureTestStream(0x120, (0, NeMetadataFixture.Headers())) { Position = 11 };

        var probe = Assert.Throws<OperationCanceledException>(() => ResourceContainer.DetectFormat(input, cancellation.Token));
        var capture = Assert.Throws<OperationCanceledException>(() => ResourceContainer.Load(input, "original.ne", ContainerFormat.Ne, cancellation.Token));

        Assert.Equal(cancellation.Token, probe.CancellationToken);
        Assert.Equal(cancellation.Token, capture.CancellationToken);
        Assert.Equal(0, input.BytesRead);
        Assert.Equal(11, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>The strict stream probe preserves operational failures rather than classifying them as unsupported format.</summary>
    [Fact]
    public void ProbeRetainsOriginalIoFailureAndBorrowedPosition()
    {
        var expected = new IOException("original admitted read failure");
        using var source = new MemoryStream(NeMetadataFixture.Headers(), writable: false) { Position = 13 };
        using var input = new ResourceReadTestStream(source, (_, _) => throw expected);

        var failure = Assert.Throws<IOException>(() => ResourceContainer.DetectFormat(input, TestContext.Current.CancellationToken));

        Assert.Same(expected, failure);
        Assert.Equal(13, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Cancellation during the strict probe retains its original token and borrowed ownership.</summary>
    [Fact]
    public void ProbeCancellationDuringReadKeepsOriginalTokenAndPosition()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var source = new MemoryStream(NeMetadataFixture.Headers(), writable: false) { Position = 15 };
        using var input = new ResourceReadTestStream(source, (_, _) => cancellation.Cancel());

        var failure = Assert.Throws<OperationCanceledException>(() => ResourceContainer.DetectFormat(input, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(15, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Capture failure cannot retire the borrowed original or replace its I/O exception.</summary>
    [Fact]
    public void CaptureRetainsOriginalPayloadFailureAndBorrowedPosition()
    {
        var expected = new IOException("original payload read failure");
        var image = new byte[0x4050];
        NeMetadataFixture.Headers().CopyTo(image, 0);
        using var source = new MemoryStream(image, writable: false) { Position = 19 };
        using var input = new ResourceReadTestStream(source, (offset, _) =>
        {
            if (offset >= 0x1000) throw expected;
        });

        var failure = Assert.Throws<IOException>(() => ResourceContainer.Load(input, "original.ne", ContainerFormat.Ne,
            TestContext.Current.CancellationToken));

        Assert.Same(expected, failure);
        Assert.Equal(19, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Unknown or incomplete signatures are refused without out-of-range reads or ownership changes.</summary>
    /// <param name="defect">The independently damaged signature field.</param>
    [Theory]
    [InlineData("short")]
    [InlineData("mz")]
    [InlineData("zero-offset")]
    [InlineData("huge-offset")]
    [InlineData("signature")]
    public void InvalidSignatureReturnsNullAndKeepsBorrowedInput(string defect)
    {
        var bytes = NeMetadataFixture.Headers();
        switch (defect)
        {
            case "short": bytes = bytes[..0x3F]; break;
            case "mz": bytes[0] = 0; break;
            case "zero-offset": BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C), 0); break;
            case "huge-offset": BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(0x3C), int.MaxValue); break;
            case "signature": bytes[0x40] = 0; break;
            default: throw new ArgumentOutOfRangeException(nameof(defect));
        }
        using var input = new MemoryStream(bytes, writable: false) { Position = 9 };

        Assert.Null(ResourceContainer.DetectFormat(input, TestContext.Current.CancellationToken));

        Assert.Equal(9, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>A two-byte NE signature is probe metadata, not a certificate of complete-header validity.</summary>
    [Fact]
    public void ShortNeSignatureStillRequiresCompleteHeaderForCapture()
    {
        using var input = new MemoryStream(NeMetadataFixture.Headers()[..0x42], writable: false) { Position = 7 };

        Assert.Equal(ContainerFormat.Ne, ResourceContainer.DetectFormat(input, TestContext.Current.CancellationToken));
        Assert.Throws<InvalidDataException>(() => ResourceContainer.Load(input, "short.ne", ContainerFormat.Ne,
            TestContext.Current.CancellationToken));

        Assert.Equal(7, input.Position);
        Assert.True(input.CanRead);
    }
}
