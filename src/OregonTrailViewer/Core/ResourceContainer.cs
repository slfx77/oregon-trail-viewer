using System.Buffers.Binary;

namespace OregonTrailViewer.Core;

/// <summary>
///     Factory that detects a binary's resource-container format and dispatches
///     to the appropriate managed loader. Metadata is read through bounded cursors;
///     referenced resource payloads are captured independently of the original file.
/// </summary>
public static class ResourceContainer
{
    public static IResourceContainer Load(string path, ushort? languageId = null)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var format = DetectFormat(path)
            ?? throw new InvalidOperationException(
                $"'{path}' is not a recognised PE or NE binary");
        IResourceContainer source = format switch
        {
            ContainerFormat.Pe => PeResources.Load(path),
            ContainerFormat.Ne => NeResources.Load(path),
            _ => throw new InvalidOperationException($"Unsupported container format {format}")
        };
        return languageId is { } language ? new LanguageResourceContainer(source, language, true) : source;
    }

    public static ContainerFormat? DetectFormat(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        try
        {
            using var stream = File.OpenRead(path);
            Span<byte> dos = stackalloc byte[2];
            if (stream.Read(dos) != 2 || dos[0] != (byte)'M' || dos[1] != (byte)'Z')
            {
                return null;
            }

            if (stream.Length < 0x40) return null;
            stream.Position = 0x3C;
            Span<byte> lfanewBytes = stackalloc byte[4];
            if (stream.Read(lfanewBytes) != 4) return null;
            var lfanew = BinaryPrimitives.ReadInt32LittleEndian(lfanewBytes);
            if (lfanew <= 0 || lfanew + 2 > stream.Length) return null;

            stream.Position = lfanew;
            Span<byte> sig = stackalloc byte[4];
            var read = stream.Read(sig);
            if (read >= 4 && sig[0] == (byte)'P' && sig[1] == (byte)'E' && sig[2] == 0 && sig[3] == 0)
            {
                return ContainerFormat.Pe;
            }

            if (read >= 2 && sig[0] == (byte)'N' && sig[1] == (byte)'E')
            {
                return ContainerFormat.Ne;
            }

            return null;
        }
        catch
        {
            return null;
        }
    }
}
