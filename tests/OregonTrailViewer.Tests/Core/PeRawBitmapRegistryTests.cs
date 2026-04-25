using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class PeRawBitmapRegistryTests
{
    [Theory]
    [InlineData(0x4B00, 580, 306, "Hunt background")]
    [InlineData(0x4B0A, 580, 306, "Hunt background")]
    [InlineData(0x4B5D, 580, 306, "Hunt background")]
    [InlineData(0x3C28, 300, 177, "Location background")]
    [InlineData(0x3CCB, 300, 177, "Location background")]
    [InlineData(0x3CD2, 300, 228, "Event image")]
    [InlineData(0x4EEA, 300, 228, "Event image")]
    [InlineData(0x4F2B, 300, 228, "Event image")]
    [InlineData(0x0BB8, 541, 384, "Rafting background")]
    [InlineData(0x0C1C, 432, 61, "Rafting sprite")]
    [InlineData(0x0C20, 11, 11, "Rafting sprite")]
    [InlineData(0x0C21, 576, 152, "Rafting river strip")]
    [InlineData(0x0898, 5, 5, "Hunt projectile")]
    [InlineData(0x3B60, 300, 133, "Trail map")]
    [InlineData(0x3B2E, 637, 14, "Overland travel background")]
    [InlineData(0x3B2F, 787, 6, "Overland travel background")]
    [InlineData(0x3AFE, 67, 25, "Overland travel sprite")]
    [InlineData(0x3B02, 67, 25, "Overland travel sprite")]
    [InlineData(0x3B12, 67, 25, "Overland travel sprite")]
    [InlineData(0x3B17, 67, 25, "Overland travel sprite")]
    [InlineData(0x3CF1, 32, 32, "Trail map pointer")]
    [InlineData(0x3CFC, 32, 32, "Trail map pointer")]
    [InlineData(0x4A56, 620, 381, "Shop location backdrop")]
    [InlineData(0x4A5B, 620, 381, "Shop location backdrop")]
    public void Registry_FixedDimensionEntries(int id, int width, int height, string category)
    {
        Assert.True(PeRawBitmapRegistry.TryGet((ushort)id, out var def));
        Assert.Equal(category, def.Category);
        Assert.Equal(width, def.FixedWidth);
        Assert.Equal(height, def.Height);
    }

    [Theory]
    [InlineData(0x07D0, 23, "Hunt target 0 primary")]
    [InlineData(0x07D5, 43, "Hunt target 5 primary")]
    [InlineData(0x07D9, 30, "Hunt target 9 primary")]
    [InlineData(0x0834, 20, "Hunt target 0 mirror")]
    [InlineData(0x0839, 40, "Hunt target 5 mirror")]
    [InlineData(0x083D, 26, "Hunt target 9 mirror")]
    public void Registry_HuntTargetSpritesHaveDynamicWidth(int id, int height, string displayPrefix)
    {
        Assert.True(PeRawBitmapRegistry.TryGet((ushort)id, out var def));
        Assert.Equal("Hunt target sprite", def.Category);
        Assert.Null(def.FixedWidth);
        Assert.Equal(height, def.Height);
        Assert.Equal(displayPrefix, def.DisplayPrefix);
    }

    [Theory]
    [InlineData(0x4B06)]  // gap between hunt terrain variants
    [InlineData(0x3C2E)]  // gap in location frames
    [InlineData(0x07CF)]  // below primary hunt target base
    [InlineData(0x07DA)]  // above primary (this is the bounds-rect type id)
    [InlineData(0x0833)]  // below mirror base
    [InlineData(0x083E)]  // above mirror range
    [InlineData(0x4B60)]  // past every hunt-background terrain+variant
    [InlineData(0x3F34)]  // just below the guidebook illustration range
    [InlineData(0x3F4C)]  // just above the guidebook illustration range
    public void Registry_ExcludesNonMembers(int id)
    {
        Assert.False(PeRawBitmapRegistry.TryGet((ushort)id, out _));
    }

    [Fact]
    public void Registry_CategoryCounts()
    {
        var byCategory = PeRawBitmapRegistry.ById.Values
            .GroupBy(d => d.Category)
            .ToDictionary(g => g.Key, g => g.Count());

        Assert.Equal(60, byCategory["Hunt background"]);
        Assert.Equal(72, byCategory["Event image"]);
        Assert.Equal(20, byCategory["Hunt target sprite"]);
        Assert.True(byCategory["Location background"] > 0);
        Assert.Equal(1, byCategory["Rafting background"]);
        Assert.Equal(5, byCategory["Rafting sprite"]);
        Assert.Equal(1, byCategory["Rafting river strip"]);
        Assert.Equal(1, byCategory["Hunt projectile"]);
        Assert.Equal(1, byCategory["Trail map"]);
        Assert.Equal(2, byCategory["Overland travel background"]);
        // 11 base + overlay frames plus the 0x3B11 transition frame.
        Assert.Equal(12, byCategory["Overland travel sprite"]);
        Assert.Equal(12, byCategory["Trail map pointer"]);
        Assert.Equal(6, byCategory["Shop location backdrop"]);
        Assert.Equal(1, byCategory["River crossing backdrop"]);
        Assert.Equal(2, byCategory["River crossing layer"]);
        Assert.Equal(6, byCategory["River crossing wagon"]);
        Assert.Equal(4, byCategory["River crossing crash piece"]);
        Assert.Equal(23, byCategory["Guidebook illustration"]);
        Assert.Equal(4, byCategory["Splash illustration"]);
        Assert.Equal(1, byCategory["Trail incident illustration"]);
    }

    [Fact]
    public void Registry_HuntTargetSpritesAllHaveNullFixedWidth()
    {
        var targets = PeRawBitmapRegistry.ById.Values
            .Where(d => d.Category == "Hunt target sprite")
            .ToList();

        Assert.Equal(20, targets.Count);
        Assert.All(targets, d => Assert.Null(d.FixedWidth));
    }

    [Fact]
    public void Registry_FixedDimensionEntriesAllHaveFixedWidth()
    {
        var nonSprites = PeRawBitmapRegistry.ById.Values
            .Where(d => d.Category != "Hunt target sprite")
            .ToList();

        Assert.All(nonSprites, d => Assert.NotNull(d.FixedWidth));
    }
}
