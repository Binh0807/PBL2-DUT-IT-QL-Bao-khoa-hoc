#include "TienIch.h"

// ======================== LoiNgoaiLe ========================

LoiNgoaiLe::LoiNgoaiLe(const String& tb, bool laHuy) : thongBao(tb), huy(laHuy) {}

String LoiNgoaiLe::what() const { return thongBao; }

bool LoiNgoaiLe::laHuy() const { return huy; }

LoiNgoaiLe LoiNgoaiLe::taoHuy()
{
    return LoiNgoaiLe("Da thoat khoi chuc nang hien tai", true);
}

// ======================== DinhDang ========================

const char* const DinhDang::MAU_RESET      = "\033[0m";
const char* const DinhDang::MAU_DAM        = "\033[1m";
const char* const DinhDang::MAU_DO         = "\033[1;31m";
const char* const DinhDang::MAU_XANH_LA    = "\033[1;32m";
const char* const DinhDang::MAU_VANG       = "\033[1;33m";
const char* const DinhDang::MAU_XANH_DUONG = "\033[1;34m";
const char* const DinhDang::MAU_TIM        = "\033[1;35m";
const char* const DinhDang::MAU_CYAN       = "\033[1;36m";
const char* const DinhDang::MAU_XAM        = "\033[90m";

String DinhDang::canTrai(const String& s, int w)
{
    if (s.size() > w) return w > 3 ? s.substr(0, w - 3) + "..." : s.substr(0, w);
    return s + String::repeat(' ', w - s.size());
}

String DinhDang::canPhai(int giaTri, int w)
{
    return canPhai(String::fromInt(giaTri), w);
}

String DinhDang::canPhai(const String& s, int w)
{
    if (s.size() > w) return canTrai(s, w);
    return String::repeat(' ', w - s.size()) + s;
}

String DinhDang::canGiua(const String& s, int w)
{
    if (s.size() >= w) return canTrai(s, w);
    int trai = (w - s.size()) / 2;
    int phai = w - s.size() - trai;
    return String::repeat(' ', trai) + s + String::repeat(' ', phai);
}

String DinhDang::duongKe(const int* doRong, int soCot)
{
    String kq = "+";
    for (int i = 0; i < soCot; i++) kq = kq + String::repeat('-', doRong[i] + 2) + "+";
    return kq + "\n";
}

void DinhDang::inTieuDeMenu(const String& tieuDe)
{
    cout << "\n" << MAU_CYAN << "+" << String::repeat('=', RONG_KHUNG + 2) << "+\n"
         << "| " << MAU_VANG << canGiua(tieuDe, RONG_KHUNG) << MAU_CYAN << " |\n"
         << "+" << String::repeat('-', RONG_COT + 2) << "+" << String::repeat('-', RONG_COT + 2) << "+" << MAU_RESET << "\n";
}

void DinhDang::inDong1Cot(const String& noiDung)
{
    cout << MAU_CYAN << "| " << MAU_RESET << canTrai(noiDung, RONG_KHUNG) << MAU_CYAN << " |" << MAU_RESET << "\n";
}

void DinhDang::inDong2Cot(const String& cotTrai, const String& cotPhai)
{
    cout << MAU_CYAN << "| " << MAU_RESET << canTrai(cotTrai, RONG_COT)
         << MAU_CYAN << " | " << MAU_RESET << canTrai(cotPhai, RONG_COT)
         << MAU_CYAN << " |" << MAU_RESET << "\n";
}

void DinhDang::inNganCach2Cot()
{
    cout << MAU_CYAN << "+" << String::repeat('-', RONG_COT + 2) << "+" << String::repeat('-', RONG_COT + 2) << "+" << MAU_RESET << "\n";
}

void DinhDang::inChanMenu()
{
    cout << MAU_CYAN << "+" << String::repeat('=', RONG_KHUNG + 2) << "+" << MAU_RESET << "\n";
}

void DinhDang::inLoi(const String& msg)
{
    cout << MAU_DO << "[LOI] " << msg << MAU_RESET << "\n";
}

void DinhDang::inCanhBao(const String& msg)
{
    cout << MAU_VANG << "[CANH BAO] " << msg << MAU_RESET << "\n";
}

void DinhDang::inThanhCong(const String& msg)
{
    cout << MAU_XANH_LA << "[OK] " << msg << MAU_RESET << "\n";
}

void DinhDang::inThongTin(const String& msg)
{
    cout << MAU_CYAN << msg << MAU_RESET << "\n";
}

String DinhDang::chuanHoaMa(const String& ma, const char* tienTo)
{
    String s = ma.trim();
    if (s.empty()) return String("");
    if (s.laToanSo() && tienTo != nullptr && tienTo[0] != '\0') {
        return String(tienTo).toUpper() + s;
    }
    return s.toUpper();
}

// ======================== NhapLieu ========================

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
