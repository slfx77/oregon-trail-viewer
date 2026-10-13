using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Audio;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Supplies the selected Oregon Trail MIDI bank to Shared's native playback and independent waveform cursors.</summary>
/// <remarks>One provider belongs to one immutable prepared input and bank choice. It owns no player or playback clock.</remarks>
public sealed class OregonMidiDecoderProvider : IMediaDecoderProvider
{
    private readonly MidiRenderOptions _options;
    private readonly Func<string, MidiRenderOptions, CancellationToken, Task<MidiSynthesisInput>> _prepare;
    private readonly object _sync = new();
    private string? _preparedPath;
    private Task<MidiSynthesisInput>? _content;
    private CancellationToken _contentToken;

    /// <summary>Captures one bank policy without loading or converting audio before the platform declines.</summary>
    /// <param name="options">An explicit SF2/DLS bank or the established Windows bank default.</param>
    public OregonMidiDecoderProvider(MidiRenderOptions options) : this(options, MidiSynthesisInput.LoadAsync)
    {
    }

    /// <summary>Captures a preparation boundary while retaining the same per-input caching and cancellation policy.</summary>
    /// <param name="options">The bank policy, copied by immutable record value.</param>
    /// <param name="prepare">An awaited factory that drains canceled preparation before returning.</param>
    internal OregonMidiDecoderProvider(MidiRenderOptions options,
        Func<string, MidiRenderOptions, CancellationToken, Task<MidiSynthesisInput>> prepare)
    {
        ArgumentNullException.ThrowIfNull(options);
        ArgumentNullException.ThrowIfNull(prepare);
        if (options.SoundFontPath is not null && options.DlsPath is not null)
            throw new ArgumentException("Specify either a SoundFont or a DLS bank, not both.", nameof(options));
        _options = options;
        _prepare = prepare;
    }

    /// <summary>The invariant application codec registration identifier.</summary>
    public string Id => "otv.midi.meltysynth";

    /// <summary>Opens an independently positioned cursor over the first admitted immutable input and bank snapshot.</summary>
    /// <param name="input">The caller-owned immutable MIDI and original source occurrence.</param>
    /// <param name="cancellationToken">Cancels parsing, synthesizer allocation or source admission.</param>
    /// <returns>A bounded replay-seekable audio decoder; unrelated file types are declined.</returns>
    /// <exception cref="InvalidOperationException">The provider is reused for a different prepared input.</exception>
    public async ValueTask<IDecodedMediaDecoder?> TryOpenAsync(MediaDecoderInput input,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        if (!string.Equals(Path.GetExtension(input.OriginalFileName), ".mid", StringComparison.OrdinalIgnoreCase) &&
            !string.Equals(Path.GetExtension(input.OriginalFileName), ".midi", StringComparison.OrdinalIgnoreCase)) return null;
        var content = await PrepareAsync(input.PreparedPath, cancellationToken).ConfigureAwait(false);
        cancellationToken.ThrowIfCancellationRequested();
        var source = await ReplayAudioSource.OpenAsync(content.OpenSourceAsync, cancellationToken).ConfigureAwait(false);
        try { return new PcmDecodedMediaDecoder(source, "midi-audio", "MeltySynth-2.4.1/SF2"); }
        catch { await source.DisposeAsync().ConfigureAwait(false); throw; }
    }

    /// <summary>Shares successful parsing while allowing a new caller to recover after canceled initial preparation.</summary>
    /// <param name="path">The single immutable input assigned to this provider.</param>
    /// <param name="token">The current opening request; a different canceled opener cannot poison this caller.</param>
    /// <returns>Completed parsed content, retaining all pending parsing until it drains.</returns>
    private async Task<MidiSynthesisInput> PrepareAsync(string path, CancellationToken token)
    {
        while (true)
        {
            token.ThrowIfCancellationRequested();
            Task<MidiSynthesisInput> preparation;
            CancellationToken preparationToken;
            lock (_sync)
            {
                if (_preparedPath is not null && !string.Equals(_preparedPath, path, StringComparison.Ordinal))
                    throw new InvalidOperationException("A MIDI provider cannot change its admitted input.");
                _preparedPath = path;
                if (_content is null)
                {
                    _contentToken = token;
                    _content = _prepare(path, _options, token);
                }
                preparation = _content;
                preparationToken = _contentToken;
            }
            try { return await preparation.ConfigureAwait(false); }
            catch (OperationCanceledException) when (preparation.IsCanceled)
            {
                lock (_sync)
                {
                    if (ReferenceEquals(_content, preparation)) _content = null;
                }
                token.ThrowIfCancellationRequested();
                if (!preparationToken.IsCancellationRequested) throw;
                // A sibling's canceled opening has drained. This still-active request can prepare independently.
            }
        }
    }
}
