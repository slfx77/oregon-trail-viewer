using OregonTrailViewer.Core;
using Xunit;
using Fixture = OregonTrailViewer.Tests.Core.SelectedResourceCaptureFixture;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks selected immutable resource capture without reading unrelated payloads or changing borrowed input ownership.</summary>
public sealed class SelectedResourceCaptureTests
{
    private static readonly byte[] English = [0x45, 1, 2];
    private static readonly byte[] German = [0x44, 3, 4];
    private static readonly byte[] Neutral = [0x4E, 5];
    private static readonly byte[] Named = [0x50, 6, 7, 8];

    /// <summary>A tiny selected payload is copied independently while a large unrelated allocation remains entirely unread.</summary>
    /// <param name="format">The original PE32, PE32+ or NE metadata format.</param>
    [Theory]
    [InlineData("PE32")]
    [InlineData("PE64")]
    [InlineData("NE")]
    public void SparseSelectionSkipsUnrelatedPayloadAndOwnsIndependentCursors(string format)
    {
        var fixture = Fixture.Sparse(format);
        var expected = fixture.Selected.ToArray();
        var selectedBytesRead = 0;
        using var sparse = new ResourceCaptureTestStream(fixture.Length,
            (0, fixture.Metadata), (Fixture.SelectedOffset, fixture.Selected))
        {
            Position = 17,
            ReadBudget = 65536
        };
        using var input = new ResourceReadTestStream(sparse, (offset, count) =>
        {
            Assert.True(count == 0 || offset + count <= fixture.UnrelatedOffset);
            if (offset >= Fixture.SelectedOffset && offset < Fixture.SelectedOffset + expected.Length)
            {
                selectedBytesRead += count;
            }
        });
        using var first = Open(input, format, fixture.Entry, TestContext.Current.CancellationToken);
        using var second = Open(input, format, fixture.Entry, TestContext.Current.CancellationToken);
        Assert.Equal(2 * expected.Length, selectedBytesRead);
        Assert.InRange(sparse.BytesRead, 1, 65536);
        Assert.InRange(sparse.MaximumRequested, 1, 65536);
        Assert.Equal(17, input.Position);
        Assert.True(input.CanRead);
        Array.Fill(fixture.Selected, (byte)0xCC);
        input.Dispose();

        Assert.False(first.CanWrite);
        Assert.Throws<NotSupportedException>(() => first.WriteByte(1));
        Assert.Equal(expected[0], first.ReadByte());
        Assert.Equal(0, second.Position);
        AssertBytes(second, expected);
        second.Dispose();
        first.Position = 0;
        AssertBytes(first, expected);
    }

    /// <summary>Whole-module compatibility parsing still reads every payload and exposes the original unrelated source error.</summary>
    /// <param name="format">The PE or NE whole-module parser.</param>
    [Theory]
    [InlineData("PE32")]
    [InlineData("NE")]
    public void WholeModuleCaptureStillSurfacesUnrelatedPayloadFailure(string format)
    {
        var fixture = Fixture.Sparse(format);
        var original = new IOException("Unrelated original payload cannot be read.");
        using var input = new ResourceReadTestStream(new ResourceCaptureTestStream(fixture.Length,
            (0, fixture.Metadata), (Fixture.SelectedOffset, fixture.Selected))
        { Position = 23 }, (offset, count) =>
        {
            if (count > 0 && offset >= fixture.UnrelatedOffset)
            {
                throw original;
            }
        });

        var failure = Assert.Throws<IOException>(() =>
        {
            using IResourceContainer module = format == "NE"
                ? NeResources.NeModule.Parse(input, "whole-ne", TestContext.Current.CancellationToken)
                : PeResources.PeModule.Parse(input, TestContext.Current.CancellationToken);
        });
        Assert.Same(original, failure);
        Assert.Equal(23, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Selected source failures propagate unchanged while borrowed input remains open at its incoming cursor.</summary>
    /// <param name="format">The selected-resource parser.</param>
    [Theory]
    [InlineData("PE32")]
    [InlineData("NE")]
    public void SelectedPayloadFailurePreservesOriginalException(string format)
    {
        var fixture = Fixture.Sparse(format);
        var original = new IOException("Selected original payload cannot be read.");
        original.Data["fixture-evidence"] = "original";
        using var input = new ResourceReadTestStream(new ResourceCaptureTestStream(fixture.Length,
            (0, fixture.Metadata), (Fixture.SelectedOffset, fixture.Selected))
        { Position = 19 }, (offset, count) =>
        {
            if (count > 0 && offset >= Fixture.SelectedOffset)
            {
                throw original;
            }
        });
        var failure = Assert.Throws<IOException>(() =>
        {
            using var selected = Open(input, format, fixture.Entry, TestContext.Current.CancellationToken);
        });
        Assert.Same(original, failure);
        Assert.Equal("original", failure.Data["fixture-evidence"]);
        Assert.Equal(19, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>Cancellation before admission, during metadata or during selected copying never publishes a partial cursor.</summary>
    /// <param name="format">The actual parser.</param><param name="phase">The deterministic source boundary that requests cancellation.</param>
    [Theory]
    [InlineData("PE32", "before")]
    [InlineData("PE32", "metadata")]
    [InlineData("PE32", "payload")]
    [InlineData("NE", "before")]
    [InlineData("NE", "metadata")]
    [InlineData("NE", "payload")]
    public void CancellationPreservesTokenAndBorrowedCursor(string format, string phase)
    {
        var fixture = Fixture.Sparse(format);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        if (phase == "before")
        {
            cancellation.Cancel();
        }
        using var sparse = new ResourceCaptureTestStream(fixture.Length,
            (0, fixture.Metadata), (Fixture.SelectedOffset, fixture.Selected))
        { Position = 29, ReadBudget = 65536 };
        using var input = new ResourceReadTestStream(sparse, (offset, count) =>
        {
            if (count > 0 && (phase == "metadata" || phase == "payload" && offset >= Fixture.SelectedOffset))
            {
                cancellation.Cancel();
            }
        });
        var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
        {
            using var selected = Open(input, format, fixture.Entry, cancellation.Token);
        });
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(29, input.Position);
        Assert.True(input.CanRead);
        if (phase == "before")
        {
            Assert.Equal(0, input.ReadCalls);
        }
        else
        {
            Assert.InRange(sparse.BytesRead, 1, 65536);
        }
    }

    /// <summary>Explicit, neutral, lowest-language and named identities match the unchanged whole-module byte API.</summary>
    /// <param name="hasNeutral">Whether neutral language is present alongside the two explicit variants.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void PeSelectionPreservesLanguageAndNamedIdentity(bool hasNeutral)
    {
        var english = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var german = english with { LanguageId = 0x407 };
        var named = new ResourceEntry(ResourceId.FromName("DATA"), ResourceId.FromName("../original"), 0x409);
        List<(ResourceEntry Entry, byte[] Bytes)> resources = [(english, English), (german, German), (named, Named)];
        if (hasNeutral)
        {
            resources.Add((english with { LanguageId = 0 }, Neutral));
        }
        var bytes = PeFixtures.Build(resources);
        using var module = PeResources.PeModule.Parse(bytes, TestContext.Current.CancellationToken);
        using var input = new MemoryStream(bytes, writable: false) { Position = 31 };
        foreach (var (entry, expected) in resources)
        {
            using var selected = Open(input, "PE32", entry, TestContext.Current.CancellationToken);
            Assert.Equal(expected, module.LoadResourceBytesById(entry));
            AssertBytes(selected, expected);
        }
        using var defaultLanguage = Open(input, "PE32", english with { LanguageId = null }, TestContext.Current.CancellationToken);
        AssertBytes(defaultLanguage, hasNeutral ? Neutral : German);
        Assert.Throws<InvalidOperationException>(() =>
        {
            using var missing = Open(input, "PE32", english with { LanguageId = 1 }, TestContext.Current.CancellationToken);
        });
        Assert.Equal(31, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>The last numeric NE duplicate wins with its padded length; language remains irrelevant to NE identity.</summary>
    [Fact]
    public void NeSelectionPreservesFinalDuplicateAndSectorPadding()
    {
        var bytes = NeFixtures.BuildMinimalNe(4,
            [new NeFixtures.ResourceSpec(10, 7, English), new NeFixtures.ResourceSpec(10, 7, German)]);
        using var module = NeResources.NeModule.Parse(bytes, "duplicate-ne", TestContext.Current.CancellationToken);
        using var input = new MemoryStream(bytes, writable: false) { Position = 13 };
        var expected = new byte[16];
        German.CopyTo(expected, 0);
        using var selected = Open(input, "NE", new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409),
            TestContext.Current.CancellationToken);
        Assert.Equal(2, module.EnumerateResources().Count);
        Assert.Equal(expected, module.LoadResource(10, 7));
        AssertBytes(selected, expected);
        Assert.Equal(13, input.Position);
    }

    /// <summary>Both named NE identities resolve the sector-rounded original bytes through each reader.</summary>
    /// <param name="namedType">Whether the original type and name are both strings.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void NeNamedSelectionPreservesOriginalBytes(bool namedType)
    {
        var bytes = NeFixtures.BuildMinimalNe(4,
            [new NeFixtures.ResourceSpec(10, 7, English), new NeFixtures.ResourceSpec(10, 8, German)]);
        Fixture.U16(bytes, 0x90, 0x24);
        ReadOnlySpan<byte> name = [4, (byte)'N', (byte)'A', (byte)'M', (byte)'E'];
        name.CopyTo(bytes.AsSpan(0xA4));
        if (namedType)
        {
            Fixture.U16(bytes, 0x82, 0x2A);
            ReadOnlySpan<byte> type = [4, (byte)'T', (byte)'Y', (byte)'P', (byte)'E'];
            type.CopyTo(bytes.AsSpan(0xAA));
        }
        using var module = NeResources.NeModule.Parse(bytes, "named-ne", TestContext.Current.CancellationToken);
        var named = Assert.Single(module.EnumerateResources(), entry => entry.Name.IsName);
        Assert.Equal("NAME", named.Name.Name);
        Assert.Equal(namedType ? ResourceId.FromName("TYPE") : ResourceId.FromId(10), named.Type);
        var expected = new byte[16];
        English.CopyTo(expected, 0);
        IResourceContainer reader = module;
        Assert.Equal(16u, reader.GetResourceSize(named));
        Assert.Equal(expected, reader.LoadResourceBytesById(named));
        Assert.Equal(expected[..2], reader.LoadResourcePreview(named, 2));
        using var input = new MemoryStream(bytes, writable: false) { Position = 7 };
        using var selected = Open(input, "NE", named, TestContext.Current.CancellationToken);
        AssertBytes(selected, expected);
        Assert.Equal(7, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>An unrelated truncated NE allocation does not block valid selection, while selecting it retains the deferred full-read error.</summary>
    [Fact]
    public void NeSelectedExtentRetainsDeferredFailure()
    {
        var bytes = NeFixtures.BuildMinimalNe(4,
            [new NeFixtures.ResourceSpec(10, 7, English), new NeFixtures.ResourceSpec(10, 8, German)])[..^8];
        using var module = NeResources.NeModule.Parse(bytes, "clipped-ne", TestContext.Current.CancellationToken);
        using var input = new MemoryStream(bytes, writable: false) { Position = 17 };
        using var selected = Open(input, "NE", new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7)),
            TestContext.Current.CancellationToken);
        AssertBytes(selected, module.LoadResource(10, 7));
        Assert.Equal(16u, module.GetResourceSize(10, 8));
        Assert.Equal(8, module.LoadResourcePreview(10, 8, 8).Length);
        Assert.Throws<InvalidDataException>(() => module.LoadResource(10, 8));
        Assert.Throws<InvalidDataException>(() =>
        {
            using var truncated = Open(input, "NE", new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(8)),
                TestContext.Current.CancellationToken);
        });
        Assert.Equal(17, input.Position);
    }

    /// <summary>Complete PE metadata validation still rejects unrelated invalid RVAs or directory cycles before selected copying.</summary>
    /// <param name="invalidRva">Chooses an invalid later payload descriptor instead of a cyclic directory.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void PeMalformedMetadataCannotBeSkipped(bool invalidRva)
    {
        var fixture = Fixture.Sparse("PE32");
        if (invalidRva)
        {
            PeFixtures.U32(fixture.Metadata, Fixture.PeDataEntry(fixture.Metadata, 1), 0xFFFF0000);
        }
        else
        {
            PeFixtures.U32(fixture.Metadata, PeFixtures.ResourceOffset + 20, 0x80000000);
        }
        using var input = new ResourceReadTestStream(new ResourceCaptureTestStream(fixture.Length,
            (0, fixture.Metadata), (Fixture.SelectedOffset, fixture.Selected))
        { Position = 11 }, (offset, count) =>
        {
            Assert.True(count == 0 || offset < Fixture.SelectedOffset);
        });
        Assert.Throws<InvalidDataException>(() =>
        {
            using var selected = Open(input, "PE32", fixture.Entry, TestContext.Current.CancellationToken);
        });
        Assert.Equal(11, input.Position);
        Assert.True(input.CanRead);
    }

    /// <summary>The public factory releases original files and retains selected bytes through rewriting and deletion.</summary>
    /// <param name="pe">Chooses a complete PE or NE file.</param><returns>Completion after both independent streams are compared.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PublicFactorySelectionSurvivesRewriteAndDeletion(bool pe)
    {
        var token = TestContext.Current.CancellationToken;
        var entry = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7));
        var bytes = pe ? PeFixtures.Build([(entry with { LanguageId = 0 }, English)])
            : NeFixtures.BuildMinimalNe(4, [new NeFixtures.ResourceSpec(10, 7, English)]);
        var path = Path.Combine(Path.GetTempPath(), $"OtvSelectedResource-{Guid.NewGuid():N}.dll");
        try
        {
            await File.WriteAllBytesAsync(path, bytes, token);
            using var baseline = ResourceContainer.Load(path, token);
            var expected = baseline.LoadResourceBytesById(entry);
            using var first = ResourceContainer.OpenRead(path, entry, token);
            using var second = ResourceContainer.OpenRead(path, entry, token);
            await File.WriteAllBytesAsync(path, German, token);
            File.Delete(path);
            AssertBytes(first, expected);
            AssertBytes(second, expected);
        }
        finally
        {
            File.Delete(path);
        }
    }

    /// <summary>Calls the actual format-specific selected capture without transferring the fixture's source ownership.</summary>
    /// <param name="input">The borrowed whole image.</param><param name="format">Its original format.</param>
    /// <param name="entry">The exact requested identity.</param><param name="cancellationToken">The unchanged caller token.</param>
    /// <returns>The independently owned selected resource cursor.</returns>
    private static Stream Open(Stream input, string format, ResourceEntry entry, CancellationToken cancellationToken)
        => format == "NE" ? NeResources.NeModule.OpenRead(input, "selected-ne", entry, cancellationToken)
            : PeResources.PeModule.OpenRead(input, entry, cancellationToken);

    /// <summary>Checks complete immutable bytes, original length and EOF through the actual selected cursor.</summary>
    /// <param name="input">The selected resource stream at position zero.</param><param name="expected">Independently authored bytes.</param>
    private static void AssertBytes(Stream input, byte[] expected)
    {
        Assert.False(input.CanWrite);
        Assert.Equal(expected.Length, input.Length);
        Assert.Equal(0, input.Position);
        var actual = new byte[expected.Length];
        input.ReadExactly(actual);
        Assert.Equal(expected, actual);
        Assert.Equal(-1, input.ReadByte());
    }
}
