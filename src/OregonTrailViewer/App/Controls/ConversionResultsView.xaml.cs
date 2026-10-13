using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Controls;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.WinUI.Localization;
using Slfx77.Multitool.WinUI.Tables;
using DisplayLocalization = Slfx77.Multitool.WinUI.Localization.Localization;

namespace OregonTrailViewer;

/// <summary>Displays detached completed conversion results with shared native sorting, sizing and cell copying.</summary>
/// <remarks>
///     Use on the window's UI thread. Rows contain portable values only; this control never owns a
///     source, preview or conversion job. Source navigation does not clear the completed results.
/// </remarks>
public sealed partial class ConversionResultsView : UserControl, IDisposable
{
    private LocalizationController? _localization;
    private bool _disposed;

    /// <summary>Creates an initially hidden, collapsed result area without acquiring any source data.</summary>
    public ConversionResultsView()
    {
        InitializeComponent();
        ResultsList.ContainerContentChanging += OnContainerContentChanging;
    }

    /// <summary>Connects the retained native table to its window-owned localization controller once.</summary>
    /// <param name="localization">The borrowed controller for headers, status captions and accessible descriptions.</param>
    /// <exception cref="ArgumentNullException">The controller is null.</exception>
    /// <exception cref="InvalidOperationException">The control was already initialized.</exception>
    /// <exception cref="ObjectDisposedException">The control has retired.</exception>
    public void Initialize(LocalizationController localization)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(localization);
        if (_localization is not null)
            throw new InvalidOperationException("The conversion results view is already initialized.");
        _localization = localization;
        DisplayLocalization.SetContext(this, localization);
        DisplayLocalization.SetContext(TableHost, localization);
        localization.Bind(ResultsExpander, Expander.HeaderProperty, "Batch.Results");
        localization.Bind(ResultsExpander, AutomationProperties.NameProperty, "Batch.Results");
        localization.Bind(ResultsList, AutomationProperties.NameProperty, "Batch.Results");
        localization.Bind(IdentityHeader, ContentControl.ContentProperty, "Batch.Results.Column.Identity");
        localization.Bind(StatusHeader, ContentControl.ContentProperty, "Batch.Results.Column.Status");
        localization.Bind(OutputHeader, ContentControl.ContentProperty, "Batch.Results.Column.Output");
        localization.Bind(ErrorHeader, ContentControl.ContentProperty, "Batch.Results.Column.Error");
        FileTableBehavior.SetHeader(TableHost, ColumnHeader);
        FileTableBehavior.SetItemsView(TableHost, ResultsList);
        FileTableBehavior.SetIsEnabled(TableHost, true);
        FileTableBehavior.SetSource(TableHost, Array.Empty<ConversionResultRow>());
    }

    /// <summary>Publishes a copied result sequence while retaining original immutable row identities and table settings.</summary>
    /// <param name="results">Detached completed values, independent of any source lease or active preview.</param>
    /// <param name="sourceRoot">The original request's captured source root, preserved as raw display text.</param>
    /// <param name="outputRoot">The original request's captured output root, preserved as raw display text.</param>
    /// <remarks>Nonempty results reveal the area without changing the user's expanded or collapsed state.</remarks>
    /// <exception cref="ArgumentNullException">The result sequence or either captured root is null.</exception>
    /// <exception cref="ArgumentException">The result sequence contains a null row.</exception>
    /// <exception cref="InvalidOperationException">The control has not been initialized.</exception>
    /// <exception cref="ObjectDisposedException">The control has retired.</exception>
    public void SetResults(IReadOnlyList<ConversionResultRow> results, string sourceRoot, string outputRoot)
    {
        ObjectDisposedException.ThrowIf(_disposed, this);
        ArgumentNullException.ThrowIfNull(results);
        ArgumentNullException.ThrowIfNull(sourceRoot);
        ArgumentNullException.ThrowIfNull(outputRoot);
        if (_localization is null)
            throw new InvalidOperationException("Initialize the conversion results view before supplying results.");
        var rows = results.ToArray();
        if (rows.Any(row => row is null))
            throw new ArgumentException("Conversion result rows cannot be null.", nameof(results));
        FileTableBehavior.SetSource(TableHost, rows);
        _localization.Bind(ResultsExpander, Expander.HeaderProperty, "Batch.Results.Count", rows.Length);
        _localization.Bind(ResultsExpander, AutomationProperties.NameProperty, "Batch.Results.Count", rows.Length);
        _localization.Bind(ProvenanceText, TextBlock.TextProperty, "Batch.Results.SourceOutput", sourceRoot, outputRoot);
        _localization.Bind(ProvenanceText, ToolTipService.ToolTipProperty, "Batch.Results.SourceOutput", sourceRoot, outputRoot);
        _localization.Bind(ProvenanceText, AutomationProperties.NameProperty, "Batch.Results.SourceOutput", sourceRoot, outputRoot);
        Visibility = rows.Length == 0 ? Visibility.Collapsed : Visibility.Visible;
    }

    /// <summary>Releases displayed result values and hides the area without resetting column widths or sort order.</summary>
    /// <exception cref="InvalidOperationException">The control has not been initialized.</exception>
    /// <exception cref="ObjectDisposedException">The control has retired.</exception>
    public void Clear() => SetResults(Array.Empty<ConversionResultRow>(), string.Empty, string.Empty);

    /// <summary>Detaches native table handlers and releases result references without touching source or job ownership.</summary>
    public void Dispose()
    {
        if (_disposed) return;
        _disposed = true;
        ResultsList.ContainerContentChanging -= OnContainerContentChanging;
        if (_localization is not null) FileTableBehavior.SetIsEnabled(TableHost, false);
        ResultsList.ItemsSource = null;
        Visibility = Visibility.Collapsed;
        _localization = null;
    }

    /// <summary>Localizes realized status cells and full row descriptions without replacing immutable result objects.</summary>
    /// <param name="sender">The retained native result list.</param>
    /// <param name="args">The current original row or recycled container, including its binding phase.</param>
    private void OnContainerContentChanging(ListViewBase sender, ContainerContentChangingEventArgs args)
    {
        if (_disposed || _localization is null) return;
        var container = args.ItemContainer;
        if (args.InRecycleQueue || args.Item is not ConversionResultRow row)
        {
            _localization.SetRaw(container, ToolTipService.ToolTipProperty, null);
            _localization.SetRaw(container, AutomationProperties.NameProperty, string.Empty);
            return;
        }

        if (args.Phase == 0)
        {
            _localization.Bind(container, ToolTipService.ToolTipProperty, catalog => DescribeRow(catalog, row));
            _localization.Bind(container, AutomationProperties.NameProperty, catalog => DescribeRow(catalog, row));
            // The compiled template is available at the next native binding phase, including after recycling.
            args.RegisterUpdateCallback(OnContainerContentChanging);
        }
        else if (container.ContentTemplateRoot is Grid cells && cells.FindName("ResultStatus") is TextBlock status)
        {
            _localization.Bind(status, TextBlock.TextProperty, StatusKey(row.Success));
        }
    }

    /// <summary>Provides the display-only resource key for the original success flag.</summary>
    /// <param name="success">The unmodified result outcome used by shared sorting.</param>
    /// <returns>The resource key for the human-readable result caption.</returns>
    private static string StatusKey(bool success) => success ? "Batch.Results.Succeeded" : "Batch.Results.Failed";

    /// <summary>Exposes complete raw result values, including clipped paths and exact error text, with localized labels.</summary>
    /// <param name="catalog">The current window's immutable display catalog.</param>
    /// <param name="row">The detached original result whose values are never translated.</param>
    /// <returns>The accessible row name and tooltip, including relative path and every displayed column.</returns>
    private static string DescribeRow(IStringCatalog catalog, ConversionResultRow row) => string.Join(Environment.NewLine,
        $"{catalog.GetString("Batch.Results.Column.Identity")}: {row.Identity}",
        $"{catalog.GetString("Data.Property.RelativePath")}: {row.RelativePath}",
        $"{catalog.GetString("Batch.Results.Column.Status")}: {catalog.GetString(StatusKey(row.Success))}",
        $"{catalog.GetString("Batch.Results.Column.Output")}: {row.OutputPath}",
        $"{catalog.GetString("Batch.Results.Column.Error")}: {row.Message}");
}
