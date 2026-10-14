using System.Buffers.Binary;
using Slfx77.Multitool.Core.IO;

namespace OregonTrailViewer.Core;

/// <summary>
///     Factory that detects a binary's resource-container format and dispatches
///     to the appropriate managed loader. Metadata is read through bounded cursors;
///     referenced resource payloads are captured independently of the original file.
/// </summary>
public static class ResourceContainer
{
    /// <summary>The failure-data key retaining a failed cleanup diagnostic without replacing the original error.</summary>
    public const string InputCleanupFailureDataKey = "ResourceContainer.InputCleanupFailure";

    /// <summary>The failure-data key retaining an unfinished input owner for explicit cleanup retry.</summary>
    public const string InputRetirementDataKey = "ResourceContainer.InputRetirement";

    /// <summary>Detects and captures a resource module with its existing optional language preference.</summary>
    /// <param name="path">The original PE or NE file.</param>
    /// <param name="languageId">The preferred language for references that omit an explicit variant.</param>
    /// <returns>A caller-owned module independent of subsequent original-file changes.</returns>
    public static IResourceContainer Load(string path, ushort? languageId = null) => Load(path, languageId, default);

    /// <summary>Detects and captures a module under the caller's cancellation token.</summary>
    /// <param name="path">The original PE or NE file.</param>
    /// <param name="cancellationToken">Cancels format admission, metadata parsing, and payload capture.</param>
    /// <returns>A caller-owned module using the existing default language resolution.</returns>
    public static IResourceContainer Load(string path, CancellationToken cancellationToken) =>
        Load(path, null, cancellationToken);

    /// <summary>Captures a module and optionally applies the existing language preference before returning ownership.</summary>
    /// <param name="path">The original PE or NE file.</param>
    /// <param name="languageId">The preferred language for references that omit an explicit variant.</param>
    /// <param name="cancellationToken">The unchanged format, metadata, and payload preparation token.</param>
    /// <returns>A caller-owned captured module.</returns>
    public static IResourceContainer Load(string path, ushort? languageId, CancellationToken cancellationToken) =>
        Load(path, languageId, null, cancellationToken);

    /// <summary>Captures a complete module using an optional aggregate retained-resource memory allowance.</summary>
    /// <param name="path">The original PE or NE file.</param>
    /// <param name="languageId">The existing preferred language for related resource references.</param>
    /// <param name="budget">The source-session payload allowance, or null for the public per-store default.</param>
    /// <param name="cancellationToken">The unchanged format, metadata, and payload capture token.</param>
    /// <returns>A caller-owned captured module with its reservation retired alongside the payload store.</returns>
    internal static IResourceContainer Load(string path, ushort? languageId, ResourceCaptureBudget? budget,
        CancellationToken cancellationToken)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var format = DetectFormat(path, cancellationToken)
            ?? throw new InvalidOperationException(
                $"'{path}' is not a recognised PE or NE binary");
        IResourceContainer source = format switch
        {
            ContainerFormat.Pe => PeResources.Load(path, budget, cancellationToken),
            ContainerFormat.Ne => NeResources.Load(path, budget, cancellationToken),
            _ => throw new InvalidOperationException($"Unsupported container format {format}")
        };
        try
        {
            cancellationToken.ThrowIfCancellationRequested();
            if (languageId is { } language) source = new LanguageResourceContainer(source, language, true);
            cancellationToken.ThrowIfCancellationRequested();
            return source;
        }
        catch (Exception failure)
        {
            RetireFailedInput(source, failure);
            throw;
        }
    }

    /// <summary>Validates module metadata and captures only the selected resource in an independently owned stream.</summary>
    /// <param name="path">The original PE or NE file.</param>
    /// <param name="entry">The exact original resource identity, including any explicit language.</param>
    /// <param name="cancellationToken">Cancels preparation and cursor admission; reads accept their own tokens.</param>
    /// <returns>A caller-owned stream retaining its selected payload until ordered disposal succeeds.</returns>
    /// <remarks>
    /// Unselected payloads are not read. Metadata and selected extents retain their existing validation rules.
    /// Failed admission cleanup retains its diagnostic and owner under the declared input failure-data keys.
    /// </remarks>
    public static Stream OpenRead(string path, ResourceEntry entry, CancellationToken cancellationToken = default)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        var format = DetectFormat(path, cancellationToken)
            ?? throw new InvalidOperationException($"'{path}' is not a recognised PE or NE binary");
        Stream? captured = null;
        try
        {
            using (var input = File.OpenRead(path))
            {
                captured = format switch
                {
                    ContainerFormat.Pe => PeResources.PeModule.OpenRead(input, entry, cancellationToken),
                    ContainerFormat.Ne => NeResources.NeModule.OpenRead(input, path, entry, cancellationToken),
                    _ => throw new InvalidOperationException($"Unsupported container format {format}")
                };
            }
            cancellationToken.ThrowIfCancellationRequested();
            return captured;
        }
        catch (Exception failure)
        {
            if (captured is not null)
            {
                RetireFailedInput(captured, failure);
            }
            throw;
        }
    }

    /// <summary>Transfers a captured resource module to a cursor-first owner without retaining the original input.</summary>
    /// <param name="module">The captured module whose ownership is transferred even if cursor admission fails.</param>
    /// <param name="entry">The resource identity resolved during capture.</param>
    /// <param name="cancellationToken">Cancels cursor admission and final publication.</param>
    /// <returns>An independent stream that retires its cursor before the captured payload owner.</returns>
    internal static Stream OpenCaptured(IResourceContainer module, ResourceEntry entry, CancellationToken cancellationToken)
    {
        IDisposable owner = module;
        try
        {
            var cursor = module.OpenResourceRead(entry, cancellationToken);
            var stream = new OwnedReadStream(cursor, module);
            owner = stream;
            cancellationToken.ThrowIfCancellationRequested();
            return stream;
        }
        catch (Exception failure)
        {
            RetireFailedInput(owner, failure);
            throw;
        }
    }

    /// <summary>Attempts synchronous retirement without hiding the original preparation or cancellation failure.</summary>
    /// <param name="owner">The current cursor or module owner, retained on cleanup failure.</param>
    /// <param name="failure">The original exception that remains authoritative.</param>
    internal static void RetireFailedInput(IDisposable owner, Exception failure)
    {
        try { owner.Dispose(); }
        catch (Exception cleanup)
        {
            failure.Data[InputCleanupFailureDataKey] = cleanup;
            failure.Data[InputRetirementDataKey] = owner;
        }
    }

    /// <summary>Identifies preparation failures that still retain input owners and must not be treated as malformed data.</summary>
    /// <param name="error">The original failure or an exception wrapping an input-retirement failure.</param>
    /// <returns>Whether this failure or a nested failure retains a declared resource or snapshot owner.</returns>
    internal static bool HasPendingRetirement(Exception error)
    {
        ArgumentNullException.ThrowIfNull(error);
        if (error.Data[InputRetirementDataKey] is IDisposable or IAsyncDisposable ||
            error.Data["SeekableInputSnapshot.InputRetirement"] is IDisposable or IAsyncDisposable)
            return true;
        if (error is AggregateException aggregate)
            return aggregate.InnerExceptions.Any(HasPendingRetirement);
        return error.InnerException is { } inner && HasPendingRetirement(inner);
    }

    /// <summary>Detects an executable signature without capturing its resource payloads.</summary>
    /// <param name="path">The original module path.</param>
    /// <returns>The recognized format, or null when the existing probe cannot recognize or read it.</returns>
    public static ContainerFormat? DetectFormat(string path)
    {
        ArgumentException.ThrowIfNullOrEmpty(path);
        try
        {
            using var stream = File.OpenRead(path);
            Span<byte> dos = stackalloc byte[2];
            if (stream.Read(dos) != 2 || dos[0] != (byte)'M' || dos[1] != (byte)'Z')
            {
                return null;
            }

            if (stream.Length < 0x40) return null;
            stream.Position = 0x3C;
            Span<byte> lfanewBytes = stackalloc byte[4];
            if (stream.Read(lfanewBytes) != 4) return null;
            var lfanew = BinaryPrimitives.ReadInt32LittleEndian(lfanewBytes);
            if (lfanew <= 0 || lfanew + 2 > stream.Length) return null;

            stream.Position = lfanew;
            Span<byte> sig = stackalloc byte[4];
            var read = stream.Read(sig);
            if (read >= 4 && sig[0] == (byte)'P' && sig[1] == (byte)'E' && sig[2] == 0 && sig[3] == 0)
            {
                return ContainerFormat.Pe;
            }

            if (read >= 2 && sig[0] == (byte)'N' && sig[1] == (byte)'E')
            {
                return ContainerFormat.Ne;
            }

            return null;
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Checks cancellation around the existing bounded format probe without swallowing the caller's token.</summary>
    /// <param name="path">The original module path.</param>
    /// <param name="cancellationToken">Cancels admission before parsing begins.</param>
    /// <returns>The recognized format, or null for the existing unrecognized/read-failure cases.</returns>
    public static ContainerFormat? DetectFormat(string path, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var format = DetectFormat(path);
        cancellationToken.ThrowIfCancellationRequested();
        return format;
    }
}
