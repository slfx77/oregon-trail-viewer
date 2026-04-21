using System.Buffers.Binary;

namespace OregonTrailViewer.Core;

public readonly record struct WaveHeader(int SampleRate, int Channels, int BitsPerSample, int DurationMs)
{
    public static WaveHeader? TryRead(string path)
    {
        try
        {
            using var stream = File.OpenRead(path);
            using var reader = new BinaryReader(stream);

            if (!ReadAscii(reader, 4).SequenceEqual("RIFF"u8.ToArray())) return null;
            _ = reader.ReadUInt32();
            if (!ReadAscii(reader, 4).SequenceEqual("WAVE"u8.ToArray())) return null;

            int sampleRate = 0, channels = 0, bitsPerSample = 0;
            var byteRate = 0u;
            var dataBytes = 0u;
            var haveFmt = false;
            var haveData = false;

            while (stream.Position < stream.Length - 8)
            {
                var id = ReadAscii(reader, 4);
                var size = reader.ReadUInt32();

                if (id.SequenceEqual("fmt "u8.ToArray()))
                {
                    if (size < 16) return null;
                    var fmtBytes = reader.ReadBytes((int)size);
                    if (fmtBytes.Length < 16) return null;
                    channels = BinaryPrimitives.ReadUInt16LittleEndian(fmtBytes.AsSpan(2, 2));
                    sampleRate = (int)BinaryPrimitives.ReadUInt32LittleEndian(fmtBytes.AsSpan(4, 4));
                    byteRate = BinaryPrimitives.ReadUInt32LittleEndian(fmtBytes.AsSpan(8, 4));
                    bitsPerSample = BinaryPrimitives.ReadUInt16LittleEndian(fmtBytes.AsSpan(14, 2));
                    haveFmt = true;
                }
                else if (id.SequenceEqual("data"u8.ToArray()))
                {
                    dataBytes = size;
                    haveData = true;
                    break;
                }
                else
                {
                    var skip = (long)size;
                    if (skip % 2 == 1) skip++;
                    if (stream.Position + skip > stream.Length) break;
                    stream.Position += skip;
                }
            }

            if (!haveFmt || !haveData || byteRate == 0) return null;

            var durationMs = (int)(dataBytes * 1000L / byteRate);
            return new WaveHeader(sampleRate, channels, bitsPerSample, durationMs);
        }
        catch
        {
            return null;
        }
    }

    private static byte[] ReadAscii(BinaryReader reader, int count)
    {
        var bytes = reader.ReadBytes(count);
        return bytes.Length == count ? bytes : [];
    }
}
