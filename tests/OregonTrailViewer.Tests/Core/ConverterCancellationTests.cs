using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks caller cancellation at grouped text, real PNG output and batch publication boundaries.</summary>
public sealed class ConverterCancellationTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvConverterCancellation-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates a private tree containing only synthetic inputs and output.</summary>
    public ConverterCancellationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes this test's sources and published output after all work has completed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>A canceled grouped request throws the original token without publishing a CSV or failure rows.</summary>
    /// <param name="kind">The grouped text converter exercised with two original resources.</param>
    [Theory]
    [InlineData(NodeKind.StringTable)]
    [InlineData(NodeKind.RcDataText)]
    public async Task CanceledTextGroupDoesNotPublishOutputOrReturnFailures(NodeKind kind)
    {
        var nodes = await CreateTextNodesAsync(kind, "text.dll");
        var output = Path.Combine(_root, "output");
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();

        var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
        {
            _ = kind == NodeKind.StringTable
                ? StringTableConverter.ConvertContainer(nodes, output, cancellation.Token)
                : RcDataTextConverter.ConvertContainer(nodes, output, cancellation.Token);
        });

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.False(Directory.Exists(output));
        if (kind == NodeKind.RcDataText)
        {
            var previewFailure = Assert.ThrowsAny<OperationCanceledException>(() =>
                RcDataTextConverter.LoadText(nodes[0], cancellation.Token));
            Assert.Equal(cancellation.Token, previewFailure.CancellationToken);
        }
    }

    /// <summary>Cancellation after PNG bytes begin is preserved both when encoding returns and when the destination throws.</summary>
    /// <param name="throwFromDestination">Whether the first accepted output write also throws the original cancellation.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task RenderingPreservesCancellationAfterOutputBegins(bool throwFromDestination)
    {
        var token = TestContext.Current.CancellationToken;
        var bmp = await File.ReadAllBytesAsync(HeaderFixtures.WriteBitmap(_root, "image.bmp", 3, 2, 24), token);
        var path = Path.Combine(_root, "images.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtBitmap), ResourceId.FromId(7), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(entry, bmp[14..])]), token);
        var node = new ScanNode(NodeKind.StandardBitmap, "image", path)
        {
            ResourceTypeId = PeResources.RtBitmap,
            ResourceNameId = 7,
            ResourceLanguageId = 0x409
        };
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var original = new OperationCanceledException(cancellation.Token);
        await using var destination = new ConverterCancellationTestStream(() =>
        {
            cancellation.Cancel();
            if (throwFromDestination) throw original;
        });

        var failure = Assert.ThrowsAny<OperationCanceledException>(() =>
            StandardBitmapConverter.RenderToPngStream(node, destination, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        if (throwFromDestination) Assert.Same(original, failure);
        Assert.NotEmpty(destination.ToArray());
        Assert.True(destination.CanWrite);
    }

    /// <summary>Canceling a later source propagates cancellation and leaves an earlier installed source unchanged.</summary>
    [Fact]
    public async Task BatchCancellationPreservesAlreadyInstalledOutput()
    {
        var token = TestContext.Current.CancellationToken;
        var path = HeaderFixtures.WriteWave(_root, "first.wav", 8000, 1, 8, 20);
        var original = await File.ReadAllBytesAsync(path, token);
        var first = new ScanNode(NodeKind.LooseWav, "first", path);
        var text = await CreateTextNodesAsync(NodeKind.RcDataText, "second.dll");
        var output = Path.Combine(_root, "output");
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        string? installed = null;
        var progress = new ConverterCancellationProgress(value =>
        {
            if (!ReferenceEquals(value.Current, text[0])) return;
            Assert.Equal(1, value.Completed);
            installed = Assert.Single(Directory.GetFiles(output, "*.wav", SearchOption.AllDirectories));
            cancellation.Cancel();
        });

        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            new BatchConverter(output).RunAsync([first, .. text], new ConversionOptions(_root), progress, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.NotNull(installed);
        Assert.Equal(original, await File.ReadAllBytesAsync(installed, token));
        Assert.Equal(installed, Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories)));
    }

    /// <summary>Builds two valid text resources without depending on a game's corpus or converter output.</summary>
    /// <param name="kind">The original text representation to encode.</param>
    /// <param name="name">The private source module's filename.</param>
    /// <returns>Two original nodes with a shared source and language.</returns>
    private async Task<ScanNode[]> CreateTextNodesAsync(NodeKind kind, string name)
    {
        var path = Path.Combine(_root, name);
        var type = kind == NodeKind.StringTable ? PeResources.RtString : PeResources.RtRcData;
        var first = new ResourceEntry(ResourceId.FromId(type), ResourceId.FromId(1), 0x409);
        byte[] firstBytes;
        byte[] secondBytes;
        if (kind == NodeKind.StringTable)
        {
            firstBytes = new byte[34];
            firstBytes[0] = 1;
            firstBytes[2] = (byte)'A';
            secondBytes = (byte[])firstBytes.Clone();
            secondBytes[2] = (byte)'B';
        }
        else
        {
            firstBytes = Encoding.ASCII.GetBytes("First original text\0");
            secondBytes = Encoding.ASCII.GetBytes("Second original text\0");
        }
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (first, firstBytes), (first with { Name = ResourceId.FromId(2) }, secondBytes)
        ]), TestContext.Current.CancellationToken);
        return [Node(1), Node(2)];

        ScanNode Node(int id) => new(kind, "text", path)
        {
            ResourceTypeId = type,
            ResourceNameId = id,
            ResourceLanguageId = 0x409,
            StringTableLayout = kind == NodeKind.StringTable ? StringTableLayout.Utf16Block16 : null
        };
    }
}
