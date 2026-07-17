[CmdletBinding()]
param(
    [ValidateSet("baseline", "promotion-wave", "final")]
    [string]$Phase = "baseline",

    # Planning is the safe default. No compiler, original image, product
    # resource, test runner, or Git command is invoked without this switch.
    [switch]$Execute,

    [string]$SessionId = "",
    [string]$CheckpointId = "",
    [ValidateRange(0.0, 100.0)]
    [double]$MinimumInstructionPercent = 0.0,
    [string]$OutputRoot = "artifacts\otmatch\sessions",
    [string]$VcToolsRoot = "C:\MSDEV",
    [string]$OriginalExePath = "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe",
    [string]$OriginalDllPath = "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL",
    [string]$ManifestPath = "tools\otmatch\functions.vc40-real-cpp.csv",
    [string]$ResourceRoot = "resources\otwin32",
    [string]$BuildDirectory = "build",
    [string]$ViewerSolution = "OregonTrailViewer.slnx",
    [string]$PowerShellExecutable = "powershell.exe",
    [ValidateRange(0, 300000)]
    [int]$SessionLockTimeoutMilliseconds = 30000
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path

if ([double]::IsNaN($MinimumInstructionPercent) -or
    [double]::IsInfinity($MinimumInstructionPercent)) {
    throw "MinimumInstructionPercent must be a finite value from 0 through 100."
}
if ($Phase -eq "final" -and $MinimumInstructionPercent -le 0.0) {
    throw "The final phase requires -MinimumInstructionPercent greater than zero."
}

if ([string]::IsNullOrWhiteSpace($CheckpointId)) {
    if ($Phase -eq "promotion-wave") {
        throw "The promotion-wave phase requires an explicit -CheckpointId (for example, wave-1000)."
    }
    $CheckpointId = $Phase
}
$CheckpointId = $CheckpointId.Trim()
if ($CheckpointId -notmatch '^[A-Za-z0-9][A-Za-z0-9._-]*$') {
    throw "CheckpointId must contain only letters, digits, dot, underscore, or hyphen and may not begin with punctuation."
}

function Get-ContainedRepoPath {
    param(
        [string]$RelativePath,
        [string]$Description
    )

    if ([System.IO.Path]::IsPathRooted($RelativePath)) {
        throw "$Description must be repository-relative: '$RelativePath'."
    }

    $absolute = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $RelativePath))
    $repoPrefix = $repoRoot.TrimEnd('\', '/') +
        [System.IO.Path]::DirectorySeparatorChar
    if (-not $absolute.StartsWith(
        $repoPrefix,
        [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "$Description escaped the repository: '$RelativePath'."
    }

    return $absolute
}

function Assert-ConventionalOutputRoot {
    param(
        [string]$AbsolutePath,
        [switch]$SkipGitIgnore
    )

    $allowedRoots = @(
        [System.IO.Path]::GetFullPath((Join-Path $repoRoot "a")),
        [System.IO.Path]::GetFullPath((Join-Path $repoRoot "artifacts"))
    )
    $matchedRoot = $null
    foreach ($allowedRoot in $allowedRoots) {
        $allowedPrefix = $allowedRoot.TrimEnd('\', '/') +
            [System.IO.Path]::DirectorySeparatorChar
        if ($AbsolutePath.Equals(
                $allowedRoot,
                [System.StringComparison]::OrdinalIgnoreCase) -or
            $AbsolutePath.StartsWith(
                $allowedPrefix,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            $matchedRoot = $allowedRoot
            break
        }
    }
    if ($null -eq $matchedRoot) {
        throw ("OutputRoot must resolve beneath the repository's ignored " +
            "'a' or 'artifacts' root: '$AbsolutePath'.")
    }

    $current = $AbsolutePath
    while ($true) {
        if (Test-Path -LiteralPath $current) {
            $item = Get-Item -LiteralPath $current -Force
            if (-not $item.PSIsContainer) {
                throw "Recovery output ancestor is not a directory: '$current'."
            }
            if (($item.Attributes -band [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
                throw "Recovery output has a reparse-point ancestor: '$current'."
            }
        }
        if ($current.Equals(
                $matchedRoot,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            break
        }
        $parent = [System.IO.Path]::GetDirectoryName($current)
        if ([string]::IsNullOrWhiteSpace($parent) -or $parent -ceq $current) {
            throw "Could not validate recovery output ancestry: '$AbsolutePath'."
        }
        $current = $parent
    }

    if (-not $SkipGitIgnore) {
        $repoPrefix = $repoRoot.TrimEnd('\', '/') +
            [System.IO.Path]::DirectorySeparatorChar
        $relativePath = $AbsolutePath.Substring($repoPrefix.Length).Replace('\', '/')
        & git -C $repoRoot check-ignore -q -- $relativePath
        if ($LASTEXITCODE -ne 0) {
            throw "Recovery output path is not Git-ignored: '$AbsolutePath'."
        }
    }
}

function Get-RequiredFilePath {
    param(
        [string]$Path,
        [string]$Description
    )

    $absolute = if ([System.IO.Path]::IsPathRooted($Path)) {
        [System.IO.Path]::GetFullPath($Path)
    }
    else {
        [System.IO.Path]::GetFullPath((Join-Path $repoRoot $Path))
    }
    if (-not (Test-Path -LiteralPath $absolute -PathType Leaf)) {
        throw "$Description was not found: '$absolute'."
    }
    return $absolute
}

function Get-FileSha256Hex {
    param([string]$Path)

    $stream = [System.IO.File]::OpenRead($Path)
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return (($sha.ComputeHash($stream) | ForEach-Object {
            $_.ToString("x2")
        }) -join "")
    }
    finally {
        $sha.Dispose()
        $stream.Dispose()
    }
}

function Get-TextSha256Hex {
    param([string[]]$Lines)

    $text = ($Lines -join "`n") + "`n"
    $bytes = [System.Text.Encoding]::UTF8.GetBytes($text)
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return (($sha.ComputeHash($bytes) | ForEach-Object {
            $_.ToString("x2")
        }) -join "")
    }
    finally {
        $sha.Dispose()
    }
}

function New-FileHashRecord {
    param(
        [string]$Name,
        [string]$Path,
        [string]$Description
    )

    $absolute = Get-RequiredFilePath $Path $Description
    return [pscustomobject][ordered]@{
        name = $Name
        path = $absolute
        sha256 = Get-FileSha256Hex $absolute
    }
}

function New-DirectoryTreeHashRecord {
    param(
        [string]$Name,
        [string]$Path,
        [string]$Description
    )

    $absolute = if ([System.IO.Path]::IsPathRooted($Path)) {
        [System.IO.Path]::GetFullPath($Path)
    }
    else {
        [System.IO.Path]::GetFullPath((Join-Path $repoRoot $Path))
    }
    if (-not (Test-Path -LiteralPath $absolute -PathType Container)) {
        throw "$Description was not found: '$absolute'."
    }
    $absolute = (Resolve-Path -LiteralPath $absolute).Path
    $prefix = $absolute.TrimEnd('\', '/') +
        [System.IO.Path]::DirectorySeparatorChar
    $filesByRelativePath = @{}
    foreach ($file in @(Get-ChildItem -LiteralPath $absolute -Recurse -File -Force)) {
        $relativePath = $file.FullName.Substring($prefix.Length).
            Replace('\', '/').ToLowerInvariant()
        if ($filesByRelativePath.ContainsKey($relativePath)) {
            throw "$Description contains a duplicate normalized path '$relativePath'."
        }
        $filesByRelativePath[$relativePath] = $file
    }
    if ($filesByRelativePath.Count -eq 0) {
        throw "$Description contains no files: '$absolute'."
    }

    [string[]]$relativePaths = @($filesByRelativePath.Keys)
    [Array]::Sort($relativePaths, [System.StringComparer]::Ordinal)
    $identityLines = @()
    [uint64]$totalBytes = 0
    foreach ($relativePath in $relativePaths) {
        $file = $filesByRelativePath[$relativePath]
        $totalBytes += [uint64]$file.Length
        $identityLines += ("{0}|bytes={1}|sha256={2}" -f
            $relativePath, $file.Length, (Get-FileSha256Hex $file.FullName))
    }

    return [pscustomobject][ordered]@{
        name = $Name
        path = $absolute
        sha256 = Get-TextSha256Hex $identityLines
        file_count = [uint64]$relativePaths.Count
        total_bytes = $totalBytes
    }
}

function Enter-SessionLock {
    param(
        [string]$Path,
        [int]$TimeoutMilliseconds
    )

    $parent = Split-Path -Parent $Path
    [void][System.IO.Directory]::CreateDirectory($parent)
    $stopwatch = [System.Diagnostics.Stopwatch]::StartNew()
    while ($true) {
        try {
            if (Test-Path -LiteralPath $Path) {
                $lockItem = Get-Item -LiteralPath $Path -Force
                if ($lockItem.PSIsContainer -or
                    ($lockItem.Attributes -band
                        [System.IO.FileAttributes]::ReparsePoint) -ne 0) {
                    throw "Recovery-wave session lock path is unsafe: '$Path'."
                }
            }
            $stream = [System.IO.File]::Open(
                $Path,
                [System.IO.FileMode]::OpenOrCreate,
                [System.IO.FileAccess]::ReadWrite,
                [System.IO.FileShare]::None)
            $metadata = "pid=$PID acquired_utc=$([DateTime]::UtcNow.ToString('o'))`r`n"
            $bytes = [System.Text.Encoding]::ASCII.GetBytes($metadata)
            $stream.SetLength(0)
            $stream.Write($bytes, 0, $bytes.Length)
            $stream.Flush()
            return $stream
        }
        catch [System.IO.IOException] {
            if ($stopwatch.ElapsedMilliseconds -ge $TimeoutMilliseconds) {
                throw (("Timed out after {0} ms acquiring exclusive " +
                    "recovery-wave session lock '{1}'.") -f
                    $TimeoutMilliseconds, $Path)
            }
            $remaining = $TimeoutMilliseconds -
                [int]$stopwatch.ElapsedMilliseconds
            Start-Sleep -Milliseconds ([Math]::Max(1, [Math]::Min(100, $remaining)))
        }
    }
}

function Exit-SessionLock {
    param($Stream)

    if ($null -ne $Stream) {
        $Stream.Dispose()
    }
}

function Get-GateSemanticsSnapshot {
    param([System.Collections.IDictionary]$ToolPaths)

    $tools = @()
    foreach ($entry in @($ToolPaths.GetEnumerator() | Sort-Object Key)) {
        $tools += New-FileHashRecord `
            ([string]$entry.Key) ([string]$entry.Value) `
            ("Recovery gate tool '{0}'" -f $entry.Key)
    }

    $processRunner = Get-Command -Name $PowerShellExecutable `
        -CommandType Application -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($null -eq $processRunner -or
        [string]::IsNullOrWhiteSpace([string]$processRunner.Path)) {
        # Preserve normal step-level failure evidence for a missing runner. A
        # passed boundary can never contain this record because the first
        # process step will fail, but the attempted semantics remain explicit.
        $tools += [pscustomobject][ordered]@{
            name = "process_runner"
            path = $PowerShellExecutable
            sha256 = ""
        }
    }
    else {
        $tools += New-FileHashRecord `
            "process_runner" ([string]$processRunner.Path) `
            "Recovery process runner"
    }

    $vcToolsRootAbsolute = if ([System.IO.Path]::IsPathRooted($VcToolsRoot)) {
        [System.IO.Path]::GetFullPath($VcToolsRoot)
    }
    else {
        [System.IO.Path]::GetFullPath((Join-Path $repoRoot $VcToolsRoot))
    }
    $immutableInputs = @(
        (New-FileHashRecord "original_exe" $OriginalExePath "Original EXE"),
        (New-FileHashRecord "original_dll" $OriginalDllPath "Original DLL"),
        (New-FileHashRecord "metrics_exe" `
            "tools\ghidra\otwin32\output\function_metrics_oregon32_exe.csv" `
            "EXE function metrics"),
        (New-FileHashRecord "metrics_dll" `
            "tools\ghidra\otwin32\output\function_metrics_oregon32_dll.csv" `
            "DLL function metrics"),
        (New-FileHashRecord "vc4_cl" (Join-Path $vcToolsRootAbsolute "BIN\CL.EXE") `
            "Visual C++ 4.0 compiler"),
        (New-FileHashRecord "vc4_link" (Join-Path $vcToolsRootAbsolute "BIN\LINK.EXE") `
            "Visual C++ 4.0 linker")
    )
    $mutableInputs = @(
        (New-FileHashRecord "manifest" $ManifestPath "Function manifest"),
        (New-FileHashRecord "exe_product_sources" `
            "tools\otmatch\vc4-exe-product-sources.txt" `
            "EXE Product source manifest")
    )
    $payloadTrees = @(
        (New-DirectoryTreeHashRecord "vc4_bin" `
            (Join-Path $vcToolsRootAbsolute "BIN") "Visual C++ 4.0 BIN payload"),
        (New-DirectoryTreeHashRecord "vc4_include" `
            (Join-Path $vcToolsRootAbsolute "INCLUDE") "Visual C++ 4.0 INCLUDE tree"),
        (New-DirectoryTreeHashRecord "vc4_lib" `
            (Join-Path $vcToolsRootAbsolute "LIB") "Visual C++ 4.0 LIB tree"),
        (New-DirectoryTreeHashRecord "product_resources" `
            $ResourceRoot "Product resource tree")
    )
    foreach ($optionalTree in @(
            [pscustomobject]@{
                Name = "vc4_atl_include"
                Path = Join-Path $vcToolsRootAbsolute "ATL\INCLUDE"
            },
            [pscustomobject]@{
                Name = "vc4_mfc_include"
                Path = Join-Path $vcToolsRootAbsolute "MFC\INCLUDE"
            },
            [pscustomobject]@{
                Name = "vc4_mfc_lib"
                Path = Join-Path $vcToolsRootAbsolute "MFC\LIB"
            })) {
        if (Test-Path -LiteralPath $optionalTree.Path -PathType Container) {
            $payloadTrees += New-DirectoryTreeHashRecord `
                $optionalTree.Name $optionalTree.Path `
                ("Visual C++ 4.0 payload '{0}'" -f $optionalTree.Name)
        }
    }
    $policy = [ordered]@{
        candidate_default_optimization = "/Od"
        candidate_semantic_optimization = "/O1"
        complete_matcher = $true
        validated_masks_required = $true
        product_reachability_required = $true
        product_exe_graph = "Product"
        strict_product_links = $true
        include_non_text_metrics = $false
        process_include_environment = [string][Environment]::GetEnvironmentVariable(
            "INCLUDE", "Process")
        process_lib_environment = [string][Environment]::GetEnvironmentVariable(
            "LIB", "Process")
        process_cl_environment = [string][Environment]::GetEnvironmentVariable(
            "CL", "Process")
        process_post_cl_environment = [string][Environment]::GetEnvironmentVariable(
            "_CL_", "Process")
        process_link_environment = [string][Environment]::GetEnvironmentVariable(
            "LINK", "Process")
        process_post_link_environment = [string][Environment]::GetEnvironmentVariable(
            "_LINK_", "Process")
    }

    $canonical = @()
    foreach ($record in @($tools | Sort-Object name)) {
        $canonical += "tool|$($record.name)|$($record.sha256)"
    }
    foreach ($record in @($immutableInputs | Sort-Object name)) {
        $canonical += "immutable-input|$($record.name)|$($record.sha256)"
    }
    foreach ($record in @($payloadTrees | Sort-Object name)) {
        $canonical += ("payload-tree|{0}|{1}|{2}|files={3}|bytes={4}" -f
            $record.name, ([string]$record.path).ToLowerInvariant(),
            $record.sha256, $record.file_count, $record.total_bytes)
    }
    foreach ($key in @($policy.Keys | Sort-Object)) {
        $canonical += "policy|$key|$($policy[$key])"
    }

    $executionCanonical = @($canonical)
    foreach ($record in @($mutableInputs | Sort-Object name)) {
        $executionCanonical += "mutable-input|$($record.name)|$($record.sha256)"
    }

    return [pscustomobject][ordered]@{
        schema_version = 1
        gate_semantics_sha256 = Get-TextSha256Hex $canonical
        execution_snapshot_sha256 = Get-TextSha256Hex $executionCanonical
        tools = @($tools)
        immutable_inputs = @($immutableInputs)
        mutable_inputs = @($mutableInputs)
        payload_trees = @($payloadTrees)
        policy = [pscustomobject]$policy
    }
}

function Format-CommandToken {
    param([string]$Token)

    if ($Token -notmatch '[\s''"]') {
        return $Token
    }
    return "'" + $Token.Replace("'", "''") + "'"
}

function Format-CommandLine {
    param(
        [string]$Executable,
        [string[]]$Arguments
    )

    $tokens = @((Format-CommandToken $Executable))
    foreach ($argument in $Arguments) {
        $tokens += Format-CommandToken ([string]$argument)
    }
    return ($tokens -join " ")
}

function New-ProcessStep {
    param(
        [string]$Name,
        [string]$Category,
        [string]$Executable,
        [string[]]$Arguments
    )

    return [pscustomobject][ordered]@{
        name = $Name
        category = $Category
        kind = "process"
        executable = $Executable
        arguments = @($Arguments)
        command = Format-CommandLine $Executable $Arguments
        status = "planned"
        started_utc = ""
        completed_utc = ""
        duration_ms = 0
        exit_code = $null
        log_path = ""
        output_tail = @()
        error = ""
    }
}

function New-InternalStep {
    param(
        [string]$Name,
        [string]$Category,
        [string]$Command
    )

    return [pscustomobject][ordered]@{
        name = $Name
        category = $Category
        kind = "internal"
        executable = ""
        arguments = @()
        command = $Command
        status = "planned"
        started_utc = ""
        completed_utc = ""
        duration_ms = 0
        exit_code = $null
        log_path = ""
        output_tail = @()
        error = ""
    }
}

function Write-SessionLedger {
    param(
        $Ledger,
        [string]$Path
    )

    $temporaryPath = "$Path.tmp-$PID"
    $Ledger | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $temporaryPath -Encoding UTF8
    Move-Item -LiteralPath $temporaryPath -Destination $Path -Force
}

function Get-OutputTail {
    param(
        [string[]]$Lines,
        [int]$Count = 20
    )

    if ($Lines.Count -le $Count) {
        return @($Lines)
    }
    return @($Lines[($Lines.Count - $Count)..($Lines.Count - 1)])
}

function Invoke-ProcessStep {
    param(
        $Step,
        [string]$LogPath
    )

    $command = Get-Command -Name $Step.executable -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($null -eq $command) {
        throw "Executable was not found for step '$($Step.name)': '$($Step.executable)'."
    }

    $lines = New-Object System.Collections.ArrayList
    $previousPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        & $Step.executable @($Step.arguments) 2>&1 | ForEach-Object {
            $line = [string]$_
            [void]$lines.Add($line)
            Write-Host $line
        }
        $exitCode = $LASTEXITCODE
    }
    finally {
        $ErrorActionPreference = $previousPreference
    }

    @($lines) | Set-Content -LiteralPath $LogPath -Encoding UTF8
    return [pscustomobject]@{
        ExitCode = [int]$exitCode
        Lines = @($lines)
    }
}

function Invoke-GitCapture {
    param([string[]]$Arguments)

    $lines = @(& git @Arguments 2>&1 | ForEach-Object { [string]$_ })
    if ($LASTEXITCODE -ne 0) {
        throw "git $($Arguments -join ' ') failed: $($lines -join [Environment]::NewLine)"
    }
    return $lines
}

function Invoke-GitSearchCapture {
    param([string[]]$Arguments)

    $lines = @(& git @Arguments 2>&1 | ForEach-Object { [string]$_ })
    $exitCode = $LASTEXITCODE
    if ($exitCode -eq 0) {
        return $lines
    }
    if ($exitCode -eq 1) {
        return @()
    }
    throw "git $($Arguments -join ' ') failed: $($lines -join [Environment]::NewLine)"
}

function Get-GitSnapshot {
    $commitLines = @(Invoke-GitCapture @("rev-parse", "--verify", "HEAD"))
    if ($commitLines.Count -ne 1 -or
        $commitLines[0].Trim() -notmatch '^[0-9a-fA-F]{40}$') {
        throw "Could not capture a unique 40-character HEAD commit SHA."
    }
    $statusLines = @(Invoke-GitCapture @(
        "status", "--porcelain=v1", "--untracked-files=all"))
    $headDiffLines = @(Invoke-GitCapture @(
        "diff", "--binary", "--no-ext-diff", "HEAD", "--", "."))
    $indexDiffLines = @(Invoke-GitCapture @(
        "diff", "--cached", "--binary", "--no-ext-diff", "HEAD", "--", "."))
    [string[]]$untrackedPaths = @(Invoke-GitCapture @(
        "ls-files", "--others", "--exclude-standard"))
    [Array]::Sort($untrackedPaths, [System.StringComparer]::Ordinal)
    $stateLines = @($statusLines | ForEach-Object { "status|$_" })
    $stateLines += @($headDiffLines | ForEach-Object { "head-diff|$_" })
    $stateLines += @($indexDiffLines | ForEach-Object { "index-diff|$_" })
    foreach ($path in $untrackedPaths) {
        $absolutePath = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $path))
        if (-not (Test-Path -LiteralPath $absolutePath -PathType Leaf)) {
            throw "Untracked path changed while capturing Git state: '$path'."
        }
        $stateLines += "untracked|$path|$(Get-FileSha256Hex $absolutePath)"
    }
    return [pscustomobject]@{
        Commit = $commitLines[0].Trim().ToLowerInvariant()
        WorktreeStatus = @($statusLines)
        WorktreeStateSha256 = Get-TextSha256Hex $stateLines
    }
}

function Test-GitAncestor {
    param(
        [string]$Ancestor,
        [string]$Descendant
    )

    $output = @(& git "merge-base" "--is-ancestor" $Ancestor $Descendant 2>&1 |
        ForEach-Object { [string]$_ })
    $exitCode = $LASTEXITCODE
    if ($exitCode -eq 0) {
        return $true
    }
    if ($exitCode -eq 1) {
        return $false
    }
    throw ("git merge-base --is-ancestor failed for '$Ancestor' and " +
        "'$Descendant': $($output -join [Environment]::NewLine)")
}

function Read-MetricsSummary {
    param([string]$Path)

    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        throw "Metrics reporter did not produce its machine-readable summary: '$Path'."
    }
    $summary = Get-Content -LiteralPath $Path -Raw | ConvertFrom-Json
    if ([int]$summary.schema_version -ne 1) {
        throw "Unsupported metrics summary schema in '$Path'."
    }
    if ($null -eq $summary.denominator -or $null -eq $summary.strict) {
        throw "Metrics summary is missing denominator/strict evidence: '$Path'."
    }
    if ($null -eq $summary.inputs -or $null -eq $summary.inputs.manifest) {
        throw "Metrics summary is missing manifest identity evidence: '$Path'."
    }

    $identities = @($summary.strict.accepted_identities | ForEach-Object {
        [string]$_
    })
    if (@($identities | Where-Object { [string]::IsNullOrWhiteSpace($_) }).Count -ne 0) {
        throw "Metrics summary contains an empty accepted identity: '$Path'."
    }
    $sortedIdentities = [string[]]@($identities)
    [Array]::Sort($sortedIdentities, [System.StringComparer]::Ordinal)
    if (($identities -join "`n") -cne ($sortedIdentities -join "`n")) {
        throw "Metrics summary accepted identities are not ordinally sorted: '$Path'."
    }
    if (@($identities | Select-Object -Unique).Count -ne $identities.Count) {
        throw "Metrics summary contains duplicate accepted identities: '$Path'."
    }

    $acceptedCount = [uint64]$summary.strict.accepted_identity_count
    $acceptedInstructions = [uint64]$summary.strict.accepted_instructions
    $denominatorFunctions = [uint64]$summary.denominator.function_count
    $denominatorInstructions = [uint64]$summary.denominator.instruction_count
    $denominatorBodyBytes = [uint64]$summary.denominator.body_byte_count
    if ($acceptedCount -ne [uint64]$identities.Count) {
        throw "Metrics summary accepted identity count does not match its identity set: '$Path'."
    }
    if ($acceptedCount -gt $denominatorFunctions -or
        $acceptedInstructions -gt $denominatorInstructions) {
        throw "Metrics summary strict coverage exceeds its denominator: '$Path'."
    }

    $reportedIdentityHash =
        ([string]$summary.strict.accepted_identity_sha256).Trim().ToLowerInvariant()
    $actualIdentityHash = Get-TextSha256Hex $identities
    if ($reportedIdentityHash -cne $actualIdentityHash) {
        throw "Metrics summary accepted identity hash is invalid: '$Path'."
    }
    $denominatorIdentityHash =
        ([string]$summary.denominator.identity_sha256).Trim().ToLowerInvariant()
    if ($denominatorIdentityHash -notmatch '^[0-9a-f]{64}$') {
        throw "Metrics summary denominator identity hash is invalid: '$Path'."
    }
    $manifestIdentityHash =
        ([string]$summary.inputs.manifest.identity_universe_sha256).Trim().ToLowerInvariant()
    $manifestIdentityCount = [uint64]$summary.inputs.manifest.identity_count
    if ($manifestIdentityHash -notmatch '^[0-9a-f]{64}$' -or
        $manifestIdentityCount -lt $acceptedCount) {
        throw "Metrics summary manifest identity evidence is invalid: '$Path'."
    }

    return $summary
}

function Assert-MetricsBoundary {
    param(
        $CurrentSummary,
        $RequiredSummary,
        [string]$BoundaryDescription
    )

    if ([string]$CurrentSummary.inputs.manifest.identity_universe_sha256 -cne
        [string]$RequiredSummary.inputs.manifest.identity_universe_sha256 -or
        [uint64]$CurrentSummary.inputs.manifest.identity_count -ne
        [uint64]$RequiredSummary.inputs.manifest.identity_count) {
        throw "Manifest identity universe changed relative to $BoundaryDescription; start a new clean baseline."
    }

    if ([string]$CurrentSummary.denominator.identity_sha256 -cne
        [string]$RequiredSummary.denominator.identity_sha256 -or
        [uint64]$CurrentSummary.denominator.function_count -ne
        [uint64]$RequiredSummary.denominator.function_count -or
        [uint64]$CurrentSummary.denominator.instruction_count -ne
        [uint64]$RequiredSummary.denominator.instruction_count -or
        [uint64]$CurrentSummary.denominator.body_byte_count -ne
        [uint64]$RequiredSummary.denominator.body_byte_count) {
        throw "Metrics denominator changed relative to $BoundaryDescription; start a new clean baseline."
    }

    $currentIdentities = New-Object 'System.Collections.Generic.HashSet[string]' `
        ([System.StringComparer]::Ordinal)
    foreach ($identity in @($CurrentSummary.strict.accepted_identities)) {
        [void]$currentIdentities.Add([string]$identity)
    }
    $missing = @()
    foreach ($identity in @($RequiredSummary.strict.accepted_identities)) {
        if (-not $currentIdentities.Contains([string]$identity)) {
            $missing += [string]$identity
        }
    }
    if ($missing.Count -ne 0) {
        $examples = @($missing | Select-Object -First 5) -join ", "
        throw ("Accepted identity regression relative to {0}: {1} row(s) disappeared ({2})." -f
            $BoundaryDescription, $missing.Count, $examples)
    }

    if ([uint64]$CurrentSummary.strict.accepted_identity_count -lt
        [uint64]$RequiredSummary.strict.accepted_identity_count) {
        throw "Strict accepted row count regressed relative to $BoundaryDescription."
    }
    if ([uint64]$CurrentSummary.strict.accepted_instructions -lt
        [uint64]$RequiredSummary.strict.accepted_instructions) {
        throw "Strict accepted instructions regressed relative to $BoundaryDescription."
    }
}

function Test-OriginalAssetPath {
    param([string]$Path)

    $normalized = $Path.Replace('\', '/')
    if ($normalized -match '^(Sample|a|artifacts|build)/') {
        return $true
    }
    if ($normalized -match '^resources/otwin32/' -and
        $normalized -cne 'resources/otwin32/README.md') {
        return $true
    }
    return ($normalized -match '(?i)\.(exe|dll|bmp|dib|wav|mid|midi|avi|res|obj|lib|pdb|ico|png|jpe?g|gif|cur|ani|ttf|otf)$')
}

function Test-TextAuditPath {
    param([string]$Path)

    $fileName = [System.IO.Path]::GetFileName($Path)
    if ($fileName -in @(".gitignore", ".gitattributes", ".editorconfig")) {
        return $true
    }
    $extension = [System.IO.Path]::GetExtension($Path).ToLowerInvariant()
    return $extension -in @(
        ".c", ".cc", ".cpp", ".cxx", ".h", ".hpp", ".inl",
        ".cs", ".csproj", ".sln", ".slnx", ".ps1", ".psd1", ".psm1",
        ".md", ".txt", ".csv", ".json", ".xml", ".yml", ".yaml",
        ".cmake", ".rc", ".rc2", ".def", ".ini", ".props", ".targets")
}

function Find-UntrackedConflictMarkers {
    param([string[]]$Paths)

    $findings = New-Object System.Collections.ArrayList
    foreach ($path in $Paths) {
        if (-not (Test-TextAuditPath $path)) {
            continue
        }
        $absolutePath = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $path))
        if (-not (Test-Path -LiteralPath $absolutePath -PathType Leaf)) {
            continue
        }

        $reader = [System.IO.File]::OpenText($absolutePath)
        try {
            $lineNumber = 0
            while ($null -ne ($line = $reader.ReadLine())) {
                $lineNumber++
                if ($line -match '^(<<<<<<<|=======|>>>>>>>)(?: |$)') {
                    [void]$findings.Add("untracked-conflict:${path}:$lineNumber")
                }
            }
        }
        finally {
            $reader.Dispose()
        }
    }
    return @($findings)
}

function Invoke-RepositoryBoundaryCheck {
    $findings = New-Object System.Collections.ArrayList

    foreach ($path in @(Invoke-GitCapture @("ls-files"))) {
        if (Test-OriginalAssetPath $path) {
            [void]$findings.Add("tracked:$path")
        }
    }

    $untrackedPaths = @(
        Invoke-GitCapture @("ls-files", "--others", "--exclude-standard"))
    foreach ($path in $untrackedPaths) {
        if (Test-OriginalAssetPath $path) {
            [void]$findings.Add("untracked:$path")
        }
    }

    foreach ($record in @(Invoke-GitCapture @("rev-list", "--objects", "--all"))) {
        $separator = $record.IndexOf(' ')
        if ($separator -lt 0) {
            continue
        }
        $path = $record.Substring($separator + 1)
        if (Test-OriginalAssetPath $path) {
            [void]$findings.Add("history:$path")
        }
    }

    $unmerged = @(Invoke-GitCapture @("ls-files", "-u"))
    if ($unmerged.Count -ne 0) {
        [void]$findings.Add("unmerged Git index entries: $($unmerged.Count)")
    }

    $stagedPaths = @(
        Invoke-GitCapture @(
            "diff", "--cached", "--name-only", "--diff-filter=ACMR"))
    foreach ($path in $stagedPaths) {
        if (Test-OriginalAssetPath $path) {
            [void]$findings.Add("staged-forbidden:$path")
        }
    }

    $conflictPattern = '^(<<<<<<<|=======|>>>>>>>)( |$)'
    foreach ($line in @(Invoke-GitSearchCapture @(
            "grep", "-n", "-I", "-E", $conflictPattern, "--", "."))) {
        [void]$findings.Add("worktree-conflict:$line")
    }
    foreach ($line in @(Invoke-GitSearchCapture @(
            "grep", "--cached", "-n", "-I", "-E", $conflictPattern, "--", "."))) {
        [void]$findings.Add("index-conflict:$line")
    }
    foreach ($line in @(Find-UntrackedConflictMarkers $untrackedPaths)) {
        [void]$findings.Add($line)
    }

    if ($findings.Count -ne 0) {
        throw "Repository boundary check failed: $($findings -join '; ')"
    }

    return @(
        "No tracked, pending, or reachable-history path crossed the original-asset boundary.",
        "No unmerged Git index entries or staged forbidden paths were found.",
        "No conflict markers were found in tracked, staged, or untracked text."
    )
}

function Invoke-InternalStep {
    param(
        $Step,
        [string]$LogPath
    )

    switch ($Step.name) {
        "repository-boundary" {
            $lines = @(Invoke-RepositoryBoundaryCheck)
        }
        default {
            throw "Unknown internal recovery-wave step '$($Step.name)'."
        }
    }

    foreach ($line in $lines) {
        Write-Host $line
    }
    $lines | Set-Content -LiteralPath $LogPath -Encoding UTF8
    return [pscustomobject]@{
        ExitCode = 0
        Lines = @($lines)
    }
}

if ($SessionId -notmatch '^[A-Za-z0-9][A-Za-z0-9._-]*$') {
    throw "SessionId must contain only letters, digits, dot, underscore, or hyphen and may not begin with punctuation."
}

$outputRootAbsolute = Get-ContainedRepoPath $OutputRoot "OutputRoot"
Assert-ConventionalOutputRoot $outputRootAbsolute
$sessionRootRelative = Join-Path $OutputRoot $SessionId
$sessionRootAbsolute = Get-ContainedRepoPath $sessionRootRelative "Session output"
$checkpointsRootRelative = Join-Path $sessionRootRelative "checkpoints"
$checkpointsRootAbsolute = Get-ContainedRepoPath $checkpointsRootRelative "Checkpoints output"
$checkpointRootRelative = Join-Path $checkpointsRootRelative $CheckpointId
$checkpointRootAbsolute = Get-ContainedRepoPath $checkpointRootRelative "Checkpoint output"
$candidateDirectoryRelative = Join-Path $checkpointRootRelative "vc40"
$candidateDirectoryAbsolute = Get-ContainedRepoPath $candidateDirectoryRelative "Candidate output"
$productDirectoryRelative = Join-Path $checkpointRootRelative "vc4-products"
$productDirectoryAbsolute = Get-ContainedRepoPath $productDirectoryRelative "Product output"
$ledgerPath = Join-Path $sessionRootAbsolute "session-ledger.json"
$sessionLockPath = Join-Path `
    (Join-Path $outputRootAbsolute ".session-locks") `
    ($SessionId + ".lock")
foreach ($safeOutputDirectory in @(
        $checkpointsRootAbsolute,
        $checkpointRootAbsolute,
        $candidateDirectoryAbsolute,
        $productDirectoryAbsolute,
        (Split-Path -Parent $sessionLockPath))) {
    Assert-ConventionalOutputRoot $safeOutputDirectory -SkipGitIgnore
}
Assert-ConventionalOutputRoot $sessionRootAbsolute

$candidateDll = Join-Path $candidateDirectoryRelative "otwin-match-candidates.dll"
$candidateMap = Join-Path $candidateDirectoryRelative "otwin-match-candidates.map"
$candidateLcmtDll = Join-Path $candidateDirectoryRelative "otwin-match-candidates-lcmt.dll"
$candidateLcmtMap = Join-Path $candidateDirectoryRelative "otwin-match-candidates-lcmt.map"
$candidateDllcrtDll = Join-Path $candidateDirectoryRelative "otwin-match-candidates-dllcrt.dll"
$candidateDllcrtMap = Join-Path $candidateDirectoryRelative "otwin-match-candidates-dllcrt.map"
$matchResults = Join-Path $candidateDirectoryRelative "function-match-results.csv"
$maskResults = Join-Path $candidateDirectoryRelative "mask-audit.csv"
$metricsSummary = Join-Path $candidateDirectoryRelative "progress-metrics-summary.json"
$metricsSummaryAbsolute = Get-ContainedRepoPath $metricsSummary "Metrics summary output"
$sourceAuditResults = Join-Path $productDirectoryRelative "product-source-audit.json"
$productExe = Join-Path $productDirectoryRelative "Oregon32-EXE-product-wip.exe"
$productDll = Join-Path $productDirectoryRelative "OREGON32-DLL-product-wip.dll"

$buildCandidateScript = Join-Path $PSScriptRoot "build-match-candidates.ps1"
$matcherScript = Join-Path $PSScriptRoot "match-functions.ps1"
$maskAuditScript = Join-Path $PSScriptRoot "audit-function-masks.ps1"
$metricsScript = Join-Path $PSScriptRoot "report-progress-metrics.ps1"
$sourceAuditScript = Join-Path $PSScriptRoot "audit-vc4-product-sources.ps1"
$productBuildScript = Join-Path $PSScriptRoot "build-vc4-products.ps1"
$peCompareScript = Join-Path $PSScriptRoot "compare-pe-images.ps1"
$verifierContractScript = Join-Path $PSScriptRoot "test-verification-contract.ps1"
$metricsContractScript = Join-Path $PSScriptRoot "test-progress-metrics-contract.ps1"
$buildCacheContractScript = Join-Path $PSScriptRoot "test-build-cache-contract.ps1"
$wipQueueContractScript = Join-Path $PSScriptRoot "test-wip-queue-contract.ps1"
$recoveryWaveContractScript = Join-Path $PSScriptRoot "test-recovery-wave-contract.ps1"
$gateToolPaths = [ordered]@{
    orchestrator = $PSCommandPath
    build_candidates = $buildCandidateScript
    matcher = $matcherScript
    mask_audit = $maskAuditScript
    metrics_reporter = $metricsScript
    product_source_audit = $sourceAuditScript
    product_builder = $productBuildScript
    pe_compare = $peCompareScript
    verifier_contract = $verifierContractScript
    metrics_contract = $metricsContractScript
    build_cache_contract = $buildCacheContractScript
    wip_queue_contract = $wipQueueContractScript
    recovery_wave_contract = $recoveryWaveContractScript
}

$steps = New-Object System.Collections.ArrayList

$buildCandidateArguments = @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $buildCandidateScript,
    "-Toolchain", "LegacyMsvc", "-VcToolsRoot", $VcToolsRoot,
    "-OutputDirectory", $candidateDirectoryRelative,
    "-DefaultOptimization", "/Od", "-SemanticOptimization", "/O1")
if ($Phase -eq "baseline" -or $Phase -eq "final") {
    $buildCandidateArguments += "-Rebuild"
}
[void]$steps.Add((New-ProcessStep "build-candidates" "candidate" `
    $PowerShellExecutable $buildCandidateArguments))

[void]$steps.Add((New-ProcessStep "match-functions" "verification" $PowerShellExecutable @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $matcherScript,
    "-ManifestPath", $ManifestPath,
    "-OriginalPath", $OriginalExePath, "-OriginalDllPath", $OriginalDllPath,
    "-CandidatePath", $candidateDll, "-CandidateMapPath", $candidateMap,
    "-CandidateLcmtPath", $candidateLcmtDll,
    "-CandidateLcmtMapPath", $candidateLcmtMap,
    "-CandidateDllcrtPath", $candidateDllcrtDll,
    "-CandidateDllcrtMapPath", $candidateDllcrtMap,
    "-ResultsCsvPath", $matchResults, "-SummaryOnly")))

[void]$steps.Add((New-ProcessStep "audit-function-masks" "verification" $PowerShellExecutable @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $maskAuditScript,
    "-ManifestPath", $ManifestPath,
    "-OriginalPath", $OriginalExePath, "-OriginalDllPath", $OriginalDllPath,
    "-ResultsCsvPath", $maskResults, "-RequireValidated")))

[void]$steps.Add((New-ProcessStep "audit-product-sources" "product" $PowerShellExecutable @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $sourceAuditScript,
    "-ResultsJsonPath", $sourceAuditResults, "-SummaryOnly")))

$metricsArguments = @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $metricsScript,
    "-ManifestPath", $ManifestPath,
    "-VerifierResultsPath", $matchResults,
    "-MaskAuditResultsPath", $maskResults,
    "-RequireProductReachability",
    "-SummaryJsonPath", $metricsSummary)
if ($MinimumInstructionPercent -gt 0.0) {
    $metricsArguments += @(
        "-RequireInstructionPercent",
        $MinimumInstructionPercent.ToString(
            "0.################",
            [System.Globalization.CultureInfo]::InvariantCulture))
}
[void]$steps.Add((New-ProcessStep "report-progress-metrics" "verification" `
    $PowerShellExecutable $metricsArguments))

[void]$steps.Add((New-ProcessStep "build-product-exe" "product" $PowerShellExecutable @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $productBuildScript,
    "-Target", "Oregon32Exe", "-ExeGraph", "Product",
    "-VcToolsRoot", $VcToolsRoot,
    "-OutputDirectory", $productDirectoryRelative,
    "-CandidateObjectDirectory", $candidateDirectoryRelative,
    "-ResourceRoot", $ResourceRoot)))

[void]$steps.Add((New-ProcessStep "build-product-dll" "product" $PowerShellExecutable @(
    "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $productBuildScript,
    "-Target", "Oregon32Dll", "-VcToolsRoot", $VcToolsRoot,
    "-OutputDirectory", $productDirectoryRelative,
    "-ResourceRoot", $ResourceRoot)))

if ($Phase -eq "final") {
    [void]$steps.Add((New-ProcessStep "compare-product-exe" "pe-comparison" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $peCompareScript,
        "-OriginalPath", $OriginalExePath, "-CandidatePath", $productExe,
        "-ResultsJsonPath", (Join-Path $productDirectoryRelative "oregon32-exe-pe.json"),
        "-ResultsCsvPath", (Join-Path $productDirectoryRelative "oregon32-exe-pe.csv"))))

    [void]$steps.Add((New-ProcessStep "compare-product-dll" "pe-comparison" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $peCompareScript,
        "-OriginalPath", $OriginalDllPath, "-CandidatePath", $productDll,
        "-ResultsJsonPath", (Join-Path $productDirectoryRelative "oregon32-dll-pe.json"),
        "-ResultsCsvPath", (Join-Path $productDirectoryRelative "oregon32-dll-pe.csv"))))

    [void]$steps.Add((New-ProcessStep "test-verifier-contract" "repository-test" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $verifierContractScript)))
    [void]$steps.Add((New-ProcessStep "test-metrics-contract" "repository-test" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $metricsContractScript)))
    [void]$steps.Add((New-ProcessStep "test-build-cache-contract" "repository-test" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $buildCacheContractScript)))
    [void]$steps.Add((New-ProcessStep "test-wip-queue-contract" "repository-test" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $wipQueueContractScript)))
    [void]$steps.Add((New-ProcessStep "test-recovery-wave-contract" "repository-test" $PowerShellExecutable @(
        "-NoProfile", "-ExecutionPolicy", "Bypass", "-File", $recoveryWaveContractScript)))
    [void]$steps.Add((New-ProcessStep "cmake-build" "repository-test" "cmake" @(
        "--build", $BuildDirectory)))
    [void]$steps.Add((New-ProcessStep "ctest" "repository-test" "ctest" @(
        "--test-dir", $BuildDirectory, "--output-on-failure")))
    [void]$steps.Add((New-ProcessStep "viewer-tests" "repository-test" "dotnet" @(
        "test", $ViewerSolution)))
}

if ($Phase -eq "promotion-wave" -or $Phase -eq "final") {
    [void]$steps.Add((New-ProcessStep "git-diff-head-check" "worktree" "git" @(
        "diff", "HEAD", "--check")))
    [void]$steps.Add((New-InternalStep "repository-boundary" "asset" "internal: audit asset paths, staged paths, conflict markers, and unmerged entries"))
    [void]$steps.Add((New-ProcessStep "git-status-informational" "worktree-information" "git" @(
        "status", "--short", "--branch")))
}

$sessionLock = Enter-SessionLock `
    $sessionLockPath $SessionLockTimeoutMilliseconds
try {
if (Test-Path -LiteralPath $ledgerPath -PathType Leaf) {
    $ledger = Get-Content -LiteralPath $ledgerPath -Raw | ConvertFrom-Json
    if ([int]$ledger.schema_version -ne 3) {
        throw "Unsupported recovery-wave ledger schema in '$ledgerPath'."
    }
    if ([string]$ledger.session_id -cne $SessionId) {
        throw "Recovery-wave ledger session mismatch in '$ledgerPath'."
    }
    if ([string]$ledger.output_root -cne $outputRootAbsolute -or
        [string]$ledger.session_root -cne $sessionRootAbsolute) {
        throw "Recovery-wave ledger output paths do not match this invocation."
    }
    $priorRuns = @($ledger.runs)
}
else {
    $priorRuns = @()
    $ledger = [pscustomobject][ordered]@{
        schema_version = 3
        session_id = $SessionId
        execution_requires_explicit_switch = $true
        repo_root = $repoRoot
        output_root = $outputRootAbsolute
        session_root = $sessionRootAbsolute
        checkpoints_root = $checkpointsRootAbsolute
        logs_root = Join-Path $sessionRootAbsolute "logs"
        ledger_path = $ledgerPath
        runs = @()
    }
}

$gitSnapshot = if ($Execute) {
    Get-GitSnapshot
}
else {
    [pscustomobject]@{
        Commit = ""
        WorktreeStatus = @()
        WorktreeStateSha256 = ""
    }
}
if ($Execute -and $Phase -eq "baseline" -and
    @($gitSnapshot.WorktreeStatus).Count -ne 0) {
    $examples = @($gitSnapshot.WorktreeStatus | Select-Object -First 8) -join "; "
    throw ("An executed recovery-wave baseline requires a clean committed worktree. " +
        "Commit or remove pending changes first. Git status: $examples")
}

$gateSnapshot = $null
$baselineRunId = ""
$priorBoundaryRunId = ""
$baselineRun = $null
$priorBoundaryRun = $null
if ($Execute -and ($Phase -eq "promotion-wave" -or $Phase -eq "final")) {
    $passedBaselines = @(
        $priorRuns | Where-Object {
            [string]$_.phase -eq "baseline" -and
            [string]$_.mode -eq "execute" -and
            [string]$_.status -eq "passed"
        })
    if ($passedBaselines.Count -eq 0) {
        throw ("Executing phase '$Phase' requires a passed executed baseline " +
            "in recovery-wave session '$SessionId'.")
    }

    $baselineRun = $passedBaselines[-1]
    $baselineCommit = [string]$baselineRun.git_commit_sha
    if ($baselineCommit -notmatch '^[0-9a-fA-F]{40}$') {
        throw "The passed baseline run has no valid git_commit_sha."
    }
    if (-not (Test-GitAncestor $baselineCommit $gitSnapshot.Commit)) {
        throw ("Baseline commit '$baselineCommit' is not an ancestor of " +
            "current HEAD '$($gitSnapshot.Commit)'.")
    }
    $baselineRunId = [string]$baselineRun.run_id

    $gateSnapshot = Get-GateSemanticsSnapshot $gateToolPaths

    $baselineGateHash =
        ([string]$baselineRun.gate_snapshot.gate_semantics_sha256).Trim().ToLowerInvariant()
    if ($baselineGateHash -notmatch '^[0-9a-f]{64}$' -or
        $null -eq $baselineRun.metrics_summary) {
        throw "The passed baseline run is missing its gate/metrics boundary evidence."
    }
    if ([string]$gateSnapshot.gate_semantics_sha256 -cne $baselineGateHash) {
        throw ("Recovery gate semantics changed since the baseline; start a new " +
            "clean recovery-wave session baseline.")
    }

    $ancestralBoundaries = @()
    foreach ($candidateRun in $priorRuns) {
        if ([string]$candidateRun.mode -ne "execute" -or
            [string]$candidateRun.status -ne "passed" -or
            $null -eq $candidateRun.metrics_summary) {
            continue
        }
        $candidateCommit = [string]$candidateRun.git_commit_sha
        if ($candidateCommit -notmatch '^[0-9a-fA-F]{40}$') {
            continue
        }
        if (Test-GitAncestor $candidateCommit $gitSnapshot.Commit) {
            $ancestralBoundaries += $candidateRun
        }
    }
    if ($ancestralBoundaries.Count -eq 0) {
        throw "No passed ancestral metrics boundary is available for phase '$Phase'."
    }
    $priorBoundaryRun = $ancestralBoundaries[-1]
    $priorBoundaryRunId = [string]$priorBoundaryRun.run_id
}

if ($Execute -and $null -eq $gateSnapshot) {
    $gateSnapshot = Get-GateSemanticsSnapshot $gateToolPaths
}

if ($Execute) {
    $completedCheckpointRuns = @(
        $priorRuns | Where-Object {
            [string]$_.mode -eq "execute" -and
            [string]$_.status -eq "passed" -and
            [string]$_.checkpoint_id -eq $CheckpointId
        })
    if ($completedCheckpointRuns.Count -ne 0) {
        throw ("CheckpointId '$CheckpointId' already has a passed execution " +
            "in session '$SessionId'; choose a distinct checkpoint ID.")
    }
}

$runStarted = [DateTime]::UtcNow
$runId = $runStarted.ToString("yyyyMMddTHHmmssfffZ") + "-" +
    [guid]::NewGuid().ToString("N").Substring(0, 8)
$logDirectory = Join-Path (Join-Path $sessionRootAbsolute "logs") $runId
$run = [pscustomobject][ordered]@{
    run_id = $runId
    phase = $Phase
    checkpoint_id = $CheckpointId
    checkpoint_directory = $checkpointRootAbsolute
    candidate_directory = $candidateDirectoryAbsolute
    product_directory = $productDirectoryAbsolute
    log_directory = $logDirectory
    minimum_instruction_percent = $MinimumInstructionPercent
    git_snapshot_captured = [bool]$Execute
    git_commit_sha = $gitSnapshot.Commit
    worktree_state_sha256 = $gitSnapshot.WorktreeStateSha256
    worktree_dirty = if ($Execute) {
        (@($gitSnapshot.WorktreeStatus).Count -ne 0)
    }
    else {
        $null
    }
    worktree_status = @($gitSnapshot.WorktreeStatus)
    git_end_snapshot_captured = $false
    git_end_commit_sha = ""
    end_worktree_state_sha256 = ""
    end_worktree_dirty = $null
    end_worktree_status = @()
    gate_snapshot_end = $null
    end_boundary_error = ""
    baseline_run_id = $baselineRunId
    prior_boundary_run_id = $priorBoundaryRunId
    gate_snapshot = $gateSnapshot
    metrics_summary = $null
    mode = if ($Execute) { "execute" } else { "plan" }
    status = if ($Execute) { "running" } else { "planned" }
    started_utc = $runStarted.ToString("o")
    completed_utc = ""
    duration_ms = 0
    steps = @($steps)
}

$ledger.runs = @($priorRuns + @($run))
[void][System.IO.Directory]::CreateDirectory($sessionRootAbsolute)

Write-Host ("Recovery wave session '{0}', checkpoint '{1}', phase '{2}', mode '{3}'" -f
    $SessionId, $CheckpointId, $Phase, $run.mode)
Write-Host ("Checkpoint candidate output: {0}" -f $candidateDirectoryAbsolute)
Write-Host ("Checkpoint Product output:   {0}" -f $productDirectoryAbsolute)
Write-Host ""
foreach ($step in $steps) {
    Write-Host ("[{0}] {1}" -f $step.name, $step.command)
}

if (-not $Execute) {
    $run.completed_utc = [DateTime]::UtcNow.ToString("o")
    $run.duration_ms = [long]([DateTime]::UtcNow - $runStarted).TotalMilliseconds
    Write-SessionLedger $ledger $ledgerPath
    Write-Host ""
    Write-Host "Plan only: no recovery-wave step was executed. Pass -Execute to run it."
    Write-Host ("Session ledger: {0}" -f $ledgerPath)
    return
}

[void][System.IO.Directory]::CreateDirectory($checkpointRootAbsolute)
[void][System.IO.Directory]::CreateDirectory($logDirectory)
if (Test-Path -LiteralPath $metricsSummaryAbsolute -PathType Leaf) {
    Remove-Item -LiteralPath $metricsSummaryAbsolute -Force
}
Write-SessionLedger $ledger $ledgerPath
$failure = $null

Push-Location $repoRoot
try {
    for ($index = 0; $index -lt $steps.Count; $index++) {
        $step = $steps[$index]
        $safeName = $step.name -replace '[^A-Za-z0-9._-]', '_'
        $logPath = Join-Path $logDirectory ("{0:D2}-{1}.log" -f ($index + 1), $safeName)
        $step.log_path = $logPath
        $step.status = "running"
        $step.started_utc = [DateTime]::UtcNow.ToString("o")
        $stopwatch = [System.Diagnostics.Stopwatch]::StartNew()

        Write-Host ""
        Write-Host ("== {0}/{1}: {2} ==" -f ($index + 1), $steps.Count, $step.name) -ForegroundColor Cyan
        try {
            if ($step.kind -eq "process") {
                $result = Invoke-ProcessStep $step $logPath
            }
            else {
                $result = Invoke-InternalStep $step $logPath
            }
            $step.exit_code = [int]$result.ExitCode
            $step.output_tail = @(Get-OutputTail @($result.Lines))
            if ($step.exit_code -ne 0) {
                throw "Step '$($step.name)' exited $($step.exit_code)."
            }
            if ($step.name -eq "report-progress-metrics") {
                $currentMetricsSummary = Read-MetricsSummary $metricsSummaryAbsolute
                $run.metrics_summary = $currentMetricsSummary
                if ($Phase -eq "promotion-wave" -or $Phase -eq "final") {
                    Assert-MetricsBoundary `
                        $currentMetricsSummary $baselineRun.metrics_summary `
                        "the clean session baseline"
                    if ([string]$priorBoundaryRun.run_id -cne
                        [string]$baselineRun.run_id) {
                        Assert-MetricsBoundary `
                            $currentMetricsSummary $priorBoundaryRun.metrics_summary `
                            ("prior passed checkpoint '{0}'" -f
                                $priorBoundaryRun.checkpoint_id)
                    }
                }
            }
            $step.status = "passed"
        }
        catch {
            $step.status = "failed"
            $step.error = $_.Exception.Message
            if ($null -eq $step.exit_code -or [int]$step.exit_code -eq 0) {
                $step.exit_code = 1
            }
            $failure = $_
        }
        finally {
            $stopwatch.Stop()
            $step.duration_ms = [long]$stopwatch.ElapsedMilliseconds
            $step.completed_utc = [DateTime]::UtcNow.ToString("o")
        }

        if ($null -ne $failure) {
            for ($remaining = $index + 1; $remaining -lt $steps.Count; $remaining++) {
                $steps[$remaining].status = "skipped"
                $steps[$remaining].error = "Skipped after '$($step.name)' failed."
            }
            break
        }
    }
}
finally {
    try {
        $endGitSnapshot = Get-GitSnapshot
        $run.git_end_snapshot_captured = $true
        $run.git_end_commit_sha = $endGitSnapshot.Commit
        $run.end_worktree_state_sha256 =
            $endGitSnapshot.WorktreeStateSha256
        $run.end_worktree_dirty =
            (@($endGitSnapshot.WorktreeStatus).Count -ne 0)
        $run.end_worktree_status = @($endGitSnapshot.WorktreeStatus)

        if ($null -eq $failure) {
            $endGateSnapshot = Get-GateSemanticsSnapshot $gateToolPaths
            $run.gate_snapshot_end = $endGateSnapshot
            if ([string]$endGitSnapshot.Commit -cne
                [string]$gitSnapshot.Commit) {
                throw ("Git HEAD changed during recovery-wave execution " +
                    "(start {0}, end {1})." -f
                    $gitSnapshot.Commit, $endGitSnapshot.Commit)
            }
            if ([string]$endGitSnapshot.WorktreeStateSha256 -cne
                [string]$gitSnapshot.WorktreeStateSha256) {
                throw ("Git worktree/index state changed during recovery-wave " +
                    "execution; discard this checkpoint and rerun it.")
            }
            if ([string]$endGateSnapshot.gate_semantics_sha256 -cne
                [string]$gateSnapshot.gate_semantics_sha256 -or
                [string]$endGateSnapshot.execution_snapshot_sha256 -cne
                [string]$gateSnapshot.execution_snapshot_sha256) {
                throw ("Recovery gate/input semantics changed during checkpoint " +
                    "execution; discard this checkpoint and rerun it.")
            }
        }
    }
    catch {
        $run.end_boundary_error = $_.Exception.Message
        if ($null -eq $failure) {
            $failure = $_
        }
    }

    Pop-Location
    $run.completed_utc = [DateTime]::UtcNow.ToString("o")
    $run.duration_ms = [long]([DateTime]::UtcNow - $runStarted).TotalMilliseconds
    $run.status = if ($null -eq $failure) { "passed" } else { "failed" }
    Write-SessionLedger $ledger $ledgerPath
}

Write-Host ""
Write-Host ("Session ledger: {0}" -f $ledgerPath)
if ($null -ne $failure) {
    throw $failure
}
Write-Host ("Recovery wave phase '{0}' passed in {1:N1} seconds." -f
    $Phase, ([double]$run.duration_ms / 1000.0))
}
finally {
    Exit-SessionLock $sessionLock
}
