# BÁO CÁO ĐỒ ÁN PBL2: HỆ THỐNG QUẢN LÝ BÀI BÁO KHOA HỌC
**Học phần:** Dự án Cơ sở Lập trình / Lập trình Hướng đối tượng (PBL2)  
**Ngôn ngữ thực hiện:** C++ (Chuẩn C++11, thuần thủ công không sử dụng thư viện STL)  
**Môi trường thử nghiệm:** Windows 11 / g++ (MinGW-w64 MSYS2) 16.2.0  

---

## 1. TỔNG QUAN HỆ THỐNG & ĐẶC TẢ BÀI TOÁN

Hệ thống **Quản lý Bài báo Khoa học** là một ứng dụng console hoàn chỉnh được thiết kế và xây dựng theo phương pháp **Lập trình Hướng đối tượng (OOP)** trong C++. Chương trình mô phỏng nghiệp vụ lưu trữ, quản lý, tra cứu, xử lý và phân tích số liệu về các bài báo nghiên cứu khoa học của trường đại học hoặc viện nghiên cứu.

### Đặc tả thực thể dữ liệu:
1. **Bài báo khoa học (Scientific Paper):**
   - Mã bài báo (duy nhất, không rỗng).
   - Tên bài báo (tiêu đề đề tài nghiên cứu).
   - Số xuất bản (Issue - số nguyên dương).
   - Tập xuất bản (Volume - số nguyên dương).
   - Năm xuất bản (Year - phạm vi hợp lệ 1900..2100).
   - Thông tin tạp chí phát hành (Quan hệ kết hợp Composition 1-1).
   - Danh sách các tác giả tham gia (Quan hệ kết hợp Composition 1-n, quản lý qua mảng con trỏ động, tối thiểu 1 tác giả).
2. **Tạp chí khoa học (Journal):**
   - Mã tạp chí, Tên tạp chí, Loại phân hạng tạp chí (ví dụ: `ISI-Q1`, `ISI-Q2`, `Scopus-Q1`, `Quoc gia`...), Nhà xuất bản (`IEEE`, `Elsevier`, `Springer`, `VAST`...).
3. **Tác giả khoa học (Author):**
   - Mã tác giả, Tên tác giả, Đơn vị công tác (có thể để trống), Địa chỉ thư điện tử (Email - kiểm tra định dạng chứa ký tự `@` và không chứa khoảng trắng).

---

## 2. DANH SÁCH CHỨC NĂNG CỦA CHƯƠNG TRÌNH

Giao diện hệ thống được thiết kế dạng menu 2 cột trực quan với 13 chức năng chính (đánh số từ 1 đến 13) và chức năng 0 để thoát:

```text
+=======================================================================+
|             QUAN LY BAI BAO KHOA HOC (Hien co: N bai bao)             |
+-----------------------------------+-----------------------------------+
| [ HIEN THI & THEM / CHEN ]        | [ CAP NHAT & THONG KE ]           |
|  1. In danh sach bai bao          |  8. Xoa bai bao                   |
|  2. Them vao dau danh sach        |  9. Sua thong tin bai bao         |
|  3. Them vao cuoi danh sach       | 10. Thong ke so luong bai bao     |
|  4. Chen tai vi tri bat ky        | --------------------------------- |
|  5. Chen theo thu tu sap xep      | [ DU LIEU FILE & HE THONG ]       |
| --------------------------------- | 11. Export du lieu ra file        |
| [ TRA CUU & SAP XEP ]             | 12. Nap lai du lieu tu file       |
|  6. Tim kiem bai bao              | 13. Nap them du lieu tu file      |
|  7. Sap xep danh sach             |  0. Thoat chuong trinh            |
+=======================================================================+
```

### 2.1. Nhóm Hiển thị & Thêm / Chèn dữ liệu
- **Chức năng 1: In danh sách bài báo (`print`)**: Xuất toàn bộ danh sách bài báo dạng bảng kẻ viền với 11 cột chuẩn: STT, Mã BB, Tên bài báo, Mã TC, Tên tạp chí, Phân loại, Số, Tập, Năm, NXB, Danh sách tác giả. Chuỗi quá dài được tự động cắt bớt và gắn hậu tố `...`.
- **Chức năng 2: Thêm vào đầu danh sách (`addfirst`)**: Khởi tạo bản ghi bài báo mới và chèn lên vị trí đầu tiên của danh sách liên kết, cập nhật lại `head`.
- **Chức năng 3: Thêm vào cuối danh sách (`addlast`)**: Khởi tạo bản ghi bài báo mới và gắn vào vị trí cuối cùng của danh sách liên kết, cập nhật lại `tail`.
- **Chức năng 4: Chèn tại vị trí bất kỳ (`add`)**: Cho phép người dùng nhập vị trí $k \in [1, \text{size} + 1]$ để chèn bài báo vào chính xác vị trí mong muốn.
- **Chức năng 5: Chèn theo thứ tự sắp xếp (`addSorted`)**: Người dùng chọn 1 trong 7 tiêu chí (Mã BB, Tên BB, Tác giả, Mã TC, Tên TC, NXB, Năm XB) và chiều (Tăng dần/Giảm dần). Chương trình sẽ duyệt tìm đúng vị trí logic và chèn phần tử vào, giữ nguyên trật tự sắp xếp của danh sách.

### 2.2. Nhóm Tra cứu & Sắp xếp dữ liệu
- **Chức năng 6: Tìm kiếm bài báo (`Search`)**: Hỗ trợ tra cứu theo 9 tiêu chí linh hoạt:
  1. *Theo Mã bài báo*: Tìm kiếm chính xác mã; nếu tìm thấy sẽ gọi hàm hiển thị chi tiết toàn bộ trường dữ liệu của bài báo, tạp chí và từng tác giả.
  2. *Theo Tên bài báo*: Khớp chuỗi con không phân biệt hoa thường (`containsIgnoreCase`).
  3. *Theo Mã tác giả*: Liệt kê tất cả bài báo có tác giả mang mã này.
  4. *Theo Tên tác giả*: Tìm kiếm tác giả theo tên (hỗ trợ tìm một phần tên).
  5. *Theo Đơn vị công tác*: Tra cứu bài báo theo trường đại học / cơ quan nghiên cứu của các tác giả.
  6. *Theo Mã tạp chí*: Liệt kê bài báo đăng trên mã tạp chí cụ thể.
  7. *Theo Tên tạp chí*: Tìm kiếm theo tên tạp chí khoa học.
  8. *Theo Nhà xuất bản*: Tìm kiếm theo tên NXB phát hành.
  9. *Theo Năm xuất bản*: Tìm kiếm các bài báo công bố trong năm cụ thể.
- **Chức năng 7: Sắp xếp danh sách (`Sort`)**: Sắp xếp toàn bộ danh sách liên kết theo 7 tiêu chí (Mã, Tên, Tác giả đầu tiên, Mã TC, Tên TC, NXB, Năm) với 2 tùy chọn chiều sắp xếp: Tăng dần (Ascending) hoặc Giảm dần (Descending).

### 2.3. Nhóm Cập nhật & Thống kê
- **Chức năng 8: Xóa bài báo (`remove`)**: Hỗ trợ 5 cơ chế xóa:
  1. Xóa phần tử đầu (`removefirst`).
  2. Xóa phần tử cuối (`removelast`).
  3. Xóa tại vị trí bất kỳ $k \in [1, \text{size}]$ (`remove`).
  4. Xóa theo Mã bài báo (`removeID`).
  5. Xóa toàn bộ danh sách (`clear`).
- **Chức năng 9: Sửa thông tin bài báo (`editID`)**: Tìm bài báo theo mã và hiển thị menu con đa cấp cho phép cập nhật: Tên bài báo, Số/Tập/Năm xuất bản, Thông tin tạp chí, Thêm tác giả mới, Xóa tác giả, hoặc Sửa đổi thông tin từng tác giả.
- **Chức năng 10: Thống kê số lượng bài báo (`ThongKe`)**:
  1. *Thống kê theo Năm xuất bản*: Tính tổng số bài báo theo từng năm cùng tỷ lệ phần trăm (%).
  2. *Thống kê theo Loại tạp chí*: Phân nhóm theo phân hạng tạp chí (ISI-Q1, ISI-Q2, Scopus-Q1, Quốc gia...).
  3. *Thống kê theo Nhà xuất bản*: Phân nhóm bài báo theo nhà xuất bản (IEEE, Elsevier, Springer, ACM, VAST...).
  4. *Thống kê theo Tác giả*: Đếm số lượng công trình nghiên cứu mà từng tác giả tham gia và tỷ lệ đóng góp.
  5. *Tất cả các thống kê*: Xuất trọn bộ 4 bảng phân tích thống kê trên.

### 2.4. Nhóm Tệp tin & Dữ liệu
- **Khởi động**: Tự động đọc và nạp cơ sở dữ liệu từ file mặc định `dulieu_mau.txt`.
- **Chức năng 11: Export dữ liệu ra file (`DuLieuFile::xuatFile`)**: Xuất toàn bộ danh sách liên kết hiện hành ra tệp tin text theo cấu trúc bản ghi chuẩn.
- **Chức năng 12: Nạp lại dữ liệu từ file (`DuLieuFile::docFile`)**: Xóa sạch danh sách hiện tại trong RAM và nạp mới toàn bộ từ file chỉ định.
- **Chức năng 13: Nạp thêm dữ liệu từ file (`DuLieuFile::themTuFile`)**: Đọc thêm các bài báo từ file khác nối tiếp vào danh sách hiện tại, có cơ chế tự động bỏ qua các bản ghi bị trùng mã bài báo.

---

## 3. NGUYÊN LÝ HOẠT ĐỘNG CỦA HỆ THỐNG

### 3.1. Kiến trúc tổng thể và Vòng đời ứng dụng (Lifecycle)
Chương trình hoạt động theo mô hình hướng console phân tầng (Layered Console Architecture):

```
+-------------------------------------------------------------+
|                      GIAO DIỆN CONSOLE                      |
|            (main.cpp: Menu chính, bắt ngoại lệ)             |
+------------------------------+------------------------------+
                               |
       +-----------------------+-----------------------+
       |                       |                       |
+------v-------+        +------v-------+        +------v-------+
|  Tìm kiếm    |        |   Sắp xếp    |        |   Thống kê   |
| (Search.cpp) |        |  (Sort.cpp)  |        | (ThongKe.cpp)|
+------+-------+        +------+-------+        +------+-------+
       |                       |                       |
       +-----------------------+-----------------------+
                               |
+------------------------------v------------------------------+
|                    TẦNG THỰC THỂ DỮ LIỆU                    |
|      ThucThe (Abstract) <--- BaiBaoKH, TapChi, TacGia       |
|    (Quản lý DSLK đơn tĩnh: head, tail, size, con trỏ next)  |
+------------------------------+------------------------------+
                               |
       +-----------------------+-----------------------+
       |                       |                       |
+------v-------+        +------v-------+        +------v-------+
| Lưu trữ File |        | Nhập liệu an |        |  Định dạng   |
| (DuLieuFile) |        | toàn & Ngoại |        |    bảng      |
| (FILE* I/O)  |        | lệ (LoiNgoaiLe)|      |  (DinhDang)  |
+--------------+--------+--------------+--------+--------------+
```

1. **Khởi động (Initialization):** `main()` gọi `DuLieuFile::docFile(FILE_MAC_DINH)`. Tệp `dulieu_mau.txt` được mở ở chế độ đọc, phân tích các dòng văn bản và nạp các đối tượng `BaiBaoKH` vào DSLK đơn. Nếu tệp không tồn tại, ngoại lệ `LoiNgoaiLe` được bắt gọn và chương trình bắt đầu với danh sách rỗng thay vì bị sự cố (crash).
2. **Vòng lặp tương tác (Interactive Event Loop):** Hiển thị menu chính kèm sĩ số bài báo hiện tại. Người dùng nhập mã chức năng (0..13). Từng chức năng được đóng gói trong khối `try - catch (const LoiNgoaiLe& e)` riêng biệt, giúp bắt mọi lỗi nghiệp vụ (nhập sai kiểu dữ liệu, vượt biên, mã trùng, dữ liệu rỗng) và in thông báo rõ ràng mà không làm gián đoạn chương trình.
3. **Kết thúc (Termination):** Khi người dùng chọn `0`, hệ thống gọi `BaiBaoKH::clear()` để giải phóng toàn bộ các node trên heap, thu hồi bộ nhớ mảng tác giả và chuỗi ký tự, tránh triệt để rò rỉ bộ nhớ (memory leaks).

### 3.2. Cấu trúc dữ liệu Danh sách Liên kết Đơn (Singly Linked List)
Chương trình sử dụng cấu trúc **Danh sách liên kết đơn nhúng trực tiếp (Intrusive Linked List)**:
- Mỗi đối tượng `BaiBaoKH` vừa chứa các trường thông tin bài báo, vừa đóng vai trò là một Node với con trỏ `BaiBaoKH* next`.
- Danh sách được quản lý tập trung thông qua 3 thuộc tính tĩnh (`static`):
  - `BaiBaoKH* head`: Con trỏ trỏ tới phần tử đầu danh sách.
  - `BaiBaoKH* tail`: Con trỏ trỏ tới phần tử cuối danh sách (giúp thao tác `addlast` đạt độ phức tạp $O(1)$).
  - `int size`: Biến đếm số lượng phần tử hiện có ($O(1)$ khi truy vấn kích thước danh sách).

### 3.3. Cơ chế Lưu trữ và Phân tích cú pháp File (File Persistence)
- **Định dạng lưu trữ:** Sử dụng tệp văn bản thuần (Text file) phân cách bằng ký tự `|` (Pipe-delimited).
- **Cấu trúc phân cấp bản ghi:**
  - Dòng 1: Bản ghi bài báo gồm 10 trường:  
    `MaBB|TenBB|MaTC|TenTC|LoaiTC|NXB|SoXB|TapXB|NamXB|SoTacGia`
  - Tiếp theo là $K$ dòng (với $K = \text{SoTacGia}$): Mỗi dòng mô tả 1 tác giả gồm 4 trường:  
    `MaTG|TenTG|DonVi|Email`
- **Bộ đọc tệp tùy biến:** `docDongFile()` đọc từng ký tự bằng `fgetc()`, tự động mở rộng bộ đệm đệm động `char*` gấp đôi kích thước khi chuỗi dài. Sử dụng mẫu RAII (`TapTin`) đảm bảo `FILE*` luôn được `fclose()` an toàn dù có ngoại lệ xảy ra.

### 3.4. Thuật toán Sắp xếp và Tra cứu
- **Sắp xếp (`Sort::sort`):** Sử dụng thuật toán so sánh cặp đôi (Selection / Exchange Sort) duyệt qua hai con trỏ `i` và `j`. Khi cần hoán đổi, phương thức `Sort::swapData(a, b)` hoán đổi nội dung dữ liệu của 2 node qua toán tử gán sao chép sâu (`operator=`), đồng thời khôi phục lại liên kết con trỏ `next` gốc của từng node.
- **Tìm kiếm (`Search`):** Thuật toán duyệt tuyến tính từ `head` đến `nullptr`. Đối với chuỗi văn bản, phương thức `containsIgnoreCase()` thực hiện duyệt tìm chuỗi con không phân biệt hoa thường theo chuẩn ASCII.

---

## 4. ỨNG DỤNG KIẾN THỨC LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (OOP)

Chương trình vận dụng đầy đủ và bài bản cả **4 trụ cột chính của OOP** cùng các nguyên lý thiết kế hướng đối tượng nâng cao trong C++:

### 4.1. Tính đóng gói (Encapsulation)
- Toàn bộ dữ liệu thành viên (attributes) của các lớp `BaiBaoKH`, `TapChi`, `TacGia`, `String`, `LoiNgoaiLe` đều được khai báo với phạm vi truy cập `private`.
- Các hàm giao tiếp (`public`) cung cấp cơ chế getter/setter chặt chẽ:
  - Kiểm tra rỗng: `MaBaiBao`, `TenBaiBao`, `MaTacGia`, `MaTapChi` không được phép là chuỗi rỗng.
  - Kiểm tra miền giá trị: Năm xuất bản phải thuộc $[1900, 2100]$, số xuất bản $> 0$, tập xuất bản $> 0$.
  - Kiểm tra nghiệp vụ: Email tác giả phải chứa ký tự `@`, không ở đầu/cuối và không chứa khoảng trắng.
- Toàn bộ cơ chế cấp phát con trỏ động `char* data` của lớp `String` và `TacGia* dsTacGia` của lớp `BaiBaoKH` được ẩn giấu hoàn toàn bên trong lớp.

### 4.2. Tính trừu tượng (Abstraction)
- Lớp cơ sở trừu tượng `ThucThe` (Abstract Class) chỉ định nghĩa giao diện chuẩn (Interface) với 5 phương thức thuần ảo (`pure virtual`):
  ```cpp
  class ThucThe {
  public:
      virtual ~ThucThe() {}
      virtual String getID() const = 0;
      virtual void Nhapthongtin() = 0;
      virtual void Xuatthongtin() const = 0;
      virtual void Suathongtin() = 0;
      virtual String toDong() const = 0;
  };
  ```
- Người dùng các hàm như `xemChiTiet(const ThucThe& doiTuong)` hay `ghiMotBaiBao(FILE* fp, const ThucThe& doiTuong)` chỉ cần tương tác qua giao diện `ThucThe` mà không cần biết đối tượng cụ thể là `BaiBaoKH`, `TapChi` hay `TacGia`.

### 4.3. Tính kế thừa (Inheritance)
- Cây kế thừa đơn:
  - `ThucThe` là lớp cha (Base Class).
  - `BaiBaoKH`, `TapChi`, `TacGia` là các lớp con (Derived Classes) kế thừa theo hình thức `public`:
    ```cpp
    class TapChi : public ThucThe { ... };
    class TacGia : public ThucThe { ... };
    class BaiBaoKH : public ThucThe { ... };
    ```
- Các lớp con kế thừa giao diện từ `ThucThe`, tái sử dụng khuôn mẫu thiết kế và buộc phải cài đặt chi tiết hành vi của các phương thức nghiệp vụ.

### 4.4. Tính đa hình (Polymorphism)
- **Đa hình động (Runtime Polymorphism / Late Binding):**
  - Thực hiện thông qua bảng phương thức ảo (vtable/vptr).
  - Khi gọi `doiTuong.Xuatthongtin()` qua tham chiếu `const ThucThe&`, chương trình sẽ tự động gọi đúng hàm xuất của lớp thực tế tại thời điểm thực thi.
  - Hàm hủy ảo `virtual ~ThucThe() {}` đảm bảo khi hủy đối tượng qua con trỏ lớp cơ sở, hàm hủy của lớp dẫn xuất được gọi đúng thứ tự, giải phóng triệt để tài nguyên con trỏ.
- **Đa hình tĩnh (Compile-time Polymorphism):**
  - Nạp chồng phương thức (Function Overloading): Đa dạng hóa Constructor (Constructor mặc định, Constructor có tham số, Copy Constructor).
  - Nạp chồng toán tử (Operator Overloading).

### 4.5. Nạp chồng toán tử (Operator Overloading)
Lớp `String` được thiết kế tương đương với `std::string` với đầy đủ các toán tử nạp chồng:
- Toán tử gán sao chép: `operator=(const String&)` và `operator=(const char*)`.
- Toán tử nối chuỗi: `operator+(const String&)` và `operator+(const char*)`.
- Toán tử so sánh quan hệ: `operator==`, `operator!=`, `operator<`, `operator>`.
- Toán tử truy xuất phần tử: `operator[](int)` (cả bản `const` và phi `const`).
- Toán tử dòng nhập xuất: `friend istream& operator>>` và `friend ostream& operator<<`.

### 4.6. Quản lý tài nguyên động & Quy tắc bộ ba (Rule of Three)
Trong C++ kinh điển, khi một lớp quản lý tài nguyên động qua con trỏ, nếu sử dụng copy mặc định của trình biên dịch sẽ gây lỗi sao chép nông (shallow copy), dẫn đến lỗi giải phóng bộ nhớ 2 lần (double free / crash). Cả hai lớp `String` và `BaiBaoKH` đều tuân thủ nguyên tắc **Rule of Three**:
1. **Destructor:** `~String()` giải phóng `char* data`, `~BaiBaoKH()` giải phóng `TacGia* dsTacGia`.
2. **Copy Constructor:** Tạo vùng nhớ mới độc lập và sao chép sâu toàn bộ dữ liệu (deep copy).
3. **Copy Assignment Operator (`operator=`):** Kiểm tra tự gán (`this == &other`), giải phóng vùng nhớ cũ trước khi cấp phát và sao chép vùng nhớ mới.

### 4.7. Các mối quan hệ giữa các đối tượng (Object Relationships)
1. **Quan hệ kết hợp mạnh - Thành phần chứa (Composition):**
   - `BaiBaoKH` sở hữu 1 `TapChi` (quan hệ 1 - 1). `TapChi` tồn tại gắn liền với vòng đời của `BaiBaoKH`.
   - `BaiBaoKH` sở hữu 1 mảng động các `TacGia` (`TacGia* dsTacGia`, quan hệ 1 - n). Khi bài báo bị hủy, toàn bộ các tác giả trong danh sách của bài báo đó cũng tự động bị hủy theo.
2. **Quan hệ tự liên kết (Self-referential Association):**
   - `BaiBaoKH` chứa con trỏ `next` trỏ tới đối tượng `BaiBaoKH` tiếp theo, tạo thành mắt xích của danh sách liên kết đơn.
3. **Quan hệ phụ thuộc (Dependency):**
   - Các lớp nghiệp vụ phụ thuộc vào lớp tiện ích `NhapLieu`, `DinhDang`, `String`, và lớp ngoại lệ `LoiNgoaiLe`.
4. **Quan hệ bạn bè (Friendship):**
   - `BaiBaoKH` khai báo `friend class Search; friend class Sort; friend class ThongKe; friend class DuLieuFile;`. Cơ chế này cho phép các lớp xử lý thuật toán truy cập trực tiếp vào các thuộc tính thành viên `private` (`head`, `tail`, `next`, `TenBaiBao`, `dsTacGia`...) để tối ưu tốc độ xử lý mà không cần mở public các thuộc tính nội bộ ra toàn cục.

### 4.8. Thành viên tĩnh (Static Members)
- Thuộc tính tĩnh (`static`): `head`, `tail`, `size` trong `BaiBaoKH` đại diện cho trạng thái của toàn bộ tập hợp danh sách liên kết, dùng chung cho mọi đối tượng.
- Phương thức tĩnh (`static`): Các thao tác như `BaiBaoKH::getSize()`, `BaiBaoKH::addfirst()`, `Sort::sort()`, `Search::searchName()`, `NhapLieu::docSo()`, `DinhDang::canTrai()` có thể được gọi trực tiếp thông qua tên lớp mà không cần phải khởi tạo đối tượng.

---

## 5. GIỚI THIỆU CHI TIẾT CÁC LỚP VÀ SƠ ĐỒ QUAN HỆ

### 5.1. Bảng phân tích chi tiết các lớp trong hệ thống

| Tên lớp | Loại lớp | Vai trò / Trách nhiệm chính | Thuộc tính / Phương thức tiêu biểu |
| :--- | :--- | :--- | :--- |
| **`ThucThe`** | Abstract Base Class | Khuôn mẫu giao diện cơ sở cho tất cả thực thể dữ liệu trong hệ thống. | `getID()`, `Nhapthongtin()`, `Xuatthongtin()`, `Suathongtin()`, `toDong()`. |
| **`String`** | Data Type Class | Lớp chuỗi ký tự tự quản lý bộ nhớ động qua `char*`, thay thế hoàn toàn `std::string`. | `data`, `length`, `compare()`, `toLower()`, `containsIgnoreCase()`, `substr()`, nạp chồng toán tử `+`, `==`, `[]`, `<<`. |
| **`TapChi`** | Domain Entity | Mô tả thông tin tạp chí phát hành bài báo khoa học (kế thừa `ThucThe`). | `MaTapChi`, `TenTapChi`, `LoaiTapChi`, `NXB`, các hàm getter/setter, nhập/xuất/sửa. |
| **`TacGia`** | Domain Entity | Mô tả thông tin tác giả nghiên cứu (kế thừa `ThucThe`). | `MaTacGia`, `TenTacGia`, `DonVi`, `Email`, kiểm tra tính hợp lệ của email. |
| **`BaiBaoKH`** | Core Domain Entity & DSLK Node | Đại diện cho bài báo khoa học, đồng thời quản lý danh sách liên kết đơn các bài báo. | Quản lý `tapChi`, `dsTacGia`, `next`, static `head`, `tail`, `size`. Các hàm thêm, xóa, sửa, xuất bảng. |
| **`Search`** | Utility / Service | Đóng gói toàn bộ thuật toán tra cứu bài báo khoa học. | `searchID()`, `searchName()`, `searchAuthorName()`, `searchJournalName()`, `searchPublisher()`, `searchYear()`. |
| **`Sort`** | Utility / Service | Đóng gói thuật toán sắp xếp và chèn có thứ tự vào DSLK. | `sort()`, `addSorted()`, `compare()`, `swapData()`. |
| **`ThongKe`** | Utility / Service | Tính toán số liệu thống kê và tỷ lệ phần trăm theo các chiều phân tích. | `ThongkeNam()`, `ThongkeLoai()`, `ThongkeNXB()`, `ThongkeTacGia()`. |
| **`DuLieuFile`** | Persistence Service | Đọc và ghi dữ liệu ra tệp tin text theo định dạng phân cách trường. | `docFile()`, `themTuFile()`, `xuatFile()`, `xuatThemBaiBao()`. |
| **`NhapLieu`** | Input Helper | Đọc dữ liệu từ bàn phím an toàn, chống trôi dòng, kiểm tra miền số nguyên. | `docSo()`, `docDong()`. |
| **`DinhDang`** | Presentation Helper | Căn lề chuỗi (trái, phải, giữa), cắt chuỗi, vẽ bảng menu và lưới dữ liệu. | `canTrai()`, `canPhai()`, `canGiua()`, `duongKe()`, `inTieuDeMenu()`. |
| **`LoiNgoaiLe`** | Exception Class | Lớp ngoại lệ tự định nghĩa dùng để truyền thông điệp lỗi nghiệp vụ qua `throw / catch`. | Thuộc tính `thongBao`, phương thức `what()`. |
| **`enum TieuChi`** | Enumeration | Định danh các tiêu chí sắp xếp bài báo (1..7). | `THEO_MA`, `THEO_TEN`, `THEO_MATACGIA`, `THEO_MATAPCHI`, `THEO_TENTAPCHI`, `THEO_NXB`, `THEO_NAM`. |

---

## 6. ĐÁNH GIÁ ĐIỂM MẠNH, ĐIỂM THIẾU SÓT VÀ HƯỚNG CẢI TIẾN

### 6.1. Điểm mạnh của chương trình
1. **Tính tự lập cao (Pure C++ Implementation):** Hoàn toàn tự xây dựng lớp `String`, tự quản lý mảng động `TacGia*`, tự cài đặt Danh sách liên kết đơn mà không dựa vào thư viện STL (`std::string`, `std::vector`, `std::list`). Thể hiện nền tảng vững chắc về con trỏ và quản lý bộ nhớ.
2. **Tuân thủ quy chuẩn thiết kế OOP:** Cấu trúc lớp phân cấp rõ ràng, áp dụng đúng chuẩn tính kế thừa, tính đa hình (hàm ảo, hàm hủy ảo), tính đóng gói (getter/setter có kiểm tra hợp lệ), và quy tắc Rule of Three.
3. **Tính chịu lỗi và độ ổn định cao (Robustness):** Sử dụng cơ chế ném và bắt ngoại lệ `LoiNgoaiLe` đồng bộ từ lớp nhập liệu bàn phím đến đọc tệp tin. Chương trình không bao giờ bị dừng đột ngột (crash) khi người dùng nhập sai kiểu (nhập chữ vào ô số, vượt biên, mã trùng).
4. **Giao diện dòng lệnh đẹp mắt, chuẩn mực:** Menu 2 cột đóng khung ngay ngắn, bảng xuất dữ liệu có tiêu đề, đường kẻ bảng, căn lề trái/phải chính xác và cơ chế tự động rút gọn xâu (`...`) khi vượt quá độ rộng cột hiển thị.
5. **Cấu trúc mã nguồn module hóa chuyên nghiệp:** Mỗi lớp đều được tách biệt thành cặp tệp `.h` và `.cpp`, tuân thủ nguyên tắc biên dịch tách rời.

### 6.2. Điểm thiếu sót và Hạn chế (Limitations)
1. **Thiết kế dính kết dữ liệu với cấu trúc (Intrusive Linked List):**
   - Lớp `BaiBaoKH` vừa là thực thể nghiệp vụ (Domain Model) vừa kiêm nhiệm vai trò Node của danh sách liên kết (`next`), đồng thời chứa luôn các biến quản lý danh sách tĩnh (`head`, `tail`, `size`).
   - *Hạn chế:* Vi phạm nguyên lý Đơn trách nhiệm (Single Responsibility Principle - SRP). Chương trình chỉ có thể quản lý đúng **1 danh sách duy nhất** trên toàn hệ thống; không thể tạo đồng thời 2 danh sách bài báo độc lập (ví dụ: danh sách bài báo đã duyệt và danh sách bài báo chờ duyệt).
2. **Hiệu năng sắp xếp chưa tối ưu:**
   - Thuật toán sắp xếp trong `Sort::sort` có độ phức tạp thời gian là $O(N^2)$ (Selection/Bubble Sort).
   - Thao tác `swapData(a, b)` hoán đổi toàn bộ đối tượng `BaiBaoKH` bằng phép gán sao chép sâu (`operator=`). Việc này dẫn đến cấp phát động và giải phóng mảng tác giả (`new[]` / `delete[]`) liên tục qua biến tạm, gây suy giảm hiệu năng khi số lượng bản ghi lớn. Thay vào đó, việc tráo đổi các con trỏ liên kết `next` sẽ đạt hiệu năng $O(1)$ mà không tốn chi phí sao chép dữ liệu.
3. **Tìm kiếm tuyến tính $O(N)$:**
   - Tất cả các phương thức tra cứu trong `Search` đều duyệt tuần tự từ đầu đến cuối danh sách liên kết. Chưa có cơ chế đánh chỉ mục (indexing) theo mã bài báo hay băm (hash).
4. **Hạn chế về bảng mã Tiếng Việt (Encoding ASCII):**
   - Lớp `String` thao tác trên chuỗi byte `char*` chuẩn ASCII đơn giản. Khi người dùng nhập tiếng Việt có dấu dạng UTF-8 (2 đến 3 bytes cho 1 ký tự), hàm `size()` sẽ trả về số bytes thay vì số ký tự thực tế, dẫn đến việc căn lề cột trong bảng hiển thị bị lệch đôi chút khi có dấu tiếng Việt.
5. **Định dạng tệp tin chưa có cơ chế Escaping:**
   - Tệp tin sử dụng ký tự phân cách `|`. Nếu trong tiêu đề bài báo khoa học hoặc tên đơn vị công tác của tác giả có chứa ký tự `|`, bộ phân tích trường `tachTruong()` sẽ bị nhầm lẫn và ném ngoại lệ sai định dạng.
6. **Mảng động tác giả tái cấp phát liên tục:**
   - Mỗi lần gọi `addTacGia()` hoặc `removeTacGia()`, chương trình đều cấp phát lại mảng mới kích thước $\text{size} \pm 1$ và giải phóng mảng cũ. Chưa áp dụng cơ chế mở rộng theo dung lượng dự phòng (`capacity = capacity * 2`).

### 6.3. Đề xuất hướng cải tiến và phát triển
1. **Tách rời cấu trúc dữ liệu:** Xây dựng một lớp khuôn mẫu danh sách liên kết độc lập `LinkedList<T>` hoặc lớp `DanhSachBaiBao` riêng biệt chứa con trỏ `head`, `tail`. Lớp `BaiBaoKH` chỉ giữ đúng vai trò là thực thể dữ liệu nghiệp vụ thuần túy.
2. **Nâng cấp thuật toán sắp xếp:** Cài đặt thuật toán **Merge Sort (Sắp xếp trộn)** trực tiếp trên danh sách liên kết đơn. Thuật toán này có độ phức tạp tối ưu $O(N \log N)$ và chỉ cần thay đổi hướng trỏ của các con trỏ `next`, hoàn toàn không cần cấp phát lại bộ nhớ hay sao chép dữ liệu đối tượng.
3. **Hỗ trợ chuỗi UTF-8:** Bổ sung phương thức tính độ dài ký tự hiển thị thực tế (glyph width / code point) cho lớp `String` để căn chỉnh bảng hoàn hảo với tiếng Việt có dấu.
4. **Cơ chế Escaping ký tự trong File:** Bổ sung ký tự thoát (Escape character `\|`) hoặc chuyển đổi dữ liệu lưu trữ sang định dạng JSON hoặc cơ sở dữ liệu quan hệ (SQLite).

---

## 7. KẾT QUẢ BIÊN DỊCH VÀ CHẠY THỬ NGHIỆM TRÊN BỘ DỮ LIỆU MẪU (~20 BẢN GHI)

### 7.1. Quá trình biên dịch
Chương trình được biên dịch từ mã nguồn gốc bằng trình biên dịch `g++` (Rev3, Built by MSYS2 project, GCC 16.2.0) với đầy đủ các cờ cảnh báo nghiêm ngặt:
```powershell
g++ -Wall -Wextra -std=c++11 -o main.exe BaiBaoKH.cpp DinhDang.cpp DuLieuFile.cpp LoiNgoaiLe.cpp NhapLieu.cpp Search.cpp Sort.cpp String.cpp TacGia.cpp TapChi.cpp ThongKe.cpp main.cpp
```
**Kết quả:** Mã nguồn biên dịch hoàn tất **100% thành công**, sinh ra tệp thực thi `main.exe` với **0 lỗi (errors)** và **0 cảnh báo (warnings)**.

### 7.2. Bộ dữ liệu thử nghiệm đầu vào (20 bản ghi)
Bộ dữ liệu gồm **20 bài báo khoa học hoàn chỉnh** thuộc nhiều lĩnh vực (Trí tuệ nhân tạo, Năng lượng, Xử lý ngôn ngữ tự nhiên, IoT, Robot tự hành, Blockchain, An toàn thông tin, Mạng 6G...), được lưu tại:
- Tệp nạp mặc định: `dulieu_mau.txt`
- Tệp dữ liệu độc lập: `dulieu_20_records.txt`
- 20 tệp bản ghi riêng lẻ: thư mục `records/record_01.txt` đến `records/record_20.txt`

#### Bảng tóm tắt 20 bản ghi đầu vào:
| STT | Mã BB | Tên bài báo khoa học | Tạp chí | Phân loại | Năm | NXB | Tác giả |
| :-: | :---: | :--- | :--- | :---: | :-: | :--- | :--- |
| 1 | BB001 | Deep Learning for Medical Image Segmentation | IEEE Trans. Medical Imaging | ISI-Q1 | 2023 | IEEE | Nguyen Van An, Tran Thi Binh |
| 2 | BB002 | Optimization of Smart Grid Energy Management | Applied Energy | Scopus-Q1 | 2022 | Elsevier | Le Hoang Nam, Nguyen Van An, Pham Minh Duc |
| 3 | BB003 | Vietnamese NLP with Transformers | J. Comp. Sci. & Cybernetics | Quoc gia | 2024 | VAST | Tran Thi Binh, Hoang Gia Huy |
| 4 | BB004 | Lightweight Cryptography for IoT Devices | IEEE IoT Journal | ISI-Q1 | 2024 | IEEE | Vo Thanh Tung |
| 5 | BB005 | Autonomous Drone Navigation in GPS-Denied Env. | Autonomous Robots | ISI-Q2 | 2023 | Springer | Le Hoang Nam, Vo Thanh Tung |
| 6 | BB006 | Federated Learning for Privacy-Preserving Health | IEEE Trans. Medical Imaging | ISI-Q1 | 2024 | IEEE | Dang Minh Tuan, Nguyen Van An |
| 7 | BB007 | Blockchain-Enabled Supply Chain Traceability | Computers & Industrial Eng. | Scopus-Q1 | 2023 | Elsevier | Phan Van Khoa, Pham Minh Duc, Vu Thi Mai |
| 8 | BB008 | Cyber Threat Detection Using Graph Neural Net | IEEE Trans. Info. Forensics | ISI-Q1 | 2024 | IEEE | Bui Quoc Bao, Vo Thanh Tung |
| 9 | BB009 | Hybrid Renewable Energy Microgrid Battery | Applied Energy | Scopus-Q1 | 2023 | Elsevier | Le Hoang Nam, Dinh Trong Hieu |
| 10 | BB010 | Edge Computing Architecture Traffic Surveillance | ACM Trans. Embedded Comp. | ISI-Q2 | 2023 | ACM | Ngo Duc Thang, Hoang Gia Huy |
| 11 | BB011 | Automated Vulnerability Assessment Smart Contracts| J. Systems and Software | Scopus-Q1 | 2024 | Elsevier | Bui Quoc Bao, Doan Minh Quang |
| 12 | BB012 | Deep Reinforcement Learning Robotic Arm | Autonomous Robots | ISI-Q2 | 2024 | Springer | Le Hoang Nam, Luong Xuan Truong, Dang Minh Tuan |
| 13 | BB013 | Quantum Key Distribution Optical Satellite | Physical Review Applied | ISI-Q1 | 2024 | APS | Nguyen Huu Phuoc, Vo Thanh Tung |
| 14 | BB014 | Machine Learning Flood Forecasting Vietnam | J. Comp. Sci. & Cybernetics | Quoc gia | 2024 | VAST | Nguyen Van An, Trinh Dinh Phuc |
| 15 | BB015 | Low-Latency 6G Wireless Terahertz Band | IEEE Wireless Comm. Letters | ISI-Q1 | 2024 | IEEE | Cao Viet Bach |
| 16 | BB016 | Semantic Segmentation Satellite Imagery | ISPRS J. Photogrammetry | ISI-Q1 | 2023 | Elsevier | Tran Thi Binh, Chu Thi Lan |
| 17 | BB017 | Secure Multi-Party Computation Genomic | IEEE Trans. Info. Forensics | ISI-Q1 | 2024 | IEEE | Bui Quoc Bao, Dang Minh Tuan, Ha Thi Thuy |
| 18 | BB018 | Knowledge Graph Historical Documents | TC KH&CN Da Nang | Quoc gia | 2023 | DH Da Nang | Ta Quang Trung, Nguyen Van An |
| 19 | BB019 | Energy-Efficient Task Offloading Vehicular Fog | IEEE IoT Journal | ISI-Q1 | 2024 | IEEE | Vo Thanh Tung, Ngo Duc Thang |
| 20 | BB020 | Explainable AI Credit Risk Scoring Banking | Expert Systems with Apps | Scopus-Q1 | 2024 | Elsevier | Phan Van Khoa, Tran Thi Binh |

### 7.3. Minh chứng kết quả chạy thử các chức năng chính

#### A. Khởi động và Nạp dữ liệu tự động
Chương trình đọc tệp dữ liệu mẫu `dulieu_mau.txt`, nạp thành công 20 bản ghi vào bộ nhớ RAM:
```text
Da nap 20 bai bao tu file 'dulieu_mau.txt'.
```

#### B. Chức năng Thống kê đa chiều (Chức năng 10 -> Lựa chọn 5)
Kết quả phân tích thống kê tự động tính toán tổng số và phần trăm đóng góp:
```text
=== THONG KE THEO NAM XUAT BAN ===
2023                         7  (35.0%)
2022                         1  (5.0%)
2024                        12  (60.0%)
Tong: 20 bai bao

=== THONG KE THEO LOAI TAP CHI ===
ISI-Q1                       9  (45.0%)
Scopus-Q1                    5  (25.0%)
Quoc gia                     3  (15.0%)
ISI-Q2                       3  (15.0%)
Tong: 20 bai bao

=== THONG KE THEO NHA XUAT BAN ===
IEEE                         7  (35.0%)
Elsevier                     6  (30.0%)
VAST                         2  (10.0%)
Springer                     2  (10.0%)
ACM                          1  (5.0%)
APS                          1  (5.0%)
DH Da Nang                   1  (5.0%)
Tong: 20 bai bao

=== THONG KE SO BAI BAO THEO TAC GIA ===
TG01 - Nguyen Van An         5  (25.0%)
TG02 - Tran Thi Binh         4  (20.0%)
TG03 - Le Hoang Nam          4  (20.0%)
TG04 - Pham Minh Duc         2  (10.0%)
TG05 - Hoang Gia Huy         2  (10.0%)
TG06 - Vo Thanh Tung         5  (25.0%)
TG07 - Dang Minh Tuan        3  (15.0%)
TG08 - Phan Van Khoa         2  (10.0%)
TG09 - Vu Thi Mai            1  (5.0%)
TG10 - Bui Quoc Bao          3  (15.0%)
TG11 - Dinh Trong Hieu       1  (5.0%)
TG12 - Ngo Duc Thang         2  (10.0%)
TG13 - Doan Minh Quang       1  (5.0%)
TG14 - Luong Xuan Truong     1  (5.0%)
TG15 - Nguyen Huu Phuoc      1  (5.0%)
TG16 - Trinh Dinh Phuc       1  (5.0%)
TG17 - Cao Viet Bach         1  (5.0%)
TG18 - Chu Thi Lan           1  (5.0%)
TG19 - Ha Thi Thuy           1  (5.0%)
TG20 - Ta Quang Trung        1  (5.0%)
Tong: 20 tac gia, 20 bai bao
```

#### C. Chức năng Tra cứu chi tiết theo Mã (Chức năng 6 -> Tiêu chí 1)
Tra cứu mã `BB006`:
```text
-------------------------------------
Ma bai bao  : BB006
Ten bai bao : Federated Learning for Privacy-Preserving Healthcare
Ma tap chi  : TC01
Ten tap chi : IEEE Transactions on Medical Imaging
Loai tap chi: ISI-Q1
Nha xuat ban: IEEE
So xuat ban : 5
Tap xuat ban: 43
Nam xuat ban: 2024
Tac gia     : 2 nguoi
  - TG07 : Dang Minh Tuan | DH Cong Nghe - VNU | dmtuan@vnu.edu.vn
  - TG01 : Nguyen Van An | DH Bach Khoa Da Nang | nvan@dut.udn.vn
-------------------------------------
Tim thay 1 mau tin.
```

#### D. Chức năng Sắp xếp theo Năm xuất bản giảm dần (Chức năng 7)
Chương trình sắp xếp toàn bộ danh sách đưa các bài báo năm 2024 lên đầu (BB003, BB004, BB006, BB008, BB011, BB012, BB013, BB014, BB015, BB017, BB019, BB020), tiếp theo là năm 2023, và cuối cùng là năm 2022 (BB002).

#### E. Chức năng Xuất dữ liệu ra file (Chức năng 11)
```text
Da export 20 bai bao ra file 'export_test.txt'.
```
Tệp tin được xuất ra đúng chuẩn định dạng với đầy đủ 20 bài báo và danh sách tác giả tương ứng.

---

## 8. KẾT LUẬN

Hệ thống Quản lý Bài báo Khoa học trong đề tài PBL2 là một sản phẩm phần mềm mẫu mực cho học phần Lập trình Hướng đối tượng:
- Khẳng định khả năng làm chủ các kỹ thuật cốt lõi trong C++: con trỏ, mảng động, danh sách liên kết, thao tác tệp tin.
- Vận dụng chuẩn xác và hài hòa 4 nguyên lý OOP (Đóng gói, Trừu tượng, Kế thừa, Đa hình), nạp chồng toán tử, quy tắc Rule of Three, xử lý ngoại lệ và thiết kế kiến trúc phân tầng.
- Chương trình hoạt động ổn định, chính xác, đã vượt qua toàn bộ các ca kiểm thử chức năng trên bộ dữ liệu 20 bản ghi thực tế.
