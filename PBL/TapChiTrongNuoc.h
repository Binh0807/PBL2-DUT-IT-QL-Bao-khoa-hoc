#ifndef TAPCHITRONGNUOC_H
#define TAPCHITRONGNUOC_H

#include "TapChi.h"

// Lop TapChiTrongNuoc: ke thua TapChi, bo sung ISSN, Diem HDGSNN, Nganh xet duyet
class TapChiTrongNuoc : public TapChi
{
    private:
        String ISSN;
        String DiemHDGS;
        String Nganh;

    public:
        TapChiTrongNuoc();
        TapChiTrongNuoc(String maTapChi, String tenTapChi, String nxb,
                        String issn, String diemHDGS, String nganh);
        TapChiTrongNuoc(const TapChiTrongNuoc& other);
        TapChiTrongNuoc& operator=(const TapChiTrongNuoc& other);
        ~TapChiTrongNuoc() override {}

        String getISSN() const;
        String getDiemHDGS() const;
        String getNganh() const;

        void setISSN(String issn);
        void setDiemHDGS(String diemHDGS);
        void setNganh(String nganh);

        String getPhanLoai() const override;
        String getLoaiTapChi() const override;
        String getThongTinXepHang() const override;
        TapChi* clone() const override;

        void nhapDacThu();
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
