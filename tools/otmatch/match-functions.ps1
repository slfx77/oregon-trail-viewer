param(
    [Parameter(Mandatory = $true)]
    [string]$ManifestPath,

    [Parameter(Mandatory = $true)]
    [string]$OriginalPath,

    [string]$OriginalDllPath,

    [Parameter(Mandatory = $true)]
    [string]$CandidatePath,

    [string]$CandidateMapPath,

    [string]$CandidateLcmtPath,

    [string]$CandidateLcmtMapPath,

    [string]$CandidateDllcrtPath,

    [string]$CandidateDllcrtMapPath,

    [string]$DefaultProgram = "Oregon32.exe",

    [switch]$SummaryOnly,

    [switch]$AllowMismatches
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

function Format-OtHex([uint64]$Value) {
    return ("0x{0:x8}" -f $Value)
}

function Read-U16([byte[]]$Bytes, [int]$Offset) {
    return [uint16](
        ([uint64]$Bytes[$Offset]) -bor
        (([uint64]$Bytes[($Offset + 1)]) -shl 8))
}

function Read-U32([byte[]]$Bytes, [int]$Offset) {
    return [uint32](
        ([uint64]$Bytes[$Offset]) -bor
        (([uint64]$Bytes[($Offset + 1)]) -shl 8) -bor
        (([uint64]$Bytes[($Offset + 2)]) -shl 16) -bor
        (([uint64]$Bytes[($Offset + 3)]) -shl 24))
}

function Read-U64([byte[]]$Bytes, [int]$Offset) {
    $low = [uint64](Read-U32 $Bytes $Offset)
    $high = [uint64](Read-U32 $Bytes ($Offset + 4))
    return $low -bor ($high -shl 32)
}

function Get-PeImage([string]$Path) {
    $resolvedPath = (Resolve-Path $Path).Path
    $bytes = [System.IO.File]::ReadAllBytes($resolvedPath)
    if ($bytes.Length -lt 0x40) {
        throw "PE file is too small: $resolvedPath"
    }

    if ($bytes[0] -ne 0x4d -or $bytes[1] -ne 0x5a) {
        throw "Missing MZ header: $resolvedPath"
    }

    $peOffset = [int](Read-U32 $bytes 0x3c)
    if ($peOffset + 0x18 -gt $bytes.Length) {
        throw "Invalid PE header offset in $resolvedPath."
    }

    if ($bytes[$peOffset] -ne 0x50 -or $bytes[($peOffset + 1)] -ne 0x45 -or
        $bytes[($peOffset + 2)] -ne 0x00 -or $bytes[($peOffset + 3)] -ne 0x00) {
        throw "Missing PE signature: $resolvedPath"
    }

    $coffOffset = $peOffset + 4
    $sectionCount = [int](Read-U16 $bytes ($coffOffset + 2))
    $optionalHeaderSize = [int](Read-U16 $bytes ($coffOffset + 16))
    $optionalHeaderOffset = $coffOffset + 20
    $optionalMagic = Read-U16 $bytes $optionalHeaderOffset

    if ($optionalMagic -eq 0x10b) {
        $imageBase = [uint64](Read-U32 $bytes ($optionalHeaderOffset + 28))
    }
    elseif ($optionalMagic -eq 0x20b) {
        $imageBase = Read-U64 $bytes ($optionalHeaderOffset + 24)
    }
    else {
        throw ("Unsupported PE optional header magic 0x{0:x} in {1}." -f $optionalMagic, $resolvedPath)
    }

    $sizeOfHeaders = [uint64](Read-U32 $bytes ($optionalHeaderOffset + 60))
    $sectionTableOffset = $optionalHeaderOffset + $optionalHeaderSize
    $sections = @()

    for ($index = 0; $index -lt $sectionCount; $index++) {
        $sectionOffset = $sectionTableOffset + ($index * 40)
        if ($sectionOffset + 40 -gt $bytes.Length) {
            throw "Section table is truncated in $resolvedPath."
        }

        $nameBytes = New-Object byte[] 8
        [System.Array]::Copy($bytes, $sectionOffset, $nameBytes, 0, 8)
        $name = [System.Text.Encoding]::ASCII.GetString($nameBytes).Trim([char]0)

        $sections += [pscustomobject]@{
            Name = $name
            VirtualSize = [uint64](Read-U32 $bytes ($sectionOffset + 8))
            VirtualAddress = [uint64](Read-U32 $bytes ($sectionOffset + 12))
            RawSize = [uint64](Read-U32 $bytes ($sectionOffset + 16))
            RawPointer = [uint64](Read-U32 $bytes ($sectionOffset + 20))
        }
    }

    return [pscustomobject]@{
        Path = $resolvedPath
        Bytes = $bytes
        ImageBase = $imageBase
        SizeOfHeaders = $sizeOfHeaders
        Sections = $sections
    }
}

function Convert-RvaToFileOffset($Image, [uint64]$Rva) {
    if ($Rva -lt $Image.SizeOfHeaders) {
        return [int]$Rva
    }

    foreach ($section in $Image.Sections) {
        $sectionStart = [uint64]$section.VirtualAddress
        $sectionSpan = [System.Math]::Max([uint64]$section.VirtualSize, [uint64]$section.RawSize)
        $sectionEnd = $sectionStart + $sectionSpan

        if ($Rva -ge $sectionStart -and $Rva -lt $sectionEnd) {
            $delta = $Rva - $sectionStart
            if ($delta -ge [uint64]$section.RawSize) {
                throw ("RVA {0} maps into virtual padding for section {1} in {2}." -f
                    (Format-OtHex $Rva), $section.Name, $Image.Path)
            }

            return [int]([uint64]$section.RawPointer + $delta)
        }
    }

    throw ("RVA {0} does not map to a file section in {1}." -f (Format-OtHex $Rva), $Image.Path)
}

function Read-PeRange($Image, [uint64]$Rva, [uint64]$Size) {
    if ($Size -gt [uint64][int]::MaxValue) {
        throw "Range is too large to compare in one pass: $Size bytes."
    }

    $offset = Convert-RvaToFileOffset $Image $Rva
    $sizeAsInt = [int]$Size
    if (($offset + $sizeAsInt) -gt $Image.Bytes.Length) {
        throw ("Range {0}+{1} extends past end of {2}." -f
            (Format-OtHex $Rva), $sizeAsInt, $Image.Path)
    }

    $range = New-Object byte[] $sizeAsInt
    [System.Array]::Copy($Image.Bytes, $offset, $range, 0, $sizeAsInt)
    return $range
}

function Resolve-RvaFromVa([uint64]$Va, [uint64]$ImageBase, [string]$FieldName) {
    if ($Va -lt $ImageBase) {
        throw ("{0} value {1} is below image base {2}." -f
            $FieldName, (Format-OtHex $Va), (Format-OtHex $ImageBase))
    }

    return $Va - $ImageBase
}

function Read-MsvcMapSymbols([string]$Path, [uint64]$CandidateImageBase) {
    if ([string]::IsNullOrWhiteSpace($Path)) {
        return @{}
    }

    $resolvedPath = (Resolve-Path $Path).Path
    $symbols = @{}
    foreach ($line in Get-Content $resolvedPath) {
        if ($line -match '^\s*[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8,16}\s+(\S+)\s+([0-9A-Fa-f]{8,16})(?:\s|$)') {
            $symbolName = $Matches[1]
            $symbolVa = [uint64]::Parse(
                $Matches[2],
                [System.Globalization.NumberStyles]::HexNumber,
                [System.Globalization.CultureInfo]::InvariantCulture)

            if ($symbolVa -ge $CandidateImageBase) {
                $symbols[$symbolName] = $symbolVa - $CandidateImageBase
            }
        }
    }

    return $symbols
}

function Resolve-CandidateSymbolRva([string]$Expression, $CandidateSymbols) {
    $text = $Expression.Trim()
    if ($text -notmatch '^(?<symbol>.+?)(?:\s*\+\s*(?<offset>0x[0-9A-Fa-f]+|[0-9]+))?$') {
        throw "Invalid candidate_symbol expression '$Expression'."
    }

    $baseSymbol = $Matches["symbol"].Trim()
    $offset = [uint64]0
    if ($Matches.ContainsKey("offset") -and -not [string]::IsNullOrWhiteSpace($Matches["offset"])) {
        $offset = Parse-Number $Matches["offset"] "candidate_symbol.offset"
    }

    if (-not $CandidateSymbols.ContainsKey($baseSymbol)) {
        throw "candidate_symbol '$baseSymbol' was not found in the candidate map."
    }

    return [uint64]$CandidateSymbols[$baseSymbol] + $offset
}

function Resolve-CandidateRva($Row, $OriginalRva, $CandidateImage, $CandidateSymbols) {
    $candidateRvaText = Get-CsvField $Row "candidate_rva"
    if (-not [string]::IsNullOrWhiteSpace($candidateRvaText)) {
        return Parse-Number $candidateRvaText "candidate_rva"
    }

    $candidateVaText = Get-CsvField $Row "candidate_va"
    if (-not [string]::IsNullOrWhiteSpace($candidateVaText)) {
        $candidateVa = Parse-Number $candidateVaText "candidate_va"
        return Resolve-RvaFromVa $candidateVa $CandidateImage.ImageBase "candidate_va"
    }

    $candidateSymbol = (Get-CsvField $Row "candidate_symbol").Trim()
    if (-not [string]::IsNullOrWhiteSpace($candidateSymbol)) {
        return Resolve-CandidateSymbolRva $candidateSymbol $CandidateSymbols
    }

    return $OriginalRva
}

function Get-OriginalRva($Row, $OriginalImage) {
    $originalRvaText = Get-CsvField $Row "original_rva"
    if (-not [string]::IsNullOrWhiteSpace($originalRvaText)) {
        return Parse-Number $originalRvaText "original_rva"
    }

    $originalVa = Parse-Number (Get-CsvField $Row "original_va") "original_va"
    return Resolve-RvaFromVa $originalVa $OriginalImage.ImageBase "original_va"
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
            $start = Parse-Number $Matches[1] "mask.start"
            $end = Parse-Number $Matches[2] "mask.end"
        }
        else {
            $start = Parse-Number $part "mask.offset"
            $end = $start
        }

        if ($end -lt $start) {
            throw "Mask range '$part' ends before it starts."
        }

        if ($end -ge [uint64]$Size) {
            throw "Mask range '$part' is outside the function range."
        }

        for ($offset = [int]$start; $offset -le [int]$end; $offset++) {
            $mask[$offset] = $true
        }
    }

    return $mask
}

function Copy-WithMask([byte[]]$Bytes, [bool[]]$Mask) {
    $copy = New-Object byte[] $Bytes.Length
    [System.Array]::Copy($Bytes, $copy, $Bytes.Length)
    for ($index = 0; $index -lt $copy.Length; $index++) {
        if ($Mask[$index]) {
            $copy[$index] = 0
        }
    }

    return $copy
}

function Get-Sha256Hex([byte[]]$Bytes) {
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return (($sha.ComputeHash($Bytes) | ForEach-Object { $_.ToString("x2") }) -join "")
    }
    finally {
        $sha.Dispose()
    }
}

function Find-FirstDifference([byte[]]$Left, [byte[]]$Right, [bool[]]$Mask) {
    for ($index = 0; $index -lt $Left.Length; $index++) {
        if ($Mask[$index]) {
            continue
        }

        if ($Left[$index] -ne $Right[$index]) {
            return $index
        }
    }

    return $null
}

$manifest = @(Import-Csv (Resolve-Path $ManifestPath).Path)
if ($manifest.Count -eq 0) {
    throw "Manifest has no function rows: $ManifestPath"
}

$originalImage = Get-PeImage $OriginalPath
$candidateImage = Get-PeImage $CandidatePath
$candidateSymbols = Read-MsvcMapSymbols -Path $CandidateMapPath -CandidateImageBase $candidateImage.ImageBase

# Map manifest `program` values to their loaded PE images. The default
# program is Oregon32.exe; rows attributed to OREGON32.DLL need
# -OriginalDllPath to be passed.
$originalImages = @{
    $DefaultProgram = $originalImage
}
if (-not [string]::IsNullOrWhiteSpace($OriginalDllPath)) {
    $originalImages["OREGON32.DLL"] = Get-PeImage $OriginalDllPath
}

# Map manifest `candidate_dll` values to their loaded candidate PE images
# and per-DLL symbol tables. Default candidate is the LIBC-anchored DLL;
# rows targeting LIBCMT-linked OREGON32.DLL helpers set candidate_dll=lcmt
# and resolve through the companion otwin-match-candidates-lcmt.dll.
$candidateImages = @{
    "" = $candidateImage
    "default" = $candidateImage
    "libc" = $candidateImage
}
$candidateSymbolTables = @{
    "" = $candidateSymbols
    "default" = $candidateSymbols
    "libc" = $candidateSymbols
}
if (-not [string]::IsNullOrWhiteSpace($CandidateLcmtPath)) {
    $lcmtImage = Get-PeImage $CandidateLcmtPath
    $lcmtSymbols = Read-MsvcMapSymbols -Path $CandidateLcmtMapPath -CandidateImageBase $lcmtImage.ImageBase
    $candidateImages["lcmt"] = $lcmtImage
    $candidateSymbolTables["lcmt"] = $lcmtSymbols
}
if (-not [string]::IsNullOrWhiteSpace($CandidateDllcrtPath)) {
    $dllcrtImage = Get-PeImage $CandidateDllcrtPath
    $dllcrtSymbols = Read-MsvcMapSymbols -Path $CandidateDllcrtMapPath -CandidateImageBase $dllcrtImage.ImageBase
    $candidateImages["dllcrt"] = $dllcrtImage
    $candidateSymbolTables["dllcrt"] = $dllcrtSymbols
}

$results = @()
foreach ($row in $manifest) {
    $name = Get-CsvField $row "name"
    if ([string]::IsNullOrWhiteSpace($name)) {
        $name = "<unnamed>"
    }

    try {
        $rowProgram = (Get-CsvField $row "program").Trim()
        if ([string]::IsNullOrWhiteSpace($rowProgram)) {
            $rowProgram = $DefaultProgram
        }
        if (-not $originalImages.ContainsKey($rowProgram)) {
            throw "Manifest row references program '$rowProgram' but no matching original PE was provided. Pass -OriginalDllPath to enable OREGON32.DLL rows."
        }
        $rowOriginalImage = $originalImages[$rowProgram]

        $rowCandidateDll = (Get-CsvField $row "candidate_dll").Trim().ToLowerInvariant()
        if (-not $candidateImages.ContainsKey($rowCandidateDll)) {
            throw "Manifest row references candidate_dll '$rowCandidateDll' but no matching candidate PE was provided. Pass -CandidateLcmtPath / -CandidateLcmtMapPath to enable lcmt rows."
        }
        $rowCandidateImage = $candidateImages[$rowCandidateDll]
        $rowCandidateSymbols = $candidateSymbolTables[$rowCandidateDll]

        $originalRva = Get-OriginalRva $row $rowOriginalImage
        $candidateRva = Resolve-CandidateRva $row $originalRva $rowCandidateImage $rowCandidateSymbols
        $size = Parse-Number (Get-CsvField $row "size") "size"
        if ($size -eq 0) {
            throw "Function size cannot be zero."
        }

        $originalBytes = Read-PeRange $rowOriginalImage $originalRva $size
        $candidateBytes = Read-PeRange $rowCandidateImage $candidateRva $size
        $mask = Read-Mask (Get-CsvField $row "mask") ([int]$size)
        $originalComparable = Copy-WithMask $originalBytes $mask
        $candidateComparable = Copy-WithMask $candidateBytes $mask
        $firstDifference = Find-FirstDifference $originalComparable $candidateComparable $mask
        $status = if ($null -eq $firstDifference) { "match" } else { "mismatch" }

        $results += [pscustomobject]@{
            status = $status
            name = $name
            original_rva = Format-OtHex $originalRva
            candidate_rva = Format-OtHex $candidateRva
            size = $size
            first_diff = if ($null -eq $firstDifference) { "" } else { Format-OtHex ([uint64]$firstDifference) }
            original_sha256 = (Get-Sha256Hex $originalComparable).Substring(0, 16)
            candidate_sha256 = (Get-Sha256Hex $candidateComparable).Substring(0, 16)
        }
    }
    catch {
        $errorMessage = $_.Exception.Message

        $results += [pscustomobject]@{
            status = "error"
            name = $name
            original_rva = ""
            candidate_rva = ""
            size = ""
            first_diff = ""
            original_sha256 = ""
            candidate_sha256 = $errorMessage
        }
    }
}

if (-not $SummaryOnly) {
    $results | Format-Table -AutoSize
}

$failed = @($results | Where-Object { $_.status -ne "match" })
if ($failed.Count -ne 0) {
    Write-Host ""
    Write-Host ("Function match failures: {0}/{1}" -f $failed.Count, $results.Count)
    foreach ($failure in $failed) {
        if (-not [string]::IsNullOrWhiteSpace([string]$failure.candidate_sha256)) {
            Write-Host ("  {0}: {1}" -f $failure.name, $failure.candidate_sha256)
        }
    }

    if (-not $AllowMismatches) {
        exit 1
    }
}
else {
    Write-Host ""
    Write-Host ("All function ranges matched: {0}/{0}" -f $results.Count)
}

if ($SummaryOnly) {
    $results |
        Group-Object status |
        Sort-Object Name |
        ForEach-Object { Write-Host ("  {0}: {1}" -f $_.Name, $_.Count) }
}
