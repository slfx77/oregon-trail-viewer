using System.Buffers.Binary;
using OregonTrailViewer.Core.Converters;
using Slfx77.Multitool.Core.IO;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Operations;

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

    /// <summary>Captures a recognized module from the same borrowed input used for its audit metadata.</summary>
    /// <param name="input">The readable, seekable whole image; position and ownership remain with the caller.</param>
    /// <param name="path">The original diagnostic label, never reopened by this overload.</param>
    /// <param name="format">The format recognized from this same input.</param>
    /// <param name="cancellationToken">Cancels bounded metadata reads and compact resource capture.</param>
    /// <returns>An independent captured module using the existing memory and snapshot policy.</returns>
    internal static IResourceContainer Load(Stream input, string path, ContainerFormat format,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(input);
        ArgumentException.ThrowIfNullOrEmpty(path);
        cancellationToken.ThrowIfCancellationRequested();
        return format switch
        {
            ContainerFormat.Pe => PeResources.PeModule.Parse(input, cancellationToken),
            ContainerFormat.Ne => NeResources.NeModule.Parse(input, path, cancellationToken),
            _ => throw new InvalidOperationException($"Unsupported container format {format}")
        };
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

    /// <summary>Reads independent data from an owned module and retires it before publishing the result.</summary>
    /// <typeparam name="TResult">An independent result that does not require the module to remain open.</typeparam>
    /// <param name="module">The module or borrowed facade transferred to this synchronous operation.</param>
    /// <param name="read">The original read operation; it must not return a cursor borrowing this module.</param>
    /// <returns>The original result after successful module retirement.</returns>
    /// <remarks>
    /// Read and cancellation failures remain primary. A failed close is retained under the existing input
    /// retirement key and is never retried implicitly or mistaken for an ordinary unsupported resource.
    /// </remarks>
    internal static TResult ReadOwned<TResult>(IResourceContainer module, Func<IResourceContainer, TResult> read)
    {
        ArgumentNullException.ThrowIfNull(module);
        TResult result;
        try
        {
            ArgumentNullException.ThrowIfNull(read);
            result = read(module);
        }
        catch (Exception failure)
        {
            RetireFailedInput(module, failure);
            throw;
        }

        try
        {
            module.Dispose();
        }
        catch (Exception failure)
        {
            RetainFailedInput(module, failure);
            throw;
        }
        return result;
    }

    /// <summary>Attempts synchronous retirement without hiding the original preparation or cancellation failure.</summary>
    /// <param name="owner">The current cursor or module owner, retained on cleanup failure.</param>
    /// <param name="failure">The original exception that remains authoritative.</param>
    internal static void RetireFailedInput(IDisposable owner, Exception failure)
    {
        try { owner.Dispose(); }
        catch (Exception cleanup)
        {
            failure.Data[InputCleanupFailureDataKey] = failure.Data[InputCleanupFailureDataKey] is Exception earlier
                ? new AggregateException(earlier, cleanup) : cleanup;
            RetainFailedInput(owner, failure);
        }
    }

    /// <summary>Retains an already failed owner without repeating disposal or replacing an earlier retained owner.</summary>
    /// <param name="owner">The exact module or cursor whose retirement remains unfinished.</param>
    /// <param name="failure">The primary failure carrying existing ordered retirement state.</param>
    private static void RetainFailedInput(IDisposable owner, Exception failure)
    {
        var retained = failure.Data[InputRetirementDataKey];
        if (ReferenceEquals(retained, owner)) return;
        failure.Data[InputRetirementDataKey] = retained switch
        {
            IDisposable synchronous => new MediaInputOwner(new OregonSynchronousInput(synchronous),
                new OregonSynchronousInput(owner)),
            IAsyncDisposable asynchronous => new MediaInputOwner(asynchronous, new OregonSynchronousInput(owner)),
            _ => owner
        };
    }

    /// <summary>Identifies failed input or associated output cleanup that must not become an ordinary format failure.</summary>
    /// <param name="error">The original failure or an exception wrapping a retirement failure.</param>
    /// <returns>Whether this failure or a nested failure retains declared source or staging ownership.</returns>
    internal static bool HasPendingRetirement(Exception error)
    {
        ArgumentNullException.ThrowIfNull(error);
        if (error.Data[StagedStreamExport.OutputRetirementDataKey] is IDisposable or IAsyncDisposable ||
            error.Data[StagedStreamExport.InputRetirementDataKey] is IDisposable or IAsyncDisposable ||
            error.Data[BatchConverter.StagingRetirementDataKey] is IDisposable or IAsyncDisposable ||
            error.Data[InputRetirementDataKey] is IDisposable or IAsyncDisposable ||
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
            return DetectFormat(stream, default);
        }
        catch
        {
            return null;
        }
    }

    /// <summary>Recognizes the existing MZ/PE/NE signatures without reopening or taking ownership of the input.</summary>
    /// <param name="input">The borrowed whole image, including its original cursor.</param>
    /// <param name="cancellationToken">Cancels bounded reads without turning cancellation or I/O failures into refusal.</param>
    /// <returns>The recognized signature, or null for an incomplete or unrecognized header.</returns>
    internal static ContainerFormat? DetectFormat(Stream input, CancellationToken cancellationToken)
    {
        ArgumentNullException.ThrowIfNull(input);
        cancellationToken.ThrowIfCancellationRequested();
        using var source = new BorrowedReadOnlyRangeStream(input, 0, input.Length, cancellationToken);
        var reader = new BorrowedBinaryReader(source, cancellationToken);
        Span<byte> header = stackalloc byte[0x40];
        if (reader.Length < header.Length) return null;
        reader.Read(0, header);
        if (header[0] != (byte)'M' || header[1] != (byte)'Z') return null;
        var offset = BinaryPrimitives.ReadInt32LittleEndian(header[0x3C..]);
        if (offset <= 0 || offset > reader.Length - 2) return null;
        var count = (int)Math.Min(4, reader.Length - offset);
        var signature = header[..count];
        reader.Read(offset, signature);
        if (count == 4 && signature[0] == (byte)'P' && signature[1] == (byte)'E'
            && signature[2] == 0 && signature[3] == 0) return ContainerFormat.Pe;
        return signature[0] == (byte)'N' && signature[1] == (byte)'E' ? ContainerFormat.Ne : null;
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
