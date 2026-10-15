// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises borrowed DLS stream parsing through real model readers and the existing SoundFont writer.</summary>
public sealed class DlsInputStreamTests
{
    /// <summary>Fragmented reads honor the current-position range and preserve the original sample, region and SoundFont results.</summary>
    [Fact]
    public async Task FragmentedRemainingRangeMatchesMemoryModelAndSoundFont()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var expected = DownloadableSounds.Parse(bytes, token);
        const long offset = 13;
        using var source = new ResourceCaptureTestStream(offset + bytes.Length, (offset, bytes))
        {
            FragmentBytes = 3,
            Position = offset
        };

        var actual = DownloadableSounds.Parse(source, token);

        Assert.Equal(offset, source.Position);
        Assert.True(source.CanRead);
        var sample = Assert.Single(actual.Samples);
        Assert.Equal(44100, sample.SampleRate);
        Assert.Equal(2, sample.BytesPerSample);
        Assert.Equal(expected.Samples[0].SampleData.ToArray(), sample.SampleData.ToArray());
        Assert.Equal(60, sample.WaveSample.UnityNote);
        Assert.Single(sample.WaveSample.Loops);
        var region = Assert.Single(Assert.Single(actual.Instruments).Regions);
        Assert.Equal(new Range8Bit(0, 127), region.KeyRange);
        Assert.Equal(new Range8Bit(0, 127), region.VelocityRange);
        Assert.Equal(0, region.WaveLink.TableIndex);
        Assert.Equal(ConvertToSoundFont(expected, token), ConvertToSoundFont(actual, token));
    }

    /// <summary>All model-required payloads are independently owned before the borrowed source closes or its original bytes change.</summary>
    [Fact]
    public async Task ParsedModelSurvivesSourceClosureAndOriginalByteMutation()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var expected = DownloadableSounds.Parse(bytes, token);
        var expectedSamples = Assert.Single(expected.Samples).SampleData.ToArray();
        var expectedSoundFont = ConvertToSoundFont(expected, token);
        DownloadableSounds actual;
        await using (var source = new MemoryStream(bytes, writable: false))
        {
            actual = DownloadableSounds.Parse(source, token);
            Assert.True(source.CanRead);
            Assert.Equal(0L, source.Position);
        }
        Array.Fill(bytes, (byte)0);

        Assert.Equal(expectedSamples, Assert.Single(actual.Samples).SampleData.ToArray());
        Assert.Single(Assert.Single(actual.Instruments).Regions);
        Assert.Equal(expectedSoundFont, ConvertToSoundFont(actual, token));
    }

    /// <summary>Large ignored payloads are skipped while a required large leaf is read through bounded windows.</summary>
    [Fact]
    public async Task SparseIgnoredChunkDoesNotMaterializeBankAndRequiredLeafReadsStayBounded()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        const int ignoredLength = 32 * 1024 * 1024;
        const int metadataLength = 192 * 1024;
        var info = new byte[20 + metadataLength];
        "LIST"u8.CopyTo(info);
        BinaryPrimitives.WriteUInt32LittleEndian(info.AsSpan(4), (uint)(info.Length - 8));
        "INFOINAM"u8.CopyTo(info.AsSpan(8));
        BinaryPrimitives.WriteUInt32LittleEndian(info.AsSpan(16), metadataLength);
        "Streamed bank"u8.CopyTo(info.AsSpan(20));
        var tail = new byte[info.Length + bytes.Length - 12];
        info.CopyTo(tail, 0);
        bytes.AsSpan(12).CopyTo(tail.AsSpan(info.Length));
        var tailOffset = 20L + ignoredLength;
        var header = new byte[20];
        bytes.AsSpan(0, 12).CopyTo(header);
        BinaryPrimitives.WriteUInt32LittleEndian(header.AsSpan(4), checked((uint)(tailOffset + tail.Length - 8)));
        "JUNK"u8.CopyTo(header.AsSpan(12));
        BinaryPrimitives.WriteUInt32LittleEndian(header.AsSpan(16), ignoredLength);
        using var source = new ResourceCaptureTestStream(tailOffset + tail.Length, (0, header), (tailOffset, tail))
        {
            FragmentBytes = 64 * 1024,
            ReadBudget = tail.Length + 4096
        };

        var actual = DownloadableSounds.Parse(source, token);

        Assert.Equal("Streamed bank", actual.Name);
        Assert.Equal(64 * 1024, source.MaximumRequested);
        Assert.InRange(source.BytesRead, metadataLength, tail.Length + 4096L);
        Assert.Equal(0L, source.Position);
        Assert.True(source.CanRead);
        var expected = DownloadableSounds.Parse(bytes, token);
        expected.Name = "Streamed bank";
        Assert.Equal(ConvertToSoundFont(expected, token), ConvertToSoundFont(actual, token));
    }

    /// <summary>Requested cancellation wins before any borrowed input read or cursor movement.</summary>
    [Fact]
    public async Task PreCancellationDoesNotReadOrMoveBorrowedSource()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        using var source = new ResourceCaptureTestStream(100) { Position = 7 };

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => DownloadableSounds.Parse(source, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(0L, source.BytesRead);
        Assert.Equal(7L, source.Position);
        Assert.True(source.CanRead);
    }

    /// <summary>Cancellation requested after a real chunk read retains its token, restores the cursor and leaves input retryable.</summary>
    [Fact]
    public async Task CancellationDuringReadPreservesTokenAndRestoresBorrowedSource()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        Task? cancellationRequest = null;
        using var source = new ResourceReadTestStream(new MemoryStream(bytes, writable: false), (offset, count) =>
        {
            if (offset >= 12 && count > 0 && cancellationRequest is null)
            {
                cancellationRequest = cancellation.CancelAsync();
            }
        });

        var failure = Assert.ThrowsAny<OperationCanceledException>(() => DownloadableSounds.Parse(source, cancellation.Token));

        Assert.NotNull(cancellationRequest);
        await cancellationRequest;
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.True(source.ReadCalls >= 2);
        Assert.True(source.CanRead);
        Assert.Equal(0L, source.Position);
        var retry = DownloadableSounds.Parse(source, token);
        Assert.Equal(ConvertToSoundFont(DownloadableSounds.Parse(bytes, token), token), ConvertToSoundFont(retry, token));
    }

    /// <summary>An original read exception escapes unchanged without closing or consuming the caller's retryable range.</summary>
    [Fact]
    public async Task OriginalReadFailurePreservesIdentityAndBorrowedSourceForRetry()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var original = new IOException("Original bank read failed.");
        var injected = false;
        using var source = new ResourceReadTestStream(new MemoryStream(bytes, writable: false), (offset, count) =>
        {
            if (offset >= 12 && count > 0 && !injected)
            {
                injected = true;
                throw original;
            }
        });

        var failure = Assert.Throws<IOException>(() => DownloadableSounds.Parse(source, token));

        Assert.Same(original, failure);
        Assert.True(source.CanRead);
        Assert.Equal(0L, source.Position);
        var retry = DownloadableSounds.Parse(source, token);
        Assert.Equal(ConvertToSoundFont(DownloadableSounds.Parse(bytes, token), token), ConvertToSoundFont(retry, token));
    }

    /// <summary>The first required chunk still wins over a malformed later duplicate, and a short RIFF tail stays tolerated.</summary>
    [Fact]
    public async Task DuplicateRequiredChunkAndShortTailPreserveOriginalFirstOccurrencePolicy()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var withTail = new byte[bytes.Length + 11];
        bytes.CopyTo(withTail, 0);
        "colh"u8.CopyTo(withTail.AsSpan(bytes.Length));
        withTail[^3] = 0xAA;
        withTail[^2] = 0xBB;
        withTail[^1] = 0xCC;
        BinaryPrimitives.WriteUInt32LittleEndian(withTail.AsSpan(4), (uint)(withTail.Length - 8));
        using var source = new ResourceCaptureTestStream(withTail.Length, (0, withTail));

        var actual = DownloadableSounds.Parse(source, token);
        var expected = DownloadableSounds.Parse(withTail, token);

        Assert.Single(actual.Samples);
        Assert.Single(actual.Instruments);
        Assert.Equal(ConvertToSoundFont(DownloadableSounds.Parse(bytes, token), token), ConvertToSoundFont(expected, token));
        Assert.Equal(ConvertToSoundFont(expected, token), ConvertToSoundFont(actual, token));
        Assert.True(source.CanRead);
        Assert.Equal(0L, source.Position);
    }

    /// <summary>A complete malformed header retains the memory parser's error and restores the borrowed source before publication.</summary>
    [Fact]
    public async Task MalformedChunkRetainsOriginalErrorWithoutClosingSource()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var malformed = new byte[bytes.Length + 10];
        bytes.CopyTo(malformed, 0);
        "JUNK"u8.CopyTo(malformed.AsSpan(bytes.Length));
        BinaryPrimitives.WriteUInt32LittleEndian(malformed.AsSpan(bytes.Length + 4), 20);
        BinaryPrimitives.WriteUInt32LittleEndian(malformed.AsSpan(4), (uint)(malformed.Length - 8));
        using var source = new ResourceCaptureTestStream(malformed.Length, (0, malformed));
        var expected = Assert.Throws<InvalidDataException>(() => DownloadableSounds.Parse(malformed, token));

        var failure = Assert.Throws<InvalidDataException>(() => DownloadableSounds.Parse(source, token));

        Assert.Equal(expected.Message, failure.Message);
        Assert.Contains("claims 20 bytes but only 2 remain", failure.Message, StringComparison.Ordinal);
        Assert.True(source.CanRead);
        Assert.Equal(0L, source.Position);
    }

    /// <summary>Serializes a parsed model through the existing token-aware SoundFont output API.</summary>
    /// <param name="bank">The independently parsed model being compared.</param>
    /// <param name="cancellationToken">The test's cancellation token for conversion and serialization.</param>
    /// <returns>The complete small fixture output used only as a parity oracle for the new input route.</returns>
    private static byte[] ConvertToSoundFont(DownloadableSounds bank, CancellationToken cancellationToken)
    {
        using var output = new MemoryStream();
        DlsToSf2Converter.Convert(bank, output, cancellationToken);
        return output.ToArray();
    }
}
