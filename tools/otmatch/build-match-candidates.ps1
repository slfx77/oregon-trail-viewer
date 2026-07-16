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
# Match-candidate sources live in three trees:
#   src/otwin/<subsystem>/          readable product-shaped recovered code
#   src/otwin/_recovery/<subsystem>/ recovery-only WIP/probe/hybrid candidates
#   src/otwin/_exact/<subsystem>/    byte-matched exact scaffolds/promotions
#
# The recovery tree remains buildable for byte comparison, but its rows are not
# product-semantic until they are promoted back into a subsystem folder. The
# VC4 CRT/import link anchors live next to this script as match_dll_anchors.cpp.
$sourceRoot = Join-Path $repoRoot "src\otwin"
$anchorFile = Join-Path $PSScriptRoot "match_dll_anchors.cpp"
$lcmtAnchorFile = Join-Path $PSScriptRoot "match_dll_anchors_lcmt.cpp"
$dllcrtAnchorFile = Join-Path $PSScriptRoot "match_dll_anchors_dllcrt.cpp"
$dllPath = Join-Path $outputPath "otwin-match-candidates.dll"
$mapPath = Join-Path $outputPath "otwin-match-candidates.map"
$lcmtDllPath = Join-Path $outputPath "otwin-match-candidates-lcmt.dll"
$lcmtMapPath = Join-Path $outputPath "otwin-match-candidates-lcmt.map"
$dllcrtDllPath = Join-Path $outputPath "otwin-match-candidates-dllcrt.dll"
$dllcrtMapPath = Join-Path $outputPath "otwin-match-candidates-dllcrt.map"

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
    if (@($resolved).Count -eq 0) {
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

function Invoke-LinkInWorkingDirectory {
    param(
        [string]$LinkPath,
        [string[]]$Arguments,
        [string]$WorkingDirectory
    )

    Push-Location $WorkingDirectory
    try {
        & $LinkPath @Arguments
    } finally {
        Pop-Location
    }
}

function Test-CoffObjectHasSections {
    param([string]$Path)

    $stream = [System.IO.File]::OpenRead($Path)
    try {
        if ($stream.Length -lt 4) {
            throw "COFF object is too small: '$Path'."
        }
        $reader = New-Object System.IO.BinaryReader($stream)
        [void]$reader.ReadUInt16() # Machine
        return ($reader.ReadUInt16() -ne 0)
    } finally {
        $stream.Dispose()
    }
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
        LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/OPT:NOREF", "/OPT:NOICF", "/DEBUG")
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
        LinkFlags = @("/nologo", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/OPT:NOREF", "/DEBUG")
        DefaultOptimization = $defaultOpt
        SemanticOptimization = $semanticOpt
    }
}

function Get-RepoRelativePath {
    param([System.IO.FileInfo]$SourceFile)

    return $SourceFile.FullName.Substring($repoRoot.Length).TrimStart('\','/') -replace '/', '\'
}

function Get-MatchCandidateSortKey {
    param([System.IO.FileInfo]$SourceFile)

    $relative = Get-RepoRelativePath $SourceFile

    # Preserve the previous logical link order after moving WIP/probe files
    # into src/otwin/_recovery/. That keeps rel32 call distances stable unless a
    # row is intentionally reshaped.
    if ($relative -match '^src\\otwin\\_recovery\\root\\(.+)$') {
        return "src\otwin\$($Matches[1])"
    }
    if ($relative -match '^src\\otwin\\_recovery\\([^\\]+)\\(.+)$') {
        return "src\otwin\$($Matches[1])\$($Matches[2])"
    }

    return $relative
}

function New-SourceRecord {
    param(
        [System.IO.FileInfo]$SourceFile,
        [string]$Kind
    )

    return [pscustomobject]@{
        File = $SourceFile
        Kind = $Kind
        SortKey = Get-MatchCandidateSortKey $SourceFile
    }
}

$sourceRecords = @()

$productFiles = Get-ChildItem -LiteralPath $sourceRoot -Filter *.cpp -File -Recurse |
    Where-Object {
        $_.Name -notlike '*_notes.cpp' -and
        $_.FullName -notlike "*\src\otwin\_exact\*" -and
        $_.FullName -notlike "*\src\otwin\_recovery\*"
    }
foreach ($sourceFile in $productFiles) {
    $sourceRecords += New-SourceRecord $sourceFile "product"
}

$recoveryRoot = Join-Path $sourceRoot "_recovery"
if (Test-Path -LiteralPath $recoveryRoot -PathType Container) {
    $recoveryFiles = Get-ChildItem -LiteralPath $recoveryRoot -Filter *.cpp -File -Recurse |
        Where-Object { $_.Name -notlike '*_notes.cpp' }
    foreach ($sourceFile in $recoveryFiles) {
        $sourceRecords += New-SourceRecord $sourceFile "recovery"
    }
}

$exactRoot = Join-Path $sourceRoot "_exact"
if (Test-Path -LiteralPath $exactRoot -PathType Container) {
    $exactFiles = Get-ChildItem -LiteralPath $exactRoot -Filter *.cpp -File -Recurse |
        Where-Object { $_.Name -notlike '*_notes.cpp' }
    foreach ($sourceFile in $exactFiles) {
        $sourceRecords += New-SourceRecord $sourceFile "exact"
    }
}

$sourceRecords += [pscustomobject]@{
    File = Get-Item -LiteralPath $anchorFile
    Kind = "anchor"
    SortKey = Get-RepoRelativePath (Get-Item -LiteralPath $anchorFile)
}

$sourceRecords = $sourceRecords | Sort-Object SortKey, { $_.File.FullName }

if ($sourceRecords.Count -eq 0) {
    throw "No match candidate source files were found under src/otwin/."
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
foreach ($sourceRecord in $sourceRecords) {
    $sourceFile = $sourceRecord.File
    # Multiple files share a BaseName across subsystem folders (e.g.
    # _exact/app/exact_promotions.cpp and _exact/graphics/exact_promotions.cpp),
    # so derive the .obj name from the path relative to the repo root with
    # separators flattened to underscores.
    $relative = $sourceFile.FullName.Substring($repoRoot.Length).TrimStart('\','/')
    $objectName = ($relative -replace '[\\/]','_') -replace '\.cpp$','.obj'
    $objectPath = Join-Path $outputPath $objectName
    $objectPaths += $objectPath

    # Opt selection: scaffolds with __declspec(naked) + _emit byte sequences
    # (the auto-generated coverage/small-stub files under _exact/generated/)
    # build at $DefaultOptimization (typically /Od). Everything else --
    # including readable promoted C++ that lives under _exact/<sub>/ -- compiles
    # at $SemanticOptimization (typically /O1) so VC4's short-jump peephole
    # encoding matches the original release codegen.
    if ($sourceFile.FullName -like "*\src\otwin\_exact\generated\*") {
        $optimizationFlag = $toolchainConfig.DefaultOptimization
    } else {
        $optimizationFlag = $toolchainConfig.SemanticOptimization
    }

    $compileArgs = @()
    $compileArgs += $toolchainConfig.CompileFlags
    $compileArgs += $optimizationFlag
    if ($sourceFile.Name -eq "positioned_bitmap_eh_recovery.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.FullName -like "*\src\otwin\app\application_runtime_lifecycle.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "mfc_seh_unwind_recovery.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.FullName -like "*\src\otwin\trail\destroy_trail_travel_viewport.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.FullName -like "*\src\otwin\river\commit_accepted_trade_offer.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.FullName -like "*\src\otwin\river\river_crossing_state_runtime.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "ford_float_crossing_outcomes.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "ferry_crossing_outcome.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.FullName -like "*\src\otwin\trail\river_crossing_decision_runtime.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "resolve_ferry_crossing_outcome_wip.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "resolve_ford_float_crossing_outcome_wip.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "main_window_owned_resource_eh_probe.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "destroy_hunt_dialog_state_20260602_wip.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "destroy_hunt_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "create_init_hunt_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_trail_event_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_trail_game_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_trail_game_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_guide_book_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_talk_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_start_date_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_river_crossing_choice_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_change_rations_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_change_pace_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_rest_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_store_dialog_states.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_dialog_bitmap_owner_states.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "construct_death_dialog_state.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "trail_divide_dialog_runtime.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "runtime_dialog_dispatch.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_welcome_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_title_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_who_am_i_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "setup_init_hunt_dialog_20260605_wip.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "setup_init_hunt_dialog.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_landmark_display_20260603b_wip.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "init_landmark_display_20260603.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "string_resource_group_load_20260603.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "window_object_attach_dispatch_20260603.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "wagon_fire_event_20260604.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "abandoned_wagon_event.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "trail_event_roll_table_cursor_20260605.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "trade_offer_list_cursor_20260605.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "river_choice_loss_summary_20260605.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "welcome_loss_event_setup_20260605.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "run_theft_event_20260605.cpp") {
        $compileArgs += "/GX"
    }
    if ($sourceFile.Name -eq "scaffold_drain_to_50_wip.cpp") {
        $compileArgs += "/Oy-"
    }
    $compileArgs += $ExtraCompileFlags
    $compileArgs += "/Fo$objectPath"
    $compileArgs += $sourceFile.FullName

    & $toolchainConfig.Cl @compileArgs
    if ($LASTEXITCODE -ne 0) {
        exit $LASTEXITCODE
    }
}

# A large recovery tree contains intentionally disabled probe translation units
# that compile to sectionless COFF files (only a .file debug symbol). They make
# no contribution to the image, but spelling all of their long filenames on a
# VC4 link command can overflow the old linker's exports-file pass. Preserve
# compilation coverage while omitting only objects that provably have zero
# COFF sections from the link input list.
$linkObjectPaths = @(
    $objectPaths | Where-Object { Test-CoffObjectHasSections $_ }
)
$sectionlessObjectCount = $objectPaths.Count - $linkObjectPaths.Count
Write-Host ("Omitting {0} sectionless COFF object(s) from the link input list." -f
    $sectionlessObjectCount)

$linkArgs = @()
$linkArgs += $toolchainConfig.LinkFlags
$linkArgs += $ExtraLinkFlags
$linkArgs += "/MAP:$(Split-Path -Leaf $mapPath)"
$linkArgs += "/PDB:$((Split-Path -Leaf $dllPath) -replace '\.dll$', '.pdb')"
$linkArgs += "/OUT:$(Split-Path -Leaf $dllPath)"

# Resolve the forced WinMain CRT anchor before LIBC.LIB sees semantic bodies
# that reference startup-owned globals such as __error_mode.  Without this
# command-line force, the library can extract crt0.obj first and later extract
# wincrt0.obj for the anchor pragma, producing duplicate startup globals.  Keep
# the established candidate-object order unchanged because candidate_rva rows
# and compiler-generated funclet layout depend on that order.
$linkArgs += "/INCLUDE:_WinMainCRTStartup"
$linkArgs += ($linkObjectPaths | ForEach-Object { Split-Path -Leaf $_ })

Invoke-LinkInWorkingDirectory `
    -LinkPath $toolchainConfig.Link `
    -Arguments $linkArgs `
    -WorkingDirectory $outputPath
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Match candidate PE:"
Write-Host "  $dllPath"
Write-Host "Map file:"
Write-Host "  $mapPath"

# Companion LCMT match-candidate DLL: just the LIBCMT anchor file. Built
# separately because LIBC.LIB and LIBCMT.LIB export the same symbols with
# different bytes, so they cannot coexist in one link image. Manifest rows
# whose original PE is OREGON32.DLL select this DLL via candidate_dll=lcmt.
$lcmtObjectPath = Join-Path $outputPath "match_dll_anchors_lcmt.obj"
$lcmtCompileArgs = @()
$lcmtCompileArgs += $toolchainConfig.CompileFlags
$lcmtCompileArgs += $toolchainConfig.SemanticOptimization
$lcmtCompileArgs += $ExtraCompileFlags
$lcmtCompileArgs += "/Fo$lcmtObjectPath"
$lcmtCompileArgs += $lcmtAnchorFile

& $toolchainConfig.Cl @lcmtCompileArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$lcmtLinkArgs = @()
$lcmtLinkArgs += $toolchainConfig.LinkFlags
$lcmtLinkArgs += $ExtraLinkFlags
$lcmtLinkArgs += "/MAP:$(Split-Path -Leaf $lcmtMapPath)"
$lcmtLinkArgs += "/PDB:$((Split-Path -Leaf $lcmtDllPath) -replace '\.dll$', '.pdb')"
$lcmtLinkArgs += "/OUT:$(Split-Path -Leaf $lcmtDllPath)"
$lcmtLinkArgs += (Split-Path -Leaf $lcmtObjectPath)

Invoke-LinkInWorkingDirectory `
    -LinkPath $toolchainConfig.Link `
    -Arguments $lcmtLinkArgs `
    -WorkingDirectory $outputPath
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "LCMT match candidate PE:"
Write-Host "  $lcmtDllPath"
Write-Host "Map file:"
Write-Host "  $lcmtMapPath"

# Third companion: dllcrt0-anchored DLL for _DllMainCRTStartup@12 +
# _CRT_INIT@12 (and any other dllcrt0.obj symbols). Built isolated from
# the main and LCMT candidates because dllcrt0.obj defines the same
# globals as crt0.obj, which the LCMT candidate's __amsg_exit anchor
# pulls in. Manifest rows reach this DLL via candidate_dll=dllcrt.
$dllcrtObjectPath = Join-Path $outputPath "match_dll_anchors_dllcrt.obj"
$dllcrtCompileArgs = @()
$dllcrtCompileArgs += $toolchainConfig.CompileFlags
$dllcrtCompileArgs += $toolchainConfig.SemanticOptimization
$dllcrtCompileArgs += $ExtraCompileFlags
$dllcrtCompileArgs += "/Fo$dllcrtObjectPath"
$dllcrtCompileArgs += $dllcrtAnchorFile

& $toolchainConfig.Cl @dllcrtCompileArgs
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

$dllcrtLinkArgs = @()
$dllcrtLinkArgs += $toolchainConfig.LinkFlags
$dllcrtLinkArgs += $ExtraLinkFlags
$dllcrtLinkArgs += "/MAP:$(Split-Path -Leaf $dllcrtMapPath)"
$dllcrtLinkArgs += "/PDB:$((Split-Path -Leaf $dllcrtDllPath) -replace '\.dll$', '.pdb')"
$dllcrtLinkArgs += "/OUT:$(Split-Path -Leaf $dllcrtDllPath)"
$dllcrtLinkArgs += (Split-Path -Leaf $dllcrtObjectPath)

Invoke-LinkInWorkingDirectory `
    -LinkPath $toolchainConfig.Link `
    -Arguments $dllcrtLinkArgs `
    -WorkingDirectory $outputPath
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "DLLCRT match candidate PE:"
Write-Host "  $dllcrtDllPath"
Write-Host "Map file:"
Write-Host "  $dllcrtMapPath"
