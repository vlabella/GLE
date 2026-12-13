. "$PSScriptRoot/Common.ps1"

$state = Read-State
$failed = $false

# ------------------------------------------------------------
# Verification mode
# ------------------------------------------------------------

$allowUntrusted = (
    $state.allowUntrustedCertificate -eq $true
)

Write-Host '========================================'
Write-Host 'GLE Signature Verification'
Write-Host '========================================'

Write-Host "Expected certificate: $($state.thumbprint)"
Write-Host "Allow untrusted certificate: $allowUntrusted"

if ($allowUntrusted) {
    Write-Warning (
        'Development mode: certificate identity is checked, ' +
        'but signature integrity and certificate trust are ' +
        'not enforced.'
    )
}

# ------------------------------------------------------------
# Inspect certificate stores
# ------------------------------------------------------------

$thumbprint = $state.thumbprint

foreach ($store in @(
    'Cert:\CurrentUser\My',
    'Cert:\CurrentUser\Root',
    'Cert:\CurrentUser\TrustedPublisher',
    'Cert:\LocalMachine\Root'
)) {
    $certPath = "$store\$thumbprint"

    $present = Test-Path -LiteralPath $certPath

    Write-Host "Certificate in ${store}: $present"
}

# ------------------------------------------------------------
# Verify each signed file
# ------------------------------------------------------------

foreach ($file in $state.files) {

    if ($file.status -ne 'SIGNED') {
        Write-Host "Skipping verification: $($file.path)"
        continue
    }

    Write-Host ''
    Write-Host "========================================"
    Write-Host "Verifying: $($file.path)"
    Write-Host "========================================"

    try {

        # ----------------------------------------------------
        # SignTool verification
        # ----------------------------------------------------

        Write-Host 'Running SignTool verification'

        $result = Invoke-SignTool `
            -Exe $state.tool `
            -Arguments @(
                'verify',
                '/pa',
                '/all',
                '/v',
                $file.path
            ) `
            -TimeoutSeconds $state.timeout

        $file.verifyExit = $result.ExitCode
        $file.verifyOutput = $result.Output

        Write-Host "SignTool exit code: $($result.ExitCode)"

        # ----------------------------------------------------
        # Inspect Authenticode signature
        # ----------------------------------------------------

        Write-Host 'Inspecting Authenticode signature'

        $sig = Get-AuthenticodeSignature `
            -LiteralPath $file.path `
            -ErrorAction Stop

        $file.signatureStatus = [string]$sig.Status
        $file.signatureMessage = [string]$sig.StatusMessage
        $file.signatureType = [string]$sig.SignatureType

        Write-Host "Authenticode status: $($sig.Status)"
        Write-Host "Authenticode message: $($sig.StatusMessage)"
        Write-Host "Signature type: $($sig.SignatureType)"

        # ----------------------------------------------------
        # Signing certificate
        # ----------------------------------------------------

        if (-not $sig.SignerCertificate) {
            throw "No signing certificate found: $($file.path)"
        }

        $file.signerSubject = $sig.SignerCertificate.Subject
        $file.signerIssuer = $sig.SignerCertificate.Issuer
        $file.signerThumbprint = $sig.SignerCertificate.Thumbprint

        Write-Host "Signer subject: $($file.signerSubject)"
        Write-Host "Signer issuer: $($file.signerIssuer)"
        Write-Host "Signer thumbprint: $($file.signerThumbprint)"

        # ----------------------------------------------------
        # Timestamp
        # ----------------------------------------------------

        if ($sig.TimeStamperCertificate) {

            $file.timestampSubject =
                $sig.TimeStamperCertificate.Subject

            $file.timestampIssuer =
                $sig.TimeStamperCertificate.Issuer

            Write-Host "Timestamp subject: $($file.timestampSubject)"

        } else {
            Write-Host 'No timestamp certificate present'
        }

        # ----------------------------------------------------
        # SHA256
        # ----------------------------------------------------

        $file.sha256 = (
            Get-FileHash `
                -LiteralPath $file.path `
                -Algorithm SHA256
        ).Hash

        Write-Host "SHA256: $($file.sha256)"

        # ----------------------------------------------------
        # Certificate identity check
        # ----------------------------------------------------

        $actualThumbprint = (
            $file.signerThumbprint -replace '\s', ''
        ).ToUpperInvariant()

        $expectedThumbprint = (
            $state.thumbprint -replace '\s', ''
        ).ToUpperInvariant()

        if ($actualThumbprint -ne $expectedThumbprint) {
            throw "Signing certificate thumbprint mismatch: $($file.path)"
        }

        # ----------------------------------------------------
        # Verification policy
        # ----------------------------------------------------

        if (-not $allowUntrusted) {

            # Strict mode for trusted certificates.

            if ($result.ExitCode -ne 0) {
                throw (
                    "SignTool verification failed " +
                    "(exit $($result.ExitCode)): $($file.path)"
                )
            }

            if ($sig.Status -ne 'Valid') {
                throw (
                    "Authenticode verification failed " +
                    "($($sig.Status)): $($file.path)"
                )
            }

        } else {

            # Development mode.
            # Record verification failures but do not reject
            # the file solely because Windows cannot verify it.

            if ($result.ExitCode -ne 0) {
                Write-Warning (
                    "SignTool verification did not succeed " +
                    "(exit $($result.ExitCode)). " +
                    "Development mode permits this result."
                )
            }

            if ($sig.Status -ne 'Valid') {
                Write-Warning (
                    "Authenticode status: $($sig.Status). " +
                    "Development mode permits this result."
                )
            }
        }

        # ----------------------------------------------------
        # Success
        # ----------------------------------------------------

        $file.status = 'PASS'
        $file.error = ''

        Write-Host "Verification policy passed: $($file.path)"

    }
    catch {

        $file.status = 'FAIL'
        $file.error = $_.Exception.Message

        $failed = $true

        Write-Warning "Verification failed: $($file.path)"
        Write-Warning $file.error

    }
    finally {

        Save-State $state

    }
}

# ------------------------------------------------------------
# Summary
# ------------------------------------------------------------

$passedCount = @(
    $state.files | Where-Object {
        $_.status -eq 'PASS'
    }
).Count

$failedCount = @(
    $state.files | Where-Object {
        $_.status -eq 'FAIL'
    }
).Count

Write-Host ''
Write-Host '========================================'
Write-Host 'Signature Verification Summary'
Write-Host '========================================'

Write-Host "Passed: $passedCount"
Write-Host "Failed: $failedCount"

if ($failed) {
    throw "Signature verification failed for $failedCount file(s)"
}

Write-Host 'All signed files passed the selected verification policy'