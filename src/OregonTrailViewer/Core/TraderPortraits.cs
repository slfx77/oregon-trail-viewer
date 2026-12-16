namespace OregonTrailViewer.Core;

/// <summary>
///     Twenty-three portraits of 196 by 250. The trade dialog of both editions picks one of nine, which the original's
///     source calls by name; nothing found so far loads the others.
/// </summary>
internal static class TraderPortraits
{
    private const ushort First = 0x3F35;
    private const int Count = 23;

    private static readonly Dictionary<int, string> Traders = new()
    {
        [0x3F35] = "Jim",
        [0x3F36] = "Miles",
        [0x3F38] = "Big Louie",
        [0x3F39] = "Rebecca",
        [0x3F3F] = "Marnie",
        [0x3F41] = "Celinda",
        [0x3F42] = "Alonzo",
        [0x3F43] = "Sioux",
        [0x3F49] = "Jacob"
    };

    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map)
    {
        for (var index = 0; index < Count; index++)
        {
            var id = (ushort)(First + index);
            map[id] = Traders.TryGetValue(id, out var name)
                ? new RawBitmapDefinition(id, "Trader portrait", 196, 250, DisplayPrefix: $"Trader {name}",
                    FileNameSlug: $"trader_{name.Replace(' ', '_').ToLowerInvariant()}")
                : new RawBitmapDefinition(id, "Guidebook illustration", 196, 250,
                    DisplayPrefix: $"Guidebook illustration {index}",
                    FileNameSlug: $"guidebook_illustration_{index:00}", IsUnreferenced: true);
        }
    }
}
