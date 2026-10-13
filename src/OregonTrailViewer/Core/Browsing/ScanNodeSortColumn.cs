namespace OregonTrailViewer.Core.Browsing;

/// <summary>Identifies the original metadata used to order sibling scan nodes.</summary>
public enum ScanNodeSortColumn
{
    /// <summary>Orders by the original display name, ignoring ordinal case.</summary>
    Name,

    /// <summary>Orders by original detail text, using the display name to break ties.</summary>
    Detail,

    /// <summary>Orders by numeric byte count, using the display name to break ties.</summary>
    Size
}
