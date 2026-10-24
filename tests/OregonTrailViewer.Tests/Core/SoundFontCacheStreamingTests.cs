using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Dls;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Verifies the default-bank cache's publication, retry and cancellation policies with portable DLS input.</summary>
public sealed class SoundFontCacheStreamingTests
{
    private static readonly TimeSpan Deadline = TimeSpan.FromSeconds(10);

    /// <summary>Cancellation creates no cache output and a later uncanceled request produces the original bank bytes.</summary>
    [Fact]
    public void PreCanceledMissDoesNotCreateCacheAndRetrySucceeds()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();

        var error = Assert.Throws<OperationCanceledException>(() => cache.GetOrCreate(cancellation.Token));

        Assert.Equal(cancellation.Token, error.CancellationToken);
        Assert.False(Directory.Exists(directory));
        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)),
            File.ReadAllBytes(cache.CachedSf2Path));
        Assert.Equal(2, Directory.GetFiles(directory).Length);
    }

    /// <summary>Both in-memory and newly opened cache hits retain output bytes and timestamps, while honoring cancellation.</summary>
    [Fact]
    public void CacheHitsRetainFilesAndHonorCancellation()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
#pragma warning disable xUnit1051 // Exercise the retained parameterless API before token-aware cache hits.
        var path = cache.GetOrCreate();
#pragma warning restore xUnit1051
        var original = File.ReadAllBytes(path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var time = new DateTime(2001, 2, 3, 4, 5, 6, DateTimeKind.Utc);
        File.SetLastWriteTimeUtc(path, time);
        File.SetLastWriteTimeUtc(cache.MetaPath, time);
        var reopened = new SoundFontCache(directory, fixture.BankPath);
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        cancellation.Cancel();

        Assert.Throws<OperationCanceledException>(() => cache.GetOrCreate(cancellation.Token));
        Assert.Throws<OperationCanceledException>(() => reopened.GetOrCreate(cancellation.Token));
        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.Equal(path, reopened.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.Equal(original, File.ReadAllBytes(path));
        Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
        Assert.Equal(time, File.GetLastWriteTimeUtc(path));
        Assert.Equal(time, File.GetLastWriteTimeUtc(cache.MetaPath));
    }

    /// <summary>A changed source publishes complete replacement bytes and updates the existing metadata format.</summary>
    [Fact]
    public void ChangedSourceReplacesCompleteBank()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        var path = cache.GetOrCreate(TestContext.Current.CancellationToken);
        var original = File.ReadAllBytes(path);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));

        Assert.False(cache.IsPrepared);
        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));

        var replacement = File.ReadAllBytes(path);
        Assert.False(original.AsSpan().SequenceEqual(replacement));
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)), replacement);
        Assert.True(cache.IsPrepared);
        var info = new FileInfo(fixture.BankPath);
        Assert.Equal($"{info.Length}|{info.LastWriteTimeUtc:o}", File.ReadAllText(cache.MetaPath));
        Assert.Equal(2, Directory.GetFiles(directory).Length);
    }

    /// <summary>A Windows reader denying replacement preserves the previous output and metadata; releasing it permits retry.</summary>
    [Fact]
    public void FailedPublicationPreservesPreviousBankAndMetadata()
    {
        Assert.SkipUnless(OperatingSystem.IsWindows(), "Windows sharing rules are required to deny output replacement.");
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var cache = new SoundFontCache(directory, fixture.BankPath);
        var path = cache.GetOrCreate(TestContext.Current.CancellationToken);
        var original = File.ReadAllBytes(path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));

        using (var reader = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read))
        {
            Assert.Throws<IOException>(() => cache.GetOrCreate(TestContext.Current.CancellationToken));
            Assert.Equal(original.Length, reader.Length);
            Assert.Equal(original, File.ReadAllBytes(path));
            Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
            Assert.Equal(2, Directory.GetFiles(directory).Length);
        }

        Assert.Equal(path, cache.GetOrCreate(TestContext.Current.CancellationToken));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, TestContext.Current.CancellationToken)), File.ReadAllBytes(path));
    }

    /// <summary>A pathname replaced around the actual conversion cannot label the captured bank with its successor's fingerprint.</summary>
    /// <param name="afterConversion">Whether the source is replaced after the converter wrote its complete staged bank.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void ReplacedSourceDuringGenerationPreservesPreviousBankAndMetadata(bool afterConversion)
    {
        using var fixture = new MidiBatchBankFixture(true);
        var cache = new SoundFontCache(Path.Combine(fixture.Root, "cache"), fixture.BankPath);
        var token = TestContext.Current.CancellationToken;
        cache.GetOrCreate(token);
        var original = File.ReadAllBytes(cache.CachedSf2Path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));
        var conversions = 0;

        var error = Assert.Throws<IOException>(() => cache.GetOrCreate((bank, output, operationToken) =>
        {
            conversions++;
            Assert.Equal(token, operationToken);
            if (!afterConversion)
            {
                ReplaceSource();
            }

            DlsToSf2Converter.Convert(bank, output, operationToken);
            if (afterConversion)
            {
                ReplaceSource();
            }
        }, token));

        Assert.Equal("The DLS source changed during SoundFont preparation.", error.Message);
        Assert.Equal(1, conversions);
        Assert.Equal(original, File.ReadAllBytes(cache.CachedSf2Path));
        Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
        Assert.False(cache.IsPrepared);
        Assert.Equal(2, Directory.GetFiles(Path.GetDirectoryName(cache.CachedSf2Path)!).Length);

        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(token));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, token)),
            File.ReadAllBytes(cache.CachedSf2Path));
        var current = new FileInfo(fixture.BankPath);
        Assert.Equal($"{current.Length}|{current.LastWriteTimeUtc:o}", File.ReadAllText(cache.MetaPath));

        void ReplaceSource()
        {
            File.Move(fixture.BankPath, fixture.BankPath + ".parsed");
            fixture.WriteBank(8000);
            File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(4));
        }
    }

    /// <summary>A canceled generated bank retains the original token and old cache files, then allows an ordinary retry.</summary>
    [Fact]
    public void CanceledGenerationPreservesPreviousBankAndMetadataAndAllowsRetry()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var cache = new SoundFontCache(Path.Combine(fixture.Root, "cache"), fixture.BankPath);
        var token = TestContext.Current.CancellationToken;
        cache.GetOrCreate(token);
        var original = File.ReadAllBytes(cache.CachedSf2Path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);

        var error = Assert.ThrowsAny<OperationCanceledException>(() => cache.GetOrCreate((bank, output, operationToken) =>
        {
            Assert.Equal(cancellation.Token, operationToken);
            DlsToSf2Converter.Convert(bank, output, operationToken);
            cancellation.Cancel();
        }, cancellation.Token));

        Assert.Equal(cancellation.Token, error.CancellationToken);
        Assert.Equal(original, File.ReadAllBytes(cache.CachedSf2Path));
        Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
        Assert.False(cache.IsPrepared);
        Assert.Equal(2, Directory.GetFiles(Path.GetDirectoryName(cache.CachedSf2Path)!).Length);
        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(token));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, token)),
            File.ReadAllBytes(cache.CachedSf2Path));
    }

    /// <summary>A disappeared source at final validation preserves old files and the original IO error before a later retry.</summary>
    [Fact]
    public void MissingSourceBeforePublicationPreservesPreviousBankAndMetadataAndAllowsRetry()
    {
        using var fixture = new MidiBatchBankFixture(true);
        var cache = new SoundFontCache(Path.Combine(fixture.Root, "cache"), fixture.BankPath);
        var token = TestContext.Current.CancellationToken;
        cache.GetOrCreate(token);
        var original = File.ReadAllBytes(cache.CachedSf2Path);
        var metadata = File.ReadAllBytes(cache.MetaPath);
        var sourceTime = File.GetLastWriteTimeUtc(fixture.BankPath);
        fixture.WriteBank(0);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(2));

        var error = Assert.Throws<FileNotFoundException>(() => cache.GetOrCreate((bank, output, operationToken) =>
        {
            DlsToSf2Converter.Convert(bank, output, operationToken);
            File.Delete(fixture.BankPath);
        }, token));

        Assert.Equal(fixture.BankPath, error.FileName);
        Assert.Equal(original, File.ReadAllBytes(cache.CachedSf2Path));
        Assert.Equal(metadata, File.ReadAllBytes(cache.MetaPath));
        Assert.False(cache.IsPrepared);
        Assert.Equal(2, Directory.GetFiles(Path.GetDirectoryName(cache.CachedSf2Path)!).Length);
        fixture.WriteBank(8000);
        File.SetLastWriteTimeUtc(fixture.BankPath, sourceTime.AddSeconds(4));
        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(token));
        Assert.True(cache.IsPrepared);
        Assert.Equal(DlsToSf2Converter.Convert(DownloadableSounds.Load(fixture.BankPath, token)),
            File.ReadAllBytes(cache.CachedSf2Path));
    }

    /// <summary>A canceled contender settles while admission remains owned, without changing files or the producer token.</summary>
    /// <param name="prepared">Whether the contended request would otherwise return an existing cache hit.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task CanceledWaiterLeavesOwnerAndCacheUntouched(bool prepared)
    {
        using var fixture = new MidiBatchBankFixture(true);
        var directory = Path.Combine(fixture.Root, "cache");
        var sync = new object();
        var cache = new SoundFontCache(directory, fixture.BankPath, sync);
        var token = TestContext.Current.CancellationToken;
        byte[]? bankBefore = null;
        byte[]? metadataBefore = null;
        if (prepared)
        {
            cache.GetOrCreate(token);
            bankBefore = await File.ReadAllBytesAsync(cache.CachedSf2Path, token);
            metadataBefore = await File.ReadAllBytesAsync(cache.MetaPath, token);
        }

        using var ownerCancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        using var waiterCancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        using var releaseOwner = new ManualResetEventSlim();
        var ownerEntered = new TaskCompletionSource(TaskCreationOptions.RunContinuationsAsynchronously);
        var waiterStarted = new TaskCompletionSource<Thread>(TaskCreationOptions.RunContinuationsAsynchronously);
        var owner = Task.Factory.StartNew(() =>
        {
            lock (sync)
            {
                ownerEntered.SetResult();
                if (!releaseOwner.Wait(Deadline, ownerCancellation.Token))
                {
                    throw new TimeoutException("The test did not release the cache owner.");
                }

                return cache.GetOrCreate(ownerCancellation.Token);
            }
        }, CancellationToken.None, TaskCreationOptions.LongRunning, TaskScheduler.Default);
        Task<Exception?>? waiter = null;
        try
        {
            await ownerEntered.Task.WaitAsync(Deadline, token);
            waiter = Task.Factory.StartNew(() =>
            {
                waiterStarted.SetResult(Thread.CurrentThread);
                return Record.Exception(() => cache.GetOrCreate(waiterCancellation.Token));
            }, CancellationToken.None, TaskCreationOptions.LongRunning, TaskScheduler.Default);
            var waitingThread = await waiterStarted.Task.WaitAsync(Deadline, token);
            Assert.True(SpinWait.SpinUntil(
                () => (waitingThread.ThreadState & ThreadState.WaitSleepJoin) != 0, Deadline));

            await waiterCancellation.CancelAsync();
            var error = Assert.IsType<OperationCanceledException>(await waiter.WaitAsync(Deadline, token));
            Assert.Equal(waiterCancellation.Token, error.CancellationToken);
            Assert.False(ownerCancellation.IsCancellationRequested);
            Assert.False(owner.IsCompleted);
            Assert.Equal(prepared, Directory.Exists(directory));
            if (prepared)
            {
                Assert.Equal(bankBefore, await File.ReadAllBytesAsync(cache.CachedSf2Path, token));
                Assert.Equal(metadataBefore, await File.ReadAllBytesAsync(cache.MetaPath, token));
                Assert.Equal(2, Directory.GetFiles(directory).Length);
            }
        }
        finally
        {
            releaseOwner.Set();
            try
            {
                await owner.WaitAsync(Deadline, CancellationToken.None);
            }
            finally
            {
                if (waiter is not null)
                {
                    await waiter.WaitAsync(Deadline, CancellationToken.None);
                }
            }
        }

        Assert.Equal(cache.CachedSf2Path, await owner);
        Assert.True(cache.IsPrepared);
        Assert.Equal(cache.CachedSf2Path, cache.GetOrCreate(token));
        Assert.Equal(2, Directory.GetFiles(directory).Length);
    }

    /// <summary>Input failure releases admission before its thread retires, permitting a different thread to publish a retry.</summary>
    /// <param name="missingSource">Whether failure occurs before directory creation or during DLS parsing.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public async Task FailedRequestAllowsAnotherThreadToRetry(bool missingSource)
    {
        using var fixture = new MidiBatchBankFixture(true);
        var token = TestContext.Current.CancellationToken;
        if (missingSource)
        {
            File.Delete(fixture.BankPath);
        }
        else
        {
            await File.WriteAllBytesAsync(fixture.BankPath, new byte[12], token);
        }

        var directory = Path.Combine(fixture.Root, "cache");
        var sync = new object();
        var cache = new SoundFontCache(directory, fixture.BankPath, sync);
        using var releaseFailure = new ManualResetEventSlim();
        var failureRecorded = new TaskCompletionSource<Exception?>(TaskCreationOptions.RunContinuationsAsynchronously);
        var failedRequest = Task.Factory.StartNew(() =>
        {
            try
            {
                failureRecorded.SetResult(Record.Exception(() => cache.GetOrCreate(token)));
                if (!releaseFailure.Wait(Deadline, token))
                {
                    throw new TimeoutException("The test did not retire the failed cache request.");
                }
            }
            finally
            {
                // Release a regressed admission leak on its owning thread so a failed assertion cannot strand the retry.
                if (Monitor.IsEntered(sync))
                {
                    Monitor.Exit(sync);
                }
            }
        }, CancellationToken.None, TaskCreationOptions.LongRunning, TaskScheduler.Default);
        Task<Exception?>? retry = null;
        try
        {
            var failure = await failureRecorded.Task.WaitAsync(Deadline, token);
            if (missingSource)
            {
                Assert.Equal(fixture.BankPath, Assert.IsType<FileNotFoundException>(failure).FileName);
                Assert.False(Directory.Exists(directory));
            }
            else
            {
                Assert.IsType<InvalidDataException>(failure);
                Assert.Empty(Directory.GetFiles(directory));
            }

            fixture.WriteBank(16000);
            retry = Task.Factory.StartNew(
                () => Record.Exception(() => cache.GetOrCreate(token)),
                CancellationToken.None, TaskCreationOptions.LongRunning, TaskScheduler.Default);
            Assert.Null(await retry.WaitAsync(Deadline, token));
            Assert.False(failedRequest.IsCompleted);
            Assert.True(cache.IsPrepared);
            Assert.Equal(2, Directory.GetFiles(directory).Length);
        }
        finally
        {
            releaseFailure.Set();
            try
            {
                await failedRequest.WaitAsync(Deadline, CancellationToken.None);
            }
            finally
            {
                if (retry is not null)
                {
                    await retry.WaitAsync(Deadline, CancellationToken.None);
                }
            }
        }
    }
}
