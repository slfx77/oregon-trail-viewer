<#
.SYNOPSIS
Checks one launched OTV window through process-owned UI Automation.
.PARAMETER OriginalResourceThumbnails
Adds a bounded original-resource gallery journey for OREGON32.DLL: bitmap
descriptor 0x04B1, type 0x07D2, language 0x0409, with a 620 by 420 decoded preview.
Checks thumbnail/list modes, source refresh and normal shutdown. This does not
inject cleanup failures or establish pixel fidelity or persistent cache reuse.
Requires the English UI and a display of at least 1920 by 1080 pixels.
#>
param(
    [string]$Executable = (Join-Path $PSScriptRoot '../../src/OregonTrailViewer/bin/Release/net10.0-windows10.0.19041.0/win-x64/OregonTrailViewer.exe'),
    [string]$Source,
    [switch]$OriginalResourceThumbnails
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName UIAutomationClient
Add-Type -AssemblyName UIAutomationTypes
$exePath = (Resolve-Path -LiteralPath $Executable).Path
$launch = @{ FilePath = $exePath; PassThru = $true; WindowStyle = 'Hidden' }
if ($Source) {
    $folderPath = (Resolve-Path -LiteralPath $Source).Path
    if (-not (Test-Path -LiteralPath $folderPath)) { throw 'Source must be a file or directory.' }
    $launch.ArgumentList = @('--gui', ('"' + $folderPath + '"'))
}
if ($OriginalResourceThumbnails) {
    if (-not $Source -or -not (Test-Path -LiteralPath $folderPath -PathType Leaf) -or
        [IO.Path]::GetFileName($folderPath) -ine 'OREGON32.DLL') {
        throw 'OriginalResourceThumbnails requires the original OREGON32.DLL as Source.'
    }
    $launch.WindowStyle = 'Normal'
}
$process = Start-Process @launch
$failure = $null
try {
    $deadline = [DateTime]::UtcNow.AddSeconds(30)
    do {
        Start-Sleep -Milliseconds 200
        $process.Refresh()
        if ($process.HasExited) { throw "GUI exited during startup: $($process.ExitCode)" }
    } until ($process.MainWindowHandle -ne 0 -or [DateTime]::UtcNow -ge $deadline)
    if ($process.MainWindowHandle -eq 0) { throw 'No GUI window appeared.' }
    $window = [System.Windows.Automation.AutomationElement]::FromHandle($process.MainWindowHandle)
    if ($window.Current.ProcessId -ne $process.Id) { throw 'Main window does not belong to the launched process.' }
    $journeyDeadline = [DateTime]::UtcNow.AddSeconds(180)
    function Find-ById([string]$id) {
        $condition = [System.Windows.Automation.AndCondition]::new(
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::AutomationIdProperty, $id),
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ProcessIdProperty, $process.Id))
        $matches = $window.FindAll([System.Windows.Automation.TreeScope]::Descendants, $condition)
        foreach ($match in $matches) { if (-not $match.Current.IsOffscreen) { return $match } }
        if ($matches.Count) { return $matches[0] }
    }
    function Wait-State([string]$stage, [scriptblock]$probe) {
        Write-Host "Stage: $stage"
        $until = [DateTime]::UtcNow.AddSeconds(30)
        do {
            $process.Refresh()
            if ($process.HasExited) { throw "Owned process exited during $stage ($($process.ExitCode))." }
            try { $value = & $probe; if ($value) { return $value } }
            catch [System.Windows.Automation.ElementNotAvailableException] { }
            Start-Sleep -Milliseconds 150
        } while ([DateTime]::UtcNow -lt $until -and [DateTime]::UtcNow -lt $journeyDeadline)
        throw "Owned UIA check timed out during $stage."
    }
    function Assert-Owned($control) {
        if (-not $control -or $control.Current.ProcessId -ne $process.Id -or
            $control.Current.IsOffscreen -or -not $control.Current.IsEnabled) {
            throw 'Expected an enabled visible control in the launched process.'
        }
    }
    function Invoke-Button($button) {
        Assert-Owned $button
        $invoke = $button.GetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern)
        $invoke.Invoke()
        Start-Sleep -Milliseconds 250
    }
    function Select-View([string]$view) {
        $item = Find-ById "Explore.$view"
        if ($null -eq $item) { throw "Native Explore.$view item was absent." }
        Assert-Owned $item
        $selection = $item.GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern)
        $selection.Select()
        Start-Sleep -Milliseconds 250
        if (-not $selection.Current.IsSelected) { throw "Native Explore.$view did not select." }
    }
    function Set-Navigation([bool]$expanded) {
        $toggle = Wait-State 'application navigation toggle' { Find-ById 'TogglePaneButton' }
        Assert-Owned $toggle
        $openName = 'Open Navigation'
        $closedName = 'Close Navigation'
        if ($toggle.Current.Name -notin @($openName, $closedName)) { throw 'Unknown navigation toggle state; English UI is required.' }
        $expected = if ($expanded) { $closedName } else { $openName }
        if ($toggle.Current.Name -ne $expected) { Invoke-Button $toggle }
        $null = Wait-State "application navigation expanded=$expanded" {
            $current = Find-ById 'TogglePaneButton'
            $current -and $current.Current.Name -eq $expected
        }
    }
    function Find-ButtonByName([string]$name) {
        $condition = [System.Windows.Automation.AndCondition]::new(
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::NameProperty, $name),
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ControlTypeProperty,
                [System.Windows.Automation.ControlType]::Button))
        return $window.FindFirst([System.Windows.Automation.TreeScope]::Descendants, $condition)
    }
    do {
        $open = Find-ById 'Explore.OpenFolder'
        if ($null -ne $open) { break }
        Start-Sleep -Milliseconds 200
    } until ([DateTime]::UtcNow -ge $deadline)
    if ($null -eq $open) { throw 'Shared source header was absent.' }
    if ($OriginalResourceThumbnails) {
        $window.GetCurrentPattern([System.Windows.Automation.WindowPattern]::Pattern).SetWindowVisualState(
            [System.Windows.Automation.WindowVisualState]::Maximized)
        $null = Wait-State 'window at least 1920 by 1080' {
            $bounds = $window.Current.BoundingRectangle
            $bounds.Width -ge 1920 -and $bounds.Height -ge 1080
        }
        Set-Navigation $true
    }
    foreach ($view in @('assets', 'data', 'assets', 'data')) {
        Select-View $view
        Write-Output "Selected Explore.$view"
    }
    $maps = Find-ById 'Explore.maps'
    if ($null -ne $maps -and -not $maps.Current.IsOffscreen) { throw 'Unsupported map view was exposed.' }
    $sourceButtons = $window.FindAll([System.Windows.Automation.TreeScope]::Descendants,
        [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::NameProperty, $open.Current.Name))
    if ($sourceButtons.Count -ne 1) { throw "Expected one source picker, found $($sourceButtons.Count)." }
    if ($Source -and -not $OriginalResourceThumbnails) {
        $refresh = $window.FindFirst([System.Windows.Automation.TreeScope]::Descendants,
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::NameProperty, 'Refresh'))
        if ($null -eq $refresh -or -not $refresh.Current.IsEnabled) { throw 'Startup folder was not published.' }
        $catalog = Find-ById 'Explore.Catalog'
        $item = $null
        $deadline = [DateTime]::UtcNow.AddSeconds(30)
        do {
            $item = $catalog.FindFirst([System.Windows.Automation.TreeScope]::Descendants,
                [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ControlTypeProperty,
                    [System.Windows.Automation.ControlType]::ListItem))
            if ($null -ne $item) { break }
            Start-Sleep -Milliseconds 200
        } until ([DateTime]::UtcNow -ge $deadline)
        if ($null -eq $item) { throw 'Source catalog remained empty.' }
        Assert-Owned $item
        $item.GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern).Select()
        Start-Sleep -Milliseconds 200
        $metadata = (Find-ById 'Explore.Metadata').GetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern).Current.Value
        if ($metadata -notmatch '"Id"' -or $metadata -notmatch '"Resource"') { throw 'Resource identity metadata was absent.' }
        Write-Output 'Original-resource identity metadata is available in Data.'
        Select-View assets
        $tree = $window.FindFirst([System.Windows.Automation.TreeScope]::Descendants,
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ControlTypeProperty,
                [System.Windows.Automation.ControlType]::Tree))
        if ($null -eq $tree) { throw 'Converter tree was absent.' }
        $checks = $tree.FindAll([System.Windows.Automation.TreeScope]::Descendants,
            [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ControlTypeProperty,
                [System.Windows.Automation.ControlType]::CheckBox))
        if ($checks.Count -lt 1) { throw 'Expected asset selection checkboxes.' }
        $checkControl = $checks[[Math]::Min(1, $checks.Count - 1)]
        Assert-Owned $checkControl
        $check = $checkControl.GetCurrentPattern([System.Windows.Automation.TogglePattern]::Pattern)
        $previous = $check.Current.ToggleState
        $check.Toggle()
        Start-Sleep -Milliseconds 200
        if ($check.Current.ToggleState -eq $previous) { throw 'Resource checkbox did not change state.' }
        Select-View data
        Select-View assets
        if ($check.Current.ToggleState -eq $previous) { throw 'Switching views reset resource selection.' }
        Write-Output 'Resource checkbox selection persists across Data/Assets navigation.'
        Select-View data
        Invoke-Button $refresh
        Write-Output 'Startup source opened and refreshed.'
    }
    if ($OriginalResourceThumbnails) {
        function Assert-SourceIdentity {
            $path = Find-ById 'Explore.SourcePath'
            Assert-Owned $path
            $value = $path.GetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern).Current.Value
            if ($value -ine $folderPath) { throw "Displayed source changed: $value" }
        }
        function Set-GalleryMode([bool]$thumbnails) {
            $id = if ($thumbnails) { 'Browser.View.Thumbnails' } else { 'Browser.View.List' }
            $button = Wait-State "enabled $id" {
                $current = Find-ById $id
                if ($current -and $current.Current.IsEnabled -and -not $current.Current.IsOffscreen) { return $current }
            }
            Assert-Owned $button
            $toggle = $button.GetCurrentPattern([System.Windows.Automation.TogglePattern]::Pattern)
            if ($toggle.Current.ToggleState -ne [System.Windows.Automation.ToggleState]::On) {
                $invoke = $null
                if ($button.TryGetCurrentPattern([System.Windows.Automation.InvokePattern]::Pattern, [ref]$invoke)) { $invoke.Invoke() }
                else { $toggle.Toggle() }
            }
            $null = Wait-State "selected $id" {
                $current = Find-ById $id
                # ThumbnailGallery is a peerless UserControl; its native GridView owns the UIA surface.
                $gallery = Find-ById 'Gallery'
                $tree = Find-ById 'Assets.Tree'
                if (-not $current -or $current.GetCurrentPattern([System.Windows.Automation.TogglePattern]::Pattern).Current.ToggleState -ne
                    [System.Windows.Automation.ToggleState]::On) { return }
                if ($thumbnails) { $gallery -and -not $gallery.Current.IsOffscreen -and (-not $tree -or $tree.Current.IsOffscreen) }
                else { $tree -and -not $tree.Current.IsOffscreen -and (-not $gallery -or $gallery.Current.IsOffscreen) }
            }
            Assert-SourceIdentity
        }
        function Find-OriginalTile {
            $gallery = Find-ById 'Gallery'
            if (-not $gallery -or $gallery.Current.IsOffscreen) { return }
            $condition = [System.Windows.Automation.AndCondition]::new(
                [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::NameProperty,
                    'Bitmap descriptor 0x04B1'),
                [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ProcessIdProperty, $process.Id))
            $matches = @($gallery.FindAll([System.Windows.Automation.TreeScope]::Descendants, $condition) | Where-Object {
                $selection = $null
                -not $_.Current.IsOffscreen -and
                    $_.TryGetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern, [ref]$selection)
            })
            if ($matches.Count -gt 1) { throw 'Original bitmap tile is ambiguous.' }
            if ($matches.Count -ne 1) { return }
            $tile = $matches[0]
            $identity = $tile.Current.HelpText -split '\r?\n'
            foreach ($field in @($folderPath, 'BitmapDescriptor', 'ResourceTypeId=0x07D2',
                'ResourceNameId=0x04B1', 'Resource language: 0x0409')) {
                if ($identity -notcontains $field) { throw "Original bitmap identity field is missing: $field" }
            }
            return $tile
        }
        function Wait-OriginalPreview {
            $null = Wait-State 'selected original bitmap and decoded 620 by 420 preview' {
                $tile = Find-OriginalTile
                if (-not $tile -or -not $tile.GetCurrentPattern(
                    [System.Windows.Automation.SelectionItemPattern]::Pattern).Current.IsSelected) { return }
                $preview = Find-ById 'Assets.ImagePreview'
                if (-not $preview -or $preview.Current.IsOffscreen) { return }
                $dimension = $preview.FindFirst([System.Windows.Automation.TreeScope]::Descendants,
                    [System.Windows.Automation.AndCondition]::new(
                        [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::NameProperty,
                            "620 $([char]0xD7) 420"),
                        [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ProcessIdProperty, $process.Id)))
                $viewport = Find-ById 'Image.Viewport'
                $dimension -and -not $dimension.Current.IsOffscreen -and $viewport -and
                    -not $viewport.Current.IsOffscreen -and $viewport.Current.BoundingRectangle.Width -gt 0 -and
                    $viewport.Current.BoundingRectangle.Height -gt 0
            }
            Assert-SourceIdentity
        }
        Select-View assets
        $search = Wait-State 'asset search control' {
            $current = Find-ById 'Browser.Search'
            if ($current -and -not $current.Current.IsOffscreen -and $current.Current.IsEnabled) { return $current }
        }
        Assert-Owned $search
        $search.GetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern).SetValue('0x04B1')
        Set-GalleryMode $true
        $tile = Wait-State 'exact original bitmap thumbnail tile' { Find-OriginalTile }
        Assert-Owned $tile
        $tile.GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern).Select()
        Wait-OriginalPreview
        Set-GalleryMode $false
        Set-GalleryMode $true
        # A mode roundtrip must retain logical selection; do not select a replacement to hide a reset.
        Wait-OriginalPreview
        Select-View data
        Select-View assets
        Wait-OriginalPreview
        $refresh = Find-ById 'Explore.Refresh'
        Invoke-Button $refresh
        # Refresh deliberately clears preview focus and creates a new source opening.
        $tile = Wait-State 'refreshed original bitmap with retired preview focus' {
            $current = Find-OriginalTile
            if ($current -and -not $current.GetCurrentPattern(
                [System.Windows.Automation.SelectionItemPattern]::Pattern).Current.IsSelected) { return $current }
        }
        Assert-SourceIdentity
        Assert-Owned $tile
        $tile.GetCurrentPattern([System.Windows.Automation.SelectionItemPattern]::Pattern).Select()
        Wait-OriginalPreview
        Set-Navigation $false
        Wait-OriginalPreview
        Write-Output 'Observed original bitmap gallery: type 0x07D2/name 0x04B1/language 0x0409; decoded preview 620 by 420; source identity retained through view changes and refresh.'
        Write-Output 'Thumbnail mode and selected image presentation were observed through UIA; pixel fidelity, cache reuse and failed-cleanup retry were not tested.'
    }
    $errors = $window.FindAll([System.Windows.Automation.TreeScope]::Descendants,
        [System.Windows.Automation.PropertyCondition]::new([System.Windows.Automation.AutomationElement]::ControlTypeProperty,
            [System.Windows.Automation.ControlType]::Text)) | Where-Object { $_.Current.Name -like 'Error:*' }
    if ($errors) { throw ($errors | ForEach-Object { $_.Current.Name } | Out-String) }
}
catch { $failure = $_ }
finally {
    try {
        $process.Refresh()
        if ($process.HasExited -and -not $failure) { throw 'Owned process exited before the normal-close request.' }
        if (-not $process.HasExited) {
            if (-not $process.CloseMainWindow()) { throw 'Owned window rejected normal close.' }
            if (-not $process.WaitForExit(15000)) { throw 'Owned process did not shut down normally within 15 seconds.' }
        }
        if ($process.ExitCode -ne 0) { throw "Owned process exited with code $($process.ExitCode)." }
    }
    catch {
        if ($failure) { Write-Host "Shutdown failure: $($_.Exception.Message)" }
        else { $failure = $_ }
        $process.Refresh()
        if (-not $process.HasExited) {
            # Terminate only the launched process; forced cleanup never turns a failed run into a pass.
            $process.Kill()
        }
    }
    $process.Dispose()
}
if ($failure) { throw $failure }
Write-Output 'Explore startup/navigation smoke passed; owned process closed normally.'
