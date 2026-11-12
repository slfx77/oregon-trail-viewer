using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks cancellation at actual borrowed-memory boundaries without timing assumptions or parser test hooks.</summary>
/// <remarks>These cases do not simulate asynchronous cancellation inside one already acquired span.</remarks>
public sealed class DlsCancellationTests
{
    /// <summary>Pre-cancellation prevents memory access and wins before the file loader can attempt a missing source.</summary>
    [Fact]
    public void PreCanceledParseAndLoadDoNotReadInput()
    {
        using var fixture = new MidiBatchBankFixture(useDls: true);
        using var memory = new CancelingDlsMemory([]);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();

        var parseFailure = Assert.ThrowsAny<OperationCanceledException>(() => DownloadableSounds.Parse(memory.View, cancellation.Token));
        var loadFailure = Assert.ThrowsAny<OperationCanceledException>(() =>
            DownloadableSounds.Load(Path.Combine(fixture.Root, "missing.dls"), cancellation.Token));

        Assert.Equal(cancellation.Token, parseFailure.CancellationToken);
        Assert.Equal(cancellation.Token, loadFailure.CancellationToken);
        Assert.Equal(0, memory.SpanReads);
        Assert.False(memory.WasDisposed);
    }

    /// <summary>Every observed top-level or nested memory boundary propagates cancellation, and the original source remains retryable.</summary>
    [Fact]
    public async Task FullParseCancelsAcrossBorrowedMemoryWalkAndRetriesWithOriginalBytes()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
#pragma warning disable xUnit1051 // Deliberately compares the original tokenless wrapper with token-aware retry output.
        var expected = DlsToSf2Converter.Convert(DownloadableSounds.Parse(bytes));
#pragma warning restore xUnit1051
        using var memory = new CancelingDlsMemory(bytes);

        var parsed = AssertCancellationAtEachRead(memory, current => DownloadableSounds.Parse(memory.View, current));

        Assert.Single(parsed.Samples);
        Assert.Single(Assert.Single(parsed.Instruments).Regions);
        Assert.Single(parsed.Samples[0].WaveSample.Loops);
        Assert.Equal(expected, DlsToSf2Converter.Convert(parsed));
        Assert.Equal(expected, DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, token)));
        Assert.Equal(bytes, await File.ReadAllBytesAsync(fixture.BankPath, token));
        Assert.False(memory.WasDisposed);
    }

    /// <summary>Nested readers observe their own token while preserving complete records before permissive truncated tails.</summary>
    /// <param name="boundary">The region, loop or articulation parser exercised directly.</param>
    [Theory]
    [InlineData("region")]
    [InlineData("loop")]
    [InlineData("articulation")]
    public async Task NestedReadersCancelBeforePublishingAndRetainPermissiveRecords(string boundary)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var bank = DownloadableSounds.Parse(bytes, token);
        var loops = LoopPayload();
        var articulation = ArticulationPayload();
        var instrument = RiffChunk.ReadAll(bytes.AsMemory(12), token).FindList("lins", token)!.ReadListChildren(token)[0];
        var region = instrument.ReadListChildren(token).FindList("lrgn", token)!.ReadListChildren(token)[0];
        var payload = boundary switch
        {
            "loop" => loops,
            "articulation" => articulation,
            _ => region.Data.ToArray().Concat(Chunk("wsmp", loops)).Concat(Chunk("LIST", articulation)).ToArray()
        };
        using var memory = new CancelingDlsMemory(payload);
        object result = AssertCancellationAtEachRead<object>(memory, current => boundary switch
        {
            "loop" => DlsWaveSample.Read(new RiffChunk("wsmp", memory.View), current),
            "articulation" => DlsArticulation.ReadFrom([new RiffChunk("LIST", memory.View)], current),
            _ => DlsRegion.Read(bank.Samples, new RiffChunk("LIST", memory.View), current)!
        });

        if (result is DlsRegion actualRegion)
        {
            Assert.Equal(new Range8Bit(0, 127), actualRegion.KeyRange);
            Assert.Equal(new Range8Bit(0, 127), actualRegion.VelocityRange);
            Assert.Equal(0, actualRegion.WaveLink.TableIndex);
            AssertLoops(actualRegion.WaveSample);
            AssertConnections(actualRegion.Articulation);
        }
        else if (result is DlsWaveSample actualLoops) AssertLoops(actualLoops);
        else AssertConnections(Assert.IsType<DlsArticulation>(result));
        Assert.False(memory.WasDisposed);
    }

    /// <summary>Uncanceled overloads retain ignored RIFF tails, mismatched counts and existing malformed-chunk errors.</summary>
    [Fact]
    public async Task ExistingMalformedErrorsAndPermissiveTailsRemainUnchanged()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: true);
        var original = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var expected = DlsToSf2Converter.Convert(DownloadableSounds.Parse(original, token));
        byte[] tail = [.. original, 0xAA, 0xBB, 0xCC];
        BinaryPrimitives.WriteUInt32LittleEndian(tail.AsSpan(4), (uint)(tail.Length - 8));
        var colh = tail.AsSpan().IndexOf("colh"u8);
        Assert.True(colh >= 12);
        BinaryPrimitives.WriteUInt32LittleEndian(tail.AsSpan(colh + 8), 99);

#pragma warning disable xUnit1051 // The original tokenless wrapper must preserve permissive RIFF-tail behavior.
        Assert.Equal(expected, DlsToSf2Converter.Convert(DownloadableSounds.Parse(tail)));
#pragma warning restore xUnit1051
        Assert.Equal(expected, DlsToSf2Converter.Convert(DownloadableSounds.Parse(tail, token)));
        var malformed = Chunk("data", [1, 2]);
        BinaryPrimitives.WriteUInt32LittleEndian(malformed.AsSpan(4), 20);
#pragma warning disable xUnit1051 // Compare the original wrapper's malformed-chunk error with the token-aware overload.
        var legacyError = Assert.Throws<InvalidDataException>(() => RiffChunk.ReadAll(malformed));
#pragma warning restore xUnit1051
        var tokenError = Assert.Throws<InvalidDataException>(() => RiffChunk.ReadAll(malformed, token));
        Assert.Equal(legacyError.Message, tokenError.Message);
        var shortLoop = new RiffChunk("wsmp", new byte[19]);
#pragma warning disable xUnit1051 // Compare both overloads' errors and retain original-wrapper tolerant-record coverage.
        Assert.Equal(Assert.Throws<InvalidDataException>(() => DlsWaveSample.Read(shortLoop)).Message,
            Assert.Throws<InvalidDataException>(() => DlsWaveSample.Read(shortLoop, token)).Message);
        AssertLoops(DlsWaveSample.Read(new RiffChunk("wsmp", LoopPayload())));
        AssertConnections(DlsArticulation.ReadFrom([new RiffChunk("LIST", ArticulationPayload())]));
#pragma warning restore xUnit1051
    }

    /// <summary>Malformed header extents cannot become loop offsets, including when no loops are advertised.</summary>
    /// <param name="headerBytes">The invalid unsigned extent encoded in a twenty-byte chunk.</param>
    /// <param name="loopCount">Whether the malformed header also advertises a loop.</param>
    [Theory]
    [InlineData(0u, 0u)]
    [InlineData(0u, 1u)]
    [InlineData(19u, 0u)]
    [InlineData(19u, 1u)]
    [InlineData(21u, 0u)]
    [InlineData(21u, 1u)]
    [InlineData(2147483647u, 0u)]
    [InlineData(2147483647u, 1u)]
    [InlineData(uint.MaxValue, 0u)]
    [InlineData(uint.MaxValue, 1u)]
    public void WaveSampleRejectsHeaderExtentBeforeNarrowing(uint headerBytes, uint loopCount)
    {
        var bytes = new byte[20];
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, headerBytes);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16), loopCount);
        var chunk = new RiffChunk("wsmp", bytes);

        Assert.Throws<InvalidDataException>(() => DlsWaveSample.Read(chunk, TestContext.Current.CancellationToken));
#pragma warning disable xUnit1051 // Both public overloads must reject the same malformed header extent.
        Assert.Throws<InvalidDataException>(() => DlsWaveSample.Read(chunk));
#pragma warning restore xUnit1051
    }

    /// <summary>Valid header extensions retain complete loops and stop at an incomplete advertised tail.</summary>
    /// <param name="headerBytes">The original or extended header extent.</param>
    [Theory]
    [InlineData(20)]
    [InlineData(24)]
    public void WaveSampleHeaderExtensionsPreserveCompleteLoopsAndPartialTail(int headerBytes)
    {
        var original = LoopPayload();
        var bytes = new byte[original.Length + headerBytes - 20];
        original.AsSpan(0, 20).CopyTo(bytes);
        original.AsSpan(20).CopyTo(bytes.AsSpan(headerBytes));
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, (uint)headerBytes);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16), uint.MaxValue);

        var sample = DlsWaveSample.Read(new RiffChunk("wsmp", bytes), TestContext.Current.CancellationToken);

        AssertLoops(sample);
    }

    /// <summary>A valid header may consume the complete chunk while an advertised loop remains truncated.</summary>
    /// <param name="headerBytes">The complete original or extended header.</param>
    [Theory]
    [InlineData(20)]
    [InlineData(24)]
    public void WaveSampleAcceptsHeaderEndingAtChunkBoundary(int headerBytes)
    {
        var bytes = new byte[headerBytes];
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, (uint)headerBytes);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(4), 60);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16), 1);

        var sample = DlsWaveSample.Read(new RiffChunk("wsmp", bytes), TestContext.Current.CancellationToken);

        Assert.Equal(60, sample.UnityNote);
        Assert.Empty(sample.Loops);
    }

    /// <summary>Calibrates a small successful walk, cancels each actual span acquisition, and retries without a canceled token.</summary>
    /// <typeparam name="T">The parser's reference result, which must never be published after cancellation.</typeparam>
    /// <param name="memory">The caller-owned input and synchronous cancellation boundary.</param>
    /// <param name="parse">The actual token-bearing parser under test.</param>
    /// <returns>The successful retry over the same original borrowed bytes.</returns>
    private static T AssertCancellationAtEachRead<T>(CancelingDlsMemory memory, Func<CancellationToken, T> parse) where T : class
    {
        var token = TestContext.Current.CancellationToken;
        _ = parse(token);
        var reads = memory.SpanReads;
        Assert.True(reads > 0);
        for (var read = 1; read <= reads; read++)
        {
            using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
            memory.Reset(read, cancellation);
            T? published = null;
            var failure = Assert.ThrowsAny<OperationCanceledException>(() => { published = parse(cancellation.Token); });
            Assert.Equal(cancellation.Token, failure.CancellationToken);
            Assert.True(cancellation.IsCancellationRequested);
            Assert.Null(published);
            Assert.False(memory.WasDisposed);
        }
        memory.Reset();
        return parse(token);
    }

    /// <summary>Encodes two complete loops followed by an incomplete advertised third loop.</summary>
    /// <returns>The literal wsmp payload, including its permissive four-byte tail.</returns>
    private static byte[] LoopPayload()
    {
        var bytes = new byte[56];
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, 20);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(4), 60);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(12), 2);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(16), 3);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(20), 16);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(28), 1);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(32), 100);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(36), 16);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(40), 1);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(44), 32);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(48), 64);
        return bytes;
    }

    /// <summary>Encodes two connections and an incomplete advertised third connection in a nested lart list.</summary>
    /// <returns>The LIST payload with an art1 chunk and a padded malformed tail.</returns>
    private static byte[] ArticulationPayload()
    {
        var bytes = new byte[35];
        BinaryPrimitives.WriteUInt32LittleEndian(bytes, 8);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(4), 3);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(12), (ushort)DlsDestination.Pan);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(16), 65536);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(24), (ushort)DlsDestination.EG1AttackTime);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(28), -65536);
        return "lart"u8.ToArray().Concat(Chunk("art1", bytes)).ToArray();
    }

    /// <summary>Builds a small RIFF chunk independently of the production parser.</summary>
    /// <param name="header">The exact four-character chunk identifier.</param>
    /// <param name="payload">The independently authored bytes.</param>
    /// <returns>Header, size, payload and optional RIFF padding.</returns>
    private static byte[] Chunk(string header, byte[] payload)
    {
        var bytes = new byte[8 + payload.Length + (payload.Length & 1)];
        Encoding.ASCII.GetBytes(header).CopyTo(bytes, 0);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(4), (uint)payload.Length);
        payload.CopyTo(bytes, 8);
        return bytes;
    }

    /// <summary>Checks the two literal complete loops without interpreting the incomplete third record.</summary>
    /// <param name="sample">The legacy or token-aware result.</param>
    private static void AssertLoops(DlsWaveSample sample)
    {
        Assert.Equal(60, sample.UnityNote);
        Assert.Collection(sample.Loops,
            loop => Assert.Equal(new DlsLoop(DlsLoopType.Forward, 1, 100), loop),
            loop => Assert.Equal(new DlsLoop(DlsLoopType.Release, 32, 64), loop));
    }

    /// <summary>Checks both literal complete articulation records without accepting the malformed tail.</summary>
    /// <param name="articulation">The legacy or token-aware result.</param>
    private static void AssertConnections(DlsArticulation articulation) => Assert.Collection(articulation.Connections,
        connection => Assert.Equal(new DlsConnectionBlock(0, 0, (ushort)DlsDestination.Pan, 0, 65536), connection),
        connection => Assert.Equal(new DlsConnectionBlock(0, 0, (ushort)DlsDestination.EG1AttackTime, 0, -65536), connection));
}
