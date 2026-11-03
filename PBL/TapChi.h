// Lop TapChi: thong tin tap chi (co ma tap chi). La thanh phan cua BaiBaoKH (composition).
class TapChi : public ThucThe
{
    private:
        String MaTapChi;
        String TenTapChi;
        String LoaiTapChi;
        String NXB;
    public:
        TapChi();
        TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb);

        String getMaTapChi() const;
        String getTenTapChi() const;
        String getLoaiTapChi() const;
        String getNXB() const;

        void setMaTapChi(String maTapChi);
        void setTenTapChi(String tenTapChi);
        void setLoaiTapChi(String loaiTapChi);
        void setNXB(String nxb);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String getID() const override;
        String toDong() const override;
};
