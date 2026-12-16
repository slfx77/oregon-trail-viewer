using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Presentation;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>The hunting backdrop of each stretch of the trail, by the original's rule.</summary>
public sealed class TrailHuntBackdropTests
{
    /// <summary>The scenes that the original can show before each landmark.</summary>
    [Theory]
    [InlineData(1, false, "prairie rocky_plain")]
    [InlineData(2, false, "prairie rocky_plain")]
    [InlineData(2, true, "hills pond")]
    [InlineData(3, true, "river")]
    [InlineData(4, false, "river")]
    [InlineData(5, false, "red_rocks river")]
    [InlineData(6, false, "creek mesas red_rocks")]
    [InlineData(9, false, "creek mesas red_rocks")]
    [InlineData(10, false, "creek foothills")]
    [InlineData(13, false, "creek foothills")]
    [InlineData(14, false, "creek foothills meadow river")]
    [InlineData(19, false, "creek foothills meadow river")]
    public void EachStretchShowsTheScenesOfTheOriginal(int landmark, bool wet, string scenes)
    {
        ArgumentNullException.ThrowIfNull(scenes);
        var count = scenes.Split(' ').Length;
        var names = TrailHuntBackdrop.ResourceCandidates(Stop(landmark), wet, snow: false).Take(count).Select(Scene);
        Assert.Equal(scenes, string.Join(' ', names.Order(StringComparer.Ordinal)));
    }

    /// <summary>Snow shows the same scenes white; the bare ones stand in where a picture is missing.</summary>
    [Fact]
    public void SnowShowsTheWhitePicturesFirst()
    {
        int[] expected = [HuntBackgrounds.River + 3, HuntBackgrounds.RedRocks + 3, HuntBackgrounds.River,
            HuntBackgrounds.RedRocks, HuntBackgrounds.Hills];
        Assert.Equal(expected, TrailHuntBackdrop.ResourceCandidates(Stop(5), wet: false, snow: true));
    }

    /// <summary>Without a trail the hills are shown, once.</summary>
    [Fact]
    public void WithoutATrailTheHillsAreShown() =>
        Assert.Equal([HuntBackgrounds.Hills], TrailHuntBackdrop.ResourceCandidates(null, wet: true, snow: false));

    /// <summary>Both program formats name the sixty pictures alike, and the game uses all of them.</summary>
    [Fact]
    public void EveryPictureHasTheNameOfItsSceneAndView()
    {
        Assert.Equal("Hunt background rocky plain view 2 (snow)", PeRawBitmapRegistry.ById[0x4B0E].DisplayPrefix);
        Assert.Equal("Hunt background mesas view 3", PeRawBitmapRegistry.ById[0x4B3E].DisplayPrefix);
        var pictures = PeRawBitmapRegistry.ById.Values.Where(static item => item.Category == "Hunt background").ToArray();
        Assert.Equal(60, pictures.Length);
        Assert.All(pictures, static picture =>
        {
            Assert.False(picture.IsUnreferenced);
            Assert.True(NeRawBitmapRegistry.TryGet(picture.ResourceId, out var other));
            Assert.Equal(picture, other);
        });
    }

    private static string Scene(int id) => PeRawBitmapRegistry.ById[(ushort)id].FileNameSlug!["hunt_bg_".Length..^"_view1".Length];

    private static TrailRouteStop Stop(int id) => new(id, "", 0, 0, 0, 0, 0, []);
}
