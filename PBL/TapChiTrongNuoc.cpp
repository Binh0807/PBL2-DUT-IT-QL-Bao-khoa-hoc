#include "TapChiTrongNuoc.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

TapChiTrongNuoc::TapChiTrongNuoc()
    : TapChi(), Nganh("") {}

TapChiTrongNuoc::TapChiTrongNuoc(String maTapChi, String tenTapChi, String nxb, String nganh)
    : TapChi(maTapChi, tenTapChi, nxb)
{
    setNganh(nganh);
}

TapChiTrongNuoc::TapChiTrongNuoc(const TapChiTrongNuoc& other)
    : TapChi(other), Nganh(other.Nganh) {}

TapChiTrongNuoc& TapChiTrongNuoc::operator=(const TapChiTrongNuoc& other)
{
    if (this == &other) return *this;
    TapChi::operator=(other);
    Nganh = other.Nganh;
    return *this;
}

String TapChiTrongNuoc::getNganh() const { return Nganh; }
void TapChiTrongNuoc::setNganh(String nganh) { Nganh = nganh; }

String TapChiTrongNuoc::getPhanLoai() const { return "TRONGNUOC"; }

String TapChiTrongNuoc::getLoaiTapChi() const
{
    return Nganh.empty() ? String("TRONGNUOC") : Nganh;
}

String TapChiTrongNuoc::getThongTinXepHang() const
{
    return Nganh.empty() ? String("(Chua ro nganh)") : (String("Nganh: ") + Nganh);
}

String TapChiTrongNuoc::danhSachTruongThieu() const
{
    String thieu = "";
    if (TenTapChi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten tap chi";
    if (NXB.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nha xuat ban";
    if (Nganh.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nganh";
    return thieu;
}

TapChi* TapChiTrongNuoc::clone() const { return new TapChiTrongNuoc(*this); }

void TapChiTrongNuoc::nhapDacThu()
{
    setNganh(NhapLieu::docDong("Nhap nganh xet duyet (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
}

void TapChiTrongNuoc::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThu();
    canhBaoThieuThongTin();
}

void TapChiTrongNuoc::Xuatthongtin() const
{
    cout << "Ma tap chi   : " << DinhDang::MAU_CYAN << MaDinhDanh << DinhDang::MAU_RESET << "\n"
         << "Phan loai    : " << DinhDang::MAU_XANH_LA << "TRONGNUOC (Tap chi Trong nuoc)" << DinhDang::MAU_RESET << "\n"
         << "Ten tap chi  : " << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n"
         << "Nha xuat ban : " << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n"
         << "Nganh        : " << (Nganh.empty() ? String("(chua cap nhat)") : Nganh) << "\n";
}

void TapChiTrongNuoc::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN TAP CHI HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
        DinhDang::inTieuDeMenu(String("SUA TAP CHI TRONG NUOC: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten tap chi", " 3. Sua nganh xet duyet");
        DinhDang::inDong2Cot(" 2. Sua nha xuat ban", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..3): ", 0, 3);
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
                cout << DinhDang::MAU_CYAN << "Nganh hien tai: " << DinhDang::MAU_RESET
                     << (Nganh.empty() ? String("(chua cap nhat)") : Nganh) << "\n";
                String v = NhapLieu::docDong("Nganh moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi nganh?")) setNganh(v);
            }
            canhBaoThieuThongTin();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TapChiTrongNuoc::toDong() const
{
    String kq = String("Ma tap chi: ") + MaDinhDanh + "\nPhan loai: TRONGNUOC";
    if (!TenTapChi.empty()) kq = kq + "\nTen tap chi: " + TenTapChi;
    if (!NXB.empty()) kq = kq + "\nNha xuat ban: " + NXB;
    if (!Nganh.empty()) kq = kq + "\nNganh: " + Nganh;
    return kq;
}
