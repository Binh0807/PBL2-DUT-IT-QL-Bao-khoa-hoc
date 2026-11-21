# BÁO CÁO ĐỒ ÁN PBL2: HỆ THỐNG QUẢN LÝ BÀI BÁO KHOA HỌC
**Học phần:** Dự án Cơ sở Lập trình / Lập trình Hướng đối tượng (PBL2)  
**Ngôn ngữ thực hiện:** C++ (Chuẩn C++11, thuần thủ công không sử dụng thư viện STL)  
**Trình biên dịch kiểm thử:** `g++ -std=c++11 -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion`

---

## 1. TỔNG QUAN HỆ THỐNG & ĐẶC TẢ BÀI TOÁN

Hệ thống **Quản lý Bài báo Khoa học** được thiết kế và xây dựng theo phương pháp **Lập trình Hướng đối tượng (OOP)** trong C++ thuần (tự cài đặt `String`, mảng động, danh sách liên kết đơn và ngoại lệ tự định nghĩa). Chương trình quản lý **3 danh mục thực thể độc lập** liên kết với nhau qua mã định danh (`MaDinhDanh`):

### Đặc tả 3 thực thể dữ liệu:
1. **Tác giả (`Nguoi` → `TacGia`, mã `TG..`):**
   - Thuộc tính kế thừa từ `Nguoi` (và `ThucThe`): `MaDinhDanh`, `HoTen`, `DonVi`, `Email`, `SoDienThoai`, `DiaChi` (cho phép quản lý liên hệ đa kênh: Email, SĐT hoặc Địa chỉ, kiểm tra định dạng hợp lệ khi nhập).
   - Thuộc tính riêng của `TacGia`: `HocVi` (`GS.TS`, `PGS.TS`, `TS`, `ThS`...), `LinhVuc` nghiên cứu.
   - Ràng buộc toàn vẹn: không cho phép xóa tác giả nếu tác giả là tác giả duy nhất của một bài báo; nếu tham gia bài báo có nhiều tác giả, hệ thống hỏi xác nhận trước khi gỡ khỏi các bài báo rồi mới xóa.
2. **Tạp chí / Ấn phẩm (`TapChi`, mã `TC..`):**
   - Thuộc tính: `MaDinhDanh`, `TenTapChi`, `LoaiTapChi` (ví dụ: `Tap chi`, `Hoi nghi`), `NXB` (Nhà xuất bản).
   - Hỗ trợ sửa trực tiếp Tên tạp chí, Loại tạp chí, Nhà xuất bản; chặn xóa nếu còn bài báo đang tham chiếu `maTapChi`.
3. **Bài báo khoa học (`BaiBaoKH`, mã `BB..`):**
   - Thuộc tính: `MaDinhDanh`, `TenBaiBao`, `maTapChi` (liên kết tới `TapChi`), `soxuatban`, `tapxuatban`, `namxuatban` (`1900..2100`), danh sách mã tác giả (`dsMaTacGia[]`) và vai trò tương ứng (`dsVaiTro[]`).
   - Hỗ trợ sửa mọi trường của bài báo lẫn thông tin tạp chí liên kết; nhấn `Enter` khi sửa giữ nguyên giá trị cũ.

---

## 2. KIẾN TRÚC GỘP FILE THEO CHỨC NĂNG (10 NHÓM FILE)

Để tránh tràn lan quá nhiều file nhỏ lẻ khó quản lý, toàn bộ mã nguồn trong `PBL/` (và bản đồng bộ lược bỏ comment trong `PBL/Nhom10/`) được tổ chức gọn thành **10 nhóm file chức năng**:

| STT | Tên file | Chức năng & Các lớp bên trong |
| :-: | :--- | :--- |
| 1 | `String.h` / `String.cpp` | Kiểu chuỗi ký tự tự quản lý bộ nhớ động (`String`), thay thế `std::string`. |
| 2 | `ThucThe.h` | Lớp cơ sở trừu tượng `ThucThe` định nghĩa `MaDinhDanh` và 4 hàm thuần ảo đa hình (`Nhapthongtin`, `Xuatthongtin`, `Suathongtin`, `toDong`). |
| 3 | `TienIch.h` / `TienIch.cpp` | Nhóm 3 lớp tiện ích nền tảng: `LoiNgoaiLe` (ngoại lệ & tín hiệu hủy `taoHuy()`), `DinhDang` (căn lề, kẻ khung bảng, màu ANSI, chuẩn hóa mã), `NhapLieu` (nhập số/chuỗi/mã an toàn). |
| 4 | `TacGia.h` / `TacGia.cpp` | Cây kế thừa `ThucThe` → `Nguoi` → `TacGia` (DSLK tác giả) và lớp bao bọc `QuanLyTacGia`. |
| 5 | `TapChi.h` / `TapChi.cpp` | Lớp thực thể `TapChi` (kế thừa `ThucThe`, DSLK tạp chí) và lớp bao bọc `QuanLyTapChi`. |
| 6 | `BaiBaoKH.h` / `BaiBaoKH.cpp` | Lớp thực thể `BaiBaoKH` (kế thừa `ThucThe`, DSLK bài báo), `enum TieuChi` và lớp `QuanLyBaiBao`. |
| 7 | `Search.h` / `Search.cpp` | Module `Search`: tìm kiếm bài báo theo 13 tiêu chí, lọc đa điều kiện trên 16 trường, tra cứu tác giả/tạp chí và truy xuất chi tiết từ mã (`hoiTruyXuatNhanh()`). |
| 8 | `Sort.h` / `Sort.cpp` | Module `Sort`: sắp xếp danh sách liên kết `BaiBaoKH*` bằng tráo đổi con trỏ `next` và chèn có thứ tự (`addSorted`). |
| 9 | `ThongKe.h` / `ThongKe.cpp` | Module `ThongKe`: tính toán và hiển thị 4 bảng thống kê có khung viền và tiêu đề chuẩn (`STT \| Tieu de \| So luong \| Phan tram`). |
| 10 | `File.h` / `File.cpp` | Module `File`: đọc/ghi hệ thống 3 file trong `records/`, xuất danh sách đã lọc (`xuatDanhSach`), ghi an toàn `.tmp` + `.bak`, và cơ chế **sao lưu/khôi phục bộ nhớ `SaoLuuBoNho` (rollback)** chống mất dữ liệu cũ khi nạp file lỗi hoặc bị hủy. |
| 11 | `main.cpp` | Tầng giao diện console: hiển thị menu 11 chức năng chia 4 nhóm rõ ràng, điều phối luồng và kiểm tra lưu thay đổi trước khi thoát. |

### Cấu trúc thư mục dữ liệu `PBL/records/` (6 file chuẩn theo chức năng):
- **3 file cơ sở dữ liệu chính (tự động nạp khi khởi động):** `tacgia.txt` (50 tác giả), `tapchi.txt` (13 tạp chí), `baibao.txt` (25 bài báo).
- **3 file dữ liệu mẫu dùng để nhập bổ sung (Menu 11, mục 3–5):** `them_tacgia.txt` (`TG51..TG54`), `them_tapchi.txt` (`TC08, TC27, TC09, TC28`), `them_baibao.txt` (`BB031..BB034`).

---

## 3. MENU CHƯƠNG TRÌNH & GIẢI THÍCH MỤC ĐÍCH TỪNG CHỨC NĂNG

Menu chính được thiết kế gọn gàng thành **11 chức năng thuộc 4 nhóm nghiệp vụ**:

```text
+===============================================================================+
|            QUAN LY BAI BAO KHOA HOC (BB: 25 | TC: 13 | TG: 50)                |
+---------------------------------------+---------------------------------------+
| [ QUAN LY BAI BAO KHOA HOC ]          | [ TRA CUU, SAP XEP & THONG KE ]       |
|  1. Xem DS Bai bao & Chi tiet theo Ma |  7. Tim kiem Bai bao theo tieu chi    |
|  2. Them / Chen Bai bao moi           |  8. Loc Bai bao da dieu kien          |
|  3. Sua thong tin Bai bao             |  9. Sap xep danh sach Bai bao         |
|  4. Xoa Bai bao                       | 10. Thong ke du lieu (Bang thong ke)  |
+---------------------------------------+---------------------------------------+
| [ DANH MUC TAC GIA & TAP CHI ]        | [ TEP TIN DU LIEU & HE THONG ]        |
|  5. Quan ly danh muc Tac gia          | 11. Quan ly File du lieu (Nap / Luu)  |
|  6. Quan ly danh muc Tap chi          |  0. Thoat chuong trinh                |
+===============================================================================+
```

### Giải thích chi tiết từng menu sinh ra để làm gì:

1. **Menu 1 — Xem DS Bài báo & Chi tiết theo Mã:**
   - Hiển thị bảng 10 cột (`STT | Ma BB | Ten bai bao | Ma TC | Ten tap chi | Loai TC | So | Tap | Nam | Tac gia [Ma: Ten]`).
   - Ngay dưới bảng mở chế độ **`[TRUY XUAT TU MA]`** để gõ bất kỳ `Ma BB`, `Ma TC` hoặc `Ma TG` (hoặc chỉ nhập số) xem ngay hồ sơ chi tiết của bài báo, tạp chí hoặc tác giả liên quan.

2. **Menu 2 — Thêm / Chèn Bài báo mới (Menu con 1..4):**
   - Gom 4 thao tác nhập bài báo vào 1 menu (Thêm đầu, Thêm cuối, Chèn vị trí `k`, Chèn có thứ tự theo 1 trong 7 tiêu chí); hỗ trợ liên kết Tạp chí / Tác giả có sẵn hoặc tạo mới ngay tại chỗ; tự hoàn tác danh mục tạo tạm nếu người dùng hủy ngang.

3. **Menu 3 — Sửa thông tin Bài báo:**
   - Cập nhật thông tin bài báo theo `Ma BB` (Tên bài báo, Số XB, Tập XB, Năm XB, Đổi mã tạp chí, Thêm/Gỡ/Sửa vai trò tác giả, Sửa thông tin/loại tạp chí của bài báo). Nhấn `Enter` giữ nguyên giá trị cũ.

4. **Menu 4 — Xóa Bài báo (Menu con 1..5):**
   - Xóa đầu, Xóa cuối, Xóa vị trí `k`, Xóa theo `Ma BB`, hoặc Xóa toàn bộ danh sách (hiển thị chi tiết và hỏi xác nhận trước khi xóa).

5. **Menu 5 — Quản lý danh mục Tác giả (Menu con 1..5):**
   - In DS & truy xuất mã, Tra cứu theo 6 tiêu chí, Thêm/Ghi đè, Sửa thông tin (Enter giữ nguyên giá trị cũ), Xóa tác giả (có kiểm tra ràng buộc khóa ngoại với `BaiBaoKH`).

6. **Menu 6 — Quản lý danh mục Tạp chí (Menu con 1..5):**
   - In DS & truy xuất mã, Tra cứu theo 4 tiêu chí (`Ma TC`, `Ten TC`, `Loai TC`, `NXB`), Thêm/Ghi đè, Sửa thông tin (`Ten tap chi`, `Loai tap chi`, `NXB` — Enter giữ nguyên giá trị cũ), Xóa tạp chí (chặn xóa nếu còn bài báo tham chiếu `maTapChi`).

7. **Menu 7 — Tìm kiếm Bài báo theo tiêu chí (Menu con 1..13):**
   - Tra cứu nhanh các bài báo khớp **1 tiêu chí đơn lẻ** (`Ma BB`, `Ten BB`, `Ma/Ten/Don vi/Hoc vi/Linh vuc/Vai tro TG`, `Ma/Ten/Loai TC`, `NXB`, `Nam XB`).

8. **Menu 8 — Lọc Bài báo đa điều kiện (Menu con 1..16 trường lọc):**
   - Cho phép **lọc thu hẹp dần** qua nhiều điều kiện kết hợp (`AND`) trên 16 trường (bao gồm lọc khoảng `Số XB`, `Tập XB`, `Năm XB`).
   - **Chức năng `1. Xuat DS bai bao da loc (kem TG & TC lien quan) ra file` trong Menu Lọc xuất cái gì?**
     - Chỉ xuất **tập con các bài báo thỏa mãn điều kiện vừa lọc** (`dsLoc[0..soLoc-1]`) **kèm theo đúng các Tác giả và Tạp chí mà tập bài báo đó tham chiếu** ra tệp riêng `records/out_<ten>.txt`, phục vụ trích xuất báo cáo chuyên đề mà không ảnh hưởng CSDL gốc.

9. **Menu 9 — Sắp xếp danh sách Bài báo (7 tiêu chí × 2 chiều):**
   - Sắp xếp tăng/giảm dần theo `Ma BB`, `Ten BB`, `Ma TG dau tien`, `Ma TC`, `Ten tap chi`, `NXB`, `Nam XB` bằng đổi liên kết con trỏ.

10. **Menu 10 — Thống kê dữ liệu (Menu con 1..5):**
    - Hiển thị các bảng thống kê có khung và tiêu đề **`STT | Tieu de | So luong | Phan tram`** cùng dòng `TONG CONG`: (1) Theo năm xuất bản, (2) Theo loại tạp chí, (3) Theo nhà xuất bản, (4) Theo tác giả, (5) Xem tất cả bảng thống kê.

11. **Menu 11 — Quản lý File dữ liệu (`records/`, Menu con 1..6):**
    - (1–2) Nạp lại bộ 3 file mặc định hoặc tùy chọn; (3–5) Nhập bổ sung từng loại file riêng (`them_tacgia.txt`, `them_tapchi.txt`, `them_baibao.txt`) giữ nguyên dữ liệu cũ; (6) Lưu toàn bộ hệ thống ra bộ 3 file `out_tacgia.txt`, `out_tapchi.txt`, `out_baibao.txt`.
    - Mọi thao tác nạp/nhập đều có `SaoLuuBoNho` tự động khôi phục 100% dữ liệu cũ nếu đọc file thất bại, sai loại dữ liệu hoặc bị hủy giữa chừng.

12. **Menu 0 — Thoát chương trình:**
    - Kiểm tra `dbThayDoi` để hỏi lưu trước khi thoát và giải phóng toàn bộ bộ nhớ động trên Heap.

---

## 4. ỨNG DỤNG LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (OOP) & SƠ ĐỒ KIẾN TRÚC

1. **Tính trừu tượng & Đa hình (`ThucThe`):** Khai báo các phương thức thuần ảo `Nhapthongtin()`, `Xuatthongtin()`, `Suathongtin()`, `toDong()` và hàm hủy ảo `~ThucThe()`. Hàm `xemChiTiet(const ThucThe&)` và `ghiMotThucThe(FILE*, const ThucThe&)` thao tác thống nhất qua giao diện lớp cha.
2. **Tính kế thừa (`is-a`):** `ThucThe` → `Nguoi` → `TacGia`; `ThucThe` → `TapChi`; `ThucThe` → `BaiBaoKH`.
3. **Tính đóng gói & Toàn vẹn dữ liệu:** Setter kiểm tra rỗng, khoảng trắng, Email/SĐT, khoảng năm xuất bản (`1900..2100`); `TacGia::goBo()` và `TapChi::goBo()` kiểm tra ràng buộc khóa ngoại trước khi xóa.
4. **Quản lý bộ nhớ động (Rule of Three) & Giao dịch bộ nhớ:** `String` và `BaiBaoKH` cài đặt đầy đủ Destructor, Copy Constructor và `operator=`; `SaoLuuBoNho` sao lưu sâu và khôi phục nguyên vẹn 3 danh sách khi nạp file lỗi.

Sơ đồ lớp và sơ đồ quan hệ thực thể được lưu kèm tại:
- [PBL/diagram.puml](file:///d:/DATA/PBL2/PBL/diagram.puml) ([diagram.png](file:///d:/DATA/PBL2/PBL/diagram.png))
- [PBL/object_relationship.puml](file:///d:/DATA/PBL2/PBL/object_relationship.puml) ([object_relationship.png](file:///d:/DATA/PBL2/PBL/object_relationship.png))
