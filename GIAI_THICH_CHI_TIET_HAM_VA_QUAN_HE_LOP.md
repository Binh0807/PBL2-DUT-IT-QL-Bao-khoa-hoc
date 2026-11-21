# TÀI LIỆU GIẢI THÍCH CHI TIẾT CÁC HÀM, MỐI QUAN HỆ LỚP VÀ MỤC ĐÍCH TỪNG MENU
## ĐỒ ÁN PBL2: HỆ THỐNG QUẢN LÝ BÀI BÁO KHOA HỌC (C++)
*(Phiên bản cập nhật: gộp gọn 10 nhóm file chức năng, loại bỏ phân nhánh loại bài báo Hội nghị/Trong nước và các thuộc tính phụ thuộc, 11 chức năng menu chia 4 nhóm, bảo vệ dữ liệu bằng `SaoLuuBoNho`, bảng thống kê 4 cột `STT | Tieu de | So luong | Phan tram`)*

---

## 1. CẤU TRÚC FILE ĐÃ GỘP THEO CHỨC NĂNG (10 NHÓM FILE)

1. `String.h` / `String.cpp` — Kiểu chuỗi ký tự động tự cài đặt (`String`).
2. `ThucThe.h` — Lớp cơ sở trừu tượng (`ThucThe`) chứa `MaDinhDanh` và giao diện đa hình.
3. `TienIch.h` / `TienIch.cpp` — Gộp `LoiNgoaiLe`, `DinhDang`, `NhapLieu`.
4. `TacGia.h` / `TacGia.cpp` — Gộp cây kế thừa `Nguoi` → `TacGia` và lớp `QuanLyTacGia`.
5. `TapChi.h` / `TapChi.cpp` — Gộp lớp `TapChi` (4 trường `MaTapChi`, `TenTapChi`, `LoaiTapChi`, `NXB`) và lớp `QuanLyTapChi`.
6. `BaiBaoKH.h` / `BaiBaoKH.cpp` — Gộp lớp `BaiBaoKH` (`MaBaiBao`, `TenBaiBao`, `maTapChi`, `soxuatban`, `tapxuatban`, `namxuatban`, `dsMaTacGia[]`, `dsVaiTro[]`), `enum TieuChi` và lớp `QuanLyBaiBao`.
7. `Search.h` / `Search.cpp` — Tìm kiếm bài báo, lọc đa điều kiện, tra cứu tác giả/tạp chí và truy xuất chi tiết từ mã (`hoiTruyXuatNhanh`).
8. `Sort.h` / `Sort.cpp` — Sắp xếp và chèn có thứ tự danh sách liên kết `BaiBaoKH*`.
9. `ThongKe.h` / `ThongKe.cpp` — Thống kê dữ liệu theo năm, loại tạp chí, NXB, tác giả dưới dạng bảng có khung viền và tiêu đề (`STT | Tieu de | So luong | Phan tram`).
10. `File.h` / `File.cpp` — Đọc/ghi bộ 3 file dữ liệu trong `records/`, xuất kết quả lọc (`xuatDanhSach`), ghi an toàn `.tmp`/`.bak` và sao lưu khôi phục RAM (`SaoLuuBoNho`).
11. `main.cpp` — Tầng giao diện console: hiển thị menu 11 chức năng và điều phối các thao tác người dùng.

---

## 2. KIẾN TRÚC OOP & MỐI QUAN HỆ GIỮA CÁC LỚP

```mermaid
classDiagram
    direction TB
    class ThucThe {
        <<abstract>>
        #String MaDinhDanh
        +getID() String
        +setID(ma) void
        +Nhapthongtin() void*
        +Xuatthongtin() void*
        +Suathongtin() void*
        +toDong() String*
    }
    class Nguoi {
        #String HoTen
        #String DonVi
        #String Email
        #String SoDienThoai
        #String DiaChi
        #Nguoi* next
    }
    class TacGia {
        -String HocVi
        -String LinhVuc
        -static TacGia* head
        -static TacGia* tail
        -static int size
    }
    class TapChi {
        -String TenTapChi
        -String LoaiTapChi
        -String NXB
        -TapChi* next
        -static TapChi* head
        -static TapChi* tail
        -static int size
    }
    class BaiBaoKH {
        -String TenBaiBao
        -String maTapChi
        -int soxuatban
        -int tapxuatban
        -int namxuatban
        -String* dsMaTacGia
        -String* dsVaiTro
        -int soTacGia
        -BaiBaoKH* next
        -static BaiBaoKH* head
        -static BaiBaoKH* tail
        -static int size
    }

    ThucThe <|-- Nguoi
    Nguoi <|-- TacGia
    ThucThe <|-- TapChi
    ThucThe <|-- BaiBaoKH
    BaiBaoKH ..> TapChi : maTapChi (FK)
    BaiBaoKH ..> TacGia : dsMaTacGia[] (FK)
```

---

## 3. GIẢI THÍCH CHI TIẾT TỪNG MENU & CHỨC NĂNG SINH RA ĐỂ LÀM GÌ

| Menu | Tên chức năng | Sinh ra để làm gì? |
| :-: | :--- | :--- |
| **1** | **Xem DS Bai bao & Chi tiet theo Ma** | Hiển thị bảng 10 cột toàn bộ bài báo (`Ma BB`, `Ten bai bao`, `Ma TC`, `Ten tap chi`, `Loai TC`, `So`, `Tap`, `Nam`, `Tac gia [Ma: Ten]`), sau đó kích hoạt **`[TRUY XUAT TU MA]`** để gõ mã bất kỳ (`BB...`, `TC...`, `TG...` hoặc chỉ nhập số) xem ngay thông tin chi tiết của bài báo, tạp chí hoặc tác giả liên quan. |
| **2** | **Them / Chen Bai bao moi** | Gom 4 thao tác nhập bài báo mới vào 1 menu (1. Thêm đầu, 2. Thêm cuối, 3. Chèn tại vị trí `k`, 4. Chèn giữ đúng thứ tự sắp xếp theo 1 trong 7 tiêu chí). Nếu hủy ngang (`0`) sẽ hoàn tác các Tác giả/Tạp chí tạo tạm trong phiên nhập. |
| **3** | **Sua thong tin Bai bao** | Chỉnh sửa từng thuộc tính của bài báo (`Ten bai bao`, `So xuat ban`, `Tap xuat ban`, `Nam xuat ban`, `Doi ma tap chi`, thêm/gỡ/sửa vai trò tác giả, sửa thông tin/loại tạp chí của bài báo). Nhấn `Enter` giữ nguyên giá trị cũ. |
| **4** | **Xoa Bai bao** | Xóa bài báo theo 5 cách (đầu, cuối, vị trí `k`, theo `Ma BB`, xóa toàn bộ), luôn hiển thị chi tiết trước khi xác nhận xóa. |
| **5** | **Quan ly danh muc Tac gia** | Quản trị danh mục Tác giả độc lập (In bảng & truy xuất mã, Tra cứu theo 6 tiêu chí, Thêm/ghi đè, Sửa, Xóa có kiểm tra ràng buộc khóa ngoại với `BaiBaoKH`). |
| **6** | **Quan ly danh muc Tap chi** | Quản trị danh mục Tạp chí độc lập (In bảng & truy xuất mã, Tra cứu theo 4 tiêu chí `Ma TC / Ten TC / Loai TC / NXB`, Thêm/ghi đè, Sửa, Xóa có kiểm tra ràng buộc khóa ngoại với `BaiBaoKH`). |
| **7** | **Tim kiem Bai bao theo tieu chi** | Tra cứu nhanh các bài báo khớp **1 tiêu chí đơn lẻ** trong 13 tiêu chí (`Ma BB`, `Ten BB`, `Ma/Ten/Don vi/Hoc vi/Linh vuc/Vai tro TG`, `Ma/Ten/Loai TC`, `NXB`, `Nam XB`). |
| **8** | **Loc Bai bao da dieu kien** | Cho phép **lọc thu hẹp dần** danh sách bài báo qua nhiều điều kiện kết hợp (`AND`) trên 16 trường (bao gồm khoảng `So XB`, `Tap XB`, `Nam XB`). Mục **`1. Xuat DS bai bao da loc (kem TG & TC lien quan) ra file`** xuất riêng tập con bài báo vừa lọc kèm các Tác giả và Tạp chí mà chúng tham chiếu ra `records/out_<ten>.txt`. |
| **9** | **Sap xep danh sach Bai bao** | Sắp xếp lại trực tiếp danh sách liên kết bài báo (tăng hoặc giảm dần) theo 1 trong 7 tiêu chí, rồi in bảng kết quả và cho truy xuất nhanh từ mã. |
| **10** | **Thong ke du lieu (Bang thong ke)** | Phân tích số liệu bài báo và hiển thị thành **bảng kẻ khung 4 cột (`STT \| Tieu de \| So luong \| Phan tram`)** và dòng `TONG CONG`: (1) Theo năm XB, (2) Theo loại tạp chí, (3) Theo nhà xuất bản, (4) Theo tác giả tham gia, (5) Xem tất cả. |
| **11** | **Quan ly File du lieu (Nap / Luu)** | (1–2) Nạp lại bộ 3 file mặc định hoặc tùy chọn; (3–5) Nhập bổ sung từng loại file riêng (`them_tacgia.txt`, `them_tapchi.txt`, `them_baibao.txt`) giữ nguyên dữ liệu cũ; (6) Lưu toàn bộ hệ thống ra bộ 3 file `out_tacgia.txt`, `out_tapchi.txt`, `out_baibao.txt`. Mọi thao tác nạp/nhập đều có `SaoLuuBoNho` bảo vệ dữ liệu cũ nếu gặp lỗi hoặc hủy. |
| **0** | **Thoat chuong trinh** | Kiểm tra cờ `dbThayDoi` để hỏi lưu trước khi thoát và giải phóng toàn bộ bộ nhớ Heap. |

---

## 4. TỪ ĐIỂN CHI TIẾT CÁC MODULE

- **`String` (`String.h/.cpp`)**: Tự quản lý `char* data`, Rule of Three, `compare`, `toLower`, `toUpper`, `equalsIgnoreCase`, `containsIgnoreCase`, `trim`, `fromInt`, `getline`.
- **`ThucThe` (`ThucThe.h`)**: Lớp gốc trừu tượng giữ `MaDinhDanh` và 4 hàm thuần ảo.
- **`TienIch` (`TienIch.h/.cpp`)**: `LoiNgoaiLe`, `DinhDang` (căn trái/phải/giữa, kẻ khung bảng, chuẩn hóa mã), `NhapLieu` (đọc số, chuỗi, mã, xác nhận).
- **`TacGia` (`TacGia.h/.cpp`)**: `Nguoi` (`HoTen`, `DonVi`, `Email`, `SoDienThoai`, `DiaChi`), `TacGia` (`HocVi`, `LinhVuc`, DSLK tĩnh, `goBo()` kiểm tra ràng buộc), `QuanLyTacGia`.
- **`TapChi` (`TapChi.h/.cpp`)**: `TapChi` (`TenTapChi`, `LoaiTapChi`, `NXB`, DSLK tĩnh, `goBo()` chặn xóa khi còn bài báo tham chiếu), `QuanLyTapChi`.
- **`BaiBaoKH` (`BaiBaoKH.h/.cpp`)**: `BaiBaoKH` (`TenBaiBao`, `maTapChi`, `soxuatban`, `tapxuatban`, `namxuatban`, `dsMaTacGia[]`, `dsVaiTro[]`, Rule of Three, DSLK tĩnh), `QuanLyBaiBao`.
- **`Search` (`Search.h/.cpp`)**: 13 hàm tìm kiếm bài báo, `locBaiBao`, `traCuuTacGia`, `traCuuTapChi`, `truyXuatTheoMaBatKy`, `hoiTruyXuatNhanh`.
- **`Sort` (`Sort.h/.cpp`)**: `compare`, `sort` (Insertion Sort trên con trỏ `next`), `addSorted`.
- **`ThongKe` (`ThongKe.h/.cpp`)**: `inDauBangThongKe`, `inDongThongKe`, `inChanBangThongKe`, `ThongkeNam`, `ThongkeLoai`, `ThongkeNXB`, `ThongkeTacGia`.
- **`File` (`File.h/.cpp`)**: `SaoLuuBoNho` (RAII snapshot/rollback), `TapTinGhiAnToan` (`.tmp` + `.bak`), `docTacGiaTuFile`, `docTapChiTuFile`, `docBaiBaoTuFile`, `docHeThong`, `xuatHeThong`, `xuatDanhSach`.
