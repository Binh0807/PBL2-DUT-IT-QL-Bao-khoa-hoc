#ifndef BAIBAOKH_H
#define BAIBAOKH_H

#include "String.h"
#include "ThucThe.h"
#include "TacGia.h"
#include "TapChi.h"

class Search;
class Sort;
class ThongKe;
class File;

// Tieu chi sap xep / chen co thu tu bai bao
enum TieuChi { THEO_MA = 1, THEO_TEN, THEO_MATACGIA, THEO_MATAPCHI, THEO_TENTAPCHI, THEO_NXB, THEO_NAM };

// Lop BaiBaoKH: ke thua ThucThe, quan ly thong tin bai bao khoa hoc (TenBaiBao, maTapChi,
// soxuatban, tapxuatban, namxuatban, dsMaTacGia[], dsVaiTro[]) va DSLK don (head, tail, size).
class BaiBaoKH : public ThucThe
{
    private:
        String TenBaiBao;
        String maTapChi;
        int soxuatban;
        int tapxuatban;
        int namxuatban;
        String* dsMaTacGia;
        String* dsVaiTro;
        int soTacGia;

        BaiBaoKH* next;

        static BaiBaoKH* head;
        static BaiBaoKH* tail;
        static int size;

        void giaiPhong();
        void sao(const BaiBaoKH& other);
        void nhapMotTacGia(bool xacNhanTruocKhiLuu);
        void inDanhSachTacGiaChiTiet() const;

        static String chonHoacTaoMaTapChi(const String& loiNhac);
        static BaiBaoKH* taoNut(const BaiBaoKH& bb);
        static void kiemTra(const BaiBaoKH& bb);
        static void goBo(BaiBaoKH* target);
        static void chenSau(BaiBaoKH* cur, const BaiBaoKH& bb);

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;

    public:
        BaiBaoKH();
        BaiBaoKH(String maBaiBao, String tenBaiBao, const String& maTC,
                 int soXB, int tapXB, int namXB,
                 const String* dsMaTG, const String* dsVT, int soLuongTacGia);
        BaiBaoKH(const BaiBaoKH& other);
        BaiBaoKH& operator=(const BaiBaoKH& other);
        ~BaiBaoKH() override;

        String getMaBaiBao() const;
        String getTenBaiBao() const;
        String getMaTapChi() const;
        int getSoxuatban() const;
        int getTapxuatban() const;
        int getNamxuatban() const;
        const TapChi* getTapChi() const;
        String getTenTapChiTomTat() const;
        int getSoTacGia() const;
        const String& getMaTacGia(int i) const;
        const String& getVaiTro(int i) const;
        const TacGia* getTacGia(int i) const;
        bool coTacGia(const String& maTacGia) const;
        String getVaiTroCuaTacGia(const String& maTacGia) const;
        String getDanhSachMaTacGia() const;
        String getDanhSachTenTacGia() const;
        String getChuoiTacGiaGhiFile() const;
        BaiBaoKH* getNext() const;
        void setNext(BaiBaoKH* n) { next = n; }

        void setMaBaiBao(const String& maBaiBao);
        void setTenBaiBao(const String& tenBaiBao);
        void setMaTapChi(const String& maTC);
        void setSoxuatban(int soXB);
        void setTapxuatban(int tapXB);
        void setNamxuatban(int namXB);

        void addTacGia(const String& maTG, const String& vaiTro = "Dong tac gia");
        void themTacGia(const String& maTG, const String& vaiTro = "Dong tac gia");
        void ghiDeVaiTroTacGia(const String& maTG, const String& vaiTro);
        void removeTacGia(const String& maTacGia);
        void suaVaiTroTacGia(const String& maTacGia);

        String danhSachTruongThieu() const;
        bool coThieuThongTin() const;
        void canhBaoThieuThongTin() const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;

        void xuatDong(int stt) const;

        // Truy van lien ket nguoc cho TacGia va TapChi
        static int demBaiBaoCuaTacGia(const String& maTG);
        static String danhSachMaBaiBaoCuaTacGia(const String& maTG);
        static void inDanhSachBaiBaoCuaTacGia(const String& maTG);
        static bool coBaiBaoChiCoTacGia(const String& maTG, String& maBBLoi);
        static void goBoTacGiaKhoiTatCaBaiBao(const String& maTG);

        static int demBaiBaoCuaTapChi(const String& maTC);
        static String danhSachMaBaiBaoCuaTapChi(const String& maTC);
        static void inDanhSachBaiBaoCuaTapChi(const String& maTC);

        // Quan ly danh sach lien ket don BaiBaoKH
        static int getSize();
        static bool isEmpty();
        static BaiBaoKH* getHead();
        static BaiBaoKH* getTail();
        static BaiBaoKH* timID(const String& maBaiBao);
        static void clear();

        static void addfirst(const BaiBaoKH& bb);
        static void addlast(const BaiBaoKH& bb);
        static void add(int k, const BaiBaoKH& bb);
        static void ghiDeHoacThem(const BaiBaoKH& bb);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maBaiBao);
        static void editID(const String& maBaiBao);

        static void print();
        static void printHeader();
        static void printFooter();
};

// Lop QuanLyBaiBao: quan ly danh sach va cac thao tac tim kiem, them, sua, xoa cho BaiBaoKH
class QuanLyBaiBao
{
    public:
        static int soLuong();
        static bool rong();
        static BaiBaoKH* dau();
        static BaiBaoKH* cuoi();

        static BaiBaoKH* timTheoMa(const String& maBaiBao);
        static void themDau(const BaiBaoKH& bb);
        static void themCuoi(const BaiBaoKH& bb);
        static void chenTaiViTri(int k, const BaiBaoKH& bb);
        static void ghiDeHoacThem(const BaiBaoKH& bb);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maBaiBao);
        static void suaTheoMa(const String& maBaiBao);
        static void xoaTatCa();

        static void inDanhSach();
};

#endif
