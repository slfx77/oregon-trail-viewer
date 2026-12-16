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

    // NE binaries do not currently expose any named raw-bitmap RT_RCDATA
    // entries (the asset audit only found two such entries, both in the PE
    // OREGON32.DLL). Satisfies the interface so the scanner can call the
    // string overload uniformly.
    public static bool TryGet(string resourceName, out RawBitmapDefinition definition)
    {
        _ = resourceName;
        definition = null!;
        return false;
    }

    private static Dictionary<ushort, RawBitmapDefinition> Build()
    {
        var map = new Dictionary<ushort, RawBitmapDefinition>();
        HuntBackgrounds.AddTo(map);
        PlacePictures.AddTo(map, LocationsAbsentInNe, firstHeight: 178);
        EventPictures.AddTo(map);
        HuntTargets.AddTo(map, fixedWidths: true);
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

    private static void AddSplashIllustrations(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 4 painted scene illustrations at 300×177 stashed at unusually low
        // ids (0x0001..0x0004). Likely the title-card / about-screen
        // rotation. Discovered by asset-review survey; keep as review
        // candidates until a direct/decompiled reference path is found.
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
        // Larger 376×229 illustration that sits one id past the
        // "Burying and Mourning the Dead" event panels (0x3CD2..0x3CD5).
        // Abandoned wagon + scattered bones in tall grass.
        map[0x3CD6] = new RawBitmapDefinition(0x3CD6, "Trail incident illustration", 376, 229,
            DisplayPrefix: "Trail tragedy scene",
            FileNameSlug: "trail_tragedy_scene", IsUnreferenced: true);
    }

    private static void AddOverlandTravelTransition(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12th overland travel sprite at 0x3B11, sitting in the gap between
        // the 5 base frames (0x3AFE..0x3B02) and the 6 overlay frames
        // (0x3B12..0x3B17). Same 67×25 sprite layout as the others.
        map[0x3B11] = new RawBitmapDefinition(0x3B11, "Overland travel sprite", 67, 25,
            DisplayPrefix: "Travel transition frame",
            FileNameSlug: "travel_transition_frame", IsUnreferenced: true);
    }

    private static void AddTrailMapAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // Trail map overview (in OREGON.EXE, not OREGONSP.DLL): 60000 bytes
        // of paletted 300×200 data, of which the game blits the top 300×133.
        // Match the visible 32-bit shape.
        map[0x3B60] = new RawBitmapDefinition(0x3B60, "Trail map", 300, 133,
            FileNameSlug: "trail_map");
    }

    private static void AddTrailMapFrameAssets(Dictionary<ushort, RawBitmapDefinition> map)
    {
        // 12 32×32 weather icons in OREGON.EXE (NE side). Mirrors the PE
        // table 1:1 — see PeRawBitmapRegistry.AddTrailMapFrameAssets for the
        // canonical mapping (RT_STRING 0x0070..0x007B in OREGON32.exe gives
        // the labels; the same string ids exist in OREGON.EXE).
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
        // Fort/trading-post backdrops at 620×382 (one row taller than the
        // 32-bit twin). Six unique forts, identical id range.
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
            map[id] = new RawBitmapDefinition(id, "Shop location backdrop", 620, 382,
                DisplayPrefix: $"Shop backdrop {name}",
                FileNameSlug: $"shop_{slug}");
        }
    }

    private sealed class Adapter : IRawBitmapRegistry
    {
#pragma warning disable S2325, S3218 // Interface methods, intentionally named to match the public static TryGet overloads.
        public bool TryGet(ushort resourceId, out RawBitmapDefinition definition)
            => NeRawBitmapRegistry.TryGet(resourceId, out definition);

        public bool TryGet(string resourceName, out RawBitmapDefinition definition)
            => NeRawBitmapRegistry.TryGet(resourceName, out definition);
#pragma warning restore S2325, S3218
    }
}
