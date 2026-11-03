#include "String.h"
#include "TapChi.h"

TapChi::TapChi() : TenTapChi(""), LoaiTapChi(""), NXB("") {}
TapChi::TapChi(String tenTapChi, String loaiTapChi, String nxb)
    : TenTapChi(tenTapChi), LoaiTapChi(loaiTapChi), NXB(nxb) {}

String TapChi::getTenTapChi() const { return TenTapChi; }
String TapChi::getLoaiTapChi() const { return LoaiTapChi; }
String TapChi::getNXB() const { return NXB; }

void TapChi::setTenTapChi(String tenTapChi) { TenTapChi = tenTapChi; }
void TapChi::setLoaiTapChi(String loaiTapChi) { LoaiTapChi = loaiTapChi; }
void TapChi::setNXB(String nxb) { NXB = nxb; }

void TapChi::Nhapthongtin()
{
    cout << "Nhap ten tap chi: ";
    String::getline(cin, TenTapChi);
    cout << "Nhap loai tap chi: ";
    String::getline(cin, LoaiTapChi);
    cout << "Nhap nha xuat ban: ";
    String::getline(cin, NXB);
}

void TapChi::Xuatthongtin() const
{
    cout << "Ten tap chi : " << TenTapChi << "\n"
         << "Loai tap chi: " << LoaiTapChi << "\n"
         << "Nha xuat ban: " << NXB << "\n";
}

void TapChi::Suathongtin()
{
    int c = 0;
    cout << "1. Ten tap chi  2. Loai tap chi  3. Nha xuat ban  0. Thoat\nChon: ";
    cin >> c;
    switch (c) {
        case 1: cout << "Ten tap chi moi: "; String::getline(cin, TenTapChi); break;
        case 2: cout << "Loai tap chi moi: "; String::getline(cin, LoaiTapChi); break;
        case 3: cout << "Nha xuat ban moi: "; String::getline(cin, NXB); break;
        default: break;
    }
}
