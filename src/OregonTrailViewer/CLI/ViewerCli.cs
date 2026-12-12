using System.Runtime.ExceptionServices;
using System.Text.Json;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Converters;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Operations;
using Slfx77.Multitool.Core.Localization;
using Slfx77.Multitool.Core.Media;
using Slfx77.Multitool.Core.Settings;

namespace OregonTrailViewer.CLI;

/// <summary>Provides portable discovery, inspection, extraction, and conversion commands.</summary>
public static class ViewerCli
{
    private static readonly JsonSerializerOptions JsonOptions = new() { WriteIndented = true };

    /// <summary>Executes commands with injectable output and cancellation for hosts and tests.</summary>
    /// <param name="args">The existing portable command arguments.</param>
    /// <param name="output">The borrowed result writer, retained through complete source retirement.</param>
    /// <param name="error">The borrowed diagnostic writer.</param>
    /// <param name="cancellationToken">Cancels source admission, scanning and command execution.</param>
    /// <returns>The established command exit code; unresolved input cleanup remains an owning exception.</returns>
    public static Task<int> RunAsync(string[] args, TextWriter output, TextWriter error,
        CancellationToken cancellationToken = default) =>
        RunAsync(args, output, error, static (input, excludedDirectory) => new OregonAssetSource(input, excludedDirectory),
            cancellationToken);

    /// <summary>Transfers one exact source into a complete command, retaining captured inputs through output and cleanup.</summary>
    /// <param name="args">The unchanged portable command arguments.</param>
    /// <param name="output">The borrowed normal-output writer.</param>
    /// <param name="error">The borrowed diagnostic writer.</param>
    /// <param name="createSource">Creates or transfers an original source for the input and optional output exclusion.</param>
    /// <param name="cancellationToken">The command token, independent of source retirement.</param>
    /// <returns>The existing command exit code; unresolved input retirement remains an owning exception.</returns>
    internal static Task<int> RunAsync(string[] args, TextWriter output, TextWriter error,
        Func<string, string?, OregonAssetSource> createSource, CancellationToken cancellationToken = default) =>
        RunAsync(args, output, error, createSource, null, cancellationToken);

    /// <summary>Runs the existing source pipeline with a selected display catalog and invariant machine output.</summary>
    /// <param name="args">The unchanged portable command arguments.</param>
    /// <param name="output">The borrowed normal-output writer.</param>
    /// <param name="error">The borrowed diagnostic writer.</param>
    /// <param name="createSource">Creates or transfers the command's original input source.</param>
    /// <param name="strings">The display catalog, or null for the existing application catalog.</param>
    /// <param name="cancellationToken">Cancels command work independently of mandatory input retirement.</param>
    /// <returns>The established command exit code after required source retirement.</returns>
    internal static async Task<int> RunAsync(string[] args, TextWriter output, TextWriter error,
        Func<string, string?, OregonAssetSource> createSource, IStringCatalog? strings,
        CancellationToken cancellationToken = default)
    {
        ArgumentNullException.ThrowIfNull(createSource);
        strings ??= AppStrings.Create();
        try
        {
            var options = Parse(args, strings);
            if (options.Command == "help") { await output.WriteLineAsync(RenderMessage(strings, "Cli.Help")); return 0; }
            if (options.Command == "preferences")
            {
                using var store = new PreferencesStore(SettingsLocation.ForApplication(ViewerPreferences.ApplicationId));
                var preferences = await ViewerPreferences.UpdateAsync(store, options.Theme, options.Language, cancellationToken);
                if (options.Json) await WriteAsync(output, preferences);
                else
                {
                    await output.WriteLineAsync($"theme={preferences.Theme.ToString().ToLowerInvariant()}");
                    await output.WriteLineAsync($"language={(string.IsNullOrEmpty(preferences.Language) ? "system" : preferences.Language)}");
                }
                return 0;
            }
            if (options.Command == "capabilities")
            {
                await WriteAsync(output, new
                {
                    SchemaVersion = 1,
                    Commands = (string[])["scan", "inspect", "extract", "convert", "preferences"],
                    Containers = (string[])["PE32", "PE32+", "NE (numeric resources)", "NE (named resources)"],
                    Conversion = (string[])["PNG", "CSV", "WAVE extraction", "MIDI to PCM WAV"],
                    Midi = "An explicit SF2/DLS bank is required outside Windows; Windows defaults to its local gm.dls.",
                    Gui = "Windows only",
                    Playback = "Windows GUI only",
                    MeshVideoAndMapRendering = false
                });
                return 0;
            }
            cancellationToken.ThrowIfCancellationRequested();
            var source = createSource(options.Input!, options.Output);
            return await RunSourceCommandAsync(options, source, output, strings, cancellationToken).ConfigureAwait(false);
        }
        catch (Exception failure) when (ResourceContainer.HasPendingRetirement(failure))
        {
            await RetireMarkedInputAsync(failure).ConfigureAwait(false);
            if (failure is OperationCanceledException)
            {
                await error.WriteLineAsync(RenderMessage(strings, "Cli.Canceled"));
                return 130;
            }
            if (failure is AggregateException)
            {
                throw;
            }
            await error.WriteLineAsync(failure.Message);
            return 1;
        }
        catch (OperationCanceledException) { await error.WriteLineAsync(RenderMessage(strings, "Cli.Canceled")); return 130; }
        catch (ArgumentException ex) { await error.WriteLineAsync(ex.Message); return 2; }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or InvalidOperationException or JsonException)
        { await error.WriteLineAsync(ex.Message); return 1; }
    }

    /// <summary>Retires a command's exact captured source only after jobs, results and borrowed output finish.</summary>
    /// <param name="options">The already validated command and selection policy.</param>
    /// <param name="source">The original source whose ownership transfers on entry.</param>
    /// <param name="output">The borrowed writer, retained until serialization has completed.</param>
    /// <param name="strings">The current display catalog for human-only source diagnostics.</param>
    /// <param name="cancellationToken">Cancellation for scanning and operations, not mandatory retirement.</param>
    /// <returns>The existing successful or per-item-failure exit code after source retirement.</returns>
    private static async Task<int> RunSourceCommandAsync(CliOptions options, OregonAssetSource source,
        TextWriter output, IStringCatalog strings, CancellationToken cancellationToken)
    {
        int result;
        try
        {
            result = await ExecuteSourceCommandAsync(options, source, output, strings, cancellationToken).ConfigureAwait(false);
        }
        catch (Exception failure)
        {
            await RetireCommandSourceAsync(source, failure).ConfigureAwait(false);
            throw;
        }
        await RetireCommandSourceAsync(source, null).ConfigureAwait(false);
        return result;
    }

    /// <summary>Uses the same source-owned catalog and registered operations as the GUI without reopening original paths.</summary>
    /// <param name="options">The command's captured selection, destination and conversion options.</param>
    /// <param name="source">The retained original source, including its unchanged naming root.</param>
    /// <param name="output">The borrowed writer receiving existing text or JSON fields.</param>
    /// <param name="strings">The display catalog; serialized operation results and source identities are not translated.</param>
    /// <param name="cancellationToken">Cancellation for the complete command.</param>
    /// <returns>The established success or per-item-failure exit code.</returns>
    private static async Task<int> ExecuteSourceCommandAsync(CliOptions options, OregonAssetSource source,
        TextWriter output, IStringCatalog strings, CancellationToken cancellationToken)
    {
        cancellationToken.ThrowIfCancellationRequested();
        var content = await source.LoadAsync(cancellationToken).ConfigureAwait(false);
        cancellationToken.ThrowIfCancellationRequested();
        var catalog = content.Catalog;
        var selected = catalog.Where(e => options.Ids.Count == 0 || options.Ids.Contains(e.Id)).ToArray();
        var unknown = options.Ids.Except(catalog.Select(e => e.Id), StringComparer.Ordinal).FirstOrDefault();
        if (unknown is not null) throw new ArgumentException(RenderMessage(strings, "Cli.UnknownAsset", unknown));
        if (options.Command is "scan" or "inspect")
        {
            if (options.Json) await WriteAsync(output, selected);
            else foreach (var entry in selected) await output.WriteLineAsync($"{entry.Id}\t{entry.Kind}\t{entry.SizeBytes}\tconvert={entry.CanConvert}");
            return 0;
        }
        var results = new List<OperationResult>();
        var root = source.SourceRoot;
        if (options.Command == "extract")
        {
            var operations = new OregonOperations();
            foreach (var entry in selected)
            {
                cancellationToken.ThrowIfCancellationRequested();
                try
                {
                    var request = new AssetExtractionRequest(entry, root, options.Output!, options.Force, source);
                    var path = await operations.ExecuteAsync(request, cancellationToken);
                    results.Add(new OperationResult(entry.Id, true, path, null));
                }
                catch (Exception ex) when (IsRecoverableExtractionFailure(ex))
                { results.Add(new OperationResult(entry.Id, false, null, ex.Message)); }
            }
        }
        else
        {
            var convertible = selected.Where(e => e.CanConvert).ToArray();
            if (options.Ids.Count > 0)
                results.AddRange(selected.Where(e => !e.CanConvert).Select(e => new OperationResult(e.Id, false, null, "No converter is registered for this asset; use extract for original bytes.")));
            if (convertible.Length == 0 && results.Count == 0)
                throw new InvalidOperationException(RenderMessage(strings, "Cli.NoConvertibleAssets"));
            var request = new BatchConversionRequest(convertible.Select(e => e.ConvertibleNode!), options.Output!,
                new ConversionOptions(root, options.Force, new MidiRenderOptions(options.SoundFont, options.Dls)));
            var converted = await new OregonOperations().ExecuteAsync(request, cancellationToken);
            results.AddRange(converted.Select(r => new OperationResult(AssetCatalog.Identity(root, r.Source.FilePath, r.Source.ResourceIdentity), r.Success, r.OutputPath, r.Message)));
        }
        if (options.Json) await WriteAsync(output, results);
        else foreach (var result in results) await output.WriteLineAsync($"{(result.Success ? "OK" : "FAILED")}\t{result.Id}\t{result.OutputPath ?? result.Message}");
        return results.All(r => r.Success) ? 0 : 1;
    }

    /// <summary>Drains original marked prerequisites before their source and preserves every unfinished owner for retry.</summary>
    /// <param name="source">The source retained until prior input cleanup succeeds.</param>
    /// <param name="primary">The original execution or output failure, or null after normal command completion.</param>
    /// <returns>Completion after all original input owners and the source retire.</returns>
    /// <exception cref="AggregateException">Retirement fails; the aggregate retains the primary error and exact ordered retry owner.</exception>
    /// <remarks>Only the new aggregate receives combined markers; original failure metadata is never replaced.</remarks>
    private static async Task RetireCommandSourceAsync(OregonAssetSource source, Exception? primary)
    {
        var prerequisites = primary is null ? null : AssetExtractionOperation.GetRetirement(primary);
        var retirement = prerequisites is null ? new MediaInputOwner(source) : new MediaInputOwner(prerequisites, source);
        try
        {
            await retirement.DisposeAsync().ConfigureAwait(false);
        }
        catch (Exception cleanup)
        {
            var failure = primary is null
                ? new AggregateException("Command input retirement failed.", cleanup)
                : new AggregateException("Command execution and input retirement failed.", primary, cleanup);
            failure.Data[ResourceContainer.InputRetirementDataKey] = retirement;
            failure.Data[ResourceContainer.InputCleanupFailureDataKey] = cleanup;
            failure.Data[AssetExtractionOperation.InputRetirementDataKey] = retirement;
            throw failure;
        }
    }

    /// <summary>Preserves the CLI's original ordinary extraction set, including nonempty aggregates of only those failures.</summary>
    /// <param name="failure">The original item failure after all input and temporary cleanup diagnostics are published.</param>
    /// <returns>True only when no owner remains and every aggregate leaf is an ordinary legacy item failure.</returns>
    private static bool IsRecoverableExtractionFailure(Exception failure)
    {
        if (ResourceContainer.HasPendingRetirement(failure))
        {
            return false;
        }
        if (failure is AggregateException aggregate)
        {
            return aggregate.InnerExceptions.Count > 0 && aggregate.InnerExceptions.All(IsRecoverableExtractionFailure);
        }
        return failure is IOException or UnauthorizedAccessException or InvalidDataException;
    }

    /// <summary>Attempts current marked cleanup once and preserves the original failure when ownership remains unresolved.</summary>
    /// <param name="failure">The original extraction/preparation failure whose declared owner remains authoritative.</param>
    /// <returns>Completion when the current deferred owner retires without admitting another item.</returns>
    /// <remarks>A failed retry is attached separately; hosted callers receive the original error and retry owner.</remarks>
    private static async Task RetireMarkedInputAsync(Exception failure)
    {
        var retirement = AssetExtractionOperation.GetRetirement(failure);
        if (retirement is null)
        {
            ExceptionDispatchInfo.Capture(failure).Throw();
        }
        Exception? cleanupFailure = null;
        try
        {
            await retirement.DisposeAsync().ConfigureAwait(false);
        }
        catch (Exception cleanup)
        {
            cleanupFailure = cleanup;
        }
        if (cleanupFailure is not null)
        {
            failure.Data[AssetExtractionOperation.InputCleanupFailureDataKey] = cleanupFailure;
            ExceptionDispatchInfo.Capture(failure).Throw();
        }
    }

    /// <summary>Serializes one complete machine result before writing it through the borrowed output.</summary>
    /// <typeparam name="T">The existing command result shape.</typeparam>
    /// <param name="output">The caller-owned writer, retained until its returned task completes.</param>
    /// <param name="value">The result serialized with the existing indented JSON options.</param>
    /// <returns>The writer's completion task; serialization errors occur before that task is returned.</returns>
    /// <remarks>Materializes the complete JSON string and does not dispose the writer or cancel an in-flight write.</remarks>
    private static Task WriteAsync<T>(TextWriter output, T value) => output.WriteLineAsync(JsonSerializer.Serialize(value, JsonOptions));

    /// <summary>Formats a human-only command message through the existing deferred display descriptor.</summary>
    /// <param name="strings">The current application display catalog.</param>
    /// <param name="key">The application resource key.</param>
    /// <param name="arguments">Original argument values, retained without translating machine identifiers.</param>
    /// <returns>The current localized display text.</returns>
    private static string RenderMessage(IStringCatalog strings, string key, params object?[] arguments) =>
        LocalizedMessage.FromKey(key, arguments).Render(strings);

    /// <summary>Captures and validates the existing command grammar without opening an asset source.</summary>
    /// <param name="args">The nonnull argument array supplied by the command host.</param>
    /// <param name="strings">The catalog used only for human-readable argument diagnostics.</param>
    /// <returns>Captured command options with distinct, ordinal asset identifiers.</returns>
    /// <exception cref="ArgumentException">The command, argument combination or required value is invalid.</exception>
    /// <remarks>Help takes precedence wherever its flag appears. Path validation resolves source and output names without scanning their contents.</remarks>
    private static CliOptions Parse(string[] args, IStringCatalog strings)
    {
        if (args.Length == 0 || args.Any(a => a is "--help" or "-h")) return new CliOptions { Command = "help" };
        var options = new CliOptions { Command = args[0].ToLowerInvariant() };
        if (options.Command is not ("help" or "capabilities" or "scan" or "inspect" or "extract" or "convert" or "preferences"))
            throw new ArgumentException(RenderMessage(strings, "Cli.UnknownCommand", args[0]));
        var remaining = new Queue<string>(args.Skip(1));
        while (remaining.TryDequeue(out var argument))
        {
            // Consumes one value for the current option. Missing values and a following
            // long-option token fail immediately; the caller retains the original text.
            string Value()
            {
                if (!remaining.TryDequeue(out var value) || value.StartsWith("--", StringComparison.Ordinal)) throw new ArgumentException(RenderMessage(strings, "Cli.MissingValue", argument));
                return value;
            }
            switch (argument)
            {
                case "--json": options.Json = true; break;
                case "--force": options.Force = true; break;
                case "--id": options.Ids.Add(Value()); break;
                case "--output": case "-o": options.Output = Value(); break;
                case "--soundfont": options.SoundFont = Value(); break;
                case "--dls": options.Dls = Value(); break;
                case "--theme": options.Theme = Value(); break;
                case "--language": options.Language = Value(); break;
                default:
                    if (argument.StartsWith('-') || options.Input is not null) throw new ArgumentException(RenderMessage(strings, "Cli.UnexpectedArgument", argument));
                    options.Input = argument; break;
            }
        }
        if (options.Command is "help" or "capabilities") return options;
        if (options.Command == "preferences")
        {
            if (options.Input is not null || options.Output is not null || options.Force || options.Ids.Count > 0 || options.SoundFont is not null || options.Dls is not null)
                throw new ArgumentException(RenderMessage(strings, "Cli.PreferencesOptions"));
            return options;
        }
        if (options.Theme is not null || options.Language is not null) throw new ArgumentException(RenderMessage(strings, "Cli.PreferencesOnly"));
        if (options.Input is null) throw new ArgumentException(RenderMessage(strings, "Cli.InputRequired"));
        if (options.Command is "extract" or "convert" && options.Output is null) throw new ArgumentException(RenderMessage(strings, "Cli.OutputRequired"));
        if (options.Output is { } destination && string.Equals(Path.GetFullPath(options.Input), Path.GetFullPath(destination),
                OperatingSystem.IsWindows() ? StringComparison.OrdinalIgnoreCase : StringComparison.Ordinal))
            throw new ArgumentException(RenderMessage(strings, "Cli.OutputIsInput"));
        if (options.SoundFont is not null && options.Dls is not null) throw new ArgumentException(RenderMessage(strings, "Cli.OneMidiBank"));
        if (options.Command != "convert" && (options.SoundFont is not null || options.Dls is not null)) throw new ArgumentException(RenderMessage(strings, "Cli.MidiConvertOnly"));
        if (options.Command is "scan" or "inspect" && (options.Output is not null || options.Force)) throw new ArgumentException(RenderMessage(strings, "Cli.OutputCommandsOnly"));
        return options;
    }

    private sealed class CliOptions
    {
        public required string Command { get; init; }
        public string? Input { get; set; }
        public string? Output { get; set; }
        public bool Json { get; set; }
        public bool Force { get; set; }
        public string? SoundFont { get; set; }
        public string? Dls { get; set; }
        public string? Theme { get; set; }
        public string? Language { get; set; }
        public HashSet<string> Ids { get; } = new(StringComparer.Ordinal);
    }

    private sealed record OperationResult(string Id, bool Success, string? OutputPath, string? Message);
}
