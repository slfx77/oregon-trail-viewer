namespace OregonTrailViewer.Core.Presentation;

/// <summary>Selects available original Hunting backdrops for a route stretch.</summary>
internal static class TrailHuntBackdrop
{
    internal const int OpeningMileLimit = 400;

    internal static IEnumerable<int> ResourceCandidates(TrailRouteStop? stop, int miles, bool snow)
    {
        const int fallback = 0x4B00;
        var routeId = stop?.Id;
        // Oregon32's OtChooseHuntSceneResourceId chooses from these base IDs and adds three for snow.
        // The viewer has no journey RNG state, so choose a stable ordering for each route segment.
        int[] bases = routeId switch
        {
            null => [fallback],
            <= 2 when miles <= OpeningMileLimit => [0x4B0A, 0x4B5A],
            <= 2 => [0x4B1E, fallback],
            <= 4 => [0x4B46],
            5 => [0x4B14, 0x4B46],
            <= 9 => [0x4B28, 0x4B14, 0x4B3C],
            <= 13 => [0x4B28, 0x4B32],
            _ => [0x4B28, 0x4B32, 0x4B46, 0x4B50]
        };
        var start = (routeId ?? 0) % bases.Length;
        if (snow)
        {
            for (var index = 0; index < bases.Length; index++)
            {
                yield return bases[(start + index) % bases.Length] + 3;
            }
        }

        for (var index = 0; index < bases.Length; index++)
        {
            yield return bases[(start + index) % bases.Length];
        }

        if (!bases.Contains(fallback)) yield return fallback;
    }
}
