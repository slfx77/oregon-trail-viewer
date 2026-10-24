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
    public string GetOrCreate(CancellationToken cancellationToken) =>
        GetOrCreate(DlsToSf2Converter.Convert, cancellationToken);

    /// <summary>Uses the same cache path with a borrowed converter for deterministic source-publication admission.</summary>
    /// <param name="writeBank">Writes the captured DLS model into the borrowed Shared stage without retaining or closing it.</param>
    /// <param name="cancellationToken">Cancels admission, source parsing, generation and final prepublication work.</param>
    /// <returns>The complete cached SoundFont path after its captured source description is written.</returns>
    internal string GetOrCreate(Action<DownloadableSounds, Stream, CancellationToken> writeBank,
        CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(writeBank);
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

            var sourceDescription = ConvertDlsToSf2(_dlsSource, CachedSf2Path, writeBank, cancellationToken);
            WriteMeta(sourceDescription);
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
            var current = DescribeSource(_dlsSource);
            return string.Equals(stored, current, StringComparison.Ordinal);
        }
        catch
        {
            return false;
        }
    }

    /// <summary>Records the captured original-source fingerprint after publishing its complete SoundFont.</summary>
    /// <param name="sourceDescription">The length and UTC write time captured from the parsed original handle.</param>
    private void WriteMeta(string sourceDescription)
    {
        File.WriteAllText(MetaPath, sourceDescription);
    }

    /// <summary>Formats the current pathname fingerprint in the unchanged on-disk schema.</summary>
    /// <param name="sourcePath">The pathname checked for a cache hit or immediately before publication.</param>
    /// <returns>The existing pipe-separated length and UTC write time.</returns>
    private static string DescribeSource(string sourcePath)
    {
        var info = new FileInfo(sourcePath);
        return $"{info.Length}|{info.LastWriteTimeUtc:o}";
    }

    /// <summary>Captures the same fingerprint from the opened original rather than a replaceable pathname.</summary>
    /// <param name="source">The borrowed original DLS cursor, still open during parsing.</param>
    /// <returns>The original handle's pipe-separated length and UTC write time.</returns>
    private static string DescribeSource(FileStream source) =>
        $"{source.Length}|{File.GetLastWriteTimeUtc(source.SafeFileHandle):o}";

    /// <summary>Refuses a known source-fingerprint change before publishing the generated bank.</summary>
    /// <param name="expected">The original handle's captured description.</param>
    /// <param name="actual">The handle or pathname description observed at the checked boundary.</param>
    /// <exception cref="IOException">The existing length/write-time fingerprint changed.</exception>
    private static void RefuseSourceChange(string expected, string actual)
    {
        if (!string.Equals(expected, actual, StringComparison.Ordinal))
        {
            throw new IOException("The DLS source changed during SoundFont preparation.");
        }
    }

    /// <summary>Parses one original DLS and streams its bank into Shared's stage with source validation before replacement.</summary>
    /// <param name="dlsPath">The source opened once with read sharing and closed before output admission.</param>
    /// <param name="sf2Path">Destination replaced only after generation, closure and source validation finish.</param>
    /// <param name="writeBank">The converter borrowing the captured model and Shared output stream.</param>
    /// <param name="cancellationToken">Cancels source reading, parsing, conversion and prepublication work.</param>
    /// <returns>The parsed original handle's description, retained for the subsequent metadata write.</returns>
    private static string ConvertDlsToSf2(string dlsPath, string sf2Path,
        Action<DownloadableSounds, Stream, CancellationToken> writeBank, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        DownloadableSounds dls;
        string sourceDescription;
        using (var input = new FileStream(dlsPath, FileMode.Open, FileAccess.Read, FileShare.Read, 65536,
                   FileOptions.SequentialScan))
        {
            sourceDescription = DescribeSource(input);
            dls = DownloadableSounds.Parse(input, cancellationToken);
            RefuseSourceChange(sourceDescription, DescribeSource(input));
        }
        cancellationToken.ThrowIfCancellationRequested();
        StagedStreamExport.WriteGeneratedAsync(sf2Path, (output, token) =>
        {
            writeBank(dls, output, token);
            return Task.CompletedTask;
        }, overwrite: true,
            validateBeforePublish: () => RefuseSourceChange(sourceDescription, DescribeSource(dlsPath)),
            cancellationToken: cancellationToken).GetAwaiter().GetResult();
        return sourceDescription;
    }
}
