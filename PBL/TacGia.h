#ifndef TACGIA_H
#define TACGIA_H

#include "String.h"
#include "ThucThe.h"

class Search;
class Sort;
class ThongKe;
class File;

// Lop Nguoi: lop co so cho cac doi tuong la con nguoi (ke thua ThucThe).
// Ma dinh danh luu o ThucThe; Nguoi chua ho ten, don vi va thong tin lien he linh hoat
// (Email, So dien thoai, Dia chi).
class Nguoi : public ThucThe
{
    protected:
        String HoTen;
        String DonVi;
        String Email;
        String SoDienThoai;
        String DiaChi;
        Nguoi* next;

        // Nhap thong tin lien he theo menu chon kenh; moi gia tri sai bao loi ngay va cho nhap lai / thoat
        void nhapLienHe();
        // Sua mot truong chung cua Nguoi (1: Ho ten, 2: Don vi, 3: Email, 4: SDT, 5: Dia chi) co xac nhan
        void suaTruongNguoi(int loai);

    public:
        static bool laEmailHopLe(const String& s);
        static bool laSDTHopLe(const String& s);

        Nguoi();
        Nguoi(String ma, String ten, String donVi, String email, String sdt, String diaChi);
        Nguoi(const Nguoi& other);
        Nguoi& operator=(const Nguoi& other);
        virtual ~Nguoi() override {}

        String getMa() const;
        String getTen() const;
        String getDonVi() const;
        String getEmail() const;
        String getSoDienThoai() const;
        String getDiaChi() const;
        // Chuoi tom tat cac kenh lien he dang co (VD: "a@b.com | SDT: 09...")
        String getLienHe() const;
        String getThongTinLienHe() const { return getLienHe(); }
        Nguoi* getNextNguoi() const;

        bool coDonVi() const;
        bool coEmail() const;
        bool coSDT() const;
        bool coDiaChi() const;

        void setMa(String ma);
        void setTen(String ten);
        void setDonVi(String donVi);
        void setEmail(String email);
        void setSoDienThoai(String sdt);
        void setDiaChi(String diaChi);
        void setNextNguoi(Nguoi* n);

        // Kiem tra kenh lien he (cho phep de trong theo quy tac chi bat buoc MaDinhDanh)
        bool coLienHe() const;
        void kiemTraLienHe() const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

// Lop TacGia: ke thua Nguoi, bo sung hoc vi va linh vuc nghien cuu,
// dong thoi quan ly danh sach lien ket don TacGia (head, tail, size).
class TacGia : public Nguoi
{
    private:
        String HocVi;
        String LinhVuc;

        static TacGia* head;
        static TacGia* tail;
        static int size;

        static TacGia* taoNut(const TacGia& tg);
        static void kiemTra(const TacGia& tg);
        static void goBo(TacGia* target);
        static void chenSau(TacGia* cur, const TacGia& tg);

        void nhapChiTiet();

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;

    public:
        TacGia();
        TacGia(String maTacGia, String tenTacGia, String donVi, String email, String sdt,
               String diaChi, String hocVi, String linhVuc);
        TacGia(const TacGia& other);
        TacGia& operator=(const TacGia& other);
        ~TacGia() override;

        String getMaTacGia() const;
        String getHoTen() const;
        String getHocVi() const;
        String getLinhVuc() const;
        String getLienHeTomTat() const;
        TacGia* getNext() const;

        void setHocVi(String hocVi);
        void setLinhVuc(String linhVuc);

        void nhapThongTinVoiMa(const String& maTacGia);
        String danhSachTruongThieu() const;
        bool coThieuThongTin() const;
        void canhBaoThieuThongTin() const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        void xuatChiTietKemBaiBao() const;
        void xuatDong(int stt) const;
        String toDong() const override;

        static int getSize();
        static bool isEmpty();
        static TacGia* getHead();
        static TacGia* getTail();
        static TacGia* timID(const String& maTacGia);
        static void clear();

        static void addfirst(const TacGia& tg);
        static void addFirst(const TacGia& tg);
        static void addlast(const TacGia& tg);
        static void addLast(const TacGia& tg);
        static void add(int k, const TacGia& tg);
        static void ghiDeHoacThem(const TacGia& tg);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maTacGia);
        static void editID(const String& maTacGia);

        static void inTomTatMa();
        static void print();
        static void printHeader();
        static void printFooter();
};

// Lop QuanLyTacGia: quan ly danh sach va cac thao tac tim kiem, them, sua, xoa cho TacGia
class QuanLyTacGia
{
    public:
        static int soLuong();
        static bool rong();
        static TacGia* dau();
        static TacGia* cuoi();

        static TacGia* timTheoMa(const String& maTacGia);
        static void themDau(const TacGia& tg);
        static void themCuoi(const TacGia& tg);
        static void chenTaiViTri(int k, const TacGia& tg);
        static void ghiDeHoacThem(const TacGia& tg);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maTacGia);
        static void suaTheoMa(const String& maTacGia);
        static void xoaTatCa();

        static void inTomTatMa();
        static void inDanhSach();
};

#endif
