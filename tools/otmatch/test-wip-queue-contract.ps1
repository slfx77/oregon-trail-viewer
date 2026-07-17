[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$scannerPath = (Resolve-Path (Join-Path $PSScriptRoot "scan-wip-residuals.ps1")).Path
$shellPath = (Get-Process -Id $PID).Path
$contractId = [guid]::NewGuid().ToString("N")
$workPath = Join-Path ([System.IO.Path]::GetTempPath()) (
    "otmatch-wip-queue-contract-" + $contractId)
$outputRoot = Join-Path $repoRoot (Join-Path "a" ("otmatch-wip-queue-contract-" + $contractId))
$unsafeOutput = Join-Path $repoRoot (
    "docs\otmatch-wip-queue-contract-unsafe-" + $contractId)
$junctionPath = ""
[void][System.IO.Directory]::CreateDirectory($workPath)

function Set-U16([byte[]]$Bytes, [int]$Offset, [uint16]$Value) {
    $Bytes[$Offset] = [byte]($Value -band 0xff)
    $Bytes[$Offset + 1] = [byte](($Value -shr 8) -band 0xff)
}

function Set-U32([byte[]]$Bytes, [int]$Offset, [uint32]$Value) {
    $Bytes[$Offset] = [byte]($Value -band 0xff)
    $Bytes[$Offset + 1] = [byte](($Value -shr 8) -band 0xff)
    $Bytes[$Offset + 2] = [byte](($Value -shr 16) -band 0xff)
    $Bytes[$Offset + 3] = [byte](($Value -shr 24) -band 0xff)
}

function New-TestPe([string]$Path, [hashtable]$Payloads) {
    $bytes = New-Object byte[] 0x600
    $bytes[0] = 0x4d
    $bytes[1] = 0x5a
    Set-U32 $bytes 0x3c 0x80

    $bytes[0x80] = 0x50
    $bytes[0x81] = 0x45
    Set-U16 $bytes 0x84 0x014c
    Set-U16 $bytes 0x86 1
    Set-U16 $bytes 0x94 0x00e0

    $optionalHeader = 0x98
    Set-U16 $bytes $optionalHeader 0x010b
    Set-U32 $bytes ($optionalHeader + 28) 0x00400000

    $section = $optionalHeader + 0xe0
    $sectionName = [System.Text.Encoding]::ASCII.GetBytes(".text")
    [System.Array]::Copy($sectionName, 0, $bytes, $section, $sectionName.Length)
    Set-U32 $bytes ($section + 8) 0x00000400
    Set-U32 $bytes ($section + 12) 0x00001000
    Set-U32 $bytes ($section + 16) 0x00000400
    Set-U32 $bytes ($section + 20) 0x00000200

    foreach ($entry in $Payloads.GetEnumerator()) {
        $rva = [uint32]$entry.Key
        $payload = [byte[]]$entry.Value
        $rawOffset = 0x200 + [int]($rva - 0x1000)
        [System.Array]::Copy($payload, 0, $bytes, $rawOffset, $payload.Length)
    }

    [System.IO.File]::WriteAllBytes($Path, $bytes)
}

function Assert-Equal($Actual, $Expected, [string]$Context) {
    if ([string]$Actual -cne [string]$Expected) {
        throw "$Context expected '$Expected', got '$Actual'."
    }
}

function Assert-True([bool]$Condition, [string]$Context) {
    if (-not $Condition) {
        throw "$Context"
    }
}

function Get-FileSha256([string]$Path) {
    return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).Hash.ToLowerInvariant()
}

function Get-ByteArraySha256([byte[]]$Bytes) {
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return [System.BitConverter]::ToString($sha.ComputeHash($Bytes)).Replace(
            "-", "").ToLowerInvariant()
    } finally {
        $sha.Dispose()
    }
}

function Get-TextSha256([string[]]$Lines) {
    $text = ($Lines -join "`n") + "`n"
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return [System.BitConverter]::ToString(
            $sha.ComputeHash([System.Text.Encoding]::UTF8.GetBytes($text))).Replace(
                "-", "").ToLowerInvariant()
    } finally {
        $sha.Dispose()
    }
}

function Invoke-ScannerCase(
    [string]$Name,
    [string]$CaseManifestPath,
    [string]$CaseMetricsPath,
    [string]$CaseOutputPath,
    [int]$ExpectedExitCode,
    [string]$ExpectedOutput,
    [string]$CaseCandidatePath = "",
    [string]$CaseVerifierPath = "",
    [string]$CaseProgressSummaryPath = "",
    [string]$CaseFrozenPath = "",
    [int]$CasePortfolioTargetInstructions = 0,
    [switch]$CaseAllowPortfolioShortfall,
    [double]$CaseCheckpointStepPercent = 5.0,
    [double]$CasePortfolioMultiplier = 1.5,
    [switch]$CaseAllowNonstandardPortfolioPolicy) {

    if ([string]::IsNullOrWhiteSpace($CaseVerifierPath)) {
        $CaseVerifierPath = $verifierPath
    }
    if ([string]::IsNullOrWhiteSpace($CaseCandidatePath)) {
        $CaseCandidatePath = $candidatePath
    }
    if ([string]::IsNullOrWhiteSpace($CaseFrozenPath)) {
        $CaseFrozenPath = $frozenPath
    }
    if ([string]::IsNullOrWhiteSpace($CaseProgressSummaryPath)) {
        $CaseProgressSummaryPath = $progressSummaryPath
    }

    $arguments = @(
        "-NoProfile", "-ExecutionPolicy", "Bypass",
        "-File", $scannerPath,
        "-ManifestPath", $CaseManifestPath,
        "-OriginalPath", $originalPath,
        "-OriginalDllPath", $originalPath,
        "-CandidatePath", $CaseCandidatePath,
        "-CandidateMapPath", $mapPath,
        "-OutputDirectory", $CaseOutputPath,
        "-FunctionMetricsPath", $CaseMetricsPath,
        "-VerifierResultsPath", $CaseVerifierPath,
        "-ProgressMetricsSummaryPath", $CaseProgressSummaryPath,
        "-ExeProductSourceManifestPath", $productSourcesPath,
        "-FrozenWipPath", $CaseFrozenPath,
        "-CheckpointStepPercent", $CaseCheckpointStepPercent.ToString(
            "0.################",
            [System.Globalization.CultureInfo]::InvariantCulture),
        "-PortfolioMultiplier", $CasePortfolioMultiplier.ToString(
            "0.################",
            [System.Globalization.CultureInfo]::InvariantCulture),
        "-Top", "10")
    if ($CasePortfolioTargetInstructions -gt 0) {
        $arguments += @(
            "-PortfolioTargetInstructions",
            [string]$CasePortfolioTargetInstructions)
    }
    if ($CaseAllowPortfolioShortfall) {
        $arguments += "-AllowPortfolioShortfall"
    }
    if ($CaseAllowNonstandardPortfolioPolicy) {
        $arguments += "-AllowNonstandardPortfolioPolicy"
    }

    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = "Continue"
    try {
        $output = & $shellPath @arguments 2>&1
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

    Write-Host ("PASS {0}: exit={1}" -f $Name, $exitCode)
}

try {
    $originalPath = Join-Path $workPath "original.exe"
    $candidatePath = Join-Path $workPath "candidate.exe"
    $mapPath = Join-Path $workPath "candidate.map"
    $manifestPath = Join-Path $workPath "manifest.csv"
    $metricsPath = Join-Path $workPath "metrics.csv"
    $verifierPath = Join-Path $workPath "verifier.csv"
    $maskAuditPath = Join-Path $workPath "mask-audit.csv"
    $progressSummaryPath = Join-Path $workPath "progress-metrics-summary.json"
    $productSourcesPath = Join-Path $workPath "product-sources.txt"
    $frozenPath = Join-Path $workPath "frozen.csv"
    $frozenEvidencePath = Join-Path $workPath "frozen-evidence.md"
    $frozenSourcePath = Join-Path $workPath "frozen-source.cpp"
    $outputPath = Join-Path $outputRoot "output"

    New-TestPe $originalPath @{
        0x1000 = [byte[]](10, 20, 30, 40)
        0x1010 = [byte[]](1, 2, 3, 4)
        0x1020 = [byte[]](5, 6, 7, 8)
        0x1030 = [byte[]](9, 10, 11, 12)
        0x1040 = [byte[]](1, 1, 1, 1)
    }
    New-TestPe $candidatePath @{
        0x1000 = [byte[]](11, 99, 30, 40)
        0x1010 = [byte[]](1, 9, 8, 4)
        0x1020 = [byte[]](5, 6, 7, 9)
        0x1030 = [byte[]](9, 10, 11, 12)
        0x1040 = [byte[]](2, 2, 2, 2)
    }
    [System.IO.File]::WriteAllText($mapPath, " Preferred load address is 00400000")

    $manifest = @(
        [pscustomobject][ordered]@{
            name = "OtHighYieldTiny"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00001000"
            size = "0x00000004"
            candidate_va = ""
            candidate_rva = "0x00001000"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = "src_otwin_app_general_helpers.obj"
            expected_status = "wip"
            implementation_kind = "cpp"
            mask = "1"
            notes = "A tiny normalized residual with high instruction yield."
        }
        [pscustomobject][ordered]@{
            name = "OtMediumNear"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00001010"
            size = "0x00000004"
            candidate_va = ""
            candidate_rva = "0x00001010"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = "src_otwin_app_general_helpers.obj"
            expected_status = "wip"
            implementation_kind = "cpp"
            mask = ""
            notes = "A second portfolio target."
        }
        [pscustomobject][ordered]@{
            name = "OtFrozenResidual"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00001020"
            size = "0x00000004"
            candidate_va = ""
            candidate_rva = "0x00001020"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = "src_otwin_app_general_helpers.obj"
            expected_status = "wip"
            implementation_kind = "cpp"
            mask = ""
            notes = "A bound strict residual must not enter the portfolio."
        }
        [pscustomobject][ordered]@{
            name = "OtAcceptedBaseline"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00001030"
            size = "0x00000004"
            candidate_va = ""
            candidate_rva = "0x00001030"
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = "src_otwin_app_general_helpers.obj"
            expected_status = "match"
            implementation_kind = "cpp"
            mask = ""
            notes = "WIP semantic conversion wording must not select a match row."
        }
        [pscustomobject][ordered]@{
            name = "OtBroadFallback"
            program = "Oregon32.exe"
            original_va = ""
            original_rva = "0x00001040"
            size = "0x00000004"
            candidate_va = ""
            candidate_rva = ""
            candidate_symbol = ""
            candidate_dll = ""
            candidate_object = ""
            expected_status = "wip"
            implementation_kind = "cpp"
            mask = ""
            notes = "A lower-confidence fallback."
        }
    )
    $manifest | Export-Csv -LiteralPath $manifestPath -NoTypeInformation -Encoding UTF8

    @(
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; name = "FUN_00401000"
            original_va = "0x00401000"; original_rva = "0x00001000"
            size = "0x4"; instruction_count = "60"; body_bytes = "4"
            block = ".text"; notes = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; name = "FUN_00401010"
            original_va = "0x00401010"; original_rva = "0x00001010"
            size = "0x4"; instruction_count = "40"; body_bytes = "4"
            block = ".text"; notes = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; name = "FUN_00401020"
            original_va = "0x00401020"; original_rva = "0x00001020"
            size = "0x4"; instruction_count = "300"; body_bytes = "4"
            block = ".text"; notes = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; name = "FUN_00401030"
            original_va = "0x00401030"; original_rva = "0x00001030"
            size = "0x4"; instruction_count = "500"; body_bytes = "4"
            block = ".text"; notes = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; name = "FUN_00401040"
            original_va = "0x00401040"; original_rva = "0x00001040"
            size = "0x4"; instruction_count = "100"; body_bytes = "4"
            block = ".text"; notes = ""
        }
    ) | Export-Csv -LiteralPath $metricsPath -NoTypeInformation -Encoding UTF8

    [System.IO.File]::WriteAllLines(
        $productSourcesPath,
        [string[]]@("src/otwin/app/general_helpers.cpp"))

    [System.IO.File]::WriteAllText(
        $frozenEvidencePath,
        "Eight meaningful synthetic variants reached the same strict residual.`n")
    [System.IO.File]::WriteAllText(
        $frozenSourcePath,
        "int OtFrozenResidual() { return 1; }`n")

    $manifestSha = Get-FileSha256 $manifestPath
    $originalSha = Get-FileSha256 $originalPath
    $candidateSha = Get-FileSha256 $candidatePath
    $mapSha = Get-FileSha256 $mapPath
    $frozenEvidenceSha = Get-FileSha256 $frozenEvidencePath
    $frozenSourceSha = Get-FileSha256 $frozenSourcePath
    $candidateFunctionHashes = @{
        "OtHighYieldTiny" = Get-ByteArraySha256 ([byte[]](11, 0, 30, 40))
        "OtMediumNear" = Get-ByteArraySha256 ([byte[]](1, 9, 8, 4))
        "OtFrozenResidual" = Get-ByteArraySha256 ([byte[]](5, 6, 7, 9))
        "OtAcceptedBaseline" = Get-ByteArraySha256 ([byte[]](9, 10, 11, 12))
        "OtBroadFallback" = Get-ByteArraySha256 ([byte[]](2, 2, 2, 2))
    }

    @(
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; original_rva = "0x00001000"
            name = "OtHighYieldTiny"; frozen = "false"
            freeze_date = ""
            confidence = "0.90"; effort = "1"
            evidence_path = ""; evidence_sha256 = ""
            source_path = ""; source_sha256 = ""
            meaningful_variant_count = ""; residual_kind = ""
            hard_diff_count = ""; compared_bytes = ""
            baseline_original_sha256 = ""; baseline_candidate_sha256 = ""
            baseline_candidate_function_sha256 = ""
            diagnostic_note = ""
            reason = ""; revisit_condition = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; original_rva = "0x00001010"
            name = "OtMediumNear"; frozen = "false"
            freeze_date = ""
            confidence = "0.80"; effort = "1"
            evidence_path = ""; evidence_sha256 = ""
            source_path = ""; source_sha256 = ""
            meaningful_variant_count = ""; residual_kind = ""
            hard_diff_count = ""; compared_bytes = ""
            baseline_original_sha256 = ""; baseline_candidate_sha256 = ""
            baseline_candidate_function_sha256 = ""
            diagnostic_note = ""
            reason = ""; revisit_condition = ""
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; original_rva = "0x00001020"
            name = "OtFrozenResidual"; frozen = "true"
            freeze_date = "2026-07-16"
            confidence = "0.99"; effort = "1"
            evidence_path = $frozenEvidencePath
            evidence_sha256 = $frozenEvidenceSha
            source_path = $frozenSourcePath
            source_sha256 = $frozenSourceSha
            meaningful_variant_count = "8"
            residual_kind = "strict-linked"
            hard_diff_count = "1"; compared_bytes = "4"
            baseline_original_sha256 = $originalSha
            baseline_candidate_sha256 = $candidateSha
            baseline_candidate_function_sha256 = $candidateFunctionHashes["OtFrozenResidual"]
            diagnostic_note = "Bound synthetic strict-linked residual."
            reason = "Synthetic allocator plateau."
            revisit_condition = "New type evidence."
        }
        [pscustomobject][ordered]@{
            program = "Oregon32.exe"; original_rva = "0x00001040"
            name = "OtBroadFallback"; frozen = "false"
            freeze_date = ""
            confidence = "0.10"; effort = "5"
            evidence_path = ""; evidence_sha256 = ""
            source_path = ""; source_sha256 = ""
            meaningful_variant_count = ""; residual_kind = ""
            hard_diff_count = ""; compared_bytes = ""
            baseline_original_sha256 = ""; baseline_candidate_sha256 = ""
            baseline_candidate_function_sha256 = ""
            diagnostic_note = ""
            reason = ""; revisit_condition = ""
        }
    ) | Export-Csv -LiteralPath $frozenPath -NoTypeInformation -Encoding UTF8

    $verifierRows = @(
        [pscustomobject][ordered]@{
            result_schema_version = "3"; manifest_sha256 = $manifestSha
            name = "OtHighYieldTiny"; program = "Oregon32.exe"
            original_rva = "0x00001000"; expected_status = "wip"
            actual_status = "mismatch"; status = "mismatch"
            verification_status = "allowed_wip"; promotion_ready = "False"
            candidate_object = "src_otwin_app_general_helpers.obj"
            first_diff = "0x00000000"; error_message = ""
            masked_import_identity_error = ""; raw_match = "False"
        }
        [pscustomobject][ordered]@{
            result_schema_version = "3"; manifest_sha256 = $manifestSha
            name = "OtMediumNear"; program = "Oregon32.exe"
            original_rva = "0x00001010"; expected_status = "wip"
            actual_status = "mismatch"; status = "mismatch"
            verification_status = "allowed_wip"; promotion_ready = "False"
            candidate_object = "src_otwin_app_general_helpers.obj"
            first_diff = "0x00000001"; error_message = ""
            masked_import_identity_error = ""; raw_match = "False"
        }
        [pscustomobject][ordered]@{
            result_schema_version = "3"; manifest_sha256 = $manifestSha
            name = "OtFrozenResidual"; program = "Oregon32.exe"
            original_rva = "0x00001020"; expected_status = "wip"
            actual_status = "mismatch"; status = "mismatch"
            verification_status = "allowed_wip"; promotion_ready = "False"
            candidate_object = "src_otwin_app_general_helpers.obj"
            first_diff = "0x00000003"; error_message = ""
            masked_import_identity_error = ""; raw_match = "False"
        }
        [pscustomobject][ordered]@{
            result_schema_version = "3"; manifest_sha256 = $manifestSha
            name = "OtAcceptedBaseline"; program = "Oregon32.exe"
            original_rva = "0x00001030"; expected_status = "match"
            actual_status = "match"; status = "match"
            verification_status = "pass"; promotion_ready = "False"
            candidate_object = "src_otwin_app_general_helpers.obj"
            first_diff = ""; error_message = ""
            masked_import_identity_error = ""; raw_match = "True"
        }
        [pscustomobject][ordered]@{
            result_schema_version = "3"; manifest_sha256 = $manifestSha
            name = "OtBroadFallback"; program = "Oregon32.exe"
            original_rva = "0x00001040"; expected_status = "wip"
            actual_status = "mismatch"; status = "mismatch"
            verification_status = "allowed_wip"; promotion_ready = "False"
            candidate_object = ""; first_diff = "0x00000000"
            error_message = ""; masked_import_identity_error = ""
            raw_match = "False"
        }
    )
    foreach ($verifierRow in $verifierRows) {
        $matchingManifestRow = $manifest | Where-Object {
            $_.name -ceq $verifierRow.name
        } | Select-Object -First 1
        $verifierRow | Add-Member -NotePropertyName manifest_path -NotePropertyValue $manifestPath
        $verifierRow | Add-Member -NotePropertyName original_path -NotePropertyValue $originalPath
        $verifierRow | Add-Member -NotePropertyName original_file_sha256 -NotePropertyValue $originalSha
        $verifierRow | Add-Member -NotePropertyName candidate_path -NotePropertyValue $candidatePath
        $verifierRow | Add-Member -NotePropertyName candidate_file_sha256 -NotePropertyValue $candidateSha
        $verifierRow | Add-Member -NotePropertyName candidate_map_path -NotePropertyValue $mapPath
        $verifierRow | Add-Member -NotePropertyName candidate_map_sha256 -NotePropertyValue $mapSha
        $verifierRow | Add-Member -NotePropertyName candidate_symbol `
            -NotePropertyValue ([string]$matchingManifestRow.candidate_symbol)
        $verifierRow | Add-Member -NotePropertyName candidate_object_qualifier `
            -NotePropertyValue ([string]$matchingManifestRow.candidate_object)
        $resolvedCandidateRva = if ([string]::IsNullOrWhiteSpace(
                [string]$matchingManifestRow.candidate_rva)) {
            [string]$matchingManifestRow.original_rva
        } else {
            [string]$matchingManifestRow.candidate_rva
        }
        $verifierRow | Add-Member -NotePropertyName candidate_rva `
            -NotePropertyValue $resolvedCandidateRva
        $verifierRow | Add-Member -NotePropertyName candidate_sha256 `
            -NotePropertyValue $candidateFunctionHashes[$verifierRow.name]
    }
    $verifierRows | Export-Csv -LiteralPath $verifierPath -NoTypeInformation -Encoding UTF8

    [System.IO.File]::WriteAllText($maskAuditPath, "synthetic mask audit evidence`n")
    $manifestIdentities = [string[]]@(
        "oregon32.exe|0x1000",
        "oregon32.exe|0x1010",
        "oregon32.exe|0x1020",
        "oregon32.exe|0x1030",
        "oregon32.exe|0x1040")
    $denominatorLines = [string[]]@(
        "oregon32.exe|0x1000|instructions=60|body_bytes=4|size=4",
        "oregon32.exe|0x1010|instructions=40|body_bytes=4|size=4",
        "oregon32.exe|0x1020|instructions=300|body_bytes=4|size=4",
        "oregon32.exe|0x1030|instructions=500|body_bytes=4|size=4",
        "oregon32.exe|0x1040|instructions=100|body_bytes=4|size=4")
    $acceptedIdentities = [string[]]@("oregon32.exe|0x1030")
    $metricsReporterPath = Join-Path (Split-Path -Parent $scannerPath) `
        "report-progress-metrics.ps1"
    $progressSummary = [pscustomobject][ordered]@{
        schema_version = 1
        generated_utc = [DateTime]::UtcNow.ToString("o")
        policy = [pscustomobject][ordered]@{
            include_non_text = $false
            require_product_reachability = $true
            required_instruction_percent = 0
        }
        inputs = [pscustomobject][ordered]@{
            manifest = [pscustomobject][ordered]@{
                path = $manifestPath
                sha256 = Get-FileSha256 $manifestPath
                identity_universe_sha256 = Get-TextSha256 $manifestIdentities
                identity_count = 5
            }
            verifier_results = [pscustomobject][ordered]@{
                path = $verifierPath
                sha256 = Get-FileSha256 $verifierPath
            }
            mask_audit_results = [pscustomobject][ordered]@{
                path = $maskAuditPath
                sha256 = Get-FileSha256 $maskAuditPath
            }
            function_metrics = @([pscustomobject][ordered]@{
                path = $metricsPath
                sha256 = Get-FileSha256 $metricsPath
            })
            exe_product_sources = [pscustomobject][ordered]@{
                path = $productSourcesPath
                sha256 = Get-FileSha256 $productSourcesPath
            }
            metrics_reporter = [pscustomobject][ordered]@{
                path = $metricsReporterPath
                sha256 = Get-FileSha256 $metricsReporterPath
            }
        }
        denominator = [pscustomobject][ordered]@{
            identity_sha256 = Get-TextSha256 $denominatorLines
            function_count = 5
            instruction_count = 1000
            body_byte_count = 20
        }
        strict = [pscustomobject][ordered]@{
            accepted_identity_sha256 = Get-TextSha256 $acceptedIdentities
            accepted_identity_count = 1
            accepted_identities = $acceptedIdentities
            accepted_instructions = 500
            accepted_body_bytes = 4
            instruction_percent = 50.0
        }
    }
    $progressSummary | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $progressSummaryPath -Encoding UTF8

    Invoke-ScannerCase -Name "ranked-portfolio" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $outputPath -ExpectedExitCode 0 `
        -ExpectedOutput "Portfolio target:      75 instructions"

    $dashboardPath = Join-Path $outputPath "wip-residual-dashboard.csv"
    $markdownPath = Join-Path $outputPath "wip-residual-dashboard.md"
    $dashboard = @(Import-Csv -LiteralPath $dashboardPath)
    Assert-Equal $dashboard.Count 4 "Fail-closed WIP row selection"
    Assert-True (-not ($dashboard.Name -contains "OtAcceptedBaseline")) `
        "A match row with WIP-looking notes entered the queue."

    $high = $dashboard | Where-Object { $_.Name -eq "OtHighYieldTiny" }
    Assert-Equal $high.DiffCount 2 "Backward-compatible raw DiffCount"
    Assert-Equal $high.RawDiffCount 2 "Raw residual count"
    Assert-Equal $high.HardDiffCount 1 "Mask-aware hard residual count"
    Assert-Equal $high.YieldInstructions 60 "Ghidra instruction-count join"
    Assert-Equal $high.ProductReachable "True" "Product reachability join"
    Assert-Equal $high.Confidence "0.9" "Confidence metadata override"
    Assert-Equal $high.Effort 1 "Effort metadata override"
    Assert-Equal $high.PortfolioSelected "True" "First portfolio selection"
    Assert-Equal $high.PortfolioOrder 1 "First portfolio order"

    $medium = $dashboard | Where-Object { $_.Name -eq "OtMediumNear" }
    Assert-Equal $medium.ProductReachable "True" "Second Product reachability join"
    Assert-Equal $medium.PortfolioEligible "True" "Second portfolio eligibility"
    Assert-Equal $medium.PortfolioSelected "True" "Second portfolio selection"
    Assert-Equal $medium.PortfolioOrder 2 "Second portfolio order"
    Assert-Equal $medium.PortfolioCumulativeInstructions 100 `
        "Portfolio cumulative instruction yield"

    $frozen = $dashboard | Where-Object { $_.Name -eq "OtFrozenResidual" }
    Assert-Equal $frozen.Frozen "True" "Frozen metadata join"
    Assert-Equal $frozen.PromotionReady "False" "Frozen residual verifier status"
    Assert-Equal $frozen.HardDiffCount 1 "Frozen current strict residual"
    Assert-Equal $frozen.BoundHardDiffCount 1 "Frozen bound strict residual"
    Assert-Equal $frozen.BoundComparedBytes 4 "Frozen bound compared bytes"
    Assert-Equal $frozen.MeaningfulVariantCount 8 "Frozen stop-loss evidence"
    Assert-Equal $frozen.ResidualKind "strict-linked" "Frozen residual kind"
    Assert-Equal $frozen.EvidencePath $frozenEvidencePath "Frozen evidence path"
    Assert-Equal $frozen.EvidenceSha256 $frozenEvidenceSha "Frozen evidence SHA-256"
    Assert-Equal $frozen.SourcePath $frozenSourcePath "Frozen source path"
    Assert-Equal $frozen.SourceSha256 $frozenSourceSha "Frozen source SHA-256"
    Assert-Equal $frozen.BaselineCandidateFunctionSha256 `
        $candidateFunctionHashes["OtFrozenResidual"] `
        "Frozen candidate-function identity"
    Assert-Equal $frozen.CurrentCandidateFunctionSha256 `
        $candidateFunctionHashes["OtFrozenResidual"] `
        "Current candidate-function identity"
    Assert-Equal $frozen.BaselineCandidateFileMatches "True" `
        "Initial whole-file provenance diagnostic"
    Assert-Equal $frozen.PortfolioSelected "False" "Frozen portfolio exclusion"
    Assert-True (-not [string]::IsNullOrWhiteSpace($frozen.RevisitCondition)) `
        "Frozen row lost its revisit condition."

    $fallback = $dashboard | Where-Object { $_.Name -eq "OtBroadFallback" }
    Assert-Equal $fallback.Status "OK" "Same-RVA candidate locator fallback"
    Assert-Equal $fallback.CandidateRva "0x1040" "Same-RVA candidate address"
    Assert-Equal $fallback.ProductReachable "False" "Unreachable Product diagnostic"
    Assert-Equal $fallback.PortfolioEligible "False" `
        "Product-unreachable WIP must not enter the portfolio"
    Assert-Equal $fallback.PortfolioSelected "False" `
        "Product-unreachable WIP was selected for milestone yield"
    Assert-True ($fallback.PortfolioExclusionReason -match 'outside the strict Product graph') `
        "Product-unreachable WIP lost its exclusion reason."

    $markdown = [System.IO.File]::ReadAllText($markdownPath)
    Assert-True ($markdown.Contains('- NextCheckpointPercent: `55`')) `
        "Automatic next checkpoint was not 55 percent."
    Assert-True ($markdown.Contains('- NextCheckpointRequirement: `50`')) `
        "Automatic checkpoint deficit was not 50 instructions."
    Assert-True ($markdown.Contains('- PortfolioTargetInstructions: `75`')) `
        "Default portfolio was not 150 percent of the checkpoint deficit."
    Assert-True ($markdown.Contains('- PortfolioSelectedInstructions: `100`')) `
        "Portfolio did not stop after crossing the target."
    Write-Host "PASS queue columns, ranking, frozen gate, and automatic portfolio"

    $invalidManifestPath = Join-Path $workPath "invalid-status-manifest.csv"
    $invalidManifest = @($manifest | ForEach-Object { $_.PSObject.Copy() })
    ($invalidManifest | Where-Object { $_.name -eq "OtAcceptedBaseline" }).expected_status = "accepted"
    $invalidManifest | Export-Csv -LiteralPath $invalidManifestPath -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "unknown-expected-status" `
        -CaseManifestPath $invalidManifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "invalid-output") `
        -ExpectedExitCode 1 -ExpectedOutput "Unknown expected_status 'accepted'"

    $missingMetricsPath = Join-Path $workPath "missing-metrics.csv"
    @(Import-Csv -LiteralPath $metricsPath | Where-Object {
        $_.original_rva -ne "0x00001010"
    }) | Export-Csv -LiteralPath $missingMetricsPath -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "missing-ghidra-join" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $missingMetricsPath `
        -CaseOutputPath (Join-Path $outputRoot "missing-output") `
        -ExpectedExitCode 1 -ExpectedOutput "is missing from Ghidra function metrics"

    $staleVerifierPath = Join-Path $workPath "stale-verifier.csv"
    $staleVerifier = @(Import-Csv -LiteralPath $verifierPath)
    $staleVerifier[0].candidate_file_sha256 = ("0" * 64)
    $staleVerifier | Export-Csv -LiteralPath $staleVerifierPath `
        -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "stale-verifier-candidate" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "stale-verifier-output") `
        -CaseVerifierPath $staleVerifierPath `
        -ExpectedExitCode 1 -ExpectedOutput "recorded candidate image SHA-256 changed"

    $missingFrozenPath = Join-Path $workPath "missing-frozen.csv"
    $missingFrozenOutput = Join-Path $outputRoot "missing-frozen-output"
    Invoke-ScannerCase -Name "missing-frozen-metadata" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $missingFrozenOutput `
        -CaseFrozenPath $missingFrozenPath `
        -ExpectedExitCode 1 -ExpectedOutput "Frozen WIP metadata is required"
    Assert-True (-not (Test-Path -LiteralPath $missingFrozenOutput)) `
        "Missing frozen metadata created dashboard output before validation."

    $staleEvidenceFrozenPath = Join-Path $workPath "stale-evidence-frozen.csv"
    $staleEvidenceFrozen = @(Import-Csv -LiteralPath $frozenPath)
    ($staleEvidenceFrozen | Where-Object {
        $_.name -eq "OtFrozenResidual"
    }).evidence_sha256 = "0" * 64
    $staleEvidenceFrozen | Export-Csv -LiteralPath $staleEvidenceFrozenPath `
        -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "stale-frozen-evidence" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "stale-frozen-evidence-output") `
        -CaseFrozenPath $staleEvidenceFrozenPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "recorded evidence SHA-256 changed"

    $staleResidualFrozenPath = Join-Path $workPath "stale-residual-frozen.csv"
    $staleResidualFrozen = @(Import-Csv -LiteralPath $frozenPath)
    ($staleResidualFrozen | Where-Object {
        $_.name -eq "OtFrozenResidual"
    }).hard_diff_count = "2"
    $staleResidualFrozen | Export-Csv -LiteralPath $staleResidualFrozenPath `
        -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "stale-frozen-residual" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "stale-frozen-residual-output") `
        -CaseFrozenPath $staleResidualFrozenPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "strict residual changed: recorded 2/4, current 1/4"

    $historicalBinaryFrozenPath = Join-Path $workPath "historical-binary-frozen.csv"
    $historicalBinaryFrozen = @(Import-Csv -LiteralPath $frozenPath)
    ($historicalBinaryFrozen | Where-Object {
        $_.name -eq "OtFrozenResidual"
    }).baseline_candidate_sha256 = "0" * 64
    $historicalBinaryFrozen | Export-Csv -LiteralPath $historicalBinaryFrozenPath `
        -NoTypeInformation -Encoding UTF8
    $historicalBinaryOutput = Join-Path $outputRoot "historical-binary-output"
    Invoke-ScannerCase -Name "whole-binary-hash-is-provenance" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $historicalBinaryOutput `
        -CaseFrozenPath $historicalBinaryFrozenPath `
        -ExpectedExitCode 0 `
        -ExpectedOutput "Portfolio selected:"
    $historicalBinaryDashboard = Import-Csv -LiteralPath (
        Join-Path $historicalBinaryOutput "wip-residual-dashboard.csv") |
        Where-Object { $_.name -eq "OtFrozenResidual" }
    Assert-Equal $historicalBinaryDashboard.BaselineCandidateFileMatches "False" `
        "Whole-file baseline mismatch must remain a visible provenance diagnostic"

    $metadataOnlyCandidatePath = Join-Path $workPath "metadata-only-candidate.exe"
    $metadataOnlyCandidateBytes = [System.IO.File]::ReadAllBytes($candidatePath)
    Set-U32 $metadataOnlyCandidateBytes 0x88 0x12345678
    [System.IO.File]::WriteAllBytes(
        $metadataOnlyCandidatePath, $metadataOnlyCandidateBytes)
    $metadataOnlyVerifierPath = Join-Path $workPath "metadata-only-verifier.csv"
    $metadataOnlyVerifier = @(Import-Csv -LiteralPath $verifierPath)
    $metadataOnlyCandidateSha = Get-FileSha256 $metadataOnlyCandidatePath
    foreach ($row in $metadataOnlyVerifier) {
        $row.candidate_path = $metadataOnlyCandidatePath
        $row.candidate_file_sha256 = $metadataOnlyCandidateSha
    }
    $metadataOnlyVerifier | Export-Csv -LiteralPath $metadataOnlyVerifierPath `
        -NoTypeInformation -Encoding UTF8
    $metadataOnlySummaryPath = Join-Path $workPath "metadata-only-summary.json"
    $metadataOnlySummary = Get-Content -LiteralPath $progressSummaryPath -Raw |
        ConvertFrom-Json
    $metadataOnlySummary.inputs.verifier_results.path = $metadataOnlyVerifierPath
    $metadataOnlySummary.inputs.verifier_results.sha256 = `
        Get-FileSha256 $metadataOnlyVerifierPath
    $metadataOnlySummary | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $metadataOnlySummaryPath -Encoding UTF8
    $metadataOnlyOutput = Join-Path $outputRoot "metadata-only-output"
    Invoke-ScannerCase -Name "candidate-link-metadata-change" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $metadataOnlyOutput `
        -CaseCandidatePath $metadataOnlyCandidatePath `
        -CaseVerifierPath $metadataOnlyVerifierPath `
        -CaseProgressSummaryPath $metadataOnlySummaryPath `
        -ExpectedExitCode 0 -ExpectedOutput "Portfolio selected:"
    $metadataOnlyFrozen = Import-Csv -LiteralPath (
        Join-Path $metadataOnlyOutput "wip-residual-dashboard.csv") |
        Where-Object { $_.name -eq "OtFrozenResidual" }
    Assert-Equal $metadataOnlyFrozen.BaselineCandidateFileMatches "False" `
        "Link-metadata-only rebuild must retain a visible file-hash diagnostic"
    Assert-Equal $metadataOnlyFrozen.CurrentCandidateFunctionSha256 `
        $candidateFunctionHashes["OtFrozenResidual"] `
        "Link metadata changed the stable function identity"

    $codeDriftCandidatePath = Join-Path $workPath "code-drift-candidate.exe"
    $codeDriftCandidateBytes = [System.IO.File]::ReadAllBytes($candidatePath)
    $codeDriftCandidateBytes[0x223] = 10
    [System.IO.File]::WriteAllBytes($codeDriftCandidatePath, $codeDriftCandidateBytes)
    $codeDriftVerifierPath = Join-Path $workPath "code-drift-verifier.csv"
    $codeDriftVerifier = @(Import-Csv -LiteralPath $verifierPath)
    $codeDriftCandidateSha = Get-FileSha256 $codeDriftCandidatePath
    foreach ($row in $codeDriftVerifier) {
        $row.candidate_path = $codeDriftCandidatePath
        $row.candidate_file_sha256 = $codeDriftCandidateSha
    }
    ($codeDriftVerifier | Where-Object {
        $_.name -eq "OtFrozenResidual"
    }).candidate_sha256 = Get-ByteArraySha256 ([byte[]](5, 6, 7, 10))
    $codeDriftVerifier | Export-Csv -LiteralPath $codeDriftVerifierPath `
        -NoTypeInformation -Encoding UTF8
    $codeDriftSummaryPath = Join-Path $workPath "code-drift-summary.json"
    $codeDriftSummary = Get-Content -LiteralPath $progressSummaryPath -Raw |
        ConvertFrom-Json
    $codeDriftSummary.inputs.verifier_results.path = $codeDriftVerifierPath
    $codeDriftSummary.inputs.verifier_results.sha256 = `
        Get-FileSha256 $codeDriftVerifierPath
    $codeDriftSummary | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $codeDriftSummaryPath -Encoding UTF8
    Invoke-ScannerCase -Name "candidate-function-code-drift" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "code-drift-output") `
        -CaseCandidatePath $codeDriftCandidatePath `
        -CaseVerifierPath $codeDriftVerifierPath `
        -CaseProgressSummaryPath $codeDriftSummaryPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "candidate function SHA-256 changed"

    $promotionVerifierPath = Join-Path $workPath "promotion-verifier.csv"
    $promotionVerifier = @(Import-Csv -LiteralPath $verifierPath)
    $promotionRow = $promotionVerifier | Where-Object {
        $_.name -eq "OtFrozenResidual"
    }
    $promotionRow.actual_status = "match"
    $promotionRow.status = "match"
    $promotionRow.verification_status = "promotion_ready"
    $promotionRow.promotion_ready = "True"
    $promotionRow.first_diff = ""
    $promotionRow.raw_match = "True"
    $promotionVerifier | Export-Csv -LiteralPath $promotionVerifierPath `
        -NoTypeInformation -Encoding UTF8

    $promotionSummaryPath = Join-Path $workPath "promotion-progress-summary.json"
    $promotionSummary = Get-Content -LiteralPath $progressSummaryPath -Raw |
        ConvertFrom-Json
    $promotionSummary.inputs.verifier_results.path = $promotionVerifierPath
    $promotionSummary.inputs.verifier_results.sha256 = Get-FileSha256 $promotionVerifierPath
    $promotionSummary | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $promotionSummaryPath -Encoding UTF8
    Invoke-ScannerCase -Name "promotion-ready-stale-freeze" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "promotion-stale-freeze-output") `
        -CaseVerifierPath $promotionVerifierPath `
        -CaseProgressSummaryPath $promotionSummaryPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "is promotion-ready; its freeze is stale and must be reviewed"

    $shortfallOutput = Join-Path $outputRoot "shortfall-output"
    Invoke-ScannerCase -Name "portfolio-shortfall" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $shortfallOutput `
        -CasePortfolioTargetInstructions 1000 `
        -ExpectedExitCode 1 -ExpectedOutput "Recovery portfolio is short by"
    Assert-True (Test-Path -LiteralPath (
            Join-Path $shortfallOutput "wip-residual-dashboard.csv") -PathType Leaf) `
        "Portfolio shortfall did not preserve its diagnostic dashboard."

    Invoke-ScannerCase -Name "portfolio-shortfall-explicit-diagnostic" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "shortfall-allowed-output") `
        -CasePortfolioTargetInstructions 1000 `
        -CaseAllowPortfolioShortfall `
        -ExpectedExitCode 0 -ExpectedOutput "Portfolio selected:"

    Invoke-ScannerCase -Name "undersized-explicit-portfolio" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "undersized-target-output") `
        -CasePortfolioTargetInstructions 1 `
        -ExpectedExitCode 1 `
        -ExpectedOutput "cannot reduce the automatic 75-instruction recovery floor"

    Invoke-ScannerCase -Name "sub-150-percent-policy" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "small-multiplier-output") `
        -CasePortfolioMultiplier 1.0 `
        -ExpectedExitCode 1 `
        -ExpectedOutput "requires five-point checkpoints and a portfolio multiplier of at least 1.5"

    Invoke-ScannerCase -Name "non-five-point-policy" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "small-step-output") `
        -CaseCheckpointStepPercent 1.0 `
        -ExpectedExitCode 1 `
        -ExpectedOutput "requires five-point checkpoints and a portfolio multiplier of at least 1.5"

    Invoke-ScannerCase -Name "nonstandard-policy-explicit-diagnostic" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "nonstandard-allowed-output") `
        -CaseCheckpointStepPercent 1.0 `
        -CasePortfolioMultiplier 1.0 `
        -CasePortfolioTargetInstructions 1 `
        -CaseAllowNonstandardPortfolioPolicy `
        -ExpectedExitCode 0 -ExpectedOutput "Portfolio target:      1 instructions"

    $staleSummaryPath = Join-Path $workPath "stale-progress-summary.json"
    $staleSummary = Get-Content -LiteralPath $progressSummaryPath -Raw |
        ConvertFrom-Json
    $staleSummary.inputs.verifier_results.sha256 = "0" * 64
    $staleSummary | ConvertTo-Json -Depth 12 |
        Set-Content -LiteralPath $staleSummaryPath -Encoding UTF8
    Invoke-ScannerCase -Name "stale-progress-summary" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "stale-summary-output") `
        -CaseProgressSummaryPath $staleSummaryPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "Stale progress metrics summary: verifier results SHA-256 changed"

    $locatorMismatchVerifierPath = Join-Path $workPath "locator-mismatch-verifier.csv"
    $locatorMismatchVerifier = @(Import-Csv -LiteralPath $verifierPath)
    $locatorMismatchVerifier[0].candidate_object_qualifier = "wrong.obj"
    $locatorMismatchVerifier | Export-Csv -LiteralPath $locatorMismatchVerifierPath `
        -NoTypeInformation -Encoding UTF8
    Invoke-ScannerCase -Name "verifier-locator-mismatch" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $outputRoot "locator-mismatch-output") `
        -CaseVerifierPath $locatorMismatchVerifierPath `
        -ExpectedExitCode 1 `
        -ExpectedOutput "Verifier candidate_object qualifier does not match manifest row"

    $junctionTarget = Join-Path $workPath "junction-target"
    [void][System.IO.Directory]::CreateDirectory($junctionTarget)
    $junctionPath = Join-Path $outputRoot "output-junction"
    [void](New-Item -ItemType Junction -Path $junctionPath -Target $junctionTarget)
    Invoke-ScannerCase -Name "output-junction-escape" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath (Join-Path $junctionPath "escaped-output") `
        -ExpectedExitCode 1 `
        -ExpectedOutput "OutputDirectory cannot traverse reparse point"
    Assert-True (-not (Test-Path -LiteralPath (
            Join-Path $junctionTarget "escaped-output") -PathType Container)) `
        "Rejected output junction still created a directory outside the ignored root."
    [System.IO.Directory]::Delete($junctionPath)
    $junctionPath = ""

    Invoke-ScannerCase -Name "unsafe-output-root" `
        -CaseManifestPath $manifestPath -CaseMetricsPath $metricsPath `
        -CaseOutputPath $unsafeOutput `
        -ExpectedExitCode 1 `
        -ExpectedOutput "OutputDirectory must resolve beneath the repository's ignored"
    Assert-True (-not (Test-Path -LiteralPath $unsafeOutput)) `
        "Unsafe output-root rejection still mutated the repository."

    Write-Host "WIP queue ranking contract: PASS"
}
finally {
    if (-not [string]::IsNullOrWhiteSpace($junctionPath) -and
        (Test-Path -LiteralPath $junctionPath)) {
        [System.IO.Directory]::Delete($junctionPath)
    }
    if (Test-Path -LiteralPath $workPath -PathType Container) {
        Remove-Item -LiteralPath $workPath -Recurse -Force
    }
    if (Test-Path -LiteralPath $outputRoot -PathType Container) {
        Remove-Item -LiteralPath $outputRoot -Recurse -Force
    }
    if (Test-Path -LiteralPath $unsafeOutput -PathType Container) {
        Remove-Item -LiteralPath $unsafeOutput -Recurse -Force
    }
}
