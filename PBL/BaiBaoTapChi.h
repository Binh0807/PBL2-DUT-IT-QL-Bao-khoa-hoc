#ifndef BAIBAOTAPCHI_H
#define BAIBAOTAPCHI_H

#include "BaiBaoKH.h"

// Lop BaiBaoTapChi: ke thua BaiBaoKH, bo sung MaTapChi, soxuatban, tapxuatban
class BaiBaoTapChi : public BaiBaoKH
{
    private:
        String maTapChi;
        int soxuatban;
        int tapxuatban;

    public:
        BaiBaoTapChi();
        BaiBaoTapChi(String maBaiBao, String tenBaiBao, const String& maTC,
                     int soXB, int tapXB, int namXB,
                     const String* dsMaTG, const String* dsVT, int soLuongTacGia);
        BaiBaoTapChi(const BaiBaoTapChi& other);
        BaiBaoTapChi& operator=(const BaiBaoTapChi& other);
        ~BaiBaoTapChi() override {}

        String getLoaiBaiBao() const override;
        String getMaTapChi() const override;
        int getSoxuatban() const override;
        int getTapxuatban() const override;
        const TapChi* getTapChi() const override;
        String getNoiCongBoTomTat() const override;
        String danhSachTruongThieu() const override;
        BaiBaoKH* clone() const override;

        void setMaTapChi(const String& maTC);
        void setSoxuatban(int soXB);
        void setTapxuatban(int tapXB);

        void nhapDacThuTapChi();
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
