// SPDX-License-Identifier: 0BSD

using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Media.Playback;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Composes existing optional codecs without taking playback or prepared-input ownership.</summary>
/// <remarks>Windows-first admission owns platform probing. The optional FFmpeg provider discovers installed
/// tools only when Shared invokes it after a clean unsupported-codec result. Explicit MIDI banks require the
/// application codec, because an ordinary file decoder cannot honor that selected interpretation.</remarks>
internal static class OregonAudioDecoderProviders
{
    /// <summary>Supplies optional installed FFmpeg decoding after Windows declines ordinary WAVE input.</summary>
    /// <param name="ffmpeg">Optional borrowed provider used instead of lazy installed-tool discovery.</param>
    /// <returns>The existing owning provider chain; construction performs no input or tool I/O.</returns>
    internal static DecodedMediaProviderChain ForWave(IMediaDecoderProvider? ffmpeg = null) =>
        new([ffmpeg ?? new FfmpegDecoderProvider()]);

    /// <summary>Places optional FFmpeg before application MIDI decoding unless a selected bank requires application interpretation.</summary>
    /// <param name="options">The immutable default or explicit SF2/DLS policy captured for this input.</param>
    /// <param name="ffmpeg">Optional borrowed provider used instead of lazy installed-tool discovery.</param>
    /// <param name="midi">Optional borrowed application provider; production creates one per prepared MIDI input.</param>
    /// <returns>The existing chain preserving explicit-bank selection, decline-only fallthrough and input retirement.</returns>
    /// <exception cref="ArgumentNullException">The options are null.</exception>
    internal static DecodedMediaProviderChain ForMidi(MidiRenderOptions options,
        IMediaDecoderProvider? ffmpeg = null, IMediaDecoderProvider? midi = null)
    {
        ArgumentNullException.ThrowIfNull(options);
        var application = midi ?? new OregonMidiDecoderProvider(options);
        if (options.SoundFontPath is not null || options.DlsPath is not null)
        {
            return new DecodedMediaProviderChain([application]);
        }
        return new DecodedMediaProviderChain([ffmpeg ?? new FfmpegDecoderProvider(), application]);
    }
}
