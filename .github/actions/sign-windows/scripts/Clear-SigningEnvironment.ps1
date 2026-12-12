. "$PSScriptRoot/Common.ps1"
$path = Get-StatePath
if (-not (Test-Path -LiteralPath $path)) { Write-Host 'No signing state to clean up'; return }
$state = Read-State
try {
  if ($state.temporaryRoot -and (Test-Path -LiteralPath $state.temporaryRoot)) {
    Remove-Item -LiteralPath $state.temporaryRoot -Force -ErrorAction Stop
    Write-Host 'Removed temporary root certificate'
  }
  if ($state.importedCert -and (Test-Path -LiteralPath $state.importedCert)) {
    Remove-Item -LiteralPath $state.importedCert -Force -ErrorAction Stop
    Write-Host 'Removed imported signing certificate'
  }
  if ($state.pfx -and (Test-Path -LiteralPath $state.pfx)) {
    Remove-Item -LiteralPath $state.pfx -Force -ErrorAction Stop
    Write-Host 'Removed temporary PFX'
  }
} finally {
  Remove-Item -LiteralPath $path -Force -ErrorAction SilentlyContinue
}
