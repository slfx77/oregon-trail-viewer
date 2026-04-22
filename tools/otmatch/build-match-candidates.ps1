param(
    [string]$OutputDirectory = "artifacts\otmatch",

    [ValidateSet("ModernVs", "LegacyMsvc")]
    [string]$Toolchain = "ModernVs",

    [string]$DevShell = "C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1",

    [string]$VcToolsRoot = "",
    [string]$ClPath = "",
    [string]$LinkPath = "",
    [string[]]$IncludePath = @(),
    [string[]]$LibPath = @(),

    [string]$DefaultOptimization = "",
    [string]$SemanticOptimization = "",
    [string[]]$ExtraCompileFlags = @(),
    [string[]]$ExtraLinkFlags = @()
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$outputPath = Join-Path $repoRoot $OutputDirectory
$sourceRoot = Join-Path $repoRoot "src\otwin\reconstructed\matched"
$dllPath = Join-Path $outputPath "otwin-match-candidates.dll"
$mapPath = Join-Path $outputPath "otwin-match-candidates.map"

function Resolve-FirstExistingFile {
    param(
        [string[]]$Candidates,
        [string]$Description
    )

    foreach ($candidate in $Candidates) {
        if ([string]::IsNullOrWhiteSpace($candidate)) {
            continue
        }

        if (Test-Path -LiteralPath $candidate -PathType Leaf) {
            return (Resolve-Path -LiteralPath $candidate).Path
        }
    }

    throw "$Description was not found. Tried: $($Candidates -join '; ')"
}

function Get-ExistingDirectories {
    param([string[]]$Candidates)

    $paths = @()
    foreach ($candidate in $Candidates) {
        if ([string]::IsNullOrWhiteSpace($candidate)) {
            continue
        }

        if (Test-Path -LiteralPath $candidate -PathType Container) {
            $paths += (Resolve-Path -LiteralPath $candidate).Path
        }
    }

    return $paths
}

function Prepend-EnvironmentList {
    param(
        [string]$Name,
        [string[]]$Paths
    )

    $resolved = Get-ExistingDirectories $Paths
    if ($resolved.Count -eq 0) {
        return
    }

    $current = [Environment]::GetEnvironmentVariable($Name, "Process")
    if ([string]::IsNullOrWhiteSpace($current)) {
        [Environment]::SetEnvironmentVariable($Name, ($resolved -join ";"), "Process")
    } else {
        [Environment]::SetEnvironmentVariable($Name, (($resolved + @($current)) -join ";"), "Process")
    }
}

function Resolve-CommandPath {
    param([string]$CommandName)

    $command = Get-Command -Name $CommandName -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($null -eq $command) {
        return ""
    }

    return $command.Source
}

function Initialize-ModernVsToolchain {
    if (-not (Test-Path -LiteralPath $DevShell -PathType Leaf)) {
        throw "Visual Studio developer shell was not found at '$DevShell'. Override -DevShell or use -Toolchain LegacyMsvc."
    }

    $devShellOutput = & $DevShell -Arch x86 -HostArch amd64 -SkipAutomaticLocation 2>&1
    if ($LASTEXITCODE -ne 0) {
        $devShellOutput | ForEach-Object { Write-Host $_ }
        exit $LASTEXITCODE
    }

    $defaultOpt = if ([string]::IsNullOrWhiteSpace($DefaultOptimization)) { "/Od" } else { $DefaultOptimization }
    $semanticOpt = if ([string]::IsNullOrWhiteSpace($SemanticOptimization)) { "/O1" } else { $SemanticOptimization }

    return [pscustomobject]@{
        Cl = "cl.exe"
        Link = "link.exe"
        CompileFlags = @("/nologo", "/c", "/TP", "/Gd", "/GR-", "/GS-", "/arch:IA32", "/Ob0", "/Zl")
        LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/OPT:NOREF", "/OPT:NOICF")
        DefaultOptimization = $defaultOpt
        SemanticOptimization = $semanticOpt
    }
}

function Initialize-LegacyMsvcToolchain {
    $rootCandidates = @()
    if (-not [string]::IsNullOrWhiteSpace($VcToolsRoot)) {
        $root = (Resolve-Path -LiteralPath $VcToolsRoot).Path
        $rootCandidates += $root
        $rootCandidates += (Join-Path $root "MSDEV")
        $rootCandidates += (Join-Path $root "VC")
        $rootCandidates += (Join-Path $root "VC98")
    }

    if (-not [string]::IsNullOrWhiteSpace($ClPath)) {
        $clDirectory = Split-Path -Parent (Resolve-Path -LiteralPath $ClPath).Path
        $rootCandidates += (Split-Path -Parent $clDirectory)
    }

    $clCandidates = @()
    if (-not [string]::IsNullOrWhiteSpace($ClPath)) {
        $clCandidates += $ClPath
    }
    foreach ($rootCandidate in $rootCandidates) {
        $clCandidates += (Join-Path $rootCandidate "bin\cl.exe")
        $clCandidates += (Join-Path $rootCandidate "cl.exe")
    }
    $pathCl = Resolve-CommandPath "cl.exe"
    if (-not [string]::IsNullOrWhiteSpace($pathCl)) {
        $clCandidates += $pathCl
    }

    $linkCandidates = @()
    if (-not [string]::IsNullOrWhiteSpace($LinkPath)) {
        $linkCandidates += $LinkPath
    }
    foreach ($rootCandidate in $rootCandidates) {
        $linkCandidates += (Join-Path $rootCandidate "bin\link.exe")
        $linkCandidates += (Join-Path $rootCandidate "link.exe")
    }
    $pathLink = Resolve-CommandPath "link.exe"
    if (-not [string]::IsNullOrWhiteSpace($pathLink)) {
        $linkCandidates += $pathLink
    }

    $cl = Resolve-FirstExistingFile $clCandidates "Legacy MSVC cl.exe"
    $link = Resolve-FirstExistingFile $linkCandidates "Legacy MSVC link.exe"

    Prepend-EnvironmentList "PATH" @((Split-Path -Parent $cl), (Split-Path -Parent $link))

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
    Prepend-EnvironmentList "INCLUDE" $includeCandidates

    $libCandidates = @()
    if ($LibPath.Count -gt 0) {
        $libCandidates += $LibPath
    } else {
        foreach ($rootCandidate in $rootCandidates) {
            $libCandidates += (Join-Path $rootCandidate "lib")
            $libCandidates += (Join-Path $rootCandidate "mfc\lib")
        }
    }
    Prepend-EnvironmentList "LIB" $libCandidates

    $defaultOpt = if ([string]::IsNullOrWhiteSpace($DefaultOptimization)) { "/Od" } else { $DefaultOptimization }
    $semanticOpt = if ([string]::IsNullOrWhiteSpace($SemanticOptimization)) { "/O1" } else { $SemanticOptimization }

    return [pscustomobject]@{
        Cl = $cl
        Link = $link
        CompileFlags = @("/nologo", "/c", "/Gd", "/Zl")
        LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/OPT:NOREF")
        DefaultOptimization = $defaultOpt
        SemanticOptimization = $semanticOpt
    }
}

$sourceFiles = @(Get-ChildItem $sourceRoot -Filter *.cpp -File | Sort-Object Name)
if ($sourceFiles.Count -eq 0) {
    throw "No match candidate source files were found at '$sourceRoot'."
}

New-Item -ItemType Directory -Force -Path $outputPath | Out-Null

if ($Toolchain -eq "ModernVs") {
    $toolchainConfig = Initialize-ModernVsToolchain
} else {
    $toolchainConfig = Initialize-LegacyMsvcToolchain
}

Write-Host "Using match-candidate toolchain:"
Write-Host "  Mode: $Toolchain"
Write-Host "  CL:   $($toolchainConfig.Cl)"
Write-Host "  LINK: $($toolchainConfig.Link)"

$objectPaths = @()
foreach ($sourceFile in $sourceFiles) {
    $objectPath = Join-Path $outputPath ($sourceFile.BaseName + ".obj")
    $objectPaths += $objectPath

    $optimizationFlag = $toolchainConfig.DefaultOptimization
    if ($sourceFile.Name -like "semantic_*.cpp") {
        $optimizationFlag = $toolchainConfig.SemanticOptimization
    }

    $compileArgs = @()
    $compileArgs += $toolchainConfig.CompileFlags
    $compileArgs += $optimizationFlag
    $compileArgs += $ExtraCompileFlags
    $compileArgs += "/Fo$objectPath"
    $compileArgs += $sourceFile.FullName

    & $toolchainConfig.Cl @compileArgs
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}

$linkArgs = @()
$linkArgs += $toolchainConfig.LinkFlags
$linkArgs += $ExtraLinkFlags
$linkArgs += "/MAP:$mapPath"
$linkArgs += "/OUT:$dllPath"
$linkArgs += $objectPaths

& $toolchainConfig.Link @linkArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Match candidate PE:"
Write-Host "  $dllPath"
Write-Host "Map file:"
Write-Host "  $mapPath"
