[CmdletBinding()]
param()

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$matcherPath = (Resolve-Path (Join-Path $PSScriptRoot "match-functions.ps1")).Path
$shellPath = (Get-Process -Id $PID).Path
$fixturePath = $shellPath
$workPath = Join-Path ([System.IO.Path]::GetTempPath()) ("otmatch-contract-" + [guid]::NewGuid().ToString("N"))
[void][System.IO.Directory]::CreateDirectory($workPath)

function Write-Manifest {
    param(
        [string]$Path,
        [string]$ExpectedStatus,
        [string]$ImplementationKind,
        [string]$Mask,
        [switch]$OmitMetadata
    )

    $fields = [ordered]@{
        name = "contract_probe"
        program = "Oregon32.exe"
        original_va = ""
        original_rva = "0x00000002"
        size = "0x00000001"
        candidate_va = ""
        candidate_rva = "0x00000002"
        candidate_symbol = ""
        candidate_dll = ""
        candidate_object = ""
    }
    if (-not $OmitMetadata.IsPresent) {
        $fields.expected_status = $ExpectedStatus
        $fields.implementation_kind = $ImplementationKind
    }
    $fields.mask = $Mask
    $fields.notes = "Self-contained matcher contract probe."

    @([pscustomobject]$fields) |
        Export-Csv -LiteralPath $Path -NoTypeInformation -Encoding UTF8
}

function Invoke-ContractCase {
    param(
        [string]$Name,
        [string]$CandidatePath,
        [string]$ExpectedStatus,
        [string]$ImplementationKind,
        [string]$Mask,
        [int]$ExpectedExitCode,
        [string]$ExpectedVerificationStatus,
        [switch]$OmitMetadata
    )

    $manifestPath = Join-Path $workPath "$Name-manifest.csv"
    $resultsPath = Join-Path $workPath "$Name-results.csv"
    Write-Manifest `
        -Path $manifestPath `
        -ExpectedStatus $ExpectedStatus `
        -ImplementationKind $ImplementationKind `
        -Mask $Mask `
        -OmitMetadata:$OmitMetadata.IsPresent

    $output = & $shellPath -NoProfile -ExecutionPolicy Bypass `
        -File $matcherPath `
        -ManifestPath $manifestPath `
        -OriginalPath $fixturePath `
        -CandidatePath $CandidatePath `
        -ResultsCsvPath $resultsPath `
        -SummaryOnly 2>&1
    $exitCode = $LASTEXITCODE
    if ($exitCode -ne $ExpectedExitCode) {
        throw ("{0}: expected exit {1}, got {2}. Output: {3}" -f
            $Name, $ExpectedExitCode, $exitCode, ($output -join [Environment]::NewLine))
    }

    if (-not (Test-Path -LiteralPath $resultsPath -PathType Leaf)) {
        throw "${Name}: matcher did not write its results CSV."
    }
    $results = @(Import-Csv -LiteralPath $resultsPath)
    if ($results.Count -ne 1) {
        throw "${Name}: expected one result row, got $($results.Count)."
    }
    if ($results[0].verification_status -cne $ExpectedVerificationStatus) {
        throw ("{0}: expected verification_status '{1}', got '{2}'." -f
            $Name, $ExpectedVerificationStatus, $results[0].verification_status)
    }
    if ($results[0].result_schema_version -cne "2") {
        throw "${Name}: matcher did not emit result schema version 2."
    }
    $expectedManifestHash = (Get-FileHash -LiteralPath $manifestPath -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($results[0].manifest_sha256 -cne $expectedManifestHash) {
        throw "${Name}: matcher did not bind the result to the exact manifest SHA-256."
    }
    if ((Resolve-Path -LiteralPath $results[0].manifest_path).Path -cne
        (Resolve-Path -LiteralPath $manifestPath).Path) {
        throw "${Name}: matcher recorded the wrong manifest path."
    }
    if ($ExpectedVerificationStatus -cne "error") {
        $expectedOriginalHash = (Get-FileHash -LiteralPath $fixturePath -Algorithm SHA256).Hash.ToLowerInvariant()
        $expectedCandidateHash = (Get-FileHash -LiteralPath $CandidatePath -Algorithm SHA256).Hash.ToLowerInvariant()
        if ($results[0].original_file_sha256 -cne $expectedOriginalHash -or
            $results[0].candidate_file_sha256 -cne $expectedCandidateHash) {
            throw "${Name}: matcher did not bind the result to the exact original/candidate SHA-256 values."
        }
        if (-not [string]::IsNullOrWhiteSpace($results[0].candidate_map_path) -or
            -not [string]::IsNullOrWhiteSpace($results[0].candidate_map_sha256)) {
            throw "${Name}: an omitted candidate map must produce empty path/hash metadata."
        }
    }

    Write-Host ("PASS {0}: exit={1}, verification_status={2}" -f
        $Name, $exitCode, $results[0].verification_status)
}

try {
    $differentFixturePath = Join-Path $workPath "fixture-different.exe"
    [System.IO.File]::Copy($fixturePath, $differentFixturePath)
    $differentBytes = [System.IO.File]::ReadAllBytes($differentFixturePath)
    $differentBytes[2] = $differentBytes[2] -bxor 1
    [System.IO.File]::WriteAllBytes($differentFixturePath, $differentBytes)

    Invoke-ContractCase -Name "expected-match-pass" `
        -CandidatePath $fixturePath -ExpectedStatus match -ImplementationKind cpp `
        -Mask "" -ExpectedExitCode 0 -ExpectedVerificationStatus pass

    Invoke-ContractCase -Name "expected-match-regression" `
        -CandidatePath $differentFixturePath -ExpectedStatus match -ImplementationKind cpp `
        -Mask "" -ExpectedExitCode 1 -ExpectedVerificationStatus regression

    Invoke-ContractCase -Name "expected-wip-mismatch" `
        -CandidatePath $differentFixturePath -ExpectedStatus wip -ImplementationKind cpp `
        -Mask "" -ExpectedExitCode 0 -ExpectedVerificationStatus allowed_wip

    Invoke-ContractCase -Name "expected-wip-closed" `
        -CandidatePath $fixturePath -ExpectedStatus wip -ImplementationKind cpp `
        -Mask "" -ExpectedExitCode 0 -ExpectedVerificationStatus promotion_ready

    Invoke-ContractCase -Name "full-mask-rejected" `
        -CandidatePath $fixturePath -ExpectedStatus match -ImplementationKind cpp `
        -Mask "0" -ExpectedExitCode 1 -ExpectedVerificationStatus error

    Invoke-ContractCase -Name "invalid-kind-rejected" `
        -CandidatePath $fixturePath -ExpectedStatus match -ImplementationKind unknown `
        -Mask "" -ExpectedExitCode 1 -ExpectedVerificationStatus error

    Invoke-ContractCase -Name "blank-metadata-rejected" `
        -CandidatePath $fixturePath -ExpectedStatus "" -ImplementationKind "" `
        -Mask "" -ExpectedExitCode 1 -ExpectedVerificationStatus error

    Invoke-ContractCase -Name "legacy-schema-compatible" `
        -CandidatePath $fixturePath -ExpectedStatus "" -ImplementationKind "" `
        -Mask "" -ExpectedExitCode 0 -ExpectedVerificationStatus pass -OmitMetadata

    Write-Host "Matcher verification contract: PASS"
}
finally {
    if (Test-Path -LiteralPath $workPath -PathType Container) {
        Remove-Item -LiteralPath $workPath -Recurse -Force
    }
}
