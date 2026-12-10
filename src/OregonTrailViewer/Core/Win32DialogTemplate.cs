using System.Buffers.Binary;
using System.Text;

namespace OregonTrailViewer.Core;

/// <summary>A dialog resource's rectangle in the original Win32 dialog units.</summary>
internal readonly record struct DialogBounds(short X, short Y, short Width, short Height);

/// <summary>A child control as stored in a Win32 dialog resource.</summary>
internal sealed record Win32DialogControl(uint Id, DialogBounds Bounds, uint Style, uint ExtendedStyle,
    ResourceId? Class, ResourceId? Title);

/// <summary>The static definition of a Win32 dialog, before the game applies runtime layout and styling.</summary>
internal sealed record Win32DialogTemplate(string Title, DialogBounds Bounds, uint Style, uint ExtendedStyle,
    ResourceId? Menu, ResourceId? Class, string? Typeface, ushort? PointSize, IReadOnlyList<Win32DialogControl> Controls)
{
    private const uint HasFont = 0x40;

    internal static Win32DialogTemplate Read(ReadOnlySpan<byte> data)
    {
        var reader = new Reader(data);
        var extended = data.Length >= 4 && BinaryPrimitives.ReadUInt32LittleEndian(data) == 0xffff0001u;
        uint style;
        uint extendedStyle;
        if (extended)
        {
            reader.Skip(8); // Version, signature and help ID.
            extendedStyle = reader.ReadUInt32();
            style = reader.ReadUInt32();
        }
        else
        {
            style = reader.ReadUInt32();
            extendedStyle = reader.ReadUInt32();
        }

        var count = reader.ReadUInt16();
        var bounds = reader.ReadBounds();
        var menu = reader.ReadResourceId();
        var windowClass = reader.ReadResourceId();
        var title = reader.ReadString();
        ushort? pointSize = null;
        string? typeface = null;
        if ((style & HasFont) != 0)
        {
            pointSize = reader.ReadUInt16();
            if (extended)
            {
                reader.Skip(4); // Weight, italic and character set.
            }

            typeface = reader.ReadString();
        }

        var controls = new List<Win32DialogControl>();
        for (var i = 0; i < count; i++)
        {
            reader.AlignDword();
            uint childStyle;
            uint childExtendedStyle;
            if (extended)
            {
                reader.Skip(4); // Help ID.
                childExtendedStyle = reader.ReadUInt32();
                childStyle = reader.ReadUInt32();
            }
            else
            {
                childStyle = reader.ReadUInt32();
                childExtendedStyle = reader.ReadUInt32();
            }

            var childBounds = reader.ReadBounds();
            var id = extended ? reader.ReadUInt32() : reader.ReadUInt16();
            var childClass = reader.ReadResourceId();
            var childTitle = reader.ReadResourceId();
            var creationSize = reader.ReadUInt16();
            if (creationSize != 0)
            {
                if (!extended && creationSize < sizeof(ushort))
                {
                    throw new InvalidDataException("Invalid Win32 dialog creation data size.");
                }

                // The standard template's size includes its size word. The extended template's excludes it.
                reader.Skip(extended ? creationSize : creationSize - sizeof(ushort));
            }

            controls.Add(new Win32DialogControl(id, childBounds, childStyle, childExtendedStyle, childClass, childTitle));
        }

        return new Win32DialogTemplate(title, bounds, style, extendedStyle, menu, windowClass,
            typeface, pointSize, controls.AsReadOnly());
    }

    private ref struct Reader
    {
        private readonly ReadOnlySpan<byte> _data;
        private int _offset;

        internal Reader(ReadOnlySpan<byte> data) => _data = data;

        internal void AlignDword() => Skip((4 - (_offset & 3)) & 3);

        internal void Skip(int length) => Take(length);

        internal ushort ReadUInt16() => BinaryPrimitives.ReadUInt16LittleEndian(Take(sizeof(ushort)));

        internal uint ReadUInt32() => BinaryPrimitives.ReadUInt32LittleEndian(Take(sizeof(uint)));

        internal DialogBounds ReadBounds() => new(
            unchecked((short)ReadUInt16()), unchecked((short)ReadUInt16()),
            unchecked((short)ReadUInt16()), unchecked((short)ReadUInt16()));

        internal ResourceId? ReadResourceId()
        {
            return ReadUInt16() switch
            {
                0 => null,
                0xffff => ResourceId.FromId(ReadUInt16()),
                _ => ResourceId.FromName(ReadStringAfterFirstWord())
            };
        }

        internal string ReadString()
        {
            var start = _offset;
            while (ReadUInt16() != 0)
            {
            }

            return Encoding.Unicode.GetString(_data[start..(_offset - sizeof(ushort))]);
        }

        private string ReadStringAfterFirstWord()
        {
            _offset -= sizeof(ushort);
            return ReadString();
        }

        private ReadOnlySpan<byte> Take(int length)
        {
            if (length > _data.Length - _offset)
            {
                throw new InvalidDataException("Truncated Win32 dialog template.");
            }

            var value = _data.Slice(_offset, length);
            _offset += length;
            return value;
        }
    }
}
