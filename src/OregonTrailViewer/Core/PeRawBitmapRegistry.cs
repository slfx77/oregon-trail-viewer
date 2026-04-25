namespace OregonTrailViewer.Core;

/// <summary>
///     Single source of truth for raw RT_RCDATA indexed-bitmap resources
///     whose on-disk payload carries no header — the game's compiled C code
///     loads them by resource id and blits with hardcoded dimensions. Every
///     id we surface in the viewer is defined here.
///     Entries fall into two shapes:
///       - Fixed-dimension bitmaps (hunt backgrounds, location backgrounds,
///         event images): both <see cref="RawBitmapDefinition.FixedWidth"/>
///         and <see cref="RawBitmapDefinition.Height"/> are known up front.
///       - Filmstrip sprites (hunt target primary/mirror sheets): only
///         <see cref="RawBitmapDefinition.Height"/> is fixed;
///         <see cref="RawBitmapDefinition.FixedWidth"/> is null and the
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

        // Layout 0x12C0 (events 0x0002..0x0022). Gap ids (0x4EF1, 0x4EFE,
        // 0x4F05..0x4F07, 0x4F09) were originally excluded as unreferenced by
        // the 32-bit event table, but the payloads exist in OREGONSP.DLL at
        // the same 300×228 dimensions — surface them anyway for the "every
        // paletted bitmap" completeness goal.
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

    private static readonly Dictionary<ushort, RawBitmapDefinition> Definitions = Build();

    public static IReadOnlyDictionary<ushort, RawBitmapDefinition> ById => Definitions;

    public static IRawBitmapRegistry Instance { get; } = new Adapter();

    public static bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
    {
        return Definitions.TryGetValue(resourceId, out definition!);
    }

    private sealed class Adapter : IRawBitmapRegistry
    {
#pragma warning disable S2325, S3218 // Interface method, intentionally named to match the public static TryGet.
        public bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
            => PeRawBitmapRegistry.TryGet(resourceId, out definition);
#pragma warning restore S2325, S3218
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
        // 4 painted scene illustrations at 300×177, stored at unusually low
        // resource ids (0x0001..0x0004). Discovered by cut-content survey.
        // Visually: 0x0001/0x0002 are settler-arrival vignettes (covered
        // wagon + oxen approaching a wooden fort, wheat fields, mountains);
        // 0x0003 is a snowy pine-forest scene; 0x0004 is a red-rock cliff
        // coast. Plausibly the title-card series or About-screen rotation.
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
        // Single 376×229 illustration paired with the "Burying and Mourning
        // the Dead" event (layout 0x12C3 owns the four 300×228 panels at
        // 0x3CD2..0x3CD5; 0x3CD6 sits one id past them). Visually: an
        // abandoned wagon with scattered animal bones in tall grass under
        // mountains. Stored as 376×229 = 86104 pixel bytes inside an 86528-
        // byte sector. Discovered by cut-content survey.
        map[0x3CD6] = new RawBitmapDefinition(0x3CD6, "Trail incident illustration", 376, 229,
            DisplayPrefix: "Trail tragedy scene");
    }

    private static void AddOverlandTravelTransition(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12th overland travel sprite frame at 0x3B11, sitting in the gap
        // between the 5 base frames (0x3AFE..0x3B02) and the 6 overlay
        // frames (0x3B12..0x3B17). 67×25 stored with 1 byte trailing
        // padding, same format as the others. Unreferenced by the
        // overland-travel descriptor chain; discovered by cut-content
        // survey.
        map[0x3B11] = new RawBitmapDefinition(0x3B11, "Overland travel sprite", 67, 25,
            DisplayPrefix: "Travel transition frame");
    }

    private static void AddGuidebookIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 23 paletted character portraits accompanying the trail-guide text
        // at 0x5654..0x569C (one per guide entry). Real dimensions 196×250
        // = 49000 pixel bytes; the resource is allocated to a 49152-byte
        // sector with the trailing 152 bytes unused. Width recovered by
        // autocorrelation peak at stride 196 (score 5.18 vs 20+ for any
        // other candidate). These have no 0x07D2 descriptor and no entry
        // in the 32-bit asset dumps — discovered by cut-content survey.
        for (var i = 0; i < 23; i++)
        {
            var id = (ushort)(0x3F35 + i);
            map[id] = new RawBitmapDefinition(id, "Guidebook illustration", 196, 250,
                DisplayPrefix: $"Guidebook illustration {i}");
        }
    }

    private static void AddRiverCrossingAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // River-crossing minigame (ford / float / ferry at the small rivers
        // like Kansas, Big Blue, Snake). Distinct from the Columbia rafting
        // minigame (0x0BB8..0x0C21). Resource ids and per-frame dimensions
        // recovered from src/otwin/reconstructed/river/river_crossing_graphics.cpp
        // at OtCreateRiverCrossingState (0x004285a0). Stored strip widths are
        // per_frame_width × columns_per_row; columns are encoded in the
        // blitter's sprite-extraction math, so we surface the stored
        // (filmstrip) width here.
        const string layerCategory = "River crossing layer";
        const string wagonCategory = "River crossing wagon";
        const string crashCategory = "River crossing crash piece";

        map[0x4E36] = new RawBitmapDefinition(0x4E36, "River crossing backdrop", 300, 177);
        map[0x4E37] = new RawBitmapDefinition(0x4E37, layerCategory, 110, 74,
            DisplayPrefix: "River primary layer");
        map[0x4E38] = new RawBitmapDefinition(0x4E38, layerCategory, 110, 74,
            DisplayPrefix: "River secondary layer");

        // Wagon animation strips: ford has 4 frames, ferry + float single-frame.
        map[0x4E2F] = new RawBitmapDefinition(0x4E2F, wagonCategory, 436, 69,
            DisplayPrefix: "River ford wagon (4 frames)");
        map[0x4E2C] = new RawBitmapDefinition(0x4E2C, wagonCategory, 109, 69,
            DisplayPrefix: "River ferry wagon");
        map[0x4E2A] = new RawBitmapDefinition(0x4E2A, wagonCategory, 109, 69,
            DisplayPrefix: "River float wagon");

        // Loss variants shown when the crossing fails; columns vary by mode.
        map[0x4E30] = new RawBitmapDefinition(0x4E30, wagonCategory, 327, 69,
            DisplayPrefix: "River loss ford wagon (3 frames)");
        map[0x4E2D] = new RawBitmapDefinition(0x4E2D, wagonCategory, 218, 69,
            DisplayPrefix: "River loss ferry wagon (2 frames)");
        map[0x4E2B] = new RawBitmapDefinition(0x4E2B, wagonCategory, 109, 69,
            DisplayPrefix: "River loss float wagon");

        // Crash debris pieces drawn on top of a failed crossing.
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
        // 0x4B00 + terrain*0x0A. Terrain 9 variants 4 and 5 (0x4B5E,
        // 0x4B5F) are unreferenced by the 32-bit hunt spawn table but the
        // payloads exist in OREGONSP.DLL at the expected 580×306 — surface
        // them rather than silently drop.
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
        // 17 routes × 4 unique slot bitmaps at 300×177, base ids
        // 0x3C28 + route*0x0A + slot. Routes 0, 3, 5, 6 each additionally
        // reference slots 4 and 5 (longer animation loops, or unreferenced
        // but present in the container — route 6's extras 0x3C68/0x3C69
        // fall in the latter bucket).
        var extraSlotRoutes = new[] { 0x0000, 0x0003, 0x0005, 0x0006 };
        for (var route = 0; route < 17; route++)
        {
            var routeBase = 0x3C28 + route * 0x0A;
            var slotCount = Array.IndexOf(extraSlotRoutes, route) >= 0 ? 6 : 4;
            for (var slot = 0; slot < slotCount; slot++)
            {
                var id = (ushort)(routeBase + slot);
                map[id] = new RawBitmapDefinition(id, "Location background", 300, 177);
            }
        }
    }

    private static void AddEventImages(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 34 trail events × up to 4 slots referencing RT_RCDATA ids. All
        // slots share the same on-screen region via layout descriptors
        // 0x12C0 and 0x12C3 (both 300×228 in Oregon32.exe). Ids enumerated
        // from trail_event_images.csv — a range check would over-match
        // gaps like 0x4EF1 or 0x4EFE.
        foreach (var id in EventImageIds)
        {
            map[id] = new RawBitmapDefinition(id, "Event image", 300, 228);
        }
    }

    private static void AddRaftingAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // River-fording minigame: one background, five sprite filmstrips
        // (ox/wagon/raft/ferry animations), and a river-surface strip. All
        // fixed-dimension (filmstrips here are pre-dimensioned rather than
        // recovered from size, since the CSV gives us exact values).
        // Source: tools/ghidra/otwin32/output/rafting_asset_dump/rafting_assets.csv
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
            map[primaryId] = new RawBitmapDefinition(
                primaryId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: primaryHeights[target],
                DisplayPrefix: $"Hunt target {target} primary");
            map[mirrorId] = new RawBitmapDefinition(
                mirrorId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: mirrorHeights[target],
                DisplayPrefix: $"Hunt target {target} mirror");
        }

        // Hunt projectile (bullet): single 5×5 indexed sprite spawned by
        // the shoot code (sprite type 0x63). Payload is 40 bytes = stride 8
        // × 5 rows, with 0xE1 transparent corners framing an opaque plus.
        map[0x0898] = new RawBitmapDefinition(0x0898, "Hunt projectile", 5, 5);
    }

    private static void AddTrailMapAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Trail map overview: single 300×133 paletted bitmap blitted at
        // screen offset (59, 68) by composite descriptor 0x0FA2. The raw
        // RCDATA is actually ~60 KB (300×200) but the game only blits the
        // top 300×133 region; staying with 300×133 matches the on-screen
        // render faithfully.
        // Source: tools/ghidra/otwin32/output/trailmap_asset_dump/trail_map_assets.csv
        map[0x3B60] = new RawBitmapDefinition(0x3B60, "Trail map", 300, 133);
    }

    private static void AddOverlandTravelAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Overland travel scene: two parallax background strips plus two
        // sets of animated sprite frames (primary wagon/ox cycle and a
        // weather/state overlay cycle). Layout lives in composite viewport
        // 0x0FA7. The route progress strip at 0x3B0F is NOT included here
        // because a standard 0x07D2 descriptor (route_visual 0x3B0F) already
        // points at that bitmap — the existing descriptor pipeline extracts
        // it, and a registry entry would produce a duplicate tree node.
        // Source: tools/ghidra/otwin32/output/travel_asset_dump/trail_travel_assets.csv
        const string backgroundCategory = "Overland travel background";
        const string spriteCategory = "Overland travel sprite";

        map[0x3B2E] = new RawBitmapDefinition(0x3B2E, backgroundCategory, 637, 14,
            DisplayPrefix: "Travel base layer 0");
        map[0x3B2F] = new RawBitmapDefinition(0x3B2F, backgroundCategory, 787, 6,
            DisplayPrefix: "Travel base layer 1");

        // Animated base frames (5): the primary wagon/ox animation cycle.
        for (var frame = 0; frame < 5; frame++)
        {
            var id = (ushort)(0x3AFE + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel frame {frame}");
        }

        // Overlay frames (6): weather/state overlay cycle played on top of
        // the base animation.
        for (var frame = 0; frame < 6; frame++)
        {
            var id = (ushort)(0x3B12 + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel overlay {frame}");
        }
    }

    private static void AddTrailMapFrameAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12 animated "you-are-here" pointer frames displayed on top of the
        // trail map. Frame 0x109A is a placeholder descriptor with
        // bitmap_id=0; the game rotates RCDATA ids 0x3CF1..0x3CFC into the
        // slot at runtime. No 0x07D2 descriptor points at these bitmaps so
        // they need registry entries.
        // Source: tools/ghidra/otwin32/output/trailui_asset_dump/trail_ui_assets.csv
        for (var frame = 0; frame < 12; frame++)
        {
            var id = (ushort)(0x3CF1 + frame);
            map[id] = new RawBitmapDefinition(id, "Trail map pointer", 32, 32,
                DisplayPrefix: $"Trail map pointer {frame}");
        }
    }

    private static void AddShopLocationBackdrops(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Full-screen 620×381 backdrops shown at fort/trading-post stops.
        // Only 6 forts actually have unique backdrops; the remaining 12
        // route entries point at bitmap id 0x0000 and fall back to the
        // generic location animation. Referenced via custom-type 0x04B0
        // route resources (NOT 0x07D2 descriptors), so the existing
        // descriptor pipeline does not reach them.
        // Source: tools/ghidra/otwin32/output/shop_asset_dump/shop_location_images.csv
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
            map[id] = new RawBitmapDefinition(id, "Shop location backdrop", 620, 381,
                DisplayPrefix: $"Shop backdrop {name}");
        }
    }
}

