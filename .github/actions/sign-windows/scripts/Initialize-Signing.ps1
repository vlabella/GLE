. "$PSScriptRoot/Common.ps1"
# Clear stale state before any operation; keep a cleanup manifest as early as possible.
Remove-Item -LiteralPath (Get-StatePath) -Force -ErrorAction SilentlyContinue
foreach ($pair in @(@('EXISTING_SIGNATURE',@('fail','replace')),@('BACKUP_MODE',@('none','unsigned')),@('ALLOW_UNTRUSTED_CERTIFICATE',@('true','false')),@('TIMESTAMP_ENABLED',@('true','false')))) {
  if ([Environment]::GetEnvironmentVariable($pair[0]) -notin $pair[1]) { throw "Invalid $($pair[0])" }
}
if (-not $env:CERT_ID -or -not $env:PFX_BASE64 -or -not $env:PFX_PASSWORD) { throw 'Certificate ID, PFX and password are required' }
[int]$timeout = 0
if (-not [int]::TryParse($env:TIMESTAMP_TIMEOUT,[ref]$timeout) -or $timeout -lt 10 -or $timeout -gt 600) { throw 'timestamp-timeout must be 10..600 seconds' }
if ($env:TIMESTAMP_ENABLED -eq 'true' -and [string]::IsNullOrWhiteSpace($env:TIMESTAMP_URL)) { throw 'timestamp-url is required' }
if ([string]::IsNullOrWhiteSpace($env:INPUT_FILES)) { throw 'No input files' }
$parser = [Microsoft.VisualBasic.FileIO.TextFieldParser]::new([IO.StringReader]::new($env:INPUT_FILES))
$paths = @()
try {
  $parser.TextFieldType = [Microsoft.VisualBasic.FileIO.FieldType]::Delimited
  $parser.SetDelimiters(',')
  $parser.HasFieldsEnclosedInQuotes = $true
  while (-not $parser.EndOfData) { $paths += $parser.ReadFields() }
} finally { $parser.Close() }
$paths = @($paths | ForEach-Object { $_.Trim() } | Where-Object { $_ } | Select-Object -Unique)
if (-not $paths.Count) { throw 'No valid input paths' }
$seenReports = @{}
$files = @()
foreach ($path in $paths) {
  if (-not [IO.Path]::IsPathFullyQualified($path)) { throw "Absolute path required: $path" }
  if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { throw "File not found: $path" }
  if ([IO.Path]::GetExtension($path).ToLowerInvariant() -notin @('.exe','.dll','.msi','.msix','.msixbundle','.sys')) { throw "Unsupported file extension: $path" }
  Write-Host "Checking existing signature: $path"
  $sig = Get-AuthenticodeSignature -LiteralPath $path
  if ($sig.SignerCertificate -and $env:EXISTING_SIGNATURE -eq 'fail') { throw "Already signed: $path" }
  if ($env:BACKUP_MODE -eq 'unsigned' -and (Test-Path -LiteralPath "$path.unsigned")) { throw "Backup already exists: $path.unsigned" }
  $name = [IO.Path]::GetFileName($path)
  if ($seenReports.ContainsKey($name.ToLowerInvariant())) { throw "Duplicate signing report name: $name" }
  $seenReports[$name.ToLowerInvariant()] = $true
  $files += [pscustomobject]@{ path=$path; name=$name; signExit=-1; verifyExit=-1; signOutput=''; verifyOutput=''; status='PENDING'; error=''; signatureStatus=''; signatureMessage=''; signatureType=''; signerSubject=''; signerIssuer=''; signerThumbprint=''; timestampSubject=''; timestampIssuer=''; sha256='' }
}
$cmd = Get-Command signtool.exe -ErrorAction SilentlyContinue
if ($cmd) { $tool = $cmd.Source } else {
  $candidate = Get-ChildItem 'C:\Program Files (x86)\Windows Kits\10\bin' -Filter signtool.exe -Recurse -ErrorAction SilentlyContinue | Where-Object { $_.FullName -match '\\x64\\' } | Sort-Object FullName -Descending | Select-Object -First 1
  if (-not $candidate) { throw 'SignTool not found' }
  $tool = $candidate.FullName
}
$reportDir = $env:REPORT_DIRECTORY
if ([string]::IsNullOrWhiteSpace($reportDir)) { $reportDir = Join-Path $env:GITHUB_WORKSPACE 'signing-reports' }
$reportDir = [IO.Path]::GetFullPath($reportDir)
New-Item -ItemType Directory -Path $reportDir -Force | Out-Null
$pfx = Join-Path $env:RUNNER_TEMP ('sign-' + [guid]::NewGuid().ToString('N') + '.pfx')
$state = [pscustomobject]@{
    tool                      = $tool
    thumbprint                = ''
    certSubject               = ''
    certIssuer                = ''
    certId                    = $env:CERT_ID
    pfx                       = $pfx
    temporaryRoot             = ''
    importedCert              = ''
    reportDir                 = $reportDir
    timeout                   = $timeout
    timestampEnabled          = ($env:TIMESTAMP_ENABLED -eq 'true')
    timestampUrl              = $env:TIMESTAMP_URL
    backupMode                = $env:BACKUP_MODE
    allowUntrustedCertificate = ($env:ALLOW_UNTRUSTED_CERTIFICATE -eq 'true')
    files                     = $files
}

Save-State $state
Write-Host 'Importing signing certificate'
Write-Host 'Importing signing certificate'

try {
    $bytes = [Convert]::FromBase64String(
        $env:PFX_BASE64.Trim()
    )

    Write-Host "Decoded PFX size: $($bytes.Length) bytes"

    [IO.File]::WriteAllBytes($pfx, $bytes)

    $pw = ConvertTo-SecureString `
        $env:PFX_PASSWORD `
        -AsPlainText -Force

    Write-Host 'Calling Import-PfxCertificate'

    $cert = Import-PfxCertificate `
        -FilePath $pfx `
        -CertStoreLocation Cert:\CurrentUser\My `
        -Password $pw `
        -Exportable:$false `
        -ErrorAction Stop

    Write-Host 'Certificate import completed'

    if (-not $cert -or -not $cert.HasPrivateKey) {
        throw 'PFX lacks private key'
    }

    Write-Host "Certificate thumbprint: $($cert.Thumbprint)"
    Write-Host "Private key available: $($cert.HasPrivateKey)"
}
catch {
    Write-Error "Certificate import failed: $($_.Exception.Message)"
    throw
}
if (-not $cert -or -not $cert.HasPrivateKey) { throw 'PFX lacks private key' }
$state.importedCert = "Cert:\CurrentUser\My\$($cert.Thumbprint)"
$state.thumbprint = $cert.Thumbprint
$state.certSubject = $cert.Subject
$state.certIssuer = $cert.Issuer
Save-State $state
# ------------------------------------------------------------
# Validate code-signing certificate
# ------------------------------------------------------------

if (-not ($cert.EnhancedKeyUsageList | Where-Object {
    $_.ObjectId -eq '1.3.6.1.5.5.7.3.3'
})) {
    throw 'Certificate lacks code-signing EKU'
}

if ($env:EXPECTED_THUMBPRINT -and
    $cert.Thumbprint.ToUpperInvariant() -ne
    $env:EXPECTED_THUMBPRINT.Replace(' ', '').ToUpperInvariant()) {

    throw 'Certificate thumbprint mismatch'
}

# ------------------------------------------------------------
# Development signing mode
# ------------------------------------------------------------

if ($state.allowUntrustedCertificate) {
    Write-Host 'Development signing mode enabled'
    Write-Host 'Skipping Windows certificate trust installation'
    Write-Host "Certificate: $($cert.Subject)"
    Write-Host "Thumbprint: $($cert.Thumbprint)"
}

# ------------------------------------------------------------
# Experimental: Temporary trust for self-signed certificates
#
# DISABLED
#
# Previously attempted to import the self-signed certificate
# into the Windows CurrentUser trusted root store.
#
# This did not work reliably in GitHub Actions.
# Retained for possible future investigation.
# ------------------------------------------------------------

if ($false -and $state.allowUntrustedCertificate) {

    if ($cert.Subject -ne $cert.Issuer -or
        -not $env:EXPECTED_THUMBPRINT) {

        throw 'Temporary trust requires a self-signed certificate and expected thumbprint'
    }

    $rootPath = "Cert:\CurrentUser\Root\$($cert.Thumbprint)"

    if (-not (Test-Path -LiteralPath $rootPath)) {

        $publicCert = Join-Path $env:RUNNER_TEMP (
            'sign-root-' + [guid]::NewGuid().ToString('N') + '.cer'
        )

        try {
            Export-Certificate `
                -Cert $cert `
                -FilePath $publicCert `
                -Type CERT `
                -ErrorAction Stop | Out-Null

            Import-Certificate `
                -FilePath $publicCert `
                -CertStoreLocation Cert:\CurrentUser\Root `
                -ErrorAction Stop | Out-Null

            $state.temporaryRoot = $rootPath

            Save-State $state

            Write-Host 'Temporarily trusted development certificate'
        }
        finally {
            Remove-Item `
                -LiteralPath $publicCert `
                -Force `
                -ErrorAction SilentlyContinue
        }
    }
}

# ------------------------------------------------------------
# Initialization complete
# ------------------------------------------------------------

Write-Host "Initialized signing for $($files.Count) file(s)"