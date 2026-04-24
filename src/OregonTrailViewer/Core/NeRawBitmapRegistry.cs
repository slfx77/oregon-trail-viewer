namespace OregonTrailViewer.Core;

/// <summary>
///     Raw RT_RCDATA indexed-bitmap registry for the 16-bit NE binaries
///     (OREGONSP.DLL primarily). Parallel to <see cref="PeRawBitmapRegistry"/>:
///     same record shape, same lookup interface, different ID set seeded from
///     the 16-bit Ghidra pipeline under <c>tools/ghidra/otwin/output/</c>.
///     <para/>
///     Hunt-target dimensions are sourced from
///     <c>tools/ghidra/otwin/output/hunttarget_asset_dump_dll/hunt_target_sprites.csv</c>,
///     itself derived from the 32-bit twin and verified against:
///     <list type="bullet">
///       <item>The 10-word height table found in OREGON.EXE at <c>0023:15aa</c>
///         (file offset 0x467aa) — bytes match the 32-bit heights exactly.</item>
///       <item>OREGONSP.DLL RT_RCDATA payload sizes — match the 32-bit
///         <c>pixel_bytes</c> for all 20 hunt targets (with 0–3 trailing
///         palette-0 pixels in some bottom rows).</item>
///     </list>
///     Other resource categories (location backgrounds, event images, etc.)
///     are not yet seeded; they fall through to the "unsupported RT_RCDATA"
///     scanner path until their dimensions are recovered through a follow-up
///     Ghidra pass.
/// </summary>
public static class NeRawBitmapRegistry
{
    private static readonly Dictionary<ushort, RawBitmapDefinition> Definitions = Build();

    public static IRawBitmapRegistry Instance { get; } = new Adapter();

    public static bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
    {
        return Definitions.TryGetValue(resourceId, out definition!);
    }

    private static Dictionary<ushort, RawBitmapDefinition> Build()
    {
        var map = new Dictionary<ushort, RawBitmapDefinition>();
        AddHuntTargetSprites(map);
        return map;
    }

    private static void AddHuntTargetSprites(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 10 target types × 2 directions (primary + mirror). Each entry is an
        // 8-bit paletted filmstrip with a fixed sheet width. Heights match the
        // table in OREGON.EXE at 0023:15aa; widths are derived from the 32-bit
        // twin and verified against OREGONSP.DLL payload sizes (see file-level
        // doc-comment for evidence trail).
        // Source: tools/ghidra/otwin/output/hunttarget_asset_dump_dll/hunt_target_sprites.csv
        var entries = new (ushort Id, int Width, int Height, string Label)[]
        {
            (0x07D0, 188, 23, "Hunt target rabbit primary"),
            (0x07D1, 196, 19, "Hunt target squirrel primary"),
            (0x07D2, 236, 37, "Hunt target brush_obstacle primary"),
            (0x07D3, 524, 38, "Hunt target bison primary"),
            (0x07D4, 504, 47, "Hunt target deer primary"),
            (0x07D5, 416, 43, "Hunt target antelope primary"),
            (0x07D6, 524, 50, "Hunt target elk primary"),
            (0x07D7, 520, 26, "Hunt target bear primary"),
            (0x07D8, 396, 38, "Hunt target duck primary"),
            (0x07D9, 300, 30, "Hunt target upland_bird primary"),
            (0x0834, 160, 20, "Hunt target rabbit mirror"),
            (0x0835, 180, 18, "Hunt target squirrel mirror"),
            (0x0836, 236, 37, "Hunt target brush_obstacle mirror"),
            (0x0837, 468, 34, "Hunt target bison mirror"),
            (0x0838, 452, 42, "Hunt target deer mirror"),
            (0x0839, 384, 40, "Hunt target antelope mirror"),
            (0x083A, 488, 47, "Hunt target elk mirror"),
            (0x083B, 440, 22, "Hunt target bear mirror"),
            (0x083C, 336, 32, "Hunt target duck mirror"),
            (0x083D, 264, 26, "Hunt target upland_bird mirror"),
        };

        foreach (var (id, width, height, label) in entries)
        {
            map[id] = new RawBitmapDefinition(
                id,
                "Hunt target sprite",
                FixedWidth: width,
                Height: height,
                DisplayPrefix: label);
        }
    }

    private sealed class Adapter : IRawBitmapRegistry
    {
#pragma warning disable S2325, S3218 // Interface method, intentionally named to match the public static TryGet.
        public bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
            => NeRawBitmapRegistry.TryGet(resourceId, out definition);
#pragma warning restore S2325, S3218
    }
}
