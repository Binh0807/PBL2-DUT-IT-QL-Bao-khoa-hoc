# TÀI LIỆU GIẢI THÍCH CHI TIẾT CÁC HÀM VÀ MỐI QUAN HỆ GIỮA CÁC LỚP
## ĐỒ ÁN PBL2: HỆ THỐNG QUẢN LÝ BÀI BÁO KHOA HỌC (C++)
*(Phiên bản cập nhật toàn diện theo kiến trúc mới nhất: 15 chức năng, thực thể Tác giả mở rộng Học vị & Vai trò, Module Lọc đa tiêu chí & Tra cứu tác giả, Module Quản lý tệp tin `File` trong `records/`)*

---

## MỤC LỤC
1. [TỔNG QUAN KIẾN TRÚC & MỐI QUAN HỆ GIỮA CÁC LỚP](#1-tổng-quan-kiến-trúc--mối-quan-hệ-giữa-các-lớp)
   - [1.1. Sơ đồ quan hệ lớp UML (Class Diagram)](#11-sơ-đồ-quan-hệ-lớp-uml-class-diagram)
   - [1.2. Phân tích chi tiết 5 loại quan hệ cốt lõi giữa các lớp](#12-phân-tích-chi-tiết-5-loại-quan-hệ-cốt-lõi-giữa-các-lớp)
   - [1.3. Ma trận tương tác và mức độ phụ thuộc giữa các lớp](#13-ma-trận-tương-tác-và-mức-độ-phụ-thuộc-giữa-các-lớp)
2. [MỐI QUAN HỆ VÀ SỰ PHỐI HỢP GIỮA CÁC HÀM LIÊN QUAN](#2-mối-quan-hệ-và-sự-phối-hợp-giữa-các-hàm-liên-quan)
   - [2.1. Đa hình động giữa hàm lớp cha `ThucThe` và các hàm lớp con](#21-đa-hình-động-giữa-hàm-lớp-cha-thucthe-và-các-hàm-lớp-con)
   - [2.2. Sự phối hợp giữa các hàm của `BaiBaoKH` với `TapChi` và `TacGia`](#22-sự-phối-hợp-giữa-các-hàm-của-baibaokh-với-tapchi-và-tacgia)
   - [2.3. Sự phối hợp giữa `BaiBaoKH` với module tra cứu & lọc `Search`](#23-sự-phối-hợp-giữa-baibaokh-với-module-tra-cứu--lọc-search)
   - [2.4. Sự phối hợp giữa `BaiBaoKH` với module sắp xếp `Sort`](#24-sự-phối-hợp-giữa-baibaokh-với-module-sắp-xếp-sort)
   - [2.5. Sự phối hợp giữa `BaiBaoKH` với module phân tích `ThongKe`](#25-sự-phối-hợp-giữa-baibaokh-với-module-phân-tích-thongke)
   - [2.6. Sự phối hợp giữa module lưu trữ `File` với `BaiBaoKH` và `ThucThe`](#26-sự-phối-hợp-giữa-module-lưu-trữ-file-với-baibaokh-và-thucthe)
   - [2.7. Cơ chế phối hợp kiểm soát nhập liệu và ngoại lệ (`NhapLieu` - `LoiNgoaiLe`)](#27-cơ-chế-phối-hợp-kiểm-soát-nhập-liệu-và-ngoại-lệ-nhaplieu---loingoaile)
   - [2.8. Cơ chế phối hợp định dạng hiển thị bảng 119 ký tự và menu 2 cột (`DinhDang`)](#28-cơ-chế-phối-hợp-định-dạng-hiển-thị-bảng-119-ký-tự-và-menu-2-cột-dinhdang)
3. [TỪ ĐIỂN TRA CỨU CHI TIẾT TỪNG HÀM TRONG TOÀN BỘ CHƯƠNG TRÌNH](#3-từ-điển-tra-cứu-chi-tiết-từng-hàm-trong-toàn-bộ-chương-trình)
   - [3.1. Lớp cơ sở trừu tượng `ThucThe`](#31-lớp-cơ-sở-trừu-tượng-thucthe)
   - [3.2. Lớp chuỗi ký tự tự tạo `String`](#32-lớp-chuỗi-ký-tự-tự-tạo-string)
   - [3.3. Lớp quản lý ngoại lệ `LoiNgoaiLe`](#33-lớp-quản-lý-ngoại-lệ-loingoaile)
   - [3.4. Lớp tiện ích nhập liệu an toàn `NhapLieu`](#34-lớp-tiện-ích-nhập-liệu-an-toàn-nhaplieu)
   - [3.5. Lớp tiện ích căn lề & kẻ bảng `DinhDang`](#35-lớp-tiện-ích-căn-lề--kẻ-bảng-dinhdang)
   - [3.6. Lớp thực thể `TapChi`](#36-lớp-thực-thể-tapchi)
   - [3.7. Lớp thực thể mở rộng `TacGia` (thêm Học vị & Vai trò)](#37-lớp-thực-thể-mở-rộng-tacgia-thêm-học-vị--vai-trò)
   - [3.8. Lớp thực thể trung tâm & Quản lý DSLK `BaiBaoKH`](#38-lớp-thực-thể-trung-tâm--quản-lý-dslk-baibaokh)
   - [3.9. Lớp nghiệp vụ tra cứu, lọc & tổng hợp `Search`](#39-lớp-nghiệp-vụ-tra-cứu-lọc--tổng-hợp-search)
   - [3.10. Lớp nghiệp vụ sắp xếp & chèn `Sort`](#310-lớp-nghiệp-vụ-sắp-xếp--chèn-sort)
   - [3.11. Lớp nghiệp vụ phân tích số liệu `ThongKe`](#311-lớp-nghiệp-vụ-phân-tích-số-liệu-thongke)
   - [3.12. Lớp xử lý tệp tin chuẩn hóa `File` (thư mục `records/`)](#312-lớp-xử-lý-tệp-tin-chuẩn-hóa-file-thư-mục-records)
   - [3.13. Module điều khiển giao diện dòng lệnh `main.cpp` (15 chức năng)](#313-module-điều-khiển-giao-diện-dòng-lệnh-maincpp-15-chức-năng)
4. [BIỂU ĐỒ TRÌNH TỰ MINH HỌA CÁC LUỒNG THỰC THI TIÊU BIỂU](#4-biểu-đồ-trình-tự-minh-họa-các-luồng-thực-thi-tiêu-biểu)
   - [4.1. Luồng Thêm bài báo mới vào DSLK](#41-luồng-thêm-bài-báo-mới-vào-dslk)
   - [4.2. Luồng Lọc bài báo đa trường & Xuất danh sách ra file](#42-luồng-lọc-bài-báo-đa-trường--xuất-danh-sách-ra-file)
   - [4.3. Luồng Tra cứu chi tiết tác giả & các bài báo đã góp mặt](#43-luồng-tra-cứu-chi-tiết-tác-giả--các-bài-báo-đã-góp-mặt)
   - [4.4. Luồng Sắp xếp danh sách bài báo (Exchange Sort hoán đổi dữ liệu)](#44-luồng-sắp-xếp-danh-sách-bài-báo-exchange-sort-hoán-đổi-dữ-liệu)
   - [4.5. Luồng Nạp dữ liệu từ tệp tin trong `records/`](#45-luồng-nạp-dữ-liệu-từ-tệp-tin-trong-records)

---

## 1. TỔNG QUAN KIẾN TRÚC & MỐI QUAN HỆ GIỮA CÁC LỚP

Hệ thống được thiết kế theo mô hình phân tầng hướng đối tượng (Layered Architecture), hoàn toàn thuần thủ công không sử dụng thư viện mẫu STL (`std::string`, `std::vector`, `std::list`). Mọi cấu trúc dữ liệu chuỗi và danh sách đều tự quản lý bằng con trỏ và mảng động trên bộ nhớ Heap.

### 1.1. Sơ đồ quan hệ lớp UML (Class Diagram)

```mermaid
classDiagram
    direction TB

    %% Lớp cơ sở trừu tượng
    class ThucThe {
        <<abstract>>
        +virtual ~ThucThe()
        +virtual getID() String*
        +virtual Nhapthongtin() void*
        +virtual Xuatthongtin() void*
        +virtual Suathongtin() void*
        +virtual toDong() String*
    }

    %% Các thực thể kế thừa từ ThucThe
    class TapChi {
        -String MaTapChi
        -String TenTapChi
        -String LoaiTapChi
        -String NXB
        +TapChi()
        +TapChi(ma, ten, loai, nxb)
        +getID() String
        +Nhapthongtin() void
        +Xuatthongtin() void
        +Suathongtin() void
        +toDong() String
    }

    class TacGia {
        -String MaTacGia
        -String TenTacGia
        -String DonVi
        -String Email
        -String HocVi
        -String VaiTro
        +TacGia()
        +TacGia(ma, ten, donvi, email, hocvi, vaitro)
        +getID() String
        +getHocVi() String
        +getVaiTro() String
        +Nhapthongtin() void
        +Xuatthongtin() void
        +Suathongtin() void
        +toDong() String
    }

    class BaiBaoKH {
        -String MaBaiBao
        -String TenBaiBao
        -int soxuatban
        -int tapxuatban
        -int namxuatban
        -TapChi tapChi
        -TacGia* dsTacGia
        -int soTacGia
        -BaiBaoKH* next
        -static BaiBaoKH* head
        -static BaiBaoKH* tail
        -static int size
        +getID() String
        +Nhapthongtin() void
        +Xuatthongtin() void
        +Suathongtin() void
        +toDong() String
        +xuatDong(stt) void
        +addfirst(bb) void$
        +addlast(bb) void$
        +add(k, bb) void$
        +remove(k) void$
        +removeID(ma) void$
        +editID(ma) void$
        +print() void$
    }

    %% Các lớp dịch vụ / thuật toán
    class Search {
        +searchID(ma) BaiBaoKH*$
        +searchName(ten) int$
        +searchAuthorDegree(hocVi) int$
        +searchAuthorRole(vaiTro) int$
        +xuatTatCaTacGia() void$
        +traCuuTacGia(tieuChi, tuKhoa) int$
        +locBaiBao(dsLoc, n, tieuChi, tuKhoa, tuSo, denSo) int$
    }

    class Sort {
        +sort(tieuchi, tang) void$
        +addSorted(bb, tieuchi, tang) void$
    }

    class ThongKe {
        +ThongkeNam() void$
        +ThongkeLoai() void$
        +ThongkeNXB() void$
        +ThongkeTacGia() void$
    }

    class File {
        +chuanHoaTenFile(ten) String$
        +docFile(ten) int$
        +themTuFile(ten, boQua) int$
        +xuatFile(ten) int$
        +xuatDanhSach(ten, ds, n) int$
    }

    %% Các lớp hạ tầng và tiện ích
    class String {
        -char* data
        -int length
        +size() int
        +toLower() String
        +containsIgnoreCase(key) bool
        +compare(other) int
    }

    class LoiNgoaiLe {
        -String thongBao
        -bool huy
        +what() String
        +laHuy() bool
        +taoHuy() LoiNgoaiLe$
    }

    class NhapLieu {
        +docSo(loiNhac, min, max) int$
        +docDong(loiNhac, ronge, cho0) String$
        +xacNhan(cauHoi) bool$
        +hoiTiepTuc(cauHoi) bool$
    }

    class DinhDang {
        +canTrai(s, w) String$
        +canPhai(val, w) String$
        +canGiua(s, w) String$
        +duongKe(doRong, n) String$
    }

    %% Mối quan hệ
    ThucThe <|-- TapChi : Kế thừa (Inheritance)
    ThucThe <|-- TacGia : Kế thừa (Inheritance)
    ThucThe <|-- BaiBaoKH : Kế thừa (Inheritance)

    BaiBaoKH *-- "1" TapChi : Hợp thành 1-1 (Composition)
    BaiBaoKH *-- "1..*" TacGia : Hợp thành 1-N mảng động (Composition)
    BaiBaoKH --> "0..1" BaiBaoKH : Tự liên kết next (Intrusive Linked List)

    Search ..> BaiBaoKH : Bạn bè / Truy cập dữ liệu (friend)
    Sort ..> BaiBaoKH : Bạn bè / Sắp xếp & Chèn (friend)
    ThongKe ..> BaiBaoKH : Bạn bè / Phân tích số liệu (friend)
    File ..> BaiBaoKH : Bạn bè / Đọc ghi danh sách (friend)
    File ..> ThucThe : Đa hình toDong()

    BaiBaoKH ..> NhapLieu : Dùng nhập an toàn
    TacGia ..> NhapLieu : Dùng nhập an toàn
    TapChi ..> NhapLieu : Dùng nhập an toàn

    BaiBaoKH ..> LoiNgoaiLe : Ném ngoại lệ
    TacGia ..> LoiNgoaiLe : Ném ngoại lệ
    TapChi ..> LoiNgoaiLe : Ném ngoại lệ
    File ..> LoiNgoaiLe : Ném ngoại lệ
    NhapLieu ..> LoiNgoaiLe : Ném ngoại lệ hủy/thoát
```

---

### 1.2. Phân tích chi tiết 5 loại quan hệ cốt lõi giữa các lớp

#### (1) Quan hệ Kế thừa (Inheritance - `is-a`)
- **Lớp cha:** `ThucThe` (Abstract Base Class - Lớp cơ sở trừu tượng).
- **Lớp con:** `TapChi`, `TacGia`, `BaiBaoKH` (kế thừa công khai `public ThucThe`).
- **Ý nghĩa & Bản chất:**
  - `ThucThe` đóng vai trò là một **Giao diện thuần túy (Interface)** trong C++, bắt buộc mọi đối tượng thực thể trong hệ thống phải cài đặt đủ 5 hành vi chuẩn:
    1. `getID()`: Lấy mã định danh duy nhất (Mã bài báo, Mã tạp chí, Mã tác giả).
    2. `Nhapthongtin()`: Nhập thông tin từ bàn phím console.
    3. `Xuatthongtin()`: Hiển thị chi tiết dữ liệu thực thể.
    4. `Suathongtin()`: Menu cập nhật từng thuộc tính nội bộ.
    5. `toDong()`: Tuần tự hóa (Serialize) dữ liệu thành một chuỗi bản ghi phân cách bằng ký tự `|` để lưu trữ tệp.
  - Cung cấp hàm hủy ảo `virtual ~ThucThe() {}`, đảm bảo cơ chế đa hình khi thu hồi vùng nhớ qua con trỏ lớp cơ sở `ThucThe*` sẽ kích hoạt chính xác hàm hủy của lớp con, chống triệt để rò rỉ bộ nhớ.

#### (2) Quan hệ Chứa / Hợp thành mạnh (Composition - `has-a`)
- **`BaiBaoKH` chứa `TapChi` (Quan hệ 1 - 1):** Mỗi bài báo khoa học xuất bản bắt buộc phải thuộc về một tạp chí khoa học nhất định. `TapChi` được lưu trữ dưới dạng biến giá trị (value object) trực tiếp bên trong `BaiBaoKH`. Vòng đời của `TapChi` gắn liền với `BaiBaoKH`: được tạo khi bài báo tạo và được giải phóng ngay khi bài báo bị hủy.
- **`BaiBaoKH` chứa danh sách `TacGia` (Quan hệ 1 - N):** Mỗi bài báo có một hoặc nhiều tác giả nghiên cứu (tối thiểu 1 tác giả). Danh sách này được quản lý qua con trỏ mảng động `TacGia* dsTacGia` và biến đếm `int soTacGia`.
  - Để đảm bảo tính an toàn bộ nhớ, `BaiBaoKH` tuân thủ nghiêm ngặt **Quy tắc bộ ba (Rule of Three)**:
    1. *Destructor:* Giải phóng mảng con trỏ động bằng `delete[] dsTacGia`.
    2. *Copy Constructor:* Tạo mảng độc lập mới và sao chép sâu (Deep Copy) từng tác giả.
    3. *Copy Assignment Operator (`operator=`):* Kiểm tra tự gán (`this == &other`), giải phóng vùng nhớ cũ trước khi cấp phát và sao chép vùng nhớ mới.

#### (3) Quan hệ Tự liên kết (Self-referential Association - DSLK Đơn Nhúng)
- Mỗi đối tượng `BaiBaoKH` vừa là thực thể lưu trữ dữ liệu, vừa đóng vai trò là một nút (Node) trong Danh sách liên kết đơn (Singly Linked List) nhờ thuộc tính con trỏ tự trỏ:
  ```cpp
  BaiBaoKH* next;
  ```
- Toàn bộ danh sách được quản lý tập trung thông qua 3 thuộc tính tĩnh (`static`):
  - `static BaiBaoKH* head`: Con trỏ trỏ đến phần tử đầu danh sách.
  - `static BaiBaoKH* tail`: Con trỏ trỏ đến phần tử cuối danh sách (giúp thao tác thêm cuối `addlast` đạt độ phức tạp $O(1)$).
  - `static int size`: Số lượng bài báo hiện có (truy vấn kích thước danh sách trong $O(1)$).

#### (4) Quan hệ Bạn bè (Friendship)
Trong lớp `BaiBaoKH`, 4 lớp dịch vụ độc lập được cấp quyền bạn bè:
```cpp
friend class Search;
friend class Sort;
friend class ThongKe;
friend class File;
```
- **Lý do thiết kế:**
  - Giữ vững tính bao đóng (Encapsulation): Không cần phải mở `public` con trỏ `head`, `tail`, `next` hoặc các thuộc tính nội bộ của bài báo ra bên ngoài.
  - Cho phép các module thuật toán chuyên biệt ([`Search`](file:///d:/DATA/PBL2/PBL/Search.h) tìm kiếm/lọc, [`Sort`](file:///d:/DATA/PBL2/PBL/Sort.h) sắp xếp, [`ThongKe`](file:///d:/DATA/PBL2/PBL/ThongKe.h) phân tích, [`File`](file:///d:/DATA/PBL2/PBL/File.h) lưu trữ) duyệt trực tiếp qua các node của danh sách liên kết và trích xuất dữ liệu với hiệu năng tối ưu nhất.

#### (5) Quan hệ Phụ thuộc & Tiện ích (Dependency / Usage)
- **`NhapLieu`:** Chống trôi dòng, đọc số nguyên có kiểm tra cận, cảnh báo lỗi và cho phép người dùng chọn Nhập lại hoặc Thoát tại chỗ.
- **`DinhDang`:** Căn lề chuỗi (trái, phải, giữa), cắt chuỗi gắn `...`, vẽ khung bảng dữ liệu 119 ký tự và khung menu 2 cột chuẩn.
- **`String`:** Lớp chuỗi thuần C++ thay thế `std::string`, là kiểu dữ liệu nền tảng xuyên suốt mọi thuộc tính văn bản của hệ thống.
- **`LoiNgoaiLe`:** Lớp ngoại lệ hướng đối tượng độc lập, hỗ trợ phân biệt lỗi nghiệp vụ và thao tác hủy có chủ đích của người dùng (`laHuy()`).

---

### 1.3. Ma trận tương tác và mức độ phụ thuộc giữa các lớp

| Lớp | Kế thừa từ | Chứa (Composition) | Tự liên kết | Trao quyền Friend cho | Phụ thuộc vào (Uses / Throws) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`ThucThe`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `String` |
| **`String`** | *(Không)* | `char* data` | *(Không)* | *(Toán tử >>, <<)* | `std::istream`, `std::ostream` |
| **`LoiNgoaiLe`**| *(Không)* | `String thongBao` | *(Không)* | *(Không)* | `String` |
| **`NhapLieu`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `String`, `LoiNgoaiLe` |
| **`DinhDang`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `String` |
| **`TapChi`** | `ThucThe` | *(Không)* | *(Không)* | *(Không)* | `String`, `NhapLieu`, `DinhDang`, `LoiNgoaiLe` |
| **`TacGia`** | `ThucThe` | *(Không)* | *(Không)* | *(Không)* | `String`, `NhapLieu`, `DinhDang`, `LoiNgoaiLe` |
| **`BaiBaoKH`** | `ThucThe` | `TapChi` (1-1), `TacGia*` (1-N) | `next` (DSLK) | `Search`, `Sort`, `ThongKe`, `File` | `String`, `NhapLieu`, `DinhDang`, `LoiNgoaiLe` |
| **`Search`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `BaiBaoKH`, `TacGia`, `TapChi`, `String`, `DinhDang` |
| **`Sort`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `BaiBaoKH`, `TieuChi`, `String`, `LoiNgoaiLe` |
| **`ThongKe`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `BaiBaoKH`, `String`, `DinhDang` |
| **`File`** | *(Không)* | *(Không)* | *(Không)* | *(Không)* | `BaiBaoKH`, `TacGia`, `TapChi`, `ThucThe`, `String`, `LoiNgoaiLe` |

---

## 2. MỐI QUAN HỆ VÀ SỰ PHỐI HỢP GIỮA CÁC HÀM LIÊN QUAN

### 2.1. Đa hình động giữa hàm lớp cha `ThucThe` và các hàm lớp con

1. **Cơ chế liên kết muộn (Late Binding qua Vtable):**
   - Trong `main.cpp`, các hàm tiện ích nhận tham chiếu lớp cơ sở:
     ```cpp
     static void xemChiTiet(const ThucThe& doiTuong) {
         doiTuong.Xuatthongtin(); // Gọi ảo đa hình tại Runtime
     }
     static void nhapBaiBaoMoi(BaiBaoKH& bb) {
         ThucThe& t = bb;
         t.Nhapthongtin();        // Gọi ảo qua tham chiếu ThucThe&
     }
     ```
   - Tại thời điểm chạy, con trỏ bảng ảo (`vptr`) sẽ trỏ chính xác đến hàm ghi đè của đối tượng thực tế (`BaiBaoKH::Xuatthongtin()`, `TapChi::Xuatthongtin()`, hoặc `TacGia::Xuatthongtin()`).
2. **Tuần tự hóa đa hình lưu trữ (`toDong()`):**
   - `TapChi::toDong()` xuất chuỗi 4 trường: `MaTC|TenTC|LoaiTC|NXB`.
   - `TacGia::toDong()` xuất chuỗi 6 trường mở rộng: `MaTG|TenTG|DonVi|Email|HocVi|VaiTro`.
   - `BaiBaoKH::toDong()` kết hợp thông tin bài báo, 4 trường của `TapChi::toDong()`, số XB, tập XB, năm XB thành dòng tiêu đề 9 trường chuẩn.
   - Hàm `ghiMotBaiBao(FILE* fp, const ThucThe& doiTuong)` trong `File.cpp` gọi `doiTuong.toDong()` hoàn toàn thông qua giao diện đa hình của `ThucThe`.

---

### 2.2. Sự phối hợp giữa các hàm của `BaiBaoKH` với `TapChi` và `TacGia`

`BaiBaoKH` đóng vai trò là lớp tổng hợp, điều phối toàn bộ vòng đời và hoạt động của `TapChi` và danh sách mảng động `TacGia`:

```mermaid
sequenceDiagram
    autonumber
    actor User as Người dùng
    participant BB as BaiBaoKH
    participant TC as TapChi
    participant TG as TacGia
    participant NL as NhapLieu

    User->>BB: Nhapthongtin()
    BB->>NL: docDong() -> Nhập MaBaiBao, TenBaiBao
    BB->>TC: tc.Nhapthongtin()
    TC->>NL: docDong() x 4 (Mã, Tên, Loại, NXB)
    TC-->>BB: Hoàn thành nhập tạp chí
    BB->>BB: setTapChi(tc)
    BB->>NL: docSo() -> SoXB, TapXB, NamXB, soTacGia
    loop Lặp từng tác giả từ 1 đến n
        BB->>BB: nhapMotTacGia(false)
        BB->>TG: tg.nhapThongTinVoiMa(maTG)
        TG->>NL: docDong() -> Tên, Đơn vị, Học vị, Vai trò, Email
        TG-->>BB: Trả về đối tượng tg hợp lệ
        BB->>BB: addTacGia(tg) (cấp phát mở rộng mảng)
    end
    BB-->>User: Hoàn tất nhập dữ liệu bài báo
```

1. **Phối hợp khi nhập liệu (`Nhapthongtin`):**
   - `BaiBaoKH::Nhapthongtin()` nhập mã bài báo (kiểm tra trùng mã toàn cục), nhập tên bài báo, sau đó tạo đối tượng `TapChi tc` và gọi `tc.Nhapthongtin()`.
   - Sau khi gán `setTapChi(tc)`, bài báo đọc số lượng tác giả và gọi vòng lặp `nhapMotTacGia(false)`. Từng tác giả được nhập họ tên, đơn vị, học vị (`TS`, `PGS.TS`...), vai trò (`Tac gia chinh`, `Dong tac gia`...) và email hợp lệ thông qua `tg.nhapThongTinVoiMa()`, rồi đưa vào mảng qua `addTacGia(tg)`.
2. **Phối hợp khi in dòng dữ liệu bảng (`xuatDong(stt)`):**
   - Để bảng dữ liệu gọn gàng và vừa khớp trên màn hình console (119 ký tự), `BaiBaoKH::xuatDong(stt)` in thông tin bài báo, tạp chí và tác giả đầu tiên trên dòng 1.
   - Nếu bài báo có nhiều tác giả ($soTacGia > 1$), hàm duyệt từ tác giả thứ 2 đến cuối, in các cột trước dưới dạng khoảng trắng rỗng và in mỗi tác giả trên một dòng riêng biệt, sau đó mới kẻ đường viền phân cách.
3. **Phối hợp khi cập nhật thông tin (`Suathongtin`):**
   - Khi chọn sửa tạp chí: gọi `tapChi.Suathongtin()`. Menu sửa của tạp chí tự thực thi độc lập.
   - Khi chọn sửa tác giả: gọi `suaTacGia(maTG)` $\to$ tìm thấy vị trí trong mảng và gọi `dsTacGia[vt].Suathongtin()`.

---

### 2.3. Sự phối hợp giữa `BaiBaoKH` với module tra cứu & lọc `Search`

Lớp `Search` được cấp quyền bạn bè (`friend`) nên có thể duyệt trực tiếp `BaiBaoKH::head`:

1. **Tra cứu đơn tiêu chí (`searchName`, `searchAuthorDegree`, `searchPublisher`...):**
   - Hàm phụ trợ `Search::inKetQuaBaiBao(key, loai)` duyệt từng node `p` trong DSLK. Khi tìm thấy bài báo khớp từ khóa, hàm in tiêu đề bảng `BaiBaoKH::printHeader()` (nếu là kết quả đầu tiên), gọi `p->xuatDong(++dem)` và đóng bảng bằng `BaiBaoKH::printFooter()`.
2. **Tổng hợp danh sách tất cả tác giả (`Search::xuatTatCaTacGia`):**
   - Duyệt qua tất cả các bài báo trong DSLK và mảng tác giả của từng bài.
   - Lọc bỏ các tác giả trùng mã, đếm tổng số bài báo mà mỗi tác giả đã tham gia (`soBB`), và in bảng danh sách tác giả phân biệt gồm 8 cột chuẩn hóa (`STT`, `Mã TG`, `Tên tác giả`, `Học vị`, `Vai trò`, `Đơn vị`, `Email`, `Số BB`).
3. **Tra cứu chi tiết tác giả (`Search::traCuuTacGia`):**
   - Tra cứu tác giả theo 6 tiêu chí (Mã, Tên, Đơn vị, Học vị, Vai trò, Email). Khi khớp, hàm in thông tin chi tiết qua `tg.Xuatthongtin()`, tổng số bài báo đã góp mặt và liệt kê danh sách từng bài báo kèm tên bài báo, năm XB và vai trò cụ thể trong bài báo đó.
4. **Lọc bài báo đa trường (`Search::locBaiBao` & `Search::khopDieuKienLoc`):**
   - Nhận mảng con trỏ `BaiBaoKH** dsLoc` và tiêu chí lọc (1 trong 15 trường: Mã BB, Tên BB, Mã TC, Tên TC, Loại TC, NXB, khoảng Số XB, khoảng Tập XB, khoảng Năm XB, Mã TG, Tên TG, Đơn vị, Học vị, Vai trò, Email).
   - Hàm duyệt mảng con trỏ, kiểm tra hàm `khopDieuKienLoc`, gom các phần tử thỏa mãn lên đầu mảng và in bảng kết quả dạng kẻ viền chuẩn.

---

### 2.4. Sự phối hợp giữa `BaiBaoKH` với module sắp xếp `Sort`

1. **Hàm so sánh `Sort::compare(a, b, tieuchi)`:**
   - Trích xuất trực tiếp các thuộc tính của 2 bài báo theo `tieuchi` (Mã BB, Tên BB, Mã tác giả đầu tiên, Mã TC, Tên TC, NXB, Năm XB) và thực hiện so sánh chuỗi hoặc số nguyên.
2. **Hàm hoán đổi dữ liệu `Sort::swapData(a, b)`:**
   - Thực hiện hoán đổi nội dung dữ liệu của 2 node mà không làm đứt gãy liên kết danh sách:
     ```cpp
     BaiBaoKH* nextA = a->next;
     BaiBaoKH* nextB = b->next;
     BaiBaoKH tmp = *a;
     *a = *b;           // Gọi toán tử gán sao chép sâu operator=
     *b = tmp;
     a->next = nextA;   // Khôi phục lại con trỏ liên kết gốc
     b->next = nextB;
     ```
3. **Hàm chèn có thứ tự `Sort::addSorted(bb, tieuchi, tang)`:**
   - Duyệt tìm vị trí thích hợp theo thứ tự sắp xếp: nếu ở đầu gọi `BaiBaoKH::addfirst(bb)`, nếu ở cuối gọi `BaiBaoKH::addlast(bb)`, nếu ở giữa gọi hàm nội bộ `BaiBaoKH::chenSau(cur, bb)`.

---

### 2.5. Sự phối hợp giữa `BaiBaoKH` với module phân tích `ThongKe`

- Các hàm `ThongkeNam()`, `ThongkeLoai()`, `ThongkeNXB()`, `ThongkeTacGia()` duyệt danh sách liên kết từ `head`, sử dụng mảng động tạm thời gom nhóm (Group by) các giá trị duy nhất và đếm tần suất xuất hiện.
- Gọi hàm nội bộ `inDongThongKe(nhom, soLuong, tongSo)` để tính tỷ lệ phần trăm:
  $$\text{Tỷ lệ (\%)} = \frac{\text{soLuong} \times 100}{\text{tong}}$$
- Kết hợp với `DinhDang::canTrai`, `DinhDang::canPhai` để hiển thị bảng phân tích số liệu trực quan, rõ ràng.

---

### 2.6. Sự phối hợp giữa module lưu trữ `File` với `BaiBaoKH` và `ThucThe`

Lớp `File` quản lý toàn bộ việc đọc/ghi dữ liệu tệp tin văn bản trong thư mục `records/`:

```
[ GHI FILE - xuatFile() / xuatDanhSach() ]
File::xuatFile() / xuatDanhSach()
  |-- Duyệt con trỏ bài báo p
  |     |-- ghiMotBaiBao(fp, *p)
  |     |     |-- p->toDong() -> Ghi 9 trường bài báo (kèm tạp chí)
  |     |     |-- Lặp j = 0..soTacGia-1: p->dsTacGia[j].toDong() (6 trường tác giả)
  |     |     |-- Ghi dòng kẻ phân cách "----------------------"
  |-- Đóng file an toàn qua struct TapTin (RAII)

[ ĐỌC FILE - themTuFile() / docFile() ]
File::themTuFile()
  |-- Đọc từng dòng: docDongFile()
  |-- Dòng 9 trường: Tạo BaiBaoKH, nạp TapChi và các trường số
  |-- Dòng 6 trường (hoặc 4 trường cũ): Tạo TacGia, gọi bb.addTacGia(tg)
  |-- Gặp bài báo tiếp theo hoặc hết file: Gọi BaiBaoKH::addlast(bb)
```

1. **Chuẩn hóa tên file tự động (`File::chuanHoaTenFile`):**
   - Loại bỏ đường dẫn thư mục nếu người dùng nhập dư thừa, tự động bổ sung đuôi `.txt` nếu chưa có, và tiền tố `"records/"`. Người dùng chỉ cần gõ tên (ví dụ: `ketqua_loc` hoặc `dulieu_moi`).
2. **Cơ chế RAII an toàn (`struct TapTin`):**
   - Bao đóng con trỏ `FILE*`. Destructor `~TapTin()` luôn tự động gọi `fclose()` khi thoát khỏi phạm vi hàm, đảm bảo tệp tin không bao giờ bị khóa hoặc rò rỉ bộ nhớ dù có ngoại lệ xảy ra.
3. **Tương thích ngược định dạng tác giả:**
   - Bộ phân tích cú pháp `File::themTuFile` hỗ trợ cả định dạng dòng tác giả 6 trường mới (`MaTG|TenTG|DonVi|Email|HocVi|VaiTro`) và định dạng 4 trường cũ (tự động gán mặc định học vị `"TS"` và vai trò `"Dong tac gia"`).
4. **Xuất danh sách đã lọc ra file mới (`File::xuatDanhSach`):**
   - Nhận mảng con trỏ `BaiBaoKH* const* ds` và kích thước `soLuong`, ghi danh sách các bài báo đã lọc ra một tệp tin văn bản hoàn chỉnh trong `records/`.

---

### 2.7. Cơ chế phối hợp kiểm soát nhập liệu và ngoại lệ (`NhapLieu` - `LoiNgoaiLe`)

Chương trình áp dụng nguyên lý **Kiểm tra hợp lệ tức thời tại chỗ (Immediate In-place Validation)**:

```
Người dùng nhập sai kiểu / ngoài phạm vi / trùng mã
                     |
                     v
       NhapLieu::hoiNhapLaiHayThoat()
                     |
       +-------------+-------------+
       |                           |
  Chọn 1 (Nhập lại)           Chọn 0 (Thoát)
       |                           |
  Tiếp tục vòng lặp          throw LoiNgoaiLe::taoHuy()
  yêu cầu nhập lại                 |
                                   v
                      Bắt tại catch trong main.cpp
                      (Hủy thao tác an toàn, không crash)
```

- Khi người dùng nhập chuỗi rỗng vào trường bắt buộc, nhập chữ vào ô số, nhập số ngoài khoảng, hoặc nhập `"0"` tại các lời nhắc có cờ thoát, phương thức sẽ gọi `NhapLieu::hoiNhapLaiHayThoat()`.
- Nếu chọn 0, hệ thống ném `LoiNgoaiLe::taoHuy()`. Khối `catch (const LoiNgoaiLe& e)` trong `main.cpp` nhận diện cờ `e.laHuy() == true`, lập tức đưa người dùng trở lại menu chính mà không phát sinh lỗi hay tắt ứng dụng đột ngột.

---

### 2.8. Cơ chế phối hợp định dạng hiển thị bảng 119 ký tự và menu 2 cột (`DinhDang`)

1. **Bảng bài báo 11 cột vừa khít màn hình console (119 ký tự):**
   - Mảng độ rộng cột: `DO_RONG[11] = { 3, 5, 17, 5, 12, 7, 2, 2, 4, 8, 26 }`.
   - `BaiBaoKH::printHeader()` và `BaiBaoKH::printFooter()` sử dụng `DinhDang::duongKe()` và `DinhDang::canGiua()`.
   - `BaiBaoKH::xuatDong(stt)` sử dụng `DinhDang::canTrai()` và `DinhDang::canPhai()`. Nếu dữ liệu dài hơn độ rộng cột, `canTrai` tự động cắt chuỗi và gắn `...`.
2. **Giao diện Menu 2 cột 15 chức năng (`main.cpp`):**
   - `main.cpp` hiển thị menu chính đối xứng 2 cột (mỗi cột rộng 33 ký tự) thông qua `DinhDang::inTieuDeMenu()`, `DinhDang::inDong2Cot()`, và `DinhDang::inChanMenu()`.
   - Tiêu đề menu hiển thị sĩ số bài báo hiện tại và cảnh báo trạng thái: `"(Hien co: N bai bao - Co thay doi chua luu)"`.

---

## 3. TỪ ĐIỂN TRA CỨU CHI TIẾT TỪNG HÀM TRONG TOÀN BỘ CHƯƠNG TRÌNH

---

### 3.1. Lớp cơ sở trừu tượng `ThucThe`
*File:* `ThucThe.h`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `virtual ~ThucThe()` | *(Destructor)* | Không | **Hàm hủy ảo:** Đảm bảo khi hủy đối tượng thực thể thông qua con trỏ lớp cha `ThucThe*`, destructor của lớp con (`BaiBaoKH`, `TapChi`, `TacGia`) được gọi đúng. |
| `virtual String getID() const = 0` | `String` | Không | **Thuần ảo:** Lấy mã định danh duy nhất của thực thể. |
| `virtual void Nhapthongtin() = 0` | `void` | Không | **Thuần ảo:** Nhập thông tin từ bàn phím. |
| `virtual void Xuatthongtin() const = 0`| `void` | Không | **Thuần ảo:** Xuất thông tin chi tiết ra màn hình. |
| `virtual void Suathongtin() = 0` | `void` | Không | **Thuần ảo:** Menu cập nhật thuộc tính đối tượng. |
| `virtual String toDong() const = 0` | `String` | Không | **Thuần ảo:** Chuyển đổi đối tượng thành chuỗi bản ghi ngăn cách bằng `\|` để lưu tệp. |

---

### 3.2. Lớp chuỗi ký tự tự tạo `String`
*File:* `String.h`, `String.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `void copy(const char* s)` *(private)* | `void` | `s`: C-string nguồn | Đo độ dài chuỗi `s`, cấp phát `data = new char[length + 1]`, chép ký tự và gắn `\0`. |
| `String()` | *(Constructor)* | Không | Khởi tạo chuỗi rỗng: `data = new char[1]`, `data[0] = '\0'`, `length = 0`. |
| `String(const char* s)` | *(Constructor)* | `s`: C-string | Khởi tạo từ chuỗi C-style. Nếu `s == nullptr` tạo chuỗi rỗng; ngược lại gọi `copy(s)`. |
| `String(const String& other)` | *(Copy Constructor)*| `other`: Chuỗi nguồn | Sao chép sâu đối tượng `other` qua `copy(other.data)`. |
| `~String()` | *(Destructor)* | Không | Giải phóng vùng nhớ `delete[] data; data = nullptr; length = 0;`. |
| `String& operator=(const String& other)` | `String&` | `other`: Chuỗi nguồn | Toán tử gán sao chép: kiểm tra tự gán, giải phóng vùng nhớ cũ và sao chép vùng nhớ mới. |
| `String& operator=(const char* s)` | `String&` | `s`: C-string nguồn | Gán chuỗi từ C-string: giải phóng vùng nhớ cũ và gọi `copy(s)`. |
| `int size() const` | `int` | Không | Trả về độ dài chuỗi ký tự (`length`). |
| `bool empty() const` | `bool` | Không | Trả về `true` nếu `length == 0`, ngược lại `false`. |
| `const char* c_str() const` | `const char*` | Không | Trả về con trỏ hằng `data` tương thích thư viện C chuẩn. |
| `char operator[](int index) const` | `char` | `index`: Chỉ số | Đọc ký tự tại vị trí `index` (phiên bản hằng). |
| `char& operator[](int index)` | `char&` | `index`: Chỉ số | Tham chiếu ký tự tại `index` để đọc hoặc ghi. |
| `int compare(const String& other) const`| `int` | `other`: Chuỗi so sánh | So sánh theo thứ tự từ điển ASCII. Trả về `< 0`, `> 0`, hoặc `0`. |
| `bool operator==(const String& other) const` | `bool` | `other`: Chuỗi so sánh | So sánh bằng: trả về `compare(other) == 0`. |
| `bool operator!=(const String& other) const` | `bool` | `other`: Chuỗi so sánh | So sánh khác: trả về `compare(other) != 0`. |
| `bool operator<(const String& other) const` | `bool` | `other`: Chuỗi so sánh | So sánh nhỏ hơn: trả về `compare(other) < 0`. |
| `bool operator>(const String& other) const` | `bool` | `other`: Chuỗi so sánh | So sánh lớn hơn: trả về `compare(other) > 0`. |
| `String operator+(const String& other) const` | `String` | `other`: Chuỗi nối sau | Nối 2 chuỗi: cấp phát mảng mới có kích thước bằng tổng 2 chuỗi và sao chép tuần tự. |
| `String operator+(const char* s) const` | `String` | `s`: C-string nối sau | Nối chuỗi `String` với chuỗi hằng C. |
| `String toLower() const` | `String` | Không | Trả về bản sao chuỗi mới đã chuyển toàn bộ ký tự hoa về chữ thường. |
| `bool equalsIgnoreCase(const String& other) const` | `bool` | `other`: Chuỗi so sánh | So sánh hai chuỗi không phân biệt hoa thường. |
| `bool containsIgnoreCase(const String& key) const` | `bool` | `key`: Từ khóa | Tìm kiếm chuỗi con không phân biệt hoa thường bằng thuật toán trượt cửa sổ. |
| `bool hasChar(char c) const` | `bool` | `c`: Ký tự cần tìm | Kiểm tra xem chuỗi có chứa ký tự `c` hay không. |
| `String substr(int start, int count) const` | `String` | `start`: Vị trí, `count`: Số ký tự | Trích xuất chuỗi con an toàn từ vị trí `start` với độ dài `count`. |
| `static String repeat(char c, int count)` | `String` | `c`: Ký tự, `count`: Số lần | Tạo chuỗi mới lặp lại `count` ký tự `c` liên tiếp. |
| `static String fromInt(int value)` | `String` | `value`: Số nguyên | Chuyển đổi số nguyên sang đối tượng chuỗi `String`. |
| `static bool getline(istream& in, String& s)` | `bool` | `in`: Luồng nhập, `s`: Chuỗi nhận | Đọc trọn vẹn 1 dòng từ luồng nhập (tự động nhân đôi bộ đệm khi chuỗi dài). |
| `friend istream& operator>>(istream& in, String& s)` | `istream&` | `in`: Luồng, `s`: Chuỗi nhận | Toán tử nhập từ luồng, đọc từ từ đầu tiên bỏ qua khoảng trắng. |
| `friend ostream& operator<<(ostream& out, const String& s)` | `ostream&` | `out`: Luồng, `s`: Chuỗi in | Toán tử xuất ra màn hình console `out << s.c_str()`. |

---

### 3.3. Lớp quản lý ngoại lệ `LoiNgoaiLe`
*File:* `LoiNgoaiLe.h`, `LoiNgoaiLe.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `LoiNgoaiLe(const String& thongBao, bool laHuy = false)` | *(Constructor)* | `thongBao`: Lời báo lỗi, `laHuy`: Cờ hủy | Khởi tạo đối tượng ngoại lệ kèm thông báo và trạng thái người dùng chủ động hủy. |
| `String what() const` | `String` | Không | Trả về nội dung thông báo lỗi `thongBao`. |
| `bool laHuy() const` | `bool` | Không | Trả về `true` nếu là thao tác hủy chủ động từ người dùng (nhập số 0 để thoát). |
| `static LoiNgoaiLe taoHuy()` | `LoiNgoaiLe` | Không | **Factory Method:** Tạo nhanh một đối tượng ngoại lệ hủy thao tác (`laHuy = true`). |

---

### 3.4. Lớp tiện ích nhập liệu an toàn `NhapLieu`
*File:* `NhapLieu.h`, `NhapLieu.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static void hoiNhapLaiHayThoat(const String& thongBaoLoi)` | `void` | `thongBaoLoi`: Lời báo lỗi | In cảnh báo và cho chọn: `1. Nhap lai` hoặc `0. Thoat`. Nếu chọn 0 thì ném `LoiNgoaiLe::taoHuy()`. |
| `static int docSo(const String& loiNhac, int nhoNhat, int lonNhat)` | `int` | `loiNhac`: Gợi ý, `nhoNhat`: Min, `lonNhat`: Max | Đọc dòng chuỗi, kiểm tra ký tự số, ép sang số nguyên và kiểm tra trong khoảng $[nhoNhat, lonNhat]$. Nếu sai gọi `hoiNhapLaiHayThoat()`. |
| `static String docDong(const String& loiNhac, bool choPhepRong, bool choPhep0DeThoat = false)` | `String` | `loiNhac`: Gợi ý, `choPhepRong`: Cờ rỗng, `choPhep0DeThoat`: Nhập 0 thoát | Đọc một dòng văn bản. Nếu `choPhep0DeThoat == true` và nhập `"0"`, lập tức ném `LoiNgoaiLe::taoHuy()`. Nếu bỏ trống trường bắt buộc, kích hoạt `hoiNhapLaiHayThoat()`. |
| `static bool xacNhan(const String& cauHoi)` | `bool` | `cauHoi`: Câu hỏi | Hiển thị câu hỏi `(1: Dong y, 0: Huy bo): `. Trả về `true` nếu nhập 1, `false` nếu nhập 0. |
| `static bool hoiTiepTuc(const String& cauHoi)` | `bool` | `cauHoi`: Câu hỏi | Hiển thị câu hỏi lặp lại `(1: Co, 0: Khong): `. Trả về `true` nếu chọn 1, `false` nếu chọn 0. |

---

### 3.5. Lớp tiện ích căn lề & kẻ bảng `DinhDang`
*File:* `DinhDang.h`, `DinhDang.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static String canTrai(const String& s, int w)` | `String` | `s`: Chuỗi, `w`: Độ rộng | Căn trái trong độ rộng `w`. Nếu chuỗi dài quá `w`, cắt bớt và gắn hậu tố `...`. |
| `static String canPhai(int giaTri, int w)` | `String` | `giaTri`: Số nguyên, `w`: Độ rộng | Chuyển số thành chuỗi và thêm khoảng trắng bên trái để căn phải trong độ rộng `w`. |
| `static String canGiua(const String& s, int w)` | `String` | `s`: Chuỗi, `w`: Độ rộng | Căn giữa chuỗi trong độ rộng `w` bằng cách chèn khoảng trắng đều hai bên. |
| `static String duongKe(const int* doRong, int soCot)` | `String` | `doRong`: Mảng cột, `soCot`: Số cột | Tạo chuỗi đường viền ngang dạng `+----+-------+...----+`. |
| `static void inTieuDeMenu(const String& tieuDe)` | `void` | `tieuDe`: Tiêu đề | In thanh viền kép `=...=`, in dòng tiêu đề căn giữa khung 69 ký tự và kẻ phân cách dưới. |
| `static void inDong1Cot(const String& noiDung)` | `void` | `noiDung`: Nội dung | In một dòng đơn toàn chiều rộng khung menu `\| <noiDung> \|`. |
| `static void inDong2Cot(const String& cotTrai, const String& cotPhai)` | `void` | `cotTrai`, `cotPhai`: Hai cột | In dòng menu 2 cột đối xứng (mỗi cột rộng 33 ký tự) ngăn cách bởi `\|`. |
| `static void inNganCach2Cot()` | `void` | Không | In đường kẻ ngang nét đứt ngăn cách giữa các nhóm chức năng trong menu 2 cột. |
| `static void inChanMenu()` | `void` | Không | In thanh viền kép kết thúc chân menu `=...=`. |

---

### 3.6. Lớp thực thể `TapChi`
*File:* `TapChi.h`, `TapChi.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static void kiemTraKhongRong(const String& s, const char* ten)` *(private)* | `void` | `s`: Chuỗi, `ten`: Tên trường | Kiểm tra nếu chuỗi rỗng thì ném ngoại lệ `LoiNgoaiLe`. |
| `TapChi()` | *(Constructor)* | Không | Khởi tạo mặc định: 4 trường chuỗi rỗng `""`. |
| `TapChi(String ma, String ten, String loai, String nxb)` | *(Constructor)* | 4 thuộc tính chuỗi | Khởi tạo đầy đủ và kiểm tra hợp lệ qua các hàm `set...`. |
| `String getMaTapChi() const` | `String` | Không | Getter: Trả về `MaTapChi`. |
| `String getTenTapChi() const` | `String` | Không | Getter: Trả về `TenTapChi`. |
| `String getLoaiTapChi() const` | `String` | Không | Getter: Trả về `LoaiTapChi`. |
| `String getNXB() const` | `String` | Không | Getter: Trả về `NXB`. |
| `void setMaTapChi(String ma)` | `void` | `ma`: Mã mới | Kiểm tra chuỗi không rỗng rồi gán `MaTapChi`. |
| `void setTenTapChi(String ten)` | `void` | `ten`: Tên mới | Kiểm tra chuỗi không rỗng rồi gán `TenTapChi`. |
| `void setLoaiTapChi(String loai)` | `void` | `loai`: Phân loại mới | Kiểm tra chuỗi không rỗng rồi gán `LoaiTapChi`. |
| `void setNXB(String nxb)` | `void` | `nxb`: Tên NXB mới | Kiểm tra chuỗi không rỗng rồi gán `NXB`. |
| `void Nhapthongtin() override` | `void` | Không | Đa hình nhập: Nhập Mã tạp chí, Tên, Loại, NXB qua `NhapLieu::docDong`. |
| `void Xuatthongtin() const override` | `void` | Không | Đa hình xuất: In chi tiết 4 thông tin tạp chí kèm nhãn. |
| `void Suathongtin() override` | `void` | Không | Đa hình sửa: Menu con sửa Tên tạp chí, Loại tạp chí, hoặc NXB. |
| `String getID() const override` | `String` | Không | Đa hình lấy mã: Trả về `MaTapChi`. |
| `String toDong() const override` | `String` | Không | Ghép chuỗi bản ghi `"MaTapChi\|TenTapChi\|LoaiTapChi\|NXB"`. |

---

### 3.7. Lớp thực thể mở rộng `TacGia` (thêm Học vị & Vai trò)
*File:* `TacGia.h`, `TacGia.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `void nhapEmailHopLe(const char* loiNhac)` *(private)* | `void` | `loiNhac`: Lời nhắc | Vòng lặp nhập email: kiểm tra chứa `@`, không ở đầu/cuối chuỗi và không chứa khoảng trắng. |
| `TacGia()` | *(Constructor)* | Không | Khởi tạo mặc định: các chuỗi rỗng `""`. |
| `TacGia(String ma, String ten, String donVi, String email, String hocVi = "TS", String vaiTro = "Dong tac gia")` | *(Constructor)* | 6 thông tin tác giả | Khởi tạo đầy đủ và kiểm tra tính hợp lệ dữ liệu qua các hàm `set...`. |
| `String getMaTacGia() const` | `String` | Không | Getter: Trả về mã tác giả (`MaTacGia`). |
| `String getTenTacGia() const` | `String` | Không | Getter: Trả về họ tên tác giả (`TenTacGia`). |
| `String getDonVi() const` | `String` | Không | Getter: Trả về đơn vị công tác (`DonVi`). |
| `String getEmail() const` | `String` | Không | Getter: Trả về địa chỉ email (`Email`). |
| `String getHocVi() const` | `String` | Không | Getter: Trả về học hàm/học vị (`HocVi`). |
| `String getVaiTro() const` | `String` | Không | Getter: Trả về vai trò trong bài báo (`VaiTro`). |
| `bool coDonVi() const` | `bool` | Không | Kiểm tra xem tác giả có khai báo đơn vị hay không (`!DonVi.empty()`). |
| `void setMaTacGia(String ma)` | `void` | `ma`: Mã mới | Kiểm tra chuỗi không rỗng rồi gán `MaTacGia`. |
| `void setTenTacGia(String ten)` | `void` | `ten`: Tên mới | Kiểm tra chuỗi không rỗng rồi gán `TenTacGia`. |
| `void setDonVi(String donVi)` | `void` | `donVi`: Đơn vị mới | Gán tên đơn vị công tác (cho phép để trống nếu là tác giả độc lập). |
| `void setEmail(String email)` | `void` | `email`: Email mới | Kiểm tra email chứa `@`, không ở biên, không chứa dấu cách; nếu sai ném `LoiNgoaiLe`. |
| `void setHocVi(String hocVi)` | `void` | `hocVi`: Học vị mới | Gán học vị (mặc định `"TS"` nếu chuỗi rỗng). |
| `void setVaiTro(String vaiTro)` | `void` | `vaiTro`: Vai trò mới | Gán vai trò (mặc định `"Dong tac gia"` nếu chuỗi rỗng). |
| `void nhapThongTinVoiMa(const String& maTG)` | `void` | `maTG`: Mã định danh | Gán mã có sẵn `setMaTacGia(maTG)`, sau đó nhập Tên, Đơn vị, Học vị, Vai trò và Email. |
| `void Nhapthongtin() override` | `void` | Không | Đa hình nhập: Nhập Mã tác giả, Tên, Đơn vị, Học vị, Vai trò và Email hợp lệ. |
| `void Xuatthongtin() const override` | `void` | Không | Đa hình xuất: In mã, tên, học vị, vai trò, đơn vị (hoặc `"(khong co)"`) và email. |
| `void Suathongtin() override` | `void` | Không | Đa hình sửa: Menu con sửa Tên, Đơn vị, Học vị, Vai trò, hoặc Email của tác giả. |
| `String getID() const override` | `String` | Không | Đa hình lấy mã: Trả về `MaTacGia`. |
| `String toDong() const override` | `String` | Không | Ghép 6 trường thành chuỗi bản ghi `"MaTG\|TenTG\|DonVi\|Email\|HocVi\|VaiTro"`. |

---

### 3.8. Lớp thực thể trung tâm & Quản lý DSLK `BaiBaoKH`
*File:* `BaiBaoKH.h`, `BaiBaoKH.cpp`

#### A. Nhóm Constructor, Destructor, Quản lý bộ nhớ
| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `void giaiPhong()` *(private)* | `void` | Không | Thu hồi mảng tác giả: `delete[] dsTacGia; dsTacGia = nullptr; soTacGia = 0;`. |
| `void sao(const BaiBaoKH& other)` *(private)* | `void` | `other`: Đối tượng nguồn | Sao chép sâu (Deep copy): cấp phát mảng tác giả mới và sao chép từng phần tử. |
| `void nhapMotTacGia(bool xacNhanTruocKhiLuu)` *(private)* | `void` | `xacNhanTruocKhiLuu`: Cờ xác nhận | Nhập 1 tác giả: kiểm tra trùng mã tác giả trong bài báo. Cho chọn ghi đè, nhập lại hoặc thoát. Gọi `tg.nhapThongTinVoiMa()`, hỏi xác nhận và gọi `addTacGia()` hoặc `ghiDeTacGia()`. |
| `BaiBaoKH()` | *(Constructor)* | Không | Khởi tạo bài báo rỗng: các trường số bằng 0, `dsTacGia = nullptr`, `next = nullptr`. |
| `BaiBaoKH(String ma, String ten, const TapChi& tc, int so, int tap, int nam, const TacGia* dsTG, int n)` | *(Constructor)* | Đầy đủ thông tin | Khởi tạo đầy đủ: gọi các hàm `set...`, kiểm tra $n \ge 1$ và nạp mảng tác giả qua `addTacGia`. |
| `BaiBaoKH(const BaiBaoKH& other)` | *(Copy Constructor)* | `other`: Nguồn | Khởi tạo sao chép sâu (Rule of Three): gọi hàm `sao(other)`. |
| `BaiBaoKH& operator=(const BaiBaoKH& other)` | `BaiBaoKH&` | `other`: Nguồn | Toán tử gán sao chép sâu (Rule of Three): kiểm tra tự gán, gọi `giaiPhong()`, gọi `sao(other)`. Giữ nguyên con trỏ `next`. |
| `~BaiBaoKH() override` | *(Destructor)* | Không | Thu hồi tài nguyên mảng tác giả qua `giaiPhong()`. |

#### B. Nhóm Getter / Setter & Phương thức Nghiệp vụ Tác giả
| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `String getMaBaiBao() const` | `String` | Không | Trả về `MaBaiBao`. |
| `String getTenBaiBao() const` | `String` | Không | Trả về `TenBaiBao`. |
| `int getSoxuatban() const` | `int` | Không | Trả về `soxuatban`. |
| `int getTapxuatban() const` | `int` | Không | Trả về `tapxuatban`. |
| `int getNamxuatban() const` | `int` | Không | Trả về `namxuatban`. |
| `const TapChi& getTapChi() const` | `const TapChi&` | Không | Trả về tham chiếu hằng đến đối tượng `tapChi`. |
| `int getSoTacGia() const` | `int` | Không | Trả về số lượng tác giả hiện có của bài báo (`soTacGia`). |
| `const TacGia& getTacGia(int i) const` | `const TacGia&` | `i`: Chỉ số | Trả về tham chiếu hằng đến tác giả thứ `i`. Nếu chỉ số ngoài đoạn $[0, soTacGia-1]$ ném `LoiNgoaiLe`. |
| `bool coTacGia(const String& maTG) const` | `bool` | `maTG`: Mã tác giả | Duyệt mảng `dsTacGia` kiểm tra xem bài báo có tác giả mang mã này không (không phân biệt hoa thường). |
| `String getDanhSachTenTacGia() const` | `String` | Không | Ghép họ tên của toàn bộ tác giả thành một chuỗi cách nhau bởi dấu phẩy. |
| `BaiBaoKH* getNext() const` | `BaiBaoKH*` | Không | Trả về con trỏ `next` trỏ đến bài báo kế tiếp trong DSLK. |
| `void setMaBaiBao(String ma)` | `void` | `ma`: Mã mới | Kiểm tra chuỗi không rỗng rồi gán `MaBaiBao`. |
| `void setTenBaiBao(String ten)` | `void` | `ten`: Tên mới | Kiểm tra chuỗi không rỗng rồi gán `TenBaiBao`. |
| `void setSoxuatban(int soXB)` | `void` | `soXB`: Số XB | Kiểm tra số dương ($soXB \ge 1$), nếu sai ném `LoiNgoaiLe`. |
| `void setTapxuatban(int tapXB)` | `void` | `tapXB`: Tập XB | Kiểm tra số dương ($tapXB \ge 1$), nếu sai ném `LoiNgoaiLe`. |
| `void setNamxuatban(int namXB)` | `void` | `namXB`: Năm XB | Kiểm tra năm hợp lệ ($1900 \le namXB \le 2100$), nếu sai ném `LoiNgoaiLe`. |
| `void setTapChi(const TapChi& tc)` | `void` | `tc`: Tạp chí | Kiểm tra mã tạp chí không rỗng rồi gán `tapChi = tc`. |
| `void addTacGia(const TacGia& tg)` | `void` | `tg`: Tác giả | Kiểm tra mã tác giả không rỗng và chưa tồn tại trong bài báo. Tái cấp phát mảng `soTacGia + 1` và thêm vào cuối. |
| `void ghiDeTacGia(const TacGia& tg)` | `void` | `tg`: Tác giả mới | Tìm tác giả có cùng mã trong mảng để cập nhật thông tin; nếu chưa có thì tự động gọi `addTacGia(tg)`. |
| `void removeTacGia(const String& maTG)`| `void` | `maTG`: Mã xóa | Xóa tác giả khỏi bài báo: kiểm tra nếu bài báo chỉ còn đúng 1 tác giả thì ném `LoiNgoaiLe` báo lỗi; ngược lại cấp phát mảng mới `soTacGia - 1` loại bỏ phần tử cần xóa. |
| `void suaTacGia(const String& maTG)` | `void` | `maTG`: Mã sửa | Tìm tác giả theo mã và kích hoạt menu sửa `dsTacGia[i].Suathongtin()`. |

#### C. Nhóm hàm Đa hình từ `ThucThe` & Xuất dòng bảng 119 ký tự
| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `void Nhapthongtin() override` | `void` | Không | Nhập mã BB (kiểm tra trùng mã toàn cục), tên BB, gọi `tapChi.Nhapthongtin()`, nhập số/tập/năm XB, và lặp gọi `nhapMotTacGia()` cho từng tác giả. |
| `void Xuatthongtin() const override` | `void` | Không | In chi tiết mọi trường của bài báo, thông tin tạp chí, và duyệt in chi tiết từng tác giả trong mảng. |
| `void Suathongtin() override` | `void` | Không | Menu con cập nhật: Tên bài báo, Số XB, Tập XB, Năm XB, Tạp chí, Thêm tác giả, Xóa tác giả, Sửa thông tin tác giả. |
| `void xuatDong(int stt) const` | `void` | `stt`: Số thứ tự | **In bảng 11 cột chuẩn 119 ký tự:** Dòng 1 in toàn bộ thông tin bài báo, tạp chí và tác giả đầu tiên. Nếu có nhiều tác giả, in mỗi tác giả trên một dòng riêng biệt phía dưới rồi mới kẻ đường ngăn cách. |
| `String getID() const override` | `String` | Không | Trả về `MaBaiBao`. |
| `String toDong() const override` | `String` | Không | Ghép 9 trường tiêu đề bài báo thành chuỗi `"MaBB\|TenBB\|MaTC\|TenTC\|LoaiTC\|NXB\|SoXB\|TapXB\|NamXB"`. |

#### D. Nhóm hàm tĩnh (`static`) Quản lý Danh sách liên kết đơn
| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static BaiBaoKH* taoNut(const BaiBaoKH& bb)` *(private)* | `BaiBaoKH*` | `bb`: Mẫu | Cấp phát nút mới trên Heap: `new BaiBaoKH(bb)`, đặt `next = nullptr`. |
| `static void kiemTra(const BaiBaoKH& bb)` *(private)* | `void` | `bb`: Mẫu | Kiểm tra mã BB không rỗng và bài báo phải có ít nhất 1 tác giả. |
| `static void goBo(BaiBaoKH* target)` *(private)* | `void` | `target`: Nút hủy | Ngắt liên kết `target->next = nullptr`, giải phóng `delete target`, giảm `size--`. |
| `static void chenSau(BaiBaoKH* cur, const BaiBaoKH& bb)` *(private)* | `void` | `cur`: Nút trước, `bb`: Bài báo | Tạo nút mới và chèn vào giữa `cur` và `cur->next`. Nếu `cur == tail` cập nhật `tail`. Tăng `size++`. |
| `static int getSize()` | `int` | Không | Trả về số lượng bài báo hiện có trong danh sách (`size`). |
| `static bool isEmpty()` | `bool` | Không | Kiểm tra danh sách rỗng (`head == nullptr`). |
| `static BaiBaoKH* getHead()` | `BaiBaoKH*` | Không | Trả về con trỏ `head`. |
| `static BaiBaoKH* getTail()` | `BaiBaoKH*` | Không | Trả về con trỏ `tail`. |
| `static BaiBaoKH* timID(const String& maBB)` | `BaiBaoKH*` | `maBB`: Mã tìm | Duyệt tuyến tính từ `head`. Trả về con trỏ tới node có mã trùng khớp, hoặc `nullptr` nếu không thấy. |
| `static void clear()` | `void` | Không | Duyệt giải phóng toàn bộ các node trên Heap, đặt `head = tail = nullptr; size = 0;`. |
| `static void addfirst(const BaiBaoKH& bb)` | `void` | `bb`: Bài báo | Chèn bài báo vào đầu danh sách, cập nhật lại `head`. Tăng `size++`. |
| `static void addlast(const BaiBaoKH& bb)` | `void` | `bb`: Bài báo | Chèn bài báo vào cuối danh sách ($O(1)$ nhờ con trỏ `tail`). Tăng `size++`. |
| `static void add(int k, const BaiBaoKH& bb)` | `void` | `k`: Vị trí, `bb`: Bài báo | Chèn bài báo vào vị trí thứ $k \in [1, size + 1]$. |
| `static void removefirst()` | `void` | Không | Xóa phần tử đầu tiên của danh sách, cập nhật `head`. |
| `static void removelast()` | `void` | Không | Xóa phần tử cuối cùng của danh sách, cập nhật `tail`. |
| `static void remove(int k)` | `void` | `k`: Vị trí | Xóa phần tử tại vị trí thứ $k \in [1, size]$. |
| `static void removeID(const String& maBB)` | `void` | `maBB`: Mã xóa | Tìm và xóa bài báo theo mã định danh. Nếu không tìm thấy ném `LoiNgoaiLe`. |
| `static void editID(const String& maBB)` | `void` | `maBB`: Mã sửa | Tìm bài báo theo mã và kích hoạt `p->Suathongtin()`. Nếu không thấy ném `LoiNgoaiLe`. |
| `static void print()` | `void` | Không | In toàn bộ danh sách bài báo ra màn hình dạng bảng 11 cột kẻ viền chuẩn 119 ký tự. |
| `static void printHeader()` | `void` | Không | Kẻ đường viền trên và in tiêu đề 11 cột được căn giữa chuẩn hóa. |
| `static void printFooter()` | `void` | Không | Kẻ đường viền kết thúc bảng dữ liệu. |

---

### 3.9. Lớp nghiệp vụ tra cứu, lọc & tổng hợp `Search`
*File:* `Search.h`, `Search.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static int inKetQuaBaiBao(const String& key, int loai)` *(private)* | `int` | `key`: Từ khóa, `loai`: Tiêu chí | Duyệt DSLK, kiểm tra khớp chuỗi theo `loai`. In header, gọi `p->xuatDong(++dem)`, in footer. Trả về số lượng bài báo tìm thấy. |
| `static bool khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo)` *(private)* | `bool` | `bb`: Bài báo, `tieuChi`: Tiêu chí, `tuKhoa`: Chuỗi, `tuSo`/`denSo`: Khoảng số | Kiểm tra xem bài báo `bb` có thỏa mãn tiêu chí lọc hay không (xét 15 trường: Mã BB, Tên BB, Mã TC, Tên TC, Loại TC, NXB, khoảng Số XB, khoảng Tập XB, khoảng Năm XB, Mã TG, Tên TG, Đơn vị, Học vị, Vai trò, Email). |
| `static BaiBaoKH* searchID(const String& maBB)` | `BaiBaoKH*` | `maBB`: Mã bài báo | Tìm kiếm chính xác bài báo theo mã định danh. Trả về con trỏ bài báo hoặc `nullptr`. |
| `static int searchName(const String& tenBB)` | `int` | `tenBB`: Tên bài báo | Tìm bài báo có tên chứa từ khóa `tenBB`. Trả về số lượng tìm thấy. |
| `static int searchAuthorID(const String& maTG)` | `int` | `maTG`: Mã tác giả | Tìm các bài báo có tác giả mang mã `maTG`. Trả về số lượng tìm thấy. |
| `static int searchAuthorName(const String& tenTG)` | `int` | `tenTG`: Tên tác giả | Tìm bài báo có tác giả mà tên chứa chuỗi `tenTG`. Trả về số lượng tìm thấy. |
| `static int searchAuthorUnit(const String& donVi)` | `int` | `donVi`: Tên đơn vị | Tìm bài báo có tác giả thuộc đơn vị nghiên cứu `donVi`. |
| `static int searchAuthorDegree(const String& hocVi)` | `int` | `hocVi`: Học vị | **(Mới):** Tìm các bài báo có tác giả mang học vị `hocVi` (`GS.TS`, `PGS.TS`, `TS`...). |
| `static int searchAuthorRole(const String& vaiTro)` | `int` | `vaiTro`: Vai trò | **(Mới):** Tìm các bài báo có tác giả giữ vai trò `vaiTro` (`Tac gia chinh`, `Tac gia lien he`...). |
| `static int searchJournalID(const String& maTC)` | `int` | `maTC`: Mã tạp chí | Tìm bài báo đăng trên tạp chí có mã `maTC`. |
| `static int searchJournalName(const String& tenTC)`| `int` | `tenTC`: Tên tạp chí | Tìm bài báo có tên tạp chí chứa từ khóa `tenTC`. |
| `static int searchPublisher(const String& nxb)` | `int` | `nxb`: Tên NXB | Tìm bài báo được phát hành bởi nhà xuất bản `nxb`. |
| `static int searchYear(int namXB)` | `int` | `namXB`: Năm XB | Tìm bài báo công bố trong năm cụ thể `namXB`. |
| `static void xuatTatCaTacGia()` | `void` | Không | **(Mới):** In bảng tổng hợp toàn bộ tác giả phân biệt (8 cột chuẩn: STT, Mã TG, Tên, Học vị, Vai trò, Đơn vị, Email) kèm **tổng số bài báo đã góp mặt**. |
| `static int traCuuTacGia(int tieuChi, const String& tuKhoa)` | `int` | `tieuChi`: 1..6, `tuKhoa`: Từ khóa | **(Mới):** Tra cứu chi tiết tác giả theo Mã, Tên, Đơn vị, Học vị, Vai trò hoặc Email. In thông tin chi tiết, số lượng bài báo và danh sách tên/năm/vai trò của từng bài báo tham gia. |
| `static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi, const String& tuKhoa, int tuSo = 0, int denSo = 0)` | `int` | Mảng con trỏ `dsLoc`, kích thước, tiêu chí, từ khóa, khoảng số | **(Mới):** Lọc bài báo theo bất kỳ trường nào trong 15 trường dữ liệu. Cập nhật lại mảng `dsLoc`, in bảng kẻ viền kết quả và trả về số lượng bài báo thỏa mãn. |

---

### 3.10. Lớp nghiệp vụ sắp xếp & chèn `Sort`
*File:* `Sort.h`, `Sort.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static int compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi)` *(private)* | `int` | `a`, `b`: Bài báo, `tieuchi`: Tiêu chí | So sánh 2 bài báo theo tiêu chí chọn (Mã, Tên, Tác giả đầu, Mã TC, Tên TC, NXB, Năm). Trả về âm, dương, hoặc 0. |
| `static void swapData(BaiBaoKH* a, BaiBaoKH* b)` *(private)* | `void` | `a`, `b`: Con trỏ node | Hoán đổi toàn bộ dữ liệu 2 node bằng toán tử gán sao chép sâu `operator=`, đồng thời giữ nguyên con trỏ liên kết `next`. |
| `static void sort(int tieuchi, bool tang)` | `void` | `tieuchi`: Tiêu chí, `tang`: Chiều tăng/giảm | Thuật toán Exchange Sort duyệt cặp node trong DSLK và gọi `swapData(i, j)` khi thứ tự vi phạm. |
| `static void addSorted(const BaiBaoKH& bb, int tieuchi, bool tang)` | `void` | `bb`: Bài báo, `tieuchi`, `tang` | Chèn bài báo vào danh sách đã có thứ tự sắp xếp bằng cách duyệt tìm vị trí logic và gọi `chenSau()`. |

---

### 3.11. Lớp nghiệp vụ phân tích số liệu `ThongKe`
*File:* `ThongKe.h`, `ThongKe.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static void inDongThongKe(const String& nhom, int soLuong, int tong)` *(private)* | `void` | `nhom`: Nhóm, `soLuong`: Số lượng, `tong`: Tổng | Tính tỷ lệ phần trăm $pct = (soLuong \times 100) / tong$ và in một dòng thống kê gồm Tên nhóm, Số lượng và Phần trăm. |
| `static void ThongkeNam()` | `void` | Không | Gom nhóm bài báo theo từng năm xuất bản, tính số lượng, tỷ lệ % và in bảng phân tích. |
| `static void ThongkeLoai()` | `void` | Không | Gom nhóm theo phân hạng tạp chí (`ISI-Q1`, `Scopus-Q1`, `Quoc gia`...), đếm số lượng và xuất bảng. |
| `static void ThongkeNXB()` | `void` | Không | Gom nhóm theo nhà xuất bản (`IEEE`, `Elsevier`, `Springer`...), đếm số lượng và xuất bảng. |
| `static void ThongkeTacGia()` | `void` | Không | Quét qua mọi tác giả của tất cả bài báo, tổng hợp số lượng công trình từng tác giả tham gia và xuất bảng. |

---

### 3.12. Lớp xử lý tệp tin chuẩn hóa `File` (thư mục `records/`)
*File:* `File.h`, `File.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static String chuanHoaTenFile(const String& tenFile)` | `String` | `tenFile`: Tên tệp nhập | Tự động loại bỏ thư mục thừa, gắn thêm đuôi `.txt` nếu thiếu và trỏ vào thư mục `"records/"`. |
| `static int docFile(const String& tenFile)` | `int` | `tenFile`: Tên tệp | Xóa toàn bộ danh sách cũ trong RAM qua `BaiBaoKH::clear()`, sau đó nạp mới toàn bộ từ tệp trong `records/`. Trả về số bài báo đã nạp. |
| `static int themTuFile(const String& tenFile, bool boQuaTrung = true)` | `int` | `tenFile`: Tệp nguồn, `boQuaTrung`: Cờ bỏ qua trùng mã | Đọc nối tiếp thêm bài báo từ tệp vào danh sách hiện hành. Hỗ trợ đọc cả dòng tác giả 6 trường mới và 4 trường cũ. Trả về số bài báo mới thêm. |
| `static int xuatFile(const String& tenFile)` | `int` | `tenFile`: Tệp đích | Xuất toàn bộ danh sách liên kết hiện tại ra tệp văn bản trong thư mục `records/`. Trả về số bài báo đã ghi. |
| `static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong)` | `int` | `tenFile`: Tệp đích, `ds`: Mảng con trỏ, `soLuong`: Số lượng | **(Mới):** Xuất mảng con trỏ các bài báo đã lọc ra một tệp tin văn bản mới hoàn chỉnh trong thư mục `records/`. |
| `static void xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb)` | `void` | `tenFile`: Tệp đích, `bb`: Bài báo | Mở tệp ở chế độ append (`"a"`), ghi thêm đúng 1 bài báo vào cuối tệp mà không làm ảnh hưởng dữ liệu cũ. |

---

### 3.13. Module điều khiển giao diện dòng lệnh `main.cpp` (15 chức năng)
*File:* `main.cpp`

| Tên hàm & Chữ ký | Kiểu trả về | Tham số | Ý nghĩa & Luồng hoạt động |
| :--- | :--- | :--- | :--- |
| `static void hienMenu()` | `void` | Không | Hiển thị menu chính 2 cột gồm đầy đủ 15 chức năng, sĩ số bài báo và trạng thái cảnh báo thay đổi chưa lưu (`dbThayDoi`). |
| `static void xemChiTiet(const ThucThe& doiTuong)` | `void` | `doiTuong`: Thực thể | Gọi ảo đa hình `doiTuong.Xuatthongtin()` qua tham chiếu lớp cơ sở trừu tượng `ThucThe&`. |
| `static void nhapBaiBaoMoi(BaiBaoKH& bb)` | `void` | `bb`: Bài báo | Ép kiểu tham chiếu sang `ThucThe&` và gọi đa hình `t.Nhapthongtin()`. |
| `static void chucNangThem(bool dau)` | `void` | `dau`: Đầu / Cuối | **Chức năng 2 & 3:** Nhập bài báo, xem trước, kiểm tra trùng mã (cho chọn ghi đè), hỏi xác nhận và đánh dấu `dbThayDoi = true`. |
| `static void chucNangChenViTri()` | `void` | Không | **Chức năng 4:** Nhập vị trí $k \in [1, size + 1]$ (nhập 0 thoát), nhập bài báo và gọi `BaiBaoKH::add(k, bb)`. |
| `static void chucNangChenCoThuTu()` | `void` | Không | **Chức năng 5:** Chọn 1 trong 7 tiêu chí và chiều tăng/giảm, nhập bài báo và gọi `Sort::addSorted()`. |
| `static void chucNangTimKiem()` | `void` | Không | **Chức năng 6:** Menu con 11 tiêu chí tra cứu (Mã BB, Tên BB, Mã TG, Tên TG, Đơn vị, Học vị, Vai trò, Mã TC, Tên TC, NXB, Năm XB). Giữ người dùng ở lại menu tìm kiếm cho đến khi chọn 0. |
| `static void napDanhSachConTro(BaiBaoKH** ds, int& soLuong)` | `void` | `ds`: Mảng con trỏ nhận, `soLuong`: Số lượng | Trích xuất toàn bộ con trỏ các node trong DSLK sang mảng con trỏ phục vụ cho module Lọc dữ liệu. |
| `static void xuatKetQuaLocRaFile(BaiBaoKH* const* dsLoc, int soLoc)` | `void` | `dsLoc`: Mảng con trỏ đã lọc, `soLoc`: Số lượng | Nhập tên tệp mới, hỏi xác nhận và gọi `File::xuatDanhSach()` để xuất kết quả lọc ra file trong `records/`. |
| `static void chucNangLoc()` | `void` | Không | **Chức năng 7 (Mới):** Lọc bài báo đa trường (15 trường dữ liệu). Cho phép: 1. Xuất dữ liệu đã lọc ra file mới; 2. Lọc tiếp trên danh sách hiện tại (lọc kết hợp nhiều điều kiện); 3. Đặt lại bộ lọc. |
| `static void chucNangSapXep()` | `void` | Không | **Chức năng 8:** Menu con chọn tiêu chí (1..7) và chiều sắp xếp. Sắp xếp, in kết quả và giữ người dùng ở lại menu sắp xếp. |
| `static void chucNangTacGia()` | `void` | Không | **Chức năng 9 (Mới):** Menu con quản lý tác giả: 1. Xuất danh sách tất cả tác giả kèm số bài báo; 2..7. Tra cứu chi tiết tác giả theo Mã, Tên, Đơn vị, Học vị, Vai trò, hoặc Email. |
| `static void chucNangXoa()` | `void` | Không | **Chức năng 10:** Menu con 5 cơ chế xóa (Đầu, Cuối, Vị trí $k$, Theo mã bài báo, Xóa toàn bộ). Xem trước, hỏi xác nhận và cập nhật `dbThayDoi = true`. |
| `static void chucNangSua()` | `void` | Không | **Chức năng 11:** Nhập mã bài báo cần sửa, gọi `BaiBaoKH::editID(ma)` mở menu con sửa đa cấp từng trường. |
| `static void chucNangThongKe()` | `void` | Không | **Chức năng 12:** Menu con chọn thống kê theo Năm, Loại tạp chí, NXB, Tác giả, hoặc xuất trọn bộ 4 bảng phân tích. |
| `static void chucNangXuatFile()` | `void` | Không | **Chức năng 13:** Xuất toàn bộ DSLK ra file trong `records/`. Khi thành công đặt lại `dbThayDoi = false`. |
| `static void chucNangNapLaiFile()` | `void` | Không | **Chức năng 14:** Cảnh báo xóa dữ liệu hiện hành trong RAM, hỏi xác nhận và gọi `File::docFile()`. |
| `static void chucNangNapThemFile()` | `void` | Không | **Chức năng 15:** Nhập tên file bổ sung và gọi `File::themTuFile()` với cờ tự động bỏ qua bài trùng mã. |
| `int main()` | `int` | Không | **Điểm khởi nhập:** Nạp file mặc định `records/dulieu_mau.txt`, kích hoạt vòng lặp nhận lệnh 0..15 trong khối `try-catch`, kiểm tra cảnh báo dữ liệu chưa lưu trước khi thoát và gọi `BaiBaoKH::clear()`. |

---

## 4. BIỂU ĐỒ TRÌNH TỰ MINH HỌA CÁC LUỒNG THỰC THI TIÊU BIỂU

### 4.1. Luồng Thêm bài báo mới vào DSLK

```mermaid
sequenceDiagram
    autonumber
    actor User as Người dùng
    participant Main as main.cpp (chucNangThem)
    participant BB as bb: BaiBaoKH
    participant TC as tc: TapChi
    participant TG as tg: TacGia
    participant NL as NhapLieu
    participant DSLK as BaiBaoKH (DSLK tĩnh)

    User->>Main: Chọn chức năng 3 (Thêm vào cuối danh sách)
    Main->>BB: nhapBaiBaoMoi(bb)
    BB->>NL: docDong("Nhap ma bai bao: ")
    NL-->>BB: "BB21"
    BB->>DSLK: timID("BB21")
    DSLK-->>BB: nullptr (mã hợp lệ, chưa tồn tại)
    BB->>NL: docDong("Nhap ten bai bao: ")
    NL-->>BB: Tiêu đề nghiên cứu
    BB->>TC: tc.Nhapthongtin()
    TC->>NL: docDong() x 4 (Mã TC, Tên TC, Loại TC, NXB)
    TC-->>BB: Hoàn thành đối tượng tc
    BB->>BB: setTapChi(tc)
    BB->>NL: docSo() -> SoXB, TapXB, NamXB, soTacGia
    loop Lặp từng tác giả
        BB->>TG: tg.nhapThongTinVoiMa(maTG)
        TG->>NL: docDong() x 5 (Tên, Đơn vị, Học vị, Vai trò, Email)
        TG-->>BB: Đối tượng tg hoàn chỉnh
        BB->>BB: addTacGia(tg) (mở rộng mảng động)
    end
    Main->>Main: xemChiTiet(bb) -> bb.Xuatthongtin()
    Main->>NL: xacNhan("Xac nhan them bai bao 'BB21'?")
    User->>NL: 1 (Đồng ý)
    NL-->>Main: true
    Main->>DSLK: BaiBaoKH::addlast(bb)
    DSLK->>DSLK: Gắn node vào tail, tail = tail->next, size++
    Note over Main: dbThayDoi = true (Đánh dấu có thay đổi)
    Main-->>User: Thông báo "Da them bai bao 'BB21'"
```

---

### 4.2. Luồng Lọc bài báo đa trường & Xuất danh sách ra file

```mermaid
sequenceDiagram
    autonumber
    actor User as Người dùng
    participant Main as main.cpp (chucNangLoc)
    participant Search as Search
    participant File as File
    participant DSLK as BaiBaoKH (DSLK tĩnh)

    User->>Main: Chọn chức năng 7 (Lọc bài báo)
    Main->>Main: napDanhSachConTro(dsLoc, soLoc) (lấy toàn bộ con trỏ từ DSLK)
    Main->>User: Hiển thị Menu 15 trường lọc
    User->>Main: Chọn trường 13 (Học vị tác giả) và nhập từ khóa "PGS.TS"
    Main->>Search: locBaiBao(dsLoc, soLoc, 13, "PGS.TS", 0, 0)
    loop Duyệt từng con trỏ trong dsLoc
        Search->>Search: khopDieuKienLoc(*dsLoc[i], 13, "PGS.TS", 0, 0)
        Note over Search: Kiểm tra mảng tác giả xem có ai mang học vị "PGS.TS"
    end
    Search->>DSLK: printHeader()
    loop In các bài báo thỏa mãn
        Search->>DSLK: dsLoc[i]->xuatDong(stt++)
    end
    Search->>DSLK: printFooter()
    Search-->>Main: Trả về số lượng bài báo thỏa mãn (ví dụ 6 bài)
    Main->>User: Menu thao tác: 1. Xuất file  2. Lọc tiếp  3. Đặt lại  0. Thoát
    User->>Main: Chọn 1 (Xuất dữ liệu ra file)
    Main->>User: Nhập tên file "ds_pgs"
    Main->>File: File::chuanHoaTenFile("ds_pgs") -> "records/ds_pgs.txt"
    Main->>File: File::xuatDanhSach("records/ds_pgs.txt", dsLoc, 6)
    File-->>Main: Đã ghi 6 bài báo vào file
    Main-->>User: Thông báo xuất tệp thành công trong thư mục records/
```

---

### 4.3. Luồng Tra cứu chi tiết tác giả & các bài báo đã góp mặt

```mermaid
sequenceDiagram
    autonumber
    actor User as Người dùng
    participant Main as main.cpp (chucNangTacGia)
    participant Search as Search
    participant DSLK as BaiBaoKH (DSLK tĩnh)

    User->>Main: Chọn chức năng 9 (Tra cứu & DS Tác giả)
    User->>Main: Chọn menu con 2 (Tra cứu theo Mã tác giả) và nhập "TG01"
    Main->>Search: traCuuTacGia(1, "TG01")
    loop Duyệt qua từng bài báo và mảng tác giả trong DSLK
        opt Tác giả khớp mã "TG01" và chưa xử lý trùng
            Search->>Search: tg.Xuatthongtin() (In mã, tên, học vị, vai trò, đơn vị, email)
            Search->>DSLK: Duyệt đếm số bài báo mà TG01 tham gia
            Search-->>User: In "So bai bao da gop mat: 3 bài báo"
            loop Duyệt tìm từng bài báo có TG01
                Search-->>User: In "  + [MaBB] TenBB (Tap chi, Nam - Vai tro: ...)"
            end
        end
    end
    Search-->>Main: Trả về số lượng tác giả khớp
    Main-->>User: Kết thúc hiển thị, giữ người dùng ở menu tác giả
```

---

### 4.4. Luồng Sắp xếp danh sách bài báo (Exchange Sort hoán đổi dữ liệu)

```mermaid
sequenceDiagram
    autonumber
    actor User as Người dùng
    participant Main as main.cpp (chucNangSapXep)
    participant Sort as Sort
    participant DSLK as BaiBaoKH (DSLK tĩnh)

    User->>Main: Chọn chức năng 8, chọn tiêu chí 7 (Theo Năm) và chiều Giảm dần
    Main->>Sort: Sort::sort(THEO_NAM, false)
    loop Duyệt cặp con trỏ i và j trong DSLK
        Sort->>Sort: compare(*i, *j, THEO_NAM)
        opt Nếu i->namxuatban < j->namxuatban (sai thứ tự giảm dần)
            Sort->>Sort: swapData(i, j)
            Note over Sort: Hoán đổi nội dung qua toán tử =<br/>và khôi phục lại con trỏ next
        end
    end
    Sort-->>Main: Hoàn tất sắp xếp
    Main->>DSLK: BaiBaoKH::print() (In bảng kết quả 119 ký tự)
    Note over Main: Giữ người dùng ở lại menu sắp xếp
```

---

### 4.5. Luồng Nạp dữ liệu từ tệp tin trong `records/`

```mermaid
sequenceDiagram
    autonumber
    participant Main as main.cpp
    participant File as File
    participant DSLK as BaiBaoKH (DSLK tĩnh)
    participant BB as BaiBaoKH tạm thời

    Main->>File: File::docFile("records/dulieu_mau.txt")
    File->>DSLK: BaiBaoKH::clear() (Xóa sạch toàn bộ node cũ trên Heap)
    File->>File: Mở file qua struct TapTin (fopen)
    loop Đọc từng dòng qua docDongFile()
        alt Dòng 9 trường (Tiêu đề bài báo)
            File->>BB: Tạo BaiBaoKH mới, gán TapChi và các trường số
        else Dòng 6 trường (Tác giả mở rộng)
            File->>BB: Tạo TacGia(ma, ten, dv, email, hocVi, vaiTro), gọi BB.addTacGia(tg)
        else Dòng 4 trường (Tác giả cũ tương thích ngược)
            File->>BB: Tạo TacGia(ma, ten, dv, email, "TS", "Dong tac gia"), gọi BB.addTacGia(tg)
        else Gặp dòng kẻ '-------' hoặc bài báo tiếp theo
            File->>DSLK: BaiBaoKH::addlast(BB) (Thêm vào cuối DSLK)
        end
    end
    File->>File: ~TapTin() tự động gọi fclose()
    File-->>Main: Trả về tổng số bài báo đã nạp thành công
```

---

## 5. TỔNG KẾT

Tài liệu này đã phản ánh trọn vẹn và chuẩn xác 100% hiện trạng mã nguồn dự án:
1. **Kiến trúc đối tượng:** Bao quát cây kế thừa đa hình từ `ThucThe`, quan hệ hợp thành mạnh mẽ của `TapChi` và danh sách mảng động `TacGia` trong `BaiBaoKH`, cơ chế danh sách liên kết đơn nhúng (`head`, `tail`, `size`, `next`), cùng quan hệ bạn bè (`friend`) với 4 module nghiệp vụ chuyên biệt.
2. **Các mở rộng nghiệp vụ mới:**
   - Thực thể [`TacGia`](file:///d:/DATA/PBL2/PBL/TacGia.h) hoàn thiện với 6 trường thông tin, tích hợp Học vị và Vai trò.
   - Module tra cứu [`Search`](file:///d:/DATA/PBL2/PBL/Search.h) mở rộng 11 tiêu chí tìm kiếm, bảng tổng hợp tác giả phân biệt, tra cứu chi tiết tác giả kèm danh sách bài báo tham gia, và thuật toán lọc bài báo đa tiêu chí trên 15 trường.
   - Module tệp tin [`File`](file:///d:/DATA/PBL2/PBL/File.h) chuẩn hóa làm việc tự động trong thư mục `records/`, bổ sung chức năng xuất mảng con trỏ bài báo đã lọc ra file độc lập.
   - Giao diện [`main.cpp`](file:///d:/DATA/PBL2/PBL/main.cpp) chuẩn hóa menu 2 cột gồm 15 chức năng hoàn chỉnh, tích hợp kiểm soát cảnh báo thay đổi dữ liệu chưa lưu (`dbThayDoi`).
3. **Từ điển hàm toàn diện:** Bảng tra cứu chi tiết cho **toàn bộ các hàm, phương thức tĩnh, toán tử nạp chồng và hàm nội bộ** của 11 lớp và file điều khiển chính.
4. **Biểu đồ trình tự:** 5 sơ đồ trực quan hóa toàn diện mọi luồng tương tác và luân chuyển dữ liệu của chương trình.
