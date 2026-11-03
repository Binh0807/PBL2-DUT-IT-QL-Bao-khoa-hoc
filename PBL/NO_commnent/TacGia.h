#pragma once
#include "String.h"
#include "ThucThe.h"
class TacGia : public ThucThe
{
    private:
        String MaTacGia;
        String TenTacGia;
        String DonVi;
        String Email;
    public:
        TacGia();
        TacGia(String maTacGia, String tenTacGia, String donVi, String email);

        String getMaTacGia() const;
        String getTenTacGia() const;
        String getDonVi() const;
        String getEmail() const;
        bool coDonVi() const;

        void setMaTacGia(String maTacGia);
        void setTenTacGia(String tenTacGia);
        void setDonVi(String donVi);
        void setEmail(String email);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String getID() const override;
        String toDong() const override;
};
