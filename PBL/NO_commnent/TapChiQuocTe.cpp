#include "TapChiQuocTe.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

TapChiQuocTe::TapChiQuocTe()
    : TapChi(), ChiMuc(""), Quartile(""), ImpactFactor("") {}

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

void TapChiQuocTe::setChiMuc(String chiMuc) { ChiMuc = chiMuc; }
void TapChiQuocTe::setQuartile(String quartile) { Quartile = quartile; }
void TapChiQuocTe::setImpactFactor(String impactFactor) { ImpactFactor = impactFactor; }

String TapChiQuocTe::getPhanLoai() const { return "QUOCTE"; }

String TapChiQuocTe::getLoaiTapChi() const
{
    if (ChiMuc.empty() && Quartile.empty()) return String("QUOCTE");
    if (Quartile.empty()) return ChiMuc;
    if (ChiMuc.empty()) return Quartile;
    return ChiMuc + "-" + Quartile;
}

String TapChiQuocTe::getThongTinXepHang() const
{
    String cm = ChiMuc.empty() ? String("?") : ChiMuc;
    String q = Quartile.empty() ? String("?") : Quartile;
    String imp = ImpactFactor.empty() ? String("N/A") : ImpactFactor;
    return String("Chi muc: ") + cm + " | " + q + " | IF: " + imp;
}

String TapChiQuocTe::danhSachTruongThieu() const
{
    String thieu = "";
    if (TenTapChi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten tap chi";
    if (NXB.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nha xuat ban";
    if (ChiMuc.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Chi muc";
    if (Quartile.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Quartile";
    if (ImpactFactor.empty() || ImpactFactor == "N/A") {
        thieu = thieu + (thieu.empty() ? "" : ", ") + "Impact Factor";
    }
    return thieu;
}

TapChi* TapChiQuocTe::clone() const { return new TapChiQuocTe(*this); }

void TapChiQuocTe::nhapDacThu()
{
    setChiMuc(NhapLieu::docDong("Nhap chi muc (VD: ISI, SCIE, Scopus - Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setQuartile(NhapLieu::docDong("Nhap Quartile (Q1, Q2, Q3, Q4 - Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setImpactFactor(NhapLieu::docDong("Nhap Impact Factor (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
}

void TapChiQuocTe::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThu();
    canhBaoThieuThongTin();
}

void TapChiQuocTe::Xuatthongtin() const
{
    cout << "Ma tap chi   : " << DinhDang::MAU_CYAN << MaDinhDanh << DinhDang::MAU_RESET << "\n"
         << "Phan loai    : " << DinhDang::MAU_VANG << "QUOCTE (Tap chi Quoc te)" << DinhDang::MAU_RESET << "\n"
         << "Ten tap chi  : " << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n"
         << "Nha xuat ban : " << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n"
         << "Chi muc      : " << (ChiMuc.empty() ? String("(chua cap nhat)") : ChiMuc)
         << " (" << (Quartile.empty() ? String("?") : Quartile) << ")\n"
         << "Impact Factor: " << (ImpactFactor.empty() ? String("(chua cap nhat)") : ImpactFactor) << "\n";
}

void TapChiQuocTe::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN TAP CHI HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
        DinhDang::inTieuDeMenu(String("SUA TAP CHI QUOC TE: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten tap chi", " 4. Sua Quartile");
        DinhDang::inDong2Cot(" 2. Sua nha xuat ban", " 5. Sua Impact Factor");
        DinhDang::inDong2Cot(" 3. Sua chi muc", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..5): ", 0, 5);
        if (c == 0) break;
        try {
            if (c == 1) {
                cout << DinhDang::MAU_CYAN << "Ten tap chi hien tai: " << DinhDang::MAU_RESET
                     << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n";
                String v = NhapLieu::docDong("Ten tap chi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
            } else if (c == 2) {
                cout << DinhDang::MAU_CYAN << "Nha xuat ban hien tai: " << DinhDang::MAU_RESET
                     << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n";
                String v = NhapLieu::docDong("Nha xuat ban moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
            } else if (c == 3) {
                cout << DinhDang::MAU_CYAN << "Chi muc hien tai: " << DinhDang::MAU_RESET
                     << (ChiMuc.empty() ? String("(chua cap nhat)") : ChiMuc) << "\n";
                String v = NhapLieu::docDong("Chi muc moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi chi muc?")) setChiMuc(v);
            } else if (c == 4) {
                cout << DinhDang::MAU_CYAN << "Quartile hien tai: " << DinhDang::MAU_RESET
                     << (Quartile.empty() ? String("(chua cap nhat)") : Quartile) << "\n";
                String v = NhapLieu::docDong("Quartile moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi Quartile?")) setQuartile(v);
            } else if (c == 5) {
                cout << DinhDang::MAU_CYAN << "Impact Factor hien tai: " << DinhDang::MAU_RESET
                     << (ImpactFactor.empty() ? String("(chua cap nhat)") : ImpactFactor) << "\n";
                String v = NhapLieu::docDong("Impact Factor moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi Impact Factor?")) setImpactFactor(v);
            }
            canhBaoThieuThongTin();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TapChiQuocTe::toDong() const
{
    String kq = String("Ma tap chi: ") + MaDinhDanh + "\nPhan loai: QUOCTE";
    if (!TenTapChi.empty()) kq = kq + "\nTen tap chi: " + TenTapChi;
    if (!NXB.empty()) kq = kq + "\nNha xuat ban: " + NXB;
    if (!ChiMuc.empty()) kq = kq + "\nChi muc: " + ChiMuc;
    if (!Quartile.empty()) kq = kq + "\nQuartile: " + Quartile;
    if (!ImpactFactor.empty()) kq = kq + "\nImpact Factor: " + ImpactFactor;
    return kq;
}
