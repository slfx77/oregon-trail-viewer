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

    /// <summary>The language variant selected by the scanner, or null for loose/NE assets.</summary>
    public ushort? ResourceLanguageId { get; internal set; }

    /// <summary>The source-session owner of this node's module, sibling resources or retained loose file.</summary>
    internal OregonResourceInputs? ResourceInputs { get; set; }

    /// <summary>The original occurrence represented by an Assets row with no conversion.</summary>
    internal AssetCatalogEntry? RawOriginal { get; set; }

    /// <summary>Opens the original module through its retained session, or the existing path-based compatibility route.</summary>
    /// <param name="cancellationToken">Cancels module admission without becoming part of its retained lifetime.</param>
    /// <returns>A caller-disposed module; retained-session facades do not release the original capture.</returns>
    internal IResourceContainer OpenResources(CancellationToken cancellationToken) => ResourceInputs is { } inputs
        ? inputs.Load(FilePath, ResourceLanguageId, cancellationToken)
        : ResourceContainer.Load(FilePath, ResourceLanguageId, cancellationToken);

    /// <summary>Opens a cursor over the retained loose input, or the original path for standalone callers.</summary>
    /// <param name="cancellationToken">Cancels cursor admission.</param>
    /// <returns>A caller-owned read-only stream with an independent position.</returns>
    internal Stream OpenLooseRead(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        return ResourceInputs is { } inputs ? inputs.OpenLooseRead(FilePath, cancellationToken)
            : new FileStream(FilePath, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
                FileOptions.Asynchronous | FileOptions.SequentialScan);
    }

    /// <summary>The complete resource identity used for loading and stable selection.</summary>
    public ResourceEntry? ResourceIdentity
    {
        get
        {
            if (RawOriginal?.Resource is { } original) return original;
            if (ResourceTypeId is not { } type || ResourceNameId is not { } name) return null;
            var resourceName = ResourceNameString is { } text ? ResourceId.FromName(text) : ResourceId.FromId((ushort)name);
            return new ResourceEntry(ResourceId.FromId((ushort)type), resourceName, ResourceLanguageId);
        }
    }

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

    public bool IsCheckable => IsConvertible || RawOriginal is not null || Children.Count > 0;

    public string SizeDisplay
    {
        get
        {
            var size = RawOriginal?.SizeBytes ?? SizeBytes;
            return size > 0 ? FormatSize(size) : string.Empty;
        }
    }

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

    /// <summary>Appends a child and records this node as its parent.</summary>
    /// <param name="child">The node to append to this node's children.</param>
    /// <exception cref="ArgumentNullException"><paramref name="child"/> is null.</exception>
    public void AddChild(ScanNode child)
    {
        ArgumentNullException.ThrowIfNull(child);
        child.Parent = this;
        Children.Add(child);
    }

    private void OnPropertyChanged([CallerMemberName] string? propertyName = null)
    {
        PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(propertyName));
    }
}
