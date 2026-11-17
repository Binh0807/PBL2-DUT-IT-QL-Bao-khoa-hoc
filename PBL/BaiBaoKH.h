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

// Lop BaiBaoKH: lop co so cho cac loai bai bao khoa hoc (BaiBaoTapChi, BaiBaoHoiNghi),
// ke thua ThucThe, quan ly thong tin chung (TenBaiBao, namxuatban, dsMaTacGia[], dsVaiTro[])
// va danh sach lien ket don da hinh BaiBaoKH* (head, tail, size).
class BaiBaoKH : public ThucThe
{
    protected:
        String TenBaiBao;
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
        void nhapThongTinChung(const String& maSanCo = "");
        void inDanhSachTacGiaChiTiet() const;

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
        BaiBaoKH(String maBaiBao, String tenBaiBao, int namXB,
                 const String* dsMaTG, const String* dsVT, int soLuongTacGia);
        BaiBaoKH(const BaiBaoKH& other);
        BaiBaoKH& operator=(const BaiBaoKH& other);
        virtual ~BaiBaoKH() override;

        String getMaBaiBao() const;
        String getTenBaiBao() const;
        int getNamxuatban() const;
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

        void setMaBaiBao(const String& maBaiBao);
        void setTenBaiBao(const String& tenBaiBao);
        void setNamxuatban(int namXB);

        void addTacGia(const String& maTG, const String& vaiTro = "Dong tac gia");
        void themTacGia(const String& maTG, const String& vaiTro = "Dong tac gia");
        void ghiDeVaiTroTacGia(const String& maTG, const String& vaiTro);
        void removeTacGia(const String& maTacGia);
        void suaVaiTroTacGia(const String& maTacGia);

        // Cac phuong thuc ao da hinh cho BaiBaoTapChi va BaiBaoHoiNghi
        virtual String getLoaiBaiBao() const = 0;
        virtual String getMaTapChi() const { return ""; }
        virtual int getSoxuatban() const { return 0; }
        virtual int getTapxuatban() const { return 0; }
        virtual const TapChi* getTapChi() const { return nullptr; }
        virtual String getTenHoiNghi() const { return ""; }
        virtual String getDiaDiem() const { return ""; }
        virtual String getHangCore() const { return ""; }
        virtual String getNoiCongBoTomTat() const = 0;
        virtual String danhSachTruongThieu() const = 0;
        bool coThieuThongTin() const;
        void canhBaoThieuThongTin() const;
        virtual BaiBaoKH* clone() const = 0;

        void xuatDong(int stt) const;

        static BaiBaoKH* taoBaiBaoTuBanPhim();

        // Truy van lien ket nguoc cho TacGia va TapChi
        static int demBaiBaoCuaTacGia(const String& maTG);
        static String danhSachMaBaiBaoCuaTacGia(const String& maTG);
        static void inDanhSachBaiBaoCuaTacGia(const String& maTG);
        static bool coBaiBaoChiCoTacGia(const String& maTG, String& maBBLoi);
        static void goBoTacGiaKhoiTatCaBaiBao(const String& maTG);

        static int demBaiBaoCuaTapChi(const String& maTC);
        static String danhSachMaBaiBaoCuaTapChi(const String& maTC);
        static void inDanhSachBaiBaoCuaTapChi(const String& maTC);

        // Quan ly danh sach lien ket don da hinh BaiBaoKH*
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

#include "BaiBaoTapChi.h"
#include "BaiBaoHoiNghi.h"

#endif
