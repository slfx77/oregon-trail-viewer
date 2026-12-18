namespace OregonTrailViewer;

/// <summary>A developer request to draw one page into a PNG while the window stays outside the desktop.</summary>
/// <param name="Path">The PNG to write.</param>
/// <param name="Page">The page: a route (converter, catalog, trail), a route and a Data tab such as catalog/Records, or settings.</param>
/// <param name="Width">The window content's width in device-independent pixels.</param>
/// <param name="Height">The window content's height.</param>
/// <param name="Wait">How long the page may fill before the picture is taken.</param>
internal sealed record PagePicture(string Path, string Page, int Width, int Height, TimeSpan Wait)
{
    private static readonly string[] Options = ["--picture", "--page", "--size", "--wait"];

    /// <summary>Reads <c>--picture file [--page name] [--size WxH] [--wait seconds]</c> (also <c>--page=name</c>), or returns null without <c>--picture</c>.</summary>
    /// <param name="args">The process arguments.</param>
    /// <returns>The request, or null for an ordinary start.</returns>
    internal static PagePicture? Parse(string[] args)
    {
        string? Value(string name)
        {
            if (Array.Find(args, a => a.StartsWith(name + "=", StringComparison.Ordinal)) is { } joined)
            {
                return joined[(name.Length + 1)..];
            }
            int at = Array.IndexOf(args, name);
            return at >= 0 && at + 1 < args.Length ? args[at + 1] : null;
        }

        if (Value("--picture") is not { } path)
        {
            return null;
        }
        var (width, height) = (1280, 861);
        if (Value("--size")?.Split('x') is [var w, var h] && int.TryParse(w, out int wide) && int.TryParse(h, out int high))
        {
            (width, height) = (wide, high);
        }
        double seconds = double.TryParse(Value("--wait"), System.Globalization.CultureInfo.InvariantCulture, out double wait) ? wait : 6;
        return new PagePicture(System.IO.Path.GetFullPath(path), Value("--page") ?? "converter", width, height, TimeSpan.FromSeconds(seconds));
    }

    /// <summary>The arguments that are not picture options or their values.</summary>
    /// <param name="args">The arguments after <c>--gui</c>.</param>
    /// <returns>The remaining arguments, in order.</returns>
    internal static string[] Sources(string[] args)
    {
        List<string> rest = [];
        for (int i = 0; i < args.Length; i++)
        {
            if (Array.IndexOf(Options, args[i]) >= 0)
            {
                i++;
            }
            else if (!Array.Exists(Options, option => args[i].StartsWith(option + "=", StringComparison.Ordinal)))
            {
                rest.Add(args[i]);
            }
        }
        return [.. rest];
    }
}
