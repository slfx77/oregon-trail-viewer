using MeltySynth;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Dls;
using OregonTrailViewer.Core.Sf2;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Owns one privately parsed MIDI bank and the hashes of its captured original and SoundFont bytes.</summary>
/// <remarks>
/// Encoded capture uses Shared's bounded temporary snapshot and closes the original file before parsing.
/// Converted SoundFont bytes are written and hashed sequentially into a second temporary snapshot.
/// SoundFont parsing owns its decoded data; DLS sample payloads and conversion still allocate complete sample representations.
/// Consumers share the private bank between fresh synthesizers, never a synthesizer's mutable playback state.
/// </remarks>
internal sealed class MidiSoundBank
{
    private const long MaximumSoundFontBytes = (long)uint.MaxValue + 8;

    /// <summary>Retains parsed data after encoded inputs have been closed.</summary>
    /// <param name="bank">The private parsed SoundFont shared by independent synthesizers.</param>
    /// <param name="originalHash">The lowercase SHA-256 of the exact admitted file.</param>
    /// <param name="soundFontHash">The lowercase SHA-256 of the SoundFont passed to the parser.</param>
    /// <param name="isDls">Whether the admitted original required DLS conversion.</param>
    private MidiSoundBank(SoundFont bank, string originalHash, string soundFontHash, bool isDls)
    {
        Bank = bank;
        OriginalHash = originalHash;
        SoundFontHash = soundFontHash;
        IsDls = isDls;
    }

    /// <summary>Gets the privately owned bank for creating independent synthesis cursors.</summary>
    internal SoundFont Bank { get; }

    /// <summary>Gets the lowercase SHA-256 of the original captured SF2 or DLS bytes.</summary>
    internal string OriginalHash { get; }

    /// <summary>Gets the lowercase SHA-256 of the parsed original or converted SF2 bytes.</summary>
    internal string SoundFontHash { get; }

    /// <summary>Gets whether the caller explicitly selected a DLS bank.</summary>
    internal bool IsDls { get; }

    /// <summary>Preserves the existing mutually exclusive explicit-bank option contract.</summary>
    /// <param name="options">The caller's unchanged SF2, DLS or Windows-default selection.</param>
    /// <exception cref="ArgumentNullException">Options are null.</exception>
    /// <exception cref="ArgumentException">Both explicit bank paths were supplied.</exception>
    internal static void ValidateOptions(MidiRenderOptions options)
    {
        ArgumentNullException.ThrowIfNull(options);
        if (options.SoundFontPath is not null && options.DlsPath is not null)
            throw new ArgumentException("Specify either a SoundFont or a DLS bank, not both.", nameof(options));
    }

    /// <summary>Captures and parses one selected bank without retaining or reopening its original path.</summary>
    /// <param name="options">One explicit bank or the original Windows default policy.</param>
    /// <param name="maximumBytes">The caller's encoded-file admission limit, independent of decoded allocations.</param>
    /// <param name="cancellationToken">Cancels copying, conversion and parser reads, with checks around synchronous parsing.</param>
    /// <returns>Private parsed data and content hashes after encoded storage retires.</returns>
    /// <exception cref="ArgumentOutOfRangeException">The encoded-file limit is negative.</exception>
    /// <exception cref="InvalidOperationException">No bank was supplied outside Windows.</exception>
    /// <exception cref="OperationCanceledException">The caller canceled admission or parsing.</exception>
    /// <remarks>Independent cleanup failures retain their original owner under the existing resource/snapshot failure-data keys.</remarks>
    internal static MidiSoundBank Load(MidiRenderOptions options, long maximumBytes, CancellationToken cancellationToken)
    {
        ValidateOptions(options);
        ArgumentOutOfRangeException.ThrowIfNegative(maximumBytes);
        cancellationToken.ThrowIfCancellationRequested();
        var path = options.SoundFontPath ?? options.DlsPath;
        if (path is null)
        {
            if (!OperatingSystem.IsWindows())
                throw new InvalidOperationException("MIDI rendering requires --soundfont <bank.sf2> or --dls <bank.dls> on this platform.");
            path = SoundFontCache.DefaultInstance.GetOrCreate(cancellationToken);
        }
        cancellationToken.ThrowIfCancellationRequested();
        var snapshot = Capture(path, maximumBytes, cancellationToken);
        try
        {
            var result = Parse(snapshot, options.DlsPath is not null, cancellationToken);
            snapshot.Dispose();
            cancellationToken.ThrowIfCancellationRequested();
            return result;
        }
        catch (Exception failure)
        {
            ResourceContainer.RetireFailedInput(snapshot, failure);
            throw;
        }
    }

    /// <summary>Checks encoded chunk extents before invoking the allocating SoundFont parser on a borrowed input.</summary>
    /// <param name="source">A readable, seekable admitted bank, retained by its caller through parsing.</param>
    /// <param name="cancellationToken">Cancels validation and is checked around synchronous parsing.</param>
    /// <returns>The private decoded bank after all parser reads complete.</returns>
    /// <exception cref="InvalidDataException">The encoded structure or bank contents are invalid.</exception>
    /// <exception cref="OperationCanceledException">The caller cancels admission or parsing.</exception>
    /// <remarks>The input stays open. Validation reads only headers; the parser still owns decoded sample and record allocations.</remarks>
    internal static SoundFont ReadSoundFont(Stream source, CancellationToken cancellationToken)
    {
        Sf2InputValidation.Validate(source, cancellationToken);
        cancellationToken.ThrowIfCancellationRequested();
        var bank = new SoundFont(source);
        cancellationToken.ThrowIfCancellationRequested();
        return bank;
    }

    /// <summary>Copies one read-shared handle and closes it before any bank parser can run.</summary>
    /// <param name="path">The selected original SF2, DLS or resolved default SF2 path.</param>
    /// <param name="maximumBytes">The maximum encoded input size accepted by the caller.</param>
    /// <param name="token">Cancellation checked by Shared during bounded copying.</param>
    /// <returns>The independent seekable snapshot after the original handle closes.</returns>
    private static SeekableInputSnapshot Capture(string path, long maximumBytes, CancellationToken token)
    {
        token.ThrowIfCancellationRequested();
        var input = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read, 65536, FileOptions.SequentialScan);
        SeekableInputSnapshot? snapshot = null;
        try
        {
            if (input.Length > maximumBytes)
                throw new InvalidDataException($"MIDI preview input exceeds the {maximumBytes} byte encoded-input limit.");
            snapshot = SeekableInputSnapshot.Create(input, maximumBytes, token);
            input.Dispose();
            return snapshot;
        }
        catch (Exception failure)
        {
            ResourceContainer.RetireFailedInput(input, failure);
            if (snapshot is not null) RetireFailedSnapshot(snapshot, failure);
            throw;
        }
    }

    /// <summary>Parses captured SF2 directly or converts the original DLS model into a generated snapshot once.</summary>
    /// <param name="snapshot">The private original bytes, retained until this method finishes.</param>
    /// <param name="isDls">Whether the existing DLS-to-SF2 conversion is required.</param>
    /// <param name="token">Cancellation for borrowed reads, conversion writes and synchronous parser boundaries.</param>
    /// <returns>A parsed bank with original and derived content fingerprints.</returns>
    private static MidiSoundBank Parse(SeekableInputSnapshot snapshot, bool isDls, CancellationToken token)
    {
        using var source = new BorrowedReadOnlyRangeStream(snapshot.Stream, 0, snapshot.Length, token);
        if (!isDls)
        {
            var bank = ReadSoundFont(source, token);
            return new MidiSoundBank(bank, snapshot.Sha256, snapshot.Sha256, false);
        }
        var dls = DownloadableSounds.Parse(source, token);
        token.ThrowIfCancellationRequested();
        var converted = SeekableInputSnapshot.CreateGenerated(
            (output, writeToken) => DlsToSf2Converter.Convert(dls, output, writeToken), MaximumSoundFontBytes, token);
        try
        {
            SoundFont convertedBank;
            using (var soundFontSource = new BorrowedReadOnlyRangeStream(converted.Stream, 0, converted.Length, token))
            {
                convertedBank = ReadSoundFont(soundFontSource, token);
            }
            converted.Dispose();
            token.ThrowIfCancellationRequested();
            return new MidiSoundBank(convertedBank, snapshot.Sha256, converted.Sha256, true);
        }
        catch (Exception failure)
        {
            RetireFailedSnapshot(converted, failure);
            throw;
        }
    }

    /// <summary>Retires an additional snapshot without hiding the primary failure or an original input's failed owner.</summary>
    /// <param name="snapshot">The snapshot whose creation or consumption failed.</param>
    /// <param name="failure">The original failure, retaining cleanup diagnostics under Shared's separate snapshot keys.</param>
    private static void RetireFailedSnapshot(SeekableInputSnapshot snapshot, Exception failure)
    {
        try { snapshot.Dispose(); }
        catch (Exception cleanup)
        {
            failure.Data["SeekableInputSnapshot.InputCleanupFailure"] = cleanup;
            failure.Data["SeekableInputSnapshot.InputRetirement"] = snapshot;
        }
    }
}
