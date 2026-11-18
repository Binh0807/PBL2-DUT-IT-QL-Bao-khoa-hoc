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
   - Mã tác giả, Tên tác giả, Đơn vị công tác (có thể để trống), Địa chỉ thư điện tử (Email - kiểm tra định dạng chứa ký tự `@` và không chứa khoảng trắng), Học vị (`GS.TS`, `PGS.TS`, `TS`, `ThS`, `CN`...), Vai trò trong bài báo (`Tac gia chinh`, `Tac gia lien he`, `Dong tac gia`...).

---

## 2. DANH SÁCH CHỨC NĂNG CỦA CHƯƠNG TRÌNH

Giao diện hệ thống được thiết kế dạng menu 2 cột trực quan với 15 chức năng chính (đánh số từ 1 đến 15) và chức năng 0 để thoát (kèm kiểm tra thay đổi chưa lưu):

```text
+=======================================================================+
|            QUAN LY BAI BAO KHOA HOC (Hien co: N bai bao)              |
+-----------------------------------+-----------------------------------+
| [ HIEN THI & THEM / CHEN ]        | [ CAP NHAT & THONG KE ]           |
|  1. In danh sach bai bao          | 10. Xoa bai bao                   |
|  2. Them vao dau danh sach        | 11. Sua thong tin bai bao         |
|  3. Them vao cuoi danh sach       | 12. Thong ke so luong bai bao     |
|  4. Chen tai vi tri bat ky        | --------------------------------- |
|  5. Chen theo thu tu sap xep      | [ DU LIEU FILE (records/) ]       |
| --------------------------------- | 13. Export du lieu ra file        |
| [ TRA CUU, LOC & SAP XEP ]        | 14. Nap lai du lieu tu file       |
|  6. Tim kiem bai bao              | 15. Nap them du lieu tu file      |
|  7. Loc bai bao & Xuat file       | --------------------------------- |
|  8. Sap xep danh sach             |  0. Thoat chuong trinh            |
|  9. Tra cuu & DS Tac gia          |                                   |
+=======================================================================+
```

### 2.1. Nhóm Hiển thị & Thêm / Chèn dữ liệu
- **Chức năng 1: In danh sách bài báo (`print`)**: Xuất toàn bộ danh sách bài báo dạng bảng kẻ viền 11 cột vừa khớp trên **1 dòng màn hình console (119 ký tự)**: STT, Mã BB, Tên bài báo, Mã TC, Tạp chí, Loại, Số, Tập, Năm, NXB, Tác giả. Toàn bộ dữ liệu ngoài tác giả của một bài báo được ghi trên dòng đầu tiên; cột Tác giả hiển thị **mỗi tác giả trên 1 dòng riêng**, in hết danh sách tác giả của bài báo đó rồi mới kẻ đường ngăn cách và xuống bài báo tiếp theo.
- **Chức năng 2: Thêm vào đầu danh sách (`addfirst`)**: Khởi tạo bản ghi bài báo mới và chèn lên vị trí đầu tiên của danh sách liên kết, cập nhật lại `head`.
- **Chức năng 3: Thêm vào cuối danh sách (`addlast`)**: Khởi tạo bản ghi bài báo mới và gắn vào vị trí cuối cùng của danh sách liên kết, cập nhật lại `tail`.
- **Chức năng 4: Chèn tại vị trí bất kỳ (`add`)**: Cho phép người dùng nhập vị trí $k \in [1, \text{size} + 1]$ để chèn bài báo vào chính xác vị trí mong muốn (nhập `0` để thoát ngay nếu chọn nhầm).
- **Chức năng 5: Chèn theo thứ tự sắp xếp (`addSorted`)**: Người dùng chọn 1 trong 7 tiêu chí (Mã BB, Tên BB, Tác giả, Mã TC, Tên TC, NXB, Năm XB) và chiều (Tăng dần/Giảm dần). Chương trình sẽ duyệt tìm đúng vị trí logic và chèn phần tử vào, giữ nguyên trật tự sắp xếp của danh sách.
- **Đặc điểm trải nghiệm người dùng khi Thêm / Chèn:**
  - **Kiểm tra trùng mã tức thời:** Ngay khi người dùng vừa nhập `MaBaiBao` (hoặc `MaTacGia` trong bài báo), nếu mã đã tồn tại, hệ thống lập tức cảnh báo và cho phép chọn: `1. Ghi đè`, `2. Nhập lại mã`, hoặc `0. Thoát chức năng` (không bắt nhập hết các trường còn lại rồi mới báo lỗi).
  - **Kiểm tra hợp lệ từng trường tại chỗ:** Nếu bất kỳ trường nào nhập sai (bỏ trống, nhập chữ vào ô số, ngoài khoảng giá trị, sai định dạng email), chương trình lập tức thông báo lỗi và cho phép chọn `1. Nhập lại` ngay tại trường đó hoặc `0. Thoát chức năng hiện tại`.
  - **Xác nhận và Lặp lại:** Hiển thị bản xem trước và yêu cầu xác nhận (`1: Đồng ý, 0: Hủy bỏ`) trước khi lưu, sau đó hỏi người dùng có muốn tiếp tục thêm/chèn bài báo khác không.

### 2.2. Nhóm Tra cứu, Lọc & Sắp xếp dữ liệu
- **Chức năng 6: Tìm kiếm bài báo (`Search`)**: Hỗ trợ tra cứu theo 11 tiêu chí linh hoạt (Mã BB, Tên BB, Mã TG, Tên TG, Đơn vị công tác, Học vị tác giả, Vai trò tác giả, Mã TC, Tên TC, NXB, Năm XB). Sau mỗi lần tìm kiếm, chương trình **giữ người dùng ở lại menu Tìm kiếm** cho tới khi chọn `0. Quay lại menu chính`.
- **Chức năng 7: Lọc bài báo & Xuất file (`Search::locBaiBao`, `File::xuatDanhSach`)**:
  - Cho phép lọc bài báo theo bất kỳ trường dữ liệu nào của **Bài báo / Tạp chí / Tác giả** (15 trường: Mã BB, Tên BB, Mã TC, Tên TC, Loại TC, NXB, khoảng Số XB, khoảng Tập XB, khoảng Năm XB, Mã TG, Tên TG, Đơn vị công tác, Học vị, Vai trò, Email).
  - Sau khi lọc, chương trình in bảng các bài báo hợp lệ ra màn hình và cho phép người dùng chọn:
    1. **Xuất dữ liệu đã lọc ra file mới** (tự động lưu trong thư mục `records/`).
    2. **Lọc tiếp trên danh sách kết quả hiện tại** (kết hợp nhiều điều kiện lọc).
    3. **Đặt lại bộ lọc** để lọc mới trên toàn bộ danh sách.
    4. **Quay lại menu chính (`0`)**.
- **Chức năng 8: Sắp xếp danh sách (`Sort`)**: Sắp xếp toàn bộ danh sách liên kết theo 7 tiêu chí (Mã, Tên, Tác giả đầu tiên, Mã TC, Tên TC, NXB, Năm) với 2 tùy chọn chiều: Tăng dần hoặc Giảm dần. Sau khi sắp xếp, chương trình **vẫn ở lại menu Sắp xếp** cho đến khi người dùng chọn `0. Quay lại menu chính`.
- **Chức năng 9: Tra cứu & Xuất danh sách Tác giả (`Search::xuatTatCaTacGia`, `Search::traCuuTacGia`)**:
  - **Xuất tất cả tác giả**: In bảng tổng hợp toàn bộ tác giả phân biệt với đầy đủ thông tin (`STT`, `Mã TG`, `Tên tác giả`, `Học vị`, `Vai trò`, `Đơn vị công tác`, `Email`) kèm **số bài báo đã góp mặt (`So BB`)**.
  - **Tra cứu chi tiết tác giả** theo 6 tiêu chí (`Mã tác giả`, `Tên tác giả`, `Đơn vị công tác`, `Học vị`, `Vai trò`, `Email`): Xuất toàn bộ thông tin tác giả kèm số lượng và danh sách chi tiết từng bài báo mà tác giả đó đã góp mặt.

### 2.3. Nhóm Cập nhật & Thống kê
- **Chức năng 10: Xóa bài báo (`remove`)**: Hỗ trợ 5 cơ chế xóa (Xóa đầu, Xóa cuối, Xóa tại vị trí $k$, Xóa theo Mã BB, Xóa toàn bộ), có hiển thị chi tiết và **hỏi xác nhận trước khi xóa**, sau khi xóa hỏi người dùng có muốn tiếp tục xóa thêm không.
- **Chức năng 11: Sửa thông tin bài báo (`editID`)**: Tìm bài báo theo mã (cho nhập lại ngay nếu mã sai) và mở menu cập nhật bài báo, tạp chí, hoặc tác giả (bao gồm sửa Tên, Đơn vị, Email, Học vị, Vai trò).
- **Chức năng 12: Thống kê số lượng bài báo (`ThongKe`)**: Thống kê số lượng và tỷ lệ % theo Năm xuất bản, Loại tạp chí, Nhà xuất bản, và theo Tác giả (số bài báo đã góp mặt).

### 2.4. Nhóm Tệp tin (`File`, thư mục `records/`) & Lưu thay đổi trước khi thoát
- **Vị trí lưu trữ chuẩn tại thư mục `records/`**: Mọi tệp dữ liệu và bản ghi đều được lưu trữ và đọc từ thư mục `records/` nằm cùng cấp với file `.exe` của chương trình (mặc định khi khởi động nạp từ `records/dulieu_mau.txt`).
- **Tự động chuẩn hóa đường dẫn `records/` và đuôi `.txt` (`File::chuanHoaTenFile`)**: Người dùng chỉ cần nhập tên file (ví dụ `ketqua` hoặc `record_01`), chương trình tự động chuẩn hóa thành `records/ketqua.txt`, `records/record_01.txt`.
- **Chức năng 13, 14, 15**: Export dữ liệu ra file (`File::xuatFile`), Nạp lại dữ liệu từ file (`File::docFile`), Nạp thêm dữ liệu từ file (`File::themTuFile`).
- **Chức năng 0: Kiểm tra và hỏi lưu khi DB có sự thay đổi trước khi thoát (`xuLyLuuTruocKhiThoat`)**: Khi cơ sở dữ liệu trong bộ nhớ có bất kỳ sự thay đổi nào (thêm, chèn, sửa, xóa, sắp xếp, nạp thêm), trước khi thoát chương trình sẽ tự động hỏi ý kiến người dùng:
  1. **Ghi đè** vào file hiện tại (`records/dulieu_mau.txt`).
  2. **Lưu mới** sang một file khác trong thư mục `records/`.
  3. **Huỷ bỏ không lưu** và thoát ngay.
  4. **Quay lại menu chính (`0`)** nếu chưa muốn thoát.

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
|   (File.cpp) |        | toàn & Ngoại |        |    bảng      |
| (FILE* I/O)  |        | lệ (LoiNgoaiLe)|      |  (DinhDang)  |
+--------------+--------+--------------+--------+--------------+
```

1. **Khởi động (Initialization):** `main()` gọi `File::docFile(FILE_MAC_DINH)`. Tệp `records/dulieu_mau.txt` được mở ở chế độ đọc, phân tích các dòng văn bản và nạp các đối tượng `BaiBaoKH` vào DSLK đơn. Nếu tệp không tồn tại, ngoại lệ `LoiNgoaiLe` được bắt gọn và chương trình bắt đầu với danh sách rỗng thay vì bị sự cố (crash).
2. **Vòng lặp tương tác (Interactive Event Loop):** Hiển thị menu chính kèm sĩ số bài báo hiện tại và trạng thái thay đổi dữ liệu. Người dùng nhập mã chức năng (0..15). Từng chức năng được đóng gói trong khối `try - catch (const LoiNgoaiLe& e)` riêng biệt, giúp bắt mọi lỗi nghiệp vụ (nhập sai kiểu dữ liệu, vượt biên, mã trùng, dữ liệu rỗng) và in thông báo rõ ràng mà không làm gián đoạn chương trình.
3. **Kết thúc (Termination):** Khi người dùng chọn `0`, nếu cơ sở dữ liệu có sự thay đổi chưa lưu (`dbThayDoi == true`), hệ thống sẽ hỏi người dùng chọn **Ghi đè**, **Lưu mới**, hoặc **Huỷ bỏ không lưu**, sau đó gọi `BaiBaoKH::clear()` để giải phóng toàn bộ các node trên heap, thu hồi bộ nhớ mảng tác giả và chuỗi ký tự, tránh triệt để rò rỉ bộ nhớ (memory leaks).

### 3.2. Cấu trúc dữ liệu Danh sách Liên kết Đơn (Singly Linked List)
Chương trình sử dụng cấu trúc **Danh sách liên kết đơn nhúng trực tiếp (Intrusive Linked List)**:
- Mỗi đối tượng `BaiBaoKH` vừa chứa các trường thông tin bài báo, vừa đóng vai trò là một Node với con trỏ `BaiBaoKH* next`.
- Danh sách được quản lý tập trung thông qua 3 thuộc tính tĩnh (`static`):
  - `BaiBaoKH* head`: Con trỏ trỏ tới phần tử đầu danh sách.
  - `BaiBaoKH* tail`: Con trỏ trỏ tới phần tử cuối danh sách (giúp thao tác `addlast` đạt độ phức tạp $O(1)$).
  - `int size`: Biến đếm số lượng phần tử hiện có ($O(1)$ khi truy vấn kích thước danh sách).

### 3.3. Cơ chế Lưu trữ và Phân tích cú pháp File (`File`, thư mục `records/`)
- **Thư mục lưu trữ cố định (`records/`):** Tất cả các tệp bản ghi input/output đều nằm trong thư mục `records/` cùng cấp với file `.exe` của chương trình.
- **Định dạng lưu trữ:** Sử dụng tệp văn bản thuần (Text file) phân cách bằng ký tự `|` (Pipe-delimited), giữa các bài báo có dòng kẻ phân cách trực quan `----------------------------------------------------------------------` để dễ quan sát.
- **Cấu trúc phân cấp bản ghi (chương trình tự động đếm số lượng tác giả):**
  - Dòng đầu của mỗi khối: Bản ghi bài báo gồm **9 trường** (không cần lưu chỉ số số lượng tác giả):  
    `MaBB|TenBB|MaTC|TenTC|LoaiTC|NXB|SoXB|TapXB|NamXB`
  - Các dòng tiếp theo ngay bên dưới: Mỗi dòng mô tả 1 tác giả gồm **6 trường**:  
    `MaTG|TenTG|DonVi|Email|HocVi|VaiTro`
  - Dòng ngăn cách kết thúc khối bài báo:  
    `----------------------------------------------------------------------`
- **Tự động đếm tác giả và chuẩn hóa đường dẫn file:** Khi đọc tệp, `File::themTuFile()` tự động nhận diện dòng 9 trường là tiêu đề bài báo mới và tự động đếm, cấp phát nối tiếp các dòng 6 trường bên dưới vào mảng động tác giả của bài báo đó. Hàm `File::chuanHoaTenFile()` tự động gắn tiền tố `records/` và hậu tố `.txt` nếu người dùng chỉ nhập tên tệp.
- **Bộ đọc tệp tùy biến:** `docDongFile()` đọc từng ký tự bằng `fgetc()`, tự động mở rộng bộ đệm động `char*` gấp đôi kích thước khi chuỗi dài. Sử dụng mẫu RAII (`TapTin`) đảm bảo `FILE*` luôn được `fclose()` an toàn dù có ngoại lệ xảy ra.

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
| **`ThucThe`** | Abstract Base Class | Lớp gốc chứa `MaDinhDanh` chung và giao diện đa hình cho mọi thực thể. | `MaDinhDanh`, `getID()`, `setID()`, `Nhapthongtin()`, `Xuatthongtin()`, `Suathongtin()`, `toDong()`. |
| **`String`** | Data Type Class | Lớp chuỗi ký tự tự quản lý bộ nhớ động qua `char*`, thay thế `std::string`. | `data`, `length`, `compare()`, `toLower()`, `containsIgnoreCase()`, `trim()`, toán tử `+`, `==`, `[]`. |
| **`Nguoi`** | Base Domain Class | Lớp cơ sở đại diện cho con người (kế thừa `ThucThe`), hỗ trợ liên hệ đa kênh. | `HoTen`, `DonVi`, `Email`, `SoDienThoai`, `DiaChi`, `coEmail()`, `coSDT()`, `kiemTraLienHe()`. |
| **`TacGia`** | Domain Entity | Kế thừa `Nguoi`, bổ sung học vị, lĩnh vực và DSLK độc lập; `goBo()` kiểm tra ràng buộc toàn vẹn. | `HocVi`, `LinhVuc`, `xuatChiTietKemBaiBao()`, static `head/tail/size`, `timID()`, `removeID()`. |
| **`TapChi`** | Abstract Entity | Kế thừa `ThucThe`, quản lý danh mục tạp chí đa hình; `goBo()` chặn xóa nếu còn bài báo tham chiếu. | `TenTapChi`, `NXB`, `getPhanLoai()`, `getLoaiTapChi()`, `getThongTinXepHang()`, `clone()`. |
| **`TapChiQuocTe`** | Derived Entity | Kế thừa `TapChi`, quản lý tạp chí quốc tế (ISI/SCIE/Scopus). | `ChiMuc`, `Quartile`, `ImpactFactor`, nạp/xuất/sửa đặc thù quốc tế. |
| **`TapChiTrongNuoc`** | Derived Entity | Kế thừa `TapChi`, quản lý tạp chí trong nước. | `Nganh`, nạp/xuất/sửa đặc thù trong nước. |
| **`BaiBaoKH`** | Abstract Core Entity | Kế thừa `ThucThe`, quản lý thông tin chung, mảng động `dsMaTacGia[]`/`dsVaiTro[]` và DSLK đa hình. | `TenBaiBao`, `namxuatban`, `dsMaTacGia`, `dsVaiTro`, `demBaiBaoCuaTacGia()`, `demBaiBaoCuaTapChi()`. |
| **`BaiBaoTapChi`** | Derived Core Entity | Kế thừa `BaiBaoKH`, liên kết `TapChi` qua khóa ngoại `maTapChi`. | `maTapChi`, `soxuatban`, `tapxuatban`, `getTapChi()`. |
| **`BaiBaoHoiNghi`** | Derived Core Entity | Kế thừa `BaiBaoKH`, lưu thông tin hội nghị khoa học. | `TenHoiNghi`, `DiaDiem`, `HangCore`. |
| **`QuanLyTacGia` / `TapChi` / `BaiBao`** | Manager Facades | Bao bọc thao tác quản lý danh sách tách biệt cho từng loại thực thể. | `soLuong()`, `timTheoMa()`, `themDau()`, `themCuoi()`, `xoaTheoMa()`, `suaTheoMa()`, `inDanhSach()`. |
| **`Search`** | Utility / Service | Tìm kiếm đa tiêu chí, lọc 16 trường và truy xuất nhanh (drill-down) theo mã. | `truyXuatTheoMaBatKy()`, `xuLyTruyXuatNhanhTheoMa()`, `hoiTruyXuatNhanh()`, `locBaiBao()`. |
| **`Sort`** | Utility / Service | Sắp xếp (hoán đổi liên kết con trỏ) và chèn có thứ tự vào DSLK đa hình. | `sort()`, `addSorted()`, `compare()`. |
| **`ThongKe`** | Utility / Service | Tính toán số liệu thống kê và tỷ lệ (%) theo năm, loại BB/TC, NXB, tác giả. | `ThongkeNam()`, `ThongkeLoai()`, `ThongkeNXB()`, `ThongkeTacGia()`. |
| **`File`** | Persistence Service | Đọc/ghi đa file (`tacgia.txt`, `tapchi.txt`, `baibao.txt`), sao lưu `.bak` và ghi an toàn `.tmp`, xuất báo cáo `*_statistics.txt`. | `docHeThong()`, `xuatHeThong()`, `docFileTacGia()`, `xuatFile()`, `xuatDanhSach()`, `xuatTatCaBaoCao()`. |
| **`NhapLieu` / `DinhDang` / `LoiNgoaiLe`** | Helper & Exception | Nhập liệu an toàn chống trôi dòng, kẻ bảng 118 ký tự/dòng và ném/bắt ngoại lệ. | `docSo()`, `docDong()`, `canTrai()`, `inTieuDeMenu()`, `what()`, `taoHuy()`. |

### 5.2. Sơ đồ Lớp UML (Mermaid Class Diagram)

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
        +coEmail() bool
        +coSDT() bool
        +coDiaChi() bool
        +getLienHe() String
        +kiemTraLienHe() void
    }

    class TacGia {
        -String HocVi
        -String LinhVuc
        -static TacGia* head
        -static TacGia* tail
        -static int size
        -goBo(target) void$
        +xuatChiTietKemBaiBao() void
        +timID(ma) TacGia*$
        +removeID(ma) void$
    }

    class TapChi {
        <<abstract>>
        #String TenTapChi
        #String NXB
        #TapChi* next
        #static TapChi* head
        #static TapChi* tail
        #static int size
        #goBo(target) void$
        +getPhanLoai() String*
        +getLoaiTapChi() String*
        +getThongTinXepHang() String*
        +clone() TapChi*
        +xuatChiTietKemBaiBao() void
    }

    class TapChiQuocTe {
        -String ChiMuc
        -String Quartile
        -String ImpactFactor
        +getPhanLoai() String
        +getThongTinXepHang() String
    }

    class TapChiTrongNuoc {
        -String Nganh
        +getPhanLoai() String
        +getThongTinXepHang() String
    }

    class BaiBaoKH {
        <<abstract>>
        #String TenBaiBao
        #int namxuatban
        #String* dsMaTacGia
        #String* dsVaiTro
        #int soTacGia
        #BaiBaoKH* next
        #static BaiBaoKH* head
        #static BaiBaoKH* tail
        #static int size
        +getLoaiBaiBao() String*
        +getNoiCongBoTomTat() String*
        +clone() BaiBaoKH*
        +demBaiBaoCuaTacGia(ma) int$
        +coBaiBaoChiCoTacGia(ma, out) bool$
        +demBaiBaoCuaTapChi(ma) int$
    }

    class BaiBaoTapChi {
        -String maTapChi
        -int soxuatban
        -int tapxuatban
        +getTapChi() const TapChi*
    }

    class BaiBaoHoiNghi {
        -String TenHoiNghi
        -String DiaDiem
        -String HangCore
    }

    class QuanLyTacGia {
        +timTheoMa(ma) TacGia*$
        +xoaTheoMa(ma) void$
    }

    class QuanLyTapChi {
        +timTheoMa(ma) TapChi*$
        +xoaTheoMa(ma) void$
    }

    class QuanLyBaiBao {
        +timTheoMa(ma) BaiBaoKH*$
        +xoaTheoMa(ma) void$
    }

    class Search {
        +truyXuatTheoMaBatKy(ma) bool$
        +hoiTruyXuatNhanh() void$
        +locBaiBao(ds, n, tc, key, tu, den) int$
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
        +docHeThong(fTG, fTC, fBB) int$
        +xuatHeThong(fTG, fTC, fBB) int$
        +xuatFile(tenFile) int$
        +xuatTatCaBaoCao() void$
    }

    ThucThe <|-- Nguoi
    Nguoi <|-- TacGia
    ThucThe <|-- TapChi
    TapChi <|-- TapChiQuocTe
    TapChi <|-- TapChiTrongNuoc
    ThucThe <|-- BaiBaoKH
    BaiBaoKH <|-- BaiBaoTapChi
    BaiBaoKH <|-- BaiBaoHoiNghi

    QuanLyTacGia ..> TacGia
    QuanLyTapChi ..> TapChi
    QuanLyBaiBao ..> BaiBaoKH

    BaiBaoTapChi ..> TapChi : maTapChi (FK)
    BaiBaoKH ..> TacGia : dsMaTacGia[] (FK)
    TacGia ..> BaiBaoKH : goBo() kiem tra rang buoc
    TapChi ..> BaiBaoKH : goBo() kiem tra khoa ngoai

    Search ..> BaiBaoKH : friend / drill-down
    Search ..> TacGia : drill-down
    Search ..> TapChi : drill-down
    Sort ..> BaiBaoKH : friend / pointer-sort
    ThongKe ..> BaiBaoKH : friend
    File ..> ThucThe : toDong() / .bak + .tmp
```

### 5.2b. Sơ đồ Quan hệ giữa các Đối tượng (Object & Key-Reference Diagrams)

Thay vì sao chép hoặc sở hữu trực tiếp bản sao `TapChi` và `TacGia*` trong `BaiBaoKH` (dễ gây trùng lặp dữ liệu và lỗi Double Free), hệ thống quản lý **3 danh mục thực thể độc lập** liên kết với nhau qua **Mã định danh (`MaDinhDanh`)**:

```mermaid
erDiagram
    TACGIA ||--o{ THAM_GIA_BAIBAO : "MaDinhDanh (TG..)"
    BAIBAOKH ||--|{ THAM_GIA_BAIBAO : "dsMaTacGia[] + dsVaiTro[]"
    TAPCHI ||--o{ BAIBAOKH : "maTapChi (TC..)"

    TACGIA {
        string MaDinhDanh PK "VD: TG01"
        string HoTen
        string HocVi
        string LinhVuc
        string DonVi
        string Email_SDT_DiaChi "It nhat 1 kenh"
    }

    TAPCHI {
        string MaDinhDanh PK "VD: TC01, TC24"
        string PhanLoai "QUOCTE | TRONGNUOC"
        string TenTapChi
        string NXB
        string DacThu "ChiMuc+Q+IF | Nganh"
    }

    THAM_GIA_BAIBAO {
        string MaBaiBao FK
        string MaTacGia FK
        string VaiTro "Tac gia chinh | Lien he | Dong tac gia"
    }

    BAIBAOKH {
        string MaDinhDanh PK "VD: BB001, BB025"
        string LoaiBaiBao "TAPCHI | HOINGHI"
        string TenBaiBao
        int NamXuatBan
        string MaTapChi FK "Chi co o BaiBaoTapChi"
        string HoiNghi_DiaDiem_Core "Chi co o BaiBaoHoiNghi"
    }
```

```mermaid
flowchart LR
    subgraph BB["Danh mục Bài báo (BaiBaoKH* List)"]
        B1["bb001 : BaiBaoTapChi<br/>MaDinhDanh = BB001<br/>maTapChi = TC01<br/>dsMaTacGia = [TG01, TG02, TG03]"]
        B2["bb025 : BaiBaoHoiNghi<br/>MaDinhDanh = BB025<br/>TenHoiNghi = NeurIPS 2017<br/>dsMaTacGia = [TG04, TG06]"]
    end

    subgraph TC["Danh mục Tạp chí (TapChi* List)"]
        C1["tc01 : TapChiQuocTe<br/>MaDinhDanh = TC01 (Nature)<br/>ISI | Q1 | IF: 64.8"]
        C2["tc24 : TapChiTrongNuoc<br/>MaDinhDanh = TC24<br/>Nganh: Cong nghe thong tin"]
    end

    subgraph TG["Danh mục Tác giả (TacGia List)"]
        G1["tg01 : TacGia<br/>MaDinhDanh = TG01 (Yann LeCun)<br/>Email + SDT + Dia chi"]
        G2["tg02 : TacGia<br/>MaDinhDanh = TG02 (Yoshua Bengio)<br/>Chi co SDT + Dia chi"]
        G4["tg04 : TacGia<br/>MaDinhDanh = TG04 (David Silver)<br/>Email + SDT"]
    end

    B1 -->|"tra cuu maTapChi = TC01"| C1
    B1 -->|"dsMaTacGia[0] + Vai tro"| G1
    B1 -->|"dsMaTacGia[1] + Vai tro"| G2
    B2 -->|"dsMaTacGia[0] + Vai tro"| G4
```

### 5.3. Đặc tả chi tiết chức năng của các hàm trong từng lớp và module

Dưới đây là phần giải thích chi tiết từng hàm (phương thức, hàm dựng, hàm hủy, toán tử nạp chồng và hàm nội bộ) trong từng lớp của chương trình:

---

#### 1. Lớp cơ sở trừu tượng `ThucThe` (`ThucThe.h`)
Là lớp gốc (Abstract Base Class) định nghĩa giao diện chung cho các đối tượng thực thể dữ liệu trong hệ thống:
- `virtual ~ThucThe()`: Hàm hủy ảo (virtual destructor), đảm bảo khi xóa một đối tượng dẫn xuất thông qua con trỏ lớp cha `ThucThe*` thì hàm hủy của lớp con sẽ được kích hoạt đúng cách, tránh rò rỉ bộ nhớ.
- `virtual String getID() const = 0`: Hàm thuần ảo lấy mã định danh duy nhất của thực thể (Mã tạp chí, Mã tác giả, hoặc Mã bài báo).
- `virtual void Nhapthongtin() = 0`: Hàm thuần ảo bắt buộc các lớp con cài đặt quy trình nhập dữ liệu từ bàn phím.
- `virtual void Xuatthongtin() const = 0`: Hàm thuần ảo bắt buộc các lớp con cài đặt quy trình hiển thị chi tiết thông tin đối tượng ra màn hình.
- `virtual void Suathongtin() = 0`: Hàm thuần ảo bắt buộc các lớp con cài đặt menu chỉnh sửa trực tiếp các thuộc tính của đối tượng.
- `virtual String toDong() const = 0`: Hàm thuần ảo chuyển đổi (serialize) toàn bộ dữ liệu của đối tượng thành một chuỗi định dạng chuẩn (ngăn cách bằng dấu `|`) để ghi xuống tệp tin.

---

#### 2. Lớp `TapChi` (`TapChi.h`, `TapChi.cpp`) — *Kế thừa công khai từ lớp `ThucThe` (`class TapChi : public ThucThe`)*
Đại diện cho tạp chí khoa học nơi bài báo được công bố; là thành phần bên trong `BaiBaoKH` (quan hệ Composition 1-1):
- **Hàm kiểm tra nội bộ (`static` trong `TapChi.cpp`):**
  - `kiemTraKhongRong(const String& giaTri, const char* tenTruong)`: Kiểm tra chuỗi truyền vào có bị rỗng hay không; nếu rỗng thì ném ngoại lệ `LoiNgoaiLe` kèm tên trường bị lỗi.
- **Hàm dựng (Constructors):**
  - `TapChi()`: Khởi tạo mặc định một đối tượng tạp chí với các thuộc tính chuỗi rỗng (`""`).
  - `TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb)`: Khởi tạo đối tượng tạp chí với 4 tham số thông qua việc gọi các hàm `set...` để kiểm tra tính hợp lệ ngay từ đầu.
- **Nhóm hàm truy vấn (Getters):**
  - `getMaTapChi() const`: Trả về mã tạp chí (`MaTapChi`).
  - `getTenTapChi() const`: Trả về tên tạp chí (`TenTapChi`).
  - `getLoaiTapChi() const`: Trả về phân loại tạp chí (`LoaiTapChi`, ví dụ: `ISI-Q1`, `Scopus-Q1`, `Quoc gia`).
  - `getNXB() const`: Trả về tên nhà xuất bản (`NXB`).
- **Nhóm hàm cập nhật (Setters):**
  - `setMaTapChi(String maTapChi)`: Kiểm tra mã không rỗng rồi gán cho `MaTapChi`.
  - `setTenTapChi(String tenTapChi)`: Kiểm tra tên không rỗng rồi gán cho `TenTapChi`.
  - `setLoaiTapChi(String loaiTapChi)`: Kiểm tra loại tạp chí không rỗng rồi gán cho `LoaiTapChi`.
  - `setNXB(String nxb)`: Kiểm tra tên nhà xuất bản không rỗng rồi gán cho `NXB`.
- **Nhóm hàm đa hình ghi đè (`override`) từ lớp cha `ThucThe`:**
  - `Nhapthongtin() override`: Nhập lần lượt Mã tạp chí, Tên tạp chí, Loại tạp chí và Nhà xuất bản từ bàn phím thông qua `NhapLieu::docDong`.
  - `Xuatthongtin() const override`: In 4 thông tin của tạp chí ra màn hình theo từng dòng.
  - `Suathongtin() override`: Hiển thị menu con cho phép chọn sửa từng thuộc tính (1. Tên tạp chí, 2. Loại tạp chí, 3. Nhà xuất bản, 0. Hoàn tất) trong vòng lặp có bắt ngoại lệ `LoiNgoaiLe`.
  - `getID() const override`: Trả về mã định danh của tạp chí (`MaTapChi`).
  - `toDong() const override`: Ghép 4 thuộc tính thành chuỗi `"MaTapChi|TenTapChi|LoaiTapChi|NXB"` để lưu vào file.

---

#### 3. Lớp `TacGia` (`TacGia.h`, `TacGia.cpp`) — *Kế thừa công khai từ lớp `ThucThe` (`class TacGia : public ThucThe`)*
Đại diện cho một tác giả tham gia viết bài báo khoa học; được quản lý trong mảng động của từng `BaiBaoKH`:
- **Hàm dựng (Constructors):**
  - `TacGia()`: Khởi tạo mặc định đối tượng tác giả với các thuộc tính chuỗi rỗng.
  - `TacGia(String maTacGia, String tenTacGia, String donVi, String email, String hocVi = "TS", String vaiTro = "Dong tac gia")`: Khởi tạo tác giả với đầy đủ 6 thông tin và kiểm tra hợp lệ qua các hàm `set...`.
- **Nhóm hàm truy vấn (Getters) & Kiểm tra:**
  - `getMaTacGia() const`, `getTenTacGia() const`, `getDonVi() const`, `getEmail() const`, `getHocVi() const`, `getVaiTro() const`: Trả về mã tác giả, họ tên, đơn vị công tác, email, học vị và vai trò của tác giả.
  - `coDonVi() const`: Trả về `true` nếu tác giả có khai báo đơn vị công tác (`!DonVi.empty()`), ngược lại trả về `false`.
- **Nhóm hàm cập nhật (Setters):**
  - `setMaTacGia(String maTacGia)`, `setTenTacGia(String tenTacGia)`, `setHocVi(String hocVi)`, `setVaiTro(String vaiTro)`: Kiểm tra không được để trống trước khi gán.
  - `setDonVi(String donVi)`: Gán tên đơn vị công tác (cho phép để trống nếu là nhà nghiên cứu độc lập).
  - `setEmail(String email)`: Kiểm tra tính hợp lệ của email (phải chứa ký tự `'@'` không nằm ở vị trí đầu hay cuối chuỗi, và không chứa khoảng trắng `' '`) trước khi gán; nếu sai ném `LoiNgoaiLe`.
- **Nhóm hàm đa hình ghi đè (`override`) từ lớp cha `ThucThe`:**
  - `Nhapthongtin() override` & `nhapThongTinVoiMa(const String& maTacGia)`: Nhập Mã tác giả, Tên tác giả, Đơn vị công tác (cho phép rỗng), Email, Học vị và Vai trò từ bàn phím.
  - `Xuatthongtin() const override`: In đầy đủ 6 thông tin chi tiết của tác giả.
  - `Suathongtin() override`: Hiển thị menu chỉnh sửa thông tin tác giả (1. Tên tác giả, 2. Đơn vị công tác, 3. Email, 4. Học vị, 5. Vai trò, 0. Quay lại).
  - `getID() const override`: Trả về mã định danh tác giả (`MaTacGia`).
  - `toDong() const override`: Kết xuất chuỗi bản ghi 6 trường `"MaTacGia|TenTacGia|DonVi|Email|HocVi|VaiTro"` để ghi ra file.

---

#### 4. Lớp `BaiBaoKH` (`BaiBaoKH.h`, `BaiBaoKH.cpp`) — *Kế thừa công khai từ lớp `ThucThe` (`class BaiBaoKH : public ThucThe`)*
Là lớp trung tâm của chương trình: vừa mô tả thực thể Bài báo khoa học (chứa 1 `TapChi` và mảng động `TacGia*`), vừa đóng vai trò là Node và quản lý Danh sách liên kết đơn toàn cục:
- **Nhóm hàm nội bộ quản lý bộ nhớ (`private`):**
  - `giaiPhong()`: Thu hồi vùng nhớ mảng động `delete[] dsTacGia`, đặt `dsTacGia = nullptr` và `soTacGia = 0`.
  - `sao(const BaiBaoKH& other)`: Sao chép sâu (Deep Copy) tất cả thuộc tính của bài báo `other`, cấp phát mảng `TacGia` mới và chép từng tác giả sang đối tượng hiện tại.
- **Nhóm hàm quản lý vòng đời đối tượng (Rule of Three):**
  - `BaiBaoKH()`: Constructor mặc định khởi tạo bài báo rỗng, các số bằng `0` và con trỏ `dsTacGia = nullptr`, `next = nullptr`.
  - `BaiBaoKH(String maBaiBao, String tenBaiBao, const TapChi& tc, int soXB, int tapXB, int namXB, const TacGia* dsTG, int soLuongTacGia)`: Constructor đầy đủ tham số, kiểm tra hợp lệ các trường và nạp danh sách tác giả thông qua `addTacGia()`.
  - `BaiBaoKH(const BaiBaoKH& other)`: Copy Constructor tạo bản sao độc lập từ `other` bằng hàm `sao(other)` (đặt `next = nullptr` để không làm hỏng liên kết danh sách).
  - `operator=(const BaiBaoKH& other)`: Toán tử gán sao chép sâu; kiểm tra tự gán (`this == &other`), gọi `giaiPhong()` xóa dữ liệu cũ rồi gọi `sao(other)`.
  - `~BaiBaoKH() override`: Hàm hủy tự động gọi `giaiPhong()` để giải phóng mảng động tác giả khi bài báo bị xóa.
- **Nhóm hàm truy vấn (Getters) & Cập nhật (Setters) thông tin bài báo:**
  - `getMaBaiBao() const`, `getTenBaiBao() const`, `getSoxuatban() const`, `getTapxuatban() const`, `getNamxuatban() const`, `getTapChi() const`, `getSoTacGia() const`, `getNext() const`: Trả về giá trị của các thuộc tính tương ứng.
  - `getTacGia(int i) const`: Trả về tham chiếu hằng tới tác giả thứ `i` trong mảng `dsTacGia` (ném ngoại lệ nếu `i < 0` hoặc `i >= soTacGia`).
  - `coTacGia(const String& maTacGia) const`: Duyệt mảng `dsTacGia` kiểm tra xem bài báo có tác giả mang mã `maTacGia` (không phân biệt hoa thường) hay không.
  - `getDanhSachTenTacGia() const`: Nối tên của tất cả tác giả trong bài báo thành một chuỗi cách nhau bởi dấu phẩy `", "` phục vụ việc in cột Tác giả trên bảng.
  - `setMaBaiBao(...)`, `setTenBaiBao(...)`, `setSoxuatban(...)`, `setTapxuatban(...)`, `setNamxuatban(...)`, `setTapChi(...)`: Gán giá trị mới kèm kiểm tra ràng buộc chặt chẽ (mã/tên không rỗng, số/tập xuất bản $\ge 1$, năm xuất bản thuộc đoạn $[1900, 2100]$, tạp chí phải có mã).
- **Nhóm hàm quản lý danh sách Tác giả bên trong bài báo:**
  - `addTacGia(const TacGia& tg)`: Kiểm tra mã tác giả không rỗng và chưa trùng trong bài báo, sau đó cấp phát mảng mới kích thước `soTacGia + 1`, chép các tác giả cũ sang và thêm `tg` vào cuối mảng.
  - `removeTacGia(const String& maTacGia)`: Tìm tác giả theo mã trong bài báo; đảm bảo bài báo phải còn tối thiểu 1 tác giả (nếu chỉ có 1 tác giả sẽ chặn không cho xóa), sau đó cấp phát mảng mới kích thước `soTacGia - 1` bỏ qua tác giả bị xóa.
  - `suaTacGia(const String& maTacGia)`: Tìm tác giả theo mã trong mảng `dsTacGia` và kích hoạt hàm `Suathongtin()` của tác giả đó.
- **Nhóm hàm đa hình ghi đè (`override`) từ lớp cha `ThucThe` & Hiển thị dòng:**
  - `Nhapthongtin() override`: Nhập toàn bộ thông tin bài báo, gọi `tc.Nhapthongtin()` để nhập tạp chí, nhập số lượng tác giả $n \ge 1$ và lặp $n$ lần gọi `tg.Nhapthongtin()` + `addTacGia(tg)`.
  - `Xuatthongtin() const override`: In khung chi tiết đầy đủ của bài báo, gọi `tapChi.Xuatthongtin()` và liệt kê từng tác giả (Mã, Tên, Đơn vị, Email).
  - `Suathongtin() override`: Hiển thị menu 8 tùy chọn cập nhật bài báo (1. Tên bài báo, 2. Số XB, 3. Tập XB, 4. Năm XB, 5. Thông tin tạp chí, 6. Thêm tác giả, 7. Xóa tác giả, 8. Sửa tác giả, 0. Hoàn tất).
  - `xuatDong(int stt) const`: Xuất thông tin bài báo vừa khớp trên 1 dòng màn hình console (`DO_RONG[11] = { 3, 5, 20, 5, 11, 6, 4, 3, 4, 8, 16 }`, tổng 119 ký tự): toàn bộ các trường ngoài tác giả chỉ ghi ở dòng đầu tiên, còn cột Tác giả in mỗi người 1 dòng; sau khi in hết các tác giả của bài báo mới kẻ đường ngăn cách và xuống bài báo tiếp theo.
  - `getID() const override`: Trả về mã bài báo (`MaBaiBao`).
  - `toDong() const override`: Tạo khối văn bản nhiều dòng để ghi ra file: dòng đầu gồm 9 trường của bài báo và tạp chí (`tapChi.toDong()`, không chứa chỉ số số lượng tác giả), theo sau bởi `soTacGia` dòng thông tin của từng tác giả (`dsTacGia[i].toDong()`).
- **Nhóm hàm tĩnh nội bộ (`private static`) hỗ trợ cấu trúc Danh sách liên kết:**
  - `taoNut(const BaiBaoKH& bb)`: Cấp phát động một node `BaiBaoKH` mới trên heap từ bản sao của `bb` và đặt `next = nullptr`.
  - `kiemTra(const BaiBaoKH& bb)`: Kiểm tra điều kiện toàn vẹn trước khi thêm vào danh sách (mã không trống, mã bài báo chưa tồn tại trong danh sách qua `timID`, có ít nhất 1 tác giả, tạp chí hợp lệ).
  - `goBo(BaiBaoKH* target)`: Ngắt kết nối node `target` khỏi danh sách liên kết, cập nhật lại `head`/`tail`, giải phóng vùng nhớ `delete target` và giảm biến đếm `size`.
  - `chenSau(BaiBaoKH* cur, const BaiBaoKH& bb)`: Tạo node mới từ `bb` và nối vào ngay phía sau node `cur`, tăng `size`.
- **Nhóm hàm tĩnh công khai (`public static`) quản trị Danh sách liên kết đơn:**
  - `getSize()`, `isEmpty()`, `getHead()`, `getTail()`: Truy vấn kích thước, kiểm tra rỗng và lấy con trỏ đầu/cuối danh sách.
  - `timID(const String& maBaiBao)`: Duyệt tuyến tính từ `head` đến hết danh sách để tìm node có `MaBaiBao` trùng khớp (không phân biệt hoa thường); trả về con trỏ `BaiBaoKH*` hoặc `nullptr`.
  - `clear()`: Duyệt xóa toàn bộ các node trong danh sách liên kết, thu hồi hoàn toàn bộ nhớ động trên heap và đặt lại `head = tail = nullptr`, `size = 0`.
  - `addfirst(const BaiBaoKH& bb)`: Kiểm tra hợp lệ và chèn node mới vào đầu danh sách liên kết ($O(1)$).
  - `addlast(const BaiBaoKH& bb)`: Kiểm tra hợp lệ và chèn node mới vào cuối danh sách liên kết thông qua con trỏ `tail` ($O(1)$).
  - `add(int k, const BaiBaoKH& bb)`: Chèn bài báo mới vào vị trí thứ $k$ ($1 \le k \le \text{size} + 1$) trong danh sách.
  - `removefirst()`, `removelast()`: Xóa bài báo ở đầu danh sách (`head`) hoặc cuối danh sách (`tail`).
  - `remove(int k)`: Duyệt tới vị trí thứ $k$ ($1 \le k \le \text{size}$) và xóa bài báo tại vị trí đó.
  - `removeID(const String& maBaiBao)`: Tìm bài báo theo mã `maBaiBao` và xóa khỏi danh sách.
  - `editID(const String& maBaiBao)`: Tìm bài báo theo mã `maBaiBao` và mở menu chỉnh sửa `Suathongtin()`.
  - `printHeader()`, `printFooter()`, `print()`: In tiêu đề 11 cột, đường kẻ chân bảng và duyệt in toàn bộ các bài báo trong danh sách.

---

#### 5. Lớp `String` (`String.h`, `String.cpp`)
Lớp tự cài đặt quản lý chuỗi ký tự động bằng con trỏ `char* data` và độ dài `int length` (thay thế hoàn toàn `std::string` và `<cstring>`):
- **Hàm nội bộ (`private`):**
  - `copy(const char* s)`: Đếm số ký tự của chuỗi `s`, cấp phát vùng nhớ `new char[length + 1]` và sao chép từng ký tự kèm ký tự kết thúc `'\0'`.
- **Hàm dựng, Hàm hủy & Toán tử gán (Rule of Three):**
  - `String()`, `String(const char* s)`, `String(const String& other)`: Khởi tạo chuỗi rỗng, khởi tạo từ C-string và Copy Constructor sao chép sâu.
  - `~String()`: Giải phóng mảng ký tự động `delete[] data`.
  - `operator=(const String& other)` & `operator=(const char* s)`: Toán tử gán sao chép sâu, giữ lại con trỏ cũ để xóa sau khi copy xong nhằm đảm bảo an toàn khi tự gán.
- **Nhóm hàm truy vấn & Toán tử thao tác chuỗi:**
  - `size() const`, `empty() const`, `c_str() const`: Trả về độ dài chuỗi, kiểm tra chuỗi rỗng và lấy con trỏ hằng `const char*`.
  - `operator[](int index) const` & `operator[](int index)`: Truy xuất đọc/ghi ký tự tại vị trí `index`.
  - `compare(const String& other) const`: So sánh thứ tự từ điển 2 chuỗi theo mã ASCII (trả về số âm, `0`, hoặc số dương).
  - `operator==`, `operator!=`, `operator<`, `operator>`: Các toán tử so sánh quan hệ gọi qua hàm `compare()`.
  - `operator+(const String& other)` & `operator+(const char* s)`: Cấp phát bộ đệm mới để nối hai chuỗi lại với nhau và trả về đối tượng `String` kết quả.
  - `toLower() const`: Tạo và trả về chuỗi mới đã đổi toàn bộ ký tự hoa `'A'..'Z'` thành chữ thường `'a'..'z'`.
  - `equalsIgnoreCase(const String& other) const`: Kiểm tra 2 chuỗi có bằng nhau không phân biệt chữ hoa/thường (`toLower() == other.toLower()`).
  - `containsIgnoreCase(const String& key) const`: Thuật toán đối sánh chuỗi con kiểm tra `key` có nằm trong chuỗi hiện tại hay không (không phân biệt hoa/thường), phục vụ tìm kiếm gần đúng.
  - `hasChar(char c) const`: Kiểm tra ký tự `c` có xuất hiện trong chuỗi hay không.
  - `substr(int start, int count) const`: Cắt và trả về chuỗi con bắt đầu từ chỉ số `start` với độ dài `count` ký tự.
- **Nhóm hàm tĩnh tiện ích (`static`) & Toán tử luồng (`friend`):**
  - `repeat(char c, int count)`: Sinh chuỗi gồm `count` ký tự `c` liên tiếp (hỗ trợ kẻ bảng và đệm khoảng trắng căn lề).
  - `fromInt(int value)`: Chuyển đổi số nguyên `int` (xử lý cả số âm và số `0`) thành chuỗi ký tự `String`.
  - `getline(istream& in, String& s)`: Đọc nguyên 1 dòng từ luồng nhập `in` (không bỏ qua khoảng trắng đầu dòng), tự động nhân đôi kích thước bộ đệm (`cap *= 2`) nếu dòng dài.
  - `friend operator>>(istream& in, String& s)` & `friend operator<<(ostream& out, const String& s)`: Hỗ trợ đọc và in trực tiếp đối tượng `String` với `cin >>` và `cout <<`.

---

#### 6. Lớp `LoiNgoaiLe` (`LoiNgoaiLe.h`, `LoiNgoaiLe.cpp`)
Lớp biểu diễn ngoại lệ tự định nghĩa (thay thế `<stdexcept>`), hỗ trợ phân biệt lỗi dữ liệu và tín hiệu thoát chức năng của người dùng:
- `LoiNgoaiLe(const String& thongBao, bool laHuy = false)`: Khởi tạo ngoại lệ chứa thông điệp mô tả lỗi và cờ đánh dấu hủy thao tác.
- `what() const`: Trả về chuỗi thông báo lỗi `thongBao`.
- `laHuy() const`: Trả về `true` nếu ngoại lệ là tín hiệu người dùng chủ động chọn thoát khỏi chức năng hiện tại.
- `taoHuy()` *(static)*: Sinh ngoại lệ đánh dấu thoát chức năng hiện tại (`laHuy = true`).

---

#### 7. Lớp `NhapLieu` (`NhapLieu.h`, `NhapLieu.cpp`)
Lớp tiện ích chứa các phương thức tĩnh (`static`) đảm bảo an toàn và phản hồi tức thời khi đọc dữ liệu từ bàn phím:
- `hoiNhapLaiHayThoat(const String& thongBaoLoi)`: Ngay khi phát hiện dữ liệu nhập không hợp lệ, lập tức in thông báo lỗi và cho người dùng chọn `1. Nhap lai` (để nhập lại ngay trường vừa sai) hoặc `0. Thoat chuc nang hien tai` (ném `LoiNgoaiLe::taoHuy()`).
- `docSo(const String& loiNhac, int nhoNhat, int lonNhat)`: Đọc một số nguyên trong vòng lặp kiểm tra tại chỗ; nếu nhập chữ hoặc số nằm ngoài đoạn `[nhoNhat, lonNhat]`, lập tức gọi `hoiNhapLaiHayThoat()` thay vì đợi nhập hết mới báo lỗi.
- `docDong(const String& loiNhac, bool choPhepRong, bool choPhep0DeThoat = false)`: Đọc 1 dòng văn bản; nếu `choPhep0DeThoat == true` và người dùng nhập `"0"` thì thoát ngay chức năng hiện tại; nếu bỏ trống trường bắt buộc thì gọi `hoiNhapLaiHayThoat()` để cho nhập lại ngay.
- `xacNhan(const String& cauHoi)`: Hỏi xác nhận từ người dùng (`1: Dong y, 0: Huy bo`) trước khi thực hiện các thao tác thêm, chèn, xóa, sửa, xuất/nạp file.
- `hoiTiepTuc(const String& cauHoi)`: Hỏi người dùng có muốn lặp lại thao tác vừa thực hiện (`1: Tiep tuc, 0: Quay lai`) đối với các chức năng Thêm, Chèn, Xóa, Sửa.

---

#### 8. Lớp `DinhDang` (`DinhDang.h`, `DinhDang.cpp`)
Lớp tiện ích định dạng văn bản, căn lề bảng và vẽ khung giao diện console:
- `canTrai(const String& s, int w)`: Căn lề trái chuỗi `s` trong độ rộng `w` ký tự; nếu `s` dài hơn `w` thì tự động cắt ngắn và thêm `"..."`.
- `canPhai(int giaTri, int w)`: Đổi số nguyên `giaTri` sang chuỗi và thêm khoảng trắng phía trước để căn lề phải trong ô rộng `w`.
- `canGiua(const String& s, int w)`: Tính toán và chèn khoảng trắng đều 2 bên trái/phải để đưa chuỗi `s` vào chính giữa độ rộng `w`.
- `duongKe(const int* doRong, int soCot)`: Tạo chuỗi đường viền ngang của bảng dữ liệu (`+------+---------+...+`) khớp với mảng độ rộng các cột.
- `inTieuDeMenu(const String& tieuDe)`: Vẽ khung viền trên của menu chính/menu phụ kèm tiêu đề căn giữa.
- `inDong1Cot(const String& noiDung)`: In một dòng lựa chọn chiếm trọn chiều ngang khung menu (`RONG_KHUNG = 69`).
- `inDong2Cot(const String& cotTrai, const String& cotPhai)`: In một dòng menu chia đôi thành 2 cột trái và phải (`RONG_COT = 33`).
- `inNganCach2Cot()`: Vẽ đường kẻ ngang phân tách nội dung bên trong menu 2 cột.
- `inChanMenu()`: Vẽ đường viền kép `===` kết thúc phần chân của khung menu.

---

#### 9. Lớp `Search` (`Search.h`, `Search.cpp`) — *Là lớp bạn (`friend class`) của `BaiBaoKH`*
Chứa các phương thức tĩnh thực hiện chức năng tìm kiếm bài báo, lọc đa tiêu chí và tra cứu/xuất thông tin tác giả:
- `inKetQuaBaiBao(const String& key, int loai)` *(private static)*: Hàm dùng chung duyệt qua danh sách liên kết `BaiBaoKH::head`, đối sánh từ khóa `key` (bằng `containsIgnoreCase`) tùy theo mã `loai` (`1`: Tên bài báo, `2`: Tên tạp chí, `3`: Nhà xuất bản, `4`: Tên tác giả, `5`: Đơn vị công tác, `6`: Học vị tác giả, `7`: Vai trò tác giả). Tự động in bảng kết quả và trả về số bài báo tìm thấy.
- `searchID`, `searchName`, `searchAuthorID`, `searchAuthorName`, `searchAuthorUnit`, `searchAuthorDegree`, `searchAuthorRole`, `searchJournalID`, `searchJournalName`, `searchPublisher`, `searchYear`: Các hàm tìm kiếm bài báo theo 11 tiêu chí.
- `xuatTatCaTacGia()`: Tổng hợp toàn bộ các tác giả phân biệt trên danh sách bài báo và in bảng 8 cột (`STT`, `Ma TG`, `Ten tac gia`, `Hoc vi`, `Vai tro`, `Don vi cong tac`, `Email`, `So BB` - số bài báo đã góp mặt).
- `traCuuTacGia(int tieuChi, const String& tuKhoa)`: Tra cứu tác giả theo 6 tiêu chí (Mã, Tên, Đơn vị, Học vị, Vai trò, Email), xuất đầy đủ thông tin của tác giả kèm số lượng và danh sách từng bài báo mà tác giả đã góp mặt.
- `locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi, const String& tuKhoa, int tuSo, int denSo)`: Lọc danh sách bài báo theo 15 trường của Bài báo / Tạp chí / Tác giả và in bảng các bài báo hợp lệ.

---

#### 10. Lớp `Sort` (`Sort.h`, `Sort.cpp`) — *Là lớp bạn (`friend class`) của `BaiBaoKH`*
Đóng gói thuật toán sắp xếp danh sách và chèn phần tử bảo toàn thứ tự:
- `compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi)` *(private static)*: Hàm so sánh 2 bài báo `a` và `b` theo `enum TieuChi`:
  - `THEO_MA (1)`: So sánh `MaBaiBao`.
  - `THEO_TEN (2)`: So sánh `TenBaiBao`.
  - `THEO_MATACGIA (3)`: So sánh mã của tác giả đầu tiên (`dsTacGia[0].getMaTacGia()`).
  - `THEO_MATAPCHI (4)`: So sánh `tapChi.getMaTapChi()`.
  - `THEO_TENTAPCHI (5)`: So sánh `tapChi.getTenTapChi()`.
  - `THEO_NXB (6)`: So sánh `tapChi.getNXB()`.
  - `THEO_NAM (7)`: Hiệu số `a.namxuatban - b.namxuatban`.
- `swapData(BaiBaoKH* a, BaiBaoKH* b)` *(private static)*: Hoán đổi toàn bộ dữ liệu nội dung giữa 2 node `a` và `b` bằng toán tử gán sao chép sâu, đồng thời giữ nguyên hai con trỏ liên kết `a->next` và `b->next`.
- `sort(int tieuchi, bool tang)`: Sắp xếp danh sách liên kết bằng 2 vòng lặp lồng nhau dựa trên kết quả của `compare()` nhân với hệ số chiều `dau = (tang ? 1 : -1)`.
- `addSorted(const BaiBaoKH& bb, int tieuchi, bool tang)`: Kiểm tra tính hợp lệ của `bb`, duyệt tìm vị trí đầu tiên trong danh sách thỏa mãn thứ tự `tieuchi` (tăng hoặc giảm) và chèn `bb` vào đúng vị trí đó (dùng `addfirst`, `addlast` hoặc `chenSau`).

---

#### 11. Lớp `ThongKe` (`ThongKe.h`, `ThongKe.cpp`) — *Là lớp bạn (`friend class`) của `BaiBaoKH`*
Thực hiện phân tích thống kê số lượng và tỷ lệ phần trăm bài báo theo các tiêu chí:
- `inDongThongKe(const String& nhom, int soLuong, int tong)` *(private static)*: Tính tỷ lệ phần trăm đến 1 chữ số thập phân (`nguyen = (soLuong * 100) / tong`, `le = ((soLuong * 1000) / tong) % 10`) và in dòng báo cáo căn lề rộng 40 ký tự (`DinhDang::canTrai(nhom, 40)`).
- `ThongkeNam()`: Duyệt danh sách, gom nhóm các bài báo có cùng `namxuatban` (bỏ qua các năm đã đếm ở các node phía trước), đếm tần suất và in tỷ lệ %.
- `ThongkeLoai()`: Gom nhóm theo loại tạp chí (`tapChi.getLoaiTapChi()`), đếm số lượng bài báo thuộc từng phân hạng (`ISI-Q1`, `ISI-Q2`, `Scopus-Q1`, `Quoc gia`...) và in tỷ lệ %.
- `ThongkeNXB()`: Gom nhóm theo nhà xuất bản (`tapChi.getNXB()`), đếm số bài báo của từng NXB và in tỷ lệ %.
- `ThongkeTacGia()`: Duyệt qua từng tác giả trong từng bài báo, kiểm tra không đếm trùng mã tác giả đã xuất hiện trước đó, sau đó đếm tổng số bài báo mà tác giả đó tham gia trên toàn danh sách và in kết quả kèm học vị và tổng số tác giả phân biệt.

---

#### 12. Lớp `File` (`File.h`, `File.cpp`) — *Là lớp bạn (`friend class`) của `BaiBaoKH`*
Đảm nhiệm việc đọc/ghi dữ liệu bền vững giữa bộ nhớ RAM và tệp văn bản `.txt` trong thư mục `records/`:
- **Các cấu trúc RAII và hàm nội bộ (`anonymous namespace` trong `File.cpp`):**
  - `struct TapTin`: Quản lý con trỏ `FILE* fp` theo nguyên lý RAII — mở file bằng `fopen()` trong constructor (ném `LoiNgoaiLe` nếu không mở được) và tự động `fclose(fp)` trong destructor khi kết thúc hàm.
  - `docDongFile(FILE* fp, String& dong)`: Đọc từng ký tự bằng `fgetc(fp)` cho tới khi gặp `'\n'` hoặc `EOF`, tự động nhân đôi mảng đệm khi dòng dài.
  - `laDongBoQua(const String& dong)`: Nhận diện và bỏ qua dòng trống, dòng chú thích (`#`) hoặc dòng kẻ phân cách giữa các bài báo (`---...`, `===...`).
  - `tachTruong(const String& dong, String* ds, int maxTruong)`: Tách một dòng văn bản thành các trường con dựa vào ký tự phân cách `'|'`.
  - `chuyenSo(const String& s, const char* tenTruong)`: Chuyển chuỗi ký tự sang số nguyên `int`, kiểm tra chặt chẽ từng ký tự số và ném ngoại lệ nếu trường bị rỗng hoặc chứa ký tự lạ.
  - `luuBaiBaoTam(BaiBaoKH& bb, bool& dangDocBB, bool boQuaTrung, int& demThem)`: Hoàn tất và lưu bài báo vừa đọc vào cuối danh sách liên kết sau khi đã tự động đếm và nạp hết các dòng tác giả của bài báo đó.
  - `ghiMotBaiBao(FILE* fp, const ThucThe& doiTuong)`: Nhận tham chiếu đa hình `const ThucThe&`, gọi `doiTuong.toDong()` kèm dòng kẻ ngăn cách `----------------------------------------------------------------------` và ghi xuống tệp qua `fputs()`.
- **Nhóm hàm công khai (`public static`):**
  - `chuanHoaTenFile(const String& tenFile)`: Tự động chuẩn hóa tên tệp về thư mục `records/` nằm cùng cấp với file `.exe` và nối thêm đuôi `.txt` nếu chưa có (ví dụ `"dulieu_mau"` $\to$ `"records/dulieu_mau.txt"`).
  - `themTuFile(const String& tenFile, bool boQuaTrung)`: Đọc tệp dữ liệu từng bài báo (dòng bài báo 9 trường không cần chỉ số số tác giả, chương trình tự động đếm các dòng tác giả 6 trường theo sau), tạo đối tượng `BaiBaoKH` và thêm vào cuối danh sách.
  - `docFile(const String& tenFile)`: Chuẩn hóa tên tệp, kiểm tra tệp tồn tại, xóa trắng danh sách hiện tại (`BaiBaoKH::clear()`) và gọi `themTuFile(tenChuan, false)` để nạp mới toàn bộ dữ liệu.
  - `xuatFile(const String& tenFile)`: Chuẩn hóa tên tệp, mở tệp ở chế độ ghi đè (`"w"`), duyệt từ `head` đến cuối danh sách để ghi toàn bộ bài báo ra tệp trong thư mục `records/`.
  - `xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong)`: Xuất danh sách các bài báo đã lọc (`ds[0..soLuong-1]`) ra tệp mới trong thư mục `records/`.
  - `xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb)`: Mở tệp ở chế độ ghi nối tiếp (`"a"`) và ghi thêm một bài báo `bb` vào cuối tệp.

---

#### 13. Các hàm điều phối giao diện và luồng chương trình trong `main.cpp`
Tệp `main.cpp` đóng vai trò tầng điều khiển (Controller / UI), kết nối người dùng với các lớp nghiệp vụ:
- `hienMenu()`: Tạo tiêu đề động hiển thị số lượng bài báo hiện có (`BaiBaoKH::getSize()`), trạng thái thay đổi chưa lưu (`dbThayDoi`) và vẽ bảng menu 2 cột gồm 15 chức năng.
- `xemChiTiet(const ThucThe& doiTuong)` & `nhapBaiBaoMoi(BaiBaoKH& bb)`: Minh họa tính đa hình động qua tham chiếu lớp cơ sở `ThucThe`.
- `chucNangThem(bool dau)`, `chucNangChenViTri()`, `chucNangChenCoThuTu()`: Điều phối các chức năng thêm/chèn (2, 3, 4, 5), cập nhật `dbThayDoi = true` khi có thay đổi.
- `chucNangTimKiem()`: Điều phối chức năng 6 — tìm kiếm bài báo theo 11 tiêu chí.
- `chucNangLoc()` & `xuatKetQuaLocRaFile()`: Điều phối chức năng 7 — lọc bài báo theo 15 trường của Bài báo / Tạp chí / Tác giả, hiển thị danh sách đã lọc và cho phép xuất ra file mới trong `records/` hoặc lọc tiếp / quay lại menu chính.
- `chucNangSapXep()`: Điều phối chức năng 8 — sắp xếp danh sách bài báo và đánh dấu `dbThayDoi = true`.
- `chucNangTacGia()`: Điều phối chức năng 9 — xuất tất cả tác giả kèm đầy đủ thông tin & số bài báo góp mặt, hoặc tra cứu chi tiết tác giả theo 6 tiêu chí.
- `chucNangXoa()`, `chucNangSua()`, `chucNangThongKe()`: Điều phối chức năng 10 (Xóa), 11 (Sửa), 12 (Thống kê).
- `chucNangExport()`, `chucNangNap(bool thayThe)`: Điều phối chức năng 13, 14, 15 (tương tác file trong `records/`).
- `xuLyLuuTruocKhiThoat()`: Kiểm tra cờ `dbThayDoi` khi người dùng chọn thoát (`0`); nếu có thay đổi chưa lưu sẽ hỏi người dùng chọn **1. Ghi đè**, **2. Lưu ra file mới**, **3. Huỷ bỏ không lưu**, hoặc **0. Quay lại**.
- `main()`: Điểm khởi đầu chương trình — tự động nạp dữ liệu từ `records/dulieu_mau.txt`, chạy vòng lặp điều khiển chính và giải phóng bộ nhớ `BaiBaoKH::clear()` trước khi kết thúc.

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
g++ -Wall -Wextra -std=c++11 -o main.exe BaiBaoKH.cpp DinhDang.cpp File.cpp LoiNgoaiLe.cpp NhapLieu.cpp Search.cpp Sort.cpp String.cpp TacGia.cpp TapChi.cpp ThongKe.cpp main.cpp
```
**Kết quả:** Mã nguồn biên dịch hoàn tất **100% thành công**, sinh ra tệp thực thi `main.exe` với **0 lỗi (errors)** và **0 cảnh báo (warnings)**.

### 7.2. Bộ dữ liệu thử nghiệm đầu vào (20 bản ghi trong thư mục `records/`)
Bộ dữ liệu gồm **20 bài báo khoa học kinh điển** trong lĩnh vực Học máy, Học sâu, Thị giác máy tính và Trí tuệ nhân tạo (với 46 tác giả khác nhau), được lưu theo định dạng mới (9 trường bài báo, 6 trường tác giả gồm Mã, Tên, Đơn vị, Email, Học vị, Vai trò; chương trình tự động đếm tác giả; có dòng kẻ ngăn cách `----------------------------------------------------------------------` giữa các bài báo) tại thư mục `records/` cùng cấp với file `.exe`:
- Tệp nạp mặc định: `records/dulieu_mau.txt`
- 20 tệp bản ghi tại thư mục: `records/record_01.txt` đến `records/record_20.txt`

#### Bảng tóm tắt 20 bản ghi đầu vào:
| STT | Mã BB | Tên bài báo khoa học | Tạp chí | Phân loại | Năm | NXB | Số TG |
| :-: | :---: | :--- | :--- | :---: | :-: | :--- | :-: |
| 1 | BB001 | Deep learning | Nature | ISI-Q1 | 2015 | Nature Portfolio | 3 |
| 2 | BB002 | Mastering the game of Go with deep neural networks and tree search | Nature | ISI-Q1 | 2016 | Nature Portfolio | 3 |
| 3 | BB003 | Mastering the game of Go without human knowledge | Nature | ISI-Q1 | 2017 | Nature Portfolio | 3 |
| 4 | BB004 | Highly accurate protein structure prediction with AlphaFold | Nature | ISI-Q1 | 2021 | Nature Portfolio | 3 |
| 5 | BB005 | Faster R-CNN: Towards Real-Time Object Detection with Region Proposal Networks | IEEE TPAMI | ISI-Q1 | 2017 | IEEE | 4 |
| 6 | BB006 | Spatial Pyramid Pooling in Deep Convolutional Networks for Visual Recognition | IEEE TPAMI | ISI-Q1 | 2015 | IEEE | 4 |
| 7 | BB007 | Mask R-CNN | IEEE TPAMI | ISI-Q1 | 2020 | IEEE | 4 |
| 8 | BB008 | Fully Convolutional Networks for Semantic Segmentation | IEEE TPAMI | ISI-Q1 | 2017 | IEEE | 3 |
| 9 | BB009 | DeepLab: Semantic Image Segmentation with Deep Convolutional Nets... | IEEE TPAMI | ISI-Q1 | 2018 | IEEE | 4 |
| 10 | BB010 | SegNet: A Deep Convolutional Encoder-Decoder Architecture... | IEEE TPAMI | ISI-Q1 | 2017 | IEEE | 3 |
| 11 | BB011 | ImageNet Classification with Deep Convolutional Neural Networks | Comm. of the ACM | ISI-Q1 | 2017 | ACM | 3 |
| 12 | BB012 | Generative Adversarial Networks | Comm. of the ACM | ISI-Q1 | 2020 | ACM | 4 |
| 13 | BB013 | Dropout: A Simple Way to Prevent Neural Networks from Overfitting | JMLR | ISI-Q1 | 2014 | JMLR | 4 |
| 14 | BB014 | Latent Dirichlet Allocation | JMLR | ISI-Q1 | 2003 | JMLR | 3 |
| 15 | BB015 | Visualizing Data using t-SNE | JMLR | ISI-Q1 | 2008 | JMLR | 2 |
| 16 | BB016 | Scikit-learn: Machine Learning in Python | JMLR | ISI-Q1 | 2011 | JMLR | 3 |
| 17 | BB017 | Long Short-Term Memory | Neural Computation | ISI-Q1 | 1997 | MIT Press | 2 |
| 18 | BB018 | Support-Vector Networks | Machine Learning | ISI-Q1 | 1995 | Springer | 2 |
| 19 | BB019 | Random Forests | Machine Learning | ISI-Q1 | 2001 | Springer | 1 |
| 20 | BB020 | Gradient-Based Learning Applied to Document Recognition | Proc. of the IEEE | ISI-Q1 | 1998 | IEEE | 4 |

### 7.3. Minh chứng kết quả chạy thử các chức năng chính

#### A. Khởi động và Nạp dữ liệu tự động từ `records/` (tự động đếm tác giả)
Chương trình đọc tệp dữ liệu mẫu `records/dulieu_mau.txt`, tự động đếm số tác giả của từng bài báo và nạp thành công 20 bản ghi vào bộ nhớ RAM:
```text
Da nap 20 bai bao tu file 'records/dulieu_mau.txt'.
```

#### B. Chức năng Xuất dữ liệu ra file trong `records/` (Chức năng 13) & Lọc dữ liệu (Chức năng 7)
Người dùng chỉ cần nhập tên file `export_test` (không cần gõ `records/` hay `.txt`), chương trình tự động chuẩn hóa thành `records/export_test.txt`:
```text
Nhap ten file xuat (luu tai records/, khong can .txt, 0 de thoat): export_test
Xac nhan xuat du lieu ra file 'records/export_test.txt'? (1: Dong y, 0: Huy bo): 1
Da export 20 bai bao ra file 'records/export_test.txt'.
```
Nội dung tệp xuất ra không chứa chỉ số số lượng tác giả, mỗi dòng tác giả gồm 6 trường (có Học vị và Vai trò) và có đường kẻ ngăn cách rõ ràng giữa các bài báo:
```text
BB001|Deep learning|TC01|Nature|ISI-Q1|Nature Portfolio|7553|521|2015
TG01|Yann LeCun|New York University|yann@cs.nyu.edu|GS.TS|Tac gia chinh
TG02|Yoshua Bengio|Universite de Montreal|yoshua.bengio@umontreal.ca|GS.TS|Tac gia lien he
TG03|Geoffrey Hinton|University of Toronto|geoffrey.hinton@utoronto.ca|GS.TS|Dong tac gia
----------------------------------------------------------------------
```

---

## 8. KẾT LUẬN

Hệ thống Quản lý Bài báo Khoa học trong đề tài PBL2 là một sản phẩm phần mềm mẫu mực cho học phần Lập trình Hướng đối tượng:
- Khẳng định khả năng làm chủ các kỹ thuật cốt lõi trong C++: con trỏ, mảng động, danh sách liên kết, thao tác tệp tin.
- Vận dụng chuẩn xác và hài hòa 4 nguyên lý OOP (Đóng gói, Trừu tượng, Kế thừa, Đa hình), nạp chồng toán tử, quy tắc Rule of Three, xử lý ngoại lệ và thiết kế kiến trúc phân tầng.
- Chương trình hoạt động ổn định, chính xác, đã vượt qua toàn bộ các ca kiểm thử chức năng trên bộ dữ liệu 20 bản ghi thực tế.
