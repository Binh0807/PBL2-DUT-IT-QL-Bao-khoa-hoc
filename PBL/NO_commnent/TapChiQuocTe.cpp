#include "TapChiQuocTe.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

static void kiemTraKhongRongQT(const String& giaTri, const char* tenTruong)
{
    if (giaTri.empty()) throw LoiNgoaiLe(String(tenTruong) + " khong duoc de trong");
}

TapChiQuocTe::TapChiQuocTe()
    : TapChi(), ChiMuc("ISI"), Quartile("Q1"), ImpactFactor("N/A") {}

TapChiQuocTe::TapChiQuocTe(String maTapChi, String tenTapChi, String nxb,
                           String chiMuc, String quartile, String impactFactor)
    : TapChi(maTapChi, tenTapChi, nxb)
{
    setChiMuc(chiMuc);
    setQuartile(quartile);
    setImpactFactor(impactFactor);
}

TapChiQuocTe::TapChiQuocTe(const TapChiQuocTe& other)
    : TapChi(other), ChiMuc(other.ChiMuc), Quartile(other.Quartile), ImpactFactor(other.ImpactFactor) {}

TapChiQuocTe& TapChiQuocTe::operator=(const TapChiQuocTe& other)
{
    if (this == &other) return *this;
    TapChi::operator=(other);
    ChiMuc = other.ChiMuc;
    Quartile = other.Quartile;
    ImpactFactor = other.ImpactFactor;
    return *this;
}

String TapChiQuocTe::getChiMuc() const { return ChiMuc; }
String TapChiQuocTe::getQuartile() const { return Quartile; }
String TapChiQuocTe::getImpactFactor() const { return ImpactFactor; }

void TapChiQuocTe::setChiMuc(String chiMuc)
{
    kiemTraKhongRongQT(chiMuc, "Chi muc quoc te");
    ChiMuc = chiMuc;
}

void TapChiQuocTe::setQuartile(String quartile)
{
    kiemTraKhongRongQT(quartile, "Quartile");
    Quartile = quartile;
}

void TapChiQuocTe::setImpactFactor(String impactFactor)
{
    ImpactFactor = impactFactor.empty() ? String("N/A") : impactFactor;
}

String TapChiQuocTe::getPhanLoai() const { return "QUOCTE"; }

String TapChiQuocTe::getLoaiTapChi() const
{
    return ChiMuc + "-" + Quartile;
}

String TapChiQuocTe::getThongTinXepHang() const
{
    return String("Chi muc: ") + ChiMuc + " | " + Quartile + " | IF: " + ImpactFactor;
}

TapChi* TapChiQuocTe::clone() const { return new TapChiQuocTe(*this); }

void TapChiQuocTe::nhapDacThu()
{
    setChiMuc(NhapLieu::docDong("Nhap chi muc (VD: ISI, SCIE, Scopus - nhap 0 de thoat): ", false, true).trim());
    setQuartile(NhapLieu::docDong("Nhap Quartile (Q1, Q2, Q3, Q4 - nhap 0 de thoat): ", false, true).trim());
    String ifStr = NhapLieu::docDong("Nhap Impact Factor (Enter neu chua ro, nhap 0 de thoat): ", true, true).trim();
    setImpactFactor(ifStr);
}

void TapChiQuocTe::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThu();
}

void TapChiQuocTe::Xuatthongtin() const
{
    cout << "Ma tap chi   : " << MaDinhDanh << "\n"
         << "Phan loai    : QUOCTE (Tap chi Quoc te)\n"
         << "Ten tap chi  : " << TenTapChi << "\n"
         << "Nha xuat ban : " << NXB << "\n"
         << "Chi muc      : " << ChiMuc << " (" << Quartile << ")\n"
         << "Impact Factor: " << ImpactFactor << "\n";
}

void TapChiQuocTe::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA TAP CHI QUOC TE: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten tap chi", " 4. Sua Quartile");
        DinhDang::inDong2Cot(" 2. Sua nha xuat ban", " 5. Sua Impact Factor");
        DinhDang::inDong2Cot(" 3. Sua chi muc", " 0. Quay lai");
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
                String v = NhapLieu::docDong("Chi muc moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi chi muc?")) setChiMuc(v);
            } else if (c == 4) {
                String v = NhapLieu::docDong("Quartile moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi Quartile?")) setQuartile(v);
            } else if (c == 5) {
                String v = NhapLieu::docDong("Impact Factor moi (Enter = N/A, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi Impact Factor?")) setImpactFactor(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TapChiQuocTe::toDong() const
{
    return String("Ma tap chi: ") + MaDinhDanh +
           "\nPhan loai: QUOCTE" +
           "\nTen tap chi: " + TenTapChi +
           "\nNha xuat ban: " + NXB +
           "\nChi muc: " + ChiMuc +
           "\nQuartile: " + Quartile +
           "\nImpact Factor: " + ImpactFactor;
}
