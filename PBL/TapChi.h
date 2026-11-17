#ifndef TAPCHI_H
#define TAPCHI_H

class Search;
class Sort;
class ThongKe;
class File;

// Lop TapChi: thong tin tap chi, dong thoi quan ly danh sach lien ket don TapChi (head, tail, size)
class TapChi : public ThucThe
{
    private:
        String MaTapChi;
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

        friend class Search;
        friend class Sort;
        friend class ThongKe;
        friend class File;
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

        void setMaTapChi(String maTapChi);
        void setTenTapChi(String tenTapChi);
        void setLoaiTapChi(String loaiTapChi);
        void setNXB(String nxb);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        void xuatDong(int stt) const;
        String getID() const override;
        String toDong() const override;

        static int getSize();
        static bool isEmpty();
        static TapChi* getHead();
        static TapChi* getTail();
        static TapChi* timID(const String& maTapChi);
        static void clear();

        static void addfirst(const TapChi& tc);
        static void addlast(const TapChi& tc);
        static void add(int k, const TapChi& tc);

        static void removefirst();
        static void removelast();
        static void remove(int k);
        static void removeID(const String& maTapChi);

        static void editID(const String& maTapChi);

        static void print();
        static void printHeader();
        static void printFooter();
};

#endif
