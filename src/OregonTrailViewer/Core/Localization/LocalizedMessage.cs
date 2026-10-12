using Slfx77.Multitool.Core.Localization;

namespace OregonTrailViewer.Core.Localization;

/// <summary>Retains a display message's key and arguments so an existing view can render another language.</summary>
public sealed class LocalizedMessage
{
    private readonly string? _key;
    private readonly string _literal;
    private readonly object?[] _arguments;

    /// <summary>Stores an owned argument array or a literal source value without formatting it eagerly.</summary>
    private LocalizedMessage(string? key, string literal, object?[] arguments)
    {
        _key = key;
        _literal = literal;
        _arguments = arguments;
    }

    /// <summary>Captures a resource key and copies its argument slots for subsequent display refreshes.</summary>
    /// <param name="key">The nonempty application resource key.</param>
    /// <param name="arguments">Immutable values such as counts, paths and error messages; the array is copied.</param>
    /// <returns>A message that can be formatted with successive display catalogs.</returns>
    public static LocalizedMessage FromKey(string key, params object?[] arguments)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(key);
        ArgumentNullException.ThrowIfNull(arguments);
        return new LocalizedMessage(key, string.Empty, (object?[])arguments.Clone());
    }

    /// <summary>Retains source text such as an asset name or identifier without translating or expanding it.</summary>
    /// <param name="text">The exact source value, including an empty value used to clear a label.</param>
    /// <returns>A literal display message.</returns>
    public static LocalizedMessage FromText(string text)
    {
        ArgumentNullException.ThrowIfNull(text);
        return new LocalizedMessage(null, text, []);
    }

    /// <summary>Renders a keyed message through the selected catalog or returns its exact literal source value.</summary>
    /// <param name="catalog">The active display catalog; it never supplies machine identifiers.</param>
    /// <returns>The current localized message or unchanged literal.</returns>
    public string Render(IStringCatalog catalog)
    {
        ArgumentNullException.ThrowIfNull(catalog);
        return _key is null ? _literal : catalog.Format(_key, _arguments);
    }
}
