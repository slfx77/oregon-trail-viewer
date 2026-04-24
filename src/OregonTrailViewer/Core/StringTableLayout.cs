namespace OregonTrailViewer.Core;

/// <summary>
///     How a RT_STRING resource encodes its entries. PE/32-bit Windows uses
///     UTF-16 with a u16 length prefix in 16-slot blocks; NE/16-bit Windows
///     uses Pascal ASCII (u8 length prefix, Windows-1252 bytes) also in
///     16-slot blocks.
/// </summary>
public enum StringTableLayout
{
    Utf16Block16,
    NePascalAscii
}
