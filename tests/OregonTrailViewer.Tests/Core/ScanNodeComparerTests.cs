using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks the existing sibling order and its independence from original topology and shared conversion checks.</summary>
public sealed class ScanNodeComparerTests
{
    /// <summary>All columns retain nonempty branches first, stable case-insensitive ties, and ordinary empty-folder ordering.</summary>
    /// <param name="column">The original metadata column selected by the user.</param>
    /// <param name="descending">The requested direction within branch and leaf groups.</param>
    /// <param name="expected">The explicit expected sibling names, including distinguishable equal-case variants.</param>
    [Theory]
    [InlineData(ScanNodeSortColumn.Name, false, "middle;zeta.dll;alpha.wav;ALPHA.wav;beta;delta.dll;gamma.wav")]
    [InlineData(ScanNodeSortColumn.Name, true, "zeta.dll;middle;gamma.wav;delta.dll;beta;alpha.wav;ALPHA.wav")]
    [InlineData(ScanNodeSortColumn.Detail, false, "zeta.dll;middle;gamma.wav;alpha.wav;ALPHA.wav;beta;delta.dll")]
    [InlineData(ScanNodeSortColumn.Detail, true, "middle;zeta.dll;delta.dll;beta;alpha.wav;ALPHA.wav;gamma.wav")]
    [InlineData(ScanNodeSortColumn.Size, false, "zeta.dll;middle;delta.dll;alpha.wav;ALPHA.wav;beta;gamma.wav")]
    [InlineData(ScanNodeSortColumn.Size, true, "middle;zeta.dll;gamma.wav;beta;alpha.wav;ALPHA.wav;delta.dll")]
    public void StableSiblingOrderPreservesBranchPrecedenceAndEmptyRows(ScanNodeSortColumn column,
        bool descending, string expected)
    {
        var root = Node(NodeKind.Folder, "root", string.Empty, 0);
        var folder = Node(NodeKind.Folder, "middle", "Middle", 200);
        var container = Node(NodeKind.Container, "zeta.dll", "Alpha", 100);
        folder.AddChild(Node(NodeKind.LooseWav, "folder child.wav", string.Empty, 1));
        container.AddChild(Node(NodeKind.StringTable, "container child", string.Empty, 1));
        var alpha = Node(NodeKind.LooseWav, "alpha.wav", "shared", 30);
        var equalAlpha = Node(NodeKind.LooseWav, "ALPHA.wav", "SHARED", 30);
        root.AddChild(Node(NodeKind.Folder, "beta", "Shared", 30));
        root.AddChild(alpha);
        root.AddChild(folder);
        root.AddChild(Node(NodeKind.LooseWav, "gamma.wav", "aardvark", 1000));
        root.AddChild(container);
        root.AddChild(equalAlpha);
        root.AddChild(Node(NodeKind.Container, "delta.dll", "zzz", 0));
        var original = root.Children.ToArray();

        var comparer = new ScanNodeComparer(column, descending);
        var ordered = root.Children.OrderBy(node => node, comparer).ToArray();

        Assert.Equal(expected.Split(';'), ordered.Select(node => node.DisplayName));
        Assert.Equal(0, comparer.Compare(alpha, equalAlpha));
        Assert.Equal(original, root.Children);
        Assert.All(root.Children, node => Assert.Same(root, node.Parent));
        Assert.Same(folder, Assert.Single(folder.Children).Parent);
        Assert.Same(container, Assert.Single(container.Children).Parent);
    }

    /// <summary>Null precedence and equal-reference comparisons stay unchanged when metadata direction reverses.</summary>
    /// <param name="descending">The selected metadata direction, which must not reverse null precedence.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void NullAndReferenceSemanticsAreIndependentOfDirection(bool descending)
    {
        var comparer = new ScanNodeComparer(ScanNodeSortColumn.Size, descending);
        var node = Node(NodeKind.LooseWav, "sound.wav", string.Empty, 1);
        Assert.Equal(0, comparer.Compare(null, null));
        Assert.Equal(0, comparer.Compare(node, node));
        Assert.Equal(-1, comparer.Compare(null, node));
        Assert.Equal(1, comparer.Compare(node, null));
    }

    /// <summary>Sorting real scanner siblings leaves recursive exclusions and original converter capture order intact.</summary>
    [Fact]
    public async Task SortingScannedSiblingsDoesNotChangeTopologyOrCheckCapture()
    {
        var source = Path.Combine(Path.GetTempPath(), "OtvSort-" + Guid.NewGuid().ToString("N"));
        var nested = Directory.CreateDirectory(Path.Combine(source, "nested")).FullName;
        try
        {
            HeaderFixtures.WriteWave(source, "root.wav", 22050, 1, 8, 60);
            HeaderFixtures.WriteWave(nested, "alpha.wav", 22050, 1, 8, 20);
            HeaderFixtures.WriteWave(nested, "zeta.wav", 22050, 1, 8, 40);
            await using var workspace = new ExploreWorkspace();
            var token = TestContext.Current.CancellationToken;
            await workspace.OpenAsync(source, cancellationToken: token);
            var snapshot = workspace.Session.Current!;
            var selection = await ScanCheckSelection.CreateAsync(snapshot, token);
            var root = selection.Content.Scan.Root;
            var folder = Assert.Single(root.Children, node => node.Kind == NodeKind.Folder);
            var alpha = Assert.Single(folder.Children, node => node.DisplayName == "alpha.wav");
            var zeta = Assert.Single(folder.Children, node => node.DisplayName == "zeta.wav");
            selection.Checks.SetChecked(snapshot, root, true);
            selection.Checks.SetChecked(snapshot, alpha, false);
            var capture = selection.CaptureSelected(snapshot);
            var originalRootChildren = root.Children.ToArray();
            var originalFolderChildren = folder.Children.ToArray();
            var notifications = 0;
            selection.Checks.Changed += (_, _) => notifications++;

            var comparer = new ScanNodeComparer(ScanNodeSortColumn.Size, descending: true);
            Assert.Same(folder, root.Children.OrderBy(node => node, comparer).First());
            Assert.Equal([zeta, alpha], folder.Children.OrderBy(node => node, comparer));

            Assert.Equal(originalRootChildren, root.Children);
            Assert.Equal(originalFolderChildren, folder.Children);
            Assert.Equal(capture, selection.CaptureSelected(snapshot));
            Assert.Equal(2, capture.Count);
            Assert.False(alpha.IsChecked);
            Assert.True(zeta.IsChecked);
            Assert.Null(folder.IsChecked);
            Assert.Null(root.IsChecked);
            Assert.Equal(0, notifications);
        }
        finally { Directory.Delete(source, true); }
    }

    /// <summary>Creates a metadata-only node whose parent is assigned through the existing scan-tree attachment method.</summary>
    /// <param name="kind">The original node kind, independent of whether it has children.</param>
    /// <param name="name">The original display name used in exact expected order.</param>
    /// <param name="detail">The original detail text used by detail sorting.</param>
    /// <param name="size">The numeric byte count used by size sorting.</param>
    /// <returns>A fresh original node without any source reads or check mutations.</returns>
    private static ScanNode Node(NodeKind kind, string name, string detail, long size) =>
        new(kind, name, "/source/" + name) { Detail = detail, SizeBytes = size };
}
