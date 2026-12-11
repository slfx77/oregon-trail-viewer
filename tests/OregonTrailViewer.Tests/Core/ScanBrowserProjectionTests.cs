using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks Oregon metadata, source identity and export independence through the actual shared projection.</summary>
public sealed class ScanBrowserProjectionTests
{
    [Fact]
    public void AssetRowsKeepModulesAndUseLocationToControlDirectoryRecursion()
    {
        var resource = Node(NodeKind.RcDataText, "credits");
        var archive = Node(NodeKind.Container, "original.dll", resource);
        var nestedFile = Node(NodeKind.LooseBmp, "map.bmp");
        var folder = Node(NodeKind.Folder, "artwork", nestedFile);
        var rootFile = Node(NodeKind.LooseWav, "sound.wav");
        var root = Node(NodeKind.Folder, "root", folder, archive, rootFile);
        var comparer = Comparer<ScanNode>.Create((left, right) =>
            StringComparer.Ordinal.Compare(left.DisplayName, right.DisplayName));
        using var projection = new ScanBrowserProjection();
        projection.Attach(new ScanResult("/source", root));

        Assert.Equal([archive, rootFile], projection.AssetRows(root, includeSubfolders: false, comparer));
        Assert.Equal([nestedFile, archive, resource, rootFile],
            projection.AssetRows(root, includeSubfolders: true, comparer));
        Assert.Equal([nestedFile], projection.AssetRows(folder, includeSubfolders: false, comparer));
        Assert.Equal([resource], projection.AssetRows(archive, includeSubfolders: false, comparer));
        Assert.True(projection.IsVisible(folder));

        projection.SetQuery("map.bmp");
        Assert.Empty(projection.AssetRows(root, includeSubfolders: false, comparer));
        Assert.Equal([nestedFile], projection.AssetRows(root, includeSubfolders: true, comparer));
        var standalone = Node(NodeKind.LooseBmp, "map.bmp");
        projection.Attach(new ScanResult("/replacement", standalone));
        Assert.Empty(projection.AssetRows(root, includeSubfolders: true, comparer));
        Assert.Equal([standalone], projection.AssetRows(standalone, includeSubfolders: false, comparer));
    }

    /// <summary>Search preserves nested context while independent type choices hide only their original assets.</summary>
    [Fact]
    public void NestedSearchAndTypeDecisionsRetainOnlyRequiredContext()
    {
        var wave = Node(NodeKind.LooseWav, "target.wav");
        var image = Node(NodeKind.LooseBmp, "other.bmp");
        var unsupported = Node(NodeKind.Unsupported, "target.dat");
        var folder = Node(NodeKind.Folder, "nested", wave, image, unsupported);
        var empty = Node(NodeKind.Container, "empty.dll");
        var emptyFolder = Node(NodeKind.Folder, "empty folder");
        var root = Node(NodeKind.Folder, "root", folder, empty, emptyFolder, Node(NodeKind.LooseWav, "sibling.wav"));
        using var projection = new ScanBrowserProjection();
        projection.Attach(new ScanResult("/source", root));
        Assert.True(projection.Contains(empty));
        Assert.True(projection.IsVisible(empty));
        Assert.True(projection.IsVisible(emptyFolder));
        projection.SetQuery("empty");
        Assert.Equal([root, empty, emptyFolder], projection.VisibleItems);
        projection.SetQuery("TARGET");
        Assert.Equal([root, folder, wave, unsupported], projection.VisibleItems);
        projection.Types.SetSelected(nameof(NodeKind.Unsupported), false);
        Assert.Equal([root, folder, wave], projection.VisibleItems);
        Assert.False(projection.IsVisible(empty));
        Assert.True(projection.Contains(unsupported));
        Assert.False(projection.IsVisible(unsupported));
        projection.SetQuery("nested");
        Assert.Equal([root, folder, wave, image], projection.VisibleItems);
        Assert.Equal(2, projection.Types.Options.Single(option => option.Id == nameof(NodeKind.LooseWav)).Count);
        Assert.Equal("Assets.Category.Unsupported",
            projection.Types.Options.Single(option => option.Id == nameof(NodeKind.Unsupported)).LabelKey);
        Assert.DoesNotContain(projection.Types.Options, option => option.Id == nameof(NodeKind.Folder));
        Assert.DoesNotContain(projection.Types.Options, option => option.Id == nameof(NodeKind.Container));
        projection.Types.SelectAll(false);
        Assert.Empty(projection.VisibleItems);
        Assert.Equal([wave, image, unsupported], folder.Children);
    }

    /// <summary>Duplicate resource names remain separate occurrences searchable by original details and language.</summary>
    [Theory]
    [InlineData("0x0407", 0x407)]
    [InlineData("1031", 0x407)]
    [InlineData("German detail", 0x407)]
    [InlineData("0x0409", 0x409)]
    public void OriginalLanguageAndMetadataSelectExactResourceOccurrence(string query, int language)
    {
        var english = new ScanNode(NodeKind.RcDataText, "same name", "/source/resources.dll")
        {
            ResourceTypeId = 10,
            ResourceNameId = 7,
            ResourceNameString = "CREDITS",
            ResourceLanguageId = 0x409,
            Detail = "English detail",
            IsChecked = true
        };
        var german = new ScanNode(NodeKind.RcDataText, "same name", "/source/resources.dll")
        {
            ResourceTypeId = 10,
            ResourceNameId = 7,
            ResourceNameString = "CREDITS",
            ResourceLanguageId = 0x407,
            Detail = "German detail",
            IsChecked = null
        };
        var container = Node(NodeKind.Container, "resources.dll", english, german);
        using var projection = new ScanBrowserProjection();
        projection.Attach(new ScanResult("/source", container));
        projection.SetQuery(query);
        var resource = Assert.Single(projection.VisibleItems, node => node.Kind == NodeKind.RcDataText);
        Assert.Same(language == 0x407 ? german : english, resource);
        Assert.Equal((ushort)language, resource.ResourceIdentity!.Value.LanguageId);
        Assert.True(english.IsChecked);
        Assert.Null(german.IsChecked);
        projection.SetQuery("credits");
        Assert.Equal([container, english, german], projection.VisibleItems);
        projection.SetQuery("7");
        Assert.Equal([container, english, german], projection.VisibleItems);
    }

    /// <summary>Source retirement preserves query and surviving type decisions while removing every old node handle.</summary>
    [Fact]
    public void ClearAndReplacementRetainDecisionsOnlyForSurvivingKinds()
    {
        var oldWave = Node(NodeKind.LooseWav, "target.wav");
        var oldImage = Node(NodeKind.LooseBmp, "target.bmp");
        using var projection = new ScanBrowserProjection();
        projection.Attach(new ScanResult("/source", Node(NodeKind.Folder, "old", oldWave, oldImage)));
        var visible = projection.VisibleItems;
        projection.SetQuery("target");
        projection.Types.SetSelected(nameof(NodeKind.LooseWav), false);
        projection.Clear();
        Assert.Empty(visible);
        Assert.False(projection.Contains(oldWave));
        Assert.Equal("target", projection.Query);
        var newWave = Node(NodeKind.LooseWav, "target.wav");
        var newMidi = Node(NodeKind.LooseMid, "target.mid");
        var newRoot = Node(NodeKind.Folder, "new", newWave, newMidi);
        projection.Attach(new ScanResult("/source", newRoot));
        Assert.Same(visible, projection.VisibleItems);
        Assert.Equal([newRoot, newMidi], visible);
        Assert.True(projection.Contains(newWave));
        Assert.False(projection.Contains(oldImage));
        Assert.False(projection.Types.IsSelected(nameof(NodeKind.LooseWav)));
        Assert.DoesNotContain(projection.Types.Options, option => option.Id == nameof(NodeKind.LooseBmp));
        projection.Attach(new ScanResult("/source", Node(NodeKind.Folder, "last", oldImage)));
        Assert.True(projection.Types.IsSelected(nameof(NodeKind.LooseBmp)));
    }

    /// <summary>Actual scanner-backed export capture and recursive checks remain independent of search and type visibility.</summary>
    [Fact]
    public async Task FilteringDoesNotChangeScannedChecksOrExportCapture()
    {
        var source = Path.Combine(Path.GetTempPath(), "OtvBrowse-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(source);
        try
        {
            HeaderFixtures.WriteBitmap(source, "image.bmp", 1, 1, 24);
            HeaderFixtures.WriteWave(source, "sound.wav", 22050, 1, 8, 20);
            await using var workspace = new ExploreWorkspace();
            var token = TestContext.Current.CancellationToken;
            await workspace.OpenAsync(source, cancellationToken: token);
            var snapshot = workspace.Session.Current!;
            var checks = await ScanCheckSelection.CreateAsync(snapshot, token);
            checks.Checks.SetChecked(snapshot, checks.Content.Scan.Root, true);
            var capture = checks.CaptureSelected(snapshot);
            var notifications = 0;
            checks.Checks.Changed += (_, _) => notifications++;
            using var projection = new ScanBrowserProjection();
            projection.Attach(checks.Content.Scan);
            projection.SetQuery("sound.wav");
            projection.Types.SetSelected(nameof(NodeKind.LooseWav), false);
            Assert.Empty(projection.VisibleItems);
            Assert.Equal(capture, checks.CaptureSelected(snapshot));
            Assert.Equal(2, checks.Checks.SelectedCount);
            Assert.True(checks.Content.Scan.Root.IsChecked);
            Assert.All(capture, node => Assert.True(node.IsChecked));
            projection.Clear();
            Assert.Equal(capture, checks.CaptureSelected(snapshot));
            Assert.Equal(0, notifications);
        }
        finally { Directory.Delete(source, true); }
    }

    /// <summary>Notifications expose complete original membership, while identical queries avoid redundant tree rebuilding.</summary>
    [Fact]
    public void NotificationsObserveCommittedMembershipAndDisposalRetiresNodes()
    {
        var leaf = Node(NodeKind.LooseWav, "sound.wav");
        var root = Node(NodeKind.Folder, "root", leaf);
        var projection = new ScanBrowserProjection();
        var notifications = 0;
        projection.Changed += (_, _) =>
        {
            notifications++;
            Assert.All(projection.VisibleItems, node =>
            {
                Assert.True(projection.Contains(node));
                Assert.True(projection.IsVisible(node));
            });
            Assert.Throws<InvalidOperationException>(() => projection.Clear());
        };
        projection.Attach(new ScanResult("/source", root));
        projection.SetQuery("sound");
        Assert.Equal(1, notifications);
        projection.Types.SelectAll(false);
        Assert.Equal(2, notifications);
        projection.Dispose();
        Assert.False(projection.Contains(leaf));
        Assert.False(projection.IsVisible(root));
        Assert.Empty(projection.VisibleItems);
        Assert.Throws<ObjectDisposedException>(() => projection.SetQuery("sound"));
        projection.Dispose();
    }

    /// <summary>Builds original scan-node fixtures through the application's parent/child attachment method.</summary>
    /// <param name="kind">The source kind used for visibility options.</param>
    /// <param name="name">The original display name.</param>
    /// <param name="children">Original child objects in source order.</param>
    /// <returns>The unchanged node object used by the projection and assertions.</returns>
    private static ScanNode Node(NodeKind kind, string name, params ScanNode[] children)
    {
        var node = new ScanNode(kind, name, "/source/" + name);
        foreach (var child in children) node.AddChild(child);
        return node;
    }
}
