param(
    [Parameter(Mandatory = $true)]
    [string]$OriginalPath,

    [Parameter(Mandatory = $true)]
    [uint64]$OriginalRva,

    [Parameter(Mandatory = $true)]
    [int]$Size,

    [Parameter(Mandatory = $true)]
    [string]$CandidatePath,

    [Parameter(Mandatory = $true)]
    [string]$CandidateMapPath,

    [Parameter(Mandatory = $true)]
    [string]$CandidateSymbol,

    [string]$CandidateObjectPath,

    [string]$CandidateObjectDirectory,

    [string]$DumpbinPath = "C:\msdev\bin\DUMPBIN.EXE",

    [uint64]$ContextBytes = 0x10,

    [switch]$DumpHex
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

function Read-U16([byte[]]$b, [int]$o) {
    return [uint16](([uint64]$b[$o]) -bor (([uint64]$b[$o + 1]) -shl 8))
}

function Read-U32([byte[]]$b, [int]$o) {
    return [uint32](
        ([uint64]$b[$o]) -bor
        (([uint64]$b[$o + 1]) -shl 8) -bor
        (([uint64]$b[$o + 2]) -shl 16) -bor
        (([uint64]$b[$o + 3]) -shl 24))
}

function Get-PeImageInfo([string]$Path) {
    $resolved = (Resolve-Path -LiteralPath $Path).Path
    $bytes = [System.IO.File]::ReadAllBytes($resolved)
    $peOff = [int](Read-U32 $bytes 0x3c)
    $coff = $peOff + 4
    $optOff = $coff + 20
    $magic = Read-U16 $bytes $optOff
    if ($magic -eq 0x10b) {
        $imageBase = [uint64](Read-U32 $bytes ($optOff + 28))
    } elseif ($magic -eq 0x20b) {
        throw "PE32+ images are not supported by this helper: $Path"
    } else {
        throw ("Unsupported optional header magic 0x{0:x}: {1}" -f $magic, $Path)
    }

    return [pscustomobject]@{
        Path      = $resolved
        ImageBase = $imageBase
    }
}

function Resolve-MapSymbol([string]$MapPath, [string]$Symbol) {
    $symbolExpression = $Symbol.Trim()
    if ($symbolExpression -notmatch '^(?<symbol>.+?)(?:\s*\+\s*(?<offset>0x[0-9a-fA-F]+|[0-9]+))?$') {
        throw "Invalid candidate symbol expression: $Symbol"
    }

    $baseSymbol = $Matches["symbol"].Trim()
    $offset = [uint64]0
    if ($Matches.ContainsKey("offset") -and -not [string]::IsNullOrWhiteSpace($Matches["offset"])) {
        $offsetText = $Matches["offset"]
        if ($offsetText.StartsWith("0x", [System.StringComparison]::OrdinalIgnoreCase)) {
            $offset = [uint64]::Parse($offsetText.Substring(2), [System.Globalization.NumberStyles]::HexNumber)
        } else {
            $offset = [uint64]::Parse($offsetText, [System.Globalization.NumberStyles]::Integer)
        }
    }

    $resolved = (Resolve-Path -LiteralPath $MapPath).Path
    foreach ($line in Get-Content -LiteralPath $resolved) {
        if ($line -match '^\s*\d+:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]+)\s+\S+\s+(.+?)\s*$') {
            if ($matches[1] -eq $baseSymbol) {
                $va = [uint64]::Parse($matches[2], [System.Globalization.NumberStyles]::HexNumber)
                return [pscustomobject]@{
                    Symbol = $matches[1]
                    Va     = $va + $offset
                    SymbolOffset = $offset
                    Object = $matches[3].Trim()
                }
            }
        }
    }

    throw "Symbol not found in map: $baseSymbol"
}

function Resolve-CandidateObjectPath($MapInfo, [string]$MapPath, [string]$ExplicitPath, [string]$ObjectDirectory) {
    if (-not [string]::IsNullOrWhiteSpace($ExplicitPath)) {
        return (Resolve-Path -LiteralPath $ExplicitPath).Path
    }

    $searchRoot = if ([string]::IsNullOrWhiteSpace($ObjectDirectory)) {
        Split-Path -Parent (Resolve-Path -LiteralPath $MapPath).Path
    } else {
        (Resolve-Path -LiteralPath $ObjectDirectory).Path
    }

    $objectName = Split-Path -Leaf $MapInfo.Object
    $candidate = Join-Path $searchRoot $objectName
    if (Test-Path -LiteralPath $candidate -PathType Leaf) {
        return (Resolve-Path -LiteralPath $candidate).Path
    }

    $found = Get-ChildItem -LiteralPath $searchRoot -Filter $objectName -File -Recurse -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($null -ne $found) {
        return $found.FullName
    }

    return $null
}

function Copy-ToDumpbinFriendlyPath([string]$Path) {
    $resolved = (Resolve-Path -LiteralPath $Path).Path
    if ($resolved -notmatch '\s') {
        return $resolved
    }

    $extension = [System.IO.Path]::GetExtension($resolved)
    if ([string]::IsNullOrWhiteSpace($extension)) {
        $extension = ".bin"
    }

    $sha1 = [System.Security.Cryptography.SHA1]::Create()
    try {
        $hashBytes = $sha1.ComputeHash([System.Text.Encoding]::UTF8.GetBytes($resolved))
    } finally {
        $sha1.Dispose()
    }
    $hash = [System.BitConverter]::ToString($hashBytes).Replace("-", "").Substring(0, 12).ToLowerInvariant()
    $tempPath = Join-Path $env:TEMP ("otmatch-dumpbin-{0}{1}" -f $hash, $extension)
    Copy-Item -LiteralPath $resolved -Destination $tempPath -Force
    return $tempPath
}

function Invoke-DumpbinDisasm([string]$InputPath, [string]$Dumpbin) {
    if (-not (Test-Path -LiteralPath $Dumpbin -PathType Leaf)) {
        throw "dumpbin was not found at '$Dumpbin'. Pass -DumpbinPath to override."
    }

    $friendlyInput = Copy-ToDumpbinFriendlyPath $InputPath
    $outPath = Join-Path $env:TEMP ("otmatch-dumpbin-{0}.txt" -f ([System.Guid]::NewGuid().ToString("N")))
    & $Dumpbin /DISASM /OUT:$outPath $friendlyInput | Out-Null
    if ($LASTEXITCODE -ne 0) {
        throw "dumpbin failed for '$InputPath' (exit $LASTEXITCODE)."
    }

    return Get-Content -LiteralPath $outPath
}

function Write-PeDisassemblyRange([string[]]$Lines, [uint64]$StartVa, [int]$Size, [uint64]$Context) {
    $from = if ($StartVa -gt $Context) { $StartVa - $Context } else { 0 }
    $to = $StartVa + [uint64]$Size + $Context
    $matched = 0

    foreach ($line in $Lines) {
        if ($line -match '^\s*([0-9a-fA-F]{8}):') {
            $va = [uint64]::Parse($matches[1], [System.Globalization.NumberStyles]::HexNumber)
            if ($va -ge $from -and $va -lt $to) {
                Write-Host $line
                $matched++
            }
        }
    }

    if ($matched -eq 0) {
        Write-Host ("  <no dumpbin lines found for VA range 0x{0:x8}-0x{1:x8}>" -f $StartVa, ($StartVa + [uint64]$Size))
    }
}

function Write-ObjectSymbolDisassembly([string[]]$Lines, [string]$Symbol) {
    $start = -1
    for ($i = 0; $i -lt $Lines.Count; $i++) {
        if ($Lines[$i].StartsWith($Symbol)) {
            $start = $i
            break
        }
    }

    if ($start -lt 0) {
        Write-Host "  <candidate symbol was not found in dumpbin object disassembly>"
        return
    }

    for ($i = $start; $i -lt $Lines.Count; $i++) {
        $line = $Lines[$i]
        if ($i -gt $start -and $line -match '^\S.*:\s*$') {
            break
        }
        Write-Host $line
    }
}

$scriptRoot = Split-Path -Parent $PSCommandPath
$diffArgs = @(
    "-NoProfile",
    "-ExecutionPolicy", "Bypass",
    "-File", (Join-Path $scriptRoot "diff-symbol-bytes.ps1"),
    "-OriginalPath", $OriginalPath,
    "-OriginalRva", ("0x{0:x}" -f $OriginalRva),
    "-Size", $Size,
    "-CandidatePath", $CandidatePath,
    "-CandidateMapPath", $CandidateMapPath,
    "-CandidateSymbol", $CandidateSymbol
)
if ($DumpHex) {
    $diffArgs += "-DumpHex"
}

Write-Host "== Byte diff =="
& powershell @diffArgs
if ($LASTEXITCODE -ne 0) {
    throw "diff-symbol-bytes.ps1 failed."
}

$originalInfo = Get-PeImageInfo $OriginalPath
$candidateInfo = Get-PeImageInfo $CandidatePath
$mapInfo = Resolve-MapSymbol $CandidateMapPath $CandidateSymbol
$candidateRva = $mapInfo.Va - $candidateInfo.ImageBase
$candidateObject = Resolve-CandidateObjectPath $mapInfo $CandidateMapPath $CandidateObjectPath $CandidateObjectDirectory

Write-Host ""
Write-Host "== Disassembly context =="
Write-Host ("Original VA:   0x{0:x8}" -f ($originalInfo.ImageBase + $OriginalRva))
Write-Host ("Original RVA:  0x{0:x8}" -f $OriginalRva)
Write-Host ("Candidate VA:  0x{0:x8}" -f $mapInfo.Va)
Write-Host ("Candidate RVA: 0x{0:x8}" -f $candidateRva)
Write-Host ("Candidate obj: {0}" -f $(if ($null -eq $candidateObject) { "<not found: $($mapInfo.Object)>" } else { $candidateObject }))

Write-Host ""
Write-Host "== Original PE disassembly =="
$originalLines = Invoke-DumpbinDisasm $OriginalPath $DumpbinPath
Write-PeDisassemblyRange $originalLines ($originalInfo.ImageBase + $OriginalRva) $Size $ContextBytes

Write-Host ""
Write-Host "== Candidate object disassembly =="
if ($null -ne $candidateObject) {
    $objectLines = Invoke-DumpbinDisasm $candidateObject $DumpbinPath
    Write-ObjectSymbolDisassembly $objectLines $mapInfo.Symbol
} else {
    Write-Host "  <candidate object not found; falling back to candidate PE disassembly>"
    $candidateLines = Invoke-DumpbinDisasm $CandidatePath $DumpbinPath
    Write-PeDisassemblyRange $candidateLines $mapInfo.Va $Size $ContextBytes
}
