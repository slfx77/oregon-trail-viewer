// SPDX-License-Identifier: 0BSD
using System.Buffers.Binary;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises actual MIDI PCM publication, compatibility results and independent cleanup failures.</summary>
public sealed class MidiPublicationTests : IDisposable
{
    private static readonly byte[] PreviousBytes = [91, 92, 93];
    private static readonly int[] ExpectedBlocks = [4096, 904];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvMidiPublication-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates the private output fixture without opening MIDI or bank data.</summary>
    public MidiPublicationTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture after all held streams and retained resources close.</summary>
    public void Dispose() => Directory.Delete(_root, recursive: true);

    /// <summary>The existing public SF2 route overwrites a prior file with identical complete PCM and retains its original output path.</summary>
    /// <returns>Completion after the actual converted files and temporary cleanup are inspected.</returns>
    [Fact]
    public async Task PublicConversionPreservesCompleteOverwriteBytesAndPath()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiPlaybackFixture();
        var node = new ScanNode(NodeKind.LooseMid, "prepared.mid", fixture.MidiPath);
        var options = new MidiRenderOptions(SoundFontPath: fixture.BankPath);
        var first = MidiToWavConverter.Convert(node, _root, options, token);
        Assert.True(first.Success, first.Message);
        var output = Assert.IsType<string>(first.OutputPath);
        var expected = await File.ReadAllBytesAsync(output, token);
        await File.WriteAllBytesAsync(output, PreviousBytes, token);

        var second = MidiToWavConverter.Convert(node, _root, options, token);

        Assert.True(second.Success, second.Message);
        Assert.Same(node, second.Source);
        Assert.Equal(output, second.OutputPath);
        Assert.Equal(Path.Combine(_root, "audio", "prepared.wav"), output);
        Assert.Equal(expected, await File.ReadAllBytesAsync(output, token));
        Assert.Empty(Directory.GetFiles(_root, "*.tmp", SearchOption.AllDirectories));
    }

    /// <summary>Publication still writes literal stereo PCM endpoints with a short final block and the exact RIFF extent.</summary>
    /// <returns>Completion after header, every sample and fixed-block requests are checked independently.</returns>
    [Fact]
    public async Task PreparedRendererPublishesLiteralPcmAndShortFinalBlock()
    {
        var token = TestContext.Current.CancellationToken;
        var node = CreateNode();
        var output = OutputPath();
        var renderer = new MidiPublicationTestRenderer();

        var result = MidiToWavConverter.PublishWave(node, output, renderer, 5000, cancellationToken: token);

        Assert.True(result.Success, result.Message);
        Assert.Same(node, result.Source);
        Assert.Equal(output, result.OutputPath);
        Assert.Equal(ExpectedBlocks, renderer.Blocks);
        var bytes = await File.ReadAllBytesAsync(output, token);
        Assert.Equal(44 + 5000 * 4, bytes.Length);
        Assert.Equal(5000u * 4, BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(40)));
        for (var offset = 44; offset < bytes.Length; offset += 4)
        {
            Assert.Equal((short)32767, BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(offset)));
            Assert.Equal((short)-32767, BinaryPrimitives.ReadInt16LittleEndian(bytes.AsSpan(offset + 2)));
        }
        Assert.Equal(output, Assert.Single(Directory.GetFiles(Path.GetDirectoryName(output)!)));
    }

    /// <summary>Cancellation during the first actual PCM block keeps its token, prior output and unrelated temporary file.</summary>
    /// <returns>Completion after cancellation callbacks drain and neither incomplete nor later-block PCM is installed.</returns>
    [Fact]
    public async Task RenderCancellationKeepsPriorOutputAndOriginalToken()
    {
        var token = TestContext.Current.CancellationToken;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var output = OutputPath();
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        await File.WriteAllBytesAsync(output, PreviousBytes, token);
        var unrelated = Path.Combine(Path.GetDirectoryName(output)!, "unrelated.tmp");
        await File.WriteAllBytesAsync(unrelated, PreviousBytes, token);
        Task? canceled = null;
        var renderer = new MidiPublicationTestRenderer(_ => canceled ??= cancellation.CancelAsync());

        var failure = Assert.Throws<OperationCanceledException>(() =>
            MidiToWavConverter.PublishWave(CreateNode(), output, renderer, 10003,
                cancellationToken: cancellation.Token));

        Assert.NotNull(canceled);
        await canceled;
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Single(renderer.Blocks);
        Assert.Equal(PreviousBytes, await File.ReadAllBytesAsync(output, token));
        Assert.Equal(unrelated, Assert.Single(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp")));
    }

    /// <summary>Late own-token cancellation at Shared's final validation retains the converter's exact synchronous exception type.</summary>
    /// <returns>Completion after the caller token, old output and complete temporary cleanup are observed.</returns>
    [Fact]
    public async Task LateValidationCancellationKeepsExactSynchronousException()
    {
        var token = TestContext.Current.CancellationToken;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var output = OutputPath();
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        await File.WriteAllBytesAsync(output, PreviousBytes, token);
        Task? canceled = null;
        var renderer = new MidiPublicationTestRenderer();

        var failure = Assert.Throws<OperationCanceledException>(() => MidiToWavConverter.PublishWave(CreateNode(),
            output, renderer, 5000, validateBeforePublish: () =>
            {
                canceled = cancellation.CancelAsync();
                throw new TaskCanceledException("Original late cancellation.", null, cancellation.Token);
            }, cancellationToken: cancellation.Token));

        Assert.NotNull(canceled);
        await canceled;
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.Equal(ExpectedBlocks, renderer.Blocks);
        Assert.Equal(PreviousBytes, await File.ReadAllBytesAsync(output, token));
        Assert.Empty(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
    }

    /// <summary>Both ordinary exceptions and original producer aggregates retain the converter's existing per-item failure policy.</summary>
    /// <param name="aggregate">Whether the original renderer error already contains independent causes.</param>
    /// <returns>Completion after exact message, prior output and complete staging cleanup are observed.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task OrdinaryProducerFailureRetainsItemPolicy(bool aggregate)
    {
        var token = TestContext.Current.CancellationToken;
        var output = OutputPath();
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        await File.WriteAllBytesAsync(output, PreviousBytes, token);
        Exception original = aggregate
            ? new AggregateException("Original renderer failures.", new InvalidDataException("First cause."), new IOException("Second cause."))
            : new InvalidDataException("Original rendering failed.");
        var renderer = new MidiPublicationTestRenderer(_ => throw original);
        var node = CreateNode();

        var result = MidiToWavConverter.PublishWave(node, output, renderer, 10003, cancellationToken: token);

        Assert.False(result.Success);
        Assert.Same(node, result.Source);
        Assert.Equal(original.Message, result.Message);
        Assert.Null(result.OutputPath);
        Assert.Single(renderer.Blocks);
        Assert.Equal(PreviousBytes, await File.ReadAllBytesAsync(output, token));
        Assert.Empty(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
    }

    /// <summary>A marked original renderer failure escapes unchanged without disposing its independently retained owner.</summary>
    /// <param name="outputRetirement">Whether Shared's output marker owns the pending cleanup.</param>
    /// <returns>Completion after the exact retained owner is explicitly released by this caller.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task MarkedFailurePreservesOriginalOwnerAndDoesNotPublish(bool outputRetirement)
    {
        using var pending = new ResourceCaptureTestStream(0);
        var owner = new OregonSynchronousInput(pending);
        var original = new IOException("Original input retirement remains pending.");
        var marker = outputRetirement ? StagedStreamExport.OutputRetirementDataKey : ResourceContainer.InputRetirementDataKey;
        original.Data[marker] = owner;
        var output = OutputPath();
        var renderer = new MidiPublicationTestRenderer(_ => throw original);

        var failure = Assert.Throws<IOException>(() => MidiToWavConverter.PublishWave(CreateNode(), output,
            renderer, 10003, cancellationToken: TestContext.Current.CancellationToken));

        Assert.Same(original, failure);
        Assert.Same(owner, failure.Data[marker]);
        Assert.True(ResourceContainer.HasPendingRetirement(failure));
        Assert.True(pending.CanRead);
        Assert.False(File.Exists(output));
        Assert.Empty(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
        await owner.DisposeAsync();
        Assert.False(pending.CanRead);
    }

    /// <summary>A Windows temporary deletion denial cannot erase an original failure or normalize a canceled publication into an item result.</summary>
    /// <param name="cancel">Whether final validation raises the original caller-token cancellation instead of an ordinary failure.</param>
    /// <returns>Completion after both exact causes, the old output and the unlocked temporary are observed.</returns>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task FailedTemporaryDeletionRetainsBothCauses(bool cancel)
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "Windows delete-sharing semantics are required to retain the actual temporary.");
        var token = TestContext.Current.CancellationToken;
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        var output = OutputPath();
        Directory.CreateDirectory(Path.GetDirectoryName(output)!);
        await File.WriteAllBytesAsync(output, PreviousBytes, token);
        Exception original = cancel ? new OperationCanceledException(cancellation.Token)
            : new InvalidOperationException("Original final publication validation failed.");
        FileStream? held = null;
        IAsyncDisposable? retirement = null;
        Task? canceled = null;
        try
        {
            var failure = Assert.Throws<AggregateException>(() => MidiToWavConverter.PublishWave(CreateNode(),
                output, new MidiPublicationTestRenderer(), 5000, validateBeforePublish: () =>
                {
                    var temporary = Assert.Single(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
                    held = File.Open(temporary, FileMode.Open, FileAccess.Read, FileShare.Read);
                    if (cancel) canceled = cancellation.CancelAsync();
                    throw original;
                }, cancellationToken: cancellation.Token));

            retirement = Assert.IsAssignableFrom<IAsyncDisposable>(StagedStreamExport.GetOutputRetirement(failure));
            Assert.True(ResourceContainer.HasPendingRetirement(failure));
            Assert.Collection(failure.InnerExceptions,
                primary => Assert.Same(original, primary),
                cleanup => Assert.IsType<IOException>(cleanup));
            if (canceled is not null) await canceled;
            Assert.Equal(PreviousBytes, await File.ReadAllBytesAsync(output, token));
            Assert.Single(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
        }
        finally
        {
            if (held is not null) await held.DisposeAsync();
            if (retirement is not null) await retirement.DisposeAsync();
            if (canceled is not null) await canceled;
        }
        Assert.Empty(Directory.GetFiles(Path.GetDirectoryName(output)!, "*.tmp"));
        Assert.Equal(PreviousBytes, await File.ReadAllBytesAsync(output, token));
    }

    /// <summary>Retains the same original node identity without acquiring a file or bank owner.</summary>
    /// <returns>The literal loose-MIDI entry used by prepared-renderer checks.</returns>
    private ScanNode CreateNode() => new(NodeKind.LooseMid, "tone.mid", Path.Combine(_root, "tone.mid"));

    /// <summary>Uses the converter's original audio/name layout inside this test's private root.</summary>
    /// <returns>The planned output path before Shared creates its parent.</returns>
    private string OutputPath() => Path.Combine(_root, "audio", "tone.wav");
}
