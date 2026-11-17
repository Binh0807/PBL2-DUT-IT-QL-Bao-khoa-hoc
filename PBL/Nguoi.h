#ifndef NGUOI_H
#define NGUOI_H

#include "String.h"
#include "ThucThe.h"

// Lop Nguoi: lop co so cho cac doi tuong la con nguoi (ke thua ThucThe).
// Ma dinh danh luu o ThucThe; Nguoi chua ho ten, don vi va thong tin lien he linh hoat
// (Email, So dien thoai, Dia chi - chi can co IT NHAT MOT kenh lien he).
class Nguoi : public ThucThe
{
    protected:
        String HoTen;
        String DonVi;
        String Email;
        String SoDienThoai;
        String DiaChi;
        Nguoi* next;

        // Nhap thong tin lien he theo menu chon kenh; moi gia tri sai bao loi ngay va cho nhap lai / thoat
        void nhapLienHe();
        // Sua mot truong chung cua Nguoi (1: Ho ten, 2: Don vi, 3: Email, 4: SDT, 5: Dia chi) co xac nhan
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
        // Chuoi tom tat cac kenh lien he dang co (VD: "a@b.com | SDT: 09...")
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

        // Kiem tra kenh lien he (cho phep de trong theo quy tac chi bat buoc MaDinhDanh)
        bool coLienHe() const;
        void kiemTraLienHe() const;

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
