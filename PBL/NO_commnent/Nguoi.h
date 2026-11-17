#ifndef NGUOI_H
#define NGUOI_H

#include "String.h"
#include "ThucThe.h"

class Nguoi : public ThucThe
{
    protected:
        String HoTen;
        String DonVi;
        String Email;
        String SoDienThoai;
        String DiaChi;
        Nguoi* next;

        void nhapLienHe();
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

        bool coLienHe() const;
        void kiemTraLienHe() const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
