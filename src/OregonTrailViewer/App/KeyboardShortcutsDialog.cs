// SPDX-License-Identifier: 0BSD

using Microsoft.UI.Text;
using Microsoft.UI.Xaml;
using Microsoft.UI.Xaml.Automation;
using Microsoft.UI.Xaml.Automation.Peers;
using Microsoft.UI.Xaml.Controls;
using Slfx77.Multitool.Core.Documents.Hex;
using Slfx77.Multitool.Core.Localization;

namespace OregonTrailViewer;

/// <summary>Lists the shortcuts handled by the viewer and its native original-byte pane.</summary>
internal static class KeyboardShortcutsDialog
{
    internal static ContentDialog Create(XamlRoot root, DisplayLanguage language)
    {
        var shared = SharedStrings.Create(language.Culture, language.IsPseudoLocalized);
        var rows = new StackPanel { Spacing = 8 };
        rows.Children.Add(CreateRow("F1", language.GetString("KeyboardShortcuts.Open")));

        var heading = new TextBlock
        {
            Text = language.GetString("KeyboardShortcuts.OriginalBytes"),
            FontWeight = FontWeights.SemiBold,
            Margin = new Thickness(0, 8, 0, 0)
        };
        AutomationProperties.SetHeadingLevel(heading, AutomationHeadingLevel.Level2);
        rows.Children.Add(heading);
        foreach (var shortcut in HexViewShortcuts.All)
        {
            rows.Children.Add(CreateRow(shared.GetString(shortcut.KeysKey), shared.GetString(shortcut.ActionKey)));
        }

        var dialog = new ContentDialog
        {
            XamlRoot = root,
            Title = language.GetString("KeyboardShortcuts.Title"),
            CloseButtonText = language.GetString("KeyboardShortcuts.Close"),
            DefaultButton = ContentDialogButton.Close,
            Content = new ScrollViewer
            {
                Content = rows,
                MaxHeight = 360,
                VerticalScrollBarVisibility = ScrollBarVisibility.Auto
            }
        };
        AutomationProperties.SetAutomationId(dialog, "KeyboardShortcuts.Dialog");
        return dialog;
    }

    private static Grid CreateRow(string keys, string action)
    {
        var row = new Grid { ColumnSpacing = 16 };
        row.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(128) });
        row.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(1, GridUnitType.Star) });
        var label = new TextBlock { Text = keys, FontWeight = FontWeights.SemiBold, TextWrapping = TextWrapping.Wrap };
        var description = new TextBlock { Text = action, TextWrapping = TextWrapping.Wrap };
        Grid.SetColumn(description, 1);
        row.Children.Add(label);
        row.Children.Add(description);
        return row;
    }
}
