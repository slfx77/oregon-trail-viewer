param(
    [string]$ExePath = "Sample\Oregon Trail CD\OTWIN32\Oregon32.exe",
    [string]$DllPath = "Sample\Oregon Trail CD\OTWIN32\OREGON32.DLL",
    [string]$BuildDirectory = "build",
    [string]$WorkDirectory = "build\verify-roundtrip",
    [switch]$PreserveResourceOrder
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..")).Path
$dumperPath = Join-Path $repoRoot "$BuildDirectory\bin\otresdump.exe"
$workFullPath = Join-Path $repoRoot $WorkDirectory

if (-not (Test-Path -LiteralPath $dumperPath)) {
    throw "otresdump.exe not found at '$dumperPath'. Build it first."
}

if (-not (Get-Command link.exe -ErrorAction SilentlyContinue)) {
    throw "link.exe not on PATH. Run from a Visual Studio developer shell."
}

if (Test-Path -LiteralPath $workFullPath) {
    Remove-Item -Recurse -Force -LiteralPath $workFullPath
}
New-Item -ItemType Directory -Force -Path $workFullPath | Out-Null

function Compare-ResourceTrees {
    param(
        [string]$OriginalPe,
        [string]$Label
    )

    Write-Host ""
    Write-Host "=== $Label ==="
    $originalFull = (Resolve-Path (Join-Path $repoRoot $OriginalPe)).Path
    $jobDir = Join-Path $workFullPath $Label
    New-Item -ItemType Directory -Force -Path $jobDir | Out-Null

    $originalTree = Join-Path $jobDir "original"
    $roundtripTree = Join-Path $jobDir "roundtrip"
    $resPath = Join-Path $jobDir "$Label.res"
    $dllPath = Join-Path $jobDir "$Label.dll"

    Write-Host "Dumping original resources to $originalTree"
    & $dumperPath $originalFull --dump-all-raw $originalTree | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "dump-all-raw (original) failed" }

    Write-Host "Emitting .res from original"
    $emitResArguments = @($originalFull, "--emit-res", $resPath)
    if ($PreserveResourceOrder.IsPresent) {
        $emitResArguments += "--preserve-resource-order"
    }
    & $dumperPath @emitResArguments | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "emit-res failed" }

    Write-Host "Linking minimal DLL from .res"
    & link.exe /nologo /DLL /NOENTRY /MACHINE:X86 "/OUT:$dllPath" $resPath
    if ($LASTEXITCODE -ne 0) { throw "link.exe failed" }

    Write-Host "Re-dumping resources from linked DLL to $roundtripTree"
    & $dumperPath $dllPath --dump-all-raw $roundtripTree | Out-Null
    if ($LASTEXITCODE -ne 0) { throw "dump-all-raw (roundtrip) failed" }

    Write-Host "Hash-comparing trees..."
    $originalHashes = Get-ChildItem -Recurse -File -LiteralPath $originalTree |
        ForEach-Object {
            $relative = $_.FullName.Substring($originalTree.Length + 1)
            [pscustomobject]@{
                Path = $relative -replace '\\','/'
                Hash = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash
            }
        } | Sort-Object Path
    $roundtripHashes = Get-ChildItem -Recurse -File -LiteralPath $roundtripTree |
        ForEach-Object {
            $relative = $_.FullName.Substring($roundtripTree.Length + 1)
            [pscustomobject]@{
                Path = $relative -replace '\\','/'
                Hash = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash
            }
        } | Sort-Object Path

    $originalMap = @{}
    foreach ($entry in $originalHashes) { $originalMap[$entry.Path] = $entry.Hash }
    $roundtripMap = @{}
    foreach ($entry in $roundtripHashes) { $roundtripMap[$entry.Path] = $entry.Hash }

    $missingInRoundtrip = @($originalMap.Keys | Where-Object { -not $roundtripMap.ContainsKey($_) })
    $extraInRoundtrip   = @($roundtripMap.Keys | Where-Object { -not $originalMap.ContainsKey($_) })
    $hashMismatches     = @($originalMap.Keys |
        Where-Object { $roundtripMap.ContainsKey($_) -and $roundtripMap[$_] -ne $originalMap[$_] })

    Write-Host ""
    Write-Host "  Original resources:  $($originalHashes.Count)"
    Write-Host "  Roundtrip resources: $($roundtripHashes.Count)"
    Write-Host "  Missing in roundtrip: $($missingInRoundtrip.Count)"
    Write-Host "  Extra in roundtrip:   $($extraInRoundtrip.Count)"
    Write-Host "  Hash mismatches:      $($hashMismatches.Count)"

    if ($missingInRoundtrip.Count -gt 0) {
        Write-Host ""
        Write-Host "  Missing in roundtrip (first 10):"
        $missingInRoundtrip | Select-Object -First 10 | ForEach-Object { Write-Host "    $_" }
    }
    if ($extraInRoundtrip.Count -gt 0) {
        Write-Host ""
        Write-Host "  Extra in roundtrip (first 10):"
        $extraInRoundtrip | Select-Object -First 10 | ForEach-Object { Write-Host "    $_" }
    }
    if ($hashMismatches.Count -gt 0) {
        Write-Host ""
        Write-Host "  Hash mismatches (first 10):"
        $hashMismatches | Select-Object -First 10 | ForEach-Object { Write-Host "    $_" }
    }

    if ($missingInRoundtrip.Count -eq 0 -and $extraInRoundtrip.Count -eq 0 -and $hashMismatches.Count -eq 0) {
        Write-Host ""
        Write-Host "  RESULT: Extracted resource identities and payload bytes round-trip exactly." -ForegroundColor Green
    } else {
        Write-Host ""
        Write-Host "  RESULT: Differences detected." -ForegroundColor Yellow
    }
}

Compare-ResourceTrees -OriginalPe $ExePath -Label "oregon32_exe"
Compare-ResourceTrees -OriginalPe $DllPath -Label "oregon32_dll"
