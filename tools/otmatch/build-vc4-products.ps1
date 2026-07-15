[CmdletBinding()]
param(
    [ValidateSet("Oregon32Dll", "Oregon32Exe")]
    [string]$Target = "Oregon32Dll",

    [string]$OutputDirectory = "artifacts\otmatch\vc4-products",

    [string]$VcToolsRoot = "C:\MSDEV",
    [string]$ClPath = "",
    [string]$LinkPath = "",
    [string[]]$IncludePath = @(),
    [string[]]$LibPath = @(),

    # ResourceRoot contains the ignored oregon32_dll/ and oregon32_exe/ trees.
    # ResourcePath overrides ResourceRoot when the selected .res lives elsewhere.
    [string]$ResourceRoot = "resources\otwin32",
    [string]$ResourcePath = "",

    # Oregon32Exe currently reuses the VC4 objects produced by
    # build-match-candidates.ps1. This is a linkability bridge, not the final
    # product source graph.
    [string]$CandidateObjectDirectory = "artifacts\otmatch\vc40",

    # The strict EXE link is the default. This opt-in asks LINK to emit a
    # non-runnable diagnostic PE even when pure-C++ dependencies are missing.
    [switch]$AllowUnresolvedDiagnostic
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path

function Get-AbsolutePath {
    param([string]$Path)

    if ([System.IO.Path]::IsPathRooted($Path)) {
        return [System.IO.Path]::GetFullPath($Path)
    }

    return [System.IO.Path]::GetFullPath((Join-Path $repoRoot $Path))
}

function Resolve-FirstExistingFile {
    param(
        [string[]]$Candidates,
        [string]$Description
    )

    foreach ($candidate in $Candidates) {
        if ([string]::IsNullOrWhiteSpace($candidate)) {
            continue
        }

        $absolute = Get-AbsolutePath $candidate
        if (Test-Path -LiteralPath $absolute -PathType Leaf) {
            return (Resolve-Path -LiteralPath $absolute).Path
        }
    }

    throw "$Description was not found. Tried: $($Candidates -join '; ')"
}

function Get-ExistingDirectories {
    param([string[]]$Candidates)

    $result = @()
    foreach ($candidate in $Candidates) {
        if ([string]::IsNullOrWhiteSpace($candidate)) {
            continue
        }

        $absolute = Get-AbsolutePath $candidate
        if (Test-Path -LiteralPath $absolute -PathType Container) {
            $result += (Resolve-Path -LiteralPath $absolute).Path
        }
    }

    return $result
}

function Prepend-EnvironmentList {
    param(
        [string]$Name,
        [string[]]$Paths
    )

    $resolved = @(Get-ExistingDirectories $Paths)
    if ($resolved.Count -eq 0) {
        return
    }

    $current = [Environment]::GetEnvironmentVariable($Name, "Process")
    $combined = if ([string]::IsNullOrWhiteSpace($current)) {
        $resolved
    } else {
        $resolved + @($current)
    }
    [Environment]::SetEnvironmentVariable($Name, ($combined -join ";"), "Process")
}

function Test-PathWithinRepo {
    param([string]$AbsolutePath)

    $repoPrefix = $repoRoot.TrimEnd('\', '/') + [System.IO.Path]::DirectorySeparatorChar
    return $AbsolutePath.StartsWith($repoPrefix, [System.StringComparison]::OrdinalIgnoreCase)
}

function Assert-RepoPathIgnored {
    param(
        [string]$AbsolutePath,
        [string]$Description
    )

    if (-not (Test-PathWithinRepo $AbsolutePath)) {
        return
    }

    $relative = $AbsolutePath.Substring($repoRoot.Length).TrimStart('\', '/')
    & git -C $repoRoot check-ignore --quiet -- $relative
    if ($LASTEXITCODE -ne 0) {
        throw "$Description is inside the repository but is not ignored: '$relative'. Use an ignored path or a path outside the repository."
    }
}

function Assert-Vc4Tool {
    param(
        [string]$Path,
        [string]$Description,
        [string]$ExpectedFileVersionPrefix
    )

    $version = (Get-Item -LiteralPath $Path).VersionInfo
    if (-not $version.ProductVersion.StartsWith("4.0") -or
        -not $version.FileVersion.StartsWith($ExpectedFileVersionPrefix)) {
        throw "$Description is not the expected Visual C++ 4.0 tool: '$Path' (file $($version.FileVersion), product $($version.ProductVersion))."
    }

    return $version
}

function Resolve-Vc4Library {
    param(
        [string]$Name,
        [string[]]$Directories
    )

    $candidates = @($Directories | ForEach-Object { Join-Path $_ $Name })
    return Resolve-FirstExistingFile $candidates "Visual C++ 4.0 $Name"
}

function Test-SourceContainsInlineAssembly {
    param([string]$Path)

    $sourceText = [System.IO.File]::ReadAllText($Path)
    return [System.Text.RegularExpressions.Regex]::IsMatch(
        $sourceText,
        '(?i)(?<![A-Za-z0-9_])(?:__asm|_asm|_emit)(?![A-Za-z0-9_])'
    )
}

function Get-ExeCandidateObjectRecords {
    param([string]$ObjectDirectory)

    # Use current source files as the authority so stale objects left behind by
    # renamed/deleted probes are never pulled into the product-WIP image. The
    # ordering mirrors build-match-candidates.ps1 closely enough to retain its
    # current exact/recovery/product candidate layout.
    $sourceRoot = Join-Path $repoRoot "src\otwin"
    $sourceFiles = @(Get-ChildItem -LiteralPath $sourceRoot -Filter *.cpp -File -Recurse)
    $records = @()
    $excludedExact = @()
    $excludedInlineAssembly = @()
    foreach ($sourceFile in $sourceFiles) {
        $trackedPath = $sourceFile.FullName.Substring($repoRoot.Length).TrimStart('\', '/') -replace '\\', '/'
        if ($trackedPath -notlike '*.cpp' -or
            $trackedPath -like '*_notes.cpp' -or
            $trackedPath -like 'src/otwin/dll/*') {
            continue
        }

        # _exact is legacy byte scaffolding and is not eligible for a pure-C++
        # product graph, even when an individual translation unit happens not
        # to contain an inline-assembly token.
        if ($trackedPath -like 'src/otwin/_exact/*') {
            $excludedExact += $trackedPath
            continue
        }

        $sourcePath = $sourceFile.FullName
        if (Test-SourceContainsInlineAssembly $sourcePath) {
            $excludedInlineAssembly += $trackedPath
            continue
        }

        $sortKey = $trackedPath
        if ($trackedPath -match '^src/otwin/_recovery/root/(.+)$') {
            $sortKey = "src/otwin/$($Matches[1])"
        } elseif ($trackedPath -match '^src/otwin/_recovery/([^/]+)/(.+)$') {
            $sortKey = "src/otwin/$($Matches[1])/$($Matches[2])"
        }

        $objectName = (($trackedPath -replace '/', '_') -replace '\.cpp$', '.obj')
        $objectPath = Join-Path $ObjectDirectory $objectName
        if (-not (Test-Path -LiteralPath $objectPath -PathType Leaf)) {
            throw "VC4 candidate object is missing for '$trackedPath': '$objectPath'. Run build-match-candidates.ps1 first."
        }

        $sourceInfo = Get-Item -LiteralPath $sourcePath
        $objectInfo = Get-Item -LiteralPath $objectPath
        if ($objectInfo.LastWriteTimeUtc -lt $sourceInfo.LastWriteTimeUtc) {
            throw "VC4 candidate object is older than '$trackedPath': '$objectPath'. Run build-match-candidates.ps1 first."
        }

        $kind = if ($trackedPath -like 'src/otwin/_recovery/*') {
            "recovery"
        } else {
            "product"
        }

        $records += [pscustomobject]@{
            Source = $trackedPath
            ObjectName = $objectName
            SortKey = $sortKey
            Kind = $kind
        }
    }

    return [pscustomobject]@{
        Records = @($records | Sort-Object SortKey, Source)
        ExcludedExact = @($excludedExact | Sort-Object)
        ExcludedInlineAssembly = @($excludedInlineAssembly | Sort-Object)
    }
}

function ConvertTo-LinkResponseArgument {
    param([string]$Argument)

    if ($Argument -match '[\s"]') {
        return '"' + ($Argument -replace '"', '\"') + '"'
    }

    return $Argument
}

$rootCandidates = @()
if (-not [string]::IsNullOrWhiteSpace($VcToolsRoot)) {
    $vcRoot = Get-AbsolutePath $VcToolsRoot
    $rootCandidates += $vcRoot
    $rootCandidates += (Join-Path $vcRoot "MSDEV")
    $rootCandidates += (Join-Path $vcRoot "VC")
}

$clCandidates = @()
if (-not [string]::IsNullOrWhiteSpace($ClPath)) {
    $clCandidates += $ClPath
}
foreach ($rootCandidate in $rootCandidates) {
    $clCandidates += (Join-Path $rootCandidate "bin\cl.exe")
    $clCandidates += (Join-Path $rootCandidate "cl.exe")
}

$linkCandidates = @()
if (-not [string]::IsNullOrWhiteSpace($LinkPath)) {
    $linkCandidates += $LinkPath
}
foreach ($rootCandidate in $rootCandidates) {
    $linkCandidates += (Join-Path $rootCandidate "bin\link.exe")
    $linkCandidates += (Join-Path $rootCandidate "link.exe")
}

$cl = Resolve-FirstExistingFile $clCandidates "Visual C++ 4.0 cl.exe"
$link = Resolve-FirstExistingFile $linkCandidates "Visual C++ 4.0 link.exe"
$clVersion = Assert-Vc4Tool $cl "Compiler" "10.0"
$linkVersion = Assert-Vc4Tool $link "Linker" "3.0"

$includeCandidates = @()
if ($IncludePath.Count -gt 0) {
    $includeCandidates += $IncludePath
} else {
    foreach ($rootCandidate in $rootCandidates) {
        $includeCandidates += (Join-Path $rootCandidate "include")
        $includeCandidates += (Join-Path $rootCandidate "atl\include")
        $includeCandidates += (Join-Path $rootCandidate "mfc\include")
    }
}

$libCandidates = @()
if ($LibPath.Count -gt 0) {
    $libCandidates += $LibPath
} else {
    foreach ($rootCandidate in $rootCandidates) {
        $libCandidates += (Join-Path $rootCandidate "lib")
        $libCandidates += (Join-Path $rootCandidate "mfc\lib")
    }
}
$resolvedLibDirectories = @(Get-ExistingDirectories $libCandidates)
if ($resolvedLibDirectories.Count -eq 0) {
    throw "No Visual C++ 4.0 library directory was found. Override -LibPath or -VcToolsRoot."
}

Prepend-EnvironmentList "PATH" @((Split-Path -Parent $cl), (Split-Path -Parent $link))
Prepend-EnvironmentList "INCLUDE" $includeCandidates
Prepend-EnvironmentList "LIB" $resolvedLibDirectories

switch ($Target) {
    "Oregon32Dll" {
        $resourceCandidate = if (-not [string]::IsNullOrWhiteSpace($ResourcePath)) {
            Get-AbsolutePath $ResourcePath
        } else {
            Join-Path (Get-AbsolutePath $ResourceRoot) "oregon32_dll\oregon32_dll.res"
        }
        $outputStem = "OREGON32-DLL-product-wip"
        $outputExtension = ".dll"
        $allowedResourceNames = @("oregon32_dll.res")
        $requiredLibraries = @("LIBCMT.LIB", "KERNEL32.LIB")
    }
    "Oregon32Exe" {
        if (-not [string]::IsNullOrWhiteSpace($ResourcePath)) {
            $resourceCandidate = Get-AbsolutePath $ResourcePath
        } else {
            $resourceDirectory = Join-Path (Get-AbsolutePath $ResourceRoot) "oregon32_exe"
            $preferredResource = Join-Path $resourceDirectory "oregon32_exe.res"
            $legacyResource = Join-Path $resourceDirectory "oregon32.res"
            $resourceCandidate = if (Test-Path -LiteralPath $preferredResource -PathType Leaf) {
                $preferredResource
            } else {
                $legacyResource
            }
        }
        $outputStem = if ($AllowUnresolvedDiagnostic) {
            "Oregon32-EXE-unresolved-diagnostic"
        } else {
            "Oregon32-EXE-product-wip"
        }
        $outputExtension = ".exe"
        # otresdump historically emitted oregon32.res. Prefer the unambiguous
        # product name while accepting that existing ignored output.
        $allowedResourceNames = @("oregon32_exe.res", "oregon32.res")
        $requiredLibraries = @(
            "LIBC.LIB",
            "KERNEL32.LIB",
            "USER32.LIB",
            "GDI32.LIB",
            "COMDLG32.LIB",
            "WINMM.LIB"
        )
    }
    default {
        throw "Unsupported product target '$Target'."
    }
}

if ($AllowUnresolvedDiagnostic -and $Target -ne "Oregon32Exe") {
    throw "-AllowUnresolvedDiagnostic is valid only with -Target Oregon32Exe."
}

if (-not (Test-Path -LiteralPath $resourceCandidate -PathType Leaf)) {
    throw "The $Target product target requires its existing .res input at '$resourceCandidate'. Generate it in an ignored/external resource tree before building."
}
$resource = (Resolve-Path -LiteralPath $resourceCandidate).Path
$resourceName = [System.IO.Path]::GetFileName($resource)
$resourceNameAllowed = $false
foreach ($allowedResourceName in $allowedResourceNames) {
    if ($resourceName.Equals($allowedResourceName, [System.StringComparison]::OrdinalIgnoreCase)) {
        $resourceNameAllowed = $true
        break
    }
}
if (-not $resourceNameAllowed) {
    throw "Unexpected resource name for ${Target}: '$resourceName'. Expected one of: $($allowedResourceNames -join ', ')."
}
Assert-RepoPathIgnored $resource "Resource input"
if ($Target -eq "Oregon32Exe" -and
    $resourceName.Equals("oregon32.res", [System.StringComparison]::OrdinalIgnoreCase)) {
    Write-Warning "Using legacy otresdump name 'oregon32.res'; prefer 'oregon32_exe.res' for an unambiguous external product input."
}

$resolvedLibraries = @()
foreach ($requiredLibrary in $requiredLibraries) {
    $resolvedLibraries += Resolve-Vc4Library $requiredLibrary $resolvedLibDirectories
}

$outputPath = Get-AbsolutePath $OutputDirectory
Assert-RepoPathIgnored $outputPath "Output directory"
New-Item -ItemType Directory -Force -Path $outputPath | Out-Null

$imageName = "$outputStem$outputExtension"
$mapName = "$outputStem.map"
$imagePath = Join-Path $outputPath $imageName
$mapPath = Join-Path $outputPath $mapName

Write-Host "VC4 product-WIP build:"
Write-Host "  Target:   $Target"
Write-Host "  CL:       $cl (file $($clVersion.FileVersion), product $($clVersion.ProductVersion))"
Write-Host "  LINK:     $link (file $($linkVersion.FileVersion), product $($linkVersion.ProductVersion))"
Write-Host "  Resource: $resource"
foreach ($resolvedLibrary in $resolvedLibraries) {
    Write-Host "  Library:  $resolvedLibrary"
}

$linkWorkingDirectory = $outputPath
if ($Target -eq "Oregon32Dll") {
    Write-Host ""
    Write-Host "This first product target intentionally links the VC4 CRT startup and ignored"
    Write-Host "resource image directly. Recovered matcher aliases under src/otwin/dll are not"
    Write-Host "linked as product code; their CRT identities still need product-side cleanup."

    $linkArgs = @(
        "/NOLOGO",
        "/DLL",
        "/INCREMENTAL:NO",
        "/MACHINE:IX86",
        "/ENTRY:_DllMainCRTStartup@12",
        "/MAP:$mapName",
        "/OUT:$imageName",
        $resource
    )
    $linkArgs += $resolvedLibraries
} else {
    $candidateObjectPath = Get-AbsolutePath $CandidateObjectDirectory
    if (-not (Test-Path -LiteralPath $candidateObjectPath -PathType Container)) {
        throw "Candidate object directory was not found: '$candidateObjectPath'. Run build-match-candidates.ps1 first."
    }
    Assert-RepoPathIgnored $candidateObjectPath "Candidate object directory"

    $objectSelection = Get-ExeCandidateObjectRecords $candidateObjectPath
    $objectRecords = @($objectSelection.Records)
    if ($objectRecords.Count -eq 0) {
        throw "No tracked EXE candidate objects were found in '$candidateObjectPath'."
    }

    $anchorObjectName = "tools_otmatch_match_dll_anchors.obj"
    $anchorObjectPath = Join-Path $candidateObjectPath $anchorObjectName
    if (-not (Test-Path -LiteralPath $anchorObjectPath -PathType Leaf)) {
        throw "The synthetic WinMain/CRT anchor object is missing: '$anchorObjectPath'. Run build-match-candidates.ps1 first."
    }
    $anchorSourcePath = Join-Path $PSScriptRoot "match_dll_anchors.cpp"
    if ((Get-Item -LiteralPath $anchorObjectPath).LastWriteTimeUtc -lt
        (Get-Item -LiteralPath $anchorSourcePath).LastWriteTimeUtc) {
        throw "The synthetic WinMain/CRT anchor object is stale: '$anchorObjectPath'. Run build-match-candidates.ps1 first."
    }
    if (Test-SourceContainsInlineAssembly $anchorSourcePath) {
        throw "The synthetic WinMain/CRT anchor source contains an inline-assembly token: '$anchorSourcePath'."
    }

    $productObjectCount = @($objectRecords | Where-Object { $_.Kind -eq "product" }).Count
    $recoveryObjectCount = @($objectRecords | Where-Object { $_.Kind -eq "recovery" }).Count
    Write-Host "  Objects:  $($objectRecords.Count + 1) total ($productObjectCount product, $recoveryObjectCount recovery, 1 anchor)"
    Write-Host "  No-ASM:   excluded $($objectSelection.ExcludedExact.Count) _exact and $($objectSelection.ExcludedInlineAssembly.Count) token-bearing sources"
    Write-Host ""
    Write-Host "RUNTIME LIMITATION: this EXE is a VC4 linkability artifact, not a runnable"
    Write-Host "Oregon Trail reconstruction. Its synthetic WinMain immediately returns 0."
    Write-Host "The retained object graph includes recovery probes; /OPT:NOREF keeps those"
    Write-Host "candidates visible for inspection. Every _exact translation unit and every"
    Write-Host "source containing __asm/_asm/_emit tokens is excluded from this graph."
    Write-Host "This selection is no-ASM, but it does not establish a runnable, complete,"
    Write-Host "or byte-exact executable while pure-C++ dependencies remain unresolved."

    if ($AllowUnresolvedDiagnostic) {
        Write-Warning "UNRESOLVED DIAGNOSTIC MODE: LINK /FORCE:UNRESOLVED will emit an image despite missing symbols."
        Write-Warning "The resulting PE can contain invalid calls or data references. Do not run or distribute it as a game executable."
    }

    $linkArgs = @(
        "/NOLOGO",
        "/INCREMENTAL:NO",
        "/MACHINE:IX86",
        "/SUBSYSTEM:WINDOWS,4.0",
        "/ENTRY:WinMainCRTStartup",
        "/STACK:0x3000,0x1000",
        "/HEAP:0x1000,0x1000",
        "/OPT:NOREF",
        "/MERGE:.wip=.text",
        "/MERGE:.otsem=.text",
        "/MAP:$mapPath",
        "/OUT:$imagePath"
    )
    if ($AllowUnresolvedDiagnostic) {
        $linkArgs += "/FORCE:UNRESOLVED"
    }
    $linkArgs += @($objectRecords | ForEach-Object { $_.ObjectName })
    $linkArgs += $anchorObjectName
    $linkArgs += $resource
    $linkArgs += $resolvedLibraries
    $linkWorkingDirectory = $candidateObjectPath
}

# Keep the complete, inspectable link command in an ignored ASCII response
# file. It contains paths only; the .res asset bytes remain external.
$responsePath = Join-Path $outputPath "$outputStem.link.rsp"
$responseLines = @($linkArgs | ForEach-Object { ConvertTo-LinkResponseArgument $_ })
[System.IO.File]::WriteAllLines($responsePath, $responseLines, [System.Text.Encoding]::ASCII)

# Never let a stale or partially written image survive a failed link under the
# selected stem. The response file remains as the audit record of the attempt.
$generatedLinkPaths = @(
    $imagePath,
    $mapPath,
    (Join-Path $outputPath "$outputStem.lib"),
    (Join-Path $outputPath "$outputStem.exp")
)
foreach ($generatedLinkPath in $generatedLinkPaths) {
    if (Test-Path -LiteralPath $generatedLinkPath) {
        Remove-Item -LiteralPath $generatedLinkPath -Force
    }
}

Push-Location $linkWorkingDirectory
try {
    if ($Target -eq "Oregon32Exe") {
        # LINK 3.00.5270 reproducibly reports "Internal error during Pass1"
        # when this large object graph is supplied through an @response file.
        # Passing the identical ordered arguments directly avoids that VC4
        # parser/linker defect. Retain the response file above for auditing.
        & $link @linkArgs
    } else {
        & $link "@$responsePath"
    }
    $linkExitCode = $LASTEXITCODE
    if ($linkExitCode -ne 0) {
        foreach ($generatedLinkPath in $generatedLinkPaths) {
            if (Test-Path -LiteralPath $generatedLinkPath) {
                Remove-Item -LiteralPath $generatedLinkPath -Force
            }
        }
        throw "Visual C++ 4.0 link.exe failed with exit code $linkExitCode."
    }
} finally {
    Pop-Location
}

if (-not (Test-Path -LiteralPath $imagePath -PathType Leaf) -or
    -not (Test-Path -LiteralPath $mapPath -PathType Leaf)) {
    throw "The product link completed without producing both '$imagePath' and '$mapPath'."
}

$imageInfo = Get-Item -LiteralPath $imagePath
$imageHash = (Get-FileHash -LiteralPath $imagePath -Algorithm SHA256).Hash
Write-Host ""
$outputLabel = if ($AllowUnresolvedDiagnostic) { "UNRESOLVED DIAGNOSTIC" } else { "Product-WIP" }
Write-Host "${outputLabel} output:"
Write-Host "  Image:  $imagePath"
Write-Host "  MAP:    $mapPath"
Write-Host "  Link:   $responsePath"
Write-Host "  Bytes:  $($imageInfo.Length)"
Write-Host "  SHA256: $imageHash"
