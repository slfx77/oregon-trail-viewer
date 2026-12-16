namespace OregonTrailViewer.Core;

/// <summary>
///     The pictures of the landmarks. The original (CLandmark::GetSceneID) picks by what lies on the ground and then by
///     the sky: two pictures for bare ground, two for snow and two for the autumn, September to November; the second of
///     each pair shows anything but a clear sky. Most landmarks name their bare pictures again for the autumn.
/// </summary>
internal static class PlacePictures
{
    /// <summary>The place in a landmark's list of the first picture with snow on the ground.</summary>
    internal const int Snow = 2;

    private const int FirstPicture = 0x3C28;
    private const int PicturesPerPlace = 10;
    private const int IndependenceRock = 6;

    private static readonly string[] Conditions = ["clear", "overcast", "snow, clear", "snow, overcast", "autumn, clear", "autumn, overcast"];

    private static readonly (string Name, bool Autumn)[] Places =
    [
        ("Independence, Missouri", true), ("Kansas River Crossing", false), ("Big Blue River Crossing", false),
        ("Fort Kearney", true), ("Chimney Rock", false), ("Fort Laramie", true), ("Independence Rock", true),
        ("South Pass", false), ("Fort Bridger", false), ("Green River Crossing", false), ("Soda Springs", false),
        ("Fort Hall", false), ("Snake River Crossing", false), ("Fort Boise", false), ("Grande Ronde", false),
        ("Fort Walla Walla", false), ("The Dalles", false)
    ];

    /// <summary>The place in a landmark's list of the picture for the ground and the sky, outside the autumn.</summary>
    internal static int Index(bool snow, bool clear) => (snow ? Snow : 0) + (clear ? 0 : 1);

    /// <param name="map">The definitions by number.</param>
    /// <param name="absent">The numbers that the edition lacks.</param>
    /// <param name="firstHeight">The height of the very first picture, which has one more row in the 16-bit edition.</param>
    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map, ushort[]? absent = null, int firstHeight = 177)
    {
        for (var place = 0; place < Places.Length; place++)
        {
            var (name, autumn) = Places[place];
            for (var index = 0; index < (autumn ? 6 : 4); index++)
            {
                var id = (ushort)(FirstPicture + place * PicturesPerPlace + index);
                if (absent?.Contains(id) == true)
                {
                    continue;
                }

                // Independence Rock has autumn pictures, but its list names the bare ones twice.
                map[id] = new RawBitmapDefinition(id, "Location background", 300, id == FirstPicture ? firstHeight : 177,
                    DisplayPrefix: $"{name} ({Conditions[index]})",
                    FileNameSlug: $"location_{Slug(name)}_{Slug(Conditions[index])}",
                    IsUnreferenced: place == IndependenceRock && index > 3);
            }
        }
    }

    private static string Slug(string text) => text.Replace(",", "", StringComparison.Ordinal).Replace(' ', '_').ToLowerInvariant();
}
