using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class ScanNodeTriStateTests
{
    [Fact]
    public void SetCheckedRecursive_AppliesStateToWholeSubtree()
    {
        var tree = BuildThreeLeafTree(out var a, out var b, out var c, out var container);

        container.SetCheckedRecursive(true);

        Assert.True(a.IsChecked);
        Assert.True(b.IsChecked);
        Assert.True(c.IsChecked);
        Assert.True(container.IsChecked);
        Assert.NotNull(tree);
    }

    [Fact]
    public void RecomputeAncestorCheckStates_NullWhenMixed()
    {
        BuildThreeLeafTree(out var a, out var b, out _, out var container);

        a.IsChecked = true;
        b.IsChecked = false;
        a.RecomputeAncestorCheckStates();

        Assert.Null(container.IsChecked);
    }

    [Fact]
    public void RecomputeAncestorCheckStates_TrueWhenAllTrue()
    {
        BuildThreeLeafTree(out var a, out var b, out var c, out var container);

        a.IsChecked = true;
        b.IsChecked = true;
        c.IsChecked = true;
        c.RecomputeAncestorCheckStates();

        Assert.True(container.IsChecked);
    }

    [Fact]
    public void RecomputeAncestorCheckStates_FalseWhenAllFalse()
    {
        BuildThreeLeafTree(out var a, out var b, out var c, out var container);

        a.IsChecked = false;
        b.IsChecked = false;
        c.IsChecked = false;
        a.RecomputeAncestorCheckStates();

        Assert.False(container.IsChecked);
    }

    [Fact]
    public void RecomputeAncestorCheckStates_PropagatesTwoLevels()
    {
        var root = new ScanNode(NodeKind.Folder, "root", "/root");
        var folder = new ScanNode(NodeKind.Folder, "sub", "/root/sub");
        var container = new ScanNode(NodeKind.PeContainer, "exe", "/root/sub/exe");
        var leaf = new ScanNode(NodeKind.PeBitmapDescriptor, "bmp", "/root/sub/exe")
        {
            ResourceTypeId = 0x7d2,
            ResourceNameId = 0x1000,
        };
        root.AddChild(folder);
        folder.AddChild(container);
        container.AddChild(leaf);

        leaf.IsChecked = true;
        leaf.RecomputeAncestorCheckStates();

        Assert.True(container.IsChecked);
        Assert.True(folder.IsChecked);
        Assert.True(root.IsChecked);
    }

    private static ScanNode BuildThreeLeafTree(
        out ScanNode a, out ScanNode b, out ScanNode c, out ScanNode container)
    {
        var root = new ScanNode(NodeKind.Folder, "root", "/root");
        container = new ScanNode(NodeKind.PeContainer, "exe", "/root/exe");
        a = new ScanNode(NodeKind.PeBitmapDescriptor, "a", "/root/exe");
        b = new ScanNode(NodeKind.PeBitmapDescriptor, "b", "/root/exe");
        c = new ScanNode(NodeKind.PeBitmapDescriptor, "c", "/root/exe");
        root.AddChild(container);
        container.AddChild(a);
        container.AddChild(b);
        container.AddChild(c);
        return root;
    }
}
