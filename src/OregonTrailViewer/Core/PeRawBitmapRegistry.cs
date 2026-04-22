namespace OregonTrailViewer.Core;

/// <summary>
///     Single source of truth for raw RT_RCDATA indexed-bitmap resources
///     whose on-disk payload carries no header — the game's compiled C code
///     loads them by resource id and blits with hardcoded dimensions. Every
///     id we surface in the viewer is defined here.
///     Entries fall into two shapes:
///       - Fixed-dimension bitmaps (hunt backgrounds, location backgrounds,
///         event images): both <see cref="PeRawBitmapDefinition.FixedWidth"/>
///         and <see cref="PeRawBitmapDefinition.Height"/> are known up front.
///       - Filmstrip sprites (hunt target primary/mirror sheets): only
///         <see cref="PeRawBitmapDefinition.Height"/> is fixed;
///         <see cref="PeRawBitmapDefinition.FixedWidth"/> is null and the
///         scanner derives the strip width at runtime as
///         <c>payload_size / height</c>.
///     Data sourced from the Ghidra dumps under
///     <c>tools/ghidra/otwin32/output/</c>:
///       - <c>hunt_asset_dump/hunt_backgrounds.csv</c>
///       - <c>location_asset_dump/location_images.csv</c>
///       - <c>event_asset_dump/trail_event_images.csv</c>
///       - <c>hunttarget_asset_dump/hunt_target_sprites.csv</c>
/// </summary>
public static class PeRawBitmapRegistry
{
    private static readonly ushort[] EventImageIds =
    [
        // Layout 0x12C3 (event 0x0001 "Burying and Mourning the Dead").
        0x3CD2, 0x3CD3, 0x3CD4, 0x3CD5,

        // Layout 0x12C0 (events 0x0002..0x0022).
        0x4EE8, 0x4EE9, 0x4EEA, 0x4EEB, 0x4EEC, 0x4EED, 0x4EEE, 0x4EEF,
        0x4EF0, 0x4EF2, 0x4EF3, 0x4EF4, 0x4EF5, 0x4EF6, 0x4EF7, 0x4EF8,
        0x4EF9, 0x4EFA, 0x4EFB, 0x4EFC, 0x4EFD, 0x4EFF,
        0x4F00, 0x4F01, 0x4F02, 0x4F03, 0x4F04, 0x4F08,
        0x4F0A, 0x4F0B, 0x4F0C, 0x4F0D, 0x4F0E, 0x4F0F,
        0x4F10, 0x4F11, 0x4F12, 0x4F13, 0x4F14, 0x4F15, 0x4F16, 0x4F17,
        0x4F18, 0x4F19, 0x4F1A, 0x4F1B, 0x4F1C, 0x4F1D, 0x4F1E, 0x4F1F,
        0x4F20, 0x4F21, 0x4F22, 0x4F23, 0x4F24, 0x4F25, 0x4F26, 0x4F27,
        0x4F28, 0x4F29, 0x4F2A, 0x4F2B,
    ];

    private static readonly Dictionary<ushort, PeRawBitmapDefinition> Definitions = Build();

    public static IReadOnlyDictionary<ushort, PeRawBitmapDefinition> ById => Definitions;

    public static bool TryGet(ushort resourceId, out PeRawBitmapDefinition definition)
    {
        return Definitions.TryGetValue(resourceId, out definition!);
    }

    private static Dictionary<ushort, PeRawBitmapDefinition> Build()
    {
        var map = new Dictionary<ushort, PeRawBitmapDefinition>();
        AddHuntBackgrounds(map);
        AddLocationBackgrounds(map);
        AddEventImages(map);
        AddHuntTargetSprites(map);
        AddRaftingAssets(map);
        return map;
    }

    private static void AddHuntBackgrounds(Dictionary<ushort, PeRawBitmapDefinition> map)
    {
        // 10 terrain classes × 6 seasonal variants at 580×306, base ids
        // 0x4B00 + terrain*0x0A. Terrain 9 has only 4 variants.
        for (var terrain = 0; terrain < 10; terrain++)
        {
            var variants = terrain == 9 ? 4 : 6;
            for (var v = 0; v < variants; v++)
            {
                var id = (ushort)(0x4B00 + terrain * 0x0A + v);
                map[id] = new PeRawBitmapDefinition(id, "Hunt background", 580, 306);
            }
        }
    }

    private static void AddLocationBackgrounds(Dictionary<ushort, PeRawBitmapDefinition> map)
    {
        // 17 routes × 4 unique slot bitmaps at 300×177, base ids
        // 0x3C28 + route*0x0A + slot. A handful of routes also reference
        // two "extra" ids at base+4, base+5 for longer animation loops.
        var extraSlotRoutes = new[] { 0x0000, 0x0003, 0x0005 };
        for (var route = 0; route < 17; route++)
        {
            var routeBase = 0x3C28 + route * 0x0A;
            var slotCount = Array.IndexOf(extraSlotRoutes, route) >= 0 ? 6 : 4;
            for (var slot = 0; slot < slotCount; slot++)
            {
                var id = (ushort)(routeBase + slot);
                map[id] = new PeRawBitmapDefinition(id, "Location background", 300, 177);
            }
        }
    }

    private static void AddEventImages(Dictionary<ushort, PeRawBitmapDefinition> map)
    {
        // 34 trail events × up to 4 slots referencing RT_RCDATA ids. All
        // slots share the same on-screen region via layout descriptors
        // 0x12C0 and 0x12C3 (both 300×228 in Oregon32.exe). Ids enumerated
        // from trail_event_images.csv — a range check would over-match
        // gaps like 0x4EF1 or 0x4EFE.
        foreach (var id in EventImageIds)
        {
            map[id] = new PeRawBitmapDefinition(id, "Event image", 300, 228);
        }
    }

    private static void AddRaftingAssets(Dictionary<ushort, PeRawBitmapDefinition> map)
    {
        // River-fording minigame: one background, five sprite filmstrips
        // (ox/wagon/raft/ferry animations), and a river-surface strip. All
        // fixed-dimension (filmstrips here are pre-dimensioned rather than
        // recovered from size, since the CSV gives us exact values).
        // Source: tools/ghidra/otwin32/output/rafting_asset_dump/rafting_assets.csv
        const string spriteCategory = "Rafting sprite";
        map[0x0BB8] = new PeRawBitmapDefinition(0x0BB8, "Rafting background", 541, 384);
        map[0x0C1C] = new PeRawBitmapDefinition(0x0C1C, spriteCategory, 432, 61,
            DisplayPrefix: "Rafting sprite sheet 0");
        map[0x0C1D] = new PeRawBitmapDefinition(0x0C1D, spriteCategory, 378, 24,
            DisplayPrefix: "Rafting sprite sheet 1");
        map[0x0C1E] = new PeRawBitmapDefinition(0x0C1E, spriteCategory, 315, 23,
            DisplayPrefix: "Rafting sprite sheet 2");
        map[0x0C1F] = new PeRawBitmapDefinition(0x0C1F, spriteCategory, 434, 28,
            DisplayPrefix: "Rafting sprite sheet 3");
        map[0x0C20] = new PeRawBitmapDefinition(0x0C20, spriteCategory, 11, 11,
            DisplayPrefix: "Rafting sprite sheet 4");
        map[0x0C21] = new PeRawBitmapDefinition(0x0C21, "Rafting river strip", 576, 152);
    }

    private static void AddHuntTargetSprites(Dictionary<ushort, PeRawBitmapDefinition> map)
    {
        // 10 target types × 2 directions (primary + mirror). Each RCDATA is
        // an 8-bit paletted filmstrip of N animation frames laid out
        // horizontally at a fixed strip height; the strip width varies per
        // sprite and is recovered at scan time from the payload size.
        // Transparent palette index for these sheets is 0xE1.
        int[] primaryHeights = [23, 19, 37, 38, 47, 43, 50, 26, 38, 30];
        int[] mirrorHeights = [20, 18, 37, 34, 42, 40, 47, 22, 32, 26];

        for (var target = 0; target < 10; target++)
        {
            var primaryId = (ushort)(0x07D0 + target);
            var mirrorId = (ushort)(0x0834 + target);
            map[primaryId] = new PeRawBitmapDefinition(
                primaryId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: primaryHeights[target],
                DisplayPrefix: $"Hunt target {target} primary");
            map[mirrorId] = new PeRawBitmapDefinition(
                mirrorId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: mirrorHeights[target],
                DisplayPrefix: $"Hunt target {target} mirror");
        }

        // Hunt projectile (bullet): single 5×5 indexed sprite spawned by
        // the shoot code (sprite type 0x63). Payload is 40 bytes = stride 8
        // × 5 rows, with 0xE1 transparent corners framing an opaque plus.
        map[0x0898] = new PeRawBitmapDefinition(0x0898, "Hunt projectile", 5, 5);
    }

}

/// <summary>
///     Single entry in <see cref="PeRawBitmapRegistry"/>. When
///     <see cref="FixedWidth"/> is null the bitmap is a variable-width
///     filmstrip and the scanner computes the width from the payload size
///     divided by <see cref="Height"/>. <see cref="DisplayPrefix"/>
///     overrides the default tree label (which is
///     <c>"{Category} 0x{ResourceId:X4}"</c>) for cases where more specific
///     naming is useful.
/// </summary>
public sealed record PeRawBitmapDefinition(
    ushort ResourceId,
    string Category,
    int? FixedWidth,
    int Height,
    string? DisplayPrefix = null);
