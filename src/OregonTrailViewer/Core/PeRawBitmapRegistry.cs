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
///       - Filmstrip sprites (hunt target near/far sheets): only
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
        HuntBackgrounds.AddTo(map);
        PlacePictures.AddTo(map);
        EventPictures.AddTo(map);
        HuntTargets.AddTo(map, fixedWidths: false);
        AddTrailMapAssets(map);
        AddTrailMapFrameAssets(map);
        AddShopLocationBackdrops(map);
        ScenePictures.AddTo(map);
        TraderPortraits.AddTo(map);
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
