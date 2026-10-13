using System.Buffers.Binary;
using System.Text;
using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class PortableResourceTests
{
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void PeReader_PreservesNamedNumericAndLanguageIdentity(bool pe64)
    {
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var otherLanguage = numeric with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("CUSTOM"), ResourceId.FromName("../image"), 0);
        using var module = PeResources.PeModule.Parse(PeFixtures.Build([(numeric, [1, 2]), (otherLanguage, [3]), (named, [4, 5, 6])], pe64), TestContext.Current.CancellationToken);
        Assert.Equal(3, module.EnumerateResources().Count);
        Assert.Equal([1, 2], module.LoadResourceBytesById(numeric));
        Assert.Equal([3], module.LoadResource(10, 7));
        Assert.Equal([4, 5], module.LoadResourcePreview(named, 2));
        Assert.Throws<InvalidOperationException>(() => module.LoadResourceBytesById(numeric with { LanguageId = 1 }));
    }

    [Fact]
    public void PeReader_RejectsDirectoryCycles()
    {
        var bytes = Fixture();
        PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 20, 0x80000000u);
        Assert.Throws<InvalidDataException>(() => PeResources.PeModule.Parse(bytes, TestContext.Current.CancellationToken));
    }

    [Fact]
    public void PeReader_RejectsOutOfBoundsNameAndPayload()
    {
        var bytes = Fixture();
        PeFixtures.U32(bytes, PeFixtures.ResourceOffset + 16, 0x8000ffffu);
        Assert.Throws<InvalidDataException>(() => PeResources.PeModule.Parse(bytes, TestContext.Current.CancellationToken));
        bytes = Fixture();
        var typeDirectory = (int)(BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(PeFixtures.ResourceOffset + 20)) & 0x7fffffffu);
        var nameDirectory = (int)(BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(PeFixtures.ResourceOffset + typeDirectory + 20)) & 0x7fffffffu);
        var dataEntry = (int)BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(PeFixtures.ResourceOffset + nameDirectory + 20));
        PeFixtures.U32(bytes, PeFixtures.ResourceOffset + dataEntry, 0xffff0000u);
        Assert.Throws<InvalidDataException>(() => PeResources.PeModule.Parse(bytes, TestContext.Current.CancellationToken));
        Assert.Throws<InvalidDataException>(() => PeResources.PeModule.Parse(bytes[..64], TestContext.Current.CancellationToken));
    }

    [Fact]
    public void Scanner_KeepsLanguageVariantsAndNamedTextResources()
    {
        var root = Path.Combine(Path.GetTempPath(), "OtvPe-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(root);
        try
        {
            var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromName("CREDITS"), 0x409);
            var path = Path.Combine(root, "test.dll");
            File.WriteAllBytes(path, PeFixtures.Build([(entry, Encoding.ASCII.GetBytes("The quick brown fox jumps over a lazy dog.")),
                (entry with { LanguageId = 0x407 }, Encoding.ASCII.GetBytes("Another meaningful description for testing resource text."))]));
            var catalog = AssetCatalog.Scan(path, TestContext.Current.CancellationToken);
            Assert.Equal(2, catalog.Count);
            Assert.All(catalog, e => Assert.True(e.CanConvert));
            Assert.Equal(2, catalog.Select(e => e.Id).Distinct().Count());
        }
        finally { Directory.Delete(root, true); }
    }

    private static byte[] Fixture() => PeFixtures.Build([(new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(1), 0), [1, 2, 3])]);
}
