namespace OregonTrailViewer.Core;

/// <summary>
///     Raw RT_RCDATA indexed-bitmap registry for the 16-bit NE binaries
///     (OREGONSP.DLL, OREGON.EXE). Parallel to <see cref="PeRawBitmapRegistry"/>:
///     same record shape, same lookup interface, ID set seeded from the
///     16-bit Ghidra pipeline under <c>tools/ghidra/otwin/output/</c>.
///     <para/>
///     The 16-bit asset bitmaps are byte-for-byte identical to the 1995
///     32-bit twin's for the categories below: hunt backgrounds, event
///     images, hunt-target sprites, rafting, overland travel, trail-map
///     pointer frames, hunt projectile. Verified by matching trimmed
///     RT_RCDATA payload sizes against the 32-bit
///     <c>pixel_bytes</c> in
///     <c>tools/ghidra/otwin32/output/*_dump/*.csv</c>. Hunt-target heights
///     are also independently confirmed by the table in OREGON.EXE at
///     <c>0023:15aa</c> (file offset 0x467aa).
///     <para/>
///     A handful of categories diverge from the 32-bit dimensions:
///     <list type="bullet">
///       <item>Shop location backdrops: 620×382 in NE vs 620×381 in PE
///         (one extra row).</item>
///       <item>Location background 0x3C28 (Independence): 300×178 in NE
///         vs 300×177 in PE.</item>
///       <item>4 location backgrounds present in PE are absent from the
///         NE binaries (0x3CA3, 0x3CAC, 0x3CAD, 0x3CB7).</item>
///     </list>
///     Some categories live in OREGON.EXE rather than OREGONSP.DLL:
///     trail map (0x3B60), overland travel (0x3AFE..0x3B17), trail-map
///     pointer frames (0x3CF1..0x3CFC). The scanner enumerates each NE
///     container independently so those IDs surface against this registry
///     when OREGON.EXE is scanned.
/// </summary>
public static class NeRawBitmapRegistry
{
    private static readonly ushort[] EventImageIds =
    [
        0x3CD2, 0x3CD3, 0x3CD4, 0x3CD5,

        // Layout 0x12C0 events; gap ids (0x4EF1, 0x4EFE, 0x4F05..0x4F07,
        // 0x4F09) were marked unreferenced in the 32-bit event table but
        // exist in OREGONSP.DLL at the expected 300×228 — surface them.
        0x4EE8, 0x4EE9, 0x4EEA, 0x4EEB, 0x4EEC, 0x4EED, 0x4EEE, 0x4EEF,
        0x4EF0, 0x4EF1, 0x4EF2, 0x4EF3, 0x4EF4, 0x4EF5, 0x4EF6, 0x4EF7,
        0x4EF8, 0x4EF9, 0x4EFA, 0x4EFB, 0x4EFC, 0x4EFD, 0x4EFE, 0x4EFF,
        0x4F00, 0x4F01, 0x4F02, 0x4F03, 0x4F04, 0x4F05, 0x4F06, 0x4F07,
        0x4F08, 0x4F09, 0x4F0A, 0x4F0B, 0x4F0C, 0x4F0D, 0x4F0E, 0x4F0F,
        0x4F10, 0x4F11, 0x4F12, 0x4F13, 0x4F14, 0x4F15, 0x4F16, 0x4F17,
        0x4F18, 0x4F19, 0x4F1A, 0x4F1B, 0x4F1C, 0x4F1D, 0x4F1E, 0x4F1F,
        0x4F20, 0x4F21, 0x4F22, 0x4F23, 0x4F24, 0x4F25, 0x4F26, 0x4F27,
        0x4F28, 0x4F29, 0x4F2A, 0x4F2B,
    ];

    private static readonly ushort[] LocationsAbsentInNe =
    [
        0x3CA3, 0x3CAC, 0x3CAD, 0x3CB7
    ];

    private static readonly Dictionary<ushort, RawBitmapDefinition> Definitions = Build();

    public static IRawBitmapRegistry Instance { get; } = new Adapter();

    public static bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
    {
        return Definitions.TryGetValue(resourceId, out definition!);
    }

    private static Dictionary<ushort, RawBitmapDefinition> Build()
    {
        var map = new Dictionary<ushort, RawBitmapDefinition>();
        AddHuntBackgrounds(map);
        AddLocationBackgrounds(map);
        AddEventImages(map);
        AddHuntTargetSprites(map);
        AddRaftingAssets(map);
        AddTrailMapAssets(map);
        AddOverlandTravelAssets(map);
        AddTrailMapFrameAssets(map);
        AddShopLocationBackdrops(map);
        AddRiverCrossingAssets(map);
        AddGuidebookIllustrations(map);
        AddSplashIllustrations(map);
        AddTrailIncidentIllustration(map);
        AddOverlandTravelTransition(map);
        return map;
    }

    private static void AddSplashIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 4 painted scene illustrations at 300×177 stashed at unusually low
        // ids (0x0001..0x0004). Likely the title-card / about-screen
        // rotation. Discovered by cut-content survey.
        var entries = new (ushort Id, string Label)[]
        {
            (0x0001, "Splash settler scene 1"),
            (0x0002, "Splash settler scene 2"),
            (0x0003, "Splash snowy forest"),
            (0x0004, "Splash red-rock coast"),
        };
        foreach (var (id, label) in entries)
        {
            map[id] = new RawBitmapDefinition(id, "Splash illustration", 300, 177,
                DisplayPrefix: label);
        }
    }

    private static void AddTrailIncidentIllustration(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Larger 376×229 illustration that sits one id past the
        // "Burying and Mourning the Dead" event panels (0x3CD2..0x3CD5).
        // Abandoned wagon + scattered bones in tall grass.
        map[0x3CD6] = new RawBitmapDefinition(0x3CD6, "Trail incident illustration", 376, 229,
            DisplayPrefix: "Trail tragedy scene");
    }

    private static void AddOverlandTravelTransition(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12th overland travel sprite at 0x3B11, sitting in the gap between
        // the 5 base frames (0x3AFE..0x3B02) and the 6 overlay frames
        // (0x3B12..0x3B17). Same 67×25 sprite layout as the others.
        map[0x3B11] = new RawBitmapDefinition(0x3B11, "Overland travel sprite", 67, 25,
            DisplayPrefix: "Travel transition frame");
    }

    private static void AddGuidebookIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 23 paletted character portraits at 196×250, one per trail-guide
        // text entry at 0x5654..0x569C. Stored payload = 49152 bytes with
        // 152 trailing footer/padding bytes (real pixels = 49000). Width
        // recovered by autocorrelation; verified visually (top-hat-with-
        // character portrait at 0x3F35).
        for (var i = 0; i < 23; i++)
        {
            var id = (ushort)(0x3F35 + i);
            map[id] = new RawBitmapDefinition(id, "Guidebook illustration", 196, 250,
                DisplayPrefix: $"Guidebook illustration {i}");
        }
    }

    private static void AddRiverCrossingAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // River-crossing minigame at the small fordable rivers (Kansas, Big
        // Blue, Snake, etc.) — distinct from the Columbia rafting minigame
        // (0x0BB8..0x0C21). All 13 resources live in OREGON.EXE, not
        // OREGONSP.DLL. Per-frame dimensions from the reconstructed
        // OtCreateRiverCrossingState (src/otwin/reconstructed/river/
        // river_crossing_graphics.cpp); stored strip widths verified against
        // OREGON.EXE RT_RCDATA payload sizes (all EXACT after trim).
        const string layerCategory = "River crossing layer";
        const string wagonCategory = "River crossing wagon";
        const string crashCategory = "River crossing crash piece";

        map[0x4E36] = new RawBitmapDefinition(0x4E36, "River crossing backdrop", 300, 177);
        map[0x4E37] = new RawBitmapDefinition(0x4E37, layerCategory, 110, 74,
            DisplayPrefix: "River primary layer");
        map[0x4E38] = new RawBitmapDefinition(0x4E38, layerCategory, 110, 74,
            DisplayPrefix: "River secondary layer");

        map[0x4E2F] = new RawBitmapDefinition(0x4E2F, wagonCategory, 436, 69,
            DisplayPrefix: "River ford wagon (4 frames)");
        map[0x4E2C] = new RawBitmapDefinition(0x4E2C, wagonCategory, 109, 69,
            DisplayPrefix: "River ferry wagon");
        map[0x4E2A] = new RawBitmapDefinition(0x4E2A, wagonCategory, 109, 69,
            DisplayPrefix: "River float wagon");

        map[0x4E30] = new RawBitmapDefinition(0x4E30, wagonCategory, 327, 69,
            DisplayPrefix: "River loss ford wagon (3 frames)");
        map[0x4E2D] = new RawBitmapDefinition(0x4E2D, wagonCategory, 218, 69,
            DisplayPrefix: "River loss ferry wagon (2 frames)");
        map[0x4E2B] = new RawBitmapDefinition(0x4E2B, wagonCategory, 109, 69,
            DisplayPrefix: "River loss float wagon");

        map[0x4E32] = new RawBitmapDefinition(0x4E32, crashCategory, 53, 24,
            DisplayPrefix: "River crash piece 1");
        map[0x4E33] = new RawBitmapDefinition(0x4E33, crashCategory, 37, 19,
            DisplayPrefix: "River crash piece 2");
        map[0x4E34] = new RawBitmapDefinition(0x4E34, crashCategory, 32, 27,
            DisplayPrefix: "River crash piece 3");
        map[0x4E35] = new RawBitmapDefinition(0x4E35, crashCategory, 18, 14,
            DisplayPrefix: "River crash piece 4");
    }

    private static void AddHuntBackgrounds(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 10 terrain classes × 6 seasonal variants at 580×306, base ids
        // 0x4B00 + terrain*0x0A. Terrain 9 variants 4 and 5 (0x4B5E/0x4B5F)
        // are not referenced by the 32-bit hunt spawn table but the payloads
        // exist in OREGONSP.DLL at 580×306 — surface them anyway.
        for (var terrain = 0; terrain < 10; terrain++)
        {
            for (var v = 0; v < 6; v++)
            {
                var id = (ushort)(0x4B00 + terrain * 0x0A + v);
                map[id] = new RawBitmapDefinition(id, "Hunt background", 580, 306);
            }
        }
    }

    private static void AddLocationBackgrounds(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 17 routes × 4 unique slot bitmaps at 300×177 (routes 0, 3, 5, 6
        // also have slots 4 and 5). Same shape as PE side except: 0x3C28 is
        // 300×178 in NE, and 4 ids are absent from OREGONSP.DLL.
        var extraSlotRoutes = new[] { 0x0000, 0x0003, 0x0005, 0x0006 };
        for (var route = 0; route < 17; route++)
        {
            var routeBase = 0x3C28 + route * 0x0A;
            var slotCount = Array.IndexOf(extraSlotRoutes, route) >= 0 ? 6 : 4;
            for (var slot = 0; slot < slotCount; slot++)
            {
                var id = (ushort)(routeBase + slot);
                if (Array.IndexOf(LocationsAbsentInNe, id) >= 0) continue;
                var height = id == 0x3C28 ? 178 : 177;
                map[id] = new RawBitmapDefinition(id, "Location background", 300, height);
            }
        }
    }

    private static void AddEventImages(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 34 events × up to 4 slots at 300×228. Identical to PE; verified by
        // exact payload-size match for all 66 entries.
        foreach (var id in EventImageIds)
        {
            map[id] = new RawBitmapDefinition(id, "Event image", 300, 228);
        }
    }

    private static void AddRaftingAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        const string spriteCategory = "Rafting sprite";
        map[0x0BB8] = new RawBitmapDefinition(0x0BB8, "Rafting background", 541, 384);
        map[0x0C1C] = new RawBitmapDefinition(0x0C1C, spriteCategory, 432, 61,
            DisplayPrefix: "Rafting sprite sheet 0");
        map[0x0C1D] = new RawBitmapDefinition(0x0C1D, spriteCategory, 378, 24,
            DisplayPrefix: "Rafting sprite sheet 1");
        map[0x0C1E] = new RawBitmapDefinition(0x0C1E, spriteCategory, 315, 23,
            DisplayPrefix: "Rafting sprite sheet 2");
        map[0x0C1F] = new RawBitmapDefinition(0x0C1F, spriteCategory, 434, 28,
            DisplayPrefix: "Rafting sprite sheet 3");
        map[0x0C20] = new RawBitmapDefinition(0x0C20, spriteCategory, 11, 11,
            DisplayPrefix: "Rafting sprite sheet 4");
        map[0x0C21] = new RawBitmapDefinition(0x0C21, "Rafting river strip", 576, 152);
    }

    private static void AddHuntTargetSprites(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 10 target types × 2 directions (primary + mirror). Heights match
        // the table in OREGON.EXE at 0023:15aa (file 0x467aa); widths come
        // from the 32-bit twin and are validated against OREGONSP.DLL
        // payload sizes for all 20 entries.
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

        // Hunt projectile (bullet): 5×5 indexed sprite, 8-byte stride × 5
        // rows. Matches PE side exactly.
        map[0x0898] = new RawBitmapDefinition(0x0898, "Hunt projectile", 5, 5);
    }

    private static void AddTrailMapAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Trail map overview (in OREGON.EXE, not OREGONSP.DLL): 60000 bytes
        // of paletted 300×200 data, of which the game blits the top 300×133.
        // Match the visible 32-bit shape.
        map[0x3B60] = new RawBitmapDefinition(0x3B60, "Trail map", 300, 133);
    }

    private static void AddOverlandTravelAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // In OREGON.EXE. All entries match the 32-bit dimensions exactly
        // (637×14 base layer 0, 787×6 base layer 1, 67×25 frames+overlays).
        const string backgroundCategory = "Overland travel background";
        const string spriteCategory = "Overland travel sprite";

        map[0x3B2E] = new RawBitmapDefinition(0x3B2E, backgroundCategory, 637, 14,
            DisplayPrefix: "Travel base layer 0");
        map[0x3B2F] = new RawBitmapDefinition(0x3B2F, backgroundCategory, 787, 6,
            DisplayPrefix: "Travel base layer 1");

        for (var frame = 0; frame < 5; frame++)
        {
            var id = (ushort)(0x3AFE + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel frame {frame}");
        }

        for (var frame = 0; frame < 6; frame++)
        {
            var id = (ushort)(0x3B12 + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel overlay {frame}");
        }
    }

    private static void AddTrailMapFrameAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12 animated "you-are-here" pointer frames at 32×32 (in OREGON.EXE).
        for (var frame = 0; frame < 12; frame++)
        {
            var id = (ushort)(0x3CF1 + frame);
            map[id] = new RawBitmapDefinition(id, "Trail map pointer", 32, 32,
                DisplayPrefix: $"Trail map pointer {frame}");
        }
    }

    private static void AddShopLocationBackdrops(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Fort/trading-post backdrops at 620×382 (one row taller than the
        // 32-bit twin). Six unique forts, identical id range.
        var forts = new (ushort Id, string Name)[]
        {
            (0x4A56, "Independence, Missouri"),
            (0x4A57, "Fort Boise"),
            (0x4A58, "Fort Laramie"),
            (0x4A59, "Fort Bridger / Fort Hall"),
            (0x4A5A, "Fort Kearney"),
            (0x4A5B, "Fort Walla Walla")
        };
        foreach (var (id, name) in forts)
        {
            map[id] = new RawBitmapDefinition(id, "Shop location backdrop", 620, 382,
                DisplayPrefix: $"Shop backdrop {name}");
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
