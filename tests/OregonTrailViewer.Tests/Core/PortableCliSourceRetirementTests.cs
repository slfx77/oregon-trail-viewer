using OregonTrailViewer.CLI;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks whole-command source ownership after result-publication and prerequisite-cleanup failures.</summary>
public sealed class PortableCliSourceRetirementTests : IDisposable
{
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCliSourceRetirement-" + Guid.NewGuid().ToString("N"));
    private readonly string _input;

    /// <summary>Creates a private loose input without a machine sound bank or original game files.</summary>
    public PortableCliSourceRetirementTests()
    {
        Directory.CreateDirectory(_root);
        _input = Path.Combine(_root, "original.bin");
        File.WriteAllBytes(_input, [1, 2, 3, 4]);
    }

    /// <summary>Removes only this test's private input directory after all source owners retire.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Cancellation still takes precedence over source existence checks for an otherwise valid command.</summary>
    /// <returns>Completion after the public command reports cancellation without opening the missing source.</returns>
    [Fact]
    public async Task PreCanceledMissingInputKeepsCancellationExitCode()
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        await cancellation.CancelAsync();
        using var output = new StringWriter();
        using var error = new StringWriter();

        Assert.Equal(130, await ViewerCli.RunAsync(["scan", Path.Combine(_root, "missing.dll")],
            output, error, cancellation.Token));

        Assert.Contains("Canceled.", error.ToString(), StringComparison.Ordinal);
        Assert.Equal(string.Empty, output.ToString());
    }

    /// <summary>An invalid selection retains its argument-error policy after the admitted source closes.</summary>
    /// <returns>Completion after the exact transferred source retires and the original identifier error is reported.</returns>
    [Fact]
    public async Task UnknownIdentityRetiresAdmittedSource()
    {
        var token = TestContext.Current.CancellationToken;
        await using var source = new OregonAssetSource(_input);
        await source.LoadAsync(token);
        using var output = new StringWriter();
        using var error = new StringWriter();

        Assert.Equal(2, await ViewerCli.RunAsync(["inspect", _input, "--id", "missing"],
            output, error, (_, _) => source, token));

        Assert.Contains("Unknown asset ID: missing", error.ToString(), StringComparison.Ordinal);
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
        using var original = new FileStream(_input, FileMode.Open, FileAccess.ReadWrite, FileShare.None);
        Assert.Equal(4, original.Length);
    }

    /// <summary>Ordinary publication errors retain their existing exit policy and close the command's source.</summary>
    /// <param name="canceled">Whether the original failure is cancellation rather than an output I/O error.</param>
    /// <returns>Completion after original error reporting and exclusive input access are verified.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task PublicationFailureClosesSourceAndKeepsExitCode(bool canceled)
    {
        var token = TestContext.Current.CancellationToken;
        await using var source = new OregonAssetSource(_input);
        await source.LoadAsync(token);
        Exception primary = canceled ? new OperationCanceledException("Original output canceled.", token)
            : new IOException("Original output failed.");
        using var output = new CliSourceFailureWriter(primary);
        using var error = new StringWriter();

        var code = await ViewerCli.RunAsync(["scan", _input, "--json"], output, error, (_, _) => source, token);

        Assert.Equal(canceled ? 130 : 1, code);
        Assert.Contains(canceled ? "Canceled." : primary.Message, error.ToString(), StringComparison.Ordinal);
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
        using var original = new FileStream(_input, FileMode.Open, FileAccess.ReadWrite, FileShare.None);
        Assert.Equal(4, original.Length);
    }

    /// <summary>Failed prerequisites keep the source alive and both original failures visible until explicit ordered retry.</summary>
    /// <param name="canceled">Whether the primary error was cancellation, which cannot erase independent cleanup failure.</param>
    /// <param name="outputRetirement">Whether Shared output cleanup, rather than original input cleanup, remains pending.</param>
    /// <returns>Completion after the same composed owner retires its prerequisite before the source.</returns>
    [Theory]
    [InlineData(false, false)]
    [InlineData(true, false)]
    [InlineData(false, true)]
    [InlineData(true, true)]
    public async Task PendingInputRetiresBeforeSourceAndKeepsOriginalMarkers(bool canceled, bool outputRetirement)
    {
        var token = TestContext.Current.CancellationToken;
        var source = new OregonAssetSource(_input);
        await source.LoadAsync(token);
        var prerequisite = new CliSourceRetirementProbe(source, token);
        var preparationCleanup = new IOException("Earlier input cleanup failure.");
        Exception primary = canceled ? new OperationCanceledException("Original output canceled.", token)
            : new IOException("Original output failed.");
        var retirementMarker = outputRetirement ? StagedStreamExport.OutputRetirementDataKey : ResourceContainer.InputRetirementDataKey;
        var cleanupMarker = outputRetirement ? StagedStreamExport.OutputCleanupFailureDataKey : ResourceContainer.InputCleanupFailureDataKey;
        primary.Data[retirementMarker] = prerequisite;
        primary.Data[cleanupMarker] = preparationCleanup;
        IAsyncDisposable? retirement = null;
        using var output = new CliSourceFailureWriter(primary);
        using var error = new StringWriter();
        try
        {
            var failure = await Assert.ThrowsAsync<AggregateException>(() =>
                ViewerCli.RunAsync(["scan", _input, "--json"], output, error, (_, _) => source, token));
            Assert.Same(primary, failure.InnerExceptions[0]);
            Assert.Contains(failure.InnerExceptions, item => item is IOException && !ReferenceEquals(item, primary));
            Assert.Same(prerequisite, primary.Data[retirementMarker]);
            Assert.Same(preparationCleanup, primary.Data[cleanupMarker]);
            retirement = Assert.IsAssignableFrom<IAsyncDisposable>(failure.Data[AssetExtractionOperation.InputRetirementDataKey]);
            Assert.Same(retirement, failure.Data[ResourceContainer.InputRetirementDataKey]);
            Assert.True(prerequisite.SourceStayedOpen);
            Assert.True(prerequisite.Attempts >= 2);
            Assert.True(source.LoadAsync(token).IsCompletedSuccessfully);

            prerequisite.BlockCleanup = false;
            await retirement.DisposeAsync();

            Assert.True(prerequisite.SourceStayedOpen);
            Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
            using var original = new FileStream(_input, FileMode.Open, FileAccess.ReadWrite, FileShare.None);
            Assert.Equal(4, original.Length);
        }
        finally
        {
            prerequisite.BlockCleanup = false;
            if (retirement is not null) await retirement.DisposeAsync();
            await source.DisposeAsync();
        }
    }
}
