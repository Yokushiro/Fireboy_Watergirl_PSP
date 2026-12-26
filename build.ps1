$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
if (-not $env:PSPDEV -or -not $env:PSPSDK) {
    throw 'Set PSPDEV and PSPSDK to your PSPSDK installation before building.'
}
$make = Get-Command make -ErrorAction SilentlyContinue
if (-not $make) { throw 'GNU make was not found. Use PSPSDK MinGW/MSYS2 or WSL.' }
make clean
if ($LASTEXITCODE -ne 0) { throw 'make clean failed' }
make
if ($LASTEXITCODE -ne 0) { throw 'PSP build failed' }
if (-not (Test-Path '.\EBOOT.PBP')) { throw 'Build finished but EBOOT.PBP was not produced.' }
$dest = Join-Path $PSScriptRoot 'release\PSP\GAME\FIREWATER'
New-Item -ItemType Directory -Force -Path (Join-Path $dest 'DATA') | Out-Null
Copy-Item '.\EBOOT.PBP' $dest -Force
Copy-Item '.\DATA\background.raw' (Join-Path $dest 'DATA') -Force
Write-Host "Ready to copy release\PSP\GAME to the PSP memory stick."
} finally {
    Pop-Location
}
