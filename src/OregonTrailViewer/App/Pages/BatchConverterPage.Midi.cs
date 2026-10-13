using Microsoft.UI.Xaml;
using OregonTrailViewer.Core;
using OregonTrailViewer.Core.Converters;

namespace OregonTrailViewer;

public sealed partial class BatchConverterPage
{
    private MidiRenderOptions _midiOptions = new();
    private bool _choosingMidiBank;

    /// <summary>Updates the workflow's existing MIDI controls without changing its bank or active session.</summary>
    private void RefreshMidiLocalization()
    {
        SetCaption(MidiOptionsButton, "Midi.Options");
        SetCaption(MidiBrowseButton, "Midi.Browse");
        SetCaption(MidiApplyButton, "Midi.Apply");
        SetCaption(MidiDefaultButton, "Midi.Default");
        MidiBankPathText.Header = _strings.GetString("Midi.Bank");
        MidiBankPathText.PlaceholderText = _strings.GetString("Midi.Default");
        SetAccessibility(MidiBankPathText, "Midi.Bank", "Assets.MidiBankPath");
        SetLocalizedText(MidiBankDescription, "Midi.Description");
    }

    /// <summary>Opens one existing native picker under tracked page lifetime and applies only a current result.</summary>
    private async void MidiBrowse_Click(object sender, RoutedEventArgs e) => await RunPageWorkAsync(PickMidiBankAsync);

    /// <summary>Serializes bank selection and rejects a late picker result after the page retires.</summary>
    private async Task PickMidiBankAsync()
    {
        if (IsWindowClosing || _choosingMidiBank || _windowServices is not { } services) return;
        _choosingMidiBank = true;
        MidiBrowseButton.IsEnabled = false;
        MidiApplyButton.IsEnabled = false;
        MidiDefaultButton.IsEnabled = false;
        try
        {
            MidiOptionsButton.Flyout?.Hide();
            if (IsWindowClosing) return;
            var path = await services.PickFileAsync(["*"]);
            if (IsWindowClosing || string.IsNullOrEmpty(path)) return;
            MidiBankPathText.Text = path;
            await ApplyMidiBankAsync();
        }
        finally
        {
            _choosingMidiBank = false;
            if (!_disposed)
            {
                MidiBrowseButton.IsEnabled = true;
                MidiApplyButton.IsEnabled = true;
                MidiDefaultButton.IsEnabled = true;
            }
        }
    }

    /// <summary>Captures a typed explicit bank for subsequent previews and conversions.</summary>
    private async void MidiApply_Click(object sender, RoutedEventArgs e) => await RunPageWorkAsync(ApplyMidiBankAsync);

    /// <summary>Restores Windows-first admission and the original default bank fallback without changing active jobs.</summary>
    private async void MidiDefault_Click(object sender, RoutedEventArgs e)
    {
        MidiBankPathText.Text = string.Empty;
        await RunPageWorkAsync(ApplyMidiBankAsync);
    }

    /// <summary>Validates one workflow option, then refreshes only an affected selected MIDI preview.</summary>
    private async Task ApplyMidiBankAsync()
    {
        if (IsWindowClosing) return;
        var text = MidiBankPathText.Text.Trim();
        MidiRenderOptions options;
        try
        {
            if (text.Length == 0) options = new MidiRenderOptions();
            else
            {
                var path = Path.GetFullPath(text);
                if (!File.Exists(path)) throw new FileNotFoundException(_strings.GetString("Midi.BankMissing"), path);
                var extension = Path.GetExtension(path);
                if (extension.Equals(".sf2", StringComparison.OrdinalIgnoreCase))
                    options = new MidiRenderOptions(SoundFontPath: path);
                else if (extension.Equals(".dls", StringComparison.OrdinalIgnoreCase))
                    options = new MidiRenderOptions(DlsPath: path);
                else throw new NotSupportedException(_strings.GetString("Midi.BankType"));
            }
        }
        catch (Exception failure) when (failure is ArgumentException or IOException or NotSupportedException)
        {
            SetLocalizedText(MidiBankStatus, "Midi.Error", failure.Message);
            return;
        }
        SetLocalizedText(MidiBankStatus, "Midi.Applied");
        if (options == _midiOptions) return;
        _midiOptions = options;
        if (_focusedNode is { Kind: NodeKind.LooseMid } node &&
            CurrentSelection()?.ContainsCurrentNode(_snapshot!, node) == true)
            await UpdatePreviewAsync(node);
    }
}
