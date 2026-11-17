#ifndef TAPCHI_H
#define TAPCHI_H

#include "String.h"
#include "ThucThe.h"

class Search;
class Sort;
class ThongKe;
class File;
class QuanLyTapChi;

// Lop TapChi: lop co so truu tuong (ke thua ThucThe) cho TapChiQuocTe va TapChiTrongNuoc.
class TapChi : public ThucThe
{
    protected:
        String TenTapChi;
        String NXB;
        TapChi* next;

        static TapChi* head;
        static TapChi* tail;
        static int size;

        static TapChi* taoNut(const TapChi& tc);
        static void kiemTra(const TapChi& tc);
        static void goBo(TapChi* target);
        static void chenSau(TapChi* cur, const TapChi& tc);

        void nhapThongTinChung(const String& maSanCo = "");
        void suaThongTinChung();

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;
        friend class QuanLyTapChi;

    public:
        TapChi();
        TapChi(String maTapChi, String tenTapChi, String nxb);
        TapChi(const TapChi& other);
        TapChi& operator=(const TapChi& other);
        virtual ~TapChi() override;

        String getMaTapChi() const;
        String getTenTapChi() const;
        String getNXB() const;
        TapChi* getNext() const;
        void setNext(TapChi* n) { next = n; }

        void setMaTapChi(String maTapChi);
        void setTenTapChi(String tenTapChi);
        void setNXB(String nxb);

        virtual String getPhanLoai() const = 0;
        virtual String getLoaiTapChi() const = 0;
        virtual String getThongTinXepHang() const = 0;
        virtual String getThongTinDacThu() const { return getThongTinXepHang(); }
        virtual String danhSachTruongThieu() const = 0;
        bool coThieuThongTin() const;
        void canhBaoThieuThongTin() const;
        virtual TapChi* clone() const = 0;

        void xuatChiTietKemBaiBao() const;
        void xuatDong(int stt) const;

        static TapChi* taoTapChiTuBanPhim(const String& maSanCo = "");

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

#include "TapChiQuocTe.h"
#include "TapChiTrongNuoc.h"

#endif
