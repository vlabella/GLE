. "$PSScriptRoot/Common.ps1"
$state = Read-State
foreach ($file in $state.files) {
  try {
    if ($state.backupMode -eq 'unsigned') { Copy-Item -LiteralPath $file.path -Destination "$($file.path).unsigned" -ErrorAction Stop }
    $args = @('sign','/sha1',$state.thumbprint,'/fd','SHA256')
    if ($state.timestampEnabled) { $args += @('/tr',$state.timestampUrl,'/td','SHA256') }
    $args += @('/v',$file.path)
    Write-Host "Signing: $($file.path); timestamping: $($state.timestampEnabled)"
    $result = Invoke-SignTool -Exe $state.tool -Arguments $args -TimeoutSeconds $state.timeout
    $file.signExit = $result.ExitCode
    $file.signOutput = $result.Output
    if ($result.ExitCode -ne 0) { throw "SignTool signing failed with exit code $($result.ExitCode)" }
    $file.status = 'SIGNED'
  } catch {
    $file.status = 'FAIL'
    $file.error = $_.Exception.Message
    Save-State $state
    throw
  }
  Save-State $state
}
