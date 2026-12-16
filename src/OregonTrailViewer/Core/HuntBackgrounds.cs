namespace OregonTrailViewer.Core;

/// <summary>
///     The sixty hunting backdrops, 580 by 306: ten scenes with three views each, once bare and once under snow. The
///     Move button of the hunt steps through the three views. The numbers are those of the original's hunt code; the
///     scene names describe the pictures, as in the recovered source (hunt/hunt_scene.h).
/// </summary>
internal static class HuntBackgrounds
{
    internal const int Hills = 0x4B00;
    internal const int RockyPlain = 0x4B0A;
    internal const int RedRocks = 0x4B14;
    internal const int Pond = 0x4B1E;
    internal const int Creek = 0x4B28;
    internal const int Foothills = 0x4B32;
    internal const int Mesas = 0x4B3C;
    internal const int River = 0x4B46;
    internal const int Meadow = 0x4B50;
    internal const int Prairie = 0x4B5A;

    /// <summary>Added to a scene's number for its first view under snow.</summary>
    internal const int Snow = 3;

    private const int Views = 3;

    private static readonly (int Id, string Name)[] Scenes =
    [
        (Hills, "hills"), (RockyPlain, "rocky plain"), (RedRocks, "red rocks"), (Pond, "pond"), (Creek, "creek"),
        (Foothills, "foothills"), (Mesas, "mesas"), (River, "river"), (Meadow, "meadow"), (Prairie, "prairie")
    ];

    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map)
    {
        foreach (var (scene, name) in Scenes)
        {
            for (var picture = 0; picture < Views * 2; picture++)
            {
                var snow = picture >= Snow;
                var view = picture % Views + 1;
                var id = (ushort)(scene + picture);
                map[id] = new RawBitmapDefinition(id, "Hunt background", 580, 306,
                    DisplayPrefix: $"Hunt background {name} view {view}{(snow ? " (snow)" : "")}",
                    FileNameSlug: $"hunt_bg_{name.Replace(' ', '_')}_view{view}{(snow ? "_snow" : "")}");
            }
        }
    }
}
