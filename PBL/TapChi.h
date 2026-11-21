#ifndef TAPCHI_H
#define TAPCHI_H

#include "String.h"
#include "ThucThe.h"

class Search;
class Sort;
class ThongKe;
class File;
class QuanLyTapChi;

// Lop TapChi: ke thua ThucThe, quan ly thong tin tap chi / an pham (TenTapChi, LoaiTapChi, NXB)
// va danh sach lien ket don TapChi (head, tail, size).
class TapChi : public ThucThe
{
    private:
        String TenTapChi;
        String LoaiTapChi;
        String NXB;
        TapChi* next;

        static TapChi* head;
        static TapChi* tail;
        static int size;

        static TapChi* taoNut(const TapChi& tc);
        static void kiemTra(const TapChi& tc);
        static void goBo(TapChi* target);
        static void chenSau(TapChi* cur, const TapChi& tc);

        void nhapChiTiet();

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;
        friend class QuanLyTapChi;

    public:
        TapChi();
        TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb);
        TapChi(const TapChi& other);
        TapChi& operator=(const TapChi& other);
        ~TapChi() override;

        String getMaTapChi() const;
        String getTenTapChi() const;
        String getLoaiTapChi() const;
        String getNXB() const;
        TapChi* getNext() const;
        void setNext(TapChi* n) { next = n; }

        void setMaTapChi(String maTapChi);
        void setTenTapChi(String tenTapChi);
        void setLoaiTapChi(String loaiTapChi);
        void setNXB(String nxb);

        void nhapThongTinVoiMa(const String& maTapChi);
        String danhSachTruongThieu() const;
        bool coThieuThongTin() const;
        void canhBaoThieuThongTin() const;

        void xuatChiTietKemBaiBao() const;
        void xuatDong(int stt) const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;

        static int getSize();
        static bool isEmpty();
        static TapChi* getHead();
        static TapChi* getTail();
        static TapChi* timID(const String& maTapChi);
        static void clear();

        static void addfirst(const TapChi& tc);
        static void addFirst(const TapChi& tc);
        static void addlast(const TapChi& tc);
        static void addLast(const TapChi& tc);
        static void add(int k, const TapChi& tc);
        static void ghiDeHoacThem(const TapChi& tc);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maTapChi);
        static void editID(const String& maTapChi);

        static void inTomTatMa();
        static void print();
        static void printHeader();
        static void printFooter();
};

// Lop QuanLyTapChi: quan ly danh sach va cac thao tac tim kiem, them, sua, xoa cho TapChi
class QuanLyTapChi
{
    public:
        static int soLuong();
        static bool rong();
        static TapChi* dau();
        static TapChi* cuoi();

        static TapChi* timTheoMa(const String& maTapChi);
        static void themDau(const TapChi& tc);
        static void themCuoi(const TapChi& tc);
        static void chenTaiViTri(int k, const TapChi& tc);
        static void ghiDeHoacThem(const TapChi& tc);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maTapChi);
        static void suaTheoMa(const String& maTapChi);
        static void xoaTatCa();

        static void inTomTatMa();
        static void inDanhSach();
};

#endif
