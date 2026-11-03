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

void TapChi::setMaTapChi(String maTapChi) 
{ 
    kiemTraKhongRong(maTapChi, "Ma tap chi"); 
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaTapChi = maTapChi; 
}
void TapChi::setTenTapChi(String tenTapChi) { kiemTraKhongRong(tenTapChi, "Ten tap chi"); TenTapChi = tenTapChi; }
void TapChi::setLoaiTapChi(String loaiTapChi) { kiemTraKhongRong(loaiTapChi, "Loai tap chi"); LoaiTapChi = loaiTapChi; }
void TapChi::setNXB(String nxb) { kiemTraKhongRong(nxb, "Nha xuat ban"); NXB = nxb; }

void TapChi::Nhapthongtin()
{
    setMaTapChi(NhapLieu::docDong("Nhap ma tap chi: ", false));
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi: ", false));
    setLoaiTapChi(NhapLieu::docDong("Nhap loai tap chi: ", false));
    setNXB(NhapLieu::docDong("Nhap nha xuat ban: ", false));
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
        try {
            DinhDang::inTieuDeMenu("SUA THONG TIN TAP CHI");
            DinhDang::inDong2Cot(" 1. Ten tap chi", " 3. Nha xuat ban");
            DinhDang::inDong2Cot(" 2. Loai tap chi", " 0. Hoan tat");
            DinhDang::inChanMenu();
            c = NhapLieu::docSo("Chon: ", 0, 3);
            switch (c) {
                case 1: setTenTapChi(NhapLieu::docDong("Ten tap chi moi: ", false)); break;
                case 2: setLoaiTapChi(NhapLieu::docDong("Loai tap chi moi: ", false)); break;
                case 3: setNXB(NhapLieu::docDong("Nha xuat ban moi: ", false)); break;
                default: break;
            }
        } catch (const LoiNgoaiLe& e) {
            cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
            c = -1;
        }
    } while (c != 0);
}

String TapChi::getID() const { return MaTapChi; }

String TapChi::toDong() const
{
    return MaTapChi + "|" + TenTapChi + "|" + LoaiTapChi + "|" + NXB;
}
