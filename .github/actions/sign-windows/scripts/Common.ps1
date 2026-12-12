Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $false
function Get-StatePath { Join-Path $env:RUNNER_TEMP 'gle-signing-state.json' }
function Read-State {
  $file = Get-StatePath
  if (-not (Test-Path -LiteralPath $file)) { throw "Signing state missing: $file" }
  Get-Content -LiteralPath $file -Raw | ConvertFrom-Json -Depth 30
}
function Save-State($state) {
  $file = Get-StatePath
  $temp = "$file.tmp"
  $state | ConvertTo-Json -Depth 30 | Set-Content -LiteralPath $temp -Encoding utf8
  Move-Item -LiteralPath $temp -Destination $file -Force
}
function Invoke-SignTool([string]$Exe, [string[]]$Arguments, [int]$TimeoutSeconds) {
  $p = [Diagnostics.Process]::new()
  $p.StartInfo.FileName = $Exe
  $p.StartInfo.UseShellExecute = $false
  $p.StartInfo.CreateNoWindow = $true
  $p.StartInfo.RedirectStandardOutput = $true
  $p.StartInfo.RedirectStandardError = $true
  foreach ($arg in $Arguments) { [void]$p.StartInfo.ArgumentList.Add($arg) }
  try {
    Write-Host "Starting SignTool: $($Arguments[0]); timeout ${TimeoutSeconds}s"
    if (-not $p.Start()) { throw 'Failed to start SignTool' }
    # Async drains prevent redirected-pipe deadlocks.
    $stdoutTask = $p.StandardOutput.ReadToEndAsync()
    $stderrTask = $p.StandardError.ReadToEndAsync()
    if (-not $p.WaitForExit($TimeoutSeconds * 1000)) {
      try { $p.Kill($true) } catch { Write-Warning "Unable to kill SignTool tree: $_" }
      throw "SignTool $($Arguments[0]) timed out after $TimeoutSeconds seconds"
    }
    $stdout = $stdoutTask.GetAwaiter().GetResult()
    $stderr = $stderrTask.GetAwaiter().GetResult()
    $text = (($stdout, $stderr) | Where-Object { $_ }) -join "`n"
    if ($text) { Write-Host $text }
    return [pscustomobject]@{ ExitCode = $p.ExitCode; Output = $text }
  } finally {
    $p.Dispose()
  }
}
