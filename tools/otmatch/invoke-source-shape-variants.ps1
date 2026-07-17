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
    [string]$ObjectCacheDirectory = "",
    [switch]$DisableIncrementalCache,
    [string]$ResultCsvPath = "",
    [switch]$NoRestoreBuild,
    [ValidateRange(1, 3600)]
    [int]$SourceLockTimeoutSeconds = 120,

    [Parameter(DontShow = $true)]
    [string]$BuildScriptOverride = "",
    [Parameter(DontShow = $true)]
    [string]$DiffScriptOverride = ""
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
if (-not $PSBoundParameters.ContainsKey("CandidatePath")) {
    $CandidatePath = Join-Path $BuildOutputDirectory "otwin-match-candidates.dll"
}
if (-not $PSBoundParameters.ContainsKey("CandidateMapPath")) {
    $CandidateMapPath = Join-Path $BuildOutputDirectory "otwin-match-candidates.map"
}
$buildScript = if ([string]::IsNullOrWhiteSpace($BuildScriptOverride)) {
    Join-Path $PSScriptRoot "build-match-candidates.ps1"
} else {
    (Resolve-Path -LiteralPath $BuildScriptOverride).Path
}
$diffScript = if ([string]::IsNullOrWhiteSpace($DiffScriptOverride)) {
    Join-Path $PSScriptRoot "diff-symbol-bytes.ps1"
} else {
    (Resolve-Path -LiteralPath $DiffScriptOverride).Path
}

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

function Enter-CandidateGraphLock {
    $lockPath = Join-Path $repoRoot "artifacts\otmatch\.candidate-graph.lock"
    [void][System.IO.Directory]::CreateDirectory((Split-Path -Parent $lockPath))
    $deadline = [DateTime]::UtcNow.AddSeconds($SourceLockTimeoutSeconds)
    while ($true) {
        try {
            return [System.IO.File]::Open(
                $lockPath,
                [System.IO.FileMode]::OpenOrCreate,
                [System.IO.FileAccess]::ReadWrite,
                [System.IO.FileShare]::None)
        } catch [System.IO.IOException] {
            if ([DateTime]::UtcNow -ge $deadline) {
                throw "Timed out after $SourceLockTimeoutSeconds second(s) waiting for exclusive candidate-graph lock."
            }
            Start-Sleep -Milliseconds 100
        }
    }
}

function Get-ProcessEnvironmentSnapshot {
    $snapshot = @{}
    foreach ($entry in [Environment]::GetEnvironmentVariables("Process").GetEnumerator()) {
        $snapshot[[string]$entry.Key] = [string]$entry.Value
    }
    return $snapshot
}

function Restore-ProcessEnvironment($Snapshot) {
    foreach ($entry in [Environment]::GetEnvironmentVariables("Process").GetEnumerator()) {
        if (-not $Snapshot.ContainsKey([string]$entry.Key)) {
            [Environment]::SetEnvironmentVariable([string]$entry.Key, $null, "Process")
        }
    }
    foreach ($name in $Snapshot.Keys) {
        [Environment]::SetEnvironmentVariable($name, [string]$Snapshot[$name], "Process")
    }
}

function Invoke-CandidateBuild {
    param(
        [string[]]$ChangedSources = @(),
        [switch]$ForceRebuild
    )

    $buildParameters = @{
        Toolchain = $Toolchain
        OutputDirectory = $BuildOutputDirectory
        DefaultOptimization = $DefaultOptimization
        SemanticOptimization = $SemanticOptimization
        ExtraCompileFlags = @($ExtraCompileFlags)
        ExtraLinkFlags = @($ExtraLinkFlags)
        ChangedSource = @($ChangedSources)
        CandidateGraphLockHeld = $true
    }

    if (-not [string]::IsNullOrWhiteSpace($ObjectCacheDirectory)) {
        $buildParameters.ObjectCacheDirectory = $ObjectCacheDirectory
    }
    if ($DisableIncrementalCache) {
        $buildParameters.DisableIncrementalCache = $true
    }
    if ($ForceRebuild) {
        $buildParameters.Rebuild = $true
    }

    # A child script scope preserves native string[] binding (powershell
    # -File cannot reliably transport multiple array values) and avoids one
    # process launch per variant. Restore process environment because the
    # toolchain initializer intentionally mutates PATH/INCLUDE/LIB.
    $environmentSnapshot = Get-ProcessEnvironmentSnapshot
    try {
        & $buildScript @buildParameters
    } finally {
        Restore-ProcessEnvironment $environmentSnapshot
    }
}

function Invoke-Diff([uint64]$OriginalRva, [int]$Size, [string]$CandidateSymbol) {
    # Native stderr is represented as ErrorRecord objects by Windows
    # PowerShell. With the session-wide Stop policy, a diagnostic emitted by a
    # failing diff process can otherwise terminate this assignment before its
    # exit code is captured, obscuring the actionable failure in the CSV.
    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $output = & powershell -NoProfile -ExecutionPolicy Bypass `
            -File $diffScript `
            -OriginalPath (Resolve-RepoPath $OriginalPath) `
            -OriginalRva $OriginalRva `
            -Size $Size `
            -CandidatePath (Resolve-RepoPath $CandidatePath) `
            -CandidateMapPath (Resolve-RepoPath $CandidateMapPath) `
            -CandidateSymbol $CandidateSymbol 2>&1
        $diffExitCode = $LASTEXITCODE
    } finally {
        $ErrorActionPreference = $previousErrorActionPreference
    }

    $text = $output | Out-String
    if ($diffExitCode -ne 0) {
        throw "diff-symbol-bytes.ps1 failed with exit code $diffExitCode`n$text"
    }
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
$sourceLockStream = Enter-CandidateGraphLock
try {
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
    $ResultCsvPath = Join-Path $resultDir "source-shape-variants.csv"
} elseif (-not [System.IO.Path]::IsPathRooted($ResultCsvPath)) {
    $ResultCsvPath = Join-Path $repoRoot $ResultCsvPath
}
[void][System.IO.Directory]::CreateDirectory((Split-Path -Parent $ResultCsvPath))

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
            Invoke-CandidateBuild -ChangedSources @($sourceFullPath)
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
        # Checkpoint after every completed trial so a later process/build/diff
        # failure cannot discard earlier measurements from a long plan.
        $results | Export-Csv -LiteralPath $ResultCsvPath -NoTypeInformation
        $result | Format-List
    }
} finally {
    [System.IO.File]::WriteAllBytes($sourceFullPath, $originalBytes)
    $restoreBuildFailure = $null
    if (-not $NoRestoreBuild) {
        Write-Host "Restored source snapshot; rebuilding baseline candidate..." -ForegroundColor Yellow
        # Preserve the pre-incremental safety contract: the source restored in
        # the finally block is followed by one complete candidate rebuild.
        try {
            Invoke-CandidateBuild -ForceRebuild
        } catch {
            $restoreBuildFailure = $_
        }
    } else {
        Write-Host "Restored source snapshot. Candidate DLL still reflects the last variant build." -ForegroundColor Yellow
    }
    # Preserve every completed trial even when the mandatory restoration build
    # fails. The failure is rethrown after the durable CSV is written.
    $results | Export-Csv -LiteralPath $ResultCsvPath -NoTypeInformation
    if ($null -ne $restoreBuildFailure) {
        throw $restoreBuildFailure
    }
}

Write-Host ("Variant results: {0}" -f $ResultCsvPath)
$results | Sort-Object DiffCount, Variant | Format-Table -AutoSize
} finally {
    $sourceLockStream.Dispose()
}
