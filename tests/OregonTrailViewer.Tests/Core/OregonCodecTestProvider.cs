// SPDX-License-Identifier: 0BSD

using Slfx77.Multitool.Core.Media;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Observes actual Shared provider-chain calls while supplying a controlled decoder or original failure.</summary>
/// <param name="id">The stable provider identity registered in the actual chain.</param>
/// <param name="open">The awaited provider boundary; no process or filesystem is substituted elsewhere.</param>
internal sealed class OregonCodecTestProvider(string id,
    Func<MediaDecoderInput, CancellationToken, ValueTask<IDecodedMediaDecoder?>> open) : IMediaDecoderProvider
{
    /// <summary>Gets the exact chain identity, independent of captions or source names.</summary>
    public string Id => id;

    /// <summary>Gets the number of provider calls, including an opening that throws.</summary>
    internal int OpenCount { get; private set; }

    /// <summary>Gets the original immutable input passed to the last opening.</summary>
    internal MediaDecoderInput? LastInput { get; private set; }

    /// <summary>Gets the original cancellation token passed to the last opening.</summary>
    internal CancellationToken LastToken { get; private set; }

    /// <summary>Forwards the exact original input and token without interpreting or owning them.</summary>
    /// <param name="input">The existing prepared-input context retained by Shared.</param>
    /// <param name="cancellationToken">The caller's exact opening token.</param>
    /// <returns>The controlled decoder or explicit null decline; original errors escape unchanged.</returns>
    public ValueTask<IDecodedMediaDecoder?> TryOpenAsync(MediaDecoderInput input,
        CancellationToken cancellationToken = default)
    {
        OpenCount++;
        LastInput = input;
        LastToken = cancellationToken;
        return open(input, cancellationToken);
    }
}
