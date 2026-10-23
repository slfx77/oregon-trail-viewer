// SPDX-License-Identifier: 0BSD
namespace OregonTrailViewer.Tests.Core;

/// <summary>Owns a tiny audit input and observes its one actual disposal before pathname replacement.</summary>
/// <param name="bytes">The independent original executable fixture.</param>
/// <param name="onDispose">Runs after the original input closes; it may inject a disposal failure.</param>
internal sealed class AuditInputTestStream(byte[] bytes, Action? onDispose = null) : MemoryStream(bytes, writable: false)
{
    /// <summary>Gets actual disposal calls, including an accidental repeated retirement.</summary>
    internal int DisposeCalls { get; private set; }

    /// <summary>Closes the owned source before observing replacement or a requested cleanup error.</summary>
    /// <param name="disposing">Whether managed retirement was requested.</param>
    protected override void Dispose(bool disposing)
    {
        if (disposing) DisposeCalls++;
        base.Dispose(disposing);
        if (disposing) onDispose?.Invoke();
    }
}
