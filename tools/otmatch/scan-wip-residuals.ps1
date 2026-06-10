param(
    [string]$ManifestPath = "tools\otmatch\functions.vc40-real-cpp.csv",
    [string]$OriginalPath = "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe",
    [string]$OriginalDllPath = "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL",
    [string]$CandidatePath = "artifacts\otmatch\vc40\otwin-match-candidates.dll",
    [string]$CandidateMapPath = "artifacts\otmatch\vc40\otwin-match-candidates.map",
    [string]$OutputDirectory = "artifacts\otmatch\vc40",
    [int]$Top = 40,
    [string]$NotesPattern = "WIP semantic conversion*",
    [switch]$IncludeOffsets,
    [switch]$ApplyMasks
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
    if ([string]::IsNullOrWhiteSpace($Value)) {
        return [uint64]0
    }

    $text = $Value.Trim()
    if ($text.StartsWith("0x", [System.StringComparison]::OrdinalIgnoreCase)) {
        $text = $text.Substring(2)
    }

    return [uint64]::Parse($text, [System.Globalization.NumberStyles]::HexNumber)
}

function Convert-MaskNumber([string]$Value) {
    if ([string]::IsNullOrWhiteSpace($Value)) {
        return [uint64]0
    }

    $text = $Value.Trim()
    if ($text.StartsWith("0x", [System.StringComparison]::OrdinalIgnoreCase)) {
        return [uint64]::Parse(
            $text.Substring(2),
            [System.Globalization.NumberStyles]::HexNumber)
    }

    return [uint64]::Parse($text, [System.Globalization.NumberStyles]::Integer)
}

function Get-PeImage([string]$Path) {
    $bytes = [System.IO.File]::ReadAllBytes((Resolve-Path -LiteralPath $Path).Path)
    $peOffset = [int](Read-U32 $bytes 0x3c)
    $coff = $peOffset + 4
    $sectionCount = [int](Read-U16 $bytes ($coff + 2))
    $optHeaderSize = [int](Read-U16 $bytes ($coff + 16))
    $optOffset = $coff + 20
    $sectionTable = $optOffset + $optHeaderSize
    $sections = @()
    for ($i = 0; $i -lt $sectionCount; $i++) {
        $sectionOffset = $sectionTable + ($i * 40)
        $sections += [pscustomobject]@{
            VirtualAddress = [uint64](Read-U32 $bytes ($sectionOffset + 12))
            VirtualSize    = [uint64](Read-U32 $bytes ($sectionOffset + 8))
            RawSize        = [uint64](Read-U32 $bytes ($sectionOffset + 16))
            RawPointer     = [uint64](Read-U32 $bytes ($sectionOffset + 20))
        }
    }

    return [pscustomobject]@{
        Bytes     = $bytes
        ImageBase = [uint64](Read-U32 $bytes ($optOffset + 28))
        Sections  = $sections
    }
}

function Read-RvaBytes($Image, [uint64]$Rva, [int]$Count) {
    foreach ($section in $Image.Sections) {
        $sectionEnd = $section.VirtualAddress +
            [System.Math]::Max($section.VirtualSize, $section.RawSize)
        if ($Rva -ge $section.VirtualAddress -and $Rva -lt $sectionEnd) {
            $delta = $Rva - $section.VirtualAddress
            $fileOffset = [int]($section.RawPointer + $delta)
            $out = New-Object byte[] $Count
            [System.Array]::Copy($Image.Bytes, $fileOffset, $out, 0, $Count)
            return $out
        }
    }

    throw "RVA 0x$($Rva.ToString('x')) not in any section"
}

function Get-MapSymbols([string]$MapPath, [uint64]$ImageBase) {
    $symbols = @{}
    foreach ($line in Get-Content -LiteralPath $MapPath) {
        if ($line -match '^\s*\d+:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]+)') {
            $symbol = $matches[1]
            $va = [uint64]::Parse(
                $matches[2],
                [System.Globalization.NumberStyles]::HexNumber)
            $symbols[$symbol] = $va - $ImageBase
        }
    }

    return $symbols
}

function Resolve-MapSymbolExpression([string]$Expression, $MapSymbols) {
    $text = $Expression.Trim()
    if ($text -notmatch '^(?<symbol>.+?)(?:\s*\+\s*(?<offset>0x[0-9A-Fa-f]+|[0-9]+))?$') {
        throw "Invalid candidate_symbol expression '$Expression'"
    }

    $baseSymbol = $Matches["symbol"].Trim()
    $offset = [uint64]0
    if ($Matches.ContainsKey("offset") -and -not [string]::IsNullOrWhiteSpace($Matches["offset"])) {
        $offset = Convert-MaskNumber $Matches["offset"]
    }

    if (-not $MapSymbols.ContainsKey($baseSymbol)) {
        throw "Symbol not found in map: $baseSymbol"
    }

    return [uint64]$MapSymbols[$baseSymbol] + $offset
}

function Resolve-CandidateRva($Row, $MapSymbols, [uint64]$CandidateImageBase) {
    if (-not [string]::IsNullOrWhiteSpace($Row.candidate_rva)) {
        return Convert-HexNumber $Row.candidate_rva
    }

    if (-not [string]::IsNullOrWhiteSpace($Row.candidate_va)) {
        return (Convert-HexNumber $Row.candidate_va) - $CandidateImageBase
    }

    if (-not [string]::IsNullOrWhiteSpace($Row.candidate_symbol)) {
        return Resolve-MapSymbolExpression $Row.candidate_symbol $MapSymbols
    }

    return Convert-HexNumber $Row.original_rva
}

function Get-Lane([string]$Name) {
    if ($Name -match 'River|Raft|Trade') { return "river/trade" }
    if ($Name -match 'Trail|Wagon|Ox|Fruit|Food|Illness|Weather|Party|Journey') { return "trail" }
    if ($Name -match 'Bitmap|Blit|Sprite|Palette|Graphics|Beveled') { return "graphics" }
    if ($Name -match 'Hunt') { return "hunt" }
    if ($Name -match 'Midi|Wave|Audio|Mci') { return "audio" }
    if ($Name -match 'Dialog|Window|Menu|Control|Runtime|Startup|App') { return "app/ui" }
    if ($Name -match '^switchD_|SwitchCase') { return "switch-fragment" }
    if ($Name -match '^FUN_') { return "anonymous" }
    return "misc"
}

function Get-ResidualClass([int]$DiffCount, [int]$Size) {
    if ($DiffCount -eq 0) { return "closed" }
    if ($DiffCount -le 16) { return "tiny" }
    if ($DiffCount -le 64) { return "near" }
    if ($DiffCount -le 128) { return "small" }
    if (($DiffCount / [double]$Size) -le 0.25) { return "sparse" }
    return "broad"
}

function Read-Mask([string]$MaskText, [int]$Size) {
    $mask = New-Object bool[] $Size
    if ([string]::IsNullOrWhiteSpace($MaskText)) {
        return $mask
    }

    foreach ($rawPart in ($MaskText -split '[;, ]+')) {
        if ([string]::IsNullOrWhiteSpace($rawPart)) {
            continue
        }

        $part = $rawPart.Trim()
        if ($part -match '^(.+)-(.+)$') {
            $start = [int](Convert-MaskNumber $Matches[1])
            $end = [int](Convert-MaskNumber $Matches[2])
        } else {
            $start = [int](Convert-MaskNumber $part)
            $end = $start
        }

        if ($end -lt $start) {
            throw "Mask range '$part' ends before it starts."
        }

        if ($end -ge $Size) {
            throw "Mask range '$part' is outside the function range."
        }

        for ($offset = $start; $offset -le $end; $offset++) {
            $mask[$offset] = $true
        }
    }

    return $mask
}

function Get-PriorityScore([string]$Name, [int]$DiffCount, [int]$Size) {
    $namePenalty = 0
    if ($Name -match '^FUN_') {
        $namePenalty = 2000
    } elseif ($Name -match '^switchD_|SwitchCase') {
        $namePenalty = 1000
    } elseif ($Name -notmatch '^Ot') {
        $namePenalty = 500
    }

    return $DiffCount + $namePenalty + [int]($Size / 512)
}

$manifestFullPath = Resolve-RepoPath $ManifestPath
$originalFullPath = Resolve-RepoPath $OriginalPath
$originalDllFullPath = Resolve-RepoPath $OriginalDllPath
$candidateFullPath = Resolve-RepoPath $CandidatePath
$candidateMapFullPath = Resolve-RepoPath $CandidateMapPath
$outputFullPath = Join-Path $repoRoot $OutputDirectory
New-Item -ItemType Directory -Force -Path $outputFullPath | Out-Null

$exeImage = Get-PeImage $originalFullPath
$dllImage = Get-PeImage $originalDllFullPath
$candidateImage = Get-PeImage $candidateFullPath
$mapSymbols = Get-MapSymbols $candidateMapFullPath $candidateImage.ImageBase

$rows = Import-Csv -LiteralPath $manifestFullPath |
    Where-Object { $_.notes -like $NotesPattern }

$results = @()
foreach ($row in $rows) {
    $status = "OK"
    $diffOffsets = @()
    $diffCount = $null
    $candidateRva = $null
    $size = [int](Convert-HexNumber $row.size)
    $originalRva = Convert-HexNumber $row.original_rva
    $originalImage = if ($row.program -match 'DLL') { $dllImage } else { $exeImage }

    try {
        $candidateRva = Resolve-CandidateRva $row $mapSymbols $candidateImage.ImageBase
        $originalBytes = Read-RvaBytes $originalImage $originalRva $size
        $candidateBytes = Read-RvaBytes $candidateImage $candidateRva $size

        $mask = Read-Mask $row.mask $size
        for ($i = 0; $i -lt $size; $i++) {
            if ($ApplyMasks -and $mask[$i]) {
                continue
            }

            if ($originalBytes[$i] -ne $candidateBytes[$i]) {
                $diffOffsets += $i
            }
        }
        $diffCount = $diffOffsets.Count
    } catch {
        $status = $_.Exception.Message
        $diffCount = 2147483647
    }

    $lane = Get-Lane $row.name
    $priority = Get-PriorityScore $row.name $diffCount $size
    $diffPercent = if ($size -gt 0 -and $diffCount -lt 2147483647) {
        [System.Math]::Round(($diffCount / [double]$size) * 100.0, 2)
    } else {
        $null
    }

    $results += [pscustomobject]@{
        Name            = $row.name
        Program         = $row.program
        Lane            = $lane
        OriginalRva     = ("0x{0:x}" -f $originalRva)
        Size            = $size
        CandidateRva    = if ($candidateRva -ne $null) { "0x{0:x}" -f $candidateRva } else { "" }
        CandidateSymbol = $row.candidate_symbol
        DiffCount       = $diffCount
        DiffPercent     = $diffPercent
        ResidualClass   = Get-ResidualClass $diffCount $size
        PriorityScore   = $priority
        Status          = $status
        DiffOffsets     = if ($IncludeOffsets) {
            ($diffOffsets | ForEach-Object { "0x{0:x}" -f $_ }) -join " "
        } else {
            ""
        }
        Notes           = $row.notes
    }
}

$sorted = $results | Sort-Object PriorityScore, DiffCount, Name
$csvPath = Join-Path $outputFullPath "wip-residual-dashboard.csv"
$mdPath = Join-Path $outputFullPath "wip-residual-dashboard.md"
$sorted | Export-Csv -LiteralPath $csvPath -NoTypeInformation

$topRows = @($sorted | Select-Object -First $Top)
$summary = [ordered]@{
    TotalRows  = @($results).Count
    OKRows     = @($results | Where-Object { $_.Status -eq "OK" }).Count
    ClosedRows = @($results | Where-Object { $_.DiffCount -eq 0 }).Count
    TinyRows   = @($results | Where-Object { $_.ResidualClass -eq "tiny" }).Count
    NearRows   = @($results | Where-Object { $_.ResidualClass -eq "near" }).Count
    SmallRows  = @($results | Where-Object { $_.ResidualClass -eq "small" }).Count
}

$markdown = New-Object System.Collections.Generic.List[string]
$markdown.Add("# WIP Residual Dashboard")
$markdown.Add("")
$markdown.Add(("Generated: {0:yyyy-MM-dd HH:mm:ss zzz}" -f (Get-Date)))
$markdown.Add("")
$markdown.Add(("Manifest: ``{0}``" -f $ManifestPath))
$markdown.Add(("Candidate: ``{0}``" -f $CandidatePath))
$markdown.Add("")
$markdown.Add("## Summary")
$markdown.Add("")
foreach ($key in $summary.Keys) {
    $markdown.Add(("- {0}: ``{1}``" -f $key, $summary[$key]))
}
$markdown.Add("")
$markdown.Add(("## Top {0} Ranked Targets" -f $Top))
$markdown.Add("")
$markdown.Add("| Rank | Name | Lane | RVA | Size | Diff | % | Class |")
$markdown.Add("|---:|---|---|---:|---:|---:|---:|---|")
$rank = 0
foreach ($item in $topRows) {
    $rank++
    $markdown.Add((
        "| {0} | ``{1}`` | {2} | ``{3}`` | {4} | {5} | {6} | {7} |" -f
        $rank,
        $item.Name,
        $item.Lane,
        $item.OriginalRva,
        $item.Size,
        $item.DiffCount,
        $item.DiffPercent,
        $item.ResidualClass))
}
$markdown.Add("")
$markdown.Add(("CSV output: ``{0}``" -f $csvPath))
[System.IO.File]::WriteAllLines($mdPath, $markdown.ToArray())

Write-Host "WIP residual dashboard"
Write-Host ("  Rows scanned: {0}" -f @($results).Count)
Write-Host ("  CSV:          {0}" -f $csvPath)
Write-Host ("  Markdown:     {0}" -f $mdPath)
Write-Host ""
$topRows |
    Select-Object Name, Lane, OriginalRva, Size, DiffCount, DiffPercent, ResidualClass |
    Format-Table -AutoSize
