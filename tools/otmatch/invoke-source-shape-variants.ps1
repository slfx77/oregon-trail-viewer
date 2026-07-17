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
    [string]$EvidenceJsonPath = "",
    [switch]$NoRestoreBuild,
    [ValidateRange(1, 240)]
    [int]$StopLossMinutes = 45,
    [ValidateRange(1, 100)]
    [int]$MaxNoImprovementVariants = 8,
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

function Test-PathInsideRoot {
    param(
        [string]$Path,
        [string]$Root
    )

    $prefix = $Root.TrimEnd('\', '/') +
        [System.IO.Path]::DirectorySeparatorChar
    return $Path.StartsWith(
        $prefix,
        [System.StringComparison]::OrdinalIgnoreCase)
}

function Get-ConfiguredFullPath {
    param([string]$Path)

    if ([System.IO.Path]::IsPathRooted($Path)) {
        return [System.IO.Path]::GetFullPath($Path)
    }
    return [System.IO.Path]::GetFullPath((Join-Path $repoRoot $Path))
}

function Assert-NoOutputReparseTraversal {
    param([string]$Path)

    $currentPath = [System.IO.Path]::GetFullPath($Path)
    while (-not (Test-Path -LiteralPath $currentPath)) {
        $parentPath = Split-Path -Parent $currentPath
        if ([string]::IsNullOrWhiteSpace($parentPath) -or
            $parentPath.Equals(
                $currentPath,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            throw "Runner output path has no existing repository ancestor: '$Path'."
        }
        $currentPath = $parentPath
    }

    $current = Get-Item -LiteralPath $currentPath -Force
    while ($null -ne $current) {
        if (($current.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
            throw "Runner output path cannot traverse reparse point '$($current.FullName)'."
        }
        if ($current.FullName.Equals(
                $repoRoot,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            return
        }
        $parentPath = Split-Path -Parent $current.FullName
        if ([string]::IsNullOrWhiteSpace($parentPath) -or
            $parentPath.Equals(
                $current.FullName,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            break
        }
        $current = Get-Item -LiteralPath $parentPath -Force
    }
    throw "Runner output path is not rooted beneath the repository: '$Path'."
}

function Assert-SafeRunnerOutputPaths {
    param(
        [string]$ResultPath,
        [string]$EvidencePath,
        [hashtable]$ReservedPaths
    )

    $outputPaths = [ordered]@{
        result_csv = [System.IO.Path]::GetFullPath($ResultPath)
        evidence_json = [System.IO.Path]::GetFullPath($EvidencePath)
    }
    if ($outputPaths.result_csv.Equals(
            $outputPaths.evidence_json,
            [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "ResultCsvPath and EvidenceJsonPath must be distinct files."
    }

    $allowedRoots = @(
        (Join-Path $repoRoot "a"),
        (Join-Path $repoRoot "artifacts")
    )
    foreach ($entry in $outputPaths.GetEnumerator()) {
        $path = [string]$entry.Value
        if (Test-Path -LiteralPath $path -PathType Container) {
            throw "Runner output '$($entry.Key)' must name a file, not a directory: '$path'."
        }
        $insideAllowedRoot = @($allowedRoots | Where-Object {
                Test-PathInsideRoot $path ([System.IO.Path]::GetFullPath($_))
            }).Count -ne 0
        if (-not $insideAllowedRoot) {
            throw ("Runner output '$($entry.Key)' must remain beneath the " +
                "repository's ignored a/ or artifacts/ roots: '$path'.")
        }
        Assert-NoOutputReparseTraversal $path

        $relativePath = $path.Substring($repoRoot.Length).
            TrimStart('\', '/').Replace('\', '/')
        & git -C $repoRoot check-ignore --quiet -- $relativePath 2>$null
        if ($LASTEXITCODE -ne 0) {
            throw "Runner output is not Git-ignored: '$relativePath'."
        }

        foreach ($reserved in $ReservedPaths.GetEnumerator()) {
            if ([string]::IsNullOrWhiteSpace([string]$reserved.Value)) {
                continue
            }
            $reservedPath = [System.IO.Path]::GetFullPath([string]$reserved.Value)
            if ($path.Equals(
                    $reservedPath,
                    [System.StringComparison]::OrdinalIgnoreCase)) {
                throw ("Runner output '$($entry.Key)' aliases reserved " +
                    "$($reserved.Key) path '$reservedPath'.")
            }
        }
    }
}

function Assert-NoReparseTraversal {
    param([string]$Path)

    $current = Get-Item -LiteralPath $Path -Force
    while ($null -ne $current) {
        if (($current.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
            throw "Source-shape source cannot traverse reparse point '$($current.FullName)'."
        }
        if ($current.FullName.Equals(
                $repoRoot,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            return
        }
        $parentPath = Split-Path -Parent $current.FullName
        if ([string]::IsNullOrWhiteSpace($parentPath) -or
            $parentPath.Equals(
                $current.FullName,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            break
        }
        $current = Get-Item -LiteralPath $parentPath -Force
    }
    throw "Source-shape source is not rooted beneath the repository."
}

function Assert-SafeSourceShapePath {
    param([string]$Path)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        throw "Source-shape source must be an existing regular .cpp file: '$Path'."
    }
    $sourceFile = Get-Item -LiteralPath $Path -Force
    if (-not ($sourceFile -is [System.IO.FileInfo]) -or
        -not $sourceFile.Extension.Equals(
            ".cpp",
            [System.StringComparison]::OrdinalIgnoreCase) -or
        ($sourceFile.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
        throw "Source-shape source must be a regular non-reparse .cpp file: '$Path'."
    }
    if (-not (Test-PathInsideRoot $sourceFile.FullName $repoRoot)) {
        throw "Source-shape source must remain inside the repository: '$($sourceFile.FullName)'."
    }
    Assert-NoReparseTraversal $sourceFile.FullName

    if ([string]::IsNullOrWhiteSpace($BuildScriptOverride)) {
        $defaultSourceRoot = Join-Path $repoRoot "src\otwin"
        if (-not (Test-PathInsideRoot $sourceFile.FullName $defaultSourceRoot) -or
            $sourceFile.Name -like '*_notes.cpp') {
            throw ("Production source-shape source is not part of the default " +
                "src/otwin candidate graph: '$($sourceFile.FullName)'.")
        }
        return
    }

    $relativePath = $sourceFile.FullName.Substring($repoRoot.Length).
        TrimStart('\', '/').Replace('\', '/')
    & git -C $repoRoot check-ignore --quiet -- $relativePath 2>$null
    if ($LASTEXITCODE -ne 0) {
        throw ("Override source-shape fixtures must be repository-contained, " +
            "Git-ignored .cpp files: '$relativePath'.")
    }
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
        [switch]$ForceRebuild,
        [switch]$Focused,
        [switch]$TrustValidatedGraph,
        [switch]$ForceMainRelink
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
    if ($Focused) {
        $buildParameters.FocusedChangedSource = $true
    }
    if ($TrustValidatedGraph) {
        $buildParameters.FocusedGraphAlreadyValidated = $true
    }
    if ($ForceMainRelink) {
        $buildParameters.ForceMainRelink = $true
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

function Invoke-Diff(
    [uint64]$OriginalRva,
    [int]$Size,
    [string]$CandidateSymbol,
    [string]$Mask
) {
    # Native stderr is represented as ErrorRecord objects by Windows
    # PowerShell. With the session-wide Stop policy, a diagnostic emitted by a
    # failing diff process can otherwise terminate this assignment before its
    # exit code is captured, obscuring the actionable failure in the CSV.
    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $diffArguments = @(
            "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $diffScript,
            "-OriginalPath", (Resolve-RepoPath $OriginalPath),
            "-OriginalRva", [string]$OriginalRva,
            "-Size", [string]$Size,
            "-CandidatePath", (Resolve-RepoPath $CandidatePath),
            "-CandidateMapPath", (Resolve-RepoPath $CandidateMapPath),
            "-CandidateSymbol", $CandidateSymbol)
        if (-not [string]::IsNullOrWhiteSpace($Mask)) {
            $diffArguments += @("-Mask", $Mask)
        }
        $output = & powershell @diffArguments 2>&1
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
    $hardDiffCount = $null
    $hardComparedBytes = $Size
    $hardOffsets = ""
    if ($text -match 'Candidate RVA:\s+(0x[0-9a-fA-F]+)') {
        $candidateRva = $matches[1]
    }
    if ($text -match 'Differences:\s+([0-9]+)\s*/') {
        $diffCount = [int]$matches[1]
    }
    if ($text -match 'All diff offsets:\s+([^\r\n]+)') {
        $offsets = $matches[1]
    }
    if ($text -match 'Hard differences:\s+([0-9]+)\s*/\s*([0-9]+)') {
        $hardDiffCount = [int]$matches[1]
        $hardComparedBytes = [int]$matches[2]
    }
    if ($text -match 'All hard diff offsets:\s+([^\r\n]+)') {
        $hardOffsets = $matches[1]
    }
    if ($null -eq $hardDiffCount) {
        $hardDiffCount = $diffCount
    }

    return [pscustomobject]@{
        CandidateRva = $candidateRva
        DiffCount    = $diffCount
        DiffOffsets  = $offsets
        HardDiffCount = $hardDiffCount
        HardComparedBytes = $hardComparedBytes
        HardDiffOffsets = $hardOffsets
        RawOutput    = $text
    }
}

function Get-BytesSha256Hex([byte[]]$Bytes) {
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return [System.BitConverter]::ToString($sha.ComputeHash($Bytes)).Replace("-", "").ToLowerInvariant()
    } finally {
        $sha.Dispose()
    }
}

function Get-FileSha256Hex([string]$Path) {
    return Get-BytesSha256Hex ([System.IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Path).Path))
}

function Clear-ByteRange([byte[]]$Bytes, [int]$Offset, [int]$Length) {
    if ($Offset -lt 0 -or $Length -lt 0 -or $Offset + $Length -gt $Bytes.Length) {
        throw "Cannot normalize byte range $Offset..$($Offset + $Length - 1) in a $($Bytes.Length)-byte file."
    }
    for ($index = 0; $index -lt $Length; $index++) {
        $Bytes[$Offset + $index] = 0
    }
}

function Convert-PeRvaToFileOffset(
    [byte[]]$Bytes,
    [int]$PeOffset,
    [int]$OptionalHeaderOffset,
    [uint32]$Rva
) {
    if ($Rva -eq 0) {
        return -1
    }

    $sectionCount = [BitConverter]::ToUInt16($Bytes, $PeOffset + 6)
    $optionalHeaderSize = [BitConverter]::ToUInt16($Bytes, $PeOffset + 20)
    $sectionOffset = $OptionalHeaderOffset + $optionalHeaderSize
    for ($sectionIndex = 0; $sectionIndex -lt $sectionCount; $sectionIndex++) {
        $entryOffset = $sectionOffset + (40 * $sectionIndex)
        if ($entryOffset + 40 -gt $Bytes.Length) {
            throw "PE section table extends beyond the candidate file."
        }
        $virtualSize = [BitConverter]::ToUInt32($Bytes, $entryOffset + 8)
        $virtualAddress = [BitConverter]::ToUInt32($Bytes, $entryOffset + 12)
        $rawSize = [BitConverter]::ToUInt32($Bytes, $entryOffset + 16)
        $rawOffset = [BitConverter]::ToUInt32($Bytes, $entryOffset + 20)
        $mappedSize = [Math]::Max([uint64]$virtualSize, [uint64]$rawSize)
        if ([uint64]$Rva -ge [uint64]$virtualAddress -and
            [uint64]$Rva -lt ([uint64]$virtualAddress + $mappedSize)) {
            $fileOffset = [uint64]$rawOffset + ([uint64]$Rva - [uint64]$virtualAddress)
            if ($fileOffset -ge [uint64]$Bytes.Length) {
                throw "PE RVA 0x$($Rva.ToString('x')) maps beyond the candidate file."
            }
            return [int]$fileOffset
        }
    }
    return -1
}

function Get-NormalizedPeSha256Hex([string]$Path) {
    [byte[]]$bytes = [System.IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Path).Path)
    if ($bytes.Length -lt 64 -or $bytes[0] -ne 0x4d -or $bytes[1] -ne 0x5a) {
        return Get-BytesSha256Hex $bytes
    }

    $peOffset = [BitConverter]::ToInt32($bytes, 0x3c)
    if ($peOffset -lt 0 -or $peOffset + 24 -gt $bytes.Length -or
        $bytes[$peOffset] -ne 0x50 -or $bytes[$peOffset + 1] -ne 0x45 -or
        $bytes[$peOffset + 2] -ne 0 -or $bytes[$peOffset + 3] -ne 0) {
        return Get-BytesSha256Hex $bytes
    }

    # LINK 4.x writes wall-clock values into the COFF header, export directory,
    # IMAGE_DEBUG_DIRECTORY records, and NB10 CodeView record. It also leaves
    # the documented IMAGE_DEBUG_MISC.Reserved[3] bytes uninitialized. Those
    # fields can change across a faithful relink even when every section and
    # symbol byte is identical. Normalize only those validated fields.
    Clear-ByteRange $bytes ($peOffset + 8) 4
    $optionalHeaderOffset = $peOffset + 24
    $magic = [BitConverter]::ToUInt16($bytes, $optionalHeaderOffset)
    $directoryCountOffset = if ($magic -eq 0x10b) {
        $optionalHeaderOffset + 92
    } elseif ($magic -eq 0x20b) {
        $optionalHeaderOffset + 108
    } else {
        return Get-BytesSha256Hex $bytes
    }
    $directoryOffset = $directoryCountOffset + 4
    $directoryCount = [BitConverter]::ToUInt32($bytes, $directoryCountOffset)

    if ($directoryCount -gt 0 -and $directoryOffset + 8 -le $bytes.Length) {
        $exportRva = [BitConverter]::ToUInt32($bytes, $directoryOffset)
        $exportOffset = Convert-PeRvaToFileOffset $bytes $peOffset $optionalHeaderOffset $exportRva
        if ($exportOffset -ge 0 -and $exportOffset + 8 -le $bytes.Length) {
            Clear-ByteRange $bytes ($exportOffset + 4) 4
        }
    }

    if ($directoryCount -gt 6 -and $directoryOffset + 56 -le $bytes.Length) {
        $debugDirectoryOffset = $directoryOffset + (6 * 8)
        $debugRva = [BitConverter]::ToUInt32($bytes, $debugDirectoryOffset)
        $debugSize = [BitConverter]::ToUInt32($bytes, $debugDirectoryOffset + 4)
        $debugOffset = Convert-PeRvaToFileOffset $bytes $peOffset $optionalHeaderOffset $debugRva
        if ($debugOffset -ge 0) {
            $debugCount = [Math]::Floor([double]$debugSize / 28)
            for ($debugIndex = 0; $debugIndex -lt $debugCount; $debugIndex++) {
                $entryOffset = $debugOffset + (28 * $debugIndex)
                if ($entryOffset + 28 -gt $bytes.Length) {
                    throw "PE debug directory extends beyond the candidate file."
                }
                Clear-ByteRange $bytes ($entryOffset + 4) 4
                $debugType = [BitConverter]::ToUInt32($bytes, $entryOffset + 12)
                $debugDataSize = [BitConverter]::ToUInt32($bytes, $entryOffset + 16)
                $debugDataOffset = [BitConverter]::ToUInt32($bytes, $entryOffset + 24)
                if ($debugType -eq 2 -and $debugDataSize -ge 12 -and
                    [uint64]$debugDataOffset + 12 -le [uint64]$bytes.Length -and
                    $bytes[$debugDataOffset] -eq 0x4e -and
                    $bytes[$debugDataOffset + 1] -eq 0x42 -and
                    $bytes[$debugDataOffset + 2] -eq 0x31 -and
                    $bytes[$debugDataOffset + 3] -eq 0x30) {
                    Clear-ByteRange $bytes ([int]$debugDataOffset + 8) 4
                }
                if ($debugType -eq 4 -and $debugDataSize -ge 12 -and
                    [uint64]$debugDataOffset + [uint64]$debugDataSize -le
                        [uint64]$bytes.Length) {
                    $miscDataType = [BitConverter]::ToUInt32($bytes, [int]$debugDataOffset)
                    $miscLength = [BitConverter]::ToUInt32($bytes, [int]$debugDataOffset + 4)
                    $miscUnicode = $bytes[[int]$debugDataOffset + 8]
                    if ($miscDataType -eq 1 -and
                        $miscLength -ge 12 -and
                        $miscLength -le $debugDataSize -and
                        ($miscUnicode -eq 0 -or $miscUnicode -eq 1)) {
                        Clear-ByteRange $bytes ([int]$debugDataOffset + 9) 3
                    }
                }
            }
        }
    }

    return Get-BytesSha256Hex $bytes
}

function Get-NormalizedMapSha256Hex([string]$Path) {
    $resolvedPath = (Resolve-Path -LiteralPath $Path).Path
    $text = [System.IO.File]::ReadAllText($resolvedPath)
    $normalized = [regex]::Replace(
        $text,
        '(?m)^ Timestamp is [0-9a-f]{8} \((?:Sun|Mon|Tue|Wed|Thu|Fri|Sat) ' +
            '(?:Jan|Feb|Mar|Apr|May|Jun|Jul|Aug|Sep|Oct|Nov|Dec) ' +
            '(?: [1-9]|[12][0-9]|3[01]) [0-2][0-9]:[0-5][0-9]:' +
            '[0-5][0-9] [0-9]{4}\)\r?$',
        ' Timestamp is <normalized>')
    return Get-BytesSha256Hex ([System.Text.Encoding]::UTF8.GetBytes($normalized))
}

function Get-OptionalJsonValue($Object, [string]$Name, $DefaultValue) {
    $property = $Object.PSObject.Properties[$Name]
    if ($null -eq $property) {
        return $DefaultValue
    }

    return $property.Value
}

function Get-OptionalJsonAliasValue {
    param(
        $Object,
        [string[]]$Names,
        $DefaultValue
    )

    foreach ($name in $Names) {
        $property = $Object.PSObject.Properties[$name]
        if ($null -ne $property) {
            return $property.Value
        }
    }
    return $DefaultValue
}

function Write-JsonAtomically {
    param(
        [string]$Path,
        $Value
    )

    $directory = Split-Path -Parent $Path
    [void][System.IO.Directory]::CreateDirectory($directory)
    $temporaryPath = Join-Path $directory (
        ".{0}.{1}.tmp" -f (Split-Path -Leaf $Path), [Guid]::NewGuid().ToString("N"))
    $backupPath = $temporaryPath + ".bak"
    try {
        [System.IO.File]::WriteAllText(
            $temporaryPath,
            (($Value | ConvertTo-Json -Depth 8) + "`n"),
            (New-Object System.Text.UTF8Encoding($false)))
        if (Test-Path -LiteralPath $Path -PathType Leaf) {
            [System.IO.File]::Replace($temporaryPath, $Path, $backupPath, $true)
        } else {
            [System.IO.File]::Move($temporaryPath, $Path)
        }
    } finally {
        if (Test-Path -LiteralPath $temporaryPath -PathType Leaf) {
            Remove-Item -LiteralPath $temporaryPath -Force
        }
        if (Test-Path -LiteralPath $backupPath -PathType Leaf) {
            Remove-Item -LiteralPath $backupPath -Force
        }
    }
}

function Get-CanonicalIdentityKey {
    param(
        [string]$Program,
        [string]$OriginalRvaText,
        [uint64]$OriginalRva
    )

    if ([string]::IsNullOrWhiteSpace($Program) -or
        [string]::IsNullOrWhiteSpace($OriginalRvaText)) {
        return ""
    }
    return ("{0}|0x{1}" -f
        $Program.Trim().ToLowerInvariant(),
        $OriginalRva.ToString("x"))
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
$runnerScriptSha256 = Get-FileSha256Hex $PSCommandPath
$sourceFullPath = Resolve-RepoPath ([string]$plan.sourcePath)
Assert-SafeSourceShapePath $sourceFullPath
if ([string]::IsNullOrWhiteSpace($ResultCsvPath)) {
    $ResultCsvPath = Get-ConfiguredFullPath (
        Join-Path $BuildOutputDirectory "source-shape-variants.csv")
} else {
    $ResultCsvPath = Get-ConfiguredFullPath $ResultCsvPath
}
if ([string]::IsNullOrWhiteSpace($EvidenceJsonPath)) {
    $EvidenceJsonPath = [System.IO.Path]::ChangeExtension(
        $ResultCsvPath,
        "evidence.json")
} else {
    $EvidenceJsonPath = Get-ConfiguredFullPath $EvidenceJsonPath
}
$reservedRunnerPaths = @{
    plan = $planFullPath
    source = $sourceFullPath
    original = Get-ConfiguredFullPath $OriginalPath
    candidate = Get-ConfiguredFullPath $CandidatePath
    candidate_map = Get-ConfiguredFullPath $CandidateMapPath
    build_output = Get-ConfiguredFullPath $BuildOutputDirectory
    build_script = $buildScript
    diff_script = $diffScript
}
Assert-SafeRunnerOutputPaths `
    -ResultPath $ResultCsvPath `
    -EvidencePath $EvidenceJsonPath `
    -ReservedPaths $reservedRunnerPaths
$sourceLockStream = Enter-CandidateGraphLock
try {
Assert-SafeSourceShapePath $sourceFullPath
Assert-SafeRunnerOutputPaths `
    -ResultPath $ResultCsvPath `
    -EvidencePath $EvidenceJsonPath `
    -ReservedPaths $reservedRunnerPaths
[void][System.IO.Directory]::CreateDirectory((Split-Path -Parent $ResultCsvPath))
[void][System.IO.Directory]::CreateDirectory((Split-Path -Parent $EvidenceJsonPath))
foreach ($staleOutputPath in @($ResultCsvPath, $EvidenceJsonPath)) {
    if (Test-Path -LiteralPath $staleOutputPath -PathType Leaf) {
        Remove-Item -LiteralPath $staleOutputPath -Force
    }
}
$sourceEncoding = [System.Text.Encoding]::Default
$originalBytes = [System.IO.File]::ReadAllBytes($sourceFullPath)
$originalText = [System.IO.File]::ReadAllText($sourceFullPath, $sourceEncoding)
$baselineSourceSha256 = Get-BytesSha256Hex $originalBytes
$planProgram = [string](Get-OptionalJsonValue $plan "program" "")
$planName = [string](Get-OptionalJsonValue $plan "name" "")
$planOriginalRvaText = [string](Get-OptionalJsonValue $plan "originalRva" "")
$checkpointId = [string](Get-OptionalJsonAliasValue `
    $plan @("checkpointId", "checkpoint_id") "")
$priorBoundaryRunId = [string](Get-OptionalJsonAliasValue `
    $plan @("priorBoundaryRunId", "prior_boundary_run_id") "")
$originalRva = Convert-HexNumber $planOriginalRvaText
$canonicalOriginalRva = if ([string]::IsNullOrWhiteSpace($planOriginalRvaText)) {
    ""
} else {
    "0x" + $originalRva.ToString("x")
}
$identityKey = Get-CanonicalIdentityKey `
    $planProgram $planOriginalRvaText $originalRva
$size = [int](Convert-HexNumber ([string]$plan.size))
$defaultSymbol = [string](Get-OptionalJsonValue $plan "candidateSymbol" "")
$symbolTemplate = [string](Get-OptionalJsonValue $plan "candidateSymbolTemplate" "")
$mask = [string](Get-OptionalJsonValue $plan "mask" "")

$baselineBuildWatch = [System.Diagnostics.Stopwatch]::StartNew()
Invoke-CandidateBuild
$resolvedCandidatePath = Resolve-RepoPath $CandidatePath
$resolvedCandidateMapPath = Resolve-RepoPath $CandidateMapPath
$relativeSourcePath = $sourceFullPath.Substring($repoRoot.Length).TrimStart('\', '/')
$evidenceSourcePath = $relativeSourcePath.Replace('\', '/')
$candidateObjectName = (($relativeSourcePath -replace '[\\/]', '_') -replace '\.cpp$', '.obj')
$resolvedBuildOutputDirectory = if ([System.IO.Path]::IsPathRooted($BuildOutputDirectory)) {
    [System.IO.Path]::GetFullPath($BuildOutputDirectory)
} else {
    [System.IO.Path]::GetFullPath((Join-Path $repoRoot $BuildOutputDirectory))
}
$candidateObjectPath = Join-Path $resolvedBuildOutputDirectory $candidateObjectName
$baselineObjectSha256 = ""
if (Test-Path -LiteralPath $candidateObjectPath -PathType Leaf) {
    $baselineObjectSha256 = Get-FileSha256Hex $candidateObjectPath
} elseif ([string]::IsNullOrWhiteSpace($BuildScriptOverride)) {
    throw "Baseline build did not produce the focused candidate object '$candidateObjectPath'."
}

# A normal seed can inherit VC4 PDB/link state from an older boundary. Prove a
# fixed point before mutating source by forcing two byte-identical main relinks
# through the same focused path used by trials and restoration. Unknown
# non-time differences remain fail-closed; no additional PE bytes are masked.
Invoke-CandidateBuild `
    -ChangedSources @($sourceFullPath) `
    -Focused `
    -TrustValidatedGraph `
    -ForceMainRelink
$stabilizedCandidateSha256 = Get-NormalizedPeSha256Hex $resolvedCandidatePath
$stabilizedMapSha256 = Get-NormalizedMapSha256Hex $resolvedCandidateMapPath
$stabilizedObjectSha256 = if ([string]::IsNullOrWhiteSpace($baselineObjectSha256)) {
    ""
} else {
    Get-FileSha256Hex $candidateObjectPath
}

Invoke-CandidateBuild `
    -ChangedSources @($sourceFullPath) `
    -Focused `
    -TrustValidatedGraph `
    -ForceMainRelink
$baselineCandidateNormalizedSha256 = Get-NormalizedPeSha256Hex $resolvedCandidatePath
$baselineMapNormalizedSha256 = Get-NormalizedMapSha256Hex $resolvedCandidateMapPath
$baselineObjectSha256 = if ([string]::IsNullOrWhiteSpace($baselineObjectSha256)) {
    ""
} else {
    Get-FileSha256Hex $candidateObjectPath
}
$fixedPointMismatches = @()
if ($baselineCandidateNormalizedSha256 -ne $stabilizedCandidateSha256) {
    $fixedPointMismatches += ("DLL normalized relink1={0} relink2={1}" -f
        $stabilizedCandidateSha256, $baselineCandidateNormalizedSha256)
}
if ($baselineMapNormalizedSha256 -ne $stabilizedMapSha256) {
    $fixedPointMismatches += ("map normalized relink1={0} relink2={1}" -f
        $stabilizedMapSha256, $baselineMapNormalizedSha256)
}
if ($baselineObjectSha256 -ne $stabilizedObjectSha256) {
    $fixedPointMismatches += ("focused object relink1={0} relink2={1}" -f
        $stabilizedObjectSha256, $baselineObjectSha256)
}
if ($fixedPointMismatches.Count -gt 0) {
    throw ("Focused baseline did not reach a reproducible two-relink fixed point " +
        "before source mutation: " + ($fixedPointMismatches -join '; ') + ".")
}
$baselineBuildWatch.Stop()
$bestHardDiffCount = [int]::MaxValue
if (-not [string]::IsNullOrWhiteSpace($defaultSymbol)) {
    try {
        $baselineDiff = Invoke-Diff $originalRva $size $defaultSymbol $mask
        if ($null -ne $baselineDiff.HardDiffCount) {
            $bestHardDiffCount = [int]$baselineDiff.HardDiffCount
        }
    } catch {
        Write-Warning ("Baseline symbol diff was unavailable; stop-loss improvement tracking starts with the first successful variant: {0}" -f
            $_.Exception.Message)
    }
}

$results = @()
$restorationAttempted = $false
$restorationPassed = $false
$restoredSourceSha256 = ""
$restoredCandidateNormalizedSha256 = ""
$restoredMapNormalizedSha256 = ""
$restoredObjectSha256 = ""
$restorationDurationMs = 0L
$noImprovementCount = 0
$stopLossWatch = [System.Diagnostics.Stopwatch]::StartNew()
$stopReason = ""
try {
    foreach ($variant in @($plan.variants)) {
        if ($stopLossWatch.Elapsed.TotalMinutes -ge $StopLossMinutes) {
            $stopReason = "elapsed stop-loss reached ($StopLossMinutes minute(s))"
            break
        }
        if ($noImprovementCount -ge $MaxNoImprovementVariants) {
            $stopReason = "$MaxNoImprovementVariants meaningful variant(s) without hard-residual improvement"
            break
        }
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
        $hypothesis = [string](Get-OptionalJsonValue $variant "hypothesis" "")
        $meaningfulValue = Get-OptionalJsonValue $variant "meaningful" $true
        $meaningful = if ($meaningfulValue -is [bool]) {
            [bool]$meaningfulValue
        } else {
            [bool]::Parse(([string]$meaningfulValue).Trim())
        }

        Write-Host ("=== Variant: {0} ===" -f $name) -ForegroundColor Cyan
        $variantText = Apply-Replacements $originalText (
            Get-OptionalJsonValue $variant "replacements" @())
        $appendText = [string](Get-OptionalJsonValue $variant "append" "")
        if (-not [string]::IsNullOrEmpty($appendText)) {
            $variantText += $appendText
        }

        [System.IO.File]::WriteAllText($sourceFullPath, $variantText, $sourceEncoding)
        $sourceSha256 = Get-BytesSha256Hex ([System.IO.File]::ReadAllBytes($sourceFullPath))

        $status = "OK"
        $diff = $null
        $buildDurationMs = 0L
        $diffDurationMs = 0L
        $variantWatch = [System.Diagnostics.Stopwatch]::StartNew()
        try {
            $buildWatch = [System.Diagnostics.Stopwatch]::StartNew()
            try {
                Invoke-CandidateBuild -ChangedSources @($sourceFullPath) -Focused -TrustValidatedGraph
            } finally {
                $buildWatch.Stop()
                $buildDurationMs = [long]$buildWatch.ElapsedMilliseconds
            }
            $diffWatch = [System.Diagnostics.Stopwatch]::StartNew()
            try {
                $diff = Invoke-Diff $originalRva $size $candidateSymbol $mask
            } finally {
                $diffWatch.Stop()
                $diffDurationMs = [long]$diffWatch.ElapsedMilliseconds
            }
        } catch {
            $status = "FAIL: $($_.Exception.Message)"
        } finally {
            $variantWatch.Stop()
        }

        $result = [pscustomobject][ordered]@{
            Variant         = $name
            Status          = $status
            Hypothesis      = $hypothesis
            Meaningful      = $meaningful
            SourceSha256    = $sourceSha256
            CandidateSymbol = $candidateSymbol
            CandidateRva    = if ($diff) { $diff.CandidateRva } else { "" }
            DiffCount       = if ($diff) { $diff.DiffCount } else { "" }
            DiffOffsets     = if ($diff) { $diff.DiffOffsets } else { "" }
            RawDiffCount    = if ($diff) { $diff.DiffCount } else { "" }
            HardDiffCount   = if ($diff) { $diff.HardDiffCount } else { "" }
            HardComparedBytes = if ($diff) { $diff.HardComparedBytes } else { "" }
            HardDiffOffsets = if ($diff) { $diff.HardDiffOffsets } else { "" }
            BaselineBuildDurationMs = [long]$baselineBuildWatch.ElapsedMilliseconds
            BuildDurationMs = $buildDurationMs
            DiffDurationMs = $diffDurationMs
            TotalDurationMs = [long]$variantWatch.ElapsedMilliseconds
        }
        $results += $result
        if ($diff -and [int]$diff.HardDiffCount -lt $bestHardDiffCount) {
            $bestHardDiffCount = [int]$diff.HardDiffCount
            $noImprovementCount = 0
        } elseif ($meaningful) {
            $noImprovementCount++
        }
        # Checkpoint after every completed trial so a later process/build/diff
        # failure cannot discard earlier measurements from a long plan.
        $results | Export-Csv -LiteralPath $ResultCsvPath -NoTypeInformation
        $result | Format-List
    }
} finally {
    $stopLossWatch.Stop()
    [System.IO.File]::WriteAllBytes($sourceFullPath, $originalBytes)
    $restoredSourceSha256 = Get-FileSha256Hex $sourceFullPath
    $restoreBuildFailure = $null
    if (-not $NoRestoreBuild) {
        $restorationAttempted = $true
        Write-Host "Restored source snapshot; rebuilding the focused baseline candidate..." -ForegroundColor Yellow
        $restorationWatch = [System.Diagnostics.Stopwatch]::StartNew()
        try {
            Invoke-CandidateBuild -ChangedSources @($sourceFullPath) -Focused
            $restoredCandidateNormalizedSha256 = Get-NormalizedPeSha256Hex $resolvedCandidatePath
            $restoredMapNormalizedSha256 = Get-NormalizedMapSha256Hex $resolvedCandidateMapPath
            $restoredObjectSha256 = if ([string]::IsNullOrWhiteSpace($baselineObjectSha256)) {
                ""
            } elseif (Test-Path -LiteralPath $candidateObjectPath -PathType Leaf) {
                Get-FileSha256Hex $candidateObjectPath
            } else {
                "missing"
            }
            if ($restoredCandidateNormalizedSha256 -ne $baselineCandidateNormalizedSha256 -or
                $restoredMapNormalizedSha256 -ne $baselineMapNormalizedSha256 -or
                $restoredObjectSha256 -ne $baselineObjectSha256) {
                throw ("Focused restoration did not reproduce the pre-plan candidate content " +
                    "after normalizing VC4 linker timestamps and validated " +
                    "IMAGE_DEBUG_MISC reserved bytes (DLL/map/object).")
            }
            $restorationPassed = $true
        } catch {
            $restoreBuildFailure = $_
        } finally {
            $restorationWatch.Stop()
            $restorationDurationMs = [long]$restorationWatch.ElapsedMilliseconds
            Write-Host ("Restoration verification duration: {0} ms" -f $restorationDurationMs)
        }
    } else {
        Write-Host "Restored source snapshot. Candidate DLL still reflects the last variant build." -ForegroundColor Yellow
    }
    # Preserve every completed trial even when the mandatory restoration build
    # fails. The failure is rethrown after the durable CSV is written.
    $results | Export-Csv -LiteralPath $ResultCsvPath -NoTypeInformation

    $successfulResult = @($results | Where-Object {
            $_.Status -eq "OK" -and
            [bool]$_.Meaningful -and
            -not [string]::IsNullOrWhiteSpace([string]$_.Hypothesis) -and
            -not [string]::IsNullOrWhiteSpace([string]$_.HardDiffCount) -and
            [int]$_.HardDiffCount -eq 0 -and
            [int]$_.HardComparedBytes -gt 0 -and
            -not [string]::IsNullOrWhiteSpace([string]$_.SourceSha256)
        } | Select-Object -First 1)
    $successfulTrial = $null
    if ($successfulResult.Count -eq 1) {
        $row = $successfulResult[0]
        $successfulTrial = [pscustomobject][ordered]@{
            variant = [string]$row.Variant
            status = [string]$row.Status
            hypothesis = [string]$row.Hypothesis
            meaningful = [bool]$row.Meaningful
            source_sha256 = [string]$row.SourceSha256
            candidate_symbol = [string]$row.CandidateSymbol
            candidate_rva = [string]$row.CandidateRva
            raw_diff_count = [int]$row.RawDiffCount
            hard_diff_count = [int]$row.HardDiffCount
            hard_compared_bytes = [int]$row.HardComparedBytes
            build_duration_ms = [long]$row.BuildDurationMs
            diff_duration_ms = [long]$row.DiffDurationMs
            total_duration_ms = [long]$row.TotalDurationMs
        }
    }

    $identityComplete = -not [string]::IsNullOrWhiteSpace($identityKey) -and
        -not [string]::IsNullOrWhiteSpace($planProgram) -and
        -not [string]::IsNullOrWhiteSpace($planName) -and
        -not [string]::IsNullOrWhiteSpace($canonicalOriginalRva)
    $checkpointComplete = -not [string]::IsNullOrWhiteSpace($checkpointId) -and
        -not [string]::IsNullOrWhiteSpace($priorBoundaryRunId)
    $missingRestorationHashes = @(@(
            $baselineCandidateNormalizedSha256,
            $restoredCandidateNormalizedSha256,
            $baselineMapNormalizedSha256,
            $restoredMapNormalizedSha256,
            $baselineObjectSha256,
            $restoredObjectSha256
        ) | Where-Object { [string]::IsNullOrWhiteSpace([string]$_) })
    $promotionEligible = $identityComplete -and
        $checkpointComplete -and
        $null -ne $successfulTrial -and
        $restorationAttempted -and
        $restorationPassed -and
        $missingRestorationHashes.Count -eq 0 -and
        $baselineCandidateNormalizedSha256 -eq $restoredCandidateNormalizedSha256 -and
        $baselineMapNormalizedSha256 -eq $restoredMapNormalizedSha256 -and
        $baselineObjectSha256 -eq $restoredObjectSha256 -and
        $baselineSourceSha256 -eq $restoredSourceSha256

    $evidence = [pscustomobject][ordered]@{
        schema_version = 1
        artifact_type = "otwin-source-shape-evidence"
        runner = [pscustomobject][ordered]@{
            name = "otmatch-source-shape-runner"
            schema_version = 1
            script_path = "tools/otmatch/invoke-source-shape-variants.ps1"
            script_sha256 = $runnerScriptSha256
        }
        identity = [pscustomobject][ordered]@{
            key = $identityKey
            program = $planProgram.Trim()
            name = $planName.Trim()
            original_rva = $canonicalOriginalRva
        }
        checkpoint = [pscustomobject][ordered]@{
            checkpoint_id = $checkpointId
            prior_boundary_run_id = $priorBoundaryRunId
        }
        source = [pscustomobject][ordered]@{
            path = $evidenceSourcePath
            baseline_sha256 = $baselineSourceSha256
            restored_sha256 = $restoredSourceSha256
        }
        successful_trial = $successfulTrial
        restoration = [pscustomobject][ordered]@{
            attempted = $restorationAttempted
            passed = $restorationPassed
            used_trusted_graph = $false
            baseline_candidate_normalized_sha256 = $baselineCandidateNormalizedSha256
            restored_candidate_normalized_sha256 = $restoredCandidateNormalizedSha256
            baseline_map_normalized_sha256 = $baselineMapNormalizedSha256
            restored_map_normalized_sha256 = $restoredMapNormalizedSha256
            baseline_object_sha256 = $baselineObjectSha256
            restored_object_sha256 = $restoredObjectSha256
        }
        promotion_eligible = [bool]$promotionEligible
    }
    Write-JsonAtomically $EvidenceJsonPath $evidence
    if ($null -ne $restoreBuildFailure) {
        throw $restoreBuildFailure
    }
}

if (-not [string]::IsNullOrWhiteSpace($stopReason)) {
    Write-Host ("Variant stop-loss: {0}." -f $stopReason) -ForegroundColor Yellow
}
Write-Host ("Variant results: {0}" -f $ResultCsvPath)
Write-Host ("Variant evidence: {0}" -f $EvidenceJsonPath)
$results | Sort-Object HardDiffCount, RawDiffCount, Variant | Format-Table -AutoSize
} finally {
    $sourceLockStream.Dispose()
}
