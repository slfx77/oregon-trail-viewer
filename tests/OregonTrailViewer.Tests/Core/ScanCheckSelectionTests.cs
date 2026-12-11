using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises the Oregon adapter with complete real scanner/catalog output and synthetic source files.</summary>
public sealed class ScanCheckSelectionTests : IDisposable
{
    /// <summary>Owns only this test instance's temporary synthetic source and output files.</summary>
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvChecks-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates an isolated source directory for each test.</summary>
    public ScanCheckSelectionTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes this instance's synthetic files after all source leases have been disposed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Folder checks retain originals without adding nonconvertible files to conversion batches.</summary>
    [Fact]
    public async Task FolderAndLeafExclusionUseOneCoherentSharedBatch()
    {
        var token = TestContext.Current.CancellationToken;
        var nested = Directory.CreateDirectory(Path.Combine(_root, "nested")).FullName;
        HeaderFixtures.WriteWave(nested, "first.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(nested, "second.wav", 22050, 1, 8, 30);
        await File.WriteAllTextAsync(Path.Combine(nested, "unsupported.txt"), "Original catalog only", token);
        var rawOnly = Directory.CreateDirectory(Path.Combine(nested, "only-raw")).FullName;
        await File.WriteAllTextAsync(Path.Combine(rawOnly, "notes.txt"), "Nested original without a converter", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        var folder = Assert.Single(selection.Content.Scan.Root.Children);
        var excluded = folder.Children[1];
        var batches = new List<AssetChecksChangedEventArgs<ScanNode>>();
        selection.Checks.Changed += (_, args) =>
        {
            batches.Add(args);
            Assert.All(args.Changes, change => Assert.Equal(change.IsChecked, change.Node.IsChecked));
            Assert.Equal(args.SelectedCount, selection.CaptureOriginals(snapshot).Count);
        };
        selection.Checks.Apply(snapshot, [new(folder, true), new(excluded, false)]);
        Assert.Single(batches);
        Assert.Null(folder.IsChecked);
        Assert.Null(selection.Content.Scan.Root.IsChecked);
        Assert.True(folder.Children[0].IsChecked);
        Assert.False(excluded.IsChecked);
        Assert.Same(folder.Children[0], Assert.Single(selection.CaptureSelected(snapshot)));
        var originals = selection.CaptureOriginals(snapshot);
        Assert.Equal(3, originals.Count);
        Assert.Contains(originals, entry => entry.RelativePath == "nested/unsupported.txt");
        Assert.Contains(originals, entry => entry.RelativePath == "nested/only-raw/notes.txt");
        Assert.Equal(4, selection.Content.Catalog.Count);
        selection.Checks.Apply(snapshot, [new(folder, true), new(excluded, false)]);
        Assert.Single(batches);
    }

    /// <summary>Category commands leave other checked kinds intact, and a global clear includes nonvisible descendants.</summary>
    [Fact]
    public async Task CategoryCommandsPreserveOtherChecksAndClearIncludesCollapsedChildren()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteBitmap(_root, "image.bmp", 1, 1, 24);
        var nested = Directory.CreateDirectory(Path.Combine(_root, "collapsed")).FullName;
        HeaderFixtures.WriteWave(nested, "sound.wav", 22050, 1, 8, 20);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        var root = selection.Content.Scan.Root;
        var image = Assert.Single(root.Descendants(), node => node.Kind == NodeKind.LooseBmp);
        var sound = Assert.Single(root.Descendants(), node => node.Kind == NodeKind.LooseWav);
        selection.Checks.SetChecked(snapshot, root, true);
        selection.Checks.Apply(snapshot, root.Descendants().Where(node => node.Kind == NodeKind.LooseBmp)
            .Select(node => new AssetCheckChange<ScanNode>(node, false)));
        Assert.True(sound.IsChecked);
        Assert.False(image.IsChecked);
        Assert.Same(sound, Assert.Single(selection.CaptureSelected(snapshot)));
        selection.Checks.Apply(snapshot, [new(image, true)]);
        Assert.Equal(2, selection.Checks.SelectedCount);
        selection.Checks.Clear(snapshot);
        Assert.Equal(0, selection.Checks.SelectedCount);
        Assert.All(root.Descendants().Prepend(root), node => Assert.False(node.IsChecked));
    }

    /// <summary>Named/numeric resources and equal names in different languages retain original opaque catalog IDs and bytes.</summary>
    [Fact]
    public async Task ResourceIdentityIncludesLanguageAndEscapedNames()
    {
        var token = TestContext.Current.CancellationToken;
        var named = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromName("../CREDITS"), 0x409);
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var payloads = new[]
        {
            (named, Encoding.ASCII.GetBytes("The first original description is in this resource.")),
            (named with { LanguageId = 0x407 }, Encoding.ASCII.GetBytes("The second original description has a different language.")),
            (numeric, Encoding.ASCII.GetBytes("A numeric resource name must remain a separate identity."))
        };
        var nested = Directory.CreateDirectory(Path.Combine(_root, "folder with space")).FullName;
        await File.WriteAllBytesAsync(Path.Combine(nested, "resources.dll"), PeFixtures.Build(payloads), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent();
        var snapshot = lease!.Snapshot;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        selection.Checks.SetChecked(snapshot, selection.Content.Scan.Root, true);
        var identities = selection.Checks.CaptureSelected(snapshot);
        Assert.Equal(3, identities.Count);
        Assert.Equal(3, identities.Select(identity => identity.Path).Distinct(StringComparer.Ordinal).Count());
        Assert.All(identities, identity => Assert.Contains("folder%20with%20space%2Fresources.dll#", identity.Path, StringComparison.Ordinal));
        Assert.Equal(selection.Content.Catalog.Select(entry => entry.Id).Order(StringComparer.Ordinal),
            identities.Select(identity => identity.Path).Order(StringComparer.Ordinal));
        foreach (var identity in identities)
        {
            var entry = Assert.Single(selection.Content.Catalog, entry => entry.Id == identity.Path);
            await using var stream = await snapshot.Source.OpenReadAsync(identity, token);
            using var bytes = new MemoryStream();
            await stream.CopyToAsync(bytes, token);
            Assert.Equal(payloads.Single(pair => pair.Item1 == entry.Resource).Item2, bytes.ToArray());
        }
        Assert.Equal(new ushort?[] { 0x407, 0x409, 0x409 },
            selection.CaptureSelected(snapshot).Select(node => node.ResourceLanguageId).Order());
    }

    /// <summary>A same-path refresh replaces node ownership; old view events and old-source commands are rejected.</summary>
    [Fact]
    public async Task SamePathRefreshRejectsOldNodesAndStartsWithNoChecks()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var originalSnapshot = workspace.Session.Current!;
        var original = await ScanCheckSelection.CreateAsync(originalSnapshot, token);
        var oldNode = Assert.Single(original.Content.Scan.Root.Children);
        original.Checks.SetChecked(originalSnapshot, oldNode, true);
        await workspace.OpenAsync(_root, refresh: true, cancellationToken: token);
        var currentSnapshot = workspace.Session.Current!;
        var current = await ScanCheckSelection.CreateAsync(currentSnapshot, token);
        var newNode = Assert.Single(current.Content.Scan.Root.Children);
        Assert.Equal(oldNode.FilePath, newNode.FilePath);
        Assert.NotSame(oldNode, newNode);
        Assert.False(current.ContainsCurrentNode(currentSnapshot, oldNode));
        Assert.False(original.ContainsCurrentNode(currentSnapshot, oldNode));
        Assert.False(original.ContainsCurrentNode(originalSnapshot, oldNode));
        Assert.True(current.ContainsCurrentNode(currentSnapshot, newNode));
        Assert.Throws<ArgumentException>(() => current.Checks.SetChecked(currentSnapshot, oldNode, true));
        Assert.Throws<InvalidOperationException>(() => original.CaptureSelected(currentSnapshot));
        Assert.Throws<InvalidOperationException>(() => original.Checks.Clear(originalSnapshot));
        Assert.False(newNode.IsChecked);
        Assert.Equal(0, current.Checks.SelectedCount);
    }

    /// <summary>An event without a published snapshot is rejected without disturbing the current checked catalog.</summary>
    [Fact]
    public async Task MissingCurrentSnapshotRejectsEventWithoutChangingSelection()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        var leaf = Assert.Single(selection.Content.Scan.Root.Children);
        selection.Checks.SetChecked(snapshot, leaf, true);

        Assert.False(selection.ContainsCurrentNode(null, leaf));

        Assert.True(selection.ContainsCurrentNode(snapshot, leaf));
        Assert.True(leaf.IsChecked);
        Assert.Same(leaf, Assert.Single(selection.CaptureSelected(snapshot)));
    }

    /// <summary>Captured converter nodes remain stable after clear/replacement while the export caller retains its own lease.</summary>
    [Fact]
    public async Task CapturedConversionKeepsOriginalNodesAndLeaseAfterReplacement()
    {
        var token = TestContext.Current.CancellationToken;
        var first = Directory.CreateDirectory(Path.Combine(_root, "first")).FullName;
        var second = Directory.CreateDirectory(Path.Combine(_root, "second")).FullName;
        HeaderFixtures.WriteWave(first, "sound.wav", 22050, 1, 8, 20);
        HeaderFixtures.WriteWave(second, "sound.wav", 11025, 1, 8, 40);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(first, cancellationToken: token);
        await using var lease = workspace.Session.AcquireCurrent();
        var snapshot = lease!.Snapshot;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        selection.Checks.SetChecked(snapshot, selection.Content.Scan.Root, true);
        var selected = selection.CaptureSelected(snapshot);
        var identity = Assert.Single(selection.Checks.CaptureSelected(snapshot));
        selection.Checks.Clear(snapshot);
        await workspace.OpenAsync(second, cancellationToken: token);
        Assert.False(Assert.Single(selected).IsChecked);
        var result = Assert.Single(await new BatchConverter(Path.Combine(_root, "output")).RunAsync(selected,
            new ConversionOptions(first), cancellationToken: token));
        Assert.True(result.Success, result.Message);
        Assert.Equal(await File.ReadAllBytesAsync(Path.Combine(first, "sound.wav"), token),
            await File.ReadAllBytesAsync(result.OutputPath!, token));
        await using var retained = await snapshot.Source.OpenReadAsync(identity, token);
        Assert.True(retained.Length > 44);
    }

    /// <summary>A late appended node is not silently attached to the fixed controller or included in export capture.</summary>
    [Fact]
    public async Task LateDiscoveryRequiresNewSourceCatalog()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        var late = new ScanNode(NodeKind.LooseWav, "late.wav", Path.Combine(_root, "late.wav"));
        selection.Content.Scan.Root.AddChild(late);
        Assert.False(selection.ContainsCurrentNode(snapshot, late));
        Assert.Throws<ArgumentException>(() => selection.Checks.SetChecked(snapshot, late, true));
        selection.Checks.SetChecked(snapshot, selection.Content.Scan.Root, true);
        Assert.Single(selection.CaptureSelected(snapshot));
        Assert.False(late.IsChecked);
    }

    /// <summary>Nullable leaf checks retain their existing semantics without exporting an indeterminate resource.</summary>
    [Fact]
    public async Task NullableLeafIsNotExportedAndAggregatesMixedParent()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
        var leaf = Assert.Single(selection.Content.Scan.Root.Children);
        selection.Checks.SetChecked(snapshot, leaf, null);
        Assert.Null(leaf.IsChecked);
        Assert.Null(selection.Content.Scan.Root.IsChecked);
        Assert.Empty(selection.CaptureSelected(snapshot));
        selection.Checks.SetChecked(snapshot, selection.Content.Scan.Root, false);
        Assert.False(leaf.IsChecked);
        Assert.False(selection.Content.Scan.Root.IsChecked);
    }
}
