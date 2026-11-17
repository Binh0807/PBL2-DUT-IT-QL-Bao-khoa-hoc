#ifndef TAPCHIQUOCTE_H
#define TAPCHIQUOCTE_H

#include "TapChi.h"

// Lop TapChiQuocTe: ke thua TapChi, bo sung Chi muc (ISI/Scopus), Quartile (Q1..Q4), Impact Factor
class TapChiQuocTe : public TapChi
{
    private:
        String ChiMuc;
        String Quartile;
        String ImpactFactor;

    public:
        TapChiQuocTe();
        TapChiQuocTe(String maTapChi, String tenTapChi, String nxb,
                     String chiMuc, String quartile, String impactFactor);
        TapChiQuocTe(const TapChiQuocTe& other);
        TapChiQuocTe& operator=(const TapChiQuocTe& other);
        ~TapChiQuocTe() override {}

        String getChiMuc() const;
        String getQuartile() const;
        String getImpactFactor() const;

        void setChiMuc(String chiMuc);
        void setQuartile(String quartile);
        void setImpactFactor(String impactFactor);

        String getPhanLoai() const override;
        String getLoaiTapChi() const override;
        String getThongTinXepHang() const override;
        String danhSachTruongThieu() const override;
        TapChi* clone() const override;

        void nhapDacThu();
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
