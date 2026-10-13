namespace OregonTrailViewer.Core.Browsing;

/// <summary>Orders sibling scan nodes with nonempty branches first, independently of source and check state.</summary>
/// <remarks>Use a stable ordering operation to retain source order for equal metadata; this comparer never changes nodes.</remarks>
public sealed class ScanNodeComparer : IComparer<ScanNode>
{
    private readonly ScanNodeSortColumn _column;
    private readonly bool _descending;

    /// <summary>Captures the selected metadata column and its direction without changing branch precedence.</summary>
    /// <param name="column">The original metadata to compare; unrecognized values use the display name.</param>
    /// <param name="descending">Whether metadata order is descending; nonempty branches still precede leaves.</param>
    public ScanNodeComparer(ScanNodeSortColumn column, bool descending)
    {
        _column = column;
        _descending = descending;
    }

    /// <summary>Compares original metadata while keeping nulls and nonempty branches first in either direction.</summary>
    /// <param name="x">The first borrowed node, or null.</param>
    /// <param name="y">The second borrowed node, or null.</param>
    /// <returns>Zero for equal references or metadata, otherwise the relative sibling ordering.</returns>
    public int Compare(ScanNode? x, ScanNode? y)
    {
        if (ReferenceEquals(x, y)) return 0;
        if (x is null) return -1;
        if (y is null) return 1;

        var xContainer = x.Children.Count > 0;
        var yContainer = y.Children.Count > 0;
        if (xContainer != yContainer) return xContainer ? -1 : 1;

        var result = _column switch
        {
            ScanNodeSortColumn.Size => x.SizeBytes.CompareTo(y.SizeBytes),
            ScanNodeSortColumn.Detail => string.Compare(x.Detail, y.Detail, StringComparison.OrdinalIgnoreCase),
            _ => string.Compare(x.DisplayName, y.DisplayName, StringComparison.OrdinalIgnoreCase)
        };
        if (result == 0 && _column != ScanNodeSortColumn.Name)
        {
            result = string.Compare(x.DisplayName, y.DisplayName, StringComparison.OrdinalIgnoreCase);
        }

        return _descending ? -result : result;
    }
}
