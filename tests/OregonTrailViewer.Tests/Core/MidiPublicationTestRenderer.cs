// SPDX-License-Identifier: 0BSD
using MeltySynth;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Produces literal full-scale stereo samples while observing each real converter rendering block.</summary>
/// <param name="beforeRender">Optional synchronous cancellation or original-failure injection before filling this block.</param>
internal sealed class MidiPublicationTestRenderer(Action<int>? beforeRender = null) : IAudioRenderer
{
    /// <summary>Gets the exact block sizes requested by the production MIDI PCM adapter.</summary>
    internal List<int> Blocks { get; } = [];

    /// <summary>Records one actual request and fills channels with independently known quantization endpoints.</summary>
    /// <param name="left">The borrowed left-channel block.</param>
    /// <param name="right">The borrowed right-channel block of the same extent.</param>
    public void Render(Span<float> left, Span<float> right)
    {
        Blocks.Add(left.Length);
        beforeRender?.Invoke(left.Length);
        left.Fill(1);
        right.Fill(-1);
    }
}
