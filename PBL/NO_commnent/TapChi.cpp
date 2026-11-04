#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"

static void kiemTraKhongRong(const String& giaTri, const char* tenTruong)
{
    if (giaTri.empty()) throw LoiNgoaiLe(String(tenTruong) + " khong duoc de trong");
}

TapChi::TapChi() : MaTapChi(""), TenTapChi(""), LoaiTapChi(""), NXB("") {}

TapChi::TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb)
{
    setMaTapChi(maTapChi);
    setTenTapChi(tenTapChi);
    setLoaiTapChi(loaiTapChi);
    setNXB(nxb);
}

String TapChi::getMaTapChi() const { return MaTapChi; }
String TapChi::getTenTapChi() const { return TenTapChi; }
String TapChi::getLoaiTapChi() const { return LoaiTapChi; }
String TapChi::getNXB() const { return NXB; }

void TapChi::setMaTapChi(String maTapChi) { kiemTraKhongRong(maTapChi, "Ma tap chi"); MaTapChi = maTapChi; }
void TapChi::setTenTapChi(String tenTapChi) { kiemTraKhongRong(tenTapChi, "Ten tap chi"); TenTapChi = tenTapChi; }
void TapChi::setLoaiTapChi(String loaiTapChi) { kiemTraKhongRong(loaiTapChi, "Loai tap chi"); LoaiTapChi = loaiTapChi; }
void TapChi::setNXB(String nxb) { kiemTraKhongRong(nxb, "Nha xuat ban"); NXB = nxb; }

void TapChi::Nhapthongtin()
{
    setMaTapChi(NhapLieu::docDong("Nhap ma tap chi (nhap 0 de thoat): ", false, true));
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (nhap 0 de thoat): ", false, true));
    setLoaiTapChi(NhapLieu::docDong("Nhap loai tap chi (nhap 0 de thoat): ", false, true));
    setNXB(NhapLieu::docDong("Nhap nha xuat ban (nhap 0 de thoat): ", false, true));
}

void TapChi::Xuatthongtin() const
{
    cout << "Ma tap chi  : " << MaTapChi << "\n"
         << "Ten tap chi : " << TenTapChi << "\n"
         << "Loai tap chi: " << LoaiTapChi << "\n"
         << "Nha xuat ban: " << NXB << "\n";
}

void TapChi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu("SUA THONG TIN TAP CHI");
        DinhDang::inDong2Cot(" 1. Ten tap chi", " 3. Nha xuat ban");
        DinhDang::inDong2Cot(" 2. Loai tap chi", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..3): ", 0, 3);
        if (c == 0) break;
        try {
            if (c == 1) {
                String v = NhapLieu::docDong("Ten tap chi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
            } else if (c == 2) {
                String v = NhapLieu::docDong("Loai tap chi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi loai tap chi?")) setLoaiTapChi(v);
            } else if (c == 3) {
                String v = NhapLieu::docDong("Nha xuat ban moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TapChi::getID() const { return MaTapChi; }

String TapChi::toDong() const
{
    return MaTapChi + "|" + TenTapChi + "|" + LoaiTapChi + "|" + NXB;
}
