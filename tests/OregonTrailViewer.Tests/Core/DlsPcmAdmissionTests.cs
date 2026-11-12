// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks supported DLS PCM interpretation before sample reads and SoundFont publication.</summary>
public sealed class DlsPcmAdmissionTests
{
    private static readonly byte[] UnsignedSamples = [0, 1, 127, 128, 129, 254, 255];
    private static readonly byte[] ExpandedSamples = [0, 128, 0, 129, 0, 255, 0, 0, 0, 1, 0, 126, 0, 127];
    private static readonly byte[] SignedSamples = [0, 128, 255, 255, 0, 0, 255, 127];

    /// <summary>Both parser routes preserve supported PCM, optional format bytes and RIFF payload padding.</summary>
    /// <param name="bitsPerSample">The supported unsigned-eight-bit or signed-sixteen-bit width.</param>
    /// <param name="extraFormatBytes">Trailing format bytes that the PCM reader must continue to ignore.</param>
    [Theory]
    [InlineData(8, 0)]
    [InlineData(8, 2)]
    [InlineData(8, 6)]
    [InlineData(16, 0)]
    [InlineData(16, 2)]
    [InlineData(16, 6)]
    public void SupportedPcmPreservesBytesWithFormatExtensions(int bitsPerSample, int extraFormatBytes)
    {
        var token = TestContext.Current.CancellationToken;
        var samples = bitsPerSample == 8 ? UnsignedSamples : SignedSamples;
        var expectedPcm = bitsPerSample == 8 ? ExpandedSamples : SignedSamples;
        var format = CreateFormat(bitsPerSample, extraFormatBytes);
        var bytes = CreateBank(format, samples, out _);
        var memoryModel = DownloadableSounds.Parse(bytes, token);
        using var input = new MemoryStream(bytes, writable: false);
        var streamModel = DownloadableSounds.Parse(input, token);

        var sample = Assert.Single(streamModel.Samples);
        Assert.Equal((ushort)1, sample.FormatTag);
        Assert.Equal(bitsPerSample / 8, sample.BytesPerSample);
        Assert.Equal(44100, sample.SampleRate);
        Assert.Equal(samples, sample.SampleData.ToArray());
        Assert.True(input.CanRead);
        Assert.Equal(0L, input.Position);
        var expected = DlsToSf2Converter.Convert(memoryModel);
        var actual = DlsToSf2Converter.Convert(streamModel);
        Assert.Equal(expected, actual);
        AssertPcmPayload(actual, expectedPcm, token);
    }

    /// <summary>Unsupported and malformed declarations fail in both parsers without reading stream-backed sample bytes.</summary>
    /// <param name="field">The original format field or payload extent to replace.</param>
    /// <param name="value">The invalid encoded value, without allocating a correspondingly large payload.</param>
    /// <param name="unsupported">Whether the declaration requires an unimplemented decoder instead of malformed-input rejection.</param>
    [Theory]
    [InlineData("tag", 0, true)]
    [InlineData("tag", 3, true)]
    [InlineData("tag", 6, true)]
    [InlineData("tag", 65534, true)]
    [InlineData("channels", 0, true)]
    [InlineData("channels", 2, true)]
    [InlineData("bits", 0, true)]
    [InlineData("bits", 12, true)]
    [InlineData("bits", 15, true)]
    [InlineData("bits", 24, true)]
    [InlineData("rate", 0, false)]
    [InlineData("rate", 2147483648L, false)]
    [InlineData("rate", 4294967295L, false)]
    [InlineData("alignment", 0, false)]
    [InlineData("alignment", 1, false)]
    [InlineData("alignment", 4, false)]
    [InlineData("payload", 3, false)]
    public void EncodedDeclarationsRejectBeforeSamplePayloadRead(string field, long value, bool unsupported)
    {
        var token = TestContext.Current.CancellationToken;
        var format = CreateFormat(16);
        var samples = SignedSamples;
        switch (field)
        {
            case "tag": BinaryPrimitives.WriteUInt16LittleEndian(format, checked((ushort)value)); break;
            case "channels": BinaryPrimitives.WriteUInt16LittleEndian(format.AsSpan(2), checked((ushort)value)); break;
            case "rate": BinaryPrimitives.WriteUInt32LittleEndian(format.AsSpan(4), checked((uint)value)); break;
            case "alignment": BinaryPrimitives.WriteUInt16LittleEndian(format.AsSpan(12), checked((ushort)value)); break;
            case "bits": BinaryPrimitives.WriteUInt16LittleEndian(format.AsSpan(14), checked((ushort)value)); break;
            case "payload": samples = SignedSamples[..checked((int)value)]; break;
            default: throw new ArgumentOutOfRangeException(nameof(field));
        }
        var bytes = CreateBank(format, samples, out var dataOffset);
        var memoryFailure = Record.Exception(() => DownloadableSounds.Parse(bytes, token));
        AssertFailure(memoryFailure, unsupported);
        var sampleReadBytes = 0;
        using var input = new ResourceReadTestStream(new MemoryStream(bytes, writable: false), (offset, count) =>
        {
            var overlap = Math.Min(offset + count, dataOffset + samples.Length) - Math.Max(offset, dataOffset);
            if (overlap > 0) sampleReadBytes += checked((int)overlap);
        });

        var streamFailure = Record.Exception(() => DownloadableSounds.Parse(input, token));

        AssertFailure(streamFailure, unsupported);
        Assert.Equal(0, sampleReadBytes);
        Assert.Equal(0L, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Implicit PCM on public models retains its prior output while both conversion overloads enforce sample admission.</summary>
    /// <param name="bytesPerSample">The supported public model width.</param>
    [Theory]
    [InlineData(1)]
    [InlineData(2)]
    public void PublicModelDefaultsToPcmWithoutChangingSupportedOutput(int bytesPerSample)
    {
        var token = TestContext.Current.CancellationToken;
        var model = new DownloadableSounds();
        var sample = new DlsSample
        {
            BytesPerSample = bytesPerSample,
            SampleRate = 44100,
            SampleData = bytesPerSample == 1 ? UnsignedSamples : SignedSamples
        };
        model.Samples.Add(sample);

        Assert.Equal((ushort)1, sample.FormatTag);
        var bytes = DlsToSf2Converter.Convert(model);
        using var output = new MemoryStream();
        DlsToSf2Converter.Convert(model, output, token);

        Assert.Equal(bytes, output.ToArray());
        Assert.True(output.CanWrite);
        AssertPcmPayload(bytes, bytesPerSample == 1 ? ExpandedSamples : SignedSamples, token);
    }

    /// <summary>Public models cannot bypass codec, width, rate or complete-frame checks or publish a partial SoundFont.</summary>
    /// <param name="formatTag">The explicit tag, including zero rather than the implicit PCM default.</param>
    /// <param name="bytesPerSample">The proposed mono PCM frame width.</param>
    /// <param name="sampleRate">The proposed signed model rate.</param>
    /// <param name="sampleBytes">The small malformed or unsupported payload extent.</param>
    /// <param name="unsupported">Whether the failure should identify an unimplemented decoder.</param>
    [Theory]
    [InlineData(0, 2, 44100, 8, true)]
    [InlineData(3, 2, 44100, 8, true)]
    [InlineData(6, 1, 44100, 8, true)]
    [InlineData(65534, 2, 44100, 8, true)]
    [InlineData(1, 0, 44100, 8, true)]
    [InlineData(1, 3, 44100, 8, true)]
    [InlineData(1, 2, 0, 8, false)]
    [InlineData(1, 2, -1, 8, false)]
    [InlineData(1, 2, 44100, 3, false)]
    public void PublicModelRejectsBeforeBorrowingPcm(int formatTag, int bytesPerSample, int sampleRate,
        int sampleBytes, bool unsupported)
    {
        var token = TestContext.Current.CancellationToken;
        using var memory = new CancelingDlsMemory(new byte[sampleBytes]);
        var model = new DownloadableSounds();
        model.Samples.Add(new DlsSample
        {
            FormatTag = checked((ushort)formatTag),
            BytesPerSample = bytesPerSample,
            SampleRate = sampleRate,
            SampleData = memory.View
        });

        AssertFailure(Record.Exception(() => DlsToSf2Converter.Convert(model)), unsupported);
        using var output = new MemoryStream();
        AssertFailure(Record.Exception(() => DlsToSf2Converter.Convert(model, output, token)), unsupported);

        Assert.Equal(0, memory.SpanReads);
        Assert.False(memory.WasDisposed);
        Assert.True(output.CanWrite);
        Assert.Equal(0L, output.Length);
    }

    /// <summary>DLS sample references preserve the highest SF2 identifier and reject the first unrepresentable one.</summary>
    /// <param name="sampleIndex">The valid DLS wave-table position to convert.</param>
    [Theory]
    [InlineData(65535)]
    [InlineData(65536)]
    public void SampleIdentifiersPreserveUnsignedBoundaryWithoutWrapping(int sampleIndex)
    {
        var sample = new DlsSample { BytesPerSample = 2, SampleRate = 44100 };
        var model = new DownloadableSounds();
        model.Samples.AddRange(Enumerable.Repeat(sample, sampleIndex + 1));
        var instrument = new DlsInstrument();
        instrument.Regions.Add(new DlsRegion
        {
            WaveLink = new DlsWaveLink { TableIndex = sampleIndex },
            WaveSample = sample.WaveSample
        });
        model.Instruments.Add(instrument);
        byte[] prefix = [0xCA, 0xFE];
        using var output = new BorrowedWriteTestStream(prefix);

        if (sampleIndex == 65536)
        {
            Assert.Throws<InvalidDataException>(() => DlsToSf2Converter.Convert(model, output, TestContext.Current.CancellationToken));
            Assert.Throws<InvalidDataException>(() => DlsToSf2Converter.Convert(model));
            Assert.Equal(prefix, output.ToArray());
            Assert.Equal(0, output.MaximumWrite);
        }
        else
        {
            DlsToSf2Converter.Convert(model, output, TestContext.Current.CancellationToken);
            var bytes = output.ToArray();
            var chunk = bytes.AsSpan().IndexOf("igen"u8);
            Assert.True(chunk >= prefix.Length + 12);
            // Key and velocity ranges occupy the first two four-byte generators.
            Assert.Equal((ushort)53, BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(chunk + 16)));
            Assert.Equal(ushort.MaxValue, BinaryPrimitives.ReadUInt16LittleEndian(bytes.AsSpan(chunk + 18)));
        }
        Assert.False(output.WasDisposed);
        Assert.Equal(0, output.FlushCalls);
    }

    /// <summary>Admission adds no arbitrary rate ceiling and accepts empty complete-frame payloads.</summary>
    /// <param name="bitsPerSample">The supported encoded PCM width.</param>
    [Theory]
    [InlineData(8)]
    [InlineData(16)]
    public void LargestRepresentableRateAndEmptyPayloadRemainSupported(int bitsPerSample)
    {
        var token = TestContext.Current.CancellationToken;
        var format = CreateFormat(bitsPerSample);
        BinaryPrimitives.WriteUInt32LittleEndian(format.AsSpan(4), int.MaxValue);
        var bytes = CreateBank(format, [], out _);
        var memoryModel = DownloadableSounds.Parse(bytes, token);
        using var input = new MemoryStream(bytes, writable: false);
        var streamModel = DownloadableSounds.Parse(input, token);

        Assert.Equal(int.MaxValue, Assert.Single(memoryModel.Samples).SampleRate);
        Assert.Equal(int.MaxValue, Assert.Single(streamModel.Samples).SampleRate);
        Assert.Equal(DlsToSf2Converter.Convert(memoryModel), DlsToSf2Converter.Convert(streamModel));
    }

    /// <summary>Creates independently authored mono PCM metadata with optional trailing bytes and no decoder dependency.</summary>
    /// <param name="bitsPerSample">Eight or sixteen bits per mono frame.</param>
    /// <param name="extraBytes">Ignored trailing bytes after the original sixteen-byte PCM header.</param>
    /// <returns>The exact format payload, including its rate, byte rate and block alignment.</returns>
    private static byte[] CreateFormat(int bitsPerSample, int extraBytes = 0)
    {
        var bytes = new byte[16 + extraBytes];
        BinaryPrimitives.WriteUInt16LittleEndian(bytes, 1);
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(2), 1);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(4), 44100);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(8), checked((uint)(44100 * bitsPerSample / 8)));
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(12), checked((ushort)(bitsPerSample / 8)));
        BinaryPrimitives.WriteUInt16LittleEndian(bytes.AsSpan(14), checked((ushort)bitsPerSample));
        return bytes;
    }

    /// <summary>Creates one synthetic DLS sample with no instruments and reports its exact unpadded payload range.</summary>
    /// <param name="format">The original or deliberately malformed format payload.</param>
    /// <param name="samples">The small original encoded sample bytes.</param>
    /// <param name="dataOffset">Receives the first PCM byte's absolute offset in the returned bank.</param>
    /// <returns>A complete RIFF/DLS container with valid chunk extents around the tested sample.</returns>
    private static byte[] CreateBank(byte[] format, byte[] samples, out int dataOffset)
    {
        var count = Chunk("colh", new byte[4]);
        var formatChunk = Chunk("fmt ", format);
        var wave = Container("LIST", "wave", formatChunk, Chunk("data", samples));
        dataOffset = 12 + count.Length + 12 + 12 + formatChunk.Length + 8;
        return Container("RIFF", "DLS ", count, Container("LIST", "wvpl", wave), Container("LIST", "lins"));
    }

    /// <summary>Asserts the public unsupported-versus-malformed distinction without depending on localized exception wording.</summary>
    /// <param name="failure">The actual parser or converter exception.</param>
    /// <param name="unsupported">Whether the declaration requires an unimplemented decoder.</param>
    private static void AssertFailure(Exception? failure, bool unsupported)
    {
        if (unsupported) Assert.IsType<NotSupportedException>(failure);
        else Assert.IsType<InvalidDataException>(failure);
    }

    /// <summary>Checks the exported sample bytes against independent PCM values and the writer's existing zero guards.</summary>
    /// <param name="soundFont">The actual serialized SoundFont.</param>
    /// <param name="expected">The independently authored signed sixteen-bit PCM prefix.</param>
    /// <param name="token">The test's cancellation token passed to the original RIFF reader.</param>
    private static void AssertPcmPayload(byte[] soundFont, byte[] expected, CancellationToken token)
    {
        var samples = Assert.Single(RiffChunk.ReadAll(soundFont.AsMemory(12), token), chunk => chunk.ListType == "sdta");
        var data = Assert.Single(samples.ReadListChildren(token), chunk => chunk.Header == "smpl");
        Assert.Equal(expected.Length + 92, data.Size);
        Assert.Equal(expected, data.Data[..expected.Length].ToArray());
        Assert.All(data.Data[expected.Length..].ToArray(), value => Assert.Equal((byte)0, value));
    }

    /// <summary>Writes one RIFF container from complete, already padded child chunks.</summary>
    /// <param name="id">The RIFF or LIST identifier.</param>
    /// <param name="type">The four-character container type.</param>
    /// <param name="children">Original complete child chunks in their required order.</param>
    /// <returns>The complete container header, type and children.</returns>
    private static byte[] Container(string id, string type, params byte[][] children)
    {
        using var body = new MemoryStream();
        body.Write(Encoding.ASCII.GetBytes(type));
        foreach (var child in children) body.Write(child);
        return Chunk(id, body.ToArray());
    }

    /// <summary>Writes a little-endian RIFF chunk while excluding even-byte padding from its size field.</summary>
    /// <param name="id">The four-character chunk identifier.</param>
    /// <param name="payload">The small independent synthetic payload.</param>
    /// <returns>The header, payload and optional padding byte.</returns>
    private static byte[] Chunk(string id, byte[] payload)
    {
        using var output = new MemoryStream();
        using var writer = new BinaryWriter(output, Encoding.ASCII, leaveOpen: true);
        writer.Write(Encoding.ASCII.GetBytes(id));
        writer.Write((uint)payload.Length);
        writer.Write(payload);
        if ((payload.Length & 1) != 0) writer.Write((byte)0);
        return output.ToArray();
    }
}
