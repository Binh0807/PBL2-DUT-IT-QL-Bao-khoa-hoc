#include "TapChiTrongNuoc.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

static void kiemTraKhongRongTN(const String& giaTri, const char* tenTruong)
{
    if (giaTri.empty()) throw LoiNgoaiLe(String(tenTruong) + " khong duoc de trong");
}

TapChiTrongNuoc::TapChiTrongNuoc()
    : TapChi(), ISSN("N/A"), DiemHDGS("0.5"), Nganh("Cong nghe thong tin") {}

TapChiTrongNuoc::TapChiTrongNuoc(String maTapChi, String tenTapChi, String nxb,
                                 String issn, String diemHDGS, String nganh)
    : TapChi(maTapChi, tenTapChi, nxb)
{
    setISSN(issn);
    setDiemHDGS(diemHDGS);
    setNganh(nganh);
}

TapChiTrongNuoc::TapChiTrongNuoc(const TapChiTrongNuoc& other)
    : TapChi(other), ISSN(other.ISSN), DiemHDGS(other.DiemHDGS), Nganh(other.Nganh) {}

TapChiTrongNuoc& TapChiTrongNuoc::operator=(const TapChiTrongNuoc& other)
{
    if (this == &other) return *this;
    TapChi::operator=(other);
    ISSN = other.ISSN;
    DiemHDGS = other.DiemHDGS;
    Nganh = other.Nganh;
    return *this;
}

String TapChiTrongNuoc::getISSN() const { return ISSN; }
String TapChiTrongNuoc::getDiemHDGS() const { return DiemHDGS; }
String TapChiTrongNuoc::getNganh() const { return Nganh; }

void TapChiTrongNuoc::setISSN(String issn)
{
    kiemTraKhongRongTN(issn, "Ma ISSN");
    ISSN = issn;
}

void TapChiTrongNuoc::setDiemHDGS(String diemHDGS)
{
    kiemTraKhongRongTN(diemHDGS, "Diem HDGSNN");
    DiemHDGS = diemHDGS;
}

void TapChiTrongNuoc::setNganh(String nganh)
{
    Nganh = nganh.empty() ? String("Cong nghe thong tin") : nganh;
}

String TapChiTrongNuoc::getPhanLoai() const { return "TRONGNUOC"; }

String TapChiTrongNuoc::getLoaiTapChi() const
{
    return String("HDGS-") + DiemHDGS;
}

String TapChiTrongNuoc::getThongTinXepHang() const
{
    return String("ISSN: ") + ISSN + " | HDGS: " + DiemHDGS;
}

TapChi* TapChiTrongNuoc::clone() const { return new TapChiTrongNuoc(*this); }

void TapChiTrongNuoc::nhapDacThu()
{
    setISSN(NhapLieu::docDong("Nhap ma ISSN (VD: 1859-4794, nhap 0 de thoat): ", false, true).trim());
    setDiemHDGS(NhapLieu::docDong("Nhap diem HDGSNN (VD: 0.5, 0.75, 1.0 - nhap 0 de thoat): ", false, true).trim());
    String ng = NhapLieu::docDong("Nhap nganh xet duyet (Enter = CNTT, nhap 0 de thoat): ", true, true).trim();
    setNganh(ng);
}

void TapChiTrongNuoc::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThu();
}

void TapChiTrongNuoc::Xuatthongtin() const
{
    cout << "Ma tap chi   : " << MaDinhDanh << "\n"
         << "Phan loai    : TRONGNUOC (Tap chi Trong nuoc)\n"
         << "Ten tap chi  : " << TenTapChi << "\n"
         << "Nha xuat ban : " << NXB << "\n"
         << "ISSN         : " << ISSN << "\n"
         << "Diem HDGSNN  : " << DiemHDGS << "\n"
         << "Nganh        : " << Nganh << "\n";
}

void TapChiTrongNuoc::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA TAP CHI TRONG NUOC: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten tap chi", " 4. Sua diem HDGSNN");
        DinhDang::inDong2Cot(" 2. Sua nha xuat ban", " 5. Sua nganh xet duyet");
        DinhDang::inDong2Cot(" 3. Sua ma ISSN", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..5): ", 0, 5);
        if (c == 0) break;
        try {
            if (c == 1) {
                String v = NhapLieu::docDong("Ten tap chi moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
            } else if (c == 2) {
                String v = NhapLieu::docDong("Nha xuat ban moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
            } else if (c == 3) {
                String v = NhapLieu::docDong("ISSN moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi ISSN?")) setISSN(v);
            } else if (c == 4) {
                String v = NhapLieu::docDong("Diem HDGSNN moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi diem HDGSNN?")) setDiemHDGS(v);
            } else if (c == 5) {
                String v = NhapLieu::docDong("Nganh moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi nganh?")) setNganh(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TapChiTrongNuoc::toDong() const
{
    return String("Ma tap chi: ") + MaDinhDanh +
           "\nPhan loai: TRONGNUOC" +
           "\nTen tap chi: " + TenTapChi +
           "\nNha xuat ban: " + NXB +
           "\nISSN: " + ISSN +
           "\nDiem HDGS: " + DiemHDGS +
           "\nNganh: " + Nganh;
}
