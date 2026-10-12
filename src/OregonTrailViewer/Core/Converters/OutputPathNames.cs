using System.Security.Cryptography;
using System.Text;

namespace OregonTrailViewer.Core.Converters;

internal static class OutputPathNames
{
    /// <summary>Produces a portable component that cannot be interpreted as a path or device name.</summary>
    public static string SafeSegment(string value)
    {
        var stem = value.Split('.')[0];
        var reserved = stem.Equals("CON", StringComparison.OrdinalIgnoreCase) || stem.Equals("PRN", StringComparison.OrdinalIgnoreCase)
            || stem.Equals("AUX", StringComparison.OrdinalIgnoreCase) || stem.Equals("NUL", StringComparison.OrdinalIgnoreCase)
            || (stem.Length == 4 && (stem.StartsWith("COM", StringComparison.OrdinalIgnoreCase) || stem.StartsWith("LPT", StringComparison.OrdinalIgnoreCase)) && stem[3] is >= '1' and <= '9');
        if (value.Length is > 0 and <= 72 && value is not "." and not ".." && !value.EndsWith('.') && !reserved
            && value.All(c => char.IsAsciiLetterOrDigit(c) || c is '.' or '-' or '_')) return value;
        var readable = new string(value.Take(72).Select(c => char.IsAsciiLetterOrDigit(c) || c is '.' or '-' or '_' ? c : '_').ToArray());
        return "asset-" + readable.TrimEnd('.') + "-" + Digest(value);
    }

    /// <summary>Distinguishes names from numeric resource IDs, including names unsafe as filenames.</summary>
    public static string ResourceKey(ScanNode node) => node.ResourceNameString is { } text
        ? SafeSegment(text) : $"{node.ResourceNameId:x4}";

    /// <summary>Retains the source directory hierarchy and distinguishes duplicate names and casing.</summary>
    public static string SourceDirectory(string root, string source)
    {
        var relative = Path.GetRelativePath(Path.GetFullPath(root), Path.GetFullPath(source));
        if (Path.IsPathRooted(relative) || relative == ".." || relative.StartsWith(".." + Path.DirectorySeparatorChar, StringComparison.Ordinal))
            throw new ArgumentException("Source is outside the opened root.", nameof(source));
        var parts = relative.Split([Path.DirectorySeparatorChar, Path.AltDirectorySeparatorChar], StringSplitOptions.RemoveEmptyEntries)
            .Select(SafeSegment).ToArray();
        parts[^1] += "-" + Digest(relative.Replace('\\', '/'));
        return Path.Combine(parts);
    }

    private static string Digest(string value) => Convert.ToHexString(SHA256.HashData(Encoding.UTF8.GetBytes(value)))[..16].ToLowerInvariant();

    public static string ContainerKey(string path)
    {
        var fileName = Path.GetFileName(path);
        if (string.IsNullOrEmpty(fileName))
        {
            fileName = Path.GetFileNameWithoutExtension(path);
        }

        if (string.IsNullOrEmpty(fileName))
        {
            fileName = "container";
        }

        foreach (var invalid in Path.GetInvalidFileNameChars())
        {
            fileName = fileName.Replace(invalid, '_');
        }

        return fileName;
    }
}
