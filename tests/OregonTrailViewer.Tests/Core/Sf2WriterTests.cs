using System.Buffers.Binary;
using System.Text;
using MeltySynth;
using OregonTrailViewer.Core.Sf2;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class Sf2WriterTests
{
    [Fact]
    public void Write_MinimalSoundFont_EmitsValidRiffSfbkHeader()
    {
        var sf2 = MakeMinimalSoundFont();

        var bytes = Sf2Writer.Write(sf2);

        Assert.True(bytes.Length > 100);
        Assert.Equal((byte)'R', bytes[0]);
        Assert.Equal((byte)'I', bytes[1]);
        Assert.Equal((byte)'F', bytes[2]);
        Assert.Equal((byte)'F', bytes[3]);
        Assert.Equal((byte)'s', bytes[8]);
        Assert.Equal((byte)'f', bytes[9]);
        Assert.Equal((byte)'b', bytes[10]);
        Assert.Equal((byte)'k', bytes[11]);
    }

    [Fact]
    public void Write_MinimalSoundFont_LoadsInMeltySynth()
    {
        var sf2 = MakeMinimalSoundFont();

        var bytes = Sf2Writer.Write(sf2);

        using var ms = new MemoryStream(bytes);
        var soundFont = new SoundFont(ms);

        Assert.NotNull(soundFont);
        Assert.Single(soundFont.Presets);
        Assert.Single(soundFont.Instruments);
        Assert.Single(soundFont.SampleHeaders);
        Assert.Equal("TestPreset", soundFont.Presets[0].Name);
        Assert.Equal("TestInstrument", soundFont.Instruments[0].Name);
        Assert.Equal("TestSample", soundFont.SampleHeaders[0].Name);
    }

    /// <summary>Each table keeps its last terminal index and rejects the first index that would silently wrap.</summary>
    /// <param name="table">The preset or instrument bag or generator table.</param>
    /// <param name="count">The number of records before the terminal sentinel.</param>
    [Theory]
    [InlineData("pbag", 65535)]
    [InlineData("pbag", 65536)]
    [InlineData("pgen", 65535)]
    [InlineData("pgen", 65536)]
    [InlineData("ibag", 65535)]
    [InlineData("ibag", 65536)]
    [InlineData("igen", 65535)]
    [InlineData("igen", 65536)]
    public void TableIndicesKeepTerminalBoundaryWithoutWrapping(string table, int count)
    {
        var font = new SoundFont2();
        var preset = new Sf2Preset();
        var presetZone = new Sf2PresetZone();
        var instrument = new Sf2Instrument();
        var instrumentZone = new Sf2InstrumentZone();
        switch (table)
        {
            case "pbag":
                preset.Zones.AddRange(Enumerable.Repeat(presetZone, count));
                font.Presets.Add(preset);
                break;
            case "pgen":
                presetZone.Generators.AddRange(Enumerable.Repeat(new Sf2GenEntry(Sf2Generator.Instrument, 0), count));
                preset.Zones.Add(presetZone);
                font.Presets.Add(preset);
                break;
            case "ibag":
                instrument.Zones.AddRange(Enumerable.Repeat(instrumentZone, count));
                font.Instruments.Add(instrument);
                break;
            case "igen":
                instrumentZone.Generators.AddRange(Enumerable.Repeat(new Sf2GenEntry(Sf2Generator.SampleId, 0), count));
                instrument.Zones.Add(instrumentZone);
                font.Instruments.Add(instrument);
                break;
        }
        byte[] prefix = [0xCA, 0xFE];
        using var destination = new BorrowedWriteTestStream(prefix);
        if (count == 65536)
        {
            Assert.Throws<InvalidDataException>(() => Sf2Writer.Write(font, destination, TestContext.Current.CancellationToken));
            Assert.Throws<InvalidDataException>(() => Sf2Writer.Write(font));
            Assert.Equal(prefix, destination.ToArray());
            Assert.Equal(0, destination.MaximumWrite);
        }
        else
        {
            Sf2Writer.Write(font, destination, TestContext.Current.CancellationToken);
            var bytes = destination.ToArray();
            var (referenceTable, recordSize, indexOffset) = table switch
            {
                "pbag" => ("phdr", 38, 24),
                "pgen" => ("pbag", 4, 0),
                "ibag" => ("inst", 22, 20),
                _ => ("ibag", 4, 0)
            };
            var chunk = bytes.AsSpan().IndexOf(Encoding.ASCII.GetBytes(referenceTable));
            Assert.True(chunk >= prefix.Length + 12);
            var bodySize = checked((int)BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(chunk + 4)));
            var terminal = chunk + 8 + bodySize - recordSize;
            Assert.Equal(ushort.MaxValue, BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(terminal + indexOffset)));
        }
        Assert.False(destination.WasDisposed);
        Assert.Equal(0, destination.FlushCalls);
    }

    /// <summary>Relative loop bounds clamp to the second sample without wrapping their absolute offset.</summary>
    /// <param name="relativeStart">An ordinary or maximum unsigned relative start.</param>
    /// <param name="expectedStart">The independently computed absolute start after clamping.</param>
    [Theory]
    [InlineData(0u, 48u)]
    [InlineData(uint.MaxValue, 50u)]
    public void SecondSampleLoopBoundsClampBeforeUnsignedOverflow(uint relativeStart, uint expectedStart)
    {
        var font = new SoundFont2();
        font.Samples.Add(new Sf2Sample { Data = new byte[4] });
        font.Samples.Add(new Sf2Sample { Data = new byte[4], StartLoop = relativeStart, EndLoop = uint.MaxValue });

        var bytes = Sf2Writer.Write(font);

        var chunk = bytes.AsSpan().IndexOf("shdr"u8);
        Assert.True(chunk >= 12);
        var secondHeader = chunk + 8 + 46;
        Assert.Equal(48u, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(secondHeader + 20)));
        Assert.Equal(50u, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(secondHeader + 24)));
        Assert.Equal(expectedStart, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(secondHeader + 28)));
        Assert.Equal(50u, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(secondHeader + 32)));
    }

    private static SoundFont2 MakeMinimalSoundFont()
    {
        var sampleBytes = new byte[2048];
        for (var i = 0; i < sampleBytes.Length / 2; i++)
        {
            var v = (short)(Math.Sin(i * 2 * Math.PI / 64) * 16384);
            sampleBytes[i * 2] = (byte)(v & 0xFF);
            sampleBytes[i * 2 + 1] = (byte)((v >> 8) & 0xFF);
        }

        var sf2 = new SoundFont2 { Name = "Test" };

        sf2.Samples.Add(new Sf2Sample
        {
            Name = "TestSample",
            Data = sampleBytes,
            SampleRate = 44100,
            OriginalPitch = 60,
            SampleType = Sf2SampleType.Mono,
            EndLoop = (uint)(sampleBytes.Length / 2)
        });

        var instrument = new Sf2Instrument { Name = "TestInstrument" };
        var zone = new Sf2InstrumentZone();
        zone.SetKeyRange(0, 127);
        zone.SetVelocityRange(0, 127);
        zone.SetSampleId(0);
        instrument.Zones.Add(zone);
        sf2.Instruments.Add(instrument);

        var preset = new Sf2Preset { Name = "TestPreset", Program = 0, Bank = 0 };
        var pzone = new Sf2PresetZone();
        pzone.SetInstrument(0);
        preset.Zones.Add(pzone);
        sf2.Presets.Add(preset);

        return sf2;
    }
}
