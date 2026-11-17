param(
    [string]$Output = "main.exe",
    [switch]$NoComment,
    [switch]$Run
)

$ErrorActionPreference = "Stop"
$targetDir = if ($NoComment) { Join-Path $PSScriptRoot "NO_commnent" } else { $PSScriptRoot }

$srcFiles = @(
    "String.cpp",
    "LoiNgoaiLe.cpp",
    "NhapLieu.cpp",
    "DinhDang.cpp",
    "TapChi.cpp",
    "TapChiQuocTe.cpp",
    "TapChiTrongNuoc.cpp",
    "QuanLyTapChi.cpp",
    "Nguoi.cpp",
    "TacGia.cpp",
    "QuanLyTacGia.cpp",
    "BaiBaoKH.cpp",
    "BaiBaoTapChi.cpp",
    "BaiBaoHoiNghi.cpp",
    "QuanLyBaiBao.cpp",
    "Search.cpp",
    "Sort.cpp",
    "ThongKe.cpp",
    "File.cpp",
    "main.cpp"
)

Push-Location $targetDir
try {
    Write-Host "Dang bien dich tai: $targetDir ..." -ForegroundColor Cyan
    g++ -std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -o $Output $srcFiles
    if ($LASTEXITCODE -eq 0) {
        Write-Host "Bien dich thanh cong: $targetDir\$Output" -ForegroundColor Green
        if ($Run) {
            Write-Host "Dang chay chuong trinh..." -ForegroundColor Yellow
            & ".\$Output"
        }
    } else {
        Write-Host "Bien dich that bai!" -ForegroundColor Red
        exit $LASTEXITCODE
    }
} finally {
    Pop-Location
}
