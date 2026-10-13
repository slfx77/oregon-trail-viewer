using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using Slfx77.Multitool.Core.Browsing;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises original-export checks against real Oregon catalogs without coupling them to conversion or preview state.</summary>
public sealed class CatalogCheckSelectionTests : IDisposable
{
    private static readonly string[] BulkFileNames = ["first.txt", "hidden.txt", "last.txt"];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvCatalogChecks-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates one isolated tiny source directory for each test instance.</summary>
    public CatalogCheckSelectionTests() => Directory.CreateDirectory(_root);

    /// <summary>Removes this test's fixtures after source owners and caller-held leases have retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>Copied catalog membership includes originals without converters and never mirrors the conversion tree's checks.</summary>
    [Fact]
    public async Task CatalogMembershipAndOriginalChecksRemainIndependentOfConversionNodes()
    {
        var token = TestContext.Current.CancellationToken;
        HeaderFixtures.WriteWave(_root, "sound.wav", 22050, 1, 8, 20);
        await File.WriteAllTextAsync(Path.Combine(_root, "original.txt"), "Original bytes without a converter.", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var catalog = await CatalogAsync(snapshot, token);
        var convertible = Assert.Single(catalog, entry => entry.CanConvert);
        var originalOnly = Assert.Single(catalog, entry => !entry.CanConvert);
        convertible.ConvertibleNode!.IsChecked = true;
        var supplied = new List<AssetCatalogEntry> { convertible, originalOnly };
        var selection = new CatalogCheckSelection(snapshot, supplied);
        supplied.Clear();
        Assert.Collection(selection.Entries, entry => Assert.Same(convertible, entry), entry => Assert.Same(originalOnly, entry));
        Assert.Empty(selection.CaptureSelected(snapshot));
        Assert.True(convertible.ConvertibleNode.IsChecked);

        selection.Checks.Apply(snapshot, [new(originalOnly, true), new(convertible, true)]);
        Assert.Collection(selection.CaptureSelected(snapshot), entry => Assert.Same(convertible, entry), entry => Assert.Same(originalOnly, entry));
        convertible.ConvertibleNode.IsChecked = false;
        Assert.True(selection.Checks.GetState(convertible));
        selection.Checks.Clear(snapshot);
        Assert.False(convertible.ConvertibleNode.IsChecked);
        Assert.False(selection.Checks.GetState(originalOnly));
        var exposed = Assert.IsAssignableFrom<IList<AssetCatalogEntry>>(selection.Entries);
        Assert.Throws<NotSupportedException>(() => exposed[0] = originalOnly);
    }

    /// <summary>Visible-row commands preserve hidden checks, honor later exclusions and emit no duplicate net-change notifications.</summary>
    [Fact]
    public async Task VisibleBulkApplyPreservesHiddenChecksAndDeduplicatesRepeatedCommands()
    {
        var token = TestContext.Current.CancellationToken;
        foreach (var name in BulkFileNames)
            await File.WriteAllTextAsync(Path.Combine(_root, name), name, token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var selection = new CatalogCheckSelection(snapshot, await CatalogAsync(snapshot, token));
        var first = selection.Entries[0];
        var hidden = selection.Entries[1];
        var last = selection.Entries[2];
        selection.Checks.SetChecked(snapshot, hidden, true);
        var notifications = new List<AssetChecksChangedEventArgs<AssetCatalogEntry>>();
        selection.Checks.Changed += (_, change) => notifications.Add(change);
        AssetCatalogEntry[] visible = [last, first];
        selection.Checks.Apply(snapshot, visible.Select(entry => new AssetCheckChange<AssetCatalogEntry>(entry, true)));
        Assert.Equal(3, selection.Checks.SelectedCount);
        AssetCheckChange<AssetCatalogEntry>[] changes = [new(first, false), new(first, true), new(first, true), new(last, false)];
        selection.Checks.Apply(snapshot, changes);
        var beforeRepeat = notifications.Count;
        selection.Checks.Apply(snapshot, changes);
        Assert.Equal(beforeRepeat, notifications.Count);
        Assert.Collection(selection.CaptureSelected(snapshot), entry => Assert.Same(first, entry), entry => Assert.Same(hidden, entry));
        Assert.True(selection.Checks.GetState(hidden));
        Assert.Equal(2, selection.Checks.SelectedCount);
        selection.Checks.Clear(snapshot);
        Assert.Empty(selection.CaptureSelected(snapshot));
        Assert.False(selection.Checks.GetState(hidden));
    }

    /// <summary>Named, numeric and language-specific originals remain exact even when payload files are unavailable after scanning.</summary>
    [Fact]
    public async Task ExactResourceIdentitiesAreCapturedWithoutReadingPayloads()
    {
        var token = TestContext.Current.CancellationToken;
        var numeric = new ResourceEntry(ResourceId.FromId(10), ResourceId.FromId(7), 0x409);
        var named = numeric with { Name = ResourceId.FromName("7") };
        var otherLanguage = named with { LanguageId = 0x407 };
        var escaped = named with { Name = ResourceId.FromName("../CREDITS") };
        var path = Path.Combine(_root, "resources.dll");
        var payload = Encoding.ASCII.GetBytes("This original resource is retained under its exact catalog identity.");
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (numeric, payload), (named, payload), (otherLanguage, payload), (escaped, payload)
        ]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var catalog = await CatalogAsync(snapshot, token);
        Assert.Equal(4, catalog.Count);
        File.Delete(path);
        var selection = new CatalogCheckSelection(snapshot, catalog);
        selection.Checks.Apply(snapshot, catalog.Reverse().Select(entry => new AssetCheckChange<AssetCatalogEntry>(entry, true)));
        var capture = selection.CaptureSelected(snapshot);
        Assert.Equal(4, capture.Select(entry => entry.Id).Distinct(StringComparer.Ordinal).Count());
        Assert.Equal(catalog.Select(entry => entry.Id), selection.Checks.CaptureSelected(snapshot).Select(identity => identity.Path));
        Assert.All(selection.Checks.CaptureSelected(snapshot), identity => Assert.Equal(snapshot.Source.Id, identity.SourceId));
        for (var index = 0; index < catalog.Count; index++) Assert.Same(catalog[index], capture[index]);
        Assert.Contains(capture, entry => entry.Resource == numeric);
        Assert.Contains(capture, entry => entry.Resource == named);
        Assert.Contains(capture, entry => entry.Resource == otherLanguage);
        Assert.Contains(capture, entry => entry.Resource == escaped);
    }

    /// <summary>A captured list survives later checks and source replacement while stale and equal-looking callbacks fail Shared guards.</summary>
    [Fact]
    public async Task CaptureSurvivesReplacementAndRejectsForeignEqualAndRetiredEvents()
    {
        var token = TestContext.Current.CancellationToken;
        await File.WriteAllTextAsync(Path.Combine(_root, "original.txt"), "Original source", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var oldSnapshot = workspace.Session.Current!;
        var source = Assert.IsType<OregonAssetSource>(oldSnapshot.Source);
        var old = new CatalogCheckSelection(oldSnapshot, await CatalogAsync(oldSnapshot, token));
        var entry = Assert.Single(old.Entries);
        var equalRecord = entry with { };
        Assert.Equal(entry, equalRecord);
        Assert.False(old.Checks.ContainsNode(equalRecord));
        Assert.Throws<ArgumentException>(() => old.Checks.SetChecked(oldSnapshot, equalRecord, true));
        Assert.Throws<ArgumentException>(() => old.Checks.Apply(oldSnapshot, [new(entry, true), new(equalRecord, true)]));
        Assert.Empty(old.CaptureSelected(oldSnapshot));
        old.Checks.SetChecked(oldSnapshot, entry, true);
        var captured = old.CaptureSelected(oldSnapshot);
        old.Checks.Clear(oldSnapshot);
        Assert.Same(entry, Assert.Single(captured));

        await workspace.OpenAsync(_root, refresh: true, cancellationToken: token);
        var currentSnapshot = workspace.Session.Current!;
        var current = new CatalogCheckSelection(currentSnapshot, await CatalogAsync(currentSnapshot, token));
        var currentEntry = Assert.Single(current.Entries);
        Assert.Equal(entry.Id, currentEntry.Id);
        Assert.NotSame(entry, currentEntry);
        Assert.Throws<ArgumentException>(() => current.Checks.SetChecked(currentSnapshot, entry, true));
        Assert.Throws<InvalidOperationException>(() => old.CaptureSelected(currentSnapshot));
        Assert.Throws<InvalidOperationException>(() => old.Checks.SetChecked(oldSnapshot, entry, true));
        Assert.Throws<InvalidOperationException>(() => new CatalogCheckSelection(oldSnapshot, old.Entries));
        Assert.Empty(current.CaptureSelected(currentSnapshot));
        Assert.Same(entry, Assert.Single(captured));
        Assert.Throws<ObjectDisposedException>(() => { _ = source.LoadAsync(token); });
    }

    /// <summary>Invalid catalog membership fails during attachment instead of making exports ambiguous or partial.</summary>
    [Fact]
    public async Task NullAndDuplicateEntriesAreRejectedBeforeAControllerIsPublished()
    {
        var token = TestContext.Current.CancellationToken;
        await File.WriteAllTextAsync(Path.Combine(_root, "original.txt"), "Original source", token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        var entry = Assert.Single(await CatalogAsync(snapshot, token));
        var nullEntry = Assert.Throws<ArgumentException>(() => new CatalogCheckSelection(snapshot, [entry, null!]));
        Assert.Equal("entries", nullEntry.ParamName);
        var duplicate = Assert.Throws<ArgumentException>(() => new CatalogCheckSelection(snapshot, [entry, entry with { }]));
        Assert.Equal("entries", duplicate.ParamName);
        Assert.Contains("unique", duplicate.Message, StringComparison.Ordinal);
        Assert.Throws<ArgumentNullException>(() => new CatalogCheckSelection(snapshot, null!));
        Assert.Throws<ArgumentNullException>(() => new CatalogCheckSelection(null!, [entry]));
    }

    /// <summary>Gets the actual source-owned entries from the already opened Oregon scan.</summary>
    /// <param name="snapshot">The existing workspace source opening.</param>
    /// <param name="token">Cancellation for initial fixture scanning.</param>
    /// <returns>The original catalog entries, without cloning their record identities.</returns>
    private static async Task<IReadOnlyList<AssetCatalogEntry>> CatalogAsync(BrowserSnapshot snapshot, CancellationToken token) =>
        (await Assert.IsType<OregonAssetSource>(snapshot.Source).LoadAsync(token)).Catalog;
}
