# Hệ Thống Quản Lý Bài Báo Khoa Học (PBL2)

Dự án môn học **PBL2 (Dự án Cơ sở Lập trình / Lập trình Hướng đối tượng)** được xây dựng hoàn toàn bằng **C++ thuần** (không sử dụng thư viện STL như `std::string`, `std::vector`, `std::list`).

## 📌 Tính năng chính
- **Quản lý danh sách liên kết đơn:** Thêm đầu, thêm cuối, chèn tại vị trí bất kỳ, chèn theo thứ tự sắp xếp.
- **Tra cứu đa tiêu chí:** Tìm kiếm theo Mã BB, Tên BB, Tác giả (mã, tên, đơn vị), Tạp chí (mã, tên), NXB, Năm XB.
- **Sắp xếp linh hoạt:** Hỗ trợ 7 tiêu chí với chiều Tăng dần / Giảm dần.
- **Thống kê chuyên sâu:** Thống kê số lượng & tỷ lệ (%) theo Năm, Loại tạp chí, Nhà xuất bản, Tác giả.
- **Lưu trữ & Phân tích tệp:** Đọc/ghi cơ sở dữ liệu từ file văn bản theo cấu trúc chuẩn.

## 🛠️ Cấu trúc thư mục
```text
.
├── PBL/                     # Thư mục mã nguồn chính của dự án
│   ├── BaiBaoKH.h/.cpp      # Thực thể bài báo & nút danh sách liên kết
│   ├── TapChi.h/.cpp        # Thực thể thông tin tạp chí
│   ├── TacGia.h/.cpp        # Thực thể thông tin tác giả
│   ├── ThucThe.h            # Lớp cơ sở trừu tượng (Abstract class)
│   ├── String.h/.cpp        # Lớp String tự quản lý bộ nhớ động
│   ├── Search.h/.cpp        # Module thuật toán tìm kiếm
│   ├── Sort.h/.cpp          # Module thuật toán sắp xếp
│   ├── ThongKe.h/.cpp       # Module thống kê phân tích số liệu
│   ├── DuLieuFile.h/.cpp    # Module đọc/ghi tệp tin
│   ├── NhapLieu.h/.cpp      # Tiện ích nhập liệu an toàn
│   ├── DinhDang.h/.cpp      # Tiện ích căn chỉnh và kẻ bảng
│   ├── LoiNgoaiLe.h/.cpp    # Ngoại lệ tự định nghĩa
│   ├── main.cpp             # Giao diện menu và luồng chính
│   ├── dulieu_mau.txt       # Cơ sở dữ liệu mẫu (20 records)
│   └── build.ps1            # Script biên dịch dự án
├── records/                 # Các tệp bản ghi riêng lẻ (record_01 đến 20)
├── BAO_CAO_PBL2.md          # Báo cáo phân tích kiến trúc OOP & hoạt động
└── build.ps1                # Script biên dịch từ thư mục gốc
```

## 🚀 Hướng dẫn biên dịch và chạy
Yêu cầu: Đã cài đặt trình biên dịch `g++` (hỗ trợ C++11 trở lên).

### 1. Sử dụng PowerShell script:
```powershell
.\build.ps1 -Run
```

### 2. Biên dịch thủ công bằng g++:
```powershell
cd PBL
g++ -Wall -Wextra -std=c++11 -o main.exe BaiBaoKH.cpp DinhDang.cpp DuLieuFile.cpp LoiNgoaiLe.cpp NhapLieu.cpp Search.cpp Sort.cpp String.cpp TacGia.cpp TapChi.cpp ThongKe.cpp main.cpp
.\main.exe
```
