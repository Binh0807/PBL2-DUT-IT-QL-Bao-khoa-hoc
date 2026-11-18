#ifndef TACGIA_H
#define TACGIA_H

#include "String.h"
#include "Nguoi.h"

class Search;
class Sort;
class ThongKe;
class File;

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

#endif
