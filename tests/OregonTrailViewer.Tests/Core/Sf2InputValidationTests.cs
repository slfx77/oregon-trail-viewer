// SPDX-License-Identifier: 0BSD

using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core.Playback;
using OregonTrailViewer.Core.Sf2;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Rejects hostile SF2 extents using only bounded headers before the allocating SoundFont parser can run.</summary>
public sealed class Sf2InputValidationTests
{
    /// <summary>The minimal writer fixture's leaf identifiers, independent of admission implementation.</summary>
    private static readonly string[] LeafIdentifiers =
        ["ifil", "isng", "INAM", "ISFT", "smpl", "phdr", "pbag", "pmod", "pgen", "inst", "ibag", "imod", "igen", "shdr"];

    /// <summary>A complete generated bank is admitted without consuming payload, moving the caller's cursor or taking ownership.</summary>
    /// <param name="includeTrailingBytes">Whether unrelated physical bytes follow the declared RIFF extent.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void ValidBankOnlyReadsHeadersAndRestoresNonzeroPosition(bool includeTrailingBytes)
    {
        var bank = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        byte[] prefix = [7, 6, 5, 4, 3, 2, 1];
        var bytes = prefix.Concat(bank).Concat(includeTrailingBytes ? new byte[] { 0x80, 0xff, 0x15 } : []).ToArray();
        using var input = new Sf2HeaderProbeStream(bytes, Headers(bank, prefix.Length));
        input.Position = prefix.Length;

        Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken);

        Assert.Equal(prefix.Length, input.Position);
        Assert.True(input.CanRead);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
        Assert.True(input.BytesRead > 0);
    }

    /// <summary>Negative, huge or partial-record extents cannot authorize a payload allocation or read.</summary>
    /// <param name="identifier">The exact root, INFO list or original leaf to corrupt.</param>
    /// <param name="declaredSize">The hostile signed length or incomplete fixed-record size.</param>
    [Theory]
    [InlineData("RIFF", -1)]
    [InlineData("RIFF", int.MaxValue)]
    [InlineData("INFO", -1)]
    [InlineData("INFO", int.MaxValue)]
    [InlineData("smpl", -1)]
    [InlineData("smpl", int.MaxValue)]
    [InlineData("INAM", int.MaxValue)]
    [InlineData("phdr", int.MaxValue)]
    [InlineData("phdr", 37)]
    [InlineData("pbag", 3)]
    [InlineData("pmod", 9)]
    [InlineData("inst", 21)]
    [InlineData("shdr", 45)]
    public void HostileDeclaredSizesFailBeforePayloadReads(string identifier, int declaredSize)
    {
        AssertRejectedLeaf(identifier, declaredSize);
    }

    /// <summary>A child cannot borrow physically present bytes from beyond its encoded parent extent.</summary>
    /// <param name="parent">The declared root or LIST whose final child is cut short.</param>
    [Theory]
    [InlineData("RIFF")]
    [InlineData("INFO")]
    [InlineData("sdta")]
    [InlineData("pdta")]
    public void ChildCannotCrossParentEvenWhenPhysicalBytesExist(string parent)
    {
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        var headers = Headers(bytes);
        var firstChild = parent switch
        {
            "INFO" => "ifil",
            "sdta" => "smpl",
            "pdta" => "phdr",
            _ => "shdr"
        };
        var childHeader = HeaderOffset(bytes, firstChild);
        var childLength = BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(childHeader + 4));
        var parentHeader = HeaderOffset(bytes, parent);
        var shortened = childHeader + 8 + childLength - 1 - (parentHeader + 8);
        SetSize(bytes, parent, shortened);
        using var input = new Sf2HeaderProbeStream(bytes, headers);

        Assert.Throws<InvalidDataException>(() =>
            Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>The known INFO version must contain exactly its two UInt16 fields.</summary>
    /// <param name="declaredSize">A physically available but invalid fixed-field length.</param>
    [Theory]
    [InlineData(2)]
    [InlineData(6)]
    public void InfoVersionRejectsWrongFixedLength(int declaredSize)
    {
        AssertRejectedLeaf("ifil", declaredSize);
    }

    /// <summary>Sample payloads must contain complete signed sixteen-bit samples.</summary>
    [Fact]
    public void SamplePayloadRejectsOddByteLength()
    {
        AssertRejectedLeaf("smpl", 3);
    }

    /// <summary>Physical RIFF truncation preserves EOF while restoring a borrowed nonzero cursor.</summary>
    /// <param name="length">A physical prefix shorter than the complete twelve-byte RIFF header.</param>
    [Theory]
    [InlineData(0)]
    [InlineData(4)]
    [InlineData(11)]
    public void ShortRootHeaderPreservesEndOfStreamWithoutPayloadReads(int length)
    {
        ReadOnlySpan<byte> header = "RIFF\x04\0\0\0sfbk"u8;
        byte[] prefix = [0x81, 0x82, 0x83];
        var bytes = prefix.Concat(header[..length].ToArray()).ToArray();
        using var input = new Sf2HeaderProbeStream(bytes, [(prefix.Length, 12)]);
        input.Position = prefix.Length;

        Assert.Throws<EndOfStreamException>(() =>
            Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Equal(prefix.Length, input.Position);
        Assert.False(input.WasDisposed);
        Assert.Equal(0, input.PayloadReadAttempts);
        Assert.InRange(input.MaximumRead, 0, 12);
    }

    /// <summary>Physically present child headers cannot cross a smaller declared RIFF or LIST boundary.</summary>
    /// <param name="parent">The encoded parent whose body ends before its first complete child header.</param>
    /// <param name="size">The parent size retaining its type but not a complete child header.</param>
    [Theory]
    [InlineData("RIFF", 4)]
    [InlineData("INFO", 5)]
    public void HeaderOutsideDeclaredParentRemainsInvalidData(string parent, int size)
    {
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        var headers = Headers(bytes);
        SetSize(bytes, parent, size);
        using var input = new Sf2HeaderProbeStream(bytes, headers);

        Assert.Throws<InvalidDataException>(() =>
            Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>Pre-canceled admission retains the original token and does not inspect a single header.</summary>
    /// <returns>Completion after the test-owned cancellation callbacks drain.</returns>
    [Fact]
    public async Task PreCanceledValidationRetainsTokenPositionAndBorrowedOwnership()
    {
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await canceled.CancelAsync();
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        using var input = new Sf2HeaderProbeStream(bytes, Headers(bytes));

        var failure = Assert.Throws<OperationCanceledException>(() => Sf2InputValidation.Validate(input, canceled.Token));

        Assert.Equal(canceled.Token, failure.CancellationToken);
        Assert.Equal(0, input.ReadCalls);
        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
    }

    /// <summary>A canceled header walk stops before another read and restores the borrowed cursor.</summary>
    /// <returns>Completion after cancellation initiated by the real first header read drains.</returns>
    [Fact]
    public async Task CancellationBetweenHeadersRetainsTokenAndRestoresPosition()
    {
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        using var input = new Sf2HeaderProbeStream(bytes, Headers(bytes));
        Task? cancellation = null;
        input.AfterRead = stream =>
        {
            if (stream.BytesRead == 12) cancellation ??= canceled.CancelAsync();
        };

        var failure = Assert.Throws<OperationCanceledException>(() => Sf2InputValidation.Validate(input, canceled.Token));

        Assert.NotNull(cancellation);
        await cancellation;
        Assert.Equal(canceled.Token, failure.CancellationToken);
        Assert.Equal(12L, input.BytesRead);
        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>The real sound-bank entry validates small malformed extents before any SoundFont payload read.</summary>
    /// <param name="identifier">The literal malformed INFO, sample or preset record.</param>
    /// <param name="declaredSize">A small invalid extent that remains safe even if integration regresses.</param>
    [Theory]
    [InlineData("ifil", 2)]
    [InlineData("smpl", 3)]
    [InlineData("phdr", 37)]
    public void ActualSoundBankEntryRejectsMalformedInputBeforeDecoderPayloadReads(string identifier, int declaredSize)
    {
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        var headers = Headers(bytes);
        SetSize(bytes, identifier, declaredSize);
        using var input = new Sf2HeaderProbeStream(bytes, headers);

        Assert.Throws<InvalidDataException>(() =>
            MidiSoundBank.ReadSoundFont(input, TestContext.Current.CancellationToken));

        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>Failure restores an actual prefixed cursor rather than incorrectly rewinding the whole physical stream.</summary>
    [Fact]
    public void MalformedBankRestoresNonzeroStartingPosition()
    {
        var bank = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        var headers = Headers(bank, 5);
        SetSize(bank, "smpl", int.MaxValue);
        byte[] prefix = [0x81, 0x82, 0x83, 0x84, 0x85];
        using var input = new Sf2HeaderProbeStream(prefix.Concat(bank).ToArray(), headers);
        input.Position = prefix.Length;

        Assert.Throws<InvalidDataException>(() =>
            Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Equal(prefix.Length, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>Header I/O and physical EOF failures retain exact identity and restore the borrowed prefixed cursor.</summary>
    /// <param name="physicalEnd">Whether the read fails with physical EOF instead of another I/O failure.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void OriginalReadFailureRetainsIdentityPositionAndBorrowedOwnership(bool physicalEnd)
    {
        var bank = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        byte[] prefix = [0x91, 0x92, 0x93];
        IOException original = physicalEnd
            ? new EndOfStreamException("Original SF2 header EOF.")
            : new IOException("Original SF2 header read failure.");
        using var input = new Sf2HeaderProbeStream(prefix.Concat(bank).ToArray(), Headers(bank, prefix.Length));
        input.Position = prefix.Length;
        input.AfterRead = stream =>
        {
            if (stream.ReadCalls == 2) throw original;
        };

        var failure = physicalEnd
            ? Assert.Throws<EndOfStreamException>(() =>
                Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken))
            : Assert.Throws<IOException>(() =>
                Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Same(original, failure);
        Assert.Equal(prefix.Length, input.Position);
        Assert.Equal(2, input.ReadCalls);
        Assert.True(input.CanRead);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>Runs one small malformed leaf through the same actual validator and header-only guard.</summary>
    /// <param name="identifier">The independently selected existing leaf identifier.</param>
    /// <param name="declaredSize">The invalid small declared length.</param>
    private static void AssertRejectedLeaf(string identifier, int declaredSize)
    {
        var bytes = Sf2Writer.Write(Sf2StreamingFixture.Create("minimal"));
        var headers = Headers(bytes);
        SetSize(bytes, identifier, declaredSize);
        using var input = new Sf2HeaderProbeStream(bytes, headers);

        Assert.Throws<InvalidDataException>(() =>
            Sf2InputValidation.Validate(input, TestContext.Current.CancellationToken));

        Assert.Equal(0L, input.Position);
        Assert.False(input.WasDisposed);
        AssertHeaderOnly(input);
    }

    /// <summary>Verifies actual header-only I/O remains bounded independently of encoded payload sizes.</summary>
    /// <param name="input">The borrowed guard whose request counters were recorded by production code.</param>
    private static void AssertHeaderOnly(Sf2HeaderProbeStream input)
    {
        Assert.InRange(input.MaximumRead, 0, 12);
        Assert.Equal(0, input.PayloadReadAttempts);
        // RIFF(12), three LIST headers(12 each), and fourteen leaf headers(8 each).
        Assert.InRange(input.BytesRead, 0L, 160L);
    }

    /// <summary>Admits only literal known headers in the independently generated minimal fixture.</summary>
    /// <param name="bytes">The original unmodified bank emitted by the existing writer.</param>
    /// <param name="prefixLength">The caller-owned physical bytes preceding the RIFF header.</param>
    /// <returns>Exact absolute header ranges; no payload byte is included.</returns>
    private static (long Start, int Length)[] Headers(byte[] bytes, int prefixLength = 0)
    {
        var ranges = new List<(long Start, int Length)> { (prefixLength, 12) };
        foreach (var identifier in new[] { "INFO", "sdta", "pdta" })
            ranges.Add((prefixLength + HeaderOffset(bytes, identifier), 12));
        foreach (var identifier in LeafIdentifiers)
            ranges.Add((prefixLength + HeaderOffset(bytes, identifier), 8));
        return ranges.ToArray();
    }

    /// <summary>Finds a literal identifier in the tiny known fixture without trusting a mutated chunk length.</summary>
    /// <param name="bytes">The independently generated original minimal fixture.</param>
    /// <param name="identifier">A literal RIFF, LIST type or leaf identifier unique within this fixture.</param>
    /// <returns>The first byte of that original chunk header.</returns>
    private static int HeaderOffset(byte[] bytes, string identifier)
    {
        var offset = bytes.AsSpan().IndexOf(Encoding.ASCII.GetBytes(identifier));
        Assert.True(offset >= 0, "The original minimal fixture must contain its literal header.");
        return identifier is "INFO" or "sdta" or "pdta" ? offset - 8 : offset;
    }

    /// <summary>Changes only an encoded signed length while retaining the complete tiny physical payload.</summary>
    /// <param name="bytes">The independently owned original bank bytes.</param>
    /// <param name="identifier">The exact original root, LIST or leaf to mutate.</param>
    /// <param name="size">The independently specified malformed extent.</param>
    private static void SetSize(byte[] bytes, string identifier, int size) =>
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(HeaderOffset(bytes, identifier) + 4), size);
}
