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

    [string]$ResultsCsvPath,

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

function Resolve-OptionalPath([string]$Path) {
    if ([string]::IsNullOrWhiteSpace($Path)) {
        return ""
    }

    return (Resolve-Path $Path).Path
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
        if ($line -match '^\s*[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8,16}\s+(\S+)\s+([0-9A-Fa-f]{8,16})(?:\s+(.*\S))?\s*$') {
            $symbolName = $Matches[1]
            $symbolVa = [uint64]::Parse(
                $Matches[2],
                [System.Globalization.NumberStyles]::HexNumber,
                [System.Globalization.CultureInfo]::InvariantCulture)

            if ($symbolVa -ge $CandidateImageBase) {
                $objectName = ""
                if ($Matches.Count -ge 4 -and -not [string]::IsNullOrWhiteSpace($Matches[3])) {
                    $remainder = $Matches[3].Trim()
                    $tokens = @($remainder -split '\s+')
                    if ($tokens.Count -ne 0 -and $tokens[($tokens.Count - 1)] -notmatch '^[fFiI]+$') {
                        $objectName = $tokens[($tokens.Count - 1)]
                    }
                }

                $occurrence = [pscustomobject]@{
                    Symbol = $symbolName
                    Rva = $symbolVa - $CandidateImageBase
                    Object = $objectName
                }
                if (-not $symbols.ContainsKey($symbolName)) {
                    $symbols[$symbolName] = @()
                }
                $symbols[$symbolName] = @($symbols[$symbolName]) + $occurrence
            }
        }
    }

    return $symbols
}

function Resolve-CandidateSymbol([string]$Expression, [string]$ObjectQualifier, $CandidateSymbols) {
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

    $occurrences = @($CandidateSymbols[$baseSymbol])
    if (-not [string]::IsNullOrWhiteSpace($ObjectQualifier)) {
        $qualifiedOccurrences = @($occurrences | Where-Object {
            [string]::Equals(
                [string]$_.Object,
                $ObjectQualifier.Trim(),
                [System.StringComparison]::OrdinalIgnoreCase)
        })
        if ($qualifiedOccurrences.Count -eq 0) {
            $availableObjects = @($occurrences | ForEach-Object { [string]$_.Object } | Sort-Object -Unique)
            throw ("candidate_symbol '{0}' was not found in candidate_object '{1}'. Available objects: {2}." -f
                $baseSymbol, $ObjectQualifier.Trim(), ($availableObjects -join ", "))
        }
        $occurrences = $qualifiedOccurrences
    }

    if ($occurrences.Count -ne 1) {
        $locations = @($occurrences | ForEach-Object {
            "{0}@{1}" -f $_.Object, (Format-OtHex ([uint64]$_.Rva))
        })
        if ([string]::IsNullOrWhiteSpace($ObjectQualifier)) {
            throw ("candidate_symbol '{0}' is ambiguous ({1} occurrences: {2}); set candidate_object in the manifest." -f
                $baseSymbol, $occurrences.Count, ($locations -join ", "))
        }

        throw ("candidate_symbol '{0}' in candidate_object '{1}' is not unique ({2} occurrences: {3})." -f
            $baseSymbol, $ObjectQualifier.Trim(), $occurrences.Count, ($locations -join ", "))
    }

    $selected = $occurrences[0]
    return [pscustomobject]@{
        Rva = [uint64]$selected.Rva + $offset
        BaseSymbol = $baseSymbol
        Object = [string]$selected.Object
    }
}

function Resolve-CandidateLocator($Row, $OriginalRva, $CandidateImage, $CandidateSymbols) {
    $candidateRvaText = Get-CsvField $Row "candidate_rva"
    if (-not [string]::IsNullOrWhiteSpace($candidateRvaText)) {
        if (-not [string]::IsNullOrWhiteSpace((Get-CsvField $Row "candidate_object"))) {
            throw "candidate_object requires candidate_symbol; it cannot qualify candidate_rva."
        }
        return [pscustomobject]@{
            Rva = Parse-Number $candidateRvaText "candidate_rva"
            Kind = "candidate_rva"
            Locator = $candidateRvaText.Trim()
            Symbol = ""
            Object = ""
        }
    }

    $candidateVaText = Get-CsvField $Row "candidate_va"
    if (-not [string]::IsNullOrWhiteSpace($candidateVaText)) {
        if (-not [string]::IsNullOrWhiteSpace((Get-CsvField $Row "candidate_object"))) {
            throw "candidate_object requires candidate_symbol; it cannot qualify candidate_va."
        }
        $candidateVa = Parse-Number $candidateVaText "candidate_va"
        return [pscustomobject]@{
            Rva = Resolve-RvaFromVa $candidateVa $CandidateImage.ImageBase "candidate_va"
            Kind = "candidate_va"
            Locator = $candidateVaText.Trim()
            Symbol = ""
            Object = ""
        }
    }

    $candidateSymbol = (Get-CsvField $Row "candidate_symbol").Trim()
    if (-not [string]::IsNullOrWhiteSpace($candidateSymbol)) {
        $candidateObject = (Get-CsvField $Row "candidate_object").Trim()
        $resolvedSymbol = Resolve-CandidateSymbol $candidateSymbol $candidateObject $CandidateSymbols
        return [pscustomobject]@{
            Rva = [uint64]$resolvedSymbol.Rva
            Kind = "candidate_symbol"
            Locator = $candidateSymbol
            Symbol = $candidateSymbol
            Object = [string]$resolvedSymbol.Object
        }
    }

    if (-not [string]::IsNullOrWhiteSpace((Get-CsvField $Row "candidate_object"))) {
        throw "candidate_object requires candidate_symbol."
    }
    return [pscustomobject]@{
        Rva = $OriginalRva
        Kind = "original_rva"
        Locator = Format-OtHex $OriginalRva
        Symbol = ""
        Object = ""
    }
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

function Get-FileSha256Hex([string]$Path) {
    if ([string]::IsNullOrWhiteSpace($Path)) {
        return ""
    }

    $resolvedPath = (Resolve-Path -LiteralPath $Path).Path
    $stream = [System.IO.File]::OpenRead($resolvedPath)
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return (($sha.ComputeHash($stream) | ForEach-Object { $_.ToString("x2") }) -join "")
    }
    finally {
        $sha.Dispose()
        $stream.Dispose()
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

function Find-FirstRawDifference([byte[]]$Left, [byte[]]$Right) {
    for ($index = 0; $index -lt $Left.Length; $index++) {
        if ($Left[$index] -ne $Right[$index]) {
            return $index
        }
    }

    return $null
}

function Count-MaskBytes([bool[]]$Mask) {
    $count = 0
    foreach ($isMasked in $Mask) {
        if ($isMasked) {
            $count++
        }
    }

    return $count
}

function Get-ExpectedStatus($Row, [bool]$Required) {
    $expectedStatus = (Get-CsvField $Row "expected_status").Trim().ToLowerInvariant()
    if ([string]::IsNullOrWhiteSpace($expectedStatus)) {
        if ($Required) {
            throw "Missing required expected_status; expected 'match' or 'wip'."
        }
        return ""
    }

    if ($expectedStatus -ne "match" -and $expectedStatus -ne "wip") {
        throw "Invalid expected_status '$expectedStatus'; expected 'match' or 'wip'."
    }

    return $expectedStatus
}

function Get-ImplementationKind($Row, [bool]$Required) {
    $implementationKind = (Get-CsvField $Row "implementation_kind").Trim().ToLowerInvariant()
    if ([string]::IsNullOrWhiteSpace($implementationKind)) {
        if ($Required) {
            throw "Missing required implementation_kind; expected 'cpp', 'asm', or 'toolchain-lib'."
        }
        return ""
    }

    if ($implementationKind -ne "cpp" -and
        $implementationKind -ne "asm" -and
        $implementationKind -ne "toolchain-lib") {
        throw ("Invalid implementation_kind '{0}'; expected 'cpp', 'asm', or 'toolchain-lib'." -f
            $implementationKind)
    }

    return $implementationKind
}

$resolvedManifestPath = (Resolve-Path -LiteralPath $ManifestPath).Path
$manifestSha256 = Get-FileSha256Hex $resolvedManifestPath
$manifest = @(Import-Csv -LiteralPath $resolvedManifestPath)
if ($manifest.Count -eq 0) {
    throw "Manifest has no function rows: $ManifestPath"
}
$manifestColumns = @($manifest[0].PSObject.Properties.Name)
$expectedStatusRequired = $manifestColumns -contains "expected_status"
$implementationKindRequired = $manifestColumns -contains "implementation_kind"

$originalImage = Get-PeImage $OriginalPath
$candidateImage = Get-PeImage $CandidatePath
$resolvedCandidateMapPath = Resolve-OptionalPath $CandidateMapPath
$candidateSymbols = Read-MsvcMapSymbols -Path $resolvedCandidateMapPath -CandidateImageBase $candidateImage.ImageBase

# Map manifest `program` values to their loaded PE images. The default
# program is Oregon32.exe; rows attributed to OREGON32.DLL need
# -OriginalDllPath to be passed.
$originalImages = @{
    $DefaultProgram = $originalImage
}
if (-not [string]::IsNullOrWhiteSpace($OriginalDllPath)) {
    $originalImages["OREGON32.DLL"] = Get-PeImage $OriginalDllPath
}
$originalImageHashes = @{}
foreach ($key in $originalImages.Keys) {
    $originalImageHashes[$key] = Get-Sha256Hex $originalImages[$key].Bytes
}

# Map manifest `candidate_dll` values to their loaded candidate PE images,
# symbol occurrence tables, and the map that proves each selected symbol's
# object provenance. Default candidate is the LIBC-anchored DLL; rows targeting
# LIBCMT-linked helpers use the companion candidate images.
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
$candidateMapPaths = @{
    "" = $resolvedCandidateMapPath
    "default" = $resolvedCandidateMapPath
    "libc" = $resolvedCandidateMapPath
}
if (-not [string]::IsNullOrWhiteSpace($CandidateLcmtPath)) {
    $lcmtImage = Get-PeImage $CandidateLcmtPath
    $resolvedLcmtMapPath = Resolve-OptionalPath $CandidateLcmtMapPath
    $lcmtSymbols = Read-MsvcMapSymbols -Path $resolvedLcmtMapPath -CandidateImageBase $lcmtImage.ImageBase
    $candidateImages["lcmt"] = $lcmtImage
    $candidateSymbolTables["lcmt"] = $lcmtSymbols
    $candidateMapPaths["lcmt"] = $resolvedLcmtMapPath
}
if (-not [string]::IsNullOrWhiteSpace($CandidateDllcrtPath)) {
    $dllcrtImage = Get-PeImage $CandidateDllcrtPath
    $resolvedDllcrtMapPath = Resolve-OptionalPath $CandidateDllcrtMapPath
    $dllcrtSymbols = Read-MsvcMapSymbols -Path $resolvedDllcrtMapPath -CandidateImageBase $dllcrtImage.ImageBase
    $candidateImages["dllcrt"] = $dllcrtImage
    $candidateSymbolTables["dllcrt"] = $dllcrtSymbols
    $candidateMapPaths["dllcrt"] = $resolvedDllcrtMapPath
}
$candidateImageHashes = @{}
$candidateMapHashes = @{}
foreach ($key in $candidateImages.Keys) {
    $candidateImageHashes[$key] = Get-Sha256Hex $candidateImages[$key].Bytes
    $candidateMapHashes[$key] = Get-FileSha256Hex $candidateMapPaths[$key]
}

$results = @()
$rowIndex = 0
foreach ($row in $manifest) {
    $rowIndex++
    $name = (Get-CsvField $row "name").Trim()
    if ([string]::IsNullOrWhiteSpace($name)) {
        $name = "<unnamed>"
    }

    $rowProgram = (Get-CsvField $row "program").Trim()
    if ([string]::IsNullOrWhiteSpace($rowProgram)) {
        $rowProgram = $DefaultProgram
    }
    $rowCandidateDll = (Get-CsvField $row "candidate_dll").Trim().ToLowerInvariant()
    $expectedStatus = (Get-CsvField $row "expected_status").Trim().ToLowerInvariant()
    $implementationKind = (Get-CsvField $row "implementation_kind").Trim().ToLowerInvariant()
    $maskText = (Get-CsvField $row "mask").Trim()
    $candidateObjectQualifier = (Get-CsvField $row "candidate_object").Trim()

    $actualStatus = "error"
    $verificationStatus = "error"
    $promotionReady = $false
    $originalPathForResult = ""
    $originalFileSha256 = ""
    $originalRvaForResult = ""
    $candidatePathForResult = ""
    $candidateFileSha256 = ""
    $candidateMapPathForResult = ""
    $candidateMapSha256 = ""
    $candidateLocatorKind = ""
    $candidateLocator = ""
    $candidateSymbolForResult = (Get-CsvField $row "candidate_symbol").Trim()
    $candidateObjectForResult = ""
    $candidateRvaForResult = ""
    $sizeForResult = (Get-CsvField $row "size").Trim()
    $maskBytes = ""
    $comparedBytes = ""
    $rawMatch = ""
    $rawFirstDifferenceForResult = ""
    $firstDifferenceForResult = ""
    $originalRawSha256 = ""
    $candidateRawSha256 = ""
    $originalSha256 = ""
    $candidateSha256 = ""
    $errorMessage = ""

    try {
        $expectedStatus = Get-ExpectedStatus $row $expectedStatusRequired
        $implementationKind = Get-ImplementationKind $row $implementationKindRequired

        if (-not $originalImages.ContainsKey($rowProgram)) {
            throw "Manifest row references program '$rowProgram' but no matching original PE was provided. Pass -OriginalDllPath to enable OREGON32.DLL rows."
        }
        $rowOriginalImage = $originalImages[$rowProgram]
        $originalPathForResult = $rowOriginalImage.Path
        $originalFileSha256 = $originalImageHashes[$rowProgram]

        if (-not $candidateImages.ContainsKey($rowCandidateDll)) {
            throw "Manifest row references candidate_dll '$rowCandidateDll' but no matching candidate PE was provided. Pass the corresponding candidate PE and map paths."
        }
        $rowCandidateImage = $candidateImages[$rowCandidateDll]
        $rowCandidateSymbols = $candidateSymbolTables[$rowCandidateDll]
        $candidatePathForResult = $rowCandidateImage.Path
        $candidateFileSha256 = $candidateImageHashes[$rowCandidateDll]
        $candidateMapPathForResult = $candidateMapPaths[$rowCandidateDll]
        $candidateMapSha256 = $candidateMapHashes[$rowCandidateDll]

        $originalRva = Get-OriginalRva $row $rowOriginalImage
        $originalRvaForResult = Format-OtHex $originalRva
        $size = Parse-Number (Get-CsvField $row "size") "size"
        if ($size -eq 0) {
            throw "Function size cannot be zero."
        }
        $sizeForResult = $size

        $candidateLocatorInfo = Resolve-CandidateLocator $row $originalRva $rowCandidateImage $rowCandidateSymbols
        $candidateRva = [uint64]$candidateLocatorInfo.Rva
        $candidateRvaForResult = Format-OtHex $candidateRva
        $candidateLocatorKind = [string]$candidateLocatorInfo.Kind
        $candidateLocator = [string]$candidateLocatorInfo.Locator
        $candidateSymbolForResult = [string]$candidateLocatorInfo.Symbol
        $candidateObjectForResult = [string]$candidateLocatorInfo.Object

        $originalBytes = Read-PeRange $rowOriginalImage $originalRva $size
        $candidateBytes = Read-PeRange $rowCandidateImage $candidateRva $size
        $mask = Read-Mask $maskText ([int]$size)
        $maskBytes = Count-MaskBytes $mask
        $comparedBytes = [uint64]$size - [uint64]$maskBytes

        $rawFirstDifference = Find-FirstRawDifference $originalBytes $candidateBytes
        $rawMatch = ($null -eq $rawFirstDifference)
        $rawFirstDifferenceForResult = if ($null -eq $rawFirstDifference) { "" } else { Format-OtHex ([uint64]$rawFirstDifference) }
        $originalRawSha256 = Get-Sha256Hex $originalBytes
        $candidateRawSha256 = Get-Sha256Hex $candidateBytes

        if ([uint64]$comparedBytes -eq 0) {
            throw "Mask covers the entire function; at least one byte must remain evidence-bearing."
        }

        $originalComparable = Copy-WithMask $originalBytes $mask
        $candidateComparable = Copy-WithMask $candidateBytes $mask
        $firstDifference = Find-FirstDifference $originalBytes $candidateBytes $mask
        $firstDifferenceForResult = if ($null -eq $firstDifference) { "" } else { Format-OtHex ([uint64]$firstDifference) }
        $originalSha256 = Get-Sha256Hex $originalComparable
        $candidateSha256 = Get-Sha256Hex $candidateComparable
        $actualStatus = if ($null -eq $firstDifference) { "match" } else { "mismatch" }

        if ($actualStatus -eq "match") {
            if ($expectedStatus -eq "wip") {
                $verificationStatus = "promotion_ready"
                $promotionReady = $true
            }
            else {
                $verificationStatus = "pass"
            }
        }
        elseif ($expectedStatus -eq "wip") {
            $verificationStatus = "allowed_wip"
        }
        else {
            $verificationStatus = "regression"
        }
    }
    catch {
        $actualStatus = "error"
        $verificationStatus = "error"
        $promotionReady = $false
        $errorMessage = $_.Exception.Message
    }

    $results += [pscustomobject][ordered]@{
        result_schema_version = 2
        manifest_path = $resolvedManifestPath
        manifest_sha256 = $manifestSha256
        row_index = $rowIndex
        status = $actualStatus
        actual_status = $actualStatus
        expected_status = $expectedStatus
        verification_status = $verificationStatus
        promotion_ready = $promotionReady
        implementation_kind = $implementationKind
        name = $name
        program = $rowProgram
        original_path = $originalPathForResult
        original_file_sha256 = $originalFileSha256
        original_rva = $originalRvaForResult
        candidate_dll = $rowCandidateDll
        candidate_path = $candidatePathForResult
        candidate_file_sha256 = $candidateFileSha256
        candidate_map_path = $candidateMapPathForResult
        candidate_map_sha256 = $candidateMapSha256
        candidate_locator_kind = $candidateLocatorKind
        candidate_locator = $candidateLocator
        candidate_symbol = $candidateSymbolForResult
        candidate_object_qualifier = $candidateObjectQualifier
        candidate_object = $candidateObjectForResult
        candidate_rva = $candidateRvaForResult
        size = $sizeForResult
        mask = $maskText
        mask_bytes = $maskBytes
        compared_bytes = $comparedBytes
        raw_match = $rawMatch
        raw_first_diff = $rawFirstDifferenceForResult
        first_diff = $firstDifferenceForResult
        original_raw_sha256 = $originalRawSha256
        candidate_raw_sha256 = $candidateRawSha256
        original_sha256 = $originalSha256
        candidate_sha256 = $candidateSha256
        error_message = $errorMessage
        notes = Get-CsvField $row "notes"
    }
}

if (-not [string]::IsNullOrWhiteSpace($ResultsCsvPath)) {
    $resolvedResultsCsvPath = [System.IO.Path]::GetFullPath($ResultsCsvPath)
    $resultsDirectory = Split-Path -Parent $resolvedResultsCsvPath
    if (-not [System.IO.Directory]::Exists($resultsDirectory)) {
        [void][System.IO.Directory]::CreateDirectory($resultsDirectory)
    }
    $results | Export-Csv -LiteralPath $resolvedResultsCsvPath -NoTypeInformation -Encoding UTF8
    Write-Host ("Wrote function verification results: {0}" -f $resolvedResultsCsvPath)
}

if (-not $SummaryOnly) {
    $results |
        Select-Object status, expected_status, verification_status, name, original_rva, candidate_rva, size, first_diff |
        Format-Table -AutoSize
}

$mismatches = @($results | Where-Object { $_.actual_status -eq "mismatch" })
$errors = @($results | Where-Object { $_.actual_status -eq "error" })
$regressions = @($results | Where-Object { $_.verification_status -eq "regression" })
$allowedWip = @($results | Where-Object { $_.verification_status -eq "allowed_wip" })
$promotionReadyResults = @($results | Where-Object { $_.verification_status -eq "promotion_ready" })

Write-Host ""
if ($mismatches.Count -eq 0 -and $errors.Count -eq 0) {
    Write-Host ("All function ranges matched: {0}/{0}" -f $results.Count)
}
else {
    Write-Host ("Function byte mismatches: {0}/{1}" -f $mismatches.Count, $results.Count)
    Write-Host ("Verifier errors: {0}/{1}" -f $errors.Count, $results.Count)
}

if ($regressions.Count -ne 0) {
    Write-Host ("Unexpected match regressions: {0}" -f $regressions.Count)
    foreach ($regression in $regressions) {
        Write-Host ("  {0} ({1}): first difference {2}" -f
            $regression.name, $regression.original_rva, $regression.first_diff)
    }
}

if ($errors.Count -ne 0) {
    Write-Host ("Verification errors: {0}" -f $errors.Count)
    foreach ($errorResult in $errors) {
        Write-Host ("  {0}: {1}" -f $errorResult.name, $errorResult.error_message)
    }
}

if ($promotionReadyResults.Count -ne 0) {
    Write-Host ("Promotion-ready expected-WIP matches: {0}" -f $promotionReadyResults.Count)
    foreach ($promotionReadyResult in $promotionReadyResults) {
        Write-Host ("  {0} ({1})" -f $promotionReadyResult.name, $promotionReadyResult.original_rva)
    }
}

if ($SummaryOnly) {
    $results |
        Group-Object verification_status |
        Sort-Object Name |
        ForEach-Object { Write-Host ("  {0}: {1}" -f $_.Name, $_.Count) }
}

# Expected-WIP mismatches are deliberate and do not require
# -AllowMismatches. The compatibility switch still permits byte mismatches in
# legacy/expected-match rows for exploratory builds, but verifier errors are
# always fatal because they mean no trustworthy comparison was performed.
if ($errors.Count -ne 0) {
    exit 1
}
if ($regressions.Count -ne 0 -and -not $AllowMismatches) {
    exit 1
}
