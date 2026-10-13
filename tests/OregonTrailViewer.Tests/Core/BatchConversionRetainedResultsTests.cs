using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks that observed batch results describe installed output even when the enclosing operation does not return.</summary>
public sealed class BatchConversionRetainedResultsTests : IDisposable
{
    private static readonly string[] StringRows = ["block_id,string_id,value", "1,0,A", "2,16,B"];
    private static readonly string[] TextRows = ["resource_id,label,text", "0x0001,first,First original text", "0x0002,second,Second original text"];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvRetainedConversion-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates isolated synthetic inputs and output directories.</summary>
    public BatchConversionRetainedResultsTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes fixtures after all conversion callbacks and file owners have completed.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Cancellation requested by the first installed group retains its exact receipt and bytes without starting later output.</summary>
    [Fact]
    public async Task CancellationAfterInstalledGroupRetainsItsReceiptAndFile()
    {
        var token = TestContext.Current.CancellationToken;
        var first = WaveNode(HeaderFixtures.WriteWave(_root, "first.wav", 8000, 1, 8, 20));
        var second = WaveNode(HeaderFixtures.WriteWave(_root, "second.wav", 11025, 1, 8, 30));
        var original = await File.ReadAllBytesAsync(first.FilePath, token);
        var output = Path.Combine(_root, "output");
        var receipts = new List<ConversionResult>();
        var notifications = 0;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var request = new BatchConversionRequest([first, second], output, new ConversionOptions(_root), progress: null,
            confirmedResults: group =>
            {
                notifications++;
                var result = Assert.Single(group);
                Assert.Same(first, result.Source);
                Assert.True(result.Success, result.Message);
                Assert.True(File.Exists(result.OutputPath));
                receipts.AddRange(group);
                cancellation.Cancel();
            });

        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            new OregonOperations().ExecuteAsync(request, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(1, notifications);
        var retained = Assert.Single(receipts);
        Assert.Same(first, retained.Source);
        Assert.Equal(retained.OutputPath, Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories)));
        Assert.Equal(original, await File.ReadAllBytesAsync(retained.OutputPath!, token));
    }

    /// <summary>An observer's IO exception escapes unchanged instead of becoming a conversion failure or a second notification.</summary>
    [Fact]
    public async Task ObserverIOExceptionPreservesOriginalFailureAndCommittedReceipt()
    {
        var token = TestContext.Current.CancellationToken;
        var first = WaveNode(HeaderFixtures.WriteWave(_root, "first.wav", 8000, 1, 8, 20));
        var second = WaveNode(HeaderFixtures.WriteWave(_root, "second.wav", 11025, 1, 8, 30));
        var original = await File.ReadAllBytesAsync(first.FilePath, token);
        var observerFailure = new IOException("Synthetic receipt observer failure.");
        var output = Path.Combine(_root, "output");
        var receipts = new List<ConversionResult>();
        var notifications = 0;
        var request = new BatchConversionRequest([first, second], output, new ConversionOptions(_root), progress: null,
            confirmedResults: group =>
            {
                notifications++;
                receipts.AddRange(group);
                throw observerFailure;
            });

        var failure = await Assert.ThrowsAsync<IOException>(() => new OregonOperations().ExecuteAsync(request, token));

        Assert.Same(observerFailure, failure);
        Assert.Equal(1, notifications);
        var retained = Assert.Single(receipts);
        Assert.Same(first, retained.Source);
        Assert.True(retained.Success, retained.Message);
        Assert.Null(retained.Message);
        Assert.Equal(retained.OutputPath, Assert.Single(Directory.GetFiles(output, "*", SearchOption.AllDirectories)));
        Assert.Equal(original, await File.ReadAllBytesAsync(retained.OutputPath!, token));
    }

    /// <summary>Canceling a second kind in the same source group cannot expose the earlier kind's staged CSV as a success.</summary>
    [Fact]
    public async Task CancellationBeforeGroupInstallationDoesNotReportStagedResults()
    {
        var nodes = await CreateTextNodesAsync();
        var output = Path.Combine(_root, "output");
        var receipts = new List<ConversionResult>();
        var reachedSecondKind = false;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        var progress = new ConverterCancellationProgress(value =>
        {
            if (!ReferenceEquals(value.Current, nodes[2])) return;
            reachedSecondKind = true;
            Assert.Equal(2, value.Completed);
            Assert.Equal(4, value.Total);
            Assert.Empty(receipts);
            cancellation.Cancel();
        });
        var request = new BatchConversionRequest(nodes, output, new ConversionOptions(_root), progress, receipts.AddRange);

        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            new OregonOperations().ExecuteAsync(request, cancellation.Token));

        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.True(reachedSecondKind);
        Assert.Empty(receipts);
        Assert.False(Directory.Exists(output));
    }

    /// <summary>One combined CSV confirms every distinct original identity together, after the full final file exists.</summary>
    /// <param name="kind">The converter that consolidates multiple resources into one CSV.</param>
    [Theory]
    [InlineData(NodeKind.StringTable)]
    [InlineData(NodeKind.RcDataText)]
    public async Task CombinedTextConfirmsEveryIdentityOnceAfterInstallation(NodeKind kind)
    {
        var token = TestContext.Current.CancellationToken;
        var nodes = (await CreateTextNodesAsync()).Where(node => node.Kind == kind).ToArray();
        var output = Path.Combine(_root, "output");
        var receipts = new List<ConversionResult>();
        var notifications = 0;
        var expectedRows = kind == NodeKind.StringTable ? StringRows : TextRows;
        var request = new BatchConversionRequest([nodes[1], nodes[0], nodes[1]], output, new ConversionOptions(_root), progress: null,
            confirmedResults: group =>
            {
                notifications++;
                Assert.Collection(group, result => Assert.Same(nodes[1], result.Source), result => Assert.Same(nodes[0], result.Source));
                Assert.All(group, result => Assert.True(result.Success, result.Message));
                var path = Assert.Single(group.Select(result => result.OutputPath).Distinct());
                Assert.NotNull(path);
                Assert.StartsWith(output + Path.DirectorySeparatorChar, path, StringComparison.Ordinal);
                Assert.Equal(expectedRows, File.ReadAllLines(path));
                receipts.AddRange(group);
            });

        var results = await new OregonOperations().ExecuteAsync(request, token);

        Assert.Equal(1, notifications);
        Assert.Equal(results.ToArray(), receipts.ToArray());
        Assert.Equal(2, receipts.Count);
        Assert.Equal(2, receipts.Select(result => result.Source).Distinct().Count());
        var installed = Assert.Single(receipts.Select(result => result.OutputPath).Distinct());
        Assert.Equal(expectedRows, await File.ReadAllLinesAsync(installed!, token));
        Assert.Equal(installed, Assert.Single(Directory.GetFiles(output, "text.dll.csv", SearchOption.AllDirectories)));
    }

    /// <summary>Both original public overloads retain source identity, default paths and exact WAVE bytes without an observer.</summary>
    [Fact]
    public async Task OriginalPublicOverloadsKeepSuccessfulResultsAndOutputBytes()
    {
        var token = TestContext.Current.CancellationToken;
        ScanNode[] nodes = [WaveNode(HeaderFixtures.WriteWave(_root, "first.wav", 8000, 1, 8, 20)),
            WaveNode(HeaderFixtures.WriteWave(_root, "second.wav", 11025, 1, 8, 30))];
        var defaultOutput = Path.Combine(_root, "defaults");
        var explicitOutput = Path.Combine(_root, "explicit");

        var defaults = await new BatchConverter(defaultOutput).RunAsync(nodes, cancellationToken: token);
        var explicitOptions = await new BatchConverter(explicitOutput).RunAsync(nodes, new ConversionOptions(_root), cancellationToken: token);

        Assert.Equal(nodes.Length, defaults.Count);
        Assert.Equal(nodes.Length, explicitOptions.Count);
        for (var index = 0; index < nodes.Length; index++)
        {
            var defaultResult = defaults[index];
            var explicitResult = explicitOptions[index];
            Assert.Same(nodes[index], defaultResult.Source);
            Assert.Same(nodes[index], explicitResult.Source);
            Assert.True(defaultResult.Success, defaultResult.Message);
            Assert.True(explicitResult.Success, explicitResult.Message);
            Assert.Equal(Path.GetRelativePath(defaultOutput, defaultResult.OutputPath!),
                Path.GetRelativePath(explicitOutput, explicitResult.OutputPath!));
            var original = await File.ReadAllBytesAsync(nodes[index].FilePath, token);
            Assert.Equal(original, await File.ReadAllBytesAsync(defaultResult.OutputPath!, token));
            Assert.Equal(original, await File.ReadAllBytesAsync(explicitResult.OutputPath!, token));
        }
        Assert.Equal(2, Directory.GetFiles(defaultOutput, "*", SearchOption.AllDirectories).Length);
        Assert.Equal(2, Directory.GetFiles(explicitOutput, "*", SearchOption.AllDirectories).Length);
    }

    /// <summary>Creates one original node for a synthetic WAVE source.</summary>
    /// <param name="path">The exact source file.</param>
    /// <returns>The borrowed conversion node.</returns>
    private static ScanNode WaveNode(string path) => new(NodeKind.LooseWav, Path.GetFileName(path), path);

    /// <summary>Builds two string blocks and two RCDATA resources in one source and language using independent literal payloads.</summary>
    /// <returns>String nodes followed by RCDATA nodes, with stable first and second resource identities.</returns>
    private async Task<ScanNode[]> CreateTextNodesAsync()
    {
        var path = Path.Combine(_root, "text.dll");
        var strings = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(1), 0x409);
        var text = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromId(1), 0x409);
        var firstString = new byte[34];
        firstString[0] = 1;
        firstString[2] = (byte)'A';
        var secondString = (byte[])firstString.Clone();
        secondString[2] = (byte)'B';
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (strings, firstString), (strings with { Name = ResourceId.FromId(2) }, secondString),
            (text, Encoding.ASCII.GetBytes("First original text\0")),
            (text with { Name = ResourceId.FromId(2) }, Encoding.ASCII.GetBytes("Second original text\0"))
        ]), TestContext.Current.CancellationToken);
        return [Node(NodeKind.StringTable, 1, "first"), Node(NodeKind.StringTable, 2, "second"),
            Node(NodeKind.RcDataText, 1, "first"), Node(NodeKind.RcDataText, 2, "second")];

        /// <summary>References one resource in the prepared module without reopening its payload.</summary>
        /// <param name="kind">The original string or text converter kind.</param>
        /// <param name="id">The numeric resource name.</param>
        /// <param name="label">The unchanged source label used by CSV conversion.</param>
        /// <returns>The exact language-qualified input for the existing converter.</returns>
        ScanNode Node(NodeKind kind, int id, string label) => new(kind, label, path)
        {
            ResourceTypeId = kind == NodeKind.StringTable ? PeResources.RtString : PeResources.RtRcData,
            ResourceNameId = id, ResourceLanguageId = 0x409,
            StringTableLayout = kind == NodeKind.StringTable ? StringTableLayout.Utf16Block16 : null
        };
    }
}
