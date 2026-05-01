param(
    [string]$ManifestPath = "tools\otmatch\functions.vc40-real-cpp.csv",

    [string[]]$FunctionMetricsPath = @(
        "tools\ghidra\otwin32\output\function_metrics_oregon32_exe.csv",
        "tools\ghidra\otwin32\output\function_metrics_oregon32_dll.csv"
    ),

    [string]$ManifestProgram = "Oregon32.exe",
    [switch]$IncludeNonText
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

function Get-CsvField($Row, [string]$Name) {
    $property = $Row.PSObject.Properties[$Name]
    if ($null -eq $property -or $null -eq $property.Value) {
        return ""
    }

    return [string]$property.Value
}

function Parse-Number([string]$Value, [string]$FieldName, [bool]$AllowEmpty = $false) {
    if ([string]::IsNullOrWhiteSpace($Value)) {
        if ($AllowEmpty) {
            return $null
        }

        throw "Missing required numeric field '$FieldName'."
    }

    $text = $Value.Trim()
    if ($text.StartsWith("0x", [System.StringComparison]::OrdinalIgnoreCase)) {
        return [uint64]::Parse(
            $text.Substring(2),
            [System.Globalization.NumberStyles]::HexNumber,
            [System.Globalization.CultureInfo]::InvariantCulture)
    }

    return [uint64]::Parse(
        $text,
        [System.Globalization.NumberStyles]::Integer,
        [System.Globalization.CultureInfo]::InvariantCulture)
}

function Format-Percent([uint64]$Part, [uint64]$Whole) {
    if ($Whole -eq 0) {
        return "0.00%"
    }

    return ("{0:n2}%" -f (([double]$Part / [double]$Whole) * 100.0))
}

function New-MetricKey([string]$Program, [uint64]$Rva) {
    return ("{0}|0x{1:x}" -f $Program.ToLowerInvariant(), $Rva)
}

$metrics = @()
foreach ($path in $FunctionMetricsPath) {
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        throw "Function metrics file not found: $path. Generate it with tools\ghidra\otwin32\run_function_metrics.ps1."
    }

    $metrics += @(Import-Csv (Resolve-Path -LiteralPath $path).Path)
}

if (-not $IncludeNonText) {
    $metrics = @($metrics | Where-Object {
        [string]::IsNullOrWhiteSpace((Get-CsvField $_ "block")) -or
            (Get-CsvField $_ "block") -ieq ".text"
    })
}

$metricsByKey = @{}
foreach ($row in $metrics) {
    $program = Get-CsvField $row "program"
    $rva = Parse-Number (Get-CsvField $row "original_rva") "metrics.original_rva"
    $key = New-MetricKey $program $rva
    if (-not $metricsByKey.ContainsKey($key)) {
        $metricsByKey[$key] = $row
    }
}

$manifest = @(Import-Csv (Resolve-Path -LiteralPath $ManifestPath).Path)
$matchedKeys = @{}
$missingRows = New-Object System.Collections.Generic.List[string]

foreach ($row in $manifest) {
    $rowProgram = (Get-CsvField $row "program").Trim()
    if ([string]::IsNullOrWhiteSpace($rowProgram)) {
        $rowProgram = $ManifestProgram
    }

    # PE image base differs between Oregon32.exe (0x400000) and OREGON32.DLL
    # (0x10000000), so original_va must be relativized against the matching
    # base when only the VA was provided.
    $imageBase = if ($rowProgram -ieq "OREGON32.DLL") { [uint64]0x10000000 } else { [uint64]0x400000 }

    $rvaText = Get-CsvField $row "original_rva"
    if ([string]::IsNullOrWhiteSpace($rvaText)) {
        $vaText = Get-CsvField $row "original_va"
        if ([string]::IsNullOrWhiteSpace($vaText)) {
            $missingRows.Add((Get-CsvField $row "name"))
            continue
        }

        $rva = (Parse-Number $vaText "manifest.original_va") - $imageBase
    }
    else {
        $rva = Parse-Number $rvaText "manifest.original_rva"
    }

    $key = New-MetricKey $rowProgram $rva
    if ($metricsByKey.ContainsKey($key)) {
        $matchedKeys[$key] = $true
    }
    else {
        $missingRows.Add((Get-CsvField $row "name"))
    }
}

$programRows = $metrics |
    Group-Object { Get-CsvField $_ "program" } |
    Sort-Object Name |
    ForEach-Object {
        $program = $_.Name
        $totalFunctions = [uint64]$_.Group.Count
        $totalInstructions = [uint64]0
        foreach ($row in $_.Group) {
            $totalInstructions += [uint64](Parse-Number (Get-CsvField $row "instruction_count") "metrics.instruction_count")
        }

        $matchedFunctions = [uint64]0
        $matchedInstructions = [uint64]0
        foreach ($row in $_.Group) {
            $rva = Parse-Number (Get-CsvField $row "original_rva") "metrics.original_rva"
            $key = New-MetricKey $program $rva
            if ($matchedKeys.ContainsKey($key)) {
                $matchedFunctions++
                $matchedInstructions += [uint64](Parse-Number (Get-CsvField $row "instruction_count") "metrics.instruction_count")
            }
        }

        [pscustomobject]@{
            program = $program
            matched_funcs = $matchedFunctions
            total_funcs = $totalFunctions
            func_pct = Format-Percent $matchedFunctions $totalFunctions
            matched_instr = $matchedInstructions
            total_instr = $totalInstructions
            instr_pct = Format-Percent $matchedInstructions $totalInstructions
        }
    }

$totalFunctionsAll = [uint64]0
$matchedFunctionsAll = [uint64]0
$totalInstructionsAll = [uint64]0
$matchedInstructionsAll = [uint64]0
foreach ($row in $programRows) {
    $totalFunctionsAll += [uint64]$row.total_funcs
    $matchedFunctionsAll += [uint64]$row.matched_funcs
    $totalInstructionsAll += [uint64]$row.total_instr
    $matchedInstructionsAll += [uint64]$row.matched_instr
}

Write-Host ""
Write-Host "OTWIN decompilation progress metrics"
Write-Host ("Manifest: {0}" -f (Resolve-Path -LiteralPath $ManifestPath).Path)
Write-Host ("Matched manifest rows: {0}" -f $manifest.Count)
if ($missingRows.Count -gt 0) {
    Write-Host ("Manifest rows missing from function metrics: {0}" -f $missingRows.Count)
}

Write-Host ""
$programRows | Format-Table -AutoSize

Write-Host ""
Write-Host ("Overall matched functions:    {0}/{1} ({2})" -f $matchedFunctionsAll, $totalFunctionsAll, (Format-Percent $matchedFunctionsAll $totalFunctionsAll))
Write-Host ("Overall matched instructions: {0}/{1} ({2})" -f $matchedInstructionsAll, $totalInstructionsAll, (Format-Percent $matchedInstructionsAll $totalInstructionsAll))
