// SPDX-License-Identifier: 0BSD

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exposes tiny encoded fixtures while rejecting payload reads and header requests larger than twelve bytes.</summary>
internal sealed class Sf2HeaderProbeStream : Stream
{
    private readonly MemoryStream _source;
    private readonly IReadOnlyList<(long Start, int Length)> _headers;

    /// <summary>Retains an independently authored header allowlist without creating any declared-size allocation.</summary>
    /// <param name="bytes">The small complete fixture, including optional prefix or trailing bytes.</param>
    /// <param name="headers">Absolute half-open header ranges that validation may read.</param>
    internal Sf2HeaderProbeStream(byte[] bytes, IReadOnlyList<(long Start, int Length)> headers)
    {
        _source = new MemoryStream(bytes, writable: false);
        _headers = headers;
    }

    /// <summary>Gets or sets an observation after a real bounded read, used to cancel between headers.</summary>
    internal Action<Sf2HeaderProbeStream>? AfterRead { get; set; }

    /// <summary>Gets the largest requested read, independent of how many bytes were available.</summary>
    internal int MaximumRead { get; private set; }

    /// <summary>Gets the number of synchronous read requests.</summary>
    internal int ReadCalls { get; private set; }

    /// <summary>Gets the total bytes actually read from admitted headers.</summary>
    internal long BytesRead { get; private set; }

    /// <summary>Gets attempted reads outside the independently admitted header ranges.</summary>
    internal int PayloadReadAttempts { get; private set; }

    /// <summary>Gets whether a borrower disposed this test-owned stream.</summary>
    internal bool WasDisposed { get; private set; }

    /// <summary>Gets whether the test-owned fixture remains readable.</summary>
    public override bool CanRead => _source.CanRead;

    /// <summary>Gets whether the test-owned fixture remains seekable.</summary>
    public override bool CanSeek => _source.CanSeek;

    /// <summary>Gets false because admission must not modify its borrowed input.</summary>
    public override bool CanWrite => false;

    /// <summary>Gets the physical fixture extent, independent of hostile encoded lengths.</summary>
    public override long Length => _source.Length;

    /// <summary>Gets or sets the borrowed cursor, including the caller's nonzero starting position.</summary>
    public override long Position
    {
        get => _source.Position;
        set => _source.Position = value;
    }

    /// <summary>Routes legacy array reads through the same explicit header-only guard.</summary>
    /// <param name="buffer">The borrowed destination.</param>
    /// <param name="offset">The first destination byte.</param>
    /// <param name="count">The requested byte count.</param>
    /// <returns>The actual admitted header bytes copied.</returns>
    public override int Read(byte[] buffer, int offset, int count) => Read(buffer.AsSpan(offset, count));

    /// <summary>Rejects oversized or payload reads before copying any fixture bytes.</summary>
    /// <param name="buffer">The requested destination, bounded to one header.</param>
    /// <returns>The actual header bytes available before physical EOF.</returns>
    public override int Read(Span<byte> buffer)
    {
        ReadCalls++;
        var requestedLength = buffer.Length;
        MaximumRead = Math.Max(MaximumRead, requestedLength);
        if (requestedLength > 12)
            throw new InvalidOperationException("SF2 admission requested more than one bounded header.");
        var start = Position;
        if (requestedLength != 0 && !_headers.Any(header =>
                start >= header.Start && start + requestedLength <= header.Start + header.Length))
        {
            PayloadReadAttempts++;
            throw new InvalidOperationException("SF2 admission attempted to read a payload.");
        }
        var count = _source.Read(buffer);
        BytesRead += count;
        AfterRead?.Invoke(this);
        return count;
    }

    /// <summary>Applies the same guard when a reader requests a single byte.</summary>
    /// <returns>The admitted byte or minus one at physical EOF.</returns>
    public override int ReadByte()
    {
        Span<byte> value = stackalloc byte[1];
        return Read(value) == 0 ? -1 : value[0];
    }

    /// <summary>Moves the borrowed cursor without reading skipped payload bytes.</summary>
    /// <param name="offset">The requested displacement.</param>
    /// <param name="origin">The displacement origin.</param>
    /// <returns>The resulting physical cursor.</returns>
    public override long Seek(long offset, SeekOrigin origin) => _source.Seek(offset, origin);

    /// <summary>Rejects flushing a borrowed read-only fixture.</summary>
    public override void Flush() => throw new NotSupportedException();

    /// <summary>Rejects changing the physical fixture extent.</summary>
    /// <param name="value">The rejected length.</param>
    public override void SetLength(long value) => throw new NotSupportedException();

    /// <summary>Rejects writing through the borrowed read-only input.</summary>
    /// <param name="buffer">The rejected bytes.</param>
    /// <param name="offset">The rejected first byte.</param>
    /// <param name="count">The rejected byte count.</param>
    public override void Write(byte[] buffer, int offset, int count) => throw new NotSupportedException();

    /// <summary>Records retirement before releasing the small fixture owned by this test.</summary>
    /// <param name="disposing">Whether managed storage is being released.</param>
    protected override void Dispose(bool disposing)
    {
        WasDisposed = true;
        if (disposing) _source.Dispose();
        base.Dispose(disposing);
    }
}
