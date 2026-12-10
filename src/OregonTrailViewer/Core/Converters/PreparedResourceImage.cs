using System.Buffers.Binary;
using System.Security.Cryptography;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Images;

namespace OregonTrailViewer.Core.Converters;

/// <summary>
/// Owns the exact selected bytes and decoder parameters shared by resource hashing and rendering.
/// Factories take ownership of payload arrays; callers must not subsequently modify those arrays.
/// Palette colors are copied, and no resource container or scan node is retained.
/// </summary>
internal sealed class PreparedResourceImage
{
    private const int MaximumHashSegmentBytes = 64 * 1024;
    private readonly RenderMode _mode;
    private readonly byte[] _payload;
    private readonly int _width;
    private readonly int _height;
    private readonly int _headerOffset;
    private readonly PaletteColor[] _palette;

    /// <summary>Retains owned inputs without copying the selected resource payload.</summary>
    /// <param name="mode">The existing decoder selected during preparation.</param>
    /// <param name="payload">The transferred resource bytes.</param>
    /// <param name="width">The indexed image width, or zero for self-describing inputs.</param>
    /// <param name="height">The indexed image height, or zero for self-describing inputs.</param>
    /// <param name="headerOffset">The icon-mask decoder's resource prefix length.</param>
    /// <param name="palette">Owned resolved colors for indexed inputs, or null for other decoders.</param>
    private PreparedResourceImage(RenderMode mode, byte[] payload, int width = 0, int height = 0,
        int headerOffset = 0, PaletteColor[]? palette = null)
    {
        _mode = mode;
        _payload = payload;
        _width = width;
        _height = height;
        _headerOffset = headerOffset;
        _palette = palette ?? [];
    }

    /// <summary>Takes ownership of indexed pixels and snapshots the resolved palette values.</summary>
    /// <param name="pixels">The selected resource bytes, including their original row padding.</param>
    /// <param name="width">The original descriptor or scan-node width.</param>
    /// <param name="height">The original descriptor or scan-node height.</param>
    /// <param name="palette">The colors chosen by the existing palette-resolution policy.</param>
    /// <returns>Inputs for the existing paletted renderer; dimensions remain subject to its validation.</returns>
    internal static PreparedResourceImage TakeIndexed(byte[] pixels, int width, int height,
        IReadOnlyList<PaletteColor> palette)
    {
        ArgumentNullException.ThrowIfNull(pixels);
        ArgumentNullException.ThrowIfNull(palette);
        var colors = new PaletteColor[palette.Count];
        for (var index = 0; index < colors.Length; index++)
            colors[index] = palette[index];
        return new PreparedResourceImage(RenderMode.Indexed, pixels, width, height, palette: colors);
    }

    /// <summary>Takes ownership of a DIB resource with its already-prepared BMP file header.</summary>
    /// <param name="fullBmp">The complete original decoder input, including the synthesized file header.</param>
    /// <returns>Inputs for the shared complete-image bitmap decoder without another payload copy.</returns>
    internal static PreparedResourceImage TakeBitmap(byte[] fullBmp)
    {
        ArgumentNullException.ThrowIfNull(fullBmp);
        return new PreparedResourceImage(RenderMode.Bitmap, fullBmp);
    }

    /// <summary>Takes ownership of the selected icon or cursor mask payload and its decoder offset.</summary>
    /// <param name="payload">The complete selected resource, including any cursor hotspot prefix.</param>
    /// <param name="headerOffset">The existing decoder offset: zero for icons or four for cursor hotspots.</param>
    /// <returns>Inputs for the existing mask decoder without parsing or copying its payload.</returns>
    internal static PreparedResourceImage TakeMask(byte[] payload, int headerOffset)
    {
        ArgumentNullException.ThrowIfNull(payload);
        return new PreparedResourceImage(RenderMode.Mask, payload, headerOffset: headerOffset);
    }

    /// <summary>Hashes a versioned, unambiguously framed representation of all captured rendering inputs.</summary>
    /// <param name="cancellationToken">Cancels before and after hash segments of at most 64 KiB.</param>
    /// <returns>A SHA-256 digest of the mode, parameters, lengths, palette colors and selected payload.</returns>
    internal byte[] ComputeDigest(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);

        // Seven fixed-width little-endian fields frame the two variable-length sections.
        // Palette entries always contain exactly three bytes in R, G, B order.
        Span<byte> header = stackalloc byte[7 * sizeof(int)];
        BinaryPrimitives.WriteUInt32LittleEndian(header, 0x31524950); // "PIR1": format version 1.
        BinaryPrimitives.WriteInt32LittleEndian(header[4..], (int)_mode);
        BinaryPrimitives.WriteInt32LittleEndian(header[8..], _width);
        BinaryPrimitives.WriteInt32LittleEndian(header[12..], _height);
        BinaryPrimitives.WriteInt32LittleEndian(header[16..], _headerOffset);
        BinaryPrimitives.WriteInt32LittleEndian(header[20..], _palette.Length);
        BinaryPrimitives.WriteInt32LittleEndian(header[24..], _payload.Length);
        AppendHashSegments(hash, header, cancellationToken);

        Span<byte> paletteBytes = stackalloc byte[256 * 3];
        var offset = 0;
        while (offset < _palette.Length)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var count = Math.Min(paletteBytes.Length / 3, _palette.Length - offset);
            for (var index = 0; index < count; index++)
            {
                var color = _palette[offset + index];
                paletteBytes[index * 3] = color.R;
                paletteBytes[index * 3 + 1] = color.G;
                paletteBytes[index * 3 + 2] = color.B;
            }
            AppendHashSegments(hash, paletteBytes[..(count * 3)], cancellationToken);
            offset += count;
        }

        AppendHashSegments(hash, _payload, cancellationToken);
        var digest = hash.GetHashAndReset();
        cancellationToken.ThrowIfCancellationRequested();
        return digest;
    }

    /// <summary>Renders captured indexed pixels without a complete-image compatibility container.</summary>
    /// <param name="cancellationToken">Cancels pixel allocation, row expansion and result publication.</param>
    /// <returns>Independent RGBA8 pixels; the retained payload, palette and digest stay unchanged.</returns>
    internal DecodedImage RenderIndexed(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (_mode != RenderMode.Indexed) throw new InvalidOperationException("The prepared resource is not an indexed bitmap");
        return PalettedImageRenderer.RenderRgba(_payload, _width, _height, _palette, cancellationToken);
    }

    /// <summary>Renders a horizontal frame from a raw indexed image with its preview transparency.</summary>
    internal DecodedImage RenderIndexedFrame(int frameWidth, byte? transparentIndex, PaletteColor? transparentColor,
        CancellationToken cancellationToken)
    {
        if (_mode != RenderMode.Indexed) throw new InvalidOperationException("The prepared resource is not an indexed bitmap");
        return PalettedImageRenderer.RenderRgbaRegion(_payload, _width, _height, _palette, 0, frameWidth,
            transparentIndex, transparentColor, cancellationToken);
    }

    /// <summary>Decodes a captured icon or cursor without a complete-image compatibility container.</summary>
    /// <param name="cancellationToken">Cancels mask admission and bounded pixel composition.</param>
    /// <returns>Independent RGBA8 pixels; the retained payload and its digest stay unchanged.</returns>
    internal DecodedImage RenderMask(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        if (_mode != RenderMode.Mask) throw new InvalidOperationException("The prepared resource is not an icon or cursor mask");
        return IconMaskDecoder.Decode(_payload, _headerOffset, cancellationToken);
    }

    /// <summary>Writes owned indexed/mask pixels to PNG; bitmap mode retains its complete-image encoding policy.</summary>
    /// <param name="destination">The caller-owned stream, which remains open.</param>
    /// <param name="cancellationToken">Cancels indexed/mask rendering and PNG writes; bitmap mode retains its encoder checks.</param>
    internal void RenderToPngStream(Stream destination, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(destination);
        cancellationToken.ThrowIfCancellationRequested();
        if (_mode == RenderMode.Indexed)
        {
            PngExporter.WriteAsync(RenderIndexed(cancellationToken), destination, cancellationToken).GetAwaiter().GetResult();
            return;
        }
        if (_mode == RenderMode.Mask)
        {
            PngExporter.WriteAsync(RenderMask(cancellationToken), destination, cancellationToken).GetAwaiter().GetResult();
            return;
        }
        using var source = new MemoryStream(_payload, writable: false);
        PngExporter.NormalizeAsync(source, destination, cancellationToken).GetAwaiter().GetResult();
        cancellationToken.ThrowIfCancellationRequested();
    }

    /// <summary>Appends bytes in bounded segments, checking cancellation on both sides of each hash update.</summary>
    /// <param name="hash">The current framed-input digest.</param>
    /// <param name="bytes">A captured input section; no copy is retained.</param>
    /// <param name="cancellationToken">Cancels before and after every bounded segment.</param>
    private static void AppendHashSegments(IncrementalHash hash, ReadOnlySpan<byte> bytes,
        CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var offset = 0;
        while (offset < bytes.Length)
        {
            cancellationToken.ThrowIfCancellationRequested();
            var count = Math.Min(MaximumHashSegmentBytes, bytes.Length - offset);
            hash.AppendData(bytes.Slice(offset, count));
            cancellationToken.ThrowIfCancellationRequested();
            offset += count;
        }
    }

    private enum RenderMode
    {
        Indexed = 1,
        Bitmap = 2,
        Mask = 3
    }
}
