using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Operations;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks batch bank admission through exact audio outputs, independent item failures and cancellation.</summary>
public sealed class MidiBatchBankTests
{
    /// <summary>Every MIDI uses the bank admitted before the first item even when its original file changes or disappears.</summary>
    /// <param name="useDls">Whether to use a portable DLS bank instead of the existing SF2 fixture.</param>
    /// <param name="deleteBank">Whether admission is followed by deletion rather than a valid silent replacement.</param>
    [Theory]
    [InlineData(false, false)]
    [InlineData(false, true)]
    [InlineData(true, false)]
    [InlineData(true, true)]
    public async Task CapturedBankSurvivesReplacementOrDeletion(bool useDls, bool deleteBank)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls);
        var original = MidiToWavConverter.Convert(fixture.First, Path.Combine(fixture.Root, "reference"),
            fixture.Options, token);
        Assert.True(original.Success, original.Message);
        var expected = await File.ReadAllBytesAsync(original.OutputPath!, token);
        Assert.Equal(44 + 22050 * 4, expected.Length);
        Assert.Contains(expected.Skip(44), sample => sample != 0);
        var changed = false;
        var progress = new CallbackProgress(value =>
        {
            if (value.Current is null || changed) return;
            changed = true;
            if (deleteBank) File.Delete(fixture.BankPath);
            else fixture.WriteBank(0);
        });
        var request = new BatchConversionRequest([fixture.First, fixture.Second],
            Path.Combine(fixture.Root, "captured"), new ConversionOptions(fixture.Root, Midi: fixture.Options), progress);

        var results = await new OregonOperations().ExecuteAsync(request, token);

        Assert.True(changed);
        Assert.Collection(results, result => Assert.Same(fixture.First, result.Source),
            result => Assert.Same(fixture.Second, result.Source));
        foreach (var result in results)
        {
            Assert.True(result.Success, result.Message);
            Assert.Equal(expected, await File.ReadAllBytesAsync(result.OutputPath!, token));
        }
        Assert.Empty(Directory.EnumerateFiles(request.OutputRoot, "*.tmp", SearchOption.AllDirectories));

        if (deleteBank) return;
        var next = Assert.Single(await new BatchConverter(Path.Combine(fixture.Root, "next"))
            .RunAsync([fixture.First], request.Options, cancellationToken: token));
        Assert.True(next.Success, next.Message);
        var replacement = await File.ReadAllBytesAsync(next.OutputPath!, token);
        Assert.Equal(expected.Length, replacement.Length);
        Assert.False(expected.AsSpan().SequenceEqual(replacement));
        Assert.DoesNotContain(replacement.Skip(44), sample => sample != 0);
    }

    /// <summary>An unavailable SF2 or malformed DLS fails each MIDI while preserving an intervening original WAVE.</summary>
    /// <param name="malformedDls">Whether to corrupt the DLS fixture rather than remove the SF2 fixture.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task BankFailureRemainsPerMidiAndPreservesNonMidiSuccess(bool malformedDls)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(malformedDls);
        var wave = fixture.CreateWave();
        if (malformedDls) await File.WriteAllBytesAsync(fixture.BankPath, "RIFF"u8.ToArray(), token);
        else File.Delete(fixture.BankPath);
        var output = Path.Combine(fixture.Root, "mixed");
        var request = new BatchConversionRequest([fixture.First, wave, fixture.Second], output,
            new ConversionOptions(fixture.Root, Midi: fixture.Options));

        var results = await new OregonOperations().ExecuteAsync(request, token);

        Assert.Equal(3, results.Count);
        var failures = results.Where(result => !result.Success).ToArray();
        Assert.Collection(failures, result => Assert.Same(fixture.First, result.Source),
            result => Assert.Same(fixture.Second, result.Source));
        Assert.All(failures, result =>
        {
            Assert.Null(result.OutputPath);
            Assert.NotEmpty(result.Message!);
        });
        var successful = Assert.Single(results, result => result.Success);
        Assert.Same(wave, successful.Source);
        Assert.Equal(await File.ReadAllBytesAsync(wave.FilePath, token),
            await File.ReadAllBytesAsync(successful.OutputPath!, token));
        Assert.Single(Directory.EnumerateFiles(output, "*.wav", SearchOption.AllDirectories));
        Assert.Empty(Directory.EnumerateFiles(output, "*.tmp", SearchOption.AllDirectories));
    }

    /// <summary>A WAVE-only batch remains usable with either an unavailable SF2 or an unreadable DLS selection.</summary>
    [Fact]
    public async Task NonMidiBatchDoesNotRequireAReadableBank()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: false);
        var wave = fixture.CreateWave();
        File.Delete(fixture.BankPath);
        var missingDls = Path.Combine(fixture.Root, "unavailable.dls");
        MidiRenderOptions[] banks = [fixture.Options, new(DlsPath: missingDls)];
        for (var index = 0; index < banks.Length; index++)
        {
            var converter = new BatchConverter(Path.Combine(fixture.Root, index == 0 ? "sf2-wave" : "dls-wave"));
            var result = Assert.Single(await converter.RunAsync([wave],
                new ConversionOptions(fixture.Root, Midi: banks[index]), cancellationToken: token));
            Assert.True(result.Success, result.Message);
            Assert.Same(wave, result.Source);
            Assert.Equal(await File.ReadAllBytesAsync(wave.FilePath, token),
                await File.ReadAllBytesAsync(result.OutputPath!, token));
        }
    }

    /// <summary>Conflicting bank options are ignored by WAVE-only work but retain the original MIDI argument error.</summary>
    [Fact]
    public async Task ConflictingBankOptionsAffectOnlyMidiAndLeaveBothSourcesUnchanged()
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: false);
        var wave = fixture.CreateWave();
        var dlsPath = Path.Combine(fixture.Root, "unopened.dls");
        var dlsBytes = "DLS source must remain unopened"u8.ToArray();
        await File.WriteAllBytesAsync(dlsPath, dlsBytes, token);
        var sf2Bytes = await File.ReadAllBytesAsync(fixture.BankPath, token);
        var banks = new MidiRenderOptions(SoundFontPath: fixture.BankPath, DlsPath: dlsPath);
        var options = new ConversionOptions(fixture.Root, Midi: banks);
        var waveResult = Assert.Single(await new BatchConverter(Path.Combine(fixture.Root, "wave-only"))
            .RunAsync([wave], options, cancellationToken: token));
        Assert.True(waveResult.Success, waveResult.Message);
        Assert.Equal(await File.ReadAllBytesAsync(wave.FilePath, token),
            await File.ReadAllBytesAsync(waveResult.OutputPath!, token));
        var request = new BatchConversionRequest([fixture.First], Path.Combine(fixture.Root, "invalid-midi"), options);

        var error = await Assert.ThrowsAsync<ArgumentException>(() => new OregonOperations().ExecuteAsync(request, token));

        Assert.Contains("either a SoundFont or a DLS", error.Message, StringComparison.Ordinal);
        Assert.False(Directory.Exists(request.OutputRoot));
        Assert.Equal(fixture.BankPath, request.Options.Midi!.SoundFontPath);
        Assert.Equal(dlsPath, request.Options.Midi.DlsPath);
        Assert.Equal(sf2Bytes, await File.ReadAllBytesAsync(fixture.BankPath, token));
        Assert.Equal(dlsBytes, await File.ReadAllBytesAsync(dlsPath, token));
    }

    /// <summary>Cancellation before MIDI items escapes with its token and retains only a previously completed WAVE group.</summary>
    /// <param name="completeWaveFirst">Whether to publish a non-MIDI group before canceling the first MIDI item.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task CancellationPreservesOnlyPreviouslyCompletedGroups(bool completeWaveFirst)
    {
        var token = TestContext.Current.CancellationToken;
        using var fixture = new MidiBatchBankFixture(useDls: false);
        using var canceled = CancellationTokenSource.CreateLinkedTokenSource(token);
        var wave = fixture.CreateWave();
        ScanNode[] selected = completeWaveFirst
            ? [wave, fixture.First, fixture.Second]
            : [fixture.First, fixture.Second];
        var progress = new CallbackProgress(value =>
        {
            if (ReferenceEquals(value.Current, fixture.First)) canceled.Cancel();
        });
        var output = Path.Combine(fixture.Root, "canceled");
        var request = new BatchConversionRequest(selected, output,
            new ConversionOptions(fixture.Root, Midi: fixture.Options), progress);

        var error = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            new OregonOperations().ExecuteAsync(request, canceled.Token));

        Assert.Equal(canceled.Token, error.CancellationToken);
        if (!completeWaveFirst)
        {
            Assert.False(Directory.Exists(output));
            return;
        }
        var retained = Assert.Single(Directory.EnumerateFiles(output, "*", SearchOption.AllDirectories));
        Assert.Equal("original.wav", Path.GetFileName(retained));
        Assert.Equal(await File.ReadAllBytesAsync(wave.FilePath, token), await File.ReadAllBytesAsync(retained, token));
    }

    /// <summary>Runs controlled mutations synchronously at the converter's existing item boundary without timers.</summary>
    /// <param name="report">The test-owned action invoked on the conversion worker.</param>
    private sealed class CallbackProgress(Action<ConversionProgress> report) : IProgress<ConversionProgress>
    {
        /// <summary>Invokes the test's mutation before the converter proceeds with its current item.</summary>
        /// <param name="value">The real converter's progress report.</param>
        public void Report(ConversionProgress value) => report(value);
    }
}
