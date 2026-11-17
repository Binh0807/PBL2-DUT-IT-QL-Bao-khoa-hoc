#ifndef BAIBAOKH_H
#define BAIBAOKH_H

class Search;
class Sort;
class ThongKe;
class File;

// Tieu chi sap xep / chen co thu tu bai bao
enum TieuChi { THEO_MA = 1, THEO_TEN, THEO_MATACGIA, THEO_MATAPCHI, THEO_TENTAPCHI, THEO_NXB, THEO_NAM };

// Lop BaiBaoKH: mot bai bao khoa hoc, dong thoi la nut cua danh sach lien ket don (head, tail, size, next).
// Quan he: BaiBaoKH luu MaTapChi tham chieu TapChi va mang dong dsMaTacGia tham chieu danh sach TacGia.
class BaiBaoKH : public ThucThe
{
    private:
        String MaBaiBao;
        String TenBaiBao;
        int soxuatban;
        int tapxuatban;
        int namxuatban;
        String MaTapChi;

        String* dsMaTacGia;
        int soTacGia;

        BaiBaoKH* next;

        static BaiBaoKH* head;
        static BaiBaoKH* tail;
        static int size;

        void giaiPhong();
        void sao(const BaiBaoKH& other);
        void nhapMotTacGia(bool xacNhanTruocKhiLuu);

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
        BaiBaoKH(String maBaiBao, String tenBaiBao, const String& maTapChi,
                 int soXB, int tapXB, int namXB, const String* dsMaTG, int soLuongTacGia);
        BaiBaoKH(const BaiBaoKH& other);
        BaiBaoKH& operator=(const BaiBaoKH& other);
        ~BaiBaoKH() override;

        String getMaBaiBao() const;
        String getTenBaiBao() const;
        int getSoxuatban() const;
        int getTapxuatban() const;
        int getNamxuatban() const;
        String getMaTapChi() const;
        int getSoTacGia() const;
        const String& getMaTacGia(int i) const;
        bool coTacGia(const String& maTacGia) const;
        String getDanhSachMaTacGia() const;
        BaiBaoKH* getNext() const;

        void setMaBaiBao(String maBaiBao);
        void setTenBaiBao(String tenBaiBao);
        void setSoxuatban(int soXB);
        void setTapxuatban(int tapXB);
        void setNamxuatban(int namXB);
        void setMaTapChi(const String& maTapChi);

        void addMaTacGia(const String& maTG);
        void ghiDeMaTacGia(int i, const String& maTG);
        void removeMaTacGia(const String& maTG);
        void suaMaTacGia(const String& maTacGiaCu, const String& maTacGiaMoi);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        void xuatDong(int stt) const;

        String getID() const override;
        String toDong() const override;

        // ===== Quan ly danh sach lien ket bai bao (static) =====
        static int getSize();
        static bool isEmpty();
        static BaiBaoKH* getHead();
        static BaiBaoKH* getTail();
        static BaiBaoKH* timID(const String& maBaiBao);
        static void clear();

        static void addfirst(const BaiBaoKH& bb);
        static void addlast(const BaiBaoKH& bb);
        static void add(int k, const BaiBaoKH& bb);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maBaiBao);

        static void editID(const String& maBaiBao);

        static void print();
        static void printHeader();
        static void printFooter();
};

#endif
