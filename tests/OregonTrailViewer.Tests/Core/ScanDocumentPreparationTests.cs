using System.Globalization;
using System.Text;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Browsing;
using OregonTrailViewer.Core.Localization;
using OregonTrailViewer.Core.Presentation;
using Slfx77.Multitool.Core.Browsing;
using Slfx77.Multitool.Core.Documents;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Exercises original text parsers and exact source identities through the shared document adapter.</summary>
public sealed class ScanDocumentPreparationTests : IDisposable
{
    private static readonly string[] ExpectedIds = ["32", "34"];
    private static readonly string[] ExpectedUtf16Values = ["  {0}\r\n", "Ω\t"];
    private static readonly string[] ExpectedPascalValues = ["€{} ", "é"];
    private readonly string _root = Path.Combine(Path.GetTempPath(), "OtvDocuments-" + Guid.NewGuid().ToString("N"));

    /// <summary>Creates isolated synthetic modules and enables the original Windows-1252 fixture encoding.</summary>
    public ScanDocumentPreparationTests()
    {
        Directory.CreateDirectory(_root);
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
    }

    /// <summary>Removes fixture modules after caller-held source leases and workspaces have retired.</summary>
    public void Dispose() => Directory.Delete(_root, true);

    /// <summary>UTF-16 language variants keep slot order, raw strings and the exact source/node target.</summary>
    [Fact]
    public async Task Utf16RowsPreserveLanguageOrderAndSourceIdentity()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "strings.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(3), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (entry, Utf16Block("  {0}\r\n", "", "Ω\t")),
            (entry with { LanguageId = 0x407 }, Utf16Block("Deutsch {1}"))
        ]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        await using var lease = snapshot.AcquireLease();
        var english = StringNode(path, 3, 0x409);
        var german = StringNode(path, 3, 0x407);
        var document = await ScanDocumentPreparation.PrepareAsync(english, snapshot, token);
        var other = await ScanDocumentPreparation.PrepareAsync(german, snapshot, token);
        var catalog = AppStrings.Create(CultureInfo.GetCultureInfo("en-US"));
        var pseudo = AppStrings.Create(CultureInfo.GetCultureInfo("en-US"), pseudoLocalize: true);
        Assert.Equal(ExpectedIds, document.Properties.Select(row => row.Name.Resolve(pseudo)));
        Assert.Equal(ExpectedUtf16Values, document.Properties.Select(row => row.Value.Resolve(pseudo)));
        Assert.Equal("Deutsch {1}", Assert.Single(other.Properties).Value.Resolve(pseudo));
        Assert.Equal(english.DisplayName, document.Title.Resolve(pseudo));
        Assert.Equal(english.Detail, document.Caption!.Resolve(pseudo));
        Assert.Equal("2 strings in block 3", document.Note!.Resolve(catalog));
        Assert.NotEqual(document.Note.Resolve(catalog), document.Note.Resolve(pseudo));
        AssertIdentity(document, snapshot, english);
        AssertIdentity(other, snapshot, german);
        Assert.NotSame(document.Domain, other.Domain);
        Assert.Null(document.Text);
    }

    /// <summary>The NE layout and legacy numeric resource fallback keep Pascal Windows-1252 slots and empty-block notes.</summary>
    [Fact]
    public async Task NeLayoutAndEmptyBlockUseTheOriginalParser()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "strings16.dll");
        await File.WriteAllBytesAsync(path, NeFixtures.BuildMinimalNe(4, [
            new NeFixtures.ResourceSpec(NeFixtures.RtString, 3, [4, 0x80, (byte)'{', (byte)'}', (byte)' ', 0, 1, 0xe9]),
            new NeFixtures.ResourceSpec(NeFixtures.RtString, 4, new byte[16])
        ]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        await using var lease = snapshot.AcquireLease();
        var node = new ScanNode(NodeKind.StringTable, "legacy", path)
        {
            ResourceNameId = 3,
            StringTableLayout = StringTableLayout.NePascalAscii
        };
        var document = await ScanDocumentPreparation.PrepareAsync(node, snapshot, token);
        var emptyNode = new ScanNode(NodeKind.StringTable, "empty", path)
        {
            ResourceNameId = 4,
            StringTableLayout = StringTableLayout.NePascalAscii
        };
        var empty = await ScanDocumentPreparation.PrepareAsync(emptyNode, snapshot, token);
        var catalog = AppStrings.Create(CultureInfo.InvariantCulture);
        Assert.Equal(ExpectedIds, document.Properties.Select(row => row.Name.Resolve(catalog)));
        Assert.Equal(ExpectedPascalValues, document.Properties.Select(row => row.Value.Resolve(catalog)));
        Assert.Empty(empty.Properties);
        Assert.Equal(catalog.GetString("Preview.StringBlockEmpty"), empty.Note!.Resolve(catalog));
    }

    /// <summary>Named language variants keep Windows-1252, whitespace, braces and interior NUL while trimming only trailing NULs.</summary>
    [Fact]
    public async Task NamedRcDataLanguagesKeepOriginalRawText()
    {
        var token = TestContext.Current.CancellationToken;
        const string english = "  The quick brown {0} fox costs €5.\r\n\tbefore\0after  ";
        const string german = "\tÜber den Weg {name}\r\n ";
        var path = Path.Combine(_root, "credits.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtRcData), ResourceId.FromName("CREDITS"), 0x409);
        var encoding = Encoding.GetEncoding(1252);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([
            (entry, encoding.GetBytes(english + "\0\0")),
            (entry with { LanguageId = 0x407 }, encoding.GetBytes(german + "\0"))
        ]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        await using var lease = snapshot.AcquireLease();
        var first = TextNode(path, 0x409);
        var second = TextNode(path, 0x407);
        var document = await ScanDocumentPreparation.PrepareAsync(first, snapshot, token);
        var other = await ScanDocumentPreparation.PrepareAsync(second, snapshot, token);
        var pseudo = AppStrings.Create(CultureInfo.GetCultureInfo("en-US"), pseudoLocalize: true);
        Assert.Equal(english, document.Text!.Resolve(pseudo));
        Assert.Equal(german, other.Text!.Resolve(pseudo));
        Assert.Empty(document.Properties);
        Assert.Null(document.Note);
        AssertIdentity(document, snapshot, first);
        AssertIdentity(other, snapshot, second);
        Assert.Equal("CREDITS", second.ResourceNameString);
    }

    /// <summary>A same-path source refresh creates a distinct generation and rejects the retired snapshot before input access.</summary>
    [Fact]
    public async Task RefreshChangesDomainAndRejectsRetiredSource()
    {
        var token = TestContext.Current.CancellationToken;
        var path = Path.Combine(_root, "source.dll");
        var entry = new ResourceEntry(ResourceId.FromId(PeResources.RtString), ResourceId.FromId(3), 0x409);
        await File.WriteAllBytesAsync(path, PeFixtures.Build([(entry, Utf16Block("source"))]), token);
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var original = workspace.Session.Current!;
        await using var oldLease = original.AcquireLease();
        var node = StringNode(path, 3, 0x409);
        var before = await ScanDocumentPreparation.PrepareAsync(node, original, token);
        await workspace.OpenAsync(_root, refresh: true, cancellationToken: token);
        var replacement = workspace.Session.Current!;
        await using var newLease = replacement.AcquireLease();
        var after = await ScanDocumentPreparation.PrepareAsync(node, replacement, token);
        AssertIdentity(before, original, node);
        AssertIdentity(after, replacement, node);
        Assert.NotSame(before.Domain.SourceIdentity, after.Domain.SourceIdentity);
        Assert.NotEqual(before.Domain.SourceGeneration, after.Domain.SourceGeneration);
        var unavailable = TextNode(Path.Combine(_root, "not-opened.dll"), 0x409);
        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            ScanDocumentPreparation.PrepareAsync(unavailable, original, token));
        Assert.Equal(original.CancellationToken, failure.CancellationToken);
    }

    /// <summary>A canceled caller cannot start the legacy loader even when its source snapshot remains active.</summary>
    [Fact]
    public async Task CanceledRequestIsRejectedBeforeInputAccess()
    {
        var token = TestContext.Current.CancellationToken;
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        await using var lease = snapshot.AcquireLease();
        using var cancellation = CancellationTokenSource.CreateLinkedTokenSource(token);
        await cancellation.CancelAsync();
        var node = TextNode(Path.Combine(_root, "missing.dll"), 0x409);
        var failure = await Assert.ThrowsAnyAsync<OperationCanceledException>(() =>
            ScanDocumentPreparation.PrepareAsync(node, snapshot, cancellation.Token));
        Assert.Equal(cancellation.Token, failure.CancellationToken);
        Assert.False(snapshot.CancellationToken.IsCancellationRequested);
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>Unsupported kinds and incomplete string-block identity fail without attempting to open their paths.</summary>
    [Fact]
    public async Task UnsupportedAndMissingBlockIdentityAreRejectedBeforeInputAccess()
    {
        var token = TestContext.Current.CancellationToken;
        await using var workspace = new ExploreWorkspace();
        await workspace.OpenAsync(_root, cancellationToken: token);
        var snapshot = workspace.Session.Current!;
        await using var lease = snapshot.AcquireLease();
        var path = Path.Combine(_root, "missing.dll");
        await Assert.ThrowsAsync<NotSupportedException>(() => ScanDocumentPreparation.PrepareAsync(
            new ScanNode(NodeKind.LooseBmp, "unsupported", path), snapshot, token));
        await Assert.ThrowsAsync<ArgumentException>(() => ScanDocumentPreparation.PrepareAsync(
            new ScanNode(NodeKind.StringTable, "missing block", path), snapshot, token));
        Assert.Empty(Directory.GetFileSystemEntries(_root));
    }

    /// <summary>Checks reference identity and generation rather than path/name equality.</summary>
    private static void AssertIdentity(StructuredDocument document, BrowserSnapshot snapshot, ScanNode node)
    {
        Assert.Same(snapshot.Source, document.Domain.SourceIdentity);
        Assert.Equal(snapshot.Generation, document.Domain.SourceGeneration);
        Assert.Same(node, document.Domain.CatalogIdentity);
        Assert.Same(typeof(ScanDocumentPreparation), document.Domain.ProviderIdentity);
        Assert.Same(typeof(ScanNode), document.Domain.GranularityIdentity);
        Assert.Equal(1, document.Domain.TargetCount);
        Assert.NotNull(document.Target);
        Assert.Same(document.Domain, document.Target.Domain);
        Assert.Equal(0, document.Target.OccurrenceIndex);
    }

    /// <summary>Constructs a numeric string-block occurrence with raw display labels.</summary>
    private static ScanNode StringNode(string path, int blockId, ushort language) =>
        new(NodeKind.StringTable, "  String {block}  ", path)
        {
            ResourceTypeId = PeResources.RtString,
            ResourceNameId = blockId,
            ResourceLanguageId = language,
            Detail = "\tDetail {0}\r\n"
        };

    /// <summary>Constructs the same named-resource language identity used by the portable resource fixtures.</summary>
    private static ScanNode TextNode(string path, ushort language) => new(NodeKind.RcDataText, "Credits {raw}", path)
    {
        ResourceTypeId = PeResources.RtRcData,
        ResourceNameId = 0,
        ResourceNameString = "CREDITS",
        ResourceLanguageId = language,
        Detail = " source detail "
    };

    /// <summary>Encodes original UTF-16 slots, including empty positions, without using the production parser.</summary>
    private static byte[] Utf16Block(params string[] slots)
    {
        using var bytes = new MemoryStream();
        using var writer = new BinaryWriter(bytes, Encoding.Unicode, leaveOpen: true);
        for (var index = 0; index < 16; index++)
        {
            var value = index < slots.Length ? slots[index] : string.Empty;
            writer.Write((ushort)value.Length);
            writer.Write(Encoding.Unicode.GetBytes(value));
        }
        return bytes.ToArray();
    }
}
