#include "String.h"
#include "TacGia.h"

TacGia::TacGia() : TacGiaTen("") {}
TacGia::TacGia(String tacGia) : TacGiaTen(tacGia) {}

String TacGia::getTacGia() const { return TacGiaTen; }
void TacGia::setTacGia(String tacGia) { TacGiaTen = tacGia; }

void TacGia::Nhapthongtin()
{
    cout << "Nhap tac gia: ";
    String::getline(cin, TacGiaTen);
}

void TacGia::Xuatthongtin() const
{
    cout << "Tac gia     : " << TacGiaTen << "\n";
}

void TacGia::Suathongtin()
{
    cout << "Tac gia moi: ";
    String::getline(cin, TacGiaTen);
}
