. "$PSScriptRoot/Common.ps1"
$state = Read-State
foreach ($file in $state.files) {
  if ($file.status -ne 'SIGNED') { continue }
  try {
    Write-Host "Verifying SignTool signature: $($file.path)"
    $result = Invoke-SignTool -Exe $state.tool -Arguments @('verify','/pa','/all','/v',$file.path) -TimeoutSeconds $state.timeout
    $file.verifyExit = $result.ExitCode
    $file.verifyOutput = $result.Output
    Write-Host "Inspecting Authenticode signature: $($file.path)"
    $sig = Get-AuthenticodeSignature -LiteralPath $file.path
    $file.signatureStatus = [string]$sig.Status
    $file.signatureMessage = [string]$sig.StatusMessage
    $file.signatureType = [string]$sig.SignatureType
    if ($sig.SignerCertificate) {
      $file.signerSubject = $sig.SignerCertificate.Subject
      $file.signerIssuer = $sig.SignerCertificate.Issuer
      $file.signerThumbprint = $sig.SignerCertificate.Thumbprint
    }
    if ($sig.TimeStamperCertificate) {
      $file.timestampSubject = $sig.TimeStamperCertificate.Subject
      $file.timestampIssuer = $sig.TimeStamperCertificate.Issuer
    }
    $file.sha256 = (Get-FileHash -LiteralPath $file.path -Algorithm SHA256).Hash
    if ($result.ExitCode -ne 0 -or $sig.Status -ne 'Valid' -or $file.signerThumbprint -ne $state.thumbprint) { throw "Signature verification failed: $($file.path)" }
    $file.status = 'PASS'
  } catch {
    $file.status = 'FAIL'
    $file.error = $_.Exception.Message
    Save-State $state
    throw
  }
  Save-State $state
}
