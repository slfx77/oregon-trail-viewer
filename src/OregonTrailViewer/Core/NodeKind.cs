namespace OregonTrailViewer.Core;

public enum NodeKind
{
    Folder,
    PeContainer,
    PeBitmapDescriptor,
    PeRawBitmap,
    PeCursor,
    PeEmbeddedWav,
    PeStringTable,
    LooseBmp,
    LooseMid,
    LooseWav,
    Unsupported
}