#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"

void NhapLieu::hoiNhapLaiHayThoat(const String& thongBaoLoi)
{
    cout << "Loi: " << thongBaoLoi << "\n";
    while (true) {
        cout << "-> Ban muon: 1. Nhap lai   0. Thoat chuc nang hien tai\n"
             << "   Chon (1/0): ";
        int chon = 0;
        if (!(cin >> chon)) {
            bool het = cin.eof();
            cin.clear();
            if (het) throw LoiNgoaiLe::taoHuy();
            cin.ignore(10000, '\n');
            cout << "Loi: Vui long nhap 1 (Nhap lai) hoac 0 (Thoat).\n";
            continue;
        }
        cin.ignore(10000, '\n');
        if (chon == 1) return;
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        cout << "Loi: Vui long nhap 1 (Nhap lai) hoac 0 (Thoat).\n";
    }
}

int NhapLieu::docSo(const String& loiNhac, int nhoNhat, int lonNhat)
{
    while (true) {
        cout << loiNhac;
        int v = 0;
        if (!(cin >> v)) {
            bool het = cin.eof();
            cin.clear();
            if (het) throw LoiNgoaiLe::taoHuy();
            cin.ignore(10000, '\n');
            hoiNhapLaiHayThoat("Gia tri nhap khong phai la so nguyen");
            continue;
        }
        cin.ignore(10000, '\n');
        if (v < nhoNhat || v > lonNhat) {
            hoiNhapLaiHayThoat(String("Gia tri phai nam trong khoang [") + String::fromInt(nhoNhat) +
                               ", " + String::fromInt(lonNhat) + "]");
            continue;
        }
        return v;
    }
}

String NhapLieu::docDong(const String& loiNhac, bool choPhepRong, bool choPhep0DeThoat)
{
    while (true) {
        cout << loiNhac;
        String s;
        if (!String::getline(cin, s)) throw LoiNgoaiLe::taoHuy();
        if (choPhep0DeThoat && s == "0") throw LoiNgoaiLe::taoHuy();
        if (!choPhepRong && s.empty()) {
            hoiNhapLaiHayThoat("Thong tin nay khong duoc de trong");
            continue;
        }
        return s;
    }
}

bool NhapLieu::xacNhan(const String& cauHoi)
{
    int c = docSo(cauHoi + " (1: Dong y, 0: Huy bo): ", 0, 1);
    return c == 1;
}

bool NhapLieu::hoiTiepTuc(const String& cauHoi)
{
    int c = docSo(cauHoi + " (1: Tiep tuc, 0: Quay lai): ", 0, 1);
    return c == 1;
}
