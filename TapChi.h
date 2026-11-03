// Lop TapChi: thong tin ve tap chi noi bai bao duoc xuat ban
class TapChi
{
    private:
        String TenTapChi;
        String LoaiTapChi;
        String NXB;
    public:
        TapChi();
        TapChi(String tenTapChi, String loaiTapChi, String nxb);
        virtual ~TapChi() {}

        String getTenTapChi() const;
        String getLoaiTapChi() const;
        String getNXB() const;

        void setTenTapChi(String tenTapChi);
        void setLoaiTapChi(String loaiTapChi);
        void setNXB(String nxb);

        void Nhapthongtin();
        void Xuatthongtin() const;
        void Suathongtin();
};
