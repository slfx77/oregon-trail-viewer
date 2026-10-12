using Slfx77.Multitool.Core.Settings;

namespace OregonTrailViewer.Core;

/// <summary>Validates the application preferences shared by CLI and GUI.</summary>
internal static class ViewerPreferences
{
    public const string ApplicationId = "OregonTrailViewer";
    /// <summary>Validates changes before persisting them; omitted options only read the current preferences.</summary>
    internal static async Task<ApplicationPreferences> UpdateAsync(PreferencesStore store, string? theme, string? language,
        CancellationToken cancellationToken)
    {
        ThemeMode? parsedTheme = theme?.ToLowerInvariant() switch
        {
            null => null,
            "system" => ThemeMode.System,
            "light" => ThemeMode.Light,
            "dark" => ThemeMode.Dark,
            _ => throw new ArgumentException("Theme must be system, light, or dark.", nameof(theme))
        };
        var parsedLanguage = language?.ToLowerInvariant() switch
        {
            null => null,
            "system" => "",
            "en-us" => "en-US",
            _ => throw new ArgumentException("Language must be system or en-US.", nameof(language))
        };
        var value = await store.LoadAsync(cancellationToken);
        if (parsedTheme is { } mode) value = value with { Theme = mode };
        if (parsedLanguage is { } name) value = value with { Language = name };
        if (theme is not null || language is not null) await store.SaveAsync(value, cancellationToken);
        return value;
    }
}
