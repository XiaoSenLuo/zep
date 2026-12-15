<#
.SYNOPSIS
    Install Ceedling (and gems) into build/ and run the zep unit tests.

.DESCRIPTION
    All Ruby gems (ceedling, rake, ...) are installed under build/gems via a
    local GEM_HOME/GEM_PATH so nothing is written to the system gem home.
    Ceedling build artifacts go to build/ceedling.

.PARAMETER TestFile
    Optional: run a single component's tests, e.g. "-TestFile test_crc".
    Default: run all tests (ceedling test:all).

.PARAMETER Clobber
    Remove ceedling build artifacts before running.

.PARAMETER Version
    Ceedling version to install (default: latest).
#>
param(
    [string]$TestFile = "",
    [switch]$Clobber,
    [string]$Version = ""
)

$ErrorActionPreference = "Stop"
$RepoRoot = Split-Path $PSScriptRoot -Parent
$GemDir = Join-Path $RepoRoot "build\gems"

# --- locate ruby -----------------------------------------------------------
$rubyDir = $null
$candidates = @()
$cmd = Get-Command ruby.exe -ErrorAction SilentlyContinue
if ($cmd) { $candidates += $cmd.Source }
$candidates += @(
    "C:\opt\scoop\apps\ruby34\current\bin\ruby.exe",
    "C:\Ruby34-x64\bin\ruby.exe",
    "C:\Ruby33-x64\bin\ruby.exe",
    "C:\Ruby31-x64\bin\ruby.exe"
)
foreach ($cand in $candidates) {
    if ($cand -and (Test-Path $cand)) {
        $rubyDir = Split-Path $cand -Parent
        break
    }
}
if (-not $rubyDir) {
    throw "ruby.exe not found on PATH or in known install locations"
}

$gem = Join-Path $rubyDir "gem.cmd"
if (-not (Test-Path $gem)) { $gem = Join-Path $rubyDir "gem" }
Write-Host "Using ruby from: $rubyDir"

# --- local gem home under build/ ------------------------------------------
New-Item -ItemType Directory -Force $GemDir | Out-Null
$env:GEM_HOME = $GemDir
$env:GEM_PATH = $GemDir
$gemBin = Join-Path $GemDir "bin"
$env:PATH = "$gemBin;$rubyDir;$env:PATH"

# --- install ceedling into build/gems (if missing) -------------------------
$ceedlingExe = Join-Path $gemBin "ceedling.bat"
if (-not (Test-Path $ceedlingExe)) {
    $ceedlingExe = Join-Path $gemBin "ceedling"
}
if (-not (Test-Path $ceedlingExe)) {
    Write-Host "Installing ceedling into $GemDir ..."
    $verArg = @()
    if ($Version -ne "") { $verArg = @("-v", $Version) }
    & $gem install --install-dir $GemDir --no-document @($verArg + @("ceedling"))
    if ($LASTEXITCODE -ne 0) { throw "gem install ceedling failed" }
}

$ceedling = $ceedlingExe
if (-not (Test-Path $ceedling)) { $ceedling = "ceedling" } # via PATH

Push-Location $RepoRoot
try {
    if ($Clobber) {
        & $ceedling clobber
    }
    if ($TestFile -ne "") {
        & $ceedling test:$TestFile
    } else {
        & $ceedling test:all
    }
    exit $LASTEXITCODE
}
finally {
    Pop-Location
}
