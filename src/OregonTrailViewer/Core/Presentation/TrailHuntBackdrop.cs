namespace OregonTrailViewer.Core.Presentation;

/// <summary>
///     Picks the hunting backdrop of a stretch of the trail by the original's rule (Hunt::Background, CD edition). The
///     original draws lots between the scenes of a stretch; the viewer shows the same one every time.
/// </summary>
internal static class TrailHuntBackdrop
{
    /// <summary>The numbers of the backdrops for a hunt, best first; the rest stand in for missing pictures.</summary>
    /// <param name="stop">The next landmark; null without a trail.</param>
    /// <param name="wet">
    ///     Whether much rain has fallen. The original asks on the first stretch for more than 400 of collected rain, of
    ///     which a tenth drains away each day.
    /// </param>
    /// <param name="snow">Whether snow lies on the ground.</param>
    internal static IEnumerable<int> ResourceCandidates(TrailRouteStop? stop, bool wet, bool snow)
    {
        int[] scenes = stop?.Id switch
        {
            null => [HuntBackgrounds.Hills],
            <= 2 when wet => [HuntBackgrounds.Pond, HuntBackgrounds.Hills],
            <= 2 => [HuntBackgrounds.RockyPlain, HuntBackgrounds.Prairie],
            <= 4 => [HuntBackgrounds.River],
            5 => [HuntBackgrounds.RedRocks, HuntBackgrounds.River],
            <= 9 => [HuntBackgrounds.Creek, HuntBackgrounds.RedRocks, HuntBackgrounds.Mesas],
            <= 13 => [HuntBackgrounds.Creek, HuntBackgrounds.Foothills],
            _ => [HuntBackgrounds.Creek, HuntBackgrounds.Foothills, HuntBackgrounds.River, HuntBackgrounds.Meadow]
        };
        var first = (stop?.Id ?? 0) % scenes.Length;
        var ordered = scenes[first..].Concat(scenes[..first]).ToArray();
        var snowy = snow ? ordered.Select(static scene => scene + HuntBackgrounds.Snow) : [];
        return snowy.Concat(ordered).Append(HuntBackgrounds.Hills).Distinct();
    }
}
