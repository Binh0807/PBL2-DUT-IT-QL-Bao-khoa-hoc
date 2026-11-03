param(
    [string]$Output = "main.exe",
    [switch]$Run
)

# Goi script build.ps1 trong thu muc PBL va giu nguyen thu muc lam viec ban dau sau khi xong
Push-Location (Join-Path $PSScriptRoot "PBL")
try {
    & .\build.ps1 -Output $Output -Run:$Run
} finally {
    Pop-Location
}
