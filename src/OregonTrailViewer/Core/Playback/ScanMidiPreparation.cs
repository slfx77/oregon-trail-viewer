using Slfx77.Multitool.Core.Playback;

namespace OregonTrailViewer.Core.Playback;

/// <summary>Stages one bounded original MIDI file under the existing prepared-media ownership contract.</summary>
public static class ScanMidiPreparation
{
    /// <summary>Stages one original MIDI cursor as an independently owned immutable file for native playback.</summary>
    /// <param name="node">The exact current loose MIDI occurrence.</param>
    /// <param name="cancellationToken">Cancels the bounded copy and stale adoption.</param>
    /// <returns>An exclusive temporary input owner; unfinished cleanup uses ScanWavePreparation.RetirementDataKey.</returns>
    public static Task<PreparedMediaFile> PrepareAsync(ScanNode node, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(node);
        if (node.Kind != NodeKind.LooseMid) throw new NotSupportedException("The selected node is not a MIDI asset.");
        cancellationToken.ThrowIfCancellationRequested();
        var input = node.OpenLooseRead(cancellationToken);
        return ScanWavePreparation.PrepareLooseAsync(input, static (source, token) =>
        {
            if (source.Length > 16 * 1024 * 1024)
                throw new InvalidDataException("MIDI preview input exceeds the 16 MiB encoded-input limit.");
            return PreparedMediaFile.CreateAsync(source, ".mid", source.Length, cancellationToken: token);
        }, cancellationToken);
    }
}
