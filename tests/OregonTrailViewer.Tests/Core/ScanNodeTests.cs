using OregonTrailViewer.Core;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

public sealed class ScanNodeTests
{
    [Fact]
    public void AddChild_SetsParent()
    {
        var parent = new ScanNode(NodeKind.Folder, "root", "/root");
        var child = new ScanNode(NodeKind.LooseBmp, "a.bmp", "/root/a.bmp");

        parent.AddChild(child);

        Assert.Same(parent, child.Parent);
        Assert.Single(parent.Children);
    }

    /// <summary>A missing child is rejected before the existing tree or its change notifications are touched.</summary>
    [Fact]
    public void AddChild_NullRejectsBeforeTreeMutation()
    {
        var parent = new ScanNode(NodeKind.Folder, "root", "/root");
        var child = new ScanNode(NodeKind.LooseBmp, "a.bmp", "/root/a.bmp");
        parent.AddChild(child);
        var changes = 0;
        parent.Children.CollectionChanged += (_, _) => changes++;

        Assert.Throws<ArgumentNullException>("child", () => parent.AddChild(null!));

        Assert.Same(child, Assert.Single(parent.Children));
        Assert.Same(parent, child.Parent);
        Assert.Equal(0, changes);
    }

    [Fact]
    public void Descendants_VisitsAllDepthFirst()
    {
        var root = new ScanNode(NodeKind.Folder, "root", "/root");
        var a = new ScanNode(NodeKind.Folder, "a", "/root/a");
        var b = new ScanNode(NodeKind.LooseBmp, "b.bmp", "/root/a/b.bmp");
        var c = new ScanNode(NodeKind.LooseMid, "c.mid", "/root/c.mid");
        root.AddChild(a);
        a.AddChild(b);
        root.AddChild(c);

        var descendants = root.Descendants().Select(n => n.DisplayName).ToList();

        Assert.Equal(["a", "b.bmp", "c.mid"], descendants);
    }

    [Fact]
    public void IsChecked_RaisesPropertyChanged()
    {
        var node = new ScanNode(NodeKind.LooseBmp, "a.bmp", "/root/a.bmp");
        var changes = 0;
        node.PropertyChanged += (_, _) => changes++;

        node.IsChecked = true;
        node.IsChecked = true;
        node.IsChecked = false;

        Assert.Equal(2, changes);
    }

    [Theory]
    [InlineData(NodeKind.BitmapDescriptor, true)]
    [InlineData(NodeKind.StringTable, true)]
    [InlineData(NodeKind.LooseBmp, true)]
    [InlineData(NodeKind.LooseMid, true)]
    [InlineData(NodeKind.LooseWav, true)]
    [InlineData(NodeKind.Folder, false)]
    [InlineData(NodeKind.Container, false)]
    [InlineData(NodeKind.Unsupported, false)]
    public void IsConvertible_ReflectsKind(NodeKind kind, bool expected)
    {
        var node = new ScanNode(kind, "x", "/x");

        Assert.Equal(expected, node.IsConvertible);
    }
}