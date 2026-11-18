#ifndef BAIBAOHOINGHI_H
#define BAIBAOHOINGHI_H

#include "BaiBaoKH.h"

// Lop BaiBaoHoiNghi: ke thua BaiBaoKH, bo sung TenHoiNghi, DiaDiem, HangCore (VD: CORE A*, CORE A, IEEE...)
class BaiBaoHoiNghi : public BaiBaoKH
{
    private:
        String TenHoiNghi;
        String DiaDiem;
        String HangCore;

    public:
        BaiBaoHoiNghi();
        BaiBaoHoiNghi(String maBaiBao, String tenBaiBao, int namXB,
                      String tenHoiNghi, String diaDiem, String hangCore,
                      const String* dsMaTG, const String* dsVT, int soLuongTacGia);
        BaiBaoHoiNghi(const BaiBaoHoiNghi& other);
        BaiBaoHoiNghi& operator=(const BaiBaoHoiNghi& other);
        ~BaiBaoHoiNghi() override {}

        String getLoaiBaiBao() const override;
        String getTenHoiNghi() const override;
        String getDiaDiem() const override;
        String getHangCore() const override;
        String getNoiCongBoTomTat() const override;
        String danhSachTruongThieu() const override;
        BaiBaoKH* clone() const override;

        void setTenHoiNghi(const String& tenHN);
        void setDiaDiem(const String& diaDiem);
        void setHangCore(const String& hang);

        void nhapDacThuHoiNghi();
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
