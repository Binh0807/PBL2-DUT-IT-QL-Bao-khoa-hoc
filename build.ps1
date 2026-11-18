param(
    [string]$Output = "main.exe",
    [switch]$NoComment,
    [switch]$Run
)

$pblBuild = Join-Path $PSScriptRoot "PBL\build.ps1"
& $pblBuild -Output $Output -NoComment:$NoComment -Run:$Run
