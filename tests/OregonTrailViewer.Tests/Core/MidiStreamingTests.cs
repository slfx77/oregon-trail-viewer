using System.Buffers.Binary;
using MeltySynth;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Sf2;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class MidiStreamingTests
{
    [Fact]
    public void Convert_ExplicitSf2RendersWithoutTheWindowsDefaultBank()
    {
        var root = Path.Combine(Path.GetTempPath(), "OtvMidi-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(root);
        try
        {
            var font = new SoundFont2 { Name = "Synthetic" };
            var samples = new byte[2048];
            for (var i = 0; i < samples.Length / 2; i++)
                BinaryPrimitives.WriteInt16LittleEndian(samples.AsSpan(i * 2), (short)(Math.Sin(i * Math.PI / 32) * 16000));
            font.Samples.Add(new Sf2Sample { Name = "Tone", Data = samples, EndLoop = 1024 });
            var instrument = new Sf2Instrument { Name = "Instrument" };
            var zone = new Sf2InstrumentZone();
            zone.SetKeyRange(0, 127); zone.SetVelocityRange(0, 127); zone.SetSampleId(0);
            instrument.Zones.Add(zone); font.Instruments.Add(instrument);
            var preset = new Sf2Preset { Name = "Preset" };
            var presetZone = new Sf2PresetZone(); presetZone.SetInstrument(0); preset.Zones.Add(presetZone); font.Presets.Add(preset);
            var bank = Path.Combine(root, "bank.sf2");
            File.WriteAllBytes(bank, Sf2Writer.Write(font));
            var midi = Path.Combine(root, "tone.mid");
            File.WriteAllBytes(midi, [0x4d,0x54,0x68,0x64,0,0,0,6,0,0,0,1,0,96,
                0x4d,0x54,0x72,0x6b,0,0,0,12,0,0x90,60,100,96,0x80,60,0,0,0xff,0x2f,0]);
            var result = MidiToWavConverter.Convert(new ScanNode(NodeKind.LooseMid, "tone", midi), root,
                new MidiRenderOptions(SoundFontPath: bank), TestContext.Current.CancellationToken);
            Assert.True(result.Success, result.Message);
            var wave = File.ReadAllBytes(result.OutputPath!);
            Assert.Equal(44 + 22050 * 4, wave.Length);
            Assert.Contains(wave.Skip(44), b => b != 0);
            Assert.Empty(Directory.EnumerateFiles(root, "*.tmp", SearchOption.AllDirectories));
        }
        finally { Directory.Delete(root, true); }
    }

    [Fact]
    public void WriteWave_UsesBoundedBlocksAndCorrectFinalFrameCount()
    {
        using var output = new MemoryStream();
        var renderer = new TestRenderer();
        MidiToWavConverter.WriteWave(output, renderer, 10003, TestContext.Current.CancellationToken);
        var bytes = output.ToArray();
        Assert.Equal(44 + 10003 * 4, bytes.Length);
        Assert.Equal(10003u * 4, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(40)));
        Assert.Equal((int[])[4096, 4096, 1811], renderer.Blocks);
        Assert.Equal((short)32767, BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(44)));
        Assert.Equal((short)-32767, BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(46)));
    }

    [Fact]
    public void WriteWave_CancellationStopsBeforeTheNextBlock()
    {
        using var canceled = new CancellationTokenSource();
        using var output = new MemoryStream();
        var renderer = new TestRenderer(canceled);
        Assert.Throws<OperationCanceledException>(() => MidiToWavConverter.WriteWave(output, renderer, 50000, canceled.Token));
        Assert.Single(renderer.Blocks);
    }

    [Fact]
    public void WriteWave_RejectsRiffOverflow()
    {
        using var output = new MemoryStream();
        Assert.Throws<ArgumentOutOfRangeException>(() => MidiToWavConverter.WriteWave(output, new TestRenderer(), uint.MaxValue, TestContext.Current.CancellationToken));
        Assert.Equal(0, output.Length);
    }

    /// <summary>A failed renderer retains its exact original error without flushing incomplete borrowed output.</summary>
    [Fact]
    public void WriteWave_RenderFailureDoesNotFlushIncompleteOutput()
    {
        var original = new InvalidDataException("Original MIDI renderer failure.");
        using var output = new BorrowedWriteTestStream
        {
            BeforeFlush = static () => throw new IOException("Incomplete output must not be flushed.")
        };
        var renderer = new MidiPublicationTestRenderer(_ => throw original);

        var failure = Assert.Throws<InvalidDataException>(() =>
            MidiToWavConverter.WriteWave(output, renderer, 5000, TestContext.Current.CancellationToken));

        Assert.Same(original, failure);
        Assert.Single(renderer.Blocks);
        Assert.Equal(44L, output.AcceptedBytes);
        Assert.Equal(0, output.FlushCalls);
        Assert.False(output.WasDisposed);
    }

    /// <summary>Cancellation during a real PCM block retains its token without a secondary flush failure.</summary>
    /// <returns>Completion after the cancellation callbacks from the renderer have drained.</returns>
    [Fact]
    public async Task WriteWave_CancellationDoesNotFlushIncompleteOutput()
    {
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var output = new BorrowedWriteTestStream
        {
            BeforeFlush = static () => throw new IOException("Canceled output must not be flushed.")
        };
        Task? cancellation = null;
        var renderer = new MidiPublicationTestRenderer(_ => cancellation ??= canceled.CancelAsync());

        var failure = Assert.Throws<OperationCanceledException>(() =>
            MidiToWavConverter.WriteWave(output, renderer, 5000, canceled.Token));

        Assert.NotNull(cancellation);
        await cancellation;
        Assert.Equal(canceled.Token, failure.CancellationToken);
        Assert.Single(renderer.Blocks);
        Assert.Equal(44L, output.AcceptedBytes);
        Assert.Equal(0, output.FlushCalls);
        Assert.False(output.WasDisposed);
    }

    /// <summary>Complete output still receives its original flush and reports any flush failure without taking ownership.</summary>
    /// <param name="failFlush">Whether the caller's final flush throws its own exact I/O error.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void WriteWave_CompleteOutputRetainsFlushBehavior(bool failFlush)
    {
        var original = new IOException("Original completed-output flush failure.");
        using var output = new BorrowedWriteTestStream();
        if (failFlush) output.BeforeFlush = () => throw original;
        var renderer = new MidiPublicationTestRenderer();

        var failure = Record.Exception(() =>
            MidiToWavConverter.WriteWave(output, renderer, 2, TestContext.Current.CancellationToken));

        if (failFlush) Assert.Same(original, failure);
        else Assert.Null(failure);
        Assert.Equal(52L, output.AcceptedBytes);
        Assert.Equal(1, output.FlushCalls);
        Assert.False(output.WasDisposed);
    }

    private sealed class TestRenderer(CancellationTokenSource? canceled = null) : IAudioRenderer
    {
        public List<int> Blocks { get; } = [];
        public void Render(Span<float> left, Span<float> right)
        {
            Blocks.Add(left.Length);
            left.Fill(1); right.Fill(-1);
            canceled?.Cancel();
        }
    }
}
