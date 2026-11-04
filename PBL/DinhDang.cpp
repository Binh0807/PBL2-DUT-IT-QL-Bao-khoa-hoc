#include "String.h"
#include "DinhDang.h"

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
    cout << "\n+" << String::repeat('=', RONG_KHUNG + 2) << "+\n"
         << "| " << canGiua(tieuDe, RONG_KHUNG) << " |\n"
         << "+" << String::repeat('-', RONG_COT + 2) << "+" << String::repeat('-', RONG_COT + 2) << "+\n";
}

void DinhDang::inDong1Cot(const String& noiDung)
{
    cout << "| " << canTrai(noiDung, RONG_KHUNG) << " |\n";
}

void DinhDang::inDong2Cot(const String& cotTrai, const String& cotPhai)
{
    cout << "| " << canTrai(cotTrai, RONG_COT) << " | " << canTrai(cotPhai, RONG_COT) << " |\n";
}

void DinhDang::inNganCach2Cot()
{
    cout << "+" << String::repeat('-', RONG_COT + 2) << "+" << String::repeat('-', RONG_COT + 2) << "+\n";
}

void DinhDang::inChanMenu()
{
    cout << "+" << String::repeat('=', RONG_KHUNG + 2) << "+\n";
}
