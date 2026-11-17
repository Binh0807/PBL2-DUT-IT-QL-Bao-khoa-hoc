#include "String.h"
#include "DinhDang.h"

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
    String s = String::fromInt(giaTri);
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
