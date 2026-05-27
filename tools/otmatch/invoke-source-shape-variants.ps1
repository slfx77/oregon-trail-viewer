param(
    [Parameter(Mandatory = $true)]
    [string]$PlanPath,

    [string]$OriginalPath = "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe",
    [string]$CandidatePath = "artifacts\otmatch\vc40\otwin-match-candidates.dll",
    [string]$CandidateMapPath = "artifacts\otmatch\vc40\otwin-match-candidates.map",
    [string]$BuildOutputDirectory = "artifacts\otmatch\vc40",
    [ValidateSet("LegacyMsvc", "ModernVs")]
    [string]$Toolchain = "LegacyMsvc",
    [string]$DefaultOptimization = "/Od",
    [string]$SemanticOptimization = "/O1",
    [string[]]$ExtraCompileFlags = @(),
    [string[]]$ExtraLinkFlags = @(),
    [string]$ResultCsvPath = "",
    [switch]$NoRestoreBuild
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$buildScript = Join-Path $PSScriptRoot "build-match-candidates.ps1"
$diffScript = Join-Path $PSScriptRoot "diff-symbol-bytes.ps1"

function Resolve-RepoPath([string]$Path) {
    if ([System.IO.Path]::IsPathRooted($Path)) {
        return (Resolve-Path -LiteralPath $Path).Path
    }

    return (Resolve-Path -LiteralPath (Join-Path $repoRoot $Path)).Path
}

function Convert-HexNumber([string]$Value) {
    if ([string]::IsNullOrWhiteSpace($Value)) {
        return [uint64]0
    }

    $text = $Value.Trim()
    if ($text.StartsWith("0x", [System.StringComparison]::OrdinalIgnoreCase)) {
        $text = $text.Substring(2)
    }

    return [uint64]::Parse($text, [System.Globalization.NumberStyles]::HexNumber)
}

function Invoke-CandidateBuild {
    $args = @(
        "-NoProfile",
        "-ExecutionPolicy",
        "Bypass",
        "-File",
        $buildScript,
        "-Toolchain",
        $Toolchain,
        "-OutputDirectory",
        $BuildOutputDirectory,
        "-DefaultOptimization",
        $DefaultOptimization,
        "-SemanticOptimization",
        $SemanticOptimization
    )

    foreach ($flag in $ExtraCompileFlags) {
        $args += "-ExtraCompileFlags"
        $args += $flag
    }
    foreach ($flag in $ExtraLinkFlags) {
        $args += "-ExtraLinkFlags"
        $args += $flag
    }

    & powershell @args
    if ($LASTEXITCODE -ne 0) {
        throw "build-match-candidates.ps1 failed with exit code $LASTEXITCODE"
    }
}

function Invoke-Diff([uint64]$OriginalRva, [int]$Size, [string]$CandidateSymbol) {
    $output = & powershell -NoProfile -ExecutionPolicy Bypass `
        -File $diffScript `
        -OriginalPath (Resolve-RepoPath $OriginalPath) `
        -OriginalRva $OriginalRva `
        -Size $Size `
        -CandidatePath (Resolve-RepoPath $CandidatePath) `
        -CandidateMapPath (Resolve-RepoPath $CandidateMapPath) `
        -CandidateSymbol $CandidateSymbol 2>&1

    $text = $output | Out-String
    $diffCount = $null
    $candidateRva = ""
    $offsets = ""
    if ($text -match 'Candidate RVA:\s+(0x[0-9a-fA-F]+)') {
        $candidateRva = $matches[1]
    }
    if ($text -match 'Differences:\s+([0-9]+)\s*/') {
        $diffCount = [int]$matches[1]
    }
    if ($text -match 'All diff offsets:\s+([^\r\n]+)') {
        $offsets = $matches[1]
    }

    return [pscustomobject]@{
        CandidateRva = $candidateRva
        DiffCount    = $diffCount
        DiffOffsets  = $offsets
        RawOutput    = $text
    }
}

function Get-OptionalJsonValue($Object, [string]$Name, $DefaultValue) {
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) {
        return $DefaultValue
    }

    return $property.Value
}

function Apply-Replacements([string]$Text, $Replacements) {
    if ($null -eq $Replacements) {
        return $Text
    }

    $updated = $Text
    foreach ($replacement in @($Replacements)) {
        $old = [string]$replacement.old
        $new = [string]$replacement.new
        if (-not $updated.Contains($old)) {
            throw "Replacement text was not found: $old"
        }

        $updated = $updated.Replace($old, $new)
    }

    return $updated
}

$planFullPath = Resolve-RepoPath $PlanPath
$plan = Get-Content -LiteralPath $planFullPath -Raw | ConvertFrom-Json
$sourceFullPath = Resolve-RepoPath ([string]$plan.sourcePath)
$sourceEncoding = [System.Text.Encoding]::Default
$originalBytes = [System.IO.File]::ReadAllBytes($sourceFullPath)
$originalText = [System.IO.File]::ReadAllText($sourceFullPath, $sourceEncoding)
$originalRva = Convert-HexNumber ([string]$plan.originalRva)
$size = [int](Convert-HexNumber ([string]$plan.size))
$defaultSymbol = [string](Get-OptionalJsonValue $plan "candidateSymbol" "")
$symbolTemplate = [string](Get-OptionalJsonValue $plan "candidateSymbolTemplate" "")

if ([string]::IsNullOrWhiteSpace($ResultCsvPath)) {
    $resultDir = Join-Path $repoRoot $BuildOutputDirectory
    New-Item -ItemType Directory -Force -Path $resultDir | Out-Null
    $ResultCsvPath = Join-Path $resultDir (
        "source-shape-variants-{0:yyyyMMdd-HHmmss}.csv" -f (Get-Date))
} elseif (-not [System.IO.Path]::IsPathRooted($ResultCsvPath)) {
    $ResultCsvPath = Join-Path $repoRoot $ResultCsvPath
}

$results = @()
try {
    foreach ($variant in @($plan.variants)) {
        $name = [string](Get-OptionalJsonValue $variant "name" "")
        if ([string]::IsNullOrWhiteSpace($name)) {
            throw "Every variant must have a name."
        }

        $candidateSymbol = [string](Get-OptionalJsonValue $variant "candidateSymbol" "")
        if ([string]::IsNullOrWhiteSpace($candidateSymbol) -and
            -not [string]::IsNullOrWhiteSpace($symbolTemplate)) {
            $candidateSymbol = $symbolTemplate.Replace("{name}", $name)
        }
        if ([string]::IsNullOrWhiteSpace($candidateSymbol)) {
            $candidateSymbol = $defaultSymbol
        }
        if ([string]::IsNullOrWhiteSpace($candidateSymbol)) {
            throw "Variant '$name' does not provide a candidate symbol."
        }

        Write-Host ("=== Variant: {0} ===" -f $name) -ForegroundColor Cyan
        $variantText = Apply-Replacements $originalText (
            Get-OptionalJsonValue $variant "replacements" @())
        $appendText = [string](Get-OptionalJsonValue $variant "append" "")
        if (-not [string]::IsNullOrEmpty($appendText)) {
            $variantText += $appendText
        }

        [System.IO.File]::WriteAllText($sourceFullPath, $variantText, $sourceEncoding)

        $status = "OK"
        $diff = $null
        try {
            Invoke-CandidateBuild
            $diff = Invoke-Diff $originalRva $size $candidateSymbol
        } catch {
            $status = "FAIL: $($_.Exception.Message)"
        }

        $result = [pscustomobject]@{
            Variant         = $name
            Status          = $status
            CandidateSymbol = $candidateSymbol
            CandidateRva    = if ($diff) { $diff.CandidateRva } else { "" }
            DiffCount       = if ($diff) { $diff.DiffCount } else { "" }
            DiffOffsets     = if ($diff) { $diff.DiffOffsets } else { "" }
        }
        $results += $result
        $result | Format-List
    }
} finally {
    [System.IO.File]::WriteAllBytes($sourceFullPath, $originalBytes)
    if (-not $NoRestoreBuild) {
        Write-Host "Restored source snapshot; rebuilding baseline candidate..." -ForegroundColor Yellow
        Invoke-CandidateBuild
    } else {
        Write-Host "Restored source snapshot. Candidate DLL still reflects the last variant build." -ForegroundColor Yellow
    }
}

$results | Export-Csv -LiteralPath $ResultCsvPath -NoTypeInformation
Write-Host ("Variant results: {0}" -f $ResultCsvPath)
$results | Sort-Object DiffCount, Variant | Format-Table -AutoSize
