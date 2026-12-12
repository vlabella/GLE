. "$PSScriptRoot/Common.ps1"
$state = Read-State
$reports = @()
$signed = @()
foreach ($file in $state.files) {
  $reportPath = Join-Path $state.reportDir "$($file.name)-signed-report.txt"
  $result = if ($file.status -eq 'PASS') { 'PASS' } else { 'FAIL' }
  $report = @(
    '============================================================'
    'Windows Authenticode Signing Report'
    '============================================================'
    "Binary:                 $($file.name)"
    "Full Path:              $($file.path)"
    "Certificate ID:         $($state.certId)"
    "Certificate Subject:    $($state.certSubject)"
    "Certificate Issuer:     $($state.certIssuer)"
    "Certificate Thumbprint: $($state.thumbprint)"
    "Timestamp Enabled:      $($state.timestampEnabled)"
    "Timestamp Server:       $($state.timestampUrl)"
    "Report Generated UTC:   $((Get-Date).ToUniversalTime().ToString('o'))"
    ''
    '================ SIGNTOOL SIGN OUTPUT ================'
    $file.signOutput
    "SignTool Sign Exit Code: $($file.signExit)"
    ''
    '================ SIGNTOOL VERIFY OUTPUT =============='
    $file.verifyOutput
    "SignTool Verify Exit Code: $($file.verifyExit)"
    ''
    '================ AUTHENTICODE INSPECTION ============='
    "Status:            $($file.signatureStatus)"
    "Status Message:    $($file.signatureMessage)"
    "Signature Type:    $($file.signatureType)"
    "Signer Subject:    $($file.signerSubject)"
    "Signer Issuer:     $($file.signerIssuer)"
    "Signer SHA1:       $($file.signerThumbprint)"
    "Timestamp Subject: $($file.timestampSubject)"
    "Timestamp Issuer:  $($file.timestampIssuer)"
    ''
    '================ SIGNED BINARY HASH ================='
    'Algorithm: SHA256'
    "Hash:      $($file.sha256)"
    ''
    '================ FINAL RESULT ======================='
    "RESULT: $result"
    "ERROR: $($file.error)"
  )
  $report | Set-Content -LiteralPath $reportPath -Encoding utf8
  $reports += $reportPath
  if ($result -eq 'PASS') { $signed += $file.path }
  Write-Host "Signing report: $reportPath ($result)"
}
"signed_count=$($signed.Count)" >> $env:GITHUB_OUTPUT
"signed_files=$(ConvertTo-Json -InputObject @($signed) -Compress)" >> $env:GITHUB_OUTPUT
"certificate_thumbprint=$($state.thumbprint)" >> $env:GITHUB_OUTPUT
"signed_at_utc=$((Get-Date).ToUniversalTime().ToString('yyyy-MM-ddTHH:mm:ssZ'))" >> $env:GITHUB_OUTPUT
"report_directory=$($state.reportDir)" >> $env:GITHUB_OUTPUT
"signing_reports=$(ConvertTo-Json -InputObject @($reports) -Compress)" >> $env:GITHUB_OUTPUT
if ($signed.Count -ne $state.files.Count) { Write-Warning "Only $($signed.Count) of $($state.files.Count) files signed and verified" }
