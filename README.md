# Hệ Thống Quản Lý Bài Báo Khoa Học (PBL2)

Dự án môn học **PBL2 (Dự án Cơ sở Lập trình / Lập trình Hướng đối tượng)** được xây dựng hoàn toàn bằng **C++ thuần** (không sử dụng thư viện STL như `std::string`, `std::vector`, `std::list`).

## 📌 Tính năng chính
- **Kiến trúc OOP & gộp file gọn theo chức năng:** Kế thừa từ `ThucThe` → `Nguoi`/`TacGia`, `TapChi`, `BaiBaoKH` và các lớp quản lý, gộp gọn theo 10 nhóm file chức năng.
- **Quản lý danh sách liên kết đơn:** Thêm đầu, thêm cuối, chèn vị trí `k`, chèn có thứ tự, sửa thông tin (giữ nguyên dữ liệu cũ khi nhấn Enter) và liên kết chặt chẽ qua mã (`MaTacGia`, `MaTapChi`).
- **Tra cứu & Lọc đa điều kiện:** Tìm kiếm nhanh theo 13 tiêu chí; lọc kết hợp đa điều kiện trên 16 trường kèm chức năng xuất danh sách bài báo đã lọc (kèm tác giả & tạp chí liên quan) ra file riêng.
- **Sắp xếp & Thống kê dạng bảng:** Sắp xếp theo 7 tiêu chí (tăng/giảm dần); hiển thị bảng thống kê đầy đủ khung viền và tiêu đề cột (`STT | Tieu de | So luong | Phan tram`).
- **Lưu trữ an toàn chống mất dữ liệu (`SaoLuuBoNho`):** Đọc/ghi bộ 3 file (`tacgia.txt`, `tapchi.txt`, `baibao.txt`) và nhập bổ sung từ file riêng trong `records/`; tự động sao lưu và khôi phục nguyên vẹn dữ liệu cũ trong bộ nhớ nếu quá trình nạp/nhập file gặp lỗi hoặc bị hủy giữa chừng.

## 🛠️ Cấu trúc thư mục
```text
.
├── PBL/                                      # Mã nguồn chính (có chú thích đầy đủ)
│   ├── String.h / String.cpp                 # Lớp String tự quản lý bộ nhớ động
│   ├── ThucThe.h                             # Lớp cơ sở trừu tượng ThucThe
│   ├── TienIch.h / TienIch.cpp               # Nhóm tiện ích: LoiNgoaiLe, DinhDang, NhapLieu
│   ├── TacGia.h / TacGia.cpp                 # Thực thể Nguoi, TacGia và QuanLyTacGia
│   ├── TapChi.h / TapChi.cpp                 # Thực thể TapChi và QuanLyTapChi
│   ├── BaiBaoKH.h / BaiBaoKH.cpp             # Thực thể BaiBaoKH và QuanLyBaiBao
│   ├── Search.h / Search.cpp                 # Tìm kiếm, Lọc đa điều kiện & Truy xuất từ Mã
│   ├── Sort.h / Sort.cpp                     # Thuật toán sắp xếp & chèn có thứ tự
│   ├── ThongKe.h / ThongKe.cpp               # Thống kê số liệu dạng bảng (STT, Tiêu đề, Số lượng, Phần trăm)
│   ├── File.h / File.cpp                     # Đọc/ghi file trong records/ & Rollback bộ nhớ
│   ├── main.cpp                              # Giao diện menu 11 chức năng & điều phối luồng
│   ├── Nhom10/                               # Bản mã nguồn đồng bộ (lược bỏ comment, build với -NoComment)
│   ├── records/                              # 6 tệp dữ liệu chuẩn hóa theo chức năng
│   │   ├── tacgia.txt                        # CSDL danh mục Tác giả (50 bản ghi)
│   │   ├── tapchi.txt                        # CSDL danh mục Tạp chí (13 bản ghi)
│   │   ├── baibao.txt                        # CSDL danh mục Bài báo (25 bản ghi)
│   │   ├── them_tacgia.txt                   # Dữ liệu mẫu dùng nhập bổ sung Tác giả
│   │   ├── them_tapchi.txt                   # Dữ liệu mẫu dùng nhập bổ sung Tạp chí
│   │   └── them_baibao.txt                   # Dữ liệu mẫu dùng nhập bổ sung Bài báo
│   ├── diagram.puml / diagram.png            # Sơ đồ lớp UML
│   ├── object_relationship.puml / .png       # Sơ đồ quan hệ thực thể (ER)
│   └── build.ps1                             # Script biên dịch dự án
├── BAO_CAO_PBL2.md                           # Báo cáo tổng quan & giải thích chi tiết từng menu
├── GIAI_THICH_CHI_TIET_HAM_VA_QUAN_HE_LOP.md # Từ điển hàm & giải thích mục đích từng chức năng
├── HUONG_DAN_CHINH_SUA_PBL2.txt              # Tài liệu hướng dẫn cấu trúc & kiểm thử PBL2
└── build.ps1                                 # Script biên dịch nhanh từ thư mục gốc
```

## 🚀 Hướng dẫn biên dịch và chạy
Yêu cầu: Đã cài đặt trình biên dịch `g++` (hỗ trợ C++11 trở lên).

### 1. Sử dụng PowerShell script:
```powershell
.\build.ps1 -Run
```
Biên dịch bản không comment (`PBL/Nhom10`):
```powershell
.\build.ps1 -NoComment -Run
```

### 2. Biên dịch thủ công bằng `g++`:
```powershell
cd PBL
g++ -std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -o main.exe String.cpp TienIch.cpp TacGia.cpp TapChi.cpp BaiBaoKH.cpp Search.cpp Sort.cpp ThongKe.cpp File.cpp main.cpp
.\main.exe
```
