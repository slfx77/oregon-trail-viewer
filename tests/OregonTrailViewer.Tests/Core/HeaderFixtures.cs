using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Tests.Core;

internal static class HeaderFixtures
{
    public static string WriteBitmap(string dir, string name, int width, int height, int bpp)
    {
        var path = Path.Combine(dir, name);
        var absHeight = Math.Abs(height);
        var stride = (width * bpp + 31) / 32 * 4;
        var pixelBytes = stride * absHeight;
        const int headerSize = 54;
        var fileSize = headerSize + pixelBytes;
        var bytes = new byte[fileSize];
        bytes[0] = (byte)'B';
        bytes[1] = (byte)'M';
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(2, 4), fileSize);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(10, 4), headerSize);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(14, 4), 40);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(18, 4), width);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(22, 4), height);
        BinaryPrimitives.WriteInt16LittleEndian(bytes.AsSpan(26, 2), 1);
        BinaryPrimitives.WriteInt16LittleEndian(bytes.AsSpan(28, 2), (short)bpp);
        File.WriteAllBytes(path, bytes);
        return path;
    }

    public static string WriteWave(string dir, string name, int sampleRate, int channels, int bitsPerSample,
        int durationMs)
    {
        var path = Path.Combine(dir, name);
        var byteRate = sampleRate * channels * bitsPerSample / 8;
        var dataBytes = durationMs * byteRate / 1000;
        var blockAlign = channels * bitsPerSample / 8;

        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);
        writer.Write(Encoding.ASCII.GetBytes("RIFF"));
        writer.Write((uint)(36 + dataBytes));
        writer.Write(Encoding.ASCII.GetBytes("WAVE"));
        writer.Write(Encoding.ASCII.GetBytes("fmt "));
        writer.Write((uint)16);
        writer.Write((ushort)1);
        writer.Write((ushort)channels);
        writer.Write((uint)sampleRate);
        writer.Write((uint)byteRate);
        writer.Write((ushort)blockAlign);
        writer.Write((ushort)bitsPerSample);
        writer.Write(Encoding.ASCII.GetBytes("data"));
        writer.Write((uint)dataBytes);
        writer.Write(new byte[dataBytes]);

        File.WriteAllBytes(path, ms.ToArray());
        return path;
    }

    public static string WriteMidi(string dir, string name, int format, int tracks, int division)
    {
        var path = Path.Combine(dir, name);
        var bytes = new byte[14];
        bytes[0] = (byte)'M';
        bytes[1] = (byte)'T';
        bytes[2] = (byte)'h';
        bytes[3] = (byte)'d';
        BinaryPrimitives.WriteUInt32BigEndian(bytes.AsSpan(4, 4), 6);
        BinaryPrimitives.WriteUInt16BigEndian(bytes.AsSpan(8, 2), (ushort)format);
        BinaryPrimitives.WriteUInt16BigEndian(bytes.AsSpan(10, 2), (ushort)tracks);
        BinaryPrimitives.WriteInt16BigEndian(bytes.AsSpan(12, 2), (short)division);
        File.WriteAllBytes(path, bytes);
        return path;
    }

    public static string WriteMidiWithTrack(string dir, string name, int division, int noteOnDelay, int noteOffDelay)
    {
        var path = Path.Combine(dir, name);
        using var ms = new MemoryStream();
        using var writer = new BinaryWriter(ms);

        WriteBigEndian(writer, new[] { (byte)'M', (byte)'T', (byte)'h', (byte)'d' });
        WriteUInt32Be(writer, 6u);
        WriteUInt16Be(writer, 0);
        WriteUInt16Be(writer, 1);
        WriteUInt16Be(writer, (ushort)division);

        var track = new MemoryStream();
        var tw = new BinaryWriter(track);

        WriteVarLen(tw, 0);
        tw.Write((byte)0xFF);
        tw.Write((byte)0x51);
        tw.Write((byte)0x03);
        tw.Write((byte)0x07);
        tw.Write((byte)0xA1);
        tw.Write((byte)0x20);

        WriteVarLen(tw, (uint)noteOnDelay);
        tw.Write((byte)0x90);
        tw.Write((byte)0x3C);
        tw.Write((byte)0x64);

        WriteVarLen(tw, (uint)noteOffDelay);
        tw.Write((byte)0x80);
        tw.Write((byte)0x3C);
        tw.Write((byte)0x40);

        WriteVarLen(tw, 0);
        tw.Write((byte)0xFF);
        tw.Write((byte)0x2F);
        tw.Write((byte)0x00);

        tw.Flush();
        var trackBytes = track.ToArray();

        WriteBigEndian(writer, new[] { (byte)'M', (byte)'T', (byte)'r', (byte)'k' });
        WriteUInt32Be(writer, (uint)trackBytes.Length);
        writer.Write(trackBytes);

        writer.Flush();
        File.WriteAllBytes(path, ms.ToArray());
        return path;
    }

    private static void WriteBigEndian(BinaryWriter writer, byte[] bytes)
    {
        writer.Write(bytes);
    }

    private static void WriteUInt16Be(BinaryWriter writer, ushort value)
    {
        writer.Write((byte)(value >> 8));
        writer.Write((byte)(value & 0xFF));
    }

    private static void WriteUInt32Be(BinaryWriter writer, uint value)
    {
        writer.Write((byte)(value >> 24));
        writer.Write((byte)(value >> 16));
        writer.Write((byte)(value >> 8));
        writer.Write((byte)(value & 0xFF));
    }

    private static void WriteVarLen(BinaryWriter writer, uint value)
    {
        var buffer = value & 0x7Fu;
        while ((value >>= 7) > 0)
        {
            buffer <<= 8;
            buffer |= 0x80u | (value & 0x7Fu);
        }

        while (true)
        {
            writer.Write((byte)(buffer & 0xFF));
            if ((buffer & 0x80) != 0) buffer >>= 8;
            else break;
        }
    }
}