using OregonTrailViewer.Core.Dls;

namespace OregonTrailViewer.Core;

public sealed class SoundFontCache
{
    private readonly string _cacheDirectory;
    private readonly string _dlsSource;
    private readonly object _sync = new();
    private string? _resolvedPath;

    public SoundFontCache(string cacheDirectory, string dlsSource)
    {
        ArgumentException.ThrowIfNullOrEmpty(cacheDirectory);
        ArgumentException.ThrowIfNullOrEmpty(dlsSource);
        _cacheDirectory = cacheDirectory;
        _dlsSource = dlsSource;
    }

    public static SoundFontCache DefaultInstance { get; } = new(
        Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),
            "OregonTrailViewer"),
        Path.Combine(
            Environment.GetFolderPath(Environment.SpecialFolder.System),
            "drivers",
            "gm.dls"));

    public string CachedSf2Path => Path.Combine(_cacheDirectory, "gm.sf2");

    public string MetaPath => CachedSf2Path + ".meta";

    public bool IsPrepared => File.Exists(CachedSf2Path) && MetaMatchesSource();

    public string GetOrCreate()
    {
        lock (_sync)
        {
            if (_resolvedPath is not null && File.Exists(_resolvedPath) && MetaMatchesSource())
            {
                return _resolvedPath;
            }

            if (!File.Exists(_dlsSource))
            {
                throw new FileNotFoundException(
                    $"Windows DLS soundfont not found at {_dlsSource}. MIDI → WAV requires Windows' built-in gm.dls.",
                    _dlsSource);
            }

            Directory.CreateDirectory(_cacheDirectory);

            if (File.Exists(CachedSf2Path) && MetaMatchesSource())
            {
                _resolvedPath = CachedSf2Path;
                return _resolvedPath;
            }

            ConvertDlsToSf2(_dlsSource, CachedSf2Path);
            WriteMeta();
            _resolvedPath = CachedSf2Path;
            return _resolvedPath;
        }
    }

    private bool MetaMatchesSource()
    {
        if (!File.Exists(MetaPath) || !File.Exists(_dlsSource)) return false;
        try
        {
            var stored = File.ReadAllText(MetaPath).Trim();
            var current = DescribeSource();
            return string.Equals(stored, current, StringComparison.Ordinal);
        }
        catch
        {
            return false;
        }
    }

    private void WriteMeta()
    {
        File.WriteAllText(MetaPath, DescribeSource());
    }

    private string DescribeSource()
    {
        var info = new FileInfo(_dlsSource);
        return $"{info.Length}|{info.LastWriteTimeUtc:o}";
    }

    private static void ConvertDlsToSf2(string dlsPath, string sf2Path)
    {
        var dls = DownloadableSounds.Load(dlsPath);
        var sf2Bytes = DlsToSf2Converter.Convert(dls);
        File.WriteAllBytes(sf2Path, sf2Bytes);
    }
}