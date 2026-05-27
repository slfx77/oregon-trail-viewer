using System.Collections.ObjectModel;
using System.ComponentModel;
using System.Globalization;
using System.Runtime.CompilerServices;

namespace OregonTrailViewer.Core;

public sealed class ScanNode : INotifyPropertyChanged
{
    private bool? _isChecked = false;

    public ScanNode(NodeKind kind, string displayName, string filePath)
    {
        Kind = kind;
        DisplayName = displayName;
        FilePath = filePath;
    }

    public NodeKind Kind { get; }

    public string DisplayName { get; }

    public string FilePath { get; }

    public int? ResourceTypeId { get; init; }

    public int? ResourceNameId { get; init; }

    public string? ResourceNameString { get; init; }

    public long SizeBytes { get; init; }

    public int? BitmapWidth { get; init; }

    public int? BitmapHeight { get; init; }

    public StringTableLayout? StringTableLayout { get; init; }

    public string? FileNameSlug { get; init; }

    public string Detail { get; set; } = string.Empty;

    public ObservableCollection<ScanNode> Children { get; } = [];

    public ScanNode? Parent { get; internal set; }

    public bool? IsChecked
    {
        get => _isChecked;
        set
        {
            if (_isChecked == value) return;
            _isChecked = value;
            OnPropertyChanged();
        }
    }

    public bool IsConvertible => Kind is NodeKind.BitmapDescriptor
        or NodeKind.RawBitmap
        or NodeKind.StandardBitmap
        or NodeKind.Cursor
        or NodeKind.Icon
        or NodeKind.EmbeddedWav
        or NodeKind.StringTable
        or NodeKind.RcDataText
        or NodeKind.LooseBmp
        or NodeKind.LooseMid
        or NodeKind.LooseWav;

    public bool IsPreviewable => Kind is NodeKind.BitmapDescriptor
        or NodeKind.RawBitmap
        or NodeKind.StandardBitmap
        or NodeKind.Cursor
        or NodeKind.Icon
        or NodeKind.EmbeddedWav
        or NodeKind.LooseBmp
        or NodeKind.LooseWav
        or NodeKind.LooseMid
        or NodeKind.StringTable
        or NodeKind.RcDataText;

    public bool IsExpandable => Children.Count > 0;

    public bool IsCheckable => IsConvertible || Children.Count > 0;

    public string SizeDisplay => SizeBytes > 0 ? FormatSize(SizeBytes) : string.Empty;

    public event PropertyChangedEventHandler? PropertyChanged;

    private static string FormatSize(long bytes)
    {
        string[] units = ["B", "KB", "MB", "GB"];
        double size = bytes;
        var unit = 0;
        while (size >= 1024 && unit < units.Length - 1)
        {
            size /= 1024;
            unit++;
        }

        return size.ToString(unit == 0 ? "0" : "0.#", CultureInfo.InvariantCulture) + " " + units[unit];
    }

    public IEnumerable<ScanNode> Descendants()
    {
        foreach (var child in Children)
        {
            yield return child;
            foreach (var deeper in child.Descendants())
            {
                yield return deeper;
            }
        }
    }

    public void AddChild(ScanNode child)
    {
        child.Parent = this;
        Children.Add(child);
    }

    public void SetCheckedRecursive(bool state)
    {
        IsChecked = state;
        foreach (var child in Children)
        {
            child.SetCheckedRecursive(state);
        }
    }

    public void RecomputeAncestorCheckStates()
    {
        var parent = Parent;
        while (parent is not null)
        {
            parent.RecomputeCheckFromChildren();
            parent = parent.Parent;
        }
    }

    private void RecomputeCheckFromChildren()
    {
        if (Children.Count == 0) return;
        if (Children.All(c => c.IsChecked == true))
        {
            IsChecked = true;
            return;
        }

        if (Children.All(c => c.IsChecked == false))
        {
            IsChecked = false;
            return;
        }

        IsChecked = null;
    }

    private void OnPropertyChanged([CallerMemberName] string? propertyName = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
    }
}