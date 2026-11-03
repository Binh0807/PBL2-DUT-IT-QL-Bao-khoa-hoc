param(
    [string]$Output = "main.exe",
    [switch]$Run
)

$srcFiles = @(
    "BaiBaoKH.cpp",
    "DinhDang.cpp",
    "DuLieuFile.cpp",
    "LoiNgoaiLe.cpp",
    "NhapLieu.cpp",
    "Search.cpp",
    "Sort.cpp",
    "String.cpp",
    "TacGia.cpp",
    "TapChi.cpp",
    "ThongKe.cpp",
    "main.cpp"
)

Write-Host "Dang bien dich chuong trinh voi g++..." -ForegroundColor Cyan
g++ -Wall -Wextra -std=c++11 -o $Output $srcFiles

if ($LASTEXITCODE -eq 0) {
    Write-Host "Bien dich thanh cong: $Output" -ForegroundColor Green
    if ($Run) {
        Write-Host "Dang chay chuong trinh..." -ForegroundColor Yellow
        & ".\$Output"
    }
} else {
    Write-Host "Bien dich that bai!" -ForegroundColor Red
}
