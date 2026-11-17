#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"

static bool phanTichSoNguyen(const String& raw, int& kq)
{
    String s = raw.trim();
    if (s.empty()) return false;
    int i = 0;
    bool am = false;
    if (s[0] == '-') {
        am = true;
        i = 1;
    } else if (s[0] == '+') {
        i = 1;
    }
    if (i >= s.size()) return false;
    long long acc = 0;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        acc = acc * 10 + (s[i] - '0');
        if (!am && acc > 2147483647LL) return false;
        if (am && acc > 2147483648LL) return false;
    }
    kq = am ? static_cast<int>(-acc) : static_cast<int>(acc);
    return true;
}

void NhapLieu::hoiNhapLaiHayThoat(const String& thongBaoLoi)
{
    cout << "Loi: " << thongBaoLoi << "\n";
    while (true) {
        cout << "-> Ban muon: 1. Nhap lai   0. Thoat chuc nang hien tai\n"
             << "   Chon (1/0): ";
        String dong;
        if (!String::getline(cin, dong)) throw LoiNgoaiLe::taoHuy();
        int chon = 0;
        if (!phanTichSoNguyen(dong, chon) || (chon != 0 && chon != 1)) {
            cout << "Loi: Vui long nhap 1 (Nhap lai) hoac 0 (Thoat).\n";
            continue;
        }
        if (chon == 1) return;
        throw LoiNgoaiLe::taoHuy();
    }
}

int NhapLieu::docSo(const String& loiNhac, int nhoNhat, int lonNhat)
{
    while (true) {
        cout << loiNhac;
        String dong;
        if (!String::getline(cin, dong)) throw LoiNgoaiLe::taoHuy();
        int v = 0;
        if (!phanTichSoNguyen(dong, v)) {
            hoiNhapLaiHayThoat("Gia tri nhap khong phai la so nguyen hop le");
            continue;
        }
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
        s = s.trim();
        if (choPhep0DeThoat && s == "0") throw LoiNgoaiLe::taoHuy();
        if (!choPhepRong && s.empty()) {
            hoiNhapLaiHayThoat("Thong tin nay khong duoc de trong");
            continue;
        }
        if (s.hasChar('|')) {
            hoiNhapLaiHayThoat("Du lieu khong duoc chua ky tu '|'");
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
