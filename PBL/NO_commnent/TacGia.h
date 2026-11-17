#include "String.h"
#include "Nguoi.h"  
class TacGia : public Nguoi 
{
    private:
        String DonVi;
        String HocVi;
        String VaiTro;
    public:
        TacGia();
        TacGia(String maTacGia, String tenTacGia, String lienHe, String donVi, String hocVi, String vaiTro);

        String getDonVi() const;
        String getHocVi() const;
        String getVaiTro() const;
        bool coDonVi() const;

        void setDonVi(String donVi);
        void setHocVi(String hocVi);
        void setVaiTro(String vaiTro);

        void nhapThongTinVoiMa(const String& maTacGia);

        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};