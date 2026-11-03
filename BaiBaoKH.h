#include "String.h"
#include "TapChi.h"
#include "TacGia.h"

class Search;
class Sort;
class ThongKe;

// Tieu chi dung cho tim kiem / sap xep / chen co thu tu
enum TieuChi { THEO_MA = 1, THEO_TEN, THEO_TACGIA, THEO_NXB, THEO_NAM, THEO_TAPCHI };

// BaiBaoKH ke thua TapChi va TacGia.
// Moi bai bao la 1 nut cua danh sach lien ket don (head, tail, size, next).
class BaiBaoKH : public TapChi, public TacGia
{
    private:
        String MaBaiBao;
        String TenBaiBao;
        int soxuatban;
        int tapxuatban;
        int namxuatban;

        BaiBaoKH* next;

        static BaiBaoKH* head;
        static BaiBaoKH* tail;
        static int size;

        static BaiBaoKH* taoNut(const BaiBaoKH& bb);

        friend class Search;
        friend class Sort;
        friend class ThongKe;
    public:
        BaiBaoKH();
        BaiBaoKH(String maBaiBao, String tenBaiBao, String tenTapChi, String loaiTapChi,
                 int soXB, int tapXB, int namXB, String nxb, String tacGia);

        String getMaBaiBao() const;
        String getTenBaiBao() const;
        int getSoxuatban() const;
        int getTapxuatban() const;
        int getNamxuatban() const;
        BaiBaoKH* getNext() const;

        void setMaBaiBao(String maBaiBao);
        void setTenBaiBao(String tenBaiBao);
        void setSoxuatban(int soXB);
        void setTapxuatban(int tapXB);
        void setNamxuatban(int namXB);

        void Nhapthongtin();
        void Xuatthongtin() const;
        void Suathongtin();
        void xuatDong(int stt) const;

        friend istream& operator>>(istream& is, BaiBaoKH& bb);
        friend ostream& operator<<(ostream& os, const BaiBaoKH& bb);

        // ===== Quan ly danh sach (static) =====
        static int getSize();
        static bool isEmpty();
        static BaiBaoKH* getHead();
        static BaiBaoKH* getTail();
        static void clear();

        static void addfirst(const BaiBaoKH& bb);
        static void addlast(const BaiBaoKH& bb);
        static bool add(int k, const BaiBaoKH& bb);

        static bool removefirst();
        static bool removelast();
        static bool remove(int k);
        static bool removeID(const String& maBaiBao);

        static bool editID(const String& maBaiBao);

        static void print();
        static void printHeader();
        static void printFooter();
};
