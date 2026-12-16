namespace OregonTrailViewer.Core;

/// <summary>
///     The film strips of the hunted animals and the bullet. Every animal has one strip for its near size and one for
///     its far size, a hundred numbers apart. Names and order are the original's (HUNT_ANIMAL_ORDER). The tumbleweed
///     is an obstacle that rolls through dry scenes.
/// </summary>
internal static class HuntTargets
{
    private const ushort Near = 0x07D0;
    private const ushort Far = 0x0834;
    private const ushort Bullet = 0x0898;

    private static readonly (string Name, int NearWidth, int NearHeight, int FarWidth, int FarHeight)[] Animals =
    [
        ("rabbit", 188, 23, 160, 20),
        ("squirrel", 196, 19, 180, 18),
        ("tumbleweed", 236, 37, 236, 37),
        ("buffalo", 524, 38, 468, 34),
        ("deer", 504, 47, 452, 42),
        ("pronghorn", 416, 43, 384, 40),
        ("elk", 524, 50, 488, 47),
        ("bear", 520, 26, 440, 22),
        ("goose", 396, 38, 336, 32),
        ("mallard", 300, 30, 264, 26)
    ];

    /// <param name="map">The definitions by number.</param>
    /// <param name="fixedWidths">
    ///     Whether the strips have known widths, as in the 16-bit library; the 32-bit scan takes them from the sizes.
    /// </param>
    internal static void AddTo(Dictionary<ushort, RawBitmapDefinition> map, bool fixedWidths)
    {
        for (var index = 0; index < Animals.Length; index++)
        {
            var (name, nearWidth, nearHeight, farWidth, farHeight) = Animals[index];
            Add(Near, "near", nearWidth, nearHeight);
            Add(Far, "far", farWidth, farHeight);

            void Add(ushort first, string size, int width, int height)
            {
                var id = (ushort)(first + index);
                map[id] = new RawBitmapDefinition(id, "Hunt target sprite", fixedWidths ? width : null, height,
                    DisplayPrefix: $"Hunt target {name} ({size})", FileNameSlug: $"hunt_target_{name}_{size}");
            }
        }

        // Five rows of eight bytes: a cross of 5 by 5 with see-through corners.
        map[Bullet] = new RawBitmapDefinition(Bullet, "Hunt projectile", 5, 5, FileNameSlug: "hunt_projectile");
    }
}
