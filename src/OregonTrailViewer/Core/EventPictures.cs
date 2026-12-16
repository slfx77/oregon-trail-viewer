namespace OregonTrailViewer.Core;

/// <summary>
///     The pictures of the 34 events of the trail, by the original's event table (resources of type 1000). An event
///     lists four pictures: for a clear sky over bare ground and over snow, then for any other weather over bare ground
///     and over snow (CRandomEvent::CopyDefaults). Help from an Indian lists eight and goes by the stretch of the trail
///     (CIndianHelp::DoEvent).
/// </summary>
internal static class EventPictures
{
    private static readonly string[] Conditions = ["clear", "snow, clear", "overcast", "snow, overcast"];

    private static readonly (string Name, ushort[] Pictures)[] Events =
    [
        ("Burying and mourning the dead", [0x3CD2, 0x3CD4, 0x3CD3, 0x3CD5]),
        ("Dead ox", [0x4F01, 0x4EFF, 0x4F00, 0x4EFF]),
        ("Feeling better", [0x4F2B]),
        ("Starving", [0x4F2A]),
        ("Blizzard", [0x4EF6]),
        ("Dust storm", [0x4EEB]),
        ("Fog", [0x4EE8]),
        ("Found fruit", [0x4F02]),
        ("No water", [0x4F0E, 0x4F0C, 0x4F0E, 0x4F0D]),
        ("Sick ox", [0x4EEE, 0x4F15, 0x4EEE, 0x4F15]),
        ("Thunderstorm", [0x4F1A]),
        ("A grave by the trail", [0x4F27, 0x4F29, 0x4F28, 0x4F29]),
        ("Abandoned wagon", [0x4F19, 0x4F1B, 0x4F19, 0x4F1B]),
        ("Bad water", [0x4EEC, 0x4EF7, 0x4EF4, 0x4EF8]),
        ("Broken arm", [0x4EFA]),
        ("Broken leg", [0x4EF9, 0x4F1C, 0x4F25, 0x4F1C]),
        ("Broken wagon axle", [0x4EFB, 0x4F23, 0x4EFB, 0x4F23]),
        ("Broken wagon tongue", [0x4EFC, 0x4F22, 0x4EFC, 0x4F22]),
        ("Broken wagon wheel", [0x4EFD, 0x4F20, 0x4EFD, 0x4F20]),
        ("Hail storm", [0x4EF0]),
        ("Impassable trail", [0x4EEF, 0x4F03, 0x4EEF, 0x4F03]),
        ("Lost ox", [0x4EF2, 0x4F0F, 0x4EF2, 0x4F0F]),
        // Over snow with a clear sky the original's table shows the snakebite instead of 0x4F10.
        ("Lost", [0x4F11, 0x4F10, 0x4F12, 0x4F10]),
        ("Lost trail", [0x4F1E, 0x4F1F, 0x4F1E, 0x4F1F]),
        ("No grass", [0x4EF3, 0x4EF5, 0x4EF3, 0x4EF5]),
        ("Rough trail", [0x4F16, 0x4F21, 0x4F16, 0x4F21]),
        ("Snakebite", [0x4EEA]),
        ("Snowbound", [0x4F14]),
        ("Spoiled food", [0x4F26]),
        ("Wrong trail", [0x4F17, 0x4F1D, 0x4F17, 0x4F1D]),
        ("Fire in the wagon", [0x4EE9, 0x4F18, 0x4EE9, 0x4F18]),
        ("Thief", [0x4EED, 0x4F13, 0x4EED, 0x4F13]),
        ("Caring for the sick", [0x4F24])
    ];

    private static readonly (ushort Id, string Stretch)[] Help =
    [
        (0x4F08, "snow, to Soda Springs"), (0x4F0A, "snow, past Soda Springs"), (0x4F04, "to Fort Kearney"),
        (0x4F0B, "to Fort Laramie"), (0x4F07, "to South Pass"), (0x4F06, "to Soda Springs"), (0x4F05, "to Fort Boise"),
        (0x4F09, "past Fort Boise")
    ];

    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map)
    {
        foreach (var (name, pictures) in Events)
        {
            foreach (var id in pictures.Distinct())
            {
                Add(id, name, pictures.Length == 1 ? null : Condition(pictures, id), unused: false);
            }
        }

        foreach (var (id, stretch) in Help)
        {
            Add(id, "Help from an Indian", stretch, unused: false);
        }

        // Both stand fifth in the lists of their events, where nothing in the original looks.
        Add(0x4EFE, "Dead ox", "storm, unused", unused: true);
        Add(0x4EF1, "Snowbound", "hunter, unused", unused: true);

        void Add(ushort id, string name, string? detail, bool unused) =>
            map[id] = new RawBitmapDefinition(id, "Event image", 300, 228,
                DisplayPrefix: detail is null ? name : $"{name} ({detail})",
                FileNameSlug: Slug(detail is null ? $"event {name}" : $"event {name} {detail}"), IsUnreferenced: unused);
    }

    private static string Condition(ushort[] pictures, ushort id)
    {
        if (pictures[0] == id)
        {
            return pictures[2] == id ? "bare ground" : Conditions[0];
        }

        return pictures[1] == id && pictures[3] == id ? "snow" : Conditions[Array.IndexOf(pictures, id)];
    }

    private static string Slug(string text) => text.Replace(",", "", StringComparison.Ordinal).Replace(' ', '_').ToLowerInvariant();
}
