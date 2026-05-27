param(
    [string]$ManifestPath = "tools\otmatch\functions.vc40-real-cpp.csv",
    [string[]]$BuildDirectories = @(
        "artifacts\otmatch\vc40-raft-alt7",
        "artifacts\otmatch\vc40-sprite-altb"
    ),
    [string]$OriginalExePath = "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe",
    [string]$OriginalDllPath = "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL",
    [int]$MaxDiff = 64,
    [string]$NotesPattern = "WIP semantic conversion*",
    [string]$OutputCsv = "docs\recovery\wip-alt-candidates-scan.csv",
    [string]$ObjectPattern = "_recovery_"
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path

function Resolve-RepoPath([string]$Path) {
    if ([System.IO.Path]::IsPathRooted($Path)) {
        return (Resolve-Path -LiteralPath $Path).Path
    }

    return (Resolve-Path -LiteralPath (Join-Path $repoRoot $Path)).Path
}

function Read-U16([byte[]]$Bytes, [int]$Offset) {
    return [uint16](([uint64]$Bytes[$Offset]) -bor
        (([uint64]$Bytes[$Offset + 1]) -shl 8))
}

function Read-U32([byte[]]$Bytes, [int]$Offset) {
    return [uint32](([uint64]$Bytes[$Offset]) -bor
        (([uint64]$Bytes[$Offset + 1]) -shl 8) -bor
        (([uint64]$Bytes[$Offset + 2]) -shl 16) -bor
        (([uint64]$Bytes[$Offset + 3]) -shl 24))
}

function Convert-HexNumber([string]$Value) {
    $text = $Value.Trim()
    if ($text.StartsWith("0x", [StringComparison]::OrdinalIgnoreCase)) {
        $text = $text.Substring(2)
    }

    return [uint64]::Parse(
        $text,
        [System.Globalization.NumberStyles]::HexNumber,
        [System.Globalization.CultureInfo]::InvariantCulture)
}

function Get-PeImage([string]$Path) {
    $resolved = Resolve-RepoPath $Path
    $bytes = [System.IO.File]::ReadAllBytes($resolved)
    $peOffset = [int](Read-U32 $bytes 0x3c)
    $coff = $peOffset + 4
    $sectionCount = [int](Read-U16 $bytes ($coff + 2))
    $optionalHeaderSize = [int](Read-U16 $bytes ($coff + 16))
    $optionalOffset = $coff + 20
    $sectionTable = $optionalOffset + $optionalHeaderSize
    $sections = @()

    for ($index = 0; $index -lt $sectionCount; $index++) {
        $sectionOffset = $sectionTable + ($index * 40)
        $nameBytes = $bytes[$sectionOffset..($sectionOffset + 7)]
        $nul = [Array]::IndexOf($nameBytes, [byte]0)
        if ($nul -ge 0) {
            $nameBytes = $nameBytes[0..($nul - 1)]
        }

        $sections += [pscustomobject]@{
            Name           = [Text.Encoding]::ASCII.GetString($nameBytes)
            VirtualAddress = [uint64](Read-U32 $bytes ($sectionOffset + 12))
            VirtualSize    = [uint64](Read-U32 $bytes ($sectionOffset + 8))
            RawSize        = [uint64](Read-U32 $bytes ($sectionOffset + 16))
            RawPointer     = [uint64](Read-U32 $bytes ($sectionOffset + 20))
        }
    }

    return [pscustomobject]@{
        Path      = $resolved
        Bytes     = $bytes
        ImageBase = [uint64](Read-U32 $bytes ($optionalOffset + 28))
        Sections  = $sections
    }
}

function Read-RvaBytes($Image, [uint64]$Rva, [int]$Count) {
    foreach ($section in $Image.Sections) {
        $sectionEnd = $section.VirtualAddress +
            [Math]::Max($section.VirtualSize, $section.RawSize)
        if ($Rva -ge $section.VirtualAddress -and
            ($Rva + [uint64]$Count) -le $sectionEnd) {
            $fileOffset = [int]($section.RawPointer + ($Rva - $section.VirtualAddress))
            $out = New-Object byte[] $Count
            [Array]::Copy($Image.Bytes, $fileOffset, $out, 0, $Count)
            return $out
        }
    }

    throw ("RVA 0x{0:x} size 0x{1:x} is not fully contained in any PE section" -f $Rva, $Count)
}

function Normalize-SymbolName([string]$Symbol) {
    $name = $Symbol -replace '^[_@?]+', ''
    $name = $name -replace '@[0-9]+$', ''
    $name = $name -replace '@@.*$', ''
    $name = $name -replace '\?.*$', ''
    return $name.ToLowerInvariant()
}

function Get-StemTerm([string]$Text) {
    if ([string]::IsNullOrWhiteSpace($Text)) {
        return ""
    }

    $stem = Normalize-SymbolName $Text
    $stem = $stem -replace '^ot', ''
    $stem = $stem -replace 'realcpp', ''
    $stem = $stem -replace 'semantic(candidate)?', ''
    $stem = $stem -replace 'candidate[a-z0-9]*$', ''
    $stem = $stem -replace 'alt[0-9]+.*$', ''
    $stem = $stem -replace 'wip[0-9]*$', ''
    $stem = $stem -replace 'pct$', ''
    $stem = $stem -replace '[_0-9a-f]{8,}$', ''
    $stem = $stem -replace '[^a-z0-9]', ''
    return $stem
}

function Get-SearchTerms($Row) {
    $rva = Convert-HexNumber $Row.original_rva
    $terms = New-Object System.Collections.Generic.List[string]
    $terms.Add(("{0:x8}" -f $rva))
    $terms.Add(("{0:x}" -f $rva))
    $va = $rva + [uint64]0x400000
    $terms.Add(("{0:x8}" -f $va))

    $stem = Get-StemTerm $Row.name
    if ($stem.Length -ge 6) {
        $terms.Add($stem)
    }

    $candidateStem = Get-StemTerm $Row.candidate_symbol
    if ($candidateStem.Length -ge 6) {
        $terms.Add($candidateStem)
    }

    return @($terms | Select-Object -Unique)
}

function Read-MsvcMapSymbols([string]$MapPath, [uint64]$ImageBase) {
    $symbols = New-Object System.Collections.Generic.List[object]
    $lines = Get-Content -LiteralPath $MapPath
    $pending = $null

    foreach ($line in $lines) {
        $candidateLine = if ($null -ne $pending) { "$pending $($line.Trim())" } else { $line }
        $pending = $null

        if ($candidateLine -match '^\s*([0-9A-Fa-f]{4}):([0-9A-Fa-f]{8,16})\s+(\S+)\s+([0-9A-Fa-f]{8,16})(?:\s+([A-Za-z]))?(?:\s+(.+?\.obj))?\s*$') {
            $symbolVa = [uint64]::Parse(
                $Matches[4],
                [System.Globalization.NumberStyles]::HexNumber,
                [System.Globalization.CultureInfo]::InvariantCulture)
            if ($symbolVa -ge $ImageBase) {
                $symbols.Add([pscustomobject]@{
                    Section = $Matches[1]
                    Offset  = [uint64]::Parse($Matches[2], [System.Globalization.NumberStyles]::HexNumber)
                    Symbol  = $Matches[3]
                    Rva     = $symbolVa - $ImageBase
                    Object  = if ($Matches.Count -ge 7) { $Matches[6] } else { "" }
                })
            }
            continue
        }

        if ($line -match '^\s*[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8,16}\s+\S+\s*$') {
            $pending = $line.Trim()
        }
    }

    $sorted = @($symbols | Sort-Object Rva)
    for ($index = 0; $index -lt $sorted.Count; $index++) {
        $nextRva = if ($index + 1 -lt $sorted.Count) { $sorted[$index + 1].Rva } else { $null }
        $size = if ($null -ne $nextRva -and $nextRva -gt $sorted[$index].Rva) {
            [int]($nextRva - $sorted[$index].Rva)
        } else {
            $null
        }
        $sorted[$index] | Add-Member -NotePropertyName ApproxSize -NotePropertyValue $size -Force
    }

    return $sorted
}

function Get-DiffOffsets([byte[]]$Left, [byte[]]$Right) {
    $diffs = New-Object System.Collections.Generic.List[int]
    for ($index = 0; $index -lt $Left.Length; $index++) {
        if ($Left[$index] -ne $Right[$index]) {
            $diffs.Add($index)
        }
    }
    return $diffs
}

function Format-Offsets($Offsets) {
    return (@($Offsets) | ForEach-Object { "0x{0:x}" -f $_ }) -join " "
}

$manifestFullPath = Resolve-RepoPath $ManifestPath
$rows = @(Import-Csv -LiteralPath $manifestFullPath)
$wipRows = @($rows | Where-Object { $_.notes -like $NotesPattern })
$referencedSymbols = @{}
foreach ($row in $rows) {
    if (-not [string]::IsNullOrWhiteSpace($row.candidate_symbol)) {
        $referencedSymbols[$row.candidate_symbol] = $true
    }
}

$originalImages = @{
    "Oregon32.exe" = Get-PeImage $OriginalExePath
    "OREGON32.DLL" = Get-PeImage $OriginalDllPath
}

$results = New-Object System.Collections.Generic.List[object]
foreach ($buildDir in $BuildDirectories) {
    $resolvedBuildDir = Resolve-RepoPath $buildDir
    $dllMaps = @(
        [pscustomobject]@{ Key = ""; Name = "default"; Dll = "otwin-match-candidates.dll"; Map = "otwin-match-candidates.map" },
        [pscustomobject]@{ Key = "lcmt"; Name = "lcmt"; Dll = "otwin-match-candidates-lcmt.dll"; Map = "otwin-match-candidates-lcmt.map" },
        [pscustomobject]@{ Key = "dllcrt"; Name = "dllcrt"; Dll = "otwin-match-candidates-dllcrt.dll"; Map = "otwin-match-candidates-dllcrt.map" }
    )

    foreach ($dllMap in $dllMaps) {
        $candidatePath = Join-Path $resolvedBuildDir $dllMap.Dll
        $candidateMapPath = Join-Path $resolvedBuildDir $dllMap.Map
        if (-not (Test-Path -LiteralPath $candidatePath) -or -not (Test-Path -LiteralPath $candidateMapPath)) {
            continue
        }

        $candidateImage = Get-PeImage $candidatePath
        $symbols = @(Read-MsvcMapSymbols $candidateMapPath $candidateImage.ImageBase |
            Where-Object {
                ([string]::IsNullOrWhiteSpace($ObjectPattern) -or $_.Object -match $ObjectPattern) -and
                $_.Symbol -notmatch 'Exact' -and
                -not $referencedSymbols.ContainsKey($_.Symbol)
            })

        foreach ($row in $wipRows) {
            $rowCandidateDll = $row.candidate_dll.Trim().ToLowerInvariant()
            if ($rowCandidateDll -ne $dllMap.Key) {
                continue
            }

            $terms = @(Get-SearchTerms $row)
            $matchedSymbols = @($symbols | Where-Object {
                $normalized = Normalize-SymbolName $_.Symbol
                $symbolLower = $_.Symbol.ToLowerInvariant()
                foreach ($term in $terms) {
                    if ($symbolLower.Contains($term) -or $normalized.Contains($term)) {
                        return $true
                    }
                }
                return $false
            })

            if ($matchedSymbols.Count -eq 0) {
                continue
            }

            $program = if ([string]::IsNullOrWhiteSpace($row.program)) { "Oregon32.exe" } else { $row.program }
            $originalImage = $originalImages[$program]
            $originalRva = Convert-HexNumber $row.original_rva
            $size = [int](Convert-HexNumber $row.size)
            $originalBytes = Read-RvaBytes $originalImage $originalRva $size

            foreach ($symbol in $matchedSymbols) {
                try {
                    $candidateBytes = Read-RvaBytes $candidateImage $symbol.Rva $size
                    $diffs = @(Get-DiffOffsets $originalBytes $candidateBytes)
                    if ($diffs.Count -le $MaxDiff) {
                        $results.Add([pscustomobject]@{
                            Build           = Split-Path -Leaf $resolvedBuildDir
                            CandidateDll    = $dllMap.Name
                            Name            = $row.name
                            OriginalRva     = "0x{0:x}" -f $originalRva
                            Size            = $size
                            CandidateRva    = "0x{0:x}" -f $symbol.Rva
                            CandidateSize   = $symbol.ApproxSize
                            CandidateSymbol = $symbol.Symbol
                            CandidateObject = $symbol.Object
                            DiffCount       = $diffs.Count
                            DiffOffsets     = Format-Offsets $diffs
                        })
                    }
                } catch {
                    continue
                }
            }
        }
    }
}

$sortedResults = @($results |
    Sort-Object DiffCount, Name, Build, CandidateSymbol |
    Select-Object Build, CandidateDll, Name, OriginalRva, Size, CandidateRva, CandidateSize, DiffCount, CandidateSymbol, CandidateObject, DiffOffsets)

$outputCsvPath = Join-Path $repoRoot $OutputCsv
$sortedResults | Export-Csv -LiteralPath $outputCsvPath -NoTypeInformation
$sortedResults |
    Format-Table Build, CandidateDll, Name, OriginalRva, Size, CandidateRva, CandidateSize, DiffCount, CandidateSymbol -AutoSize

Write-Host ""
Write-Host ("Candidates <= {0} diff: {1}" -f $MaxDiff, $results.Count)
Write-Host ("CSV: {0}" -f $outputCsvPath)
