// Lop TacGia: thong tin tac gia (ma, ten, don vi cong tac - co the khong co, email, hoc vi, vai tro).
// Tac gia khong duoc quan ly trong danh sach lien ket; moi BaiBaoKH chua mang dong cac tac gia cua minh.
class TacGia : public ThucThe
{
    private:
        String MaTacGia;
        String TenTacGia;
        String DonVi;
        String Email;
        String HocVi;
        String VaiTro;

        void nhapEmailHopLe(const char* loiNhac);
    public:
        TacGia();
        TacGia(String maTacGia, String tenTacGia, String donVi, String email,
               String hocVi = "TS", String vaiTro = "Dong tac gia");

        String getMaTacGia() const;
        String getTenTacGia() const;
        String getDonVi() const;
        String getEmail() const;
        String getHocVi() const;
        String getVaiTro() const;
        bool coDonVi() const;

        void setMaTacGia(String maTacGia);
        void setTenTacGia(String tenTacGia);
        void setDonVi(String donVi);
        void setEmail(String email);
        void setHocVi(String hocVi);
        void setVaiTro(String vaiTro);

        void nhapThongTinVoiMa(const String& maTacGia);
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String getID() const override;
        String toDong() const override;
};
