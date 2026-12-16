<#
.SYNOPSIS
    Build and run the zep QEMU Cortex-M4 tests (logging/shell subsystem).

.DESCRIPTION
    Cross-builds the test images with arm-none-eabi-gcc and runs each under
    qemu-system-arm -M mps2-an386 with semihosting. The semihosting exit
    status carries the pass/fail result of every suite.
#>
param(
    [string]$Qemu = "C:\opt\scoop\apps\qemu\current\qemu-system-arm.exe",
    [int]$TimeoutSec = 60
)

$ErrorActionPreference = "Stop"
$RepoRoot = Split-Path $PSScriptRoot -Parent
$BuildDir = Join-Path $RepoRoot "tests-qemu\build"

if (-not (Test-Path $Qemu)) {
    $cmd = Get-Command qemu-system-arm.exe -ErrorAction SilentlyContinue
    if ($cmd) { $Qemu = $cmd.Source } else { throw "qemu-system-arm not found" }
}

# --- build ---------------------------------------------------------------
$toolchain = Join-Path $RepoRoot "cmake\arm-none-eabi.cmake"
$ninja = $null
$cmd = Get-Command ninja.exe -ErrorAction SilentlyContinue
if ($cmd) { $ninja = $cmd.Source }
if (-not $ninja) { $ninja = "C:\opt\scoop\shims\ninja.exe" }

# arm-none-eabi-gcc must be reachable
$gcc = $null
$cmd2 = Get-Command arm-none-eabi-gcc.exe -ErrorAction SilentlyContinue
if ($cmd2) { $gcc = $cmd2.Source }
if (-not $gcc) { $gcc = "C:\opt\scoop\apps\gcc-arm-none-eabi\current\bin\arm-none-eabi-gcc.exe" }
$env:PATH = "$(Split-Path $gcc);$env:PATH"

& cmake -S $PSScriptRoot -B $BuildDir -G Ninja `
    "-DCMAKE_MAKE_PROGRAM=$ninja" `
    "-DCMAKE_TOOLCHAIN_FILE=$toolchain" `
    "-DZEP_ARM_MCU=cortex-m4"
if ($LASTEXITCODE -ne 0) { throw "cmake configure failed" }

& cmake --build $BuildDir
if ($LASTEXITCODE -ne 0) { throw "build failed" }

# --- run -----------------------------------------------------------------
$suites = @("test_registration", "test_logging", "test_shell")
$failed = @()

foreach ($s in $suites) {
    # cross executables carry no .elf extension on Windows
    $elf = Join-Path $BuildDir "$s.elf"
    if (-not (Test-Path $elf)) {
        $elf = Join-Path $BuildDir "$s"
    }
    if (-not (Test-Path $elf)) {
        Write-Host "MISSING $s"
        $failed += $s
        continue
    }
    Write-Host "--- running $s"
    $p = Start-Process -FilePath $Qemu -ArgumentList @(
        "-M", "mps2-an386",
        "-cpu", "cortex-m4",
        "-nographic",
        "-monitor", "none",
        "-serial", "none",
        "-semihosting-config", "enable=on,target=native",
        "-kernel", (Resolve-Path $elf).Path
    ) -NoNewWindow -PassThru -RedirectStandardOutput "$BuildDir\$s.out" `
        -RedirectStandardError "$BuildDir\$s.err"

    # keep the process handle alive so ExitCode is populated (PS 5.1 quirk)
    $null = $p.Handle

    if (-not $p.WaitForExit($TimeoutSec * 1000)) {
        $p.Kill()
        Write-Host "TIMEOUT $s"
        $failed += $s
        continue
    }
    Get-Content "$BuildDir\$s.out" -ErrorAction SilentlyContinue | Write-Host
    Get-Content "$BuildDir\$s.err" -ErrorAction SilentlyContinue | Write-Host
    if ($p.ExitCode -ne 0) {
        Write-Host "FAILED  $s (exit $($p.ExitCode))"
        $failed += $s
    } else {
        Write-Host "PASSED  $s"
    }
}

if ($failed.Count -gt 0) {
    Write-Host ""
    Write-Host "QEMU TESTS FAILED: $($failed -join ', ')"
    exit 1
}
Write-Host ""
Write-Host "ALL QEMU TESTS PASSED"
exit 0
