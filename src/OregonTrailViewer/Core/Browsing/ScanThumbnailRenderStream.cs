namespace OregonTrailViewer.Core.Browsing;

/// <summary>Bounds writes from the existing synchronous PNG renderer and checks cancellation before allocation.</summary>
/// <param name="token">The source/realization token shared with the active decode request.</param>
internal sealed class ScanThumbnailRenderStream(CancellationToken token) : MemoryStream
{
    /// <summary>Admits one array segment before the base stream can grow its backing buffer.</summary>
    public override void Write(byte[] buffer, int offset, int count)
    {
        CheckEnd(Position + count);
        base.Write(buffer, offset, count);
    }

    /// <summary>Admits one span before the base stream can grow its backing buffer.</summary>
    public override void Write(ReadOnlySpan<byte> buffer)
    {
        CheckEnd(Position + buffer.Length);
        base.Write(buffer);
    }

    /// <summary>Admits a single encoded byte before the backing buffer can grow.</summary>
    public override void WriteByte(byte value)
    {
        CheckEnd(Position + 1);
        base.WriteByte(value);
    }

    /// <summary>Rejects an oversized encoder length request before allocating its storage.</summary>
    public override void SetLength(long value)
    {
        CheckEnd(value);
        base.SetLength(value);
    }

    /// <summary>Checks cancellation and the encoded-output ceiling before a synchronous mutation.</summary>
    /// <param name="end">The proposed exclusive end of the encoded output.</param>
    private void CheckEnd(long end)
    {
        token.ThrowIfCancellationRequested();
        if (end > ScanThumbnailProducer.MaximumEncodedBytes)
            throw new NotSupportedException("The rendered image exceeds the gallery encoded-output budget.");
    }
}
