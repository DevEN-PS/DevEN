# Optional helper to trust the DevEN Systems self-signed code-signing certificate
# on THIS PC (or via enterprise IT deployment). Run PowerShell as Administrator.
# Note: Only a publicly issued OV/EV CA certificate (or Azure Trusted Signing) is
# trusted automatically on arbitrary external Windows systems without importing a .cer.

$ErrorActionPreference = 'Stop'
$cer = Join-Path $PSScriptRoot 'DevEN_CodeSign_Public.cer'
if (-not (Test-Path -LiteralPath $cer)) {
    throw "Certificate file not found: $cer"
}

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator
)
if (-not $isAdmin) {
    Write-Host "Installing into CurrentUser stores (re-run as Administrator for machine-wide trust)..." -ForegroundColor Yellow
    Import-Certificate -FilePath $cer -CertStoreLocation 'Cert:\CurrentUser\Root' | Out-Null
    Import-Certificate -FilePath $cer -CertStoreLocation 'Cert:\CurrentUser\TrustedPublisher' | Out-Null
} else {
    Import-Certificate -FilePath $cer -CertStoreLocation 'Cert:\LocalMachine\Root' | Out-Null
    Import-Certificate -FilePath $cer -CertStoreLocation 'Cert:\LocalMachine\TrustedPublisher' | Out-Null
}
Write-Host "DevEN Systems public certificate installed successfully." -ForegroundColor Green
