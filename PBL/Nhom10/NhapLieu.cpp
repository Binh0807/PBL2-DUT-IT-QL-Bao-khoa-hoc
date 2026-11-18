#include "String.h"
#include "LoiNgoaiLe.h"
#include "DinhDang.h"
#include "NhapLieu.h"

static bool chuyenSoNguyen(const String& s, int& outVal)
{
    String t = s.trim();
    if (t.empty()) return false;
    int i = 0;
    bool am = false;
    if (t[0] == '-' || t[0] == '+') {
        am = (t[0] == '-');
        i = 1;
    }
    if (i >= t.size()) return false;
    long long v = 0;
    for (; i < t.size(); i++) {
        char c = t[i];
        if (c < '0' || c > '9') return false;
        v = v * 10 + (c - '0');
        if (v > 2147483647LL) return false;
    }
    outVal = static_cast<int>(am ? -v : v);
    return true;
}

static bool chuyenSoThuc(const String& s, double& outVal)
{
    String t = s.trim();
    if (t.empty()) return false;
    int i = 0;
    bool am = false;
    if (t[0] == '-' || t[0] == '+') {
        am = (t[0] == '-');
        i = 1;
    }
    if (i >= t.size()) return false;
    bool coSo = false;
    bool thayCham = false;
    double phanNguyen = 0.0;
    double phanThapPhan = 0.0;
    double chia = 10.0;
    for (; i < t.size(); i++) {
        char c = t[i];
        if (c >= '0' && c <= '9') {
            coSo = true;
            if (!thayCham) {
                phanNguyen = phanNguyen * 10.0 + (c - '0');
            } else {
                phanThapPhan += (c - '0') / chia;
                chia *= 10.0;
            }
        } else if (c == '.' && !thayCham) {
            thayCham = true;
        } else {
            return false;
        }
    }
    if (!coSo) return false;
    outVal = (phanNguyen + phanThapPhan) * (am ? -1.0 : 1.0);
    return true;
}

void NhapLieu::hoiNhapLaiHayThoat(const String& thongBaoLoi)
{
    DinhDang::inLoi(thongBaoLoi);
    while (true) {
        cout << DinhDang::MAU_VANG
             << "-> Ban muon: 1. Nhap lai   0. Thoat chuc nang hien tai\n"
             << "   Chon (1/0): " << DinhDang::MAU_RESET;
        int chon = 0;
        if (!(cin >> chon)) {
            if (cin.eof()) throw LoiNgoaiLe::taoHuy();
            cin.clear();
            cin.ignore(10000, '\n');
            DinhDang::inLoi("Vui long nhap 1 (Nhap lai) hoac 0 (Thoat).");
            continue;
        }
        cin.ignore(10000, '\n');
        if (chon == 1) return;
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        DinhDang::inLoi("Vui long nhap 1 (Nhap lai) hoac 0 (Thoat).");
    }
}

int NhapLieu::docSo(const String& loiNhac, int nhoNhat, int lonNhat)
{
    while (true) {
        cout << loiNhac;
        int v = 0;
        if (!(cin >> v)) {
            if (cin.eof()) throw LoiNgoaiLe::taoHuy();
            cin.clear();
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

int NhapLieu::docSoTuyChon(const String& loiNhac, int nhoNhat, int lonNhat, int giaTriMacDinh)
{
    while (true) {
        cout << loiNhac;
        String s;
        if (!String::getline(cin, s)) throw LoiNgoaiLe::taoHuy();
        s = s.trim();
        if (s.empty()) return giaTriMacDinh;
        int v = 0;
        if (!chuyenSoNguyen(s, v)) {
            hoiNhapLaiHayThoat("Gia tri nhap khong phai la so nguyen");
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

double NhapLieu::docSoThucTuyChon(const String& loiNhac, double nhoNhat, double giaTriMacDinh)
{
    while (true) {
        cout << loiNhac;
        String s;
        if (!String::getline(cin, s)) throw LoiNgoaiLe::taoHuy();
        s = s.trim();
        if (s.empty()) return giaTriMacDinh;
        double v = 0.0;
        if (!chuyenSoThuc(s, v)) {
            hoiNhapLaiHayThoat("Gia tri nhap khong phai la so thuc hop le");
            continue;
        }
        if (v < nhoNhat) {
            hoiNhapLaiHayThoat("Gia tri so thuc phai >= 0");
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
        if (choPhep0DeThoat && s.trim() == "0") throw LoiNgoaiLe::taoHuy();
        if (!choPhepRong && s.trim().empty()) {
            hoiNhapLaiHayThoat("Thong tin nay khong duoc de trong");
            continue;
        }
        return s.trim();
    }
}

String NhapLieu::docMa(const String& loiNhac, const char* tienTo, bool choPhep0DeThoat)
{
    while (true) {
        cout << DinhDang::MAU_CYAN << loiNhac << DinhDang::MAU_RESET;
        String s;
        if (!String::getline(cin, s)) throw LoiNgoaiLe::taoHuy();
        s = s.trim();
        if (choPhep0DeThoat && s == "0") throw LoiNgoaiLe::taoHuy();
        if (s.empty()) {
            hoiNhapLaiHayThoat("Ma dinh danh khong duoc de trong");
            continue;
        }
        String chuan = DinhDang::chuanHoaMa(s, tienTo);
        if (chuan != s) {
            cout << DinhDang::MAU_XAM << "   -> Da chuan hoa ma: " << chuan << DinhDang::MAU_RESET << "\n";
        }
        return chuan;
    }
}

bool NhapLieu::xacNhan(const String& cauHoi)
{
    int c = docSo(String(DinhDang::MAU_VANG) + cauHoi + " (1: Dong y, 0: Huy bo): " + DinhDang::MAU_RESET, 0, 1);
    return c == 1;
}

bool NhapLieu::hoiTiepTuc(const String& cauHoi)
{
    int c = docSo(String(DinhDang::MAU_VANG) + cauHoi + " (1: Tiep tuc, 0: Quay lai): " + DinhDang::MAU_RESET, 0, 1);
    return c == 1;
}
