using System.Globalization;
using OregonTrailViewer.Core;

namespace OregonTrailViewer.NeDump;

/// <summary>
///     Companion to <c>tools/otassetdump</c> for the 16-bit NE binaries:
///     enumerates RT_RCDATA entries via <see cref="ResourceContainer.Load"/>
///     and emits a CSV (per-category, schema mirrors the 32-bit twin) plus
///     raw payload BMPs.
/// </summary>
internal static class Program
{
    private static int Main(string[] args)
    {
        if (!TryParseArgs(args, out var options, out var error))
        {
            Console.Error.WriteLine(error);
            PrintUsage(Console.Error);
            return 2;
        }

        if (!File.Exists(options.BinaryPath))
        {
            Console.Error.WriteLine($"Binary not found: {options.BinaryPath}");
            return 1;
        }

        Directory.CreateDirectory(options.OutputDir);

        try
        {
            return options.Category switch
            {
                "hunttarget" => DumpHuntTargets(options),
                _ => UnknownCategory(options.Category)
            };
        }
        catch (Exception ex)
        {
            Console.Error.WriteLine($"otnedump failed: {ex.Message}");
            return 1;
        }
    }

    private static int DumpHuntTargets(Options options)
    {
        using var module = ResourceContainer.Load(options.BinaryPath);
        if (module.Format != ContainerFormat.Ne)
        {
            Console.Error.WriteLine($"{options.BinaryPath} is not an NE binary (format={module.Format}).");
            return 1;
        }

        var dumpDir = Path.Combine(options.OutputDir, "hunttarget_asset_dump_dll");
        var bitmapsDir = Path.Combine(dumpDir, "bitmaps");
        Directory.CreateDirectory(bitmapsDir);

        var csvPath = Path.Combine(dumpDir, "hunt_target_sprites.csv");
        using var csv = new StreamWriter(csvPath);
        csv.WriteLine("# OREGONSP.DLL hunt target sprite manifest (otnedump)");
        csv.WriteLine($"# Source binary: {options.BinaryPath}");
        csv.WriteLine($"# Generated: {DateTime.UtcNow:yyyy-MM-ddTHH:mm:ssZ}");
        csv.WriteLine("resource_id,frame_height,sheet_width,allocated_bytes,trimmed_bytes,csv_pixel_bytes,bmp_file");

        var written = 0;
        foreach (var (id, definition) in EnumerateHuntTargets())
        {
            var allocated = module.GetResourceSize(PeResources.RtRcData, id);
            if (allocated == 0)
            {
                Console.Error.WriteLine($"warn: 0x{id:X4} not present in {options.BinaryPath}");
                continue;
            }

            var payload = module.LoadResource(PeResources.RtRcData, id);
            var trimmed = payload.Length;
            while (trimmed > 0 && payload[trimmed - 1] == 0) trimmed--;

            var width = definition.FixedWidth ?? trimmed / definition.Height;
            var pixelBytes = width * definition.Height;
            var bmpName = $"hunt_target_{id:x4}.bmp";
            var bmpPath = Path.Combine(bitmapsDir, bmpName);
            WriteIndexedBmp(bmpPath, payload, width, definition.Height);

            csv.WriteLine(string.Create(CultureInfo.InvariantCulture,
                $"0x{id:X4},{definition.Height},{width},{allocated},{trimmed},{pixelBytes},bitmaps/{bmpName}"));
            written++;
        }

        Console.WriteLine($"Wrote {written} hunt-target rows + bitmaps to {dumpDir}");
        return 0;
    }

    private static IEnumerable<(ushort Id, RawBitmapDefinition Definition)> EnumerateHuntTargets()
    {
        for (ushort id = 0x07D0; id <= 0x07D9; id++)
        {
            if (NeRawBitmapRegistry.TryGet(id, out var def)) yield return (id, def);
        }

        for (ushort id = 0x0834; id <= 0x083D; id++)
        {
            if (NeRawBitmapRegistry.TryGet(id, out var def)) yield return (id, def);
        }
    }

    private static void WriteIndexedBmp(string path, byte[] pixels, int width, int height)
    {
        // Emits a "BM" file with BITMAPINFOHEADER + identity 256-color
        // grayscale palette + the raw indexed pixel rows. The viewer's
        // PalettedImageRenderer prefers a real palette, but this output is
        // for verification dumps where a palette-less greyscale gives an
        // immediately useful visual. Rows are bottom-up with a 4-byte
        // stride pad, matching the on-disk layout the game uses.
        const int FileHeader = 14;
        const int InfoHeader = 40;
        const int PaletteBytes = 256 * 4;
        var stride = (width + 3) / 4 * 4;
        var imageBytes = stride * height;
        var dataOffset = FileHeader + InfoHeader + PaletteBytes;
        var fileSize = dataOffset + imageBytes;

        using var stream = File.Create(path);
        using var writer = new BinaryWriter(stream);

        writer.Write((byte)'B');
        writer.Write((byte)'M');
        writer.Write(fileSize);
        writer.Write(0);
        writer.Write(dataOffset);

        writer.Write(InfoHeader);
        writer.Write(width);
        writer.Write(height);
        writer.Write((short)1);
        writer.Write((short)8);
        writer.Write(0);
        writer.Write(imageBytes);
        writer.Write(2835);
        writer.Write(2835);
        writer.Write(256);
        writer.Write(0);

        for (var i = 0; i < 256; i++)
        {
            var v = (byte)i;
            writer.Write(v);
            writer.Write(v);
            writer.Write(v);
            writer.Write((byte)0);
        }

        var rowBuffer = new byte[stride];
        for (var row = 0; row < height; row++)
        {
            var src = row * stride;
            var copyLen = Math.Min(stride, pixels.Length - src);
            if (copyLen > 0)
            {
                Array.Copy(pixels, src, rowBuffer, 0, copyLen);
            }
            for (var i = copyLen; i < stride; i++) rowBuffer[i] = 0;

            writer.Write(rowBuffer);
        }
    }

    private static int UnknownCategory(string category)
    {
        Console.Error.WriteLine($"Unknown category '{category}'. Supported: hunttarget");
        return 2;
    }

    private static bool TryParseArgs(string[] args, out Options options, out string error)
    {
        options = new Options();
        error = string.Empty;
        for (var i = 0; i < args.Length; i++)
        {
            switch (args[i])
            {
                case "--binary":
                    if (++i >= args.Length) { error = "--binary requires a value"; return false; }
                    options.BinaryPath = args[i];
                    break;
                case "--output":
                    if (++i >= args.Length) { error = "--output requires a value"; return false; }
                    options.OutputDir = args[i];
                    break;
                case "--category":
                    if (++i >= args.Length) { error = "--category requires a value"; return false; }
                    options.Category = args[i];
                    break;
                case "-h":
                case "--help":
                    options.WantsHelp = true;
                    break;
                default:
                    error = $"Unknown argument: {args[i]}";
                    return false;
            }
        }

        if (options.WantsHelp) return true;
        if (string.IsNullOrEmpty(options.BinaryPath)) { error = "--binary is required"; return false; }
        if (string.IsNullOrEmpty(options.OutputDir)) { error = "--output is required"; return false; }
        if (string.IsNullOrEmpty(options.Category)) { error = "--category is required"; return false; }
        return true;
    }

    private static void PrintUsage(TextWriter writer)
    {
        writer.WriteLine("usage: otnedump --binary <path> --output <dir> --category <name>");
        writer.WriteLine("  Categories: hunttarget");
    }

    private sealed class Options
    {
        public string BinaryPath { get; set; } = string.Empty;
        public string OutputDir { get; set; } = string.Empty;
        public string Category { get; set; } = string.Empty;
        public bool WantsHelp { get; set; }
    }
}
