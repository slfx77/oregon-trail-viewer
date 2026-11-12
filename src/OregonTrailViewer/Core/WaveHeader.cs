using System.Buffers.Binary;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

public readonly record struct WaveHeader(int SampleRate, int Channels, int BitsPerSample, int DurationMs)
{
    /// <summary>Reads the existing WAVE metadata from a path, returning null for unreadable or unsupported input.</summary>
    /// <param name="path">The original input path.</param>
    /// <returns>The recognized header, or null under the established probe policy.</returns>
    public static WaveHeader? TryRead(string path)
    {
        try
        {
            using var input = File.OpenRead(path);
            return TryRead(input, default);
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Reads bounded WAVE metadata while preserving the borrowed input's position and lifetime.</summary>
    /// <param name="input">The readable, seekable original file cursor.</param>
    /// <param name="cancellationToken">Cancels metadata reads without converting cancellation into an unsupported header.</param>
    /// <returns>The recognized header, or null for ordinary invalid or unreadable input.</returns>
    internal static WaveHeader? TryRead(Stream input, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        try
        {
            using var stream = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
            using var reader = new BinaryReader(stream);

            if (!ReadAscii(reader, 4).SequenceEqual("RIFF"u8.ToArray())) return null;
            _ = reader.ReadUInt32();
            if (!ReadAscii(reader, 4).SequenceEqual("WAVE"u8.ToArray())) return null;

            int sampleRate = 0, channels = 0, bitsPerSample = 0;
            var byteRate = 0u;
            var dataBytes = 0u;
            var haveFmt = false;
            var haveData = false;

            while (stream.Position <= stream.Length - 8)
            {
                var id = ReadAscii(reader, 4);
                var size = reader.ReadUInt32();

                if (id.SequenceEqual("fmt "u8.ToArray()))
                {
                    if (size < 16) return null;
                    var fmtBytes = reader.ReadBytes(16);
                    var remainingFormatBytes = size - 16L + size % 2;
                    if (fmtBytes.Length < 16 || remainingFormatBytes > stream.Length - stream.Position) return null;
                    stream.Position += remainingFormatBytes;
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
        catch (Exception error) when (error is not OperationCanceledException || !cancellationToken.IsCancellationRequested)
        {
            return null;
        }
    }

    /// <summary>Reads the requested small ASCII tag, returning an empty array on truncation.</summary>
    /// <param name="reader">The borrowed header reader.</param>
    /// <param name="count">The expected tag length.</param>
    /// <returns>The complete tag or an empty array.</returns>
    private static byte[] ReadAscii(BinaryReader reader, int count)
    {
        var bytes = reader.ReadBytes(count);
        return bytes.Length == count ? bytes : [];
    }
}