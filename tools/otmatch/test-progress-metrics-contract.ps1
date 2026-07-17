[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$matcherPath = (Resolve-Path (Join-Path $PSScriptRoot "match-functions.ps1")).Path
$metricsReporterPath = (Resolve-Path (Join-Path $PSScriptRoot "report-progress-metrics.ps1")).Path
$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$shellPath = (Get-Process -Id $PID).Path
$fixturePath = $shellPath
$contractParent = [System.IO.Path]::GetFullPath((Join-Path $repoRoot "a"))
$workPath = Join-Path $contractParent `
    ("otmatch-metrics-contract-" + [guid]::NewGuid().ToString("N"))
[void][System.IO.Directory]::CreateDirectory($workPath)
$externalSentinelRoot = ""
$junctionPath = ""

function Assert-True {
    param(
        [bool]$Condition,
        [string]$Message
    )

    if (-not $Condition) {
        throw $Message
    }
}

function Invoke-MetricsCase {
    param(
        [string]$Name,
        [string]$ManifestPath,
        [string]$ResultsPath,
        [string]$MetricsPath,
        [string]$MaskAuditPath,
        [int]$ExpectedExitCode,
        [string]$ExpectedOutput,
        [double]$RequireInstructionPercent = 0.0,
        [int]$ExpectedAcceptedCount = -1,
        [int64]$ExpectedAcceptedInstructions = -1,
        [int64]$ExpectedDenominatorInstructions = -1
    )

    $summaryPath = Join-Path $workPath ("{0}-summary.json" -f $Name)
    # Every invocation begins with an obsolete success artifact. The reporter
    # must remove it before validation so no failed run can leave stale proof.
    [System.IO.File]::WriteAllText($summaryPath, '{"stale":true}')
    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $output = & $shellPath -NoProfile -ExecutionPolicy Bypass `
            -File $metricsReporterPath `
            -ManifestPath $ManifestPath `
            -VerifierResultsPath $ResultsPath `
            -MaskAuditResultsPath $MaskAuditPath `
            -FunctionMetricsPath $MetricsPath `
            -RequireInstructionPercent $RequireInstructionPercent `
            -SummaryJsonPath $summaryPath 2>&1
        $exitCode = $LASTEXITCODE
    }
    finally {
        $ErrorActionPreference = $previousErrorActionPreference
    }
    $outputText = $output -join [Environment]::NewLine
    if ($exitCode -ne $ExpectedExitCode) {
        throw ("{0}: expected exit {1}, got {2}. Output: {3}" -f
            $Name, $ExpectedExitCode, $exitCode, $outputText)
    }
    if ($outputText -notmatch [regex]::Escape($ExpectedOutput)) {
        throw ("{0}: output did not contain '{1}'. Output: {2}" -f
            $Name, $ExpectedOutput, $outputText)
    }

    if ($ExpectedExitCode -eq 0) {
        if (-not (Test-Path -LiteralPath $summaryPath -PathType Leaf)) {
            throw "${Name}: successful metrics run did not write its JSON summary."
        }
        $summary = Get-Content -LiteralPath $summaryPath -Raw | ConvertFrom-Json
        if ([int]$summary.schema_version -ne 1) {
            throw "${Name}: metrics summary has the wrong schema."
        }
        $identities = @($summary.strict.accepted_identities)
        if ([uint64]$summary.strict.accepted_identity_count -ne
            [uint64]$identities.Count) {
            throw "${Name}: metrics summary identity count is inconsistent."
        }
        if ([string]$summary.strict.accepted_identity_sha256 -notmatch
            '^[0-9a-f]{64}$' -or
            [string]$summary.denominator.identity_sha256 -notmatch
            '^[0-9a-f]{64}$' -or
            [string]$summary.inputs.manifest.identity_universe_sha256 -notmatch
            '^[0-9a-f]{64}$') {
            throw "${Name}: metrics summary is missing identity fingerprints."
        }
        if ([int]$summary.inputs.manifest.identity_count -ne 2) {
            throw "${Name}: metrics summary has the wrong manifest identity universe."
        }
        $expectedInputHashes = @{
            manifest = (Get-FileHash -LiteralPath $ManifestPath -Algorithm SHA256).Hash.ToLowerInvariant()
            verifier_results = (Get-FileHash -LiteralPath $ResultsPath -Algorithm SHA256).Hash.ToLowerInvariant()
            mask_audit_results = (Get-FileHash -LiteralPath $MaskAuditPath -Algorithm SHA256).Hash.ToLowerInvariant()
        }
        foreach ($inputName in $expectedInputHashes.Keys) {
            if ([string]$summary.inputs.$inputName.sha256 -cne
                [string]$expectedInputHashes[$inputName]) {
                throw "${Name}: metrics summary did not bind the parsed '$inputName' bytes."
            }
        }
        $expectedMetricsHash =
            (Get-FileHash -LiteralPath $MetricsPath -Algorithm SHA256).Hash.ToLowerInvariant()
        if ([string]@($summary.inputs.function_metrics)[0].sha256 -cne
            $expectedMetricsHash) {
            throw "${Name}: metrics summary did not bind the parsed function metrics bytes."
        }
        if ($ExpectedAcceptedCount -ge 0 -and
            [int]$summary.strict.accepted_identity_count -ne $ExpectedAcceptedCount) {
            throw "${Name}: unexpected strict accepted identity count."
        }
        if ($ExpectedAcceptedInstructions -ge 0 -and
            [int64]$summary.strict.accepted_instructions -ne
            $ExpectedAcceptedInstructions) {
            throw "${Name}: unexpected strict accepted instruction count."
        }
        if ($ExpectedDenominatorInstructions -ge 0 -and
            [int64]$summary.denominator.instruction_count -ne
            $ExpectedDenominatorInstructions) {
            throw "${Name}: unexpected instruction denominator."
        }
    }
    elseif (Test-Path -LiteralPath $summaryPath -PathType Leaf) {
        throw "${Name}: failed metrics run left a success summary."
    }

    Write-Host ("PASS {0}: exit={1}" -f $Name, $exitCode)
}

function Export-MutatedResults {
    param(
        [string]$SourcePath,
        [string]$DestinationPath,
        [scriptblock]$Mutation
    )

    $rows = @(Import-Csv -LiteralPath $SourcePath)
    & $Mutation $rows
    $rows | Export-Csv -LiteralPath $DestinationPath -NoTypeInformation -Encoding UTF8
}

try {
    $candidatePath = Join-Path $workPath "candidate.exe"
    $mapPath = Join-Path $workPath "candidate.map"
    $manifestPath = Join-Path $workPath "manifest.csv"
    $resultsPath = Join-Path $workPath "results.csv"
    $metricsPath = Join-Path $workPath "metrics.csv"
    $maskAuditPath = Join-Path $workPath "mask-audit.csv"
    [System.IO.File]::Copy($fixturePath, $candidatePath)
    [System.IO.File]::WriteAllText($mapPath, "self-contained candidate map fixture")

    @(
        [pscustomobject][ordered]@{
            name = "masked_probe"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00000002"
            size = "0x00000002"
            candidate_va = ""
            candidate_rva = "0x00000002"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = ""
            expected_status = "match"
            implementation_kind = "cpp"
            mask = "0"
            notes = "Metrics contract masked probe."
        }
        [pscustomobject][ordered]@{
            name = "maskless_probe"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00000004"
            size = "0x00000001"
            candidate_va = ""
            candidate_rva = "0x00000004"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = ""
            expected_status = "match"
            implementation_kind = "cpp"
            mask = ""
            notes = "Metrics contract raw probe."
        }
    ) | Export-Csv -LiteralPath $manifestPath -NoTypeInformation -Encoding UTF8

    @(
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"
            name = "FUN_00000002"
            original_va = "0x00000002"
            original_rva = "0x00000002"
            size = "0x00000002"
            instruction_count = "2"
            body_bytes = "2"
            block = ".text"
            notes = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"
            name = "FUN_00000004"
            original_va = "0x00000004"
            original_rva = "0x00000004"
            size = "0x00000001"
            instruction_count = "1"
            body_bytes = "1"
            block = ".text"
            notes = ""
        }
    ) | Export-Csv -LiteralPath $metricsPath -NoTypeInformation -Encoding UTF8

    @(
        [pscustomobject][ordered]@{
            name = "masked_probe"
            program = "Oregon32.exe"
            original_rva = "0x00000002"
            function_size = "2"
            expected_status = "match"
            implementation_kind = "cpp"
            mask = "0"
            range_start = "0"
            range_end = "0"
            range_length = "1"
            classification = "full_known_address_operand"
            issue = ""
            validated_bytes = "1"
            partial_known_bytes = "0"
            unexplained_bytes = "0"
            operand_count = "1"
            operand_kinds = "highlow"
            operand_ranges = "0-0:highlow"
            full_function_mask = "False"
            notes = "Synthetic original-image shape result."
        }
    ) | Export-Csv -LiteralPath $maskAuditPath -NoTypeInformation -Encoding UTF8

    $matcherOutput = & $shellPath -NoProfile -ExecutionPolicy Bypass `
        -File $matcherPath `
        -ManifestPath $manifestPath `
        -OriginalPath $fixturePath `
        -CandidatePath $candidatePath `
        -CandidateMapPath $mapPath `
        -ResultsCsvPath $resultsPath `
        -SummaryOnly 2>&1
    if ($LASTEXITCODE -ne 0) {
        throw "Fixture matcher failed: $($matcherOutput -join [Environment]::NewLine)"
    }

    $externalSentinelRoot = Join-Path ([System.IO.Path]::GetTempPath()) `
        ("otmatch-metrics-sentinel-" + [guid]::NewGuid().ToString("N"))
    [void][System.IO.Directory]::CreateDirectory($externalSentinelRoot)
    $externalSentinelPath =
        Join-Path $externalSentinelRoot "stale-summary.json"
    [System.IO.File]::WriteAllText(
        $externalSentinelPath, '{"external_sentinel":true}')
    $junctionPath = Join-Path $workPath "reparse-output"
    [void](New-Item -ItemType Junction -Path $junctionPath `
        -Target $externalSentinelRoot -Force)
    $reparseSummaryPath = Join-Path $junctionPath "stale-summary.json"
    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $reparseOutput = & $shellPath -NoProfile -ExecutionPolicy Bypass `
            -File $metricsReporterPath `
            -ManifestPath $manifestPath `
            -VerifierResultsPath $resultsPath `
            -MaskAuditResultsPath $maskAuditPath `
            -FunctionMetricsPath $metricsPath `
            -SummaryJsonPath $reparseSummaryPath 2>&1
        $reparseExitCode = $LASTEXITCODE
    }
    finally {
        $ErrorActionPreference = $previousErrorActionPreference
    }
    Assert-True ($reparseExitCode -ne 0 -and
        ($reparseOutput -join [Environment]::NewLine) -match
        'reparse-point ancestor') `
        "Metrics reporter did not reject a reparse-point summary ancestor."
    Assert-True ((Get-Content -LiteralPath $externalSentinelPath -Raw) -ceq
        '{"external_sentinel":true}') `
        "Metrics reporter deleted or rewrote an external reparse target."
    [System.IO.Directory]::Delete($junctionPath)
    $junctionPath = ""

    Invoke-MetricsCase -Name "fresh-contract" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 0 -ExpectedOutput "Matched EXE C++ rows outside the Product graph: 2" `
        -ExpectedAcceptedCount 0 -ExpectedAcceptedInstructions 0 `
        -ExpectedDenominatorInstructions 3

    $thresholdResultsPath = Join-Path $workPath "threshold-results.csv"
    Export-MutatedResults $resultsPath $thresholdResultsPath {
        param($rows)
        foreach ($row in $rows) {
            $row.candidate_object = "src_otwin_app_general_helpers.obj"
        }
    }
    Invoke-MetricsCase -Name "instruction-threshold-pass" `
        -ManifestPath $manifestPath -ResultsPath $thresholdResultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -RequireInstructionPercent 100 `
        -ExpectedExitCode 0 -ExpectedOutput "Required instruction threshold passed" `
        -ExpectedAcceptedCount 2 -ExpectedAcceptedInstructions 3 `
        -ExpectedDenominatorInstructions 3

    $partialThresholdResultsPath = Join-Path $workPath "partial-threshold-results.csv"
    Export-MutatedResults $thresholdResultsPath $partialThresholdResultsPath {
        param($rows)
        $rows[1].status = "mismatch"
        $rows[1].actual_status = "mismatch"
        $rows[1].verification_status = "regression"
        $rows[1].raw_match = "False"
    }
    Invoke-MetricsCase -Name "instruction-threshold-fail" `
        -ManifestPath $manifestPath -ResultsPath $partialThresholdResultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -RequireInstructionPercent 100 `
        -ExpectedExitCode 1 -ExpectedOutput "below the required 100.0000%"

    $casePath = Join-Path $workPath "obsolete-schema-results.csv"
    Export-MutatedResults $resultsPath $casePath { param($rows) $rows[0].result_schema_version = "2" }
    Invoke-MetricsCase -Name "obsolete-verifier-schema" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "expected 3"

    $casePath = Join-Path $workPath "stale-manifest-results.csv"
    Export-MutatedResults $resultsPath $casePath { param($rows) $rows[0].manifest_sha256 = ("0" * 64) }
    Invoke-MetricsCase -Name "stale-manifest-hash" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "manifest SHA-256 changed"

    $casePath = Join-Path $workPath "changed-mask-results.csv"
    Export-MutatedResults $resultsPath $casePath { param($rows) $rows[0].mask = "1" }
    Invoke-MetricsCase -Name "exact-mask-metadata" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "mask text does not exactly match"

    $casePath = Join-Path $workPath "changed-locator-results.csv"
    Export-MutatedResults $resultsPath $casePath { param($rows) $rows[0].candidate_locator = "2" }
    Invoke-MetricsCase -Name "exact-locator-metadata" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "candidate_locator does not exactly match"

    $casePath = Join-Path $workPath "impossible-raw-results.csv"
    Export-MutatedResults $resultsPath $casePath { param($rows) $rows[1].raw_match = "False" }
    Invoke-MetricsCase -Name "impossible-maskless-match" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "impossible maskless match"

    $casePath = Join-Path $workPath "raw-mismatch-without-import-diagnostic.csv"
    Export-MutatedResults $resultsPath $casePath {
        param($rows)
        $rows[0].status = "mismatch"
        $rows[0].actual_status = "mismatch"
        $rows[0].verification_status = "regression"
    }
    Invoke-MetricsCase -Name "raw-mismatch-without-import-diagnostic" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "raw_match=true but actual_status='mismatch'"

    $casePath = Join-Path $workPath "masked-import-identity-mismatch.csv"
    Export-MutatedResults $resultsPath $casePath {
        param($rows)
        $rows[0].status = "mismatch"
        $rows[0].actual_status = "mismatch"
        $rows[0].verification_status = "regression"
        $rows[0].masked_import_identity_error = `
            "Masked import identity mismatch at function offset 0x00000000: synthetic contract probe."
    }
    Invoke-MetricsCase -Name "masked-import-identity-mismatch" `
        -ManifestPath $manifestPath -ResultsPath $casePath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 0 -ExpectedOutput "Actual verifier status: match=1, mismatch=1, error=0"

    $oversizedMetricsPath = Join-Path $workPath "oversized-metrics.csv"
    $oversizedMetrics = @(Import-Csv -LiteralPath $metricsPath)
    $oversizedMetrics[1].size = "2"
    $oversizedMetrics[1].body_bytes = "2"
    $oversizedMetrics | Export-Csv -LiteralPath $oversizedMetricsPath -NoTypeInformation -Encoding UTF8
    Invoke-MetricsCase -Name "whole-function-range-guard" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $oversizedMetricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "whole-function coverage cannot be credited"

    $changedAuditPath = Join-Path $workPath "changed-mask-audit.csv"
    $changedAudit = @(Import-Csv -LiteralPath $maskAuditPath)
    $changedAudit[0].mask = "1"
    $changedAudit | Export-Csv -LiteralPath $changedAuditPath -NoTypeInformation -Encoding UTF8
    Invoke-MetricsCase -Name "exact-audit-mask" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $changedAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "Mask-audit mask does not exactly match"

    $changedAuditPath = Join-Path $workPath "changed-classification-audit.csv"
    $changedAudit = @(Import-Csv -LiteralPath $maskAuditPath)
    $changedAudit[0].classification = "partial_known_operand"
    $changedAudit | Export-Csv -LiteralPath $changedAuditPath -NoTypeInformation -Encoding UTF8
    Invoke-MetricsCase -Name "audit-classification-consistency" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $changedAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "classification 'partial_known_operand' is inconsistent"

    [System.IO.File]::WriteAllText($mapPath, "changed candidate map fixture")
    Invoke-MetricsCase -Name "stale-candidate-map" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "candidate map SHA-256 changed"
    [System.IO.File]::WriteAllText($mapPath, "self-contained candidate map fixture")

    $candidateBytes = [System.IO.File]::ReadAllBytes($candidatePath)
    $candidateBytes[$candidateBytes.Length - 1] = $candidateBytes[$candidateBytes.Length - 1] -bxor 1
    [System.IO.File]::WriteAllBytes($candidatePath, $candidateBytes)
    Invoke-MetricsCase -Name "stale-candidate-image" `
        -ManifestPath $manifestPath -ResultsPath $resultsPath `
        -MetricsPath $metricsPath -MaskAuditPath $maskAuditPath `
        -ExpectedExitCode 1 -ExpectedOutput "candidate PE SHA-256 changed"

    Write-Host "Progress metrics verification contract: PASS"
}
finally {
    if (-not [string]::IsNullOrWhiteSpace($junctionPath) -and
        (Test-Path -LiteralPath $junctionPath)) {
        [System.IO.Directory]::Delete($junctionPath)
    }
    if (Test-Path -LiteralPath $workPath -PathType Container) {
        $resolvedWorkPath = (Resolve-Path -LiteralPath $workPath).Path
        $contractPrefix = $contractParent.TrimEnd('\', '/') +
            [System.IO.Path]::DirectorySeparatorChar
        if (-not $resolvedWorkPath.StartsWith(
                $contractPrefix,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            throw "Refusing to clean unexpected metrics-contract path '$resolvedWorkPath'."
        }
        Remove-Item -LiteralPath $workPath -Recurse -Force
    }
    if (-not [string]::IsNullOrWhiteSpace($externalSentinelRoot) -and
        (Test-Path -LiteralPath $externalSentinelRoot -PathType Container)) {
        $resolvedSentinelRoot =
            (Resolve-Path -LiteralPath $externalSentinelRoot).Path
        $tempPrefix = [System.IO.Path]::GetFullPath(
            [System.IO.Path]::GetTempPath()).TrimEnd('\', '/') +
            [System.IO.Path]::DirectorySeparatorChar
        if (-not $resolvedSentinelRoot.StartsWith(
                $tempPrefix,
                [System.StringComparison]::OrdinalIgnoreCase)) {
            throw "Refusing to clean unexpected sentinel path '$resolvedSentinelRoot'."
        }
        Remove-Item -LiteralPath $externalSentinelRoot -Recurse -Force
    }
}
