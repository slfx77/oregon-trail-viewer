// SPDX-License-Identifier: 0BSD

using System.Buffers.Binary;
using System.Security.Cryptography;
using System.Text;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Caching;
using Slfx77.Multitool.Core.Media;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks streamed loose-bitmap thumbnail identity, bounded allocation and borrowed-input ownership.</summary>
public sealed class LooseBitmapThumbnailTests : IDisposable
{
    private const string SourceId = "loose-source";
    private const string Identity = "loose-image";
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvLooseThumbnail-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates an isolated directory for synthetic images and the real optional thumbnail cache.</summary>
    public LooseBitmapThumbnailTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes only this fixture after all borrowed cursors and private snapshots have retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>An independently framed preceding-recipe entry is used without rewinding or decoding the source.</summary>
    [Fact]
    public void OriginalRecipeEntryIsReadableWithoutRewind()
    {
        var token = TestContext.Current.CancellationToken;
        var encoded = Bitmap(210, 30, 40);
        var cache = Cache();
        var storage = Assert.IsType<ThumbnailDiskCache>(cache.TryOpen(token));
        Assert.True(storage.TryStore(OriginalKey(SHA256.HashData(encoded)), new DecodedImage(1, 1,
            new byte[] { 9, 8, 7, 255 }), token));
        using var input = new ObservedReadStream(new MemoryStream(encoded, false), 3)
        {
            BeforeRewind = () => throw new InvalidOperationException("A cache hit must not rewind for a snapshot.")
        };

        var image = Producer(cache).ProduceLooseImage(input, Identity, 1, token);

        Pixel(image, 9, 8, 7);
        Assert.Equal(encoded.Length, input.BytesRead);
        Assert.Equal(encoded.Length, input.Position);
        Assert.Equal(0, input.Rewinds);
        Assert.False(input.Closed);
        Assert.Single(CacheFiles());
    }

    /// <summary>Cold capture and a fresh warm producer preserve literal pixels and hash only the current remaining range.</summary>
    /// <param name="maximumRead">The largest fragment returned by the borrowed source.</param>
    [Theory]
    [InlineData(3)]
    [InlineData(65536)]
    public void ColdAndWarmRequestsPreservePixelsThroughShortReads(int maximumRead)
    {
        var token = TestContext.Current.CancellationToken;
        var encoded = Bitmap(220, 50, 70);
        var carrier = new byte[11 + encoded.Length];
        carrier.AsSpan(0, 11).Fill(0xa5);
        encoded.CopyTo(carrier, 11);
        using var coldInput = new ObservedReadStream(new MemoryStream(carrier, false), maximumRead) { Position = 11 };

        var cold = Producer(Cache()).ProduceLooseImage(coldInput, Identity, 1, token);

        Pixel(cold, 220, 50, 70);
        Assert.Equal(2L * encoded.Length, coldInput.BytesRead);
        Assert.Equal(carrier.Length, coldInput.Position);
        Assert.Equal(1, coldInput.Rewinds);
        Assert.InRange(coldInput.MaximumRequested, 1, 64 * 1024);
        Assert.False(coldInput.Closed);
        var storage = Assert.IsType<ThumbnailDiskCache>(Cache().TryOpen(token));
        Pixel(Assert.IsType<DecodedImage>(storage.TryRead(OriginalKey(SHA256.HashData(encoded)), token)), 220, 50, 70);
        using var warmInput = new ObservedReadStream(new MemoryStream(carrier, false), maximumRead) { Position = 11 };

        var warm = Producer(Cache()).ProduceLooseImage(warmInput, Identity, 1, token);

        Pixel(warm, 220, 50, 70);
        Assert.Equal(encoded.Length, warmInput.BytesRead);
        Assert.Equal(carrier.Length, warmInput.Position);
        Assert.Equal(0, warmInput.Rewinds);
        Assert.False(warmInput.Closed);
        Assert.Single(CacheFiles());
    }

    /// <summary>A same-length change at rewind uses the captured digest, including the second cache lookup.</summary>
    /// <param name="alreadyCached">Whether the changed bytes have a deliberately discriminating existing cache entry.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void MutationBeforeCaptureCannotPublishUnderTheFirstDigest(bool alreadyCached)
    {
        var token = TestContext.Current.CancellationToken;
        var original = Bitmap(230, 20, 30);
        var changed = alreadyCached ? new byte[original.Length] : Bitmap(30, 20, 230);
        var backing = original.ToArray();
        var cache = Cache();
        var storage = Assert.IsType<ThumbnailDiskCache>(cache.TryOpen(token));
        var capturedKey = OriginalKey(SHA256.HashData(changed));
        if (alreadyCached)
        {
            // The captured zero bytes are not a bitmap: returning this entry proves the second lookup precedes decoding.
            Assert.True(storage.TryStore(capturedKey, new DecodedImage(1, 1, new byte[] { 6, 7, 8, 255 }), token));
        }
        using var input = new ObservedReadStream(new MemoryStream(backing, false), 7)
        {
            BeforeRewind = () => changed.CopyTo(backing, 0)
        };

        var image = Producer(cache).ProduceLooseImage(input, Identity, 1, token);

        if (alreadyCached)
        {
            Pixel(image, 6, 7, 8);
        }
        else
        {
            Pixel(image, 30, 20, 230);
        }
        Assert.Equal(image.Pixels.ToArray(), Assert.IsType<DecodedImage>(storage.TryRead(capturedKey, token)).Pixels.ToArray());
        Assert.Null(storage.TryRead(OriginalKey(SHA256.HashData(original)), token));
        Assert.Equal(2L * original.Length, input.BytesRead);
        Assert.Equal(1, input.Rewinds);
        Assert.False(input.Closed);
        Assert.Single(CacheFiles());
    }

    /// <summary>Failures during the initial hash or later snapshot retain the exact exception and borrowed cursor.</summary>
    /// <param name="duringCapture">Whether the first pass finishes before the read failure is injected.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void ReadFailurePreservesIdentityWithoutPublishing(bool duringCapture)
    {
        var token = TestContext.Current.CancellationToken;
        var expected = new IOException("Original loose-bitmap input failed.");
        using var input = new ObservedReadStream(new MemoryStream(Bitmap(1, 2, 3), false), 7);
        input.BeforeRead = () =>
        {
            if (input.Rewinds == (duringCapture ? 1 : 0))
            {
                throw expected;
            }
        };

        var actual = Assert.Throws<IOException>(() => Producer(Cache()).ProduceLooseImage(input, Identity, 1, token));

        Assert.Same(expected, actual);
        Assert.Equal(duringCapture ? 1 : 0, input.Rewinds);
        Assert.False(input.Closed);
        Assert.Empty(CacheFiles());
    }

    /// <summary>Cancellation after a real read in either pass preserves the original token and leaves no artwork.</summary>
    /// <param name="duringCapture">Whether cancellation occurs after rewinding for the private snapshot.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void CancellationKeepsInputBorrowedWithoutPublishing(bool duringCapture)
    {
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(TestContext.Current.CancellationToken);
        using var input = new ObservedReadStream(new MemoryStream(Bitmap(1, 2, 3), false), 7);
        input.AfterRead = () =>
        {
            if (input.Rewinds == (duringCapture ? 1 : 0))
            {
                cancellation.Cancel();
            }
        };

        var actual = Assert.ThrowsAny<OperationCanceledException>(() =>
            Producer(Cache()).ProduceLooseImage(input, Identity, 1, cancellation.Token));

        Assert.Equal(cancellation.Token, actual.CancellationToken);
        Assert.Equal(duringCapture ? 1 : 0, input.Rewinds);
        Assert.False(input.Closed);
        Assert.Empty(CacheFiles());
    }

    /// <summary>Oversized declared inputs and an extra byte beyond the captured extent cannot reach cache publication.</summary>
    /// <param name="grows">Whether the actual input exceeds a small declared length instead of declaring an oversized source.</param>
    [Theory]
    [InlineData(false)]
    [InlineData(true)]
    public void OversizedAndGrowingInputsAreDeclinedWithoutArtwork(bool grows)
    {
        var length = grows ? 58L : 64L * 1024 * 1024 + 1;
        using var input = new ResourceCaptureTestStream(length)
        {
            ReadableLength = grows ? length + 1 : length,
            FragmentBytes = 64 * 1024
        };
        var producer = Producer(Cache());

        if (grows)
        {
            Assert.Throws<IOException>(() => producer.ProduceLooseImage(input, Identity, 1, TestContext.Current.CancellationToken));
            Assert.Equal(59, input.BytesRead);
        }
        else
        {
            Assert.Throws<NotSupportedException>(() => producer.ProduceLooseImage(input, Identity, 1, TestContext.Current.CancellationToken));
            Assert.Equal(0, input.BytesRead);
        }
        Assert.True(input.CanRead);
        Assert.Empty(CacheFiles());
    }

    /// <summary>A fresh warm producer hashes a 32 MiB padded bitmap without allocating an encoded-payload-sized buffer.</summary>
    [Fact]
    public void LargeWarmBitmapUsesBoundedManagedMemoryAndNoRewind()
    {
        var token = TestContext.Current.CancellationToken;
        const int length = 32 * 1024 * 1024;
        var path = Path.Combine(_root, "padded.bmp");
        using (var file = File.Create(path))
        {
            var bitmap = Bitmap(180, 60, 20);
            BinaryPrimitives.WriteInt32LittleEndian(bitmap.AsSpan(2), length);
            file.Write(bitmap);
            file.SetLength(length);
        }
        using (var cold = File.OpenRead(path))
        {
            Pixel(Producer(Cache()).ProduceLooseImage(cold, Identity, 1, token), 180, 60, 20);
            Assert.True(cold.CanRead);
        }
        using var warm = new ObservedReadStream(File.OpenRead(path))
        {
            BeforeRewind = () => throw new InvalidOperationException("A persistent cache hit must not create another snapshot.")
        };
        var producer = Producer(Cache());
        var before = GC.GetAllocatedBytesForCurrentThread();

        var image = producer.ProduceLooseImage(warm, Identity, 1, token);
        var allocated = GC.GetAllocatedBytesForCurrentThread() - before;

        Pixel(image, 180, 60, 20);
        Assert.InRange(allocated, 0, 4L * 1024 * 1024);
        Assert.Equal(length, warm.BytesRead);
        Assert.InRange(warm.MaximumRequested, 1, 64 * 1024);
        Assert.Equal(0, warm.Rewinds);
        Assert.False(warm.Closed);
        Assert.Single(CacheFiles());
        TestContext.Current.TestOutputHelper!.WriteLine($"Warm 32 MiB input allocated {allocated} managed bytes on the executing thread.");
    }

    /// <summary>Creates a fresh optional cache owner over this test's existing persistent storage.</summary>
    /// <returns>A lazy Shared cache owner with no source or GUI lifetime.</returns>
    private ApplicationThumbnailCache Cache() => new("OregonTrailViewerTests", Path.Combine(_root, "cache"));

    /// <summary>Creates the real producer with no unrelated catalog reads; the internal seam receives its admitted identity.</summary>
    /// <param name="cache">The actual persistent cache owner used for this request.</param>
    /// <returns>A producer with the same stable source identity on cold and fresh warm requests.</returns>
    private static ScanThumbnailProducer Producer(ApplicationThumbnailCache cache) => new(SourceId, [], cache);

    /// <summary>Frames the preceding contiguous-input recipe independently of production key-building code.</summary>
    /// <param name="digest">The SHA-256 of exactly the original remaining encoded bytes.</param>
    /// <returns>The preceding one-pixel loose-BMP disk key.</returns>
    private static ThumbnailCacheKey OriginalKey(byte[] digest)
    {
        using var bytes = new MemoryStream();
        using (var writer = new BinaryWriter(bytes, new UTF8Encoding(false, true), leaveOpen: true))
        {
            writer.Write("otv-prepared-original-png-rgba8-shared-fit-v2");
            writer.Write(SourceId);
            writer.Write(Identity);
            writer.Write(10); // Original NodeKind.LooseBmp value.
            writer.Write(1);
            writer.Write(32);
            writer.Write(digest);
        }
        return new ThumbnailCacheKey(bytes.ToArray());
    }

    /// <summary>Authors a complete one-pixel bottom-up RGB24 BMP with an independent literal color oracle.</summary>
    /// <param name="red">The pixel's red component.</param>
    /// <param name="green">The pixel's green component.</param>
    /// <param name="blue">The pixel's blue component.</param>
    /// <returns>The 58-byte bitmap including its four-byte-aligned pixel row.</returns>
    private static byte[] Bitmap(byte red, byte green, byte blue)
    {
        var bytes = new byte[58];
        "BM"u8.CopyTo(bytes);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(2), 58);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(10), 54);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(14), 40);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(18), 1);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(22), 1);
        BinaryPrimitives.WriteInt16LittleEndian(bytes.AsSpan(26), 1);
        BinaryPrimitives.WriteInt16LittleEndian(bytes.AsSpan(28), 24);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(34), 4);
        bytes[54] = blue;
        bytes[55] = green;
        bytes[56] = red;
        return bytes;
    }

    /// <summary>Checks every returned byte against the literal one-pixel RGBA oracle.</summary>
    /// <param name="image">The actual fitted or persisted thumbnail.</param>
    /// <param name="red">Expected red.</param>
    /// <param name="green">Expected green.</param>
    /// <param name="blue">Expected blue.</param>
    private static void Pixel(DecodedImage image, byte red, byte green, byte blue)
    {
        Assert.Equal((1, 1), (image.Width, image.Height));
        Assert.Equal(new byte[] { red, green, blue, 255 }, image.Pixels.ToArray());
    }

    /// <summary>Lists only committed artwork under this fixture's cache, excluding optional storage metadata.</summary>
    /// <returns>The actual persistent thumbnail paths.</returns>
    private string[] CacheFiles() => Directory.Exists(Path.Combine(_root, "cache"))
        ? Directory.GetFiles(Path.Combine(_root, "cache"), "*.thumb", SearchOption.AllDirectories) : [];

    /// <summary>Observes borrowed reads and rewinds while allowing small deterministic mutations or failures.</summary>
    /// <param name="source">The inner fixture cursor owned only when this observation wrapper is disposed.</param>
    /// <param name="maximumRead">The maximum successful fragment returned from each requested read.</param>
    private sealed class ObservedReadStream(Stream source, int maximumRead = 65536) : Stream
    {
        /// <summary>Runs before each read, including the EOF probe.</summary>
        internal Action? BeforeRead { get; set; }
        /// <summary>Runs after each read and can cancel the request after original I/O completes.</summary>
        internal Action? AfterRead { get; set; }
        /// <summary>Runs before an actual backward cursor move, after recording that rewind.</summary>
        internal Action? BeforeRewind { get; init; }
        /// <summary>Gets the returned byte count across hashing and optional capture.</summary>
        internal long BytesRead { get; private set; }
        /// <summary>Gets the largest consumer buffer request before applying fragmentation.</summary>
        internal int MaximumRequested { get; private set; }
        /// <summary>Gets the number of backward moves requested by production.</summary>
        internal int Rewinds { get; private set; }
        /// <summary>Gets whether production unexpectedly retired this borrowed wrapper.</summary>
        internal bool Closed { get; private set; }
        /// <inheritdoc />
        public override bool CanRead => !Closed && source.CanRead;
        /// <inheritdoc />
        public override bool CanSeek => !Closed && source.CanSeek;
        /// <inheritdoc />
        public override bool CanWrite => false;
        /// <inheritdoc />
        public override long Length => source.Length;
        /// <inheritdoc />
        public override long Position
        {
            get => source.Position;
            set
            {
                if (value < source.Position)
                {
                    Rewinds++;
                    BeforeRewind?.Invoke();
                }
                source.Position = value;
            }
        }

        /// <inheritdoc />
        public override int Read(byte[] buffer, int offset, int count) => Read(buffer.AsSpan(offset, count));

        /// <inheritdoc />
        public override int Read(Span<byte> buffer)
        {
            BeforeRead?.Invoke();
            MaximumRequested = Math.Max(MaximumRequested, buffer.Length);
            var read = source.Read(buffer[..Math.Min(buffer.Length, maximumRead)]);
            BytesRead += read;
            AfterRead?.Invoke();
            return read;
        }

        /// <inheritdoc />
        public override int ReadByte()
        {
            Span<byte> value = stackalloc byte[1];
            return Read(value) == 0 ? -1 : value[0];
        }

        /// <inheritdoc />
        public override long Seek(long offset, SeekOrigin origin)
        {
            var target = origin switch
            {
                SeekOrigin.Begin => offset,
                SeekOrigin.Current => checked(Position + offset),
                SeekOrigin.End => checked(Length + offset),
                _ => throw new ArgumentOutOfRangeException(nameof(origin))
            };
            Position = target;
            return Position;
        }

        /// <inheritdoc />
        protected override void Dispose(bool disposing)
        {
            if (disposing && !Closed)
            {
                source.Dispose();
                Closed = true;
            }
            base.Dispose(disposing);
        }

        /// <inheritdoc />
        public override void Flush() => throw new NotSupportedException();
        /// <inheritdoc />
        public override void SetLength(long value) => throw new NotSupportedException();
        /// <inheritdoc />
        public override void Write(byte[] buffer, int offset, int count) => throw new NotSupportedException();
    }
}
