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
    private static readonly Dictionary<ushort, RawBitmapDefinition> Definitions = Build();
    private static readonly Dictionary<string, RawBitmapDefinition> NamedDefinitions = BuildNamed();

    public static IReadOnlyDictionary<ushort, RawBitmapDefinition> ById => Definitions;

    public static IReadOnlyDictionary<string, RawBitmapDefinition> ByName => NamedDefinitions;

    public static IRawBitmapRegistry Instance { get; } = new Adapter();

    public static bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
    {
        return Definitions.TryGetValue(resourceId, out definition!);
    }

    public static bool TryGet(string resourceName, out RawBitmapDefinition definition)
    {
        return NamedDefinitions.TryGetValue(resourceName, out definition!);
    }

    private sealed class Adapter : IRawBitmapRegistry
    {
#pragma warning disable S2325, S3218 // Interface methods, intentionally named to match the public static TryGet overloads.
        public bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
            => PeRawBitmapRegistry.TryGet(resourceId, out definition);

        public bool TryGet(string resourceName, out RawBitmapDefinition definition)
            => PeRawBitmapRegistry.TryGet(resourceName, out definition);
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

    // Named RT_RCDATA raw-bitmap entries. Most game assets are keyed by numeric
    // resource id, but a handful of payloads in OREGON32.DLL live under string
    // names. The BMP_SNAKE_RIVER* entries were surfaced by the 2026-04-27 asset
    // audit (see docs/asset-classification-review.md). They are raw 8-bit
    // indexed pixels despite the BMP_ prefix; the names are not BMP files.
    // Marked unreferenced because no recovered source/decompile path currently
    // loads them by name.
    private static Dictionary<string, RawBitmapDefinition> BuildNamed()
    {
        var map = new Dictionary<string, RawBitmapDefinition>(StringComparer.OrdinalIgnoreCase);
        var snakeEntries = new (string Name, string Label, string Slug)[]
        {
            ("BMP_SNAKE_RIVERSNOW", "Snake River snowy variant",
                "location_snake_river_snowy"),
            ("BMP_SNAKE_RIVERCLDYSNOW", "Snake River cloudy-snow variant",
                "location_snake_river_cloudy_snowy"),
        };
        foreach (var (name, label, slug) in snakeEntries)
        {
            map[name] = new RawBitmapDefinition(0, "Location background", 300, 177,
                DisplayPrefix: label, FileNameSlug: slug, IsUnreferenced: true,
                ResourceName: name);
        }
        return map;
    }

    private static void AddSplashIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Four painted scene illustrations at 300×177, stored at unusually
        // low resource identifiers 0x0001..0x0004. Keep as review candidates
        // until a direct/decompiled reference path is found.
        // Visually: 0x0001/0x0002 are settler-arrival vignettes (a covered
        // wagon with an oxen team approaching a wooden fort, wheat fields,
        // mountains); 0x0003 is a snowy pine-forest scene; 0x0004 is a
        // red-rock cliff coast. Plausibly the title-card series.
        var entries = new (ushort Id, string Label, string Slug)[]
        {
            (0x0001, "Splash settler scene 1", "splash_settler_scene_1"),
            (0x0002, "Splash settler scene 2", "splash_settler_scene_2"),
            (0x0003, "Splash snowy forest", "splash_snowy_forest"),
            (0x0004, "Splash red-rock coast", "splash_red_rock_coast"),
        };
        foreach (var (id, label, slug) in entries)
        {
            map[id] = new RawBitmapDefinition(id, "Splash illustration", 300, 177,
                DisplayPrefix: label, FileNameSlug: slug, IsUnreferenced: true);
        }
    }

    private static void AddTrailIncidentIllustration(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Single 376×229 illustration used by OtDeathDialogProc after the
        // 0x284D..0x2852 positioned descriptors are loaded. Visually: an
        // abandoned wagon with scattered animal bones in tall grass under
        // mountains. Stored as 376×229 = 86104 pixel bytes.
        map[0x3CD6] = new RawBitmapDefinition(0x3CD6, "Trail incident illustration", 376, 229,
            DisplayPrefix: "Trail tragedy scene",
            FileNameSlug: "trail_tragedy_scene");
    }

    private static void AddOverlandTravelTransition(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12th overland travel sprite frame at 0x3B11, sitting in the gap
        // between the 5 base frames (0x3AFE..0x3B02) and the 6 overlay
        // frames (0x3B12..0x3B17). 67×25 stored with 1 byte trailing
        // padding, same format as the others. Not referenced by the
        // overland-travel descriptor chain; discovered by asset-review
        // survey.
        map[0x3B11] = new RawBitmapDefinition(0x3B11, "Overland travel sprite", 67, 25,
            DisplayPrefix: "Travel transition frame",
            FileNameSlug: "travel_transition_frame", IsUnreferenced: true);
    }

    private static void AddGuidebookIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 23 paletted character portraits adjacent to the trail-guide text
        // range at 0x5654..0x569C. Real dimensions 196×250 = 49000 pixel
        // bytes; the resource is allocated to a 49152-byte sector with the
        // trailing 152 bytes unused. Width recovered by autocorrelation peak
        // at stride 196 (score 5.18 vs 20+ for any other candidate). The
        // Win32 trade dialog directly selects nine of these ids through
        // FUN_00427cf0 and passes the result to OtLoadIndexedBitmapFromResource.
        var tradePortraitIds = new HashSet<ushort>
        {
            0x3F35, 0x3F36, 0x3F38, 0x3F39, 0x3F3F,
            0x3F41, 0x3F42, 0x3F43, 0x3F49,
        };
        for (var i = 0; i < 23; i++)
        {
            var id = (ushort)(0x3F35 + i);
            map[id] = new RawBitmapDefinition(id, "Guidebook illustration", 196, 250,
                DisplayPrefix: $"Guidebook illustration {i}",
                FileNameSlug: $"guidebook_illustration_{i:00}",
                IsUnreferenced: !tradePortraitIds.Contains(id));
        }
    }

    private static void AddRiverCrossingAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // River-crossing minigame (ford / float / ferry at the small rivers
        // like Kansas, Big Blue, Snake). Distinct from the Columbia rafting
        // minigame (0x0BB8..0x0C21). Resource ids and per-frame dimensions
        // recovered from src/otwin/river/river_crossing_graphics_notes.cpp
        // at OtCreateRiverCrossingState (0x004285a0). Stored strip widths are
        // per_frame_width × columns_per_row; columns are encoded in the
        // blitter's sprite-extraction math, so we surface the stored
        // (filmstrip) width here.
        const string layerCategory = "River crossing layer";
        const string wagonCategory = "River crossing wagon";
        const string crashCategory = "River crossing crash piece";

        map[0x4E36] = new RawBitmapDefinition(0x4E36, "River crossing backdrop", 300, 177,
            FileNameSlug: "river_crossing_backdrop");
        map[0x4E37] = new RawBitmapDefinition(0x4E37, layerCategory, 110, 74,
            DisplayPrefix: "River primary layer", FileNameSlug: "river_primary_layer");
        map[0x4E38] = new RawBitmapDefinition(0x4E38, layerCategory, 110, 74,
            DisplayPrefix: "River secondary layer", FileNameSlug: "river_secondary_layer");

        // Wagon animation strips: ford has 4 frames, ferry + float single-frame.
        map[0x4E2F] = new RawBitmapDefinition(0x4E2F, wagonCategory, 436, 69,
            DisplayPrefix: "River ford wagon (4 frames)",
            FileNameSlug: "river_ford_wagon_4frames");
        map[0x4E2C] = new RawBitmapDefinition(0x4E2C, wagonCategory, 109, 69,
            DisplayPrefix: "River ferry wagon", FileNameSlug: "river_ferry_wagon");
        map[0x4E2A] = new RawBitmapDefinition(0x4E2A, wagonCategory, 109, 69,
            DisplayPrefix: "River float wagon", FileNameSlug: "river_float_wagon");

        // Loss variants shown when the crossing fails; columns vary by mode.
        map[0x4E30] = new RawBitmapDefinition(0x4E30, wagonCategory, 327, 69,
            DisplayPrefix: "River loss ford wagon (3 frames)",
            FileNameSlug: "river_loss_ford_wagon_3frames");
        map[0x4E2D] = new RawBitmapDefinition(0x4E2D, wagonCategory, 218, 69,
            DisplayPrefix: "River loss ferry wagon (2 frames)",
            FileNameSlug: "river_loss_ferry_wagon_2frames");
        map[0x4E2B] = new RawBitmapDefinition(0x4E2B, wagonCategory, 109, 69,
            DisplayPrefix: "River loss float wagon",
            FileNameSlug: "river_loss_float_wagon");

        // Crash debris pieces drawn on top of a failed crossing.
        map[0x4E32] = new RawBitmapDefinition(0x4E32, crashCategory, 53, 24,
            DisplayPrefix: "River crash piece 1", FileNameSlug: "river_crash_piece_1");
        map[0x4E33] = new RawBitmapDefinition(0x4E33, crashCategory, 37, 19,
            DisplayPrefix: "River crash piece 2", FileNameSlug: "river_crash_piece_2");
        map[0x4E34] = new RawBitmapDefinition(0x4E34, crashCategory, 32, 27,
            DisplayPrefix: "River crash piece 3", FileNameSlug: "river_crash_piece_3");
        map[0x4E35] = new RawBitmapDefinition(0x4E35, crashCategory, 18, 14,
            DisplayPrefix: "River crash piece 4", FileNameSlug: "river_crash_piece_4");
    }

    private static void AddHuntBackgrounds(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 10 terrain classes × 6 seasonal variants at 580×306, base ids
        // 0x4B00 + terrain*0x0A. Terrain 9 variants 4 and 5 (0x4B5E,
        // 0x4B5F) are not referenced by the 32-bit hunt spawn table but the
        // payloads exist in OREGONSP.DLL at the expected 580×306 — surface
        // them rather than silently drop. Indices are unnamed in the engine
        // (no string table maps terrain int → label), so the slug encodes
        // them as `terrain{N}_v{N}`.
        for (var terrain = 0; terrain < 10; terrain++)
        {
            for (var v = 0; v < 6; v++)
            {
                var id = (ushort)(0x4B00 + terrain * 0x0A + v);
                var unreferenced = terrain == 9 && v >= 4;
                map[id] = new RawBitmapDefinition(id, "Hunt background", 580, 306,
                    FileNameSlug: $"hunt_bg_terrain{terrain}_v{v}",
                    IsUnreferenced: unreferenced);
            }
        }
    }

    private static void AddLocationBackgrounds(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 17 routes × up to 6 slot bitmaps at 300×177, base ids
        // 0x3C28 + route*0x0A + slot. Route names from
        // tools/ghidra/otwin32/output/location_asset_dump/location_images.csv.
        // Routes 0, 3, 5 use 6 unique slots (the others alias slot4/5 to
        // slot0/1 in the route table). Route 6's slot4/5 ids (0x3C68, 0x3C69)
        // exist in OREGON32.DLL but are not referenced by the recovered route
        // slot table — surfaced as review-candidate content.
        var routes = new (int Route, string Slug, int SlotCount)[]
        {
            (0x00, "independence_missouri", 6),
            (0x01, "kansas_river_crossing", 4),
            (0x02, "big_blue_river_crossing", 4),
            (0x03, "fort_kearney", 6),
            (0x04, "chimney_rock", 4),
            (0x05, "fort_laramie", 6),
            (0x06, "independence_rock", 4),
            (0x07, "south_pass", 4),
            (0x08, "fort_bridger", 4),
            (0x09, "green_river_crossing", 4),
            (0x0A, "soda_springs", 4),
            (0x0B, "fort_hall", 4),
            (0x0C, "snake_river_crossing", 4),
            (0x0D, "fort_boise", 4),
            (0x0E, "grande_ronde", 4),
            (0x0F, "fort_walla_walla", 4),
            (0x10, "the_dalles", 4),
        };
        foreach (var (route, slug, slotCount) in routes)
        {
            var routeBase = 0x3C28 + route * 0x0A;
            for (var slot = 0; slot < slotCount; slot++)
            {
                var id = (ushort)(routeBase + slot);
                map[id] = new RawBitmapDefinition(id, "Location background", 300, 177,
                    FileNameSlug: $"location_{slug}_slot{slot}");
            }
        }

        // Route 6 (Independence Rock) has 0x3C68/0x3C69 as review candidates.
        map[0x3C68] = new RawBitmapDefinition(0x3C68, "Location background", 300, 177,
            FileNameSlug: "location_independence_rock_extra_v1", IsUnreferenced: true);
        map[0x3C69] = new RawBitmapDefinition(0x3C69, "Location background", 300, 177,
            FileNameSlug: "location_independence_rock_extra_v2", IsUnreferenced: true);
    }

    private static void AddEventImages(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 34 trail events × up to 4 slots referencing RT_RCDATA ids at
        // 300×228 (layouts 0x12C3 + 0x12C0). Slug rule per the user's
        // semantic-suffix preference:
        //   - 1-unique events (all 4 slots share one id): just `event_<name>`
        //   - 2-unique events with slot0=slot2 + slot1=slot3 pattern: paired
        //     `_warm` / `_cold` suffix (the slot pattern is consistent with
        //     fair-weather vs winter art)
        //   - 3+ unique events: per-slot indices (`_slot0`..`_slot3`),
        //     deduped: a bitmap reused across slots gets the lowest slot
        //   - Review-candidate gap ids stay registered for completeness but flip
        //     IsUnreferenced. Their slugs are visual/purpose hypotheses:
        //     0x4F05..0x4F09 look like "Help from an Indian" alternates
        //     interleaved with the referenced help images; 0x4EFE is a dead-
        //     ox storm alternate; 0x4EF1 is a winter hunter/snow event panel.
        // Source: tools/ghidra/otwin32/output/event_asset_dump/trail_event_images.csv
        var entries = new (ushort Id, string Slug, bool Cut)[]
        {
            // Event 0x0001 Burying and Mourning the Dead (4 unique, 0x12C3).
            (0x3CD2, "event_burying_and_mourning_slot0", false),
            (0x3CD3, "event_burying_and_mourning_slot2", false),
            (0x3CD4, "event_burying_and_mourning_slot1", false),
            (0x3CD5, "event_burying_and_mourning_slot3", false),
            // Layout 0x12C0 events.
            (0x4EE8, "event_fog", false),
            (0x4EE9, "event_fire_in_wagon_warm", false),
            (0x4EEA, "event_snakebite", false),
            (0x4EEB, "event_dust_storm", false),
            (0x4EEC, "event_bad_water_slot0", false),
            (0x4EED, "event_thief_warm", false),
            (0x4EEE, "event_sick_ox_warm", false),
            (0x4EEF, "event_impassable_trail_warm", false),
            (0x4EF0, "event_hail_storm", false),
            (0x4EF1, "cut_winter_hunter_event", true),
            (0x4EF2, "event_lost_ox_warm", false),
            (0x4EF3, "event_no_grass_warm", false),
            (0x4EF4, "event_bad_water_slot2", false),
            (0x4EF5, "event_no_grass_cold", false),
            (0x4EF6, "event_blizzard", false),
            (0x4EF7, "event_bad_water_slot1", false),
            (0x4EF8, "event_bad_water_slot3", false),
            (0x4EF9, "event_broken_leg_slot0", false),
            (0x4EFA, "event_broken_arm", false),
            (0x4EFB, "event_broken_wagon_axle_warm", false),
            (0x4EFC, "event_broken_wagon_tongue_warm", false),
            (0x4EFD, "event_broken_wagon_wheel_warm", false),
            (0x4EFE, "cut_dead_ox_storm_event", true),
            (0x4EFF, "event_dead_ox_cold", false),
            (0x4F00, "event_dead_ox_slot2", false),
            (0x4F01, "event_dead_ox_slot0", false),
            (0x4F02, "event_found_fruit", false),
            (0x4F03, "event_impassable_trail_cold", false),
            (0x4F04, "event_help_from_indian_slot2", false),
            (0x4F05, "cut_help_from_indian_alt0", true),
            (0x4F06, "cut_help_from_indian_alt1", true),
            (0x4F07, "cut_help_from_indian_alt2", true),
            (0x4F08, "event_help_from_indian_slot0", false),
            (0x4F09, "cut_help_from_indian_alt3", true),
            (0x4F0A, "event_help_from_indian_slot1", false),
            (0x4F0B, "event_help_from_indian_slot3", false),
            (0x4F0C, "event_no_water_slot1", false),
            (0x4F0D, "event_no_water_slot3", false),
            (0x4F0E, "event_no_water_warm", false),
            (0x4F0F, "event_lost_ox_cold", false),
            (0x4F10, "event_lost_slot3", false),
            (0x4F11, "event_lost_slot0", false),
            (0x4F12, "event_lost_slot2", false),
            (0x4F13, "event_thief_cold", false),
            (0x4F14, "event_snowbound", false),
            (0x4F15, "event_sick_ox_cold", false),
            (0x4F16, "event_rough_trail_warm", false),
            (0x4F17, "event_wrong_trail_warm", false),
            (0x4F18, "event_fire_in_wagon_cold", false),
            (0x4F19, "event_abandoned_wagon_warm", false),
            (0x4F1A, "event_thunderstorm", false),
            (0x4F1B, "event_abandoned_wagon_cold", false),
            (0x4F1C, "event_broken_leg_cold", false),
            (0x4F1D, "event_wrong_trail_cold", false),
            (0x4F1E, "event_lost_trail_warm", false),
            (0x4F1F, "event_lost_trail_cold", false),
            (0x4F20, "event_broken_wagon_wheel_cold", false),
            (0x4F21, "event_rough_trail_cold", false),
            (0x4F22, "event_broken_wagon_tongue_cold", false),
            (0x4F23, "event_broken_wagon_axle_cold", false),
            (0x4F24, "event_caring_for_sick", false),
            (0x4F25, "event_broken_leg_slot2", false),
            (0x4F26, "event_spoiled_food", false),
            (0x4F27, "event_grave_by_trail_slot0", false),
            (0x4F28, "event_grave_by_trail_slot2", false),
            (0x4F29, "event_grave_by_trail_cold", false),
            (0x4F2A, "event_starving", false),
            (0x4F2B, "event_feeling_better", false),
        };

        foreach (var (id, slug, cut) in entries)
        {
            map[id] = new RawBitmapDefinition(id, "Event image", 300, 228,
                FileNameSlug: slug, IsUnreferenced: cut);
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
        map[0x0BB8] = new RawBitmapDefinition(0x0BB8, "Rafting background", 541, 384,
            FileNameSlug: "rafting_background");
        map[0x0C1C] = new RawBitmapDefinition(0x0C1C, spriteCategory, 432, 61,
            DisplayPrefix: "Rafting sprite sheet 0", FileNameSlug: "rafting_sprite_sheet_0");
        map[0x0C1D] = new RawBitmapDefinition(0x0C1D, spriteCategory, 378, 24,
            DisplayPrefix: "Rafting sprite sheet 1", FileNameSlug: "rafting_sprite_sheet_1");
        map[0x0C1E] = new RawBitmapDefinition(0x0C1E, spriteCategory, 315, 23,
            DisplayPrefix: "Rafting sprite sheet 2", FileNameSlug: "rafting_sprite_sheet_2");
        map[0x0C1F] = new RawBitmapDefinition(0x0C1F, spriteCategory, 434, 28,
            DisplayPrefix: "Rafting sprite sheet 3", FileNameSlug: "rafting_sprite_sheet_3");
        map[0x0C20] = new RawBitmapDefinition(0x0C20, spriteCategory, 11, 11,
            DisplayPrefix: "Rafting sprite sheet 4", FileNameSlug: "rafting_sprite_sheet_4");
        map[0x0C21] = new RawBitmapDefinition(0x0C21, "Rafting river strip", 576, 152,
            FileNameSlug: "rafting_river_strip");
    }

    private static void AddHuntTargetSprites(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 10 target types × 2 directions (primary + mirror). Each RCDATA is
        // an 8-bit paletted filmstrip of N animation frames laid out
        // horizontally at a fixed strip height; the strip width varies per
        // sprite and is recovered at scan time from the payload size.
        // Transparent palette index for these sheets is 0xE1. Species names
        // confirmed by visual inspection + the NE registry's lockstep
        // assignments (NE binary stores them in the same order).
        int[] primaryHeights = [23, 19, 37, 38, 47, 43, 50, 26, 38, 30];
        int[] mirrorHeights = [20, 18, 37, 34, 42, 40, 47, 22, 32, 26];
        string[] species =
        [
            "rabbit", "squirrel", "brush_obstacle", "bison", "deer",
            "antelope", "elk", "bear", "duck", "upland_bird"
        ];

        for (var target = 0; target < 10; target++)
        {
            var primaryId = (ushort)(0x07D0 + target);
            var mirrorId = (ushort)(0x0834 + target);
            map[primaryId] = new RawBitmapDefinition(
                primaryId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: primaryHeights[target],
                DisplayPrefix: $"Hunt target {species[target]} primary",
                FileNameSlug: $"hunt_target_{species[target]}_primary");
            map[mirrorId] = new RawBitmapDefinition(
                mirrorId,
                "Hunt target sprite",
                FixedWidth: null,
                Height: mirrorHeights[target],
                DisplayPrefix: $"Hunt target {species[target]} mirror",
                FileNameSlug: $"hunt_target_{species[target]}_mirror");
        }

        // Hunt projectile (bullet): single 5×5 indexed sprite spawned by
        // the shoot code (sprite type 0x63). Payload is 40 bytes = stride 8
        // × 5 rows, with 0xE1 transparent corners framing an opaque plus.
        map[0x0898] = new RawBitmapDefinition(0x0898, "Hunt projectile", 5, 5,
            FileNameSlug: "hunt_projectile");
    }

    private static void AddTrailMapAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Trail map overview: single 300×133 paletted bitmap blitted at
        // screen offset (59, 68) by composite descriptor 0x0FA2. The raw
        // RCDATA is actually ~60 KB (300×200) but the game only blits the
        // top 300×133 region; staying with 300×133 matches the on-screen
        // render faithfully.
        // Source: tools/ghidra/otwin32/output/trailmap_asset_dump/trail_map_assets.csv
        map[0x3B60] = new RawBitmapDefinition(0x3B60, "Trail map", 300, 133,
            FileNameSlug: "trail_map");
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
            DisplayPrefix: "Travel base layer 0", FileNameSlug: "travel_base_layer_0");
        map[0x3B2F] = new RawBitmapDefinition(0x3B2F, backgroundCategory, 787, 6,
            DisplayPrefix: "Travel base layer 1", FileNameSlug: "travel_base_layer_1");

        // Animated base frames (5): the primary wagon/ox animation cycle.
        for (var frame = 0; frame < 5; frame++)
        {
            var id = (ushort)(0x3AFE + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel frame {frame}",
                FileNameSlug: $"travel_frame_{frame}");
        }

        // Overlay frames (6): weather/state overlay cycle played on top of
        // the base animation.
        for (var frame = 0; frame < 6; frame++)
        {
            var id = (ushort)(0x3B12 + frame);
            map[id] = new RawBitmapDefinition(id, spriteCategory, 67, 25,
                DisplayPrefix: $"Travel overlay {frame}",
                FileNameSlug: $"travel_overlay_{frame}");
        }
    }

    private static void AddTrailMapFrameAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12 32×32 weather icons rotated into descriptor slot 0x109A on the
        // trail-map screen. Order is fixed by the engine: it adds the current
        // weather state (0..11) to 0x3CF1 to look up the icon. The state
        // index also keys into RT_STRING ids 0x0070..0x007B in OREGON32.exe,
        // which gave us the canonical labels — Clear, Partly Cloudy, Cloudy,
        // Rainy, Very Rainy, Snowy, Very Snowy, Thunderstorm, Blizzard, Hail,
        // Dust Storm, Fog. The last two (Dust Storm, Fog) are visibility
        // weathers — their bitmaps depict obscured trees/landscape, which
        // is why earlier inspection mistook them for biome icons.
        // Source: tools/ghidra/otwin32/output/all_string_dump_exe/strings.csv
        // (rows 0x0070..0x007B), confirmed by the preload loop in
        // OtPaintTrailMapDialog (`local_14 + 0x3cf1` for local_14 < 0xc).
        var icons = new (ushort Id, string Label, string Slug)[]
        {
            (0x3CF1, "Weather clear", "weather_clear"),
            (0x3CF2, "Weather partly cloudy", "weather_partly_cloudy"),
            (0x3CF3, "Weather cloudy", "weather_cloudy"),
            (0x3CF4, "Weather rainy", "weather_rainy"),
            (0x3CF5, "Weather very rainy", "weather_very_rainy"),
            (0x3CF6, "Weather snowy", "weather_snowy"),
            (0x3CF7, "Weather very snowy", "weather_very_snowy"),
            (0x3CF8, "Weather thunderstorm", "weather_thunderstorm"),
            (0x3CF9, "Weather blizzard", "weather_blizzard"),
            (0x3CFA, "Weather hail", "weather_hail"),
            (0x3CFB, "Weather dust storm", "weather_dust_storm"),
            (0x3CFC, "Weather fog", "weather_fog"),
        };
        foreach (var (id, label, slug) in icons)
        {
            map[id] = new RawBitmapDefinition(id, "Weather icon", 32, 32,
                DisplayPrefix: label, FileNameSlug: slug);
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
        var forts = new (ushort Id, string Name, string Slug)[]
        {
            (0x4A56, "Independence, Missouri", "independence_missouri"),
            (0x4A57, "Fort Boise", "fort_boise"),
            (0x4A58, "Fort Laramie", "fort_laramie"),
            (0x4A59, "Fort Bridger / Fort Hall", "fort_bridger_or_hall"),
            (0x4A5A, "Fort Kearney", "fort_kearney"),
            (0x4A5B, "Fort Walla Walla", "fort_walla_walla")
        };
        foreach (var (id, name, slug) in forts)
        {
            map[id] = new RawBitmapDefinition(id, "Shop location backdrop", 620, 381,
                DisplayPrefix: $"Shop backdrop {name}",
                FileNameSlug: $"shop_{slug}");
        }
    }
}
