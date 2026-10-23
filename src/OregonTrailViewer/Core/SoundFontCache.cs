using OregonTrailViewer.Core.Dls;
using Slfx77.Multitool.Core.Operations;

namespace OregonTrailViewer.Core;

/// <summary>Reuses the Windows default bank by source length and timestamp, publishing only complete generated SF2 files.</summary>
public sealed class SoundFontCache
{
    private readonly string _cacheDirectory;
    private readonly string _dlsSource;
    private const int AdmissionWaitMilliseconds = 50;
    private readonly object _sync;
    private string? _resolvedPath;

    /// <summary>Configures the existing disk cache and its original DLS source.</summary>
    /// <param name="cacheDirectory">Directory containing gm.sf2 and its metadata file.</param>
    /// <param name="dlsSource">The Windows bank or an explicitly supplied DLS source.</param>
    public SoundFontCache(string cacheDirectory, string dlsSource)
        : this(cacheDirectory, dlsSource, new object())
    {
    }

    /// <summary>Uses the supplied monitor for deterministic admission without owning another disposable resource.</summary>
    /// <param name="cacheDirectory">Directory containing gm.sf2 and its metadata file.</param>
    /// <param name="dlsSource">The Windows bank or an explicitly supplied DLS source.</param>
    /// <param name="sync">The existing per-instance admission monitor.</param>
    internal SoundFontCache(string cacheDirectory, string dlsSource, object sync)
    {
        ArgumentException.ThrowIfNullOrEmpty(cacheDirectory);
        ArgumentException.ThrowIfNullOrEmpty(dlsSource);
        ArgumentNullException.ThrowIfNull(sync);
        _cacheDirectory = cacheDirectory;
        _dlsSource = dlsSource;
        _sync = sync;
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

    /// <summary>Returns the current cache path, generating the bank when its source fingerprint changes.</summary>
    /// <returns>The complete cached SoundFont path.</returns>
    public string GetOrCreate() => GetOrCreate(CancellationToken.None);

    /// <summary>Returns or generates the bank with cancellation before complete SF2 publication.</summary>
    /// <param name="cancellationToken">Cancels admission waiting, input reads, parsing and staged conversion.</param>
    /// <returns>The complete cached SoundFont path after its metadata is written.</returns>
    /// <exception cref="FileNotFoundException">The original DLS source is unavailable.</exception>
    /// <exception cref="OperationCanceledException">Cancellation is observed before publication or returning a cached hit.</exception>
    /// <remarks>
    /// Admission waits synchronously in bounded intervals, checking cancellation between attempts and after acquisition.
    /// After publication, metadata and in-memory state finish without another cancellation boundary.
    /// SF2 and metadata are separate files, not one transaction.
    /// </remarks>
    public string GetOrCreate(CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var entered = false;
        try
        {
            while (!entered)
            {
                cancellationToken.ThrowIfCancellationRequested();
                Monitor.TryEnter(_sync, AdmissionWaitMilliseconds, ref entered);
            }

            cancellationToken.ThrowIfCancellationRequested();
            if (_resolvedPath is not null && File.Exists(_resolvedPath) && MetaMatchesSource())
            {
                cancellationToken.ThrowIfCancellationRequested();
                return _resolvedPath;
            }

            if (!File.Exists(_dlsSource))
            {
                throw new FileNotFoundException(
                    $"Windows DLS soundfont not found at {_dlsSource}. MIDI → WAV requires Windows' built-in gm.dls.",
                    _dlsSource);
            }

            cancellationToken.ThrowIfCancellationRequested();
            Directory.CreateDirectory(_cacheDirectory);

            if (File.Exists(CachedSf2Path) && MetaMatchesSource())
            {
                cancellationToken.ThrowIfCancellationRequested();
                _resolvedPath = CachedSf2Path;
                return _resolvedPath;
            }

            ConvertDlsToSf2(_dlsSource, CachedSf2Path, cancellationToken);
            WriteMeta();
            _resolvedPath = CachedSf2Path;
            return _resolvedPath;
        }
        finally
        {
            if (entered)
            {
                Monitor.Exit(_sync);
            }
        }
    }

    /// <summary>Compares the existing length/timestamp fingerprint, treating unreadable metadata as a cache miss.</summary>
    /// <returns>Whether both files exist and their stored source description matches.</returns>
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

    /// <summary>Records the existing fingerprint after publishing the complete SoundFont.</summary>
    private void WriteMeta()
    {
        File.WriteAllText(MetaPath, DescribeSource());
    }

    /// <summary>Formats the original length and UTC write-time fingerprint without changing its on-disk schema.</summary>
    /// <returns>The existing pipe-separated source description.</returns>
    private string DescribeSource()
    {
        var info = new FileInfo(_dlsSource);
        return $"{info.Length}|{info.LastWriteTimeUtc:o}";
    }

    /// <summary>Parses one DLS input and streams its conversion into Shared's sibling temporary before replacement.</summary>
    /// <param name="dlsPath">The existing source path, opened once with read sharing and closed before output admission.</param>
    /// <param name="sf2Path">Destination replaced only after generation and flushing finish.</param>
    /// <param name="cancellationToken">Cancels source reading, parsing, conversion and prepublication work.</param>
    private static void ConvertDlsToSf2(string dlsPath, string sf2Path, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        DownloadableSounds dls;
        using (var input = new FileStream(dlsPath, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
                   FileOptions.SequentialScan))
        {
            dls = DownloadableSounds.Parse(input, cancellationToken);
        }
        cancellationToken.ThrowIfCancellationRequested();
        StagedStreamExport.WriteGeneratedAsync(sf2Path, (output, token) =>
        {
            DlsToSf2Converter.Convert(dls, output, token);
            return Task.CompletedTask;
        }, overwrite: true, cancellationToken: cancellationToken).GetAwaiter().GetResult();
    }
}
