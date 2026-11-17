#ifndef TACGIA_H
#define TACGIA_H

#include "String.h"
#include "Nguoi.h"

class Search;
class Sort;
class ThongKe;
class File;

// Lop TacGia: ke thua Nguoi, bo sung don vi, hoc vi, vai tro va quan ly danh sach lien ket don TacGia
class TacGia : public Nguoi
{
    private:
        String DonVi;
        String HocVi;
        String VaiTro;

        static TacGia* head;
        static TacGia* tail;
        static int size;

        static TacGia* taoNut(const TacGia& tg);
        static void kiemTra(const TacGia& tg);
        static void goBo(TacGia* target);
        static void chenSau(TacGia* cur, const TacGia& tg);

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;

    public:
        TacGia();
        TacGia(String maTacGia, String tenTacGia, String lienHe, String donVi, String hocVi, String vaiTro);
        TacGia(const TacGia& other);
        TacGia& operator=(const TacGia& other);
        ~TacGia() override;

        String getDonVi() const;
        String getHocVi() const;
        String getVaiTro() const;
        bool coDonVi() const;

        TacGia* getNext() const;

        void setDonVi(String donVi);
        void setHocVi(String hocVi);
        void setVaiTro(String vaiTro);

        void nhapThongTinVoiMa(const String& maTacGia);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        void xuatDong(int stt) const;
        String toDong() const override;

        static int getSize();
        static bool isEmpty();
        static TacGia* getHead();
        static TacGia* getTail();
        static TacGia* timID(const String& maTacGia);
        static void clear();

        static void addfirst(const TacGia& tg);
        static void addlast(const TacGia& tg);
        static void add(int k, const TacGia& tg);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maTacGia);
        static void editID(const String& maTacGia);

        static void print();
        static void printHeader();
        static void printFooter();
};

#endif
