using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>The pictures of both editions carry the names that the original's source gives them.</summary>
public sealed class ScenePictureNamesTests
{
    [Theory]
    [InlineData(0x3B2E, "Travel mountains")]
    [InlineData(0x3AFE, "Travel wagon walking frame 1")]
    [InlineData(0x3B12, "Travel camp")]
    [InlineData(0x3B17, "Travel lost ox")]
    [InlineData(0x4E37, "River near bank")]
    [InlineData(0x4E2D, "River ferry breaking (2 frames)")]
    [InlineData(0x4E34, "River lost barrel")]
    [InlineData(0x0C1C, "Rafting raft")]
    [InlineData(0x0C20, "Rafting progress marker")]
    [InlineData(0x3F38, "Trader Big Louie")]
    [InlineData(0x3F42, "Trader Alonzo")]
    [InlineData(0x3F37, "Guidebook illustration 2")]
    [InlineData(0x3C2C, "Independence, Missouri (autumn, clear)")]
    [InlineData(0x3C5D, "Fort Laramie (snow, overcast)")]
    [InlineData(0x3C69, "Independence Rock (autumn, overcast)")]
    [InlineData(0x3CC8, "The Dalles (clear)")]
    [InlineData(0x4EEA, "Snakebite")]
    [InlineData(0x4F20, "Broken wagon wheel (snow)")]
    [InlineData(0x4EFD, "Broken wagon wheel (bare ground)")]
    [InlineData(0x4EF7, "Bad water (snow, clear)")]
    [InlineData(0x4F28, "A grave by the trail (overcast)")]
    [InlineData(0x4F07, "Help from an Indian (to South Pass)")]
    [InlineData(0x4EFE, "Dead ox (storm, unused)")]
    public void BothEditionsNameAPictureAlike(int id, string label)
    {
        Assert.Equal(label, PeRawBitmapRegistry.ById[(ushort)id].DisplayPrefix);
        Assert.True(NeRawBitmapRegistry.TryGet((ushort)id, out var other));
        Assert.Equal(PeRawBitmapRegistry.ById[(ushort)id], other);
    }

    /// <summary>The second picture of a pair shows any sky but a clear one; snow comes before the season.</summary>
    [Theory]
    [InlineData(false, true, 0)]
    [InlineData(false, false, 1)]
    [InlineData(true, true, 2)]
    [InlineData(true, false, 3)]
    public void ALandmarkShowsThePictureOfTheGroundAndTheSky(bool snow, bool clear, int expected) =>
        Assert.Equal(expected, PlacePictures.Index(snow, clear));
}
