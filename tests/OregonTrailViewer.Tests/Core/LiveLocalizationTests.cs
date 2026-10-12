using System.Globalization;
using System.Text;
using System.Text.Json;
using OregonTrailViewer.Core.Localization;
using Slfx77.Multitool.Core.Localization;
using Xunit;

namespace OregonTrailViewer.Tests.Core;

/// <summary>Checks deferred display messages and application catalogs without involving native UI or game identities.</summary>
public sealed class LiveLocalizationTests
{
    /// <summary>Renders the same retained progress through English, pseudo and captured-system catalogs.</summary>
    [Fact]
    public void RetainedMessagesFollowDisplayLanguageWithoutChangingProcessCulture()
    {
        var processCulture = CultureInfo.CurrentCulture;
        var processUiCulture = CultureInfo.CurrentUICulture;
        var language = new DisplayLanguage(AppStrings.Create, CultureInfo.GetCultureInfo("en-US"));
        object?[] arguments = [3, 9, "DATA1.DLL::#17/lang/1033"];
        var progress = LocalizedMessage.FromKey("Batch.Converting", arguments);
        arguments[2] = "replacement";
        var rendered = new List<string>();
        language.Changed += (_, _) => rendered.Add(progress.Render(language));
        var english = progress.Render(language);
        Assert.Equal("Converting 3/9: DATA1.DLL::#17/lang/1033", english);
        language.SetLanguage("qps-ploc");
        Assert.Single(rendered);
        Assert.StartsWith("[Converting 3/9: DATA1.DLL::#17/lang/1033", rendered[0]);
        Assert.True(rendered[0].Length > english.Length);
        language.SetLanguage("");
        Assert.Equal(english, rendered[1]);
        Assert.Same(processCulture, CultureInfo.CurrentCulture);
        Assert.Same(processUiCulture, CultureInfo.CurrentUICulture);
    }

    /// <summary>Preserves raw paths, identifiers and decoded resource text under every display catalog.</summary>
    [Theory]
    [InlineData("")]
    [InlineData("DATA1.DLL::#17/lang/1033")]
    [InlineData("C:\\Games\\OTV\\Benny.ASE")]
    [InlineData("{\"resourceName\":\"#42\",\"language\":1033}")]
    public void SourceTextRemainsExactDuringPseudoLocalization(string value)
    {
        var message = LocalizedMessage.FromText(value);
        Assert.Equal(value, message.Render(AppStrings.Create(CultureInfo.GetCultureInfo("en-US"))));
        Assert.Equal(value, message.Render(AppStrings.Create(CultureInfo.GetCultureInfo("de-DE"), true)));
    }

    /// <summary>Rejects invalid message descriptors before a live refresh can cache them.</summary>
    [Fact]
    public void MessageDescriptorsValidateKeysArgumentsAndCatalogs()
    {
        Assert.Throws<ArgumentException>(() => LocalizedMessage.FromKey(" "));
        Assert.Throws<ArgumentNullException>(() => LocalizedMessage.FromKey("Batch.Progress", null!));
        Assert.Throws<ArgumentNullException>(() => LocalizedMessage.FromText(null!));
        Assert.Throws<ArgumentNullException>(() => LocalizedMessage.FromText("source").Render(null!));
    }

    /// <summary>Checks all shipped format strings in fallback and pseudo catalogs, including deferred menu captions.</summary>
    [Fact]
    public void EveryShippedMessageFormatsInEnglishAndPseudoCatalogs()
    {
        using var stream = typeof(AppStrings).Assembly.GetManifestResourceStream("OregonTrailViewer.Resources.en-US.json");
        Assert.NotNull(stream);
        using var document = JsonDocument.Parse(stream);
        var english = AppStrings.Create(CultureInfo.GetCultureInfo("en-US"));
        var pseudo = AppStrings.Create(CultureInfo.GetCultureInfo("en-US"), true);
        foreach (var property in document.RootElement.EnumerateObject())
        {
            var count = CompositeFormat.Parse(property.Value.GetString()!).MinimumArgumentCount;
            var arguments = Enumerable.Repeat<object?>(17, count).ToArray();
            var plain = english.Format(property.Name, arguments);
            var expanded = pseudo.Format(property.Name, arguments);
            Assert.NotEqual(property.Name, plain);
            Assert.StartsWith("[" + plain, expanded);
            Assert.EndsWith("]", expanded);
        }
        Assert.Equal("Play", english.GetString("Playback.Play"));
        Assert.Equal("Pause", english.GetString("Playback.Pause"));
        Assert.Equal("MIDI files", english.GetString("Assets.Category.LooseMid"));
    }
}
