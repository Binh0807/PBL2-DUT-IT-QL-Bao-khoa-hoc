#include "QuanLyTacGia.h"

int QuanLyTacGia::soLuong() { return TacGia::getSize(); }
bool QuanLyTacGia::rong() { return TacGia::isEmpty(); }
TacGia* QuanLyTacGia::dau() { return TacGia::getHead(); }
TacGia* QuanLyTacGia::cuoi() { return TacGia::getTail(); }

TacGia* QuanLyTacGia::timTheoMa(const String& maTacGia) { return TacGia::timID(maTacGia); }
void QuanLyTacGia::themDau(const TacGia& tg) { TacGia::addfirst(tg); }
void QuanLyTacGia::themCuoi(const TacGia& tg) { TacGia::addlast(tg); }
void QuanLyTacGia::chenTaiViTri(int k, const TacGia& tg) { TacGia::add(k, tg); }
void QuanLyTacGia::ghiDeHoacThem(const TacGia& tg) { TacGia::ghiDeHoacThem(tg); }

void QuanLyTacGia::xoaDau() { TacGia::removefirst(); }
void QuanLyTacGia::xoaCuoi() { TacGia::removelast(); }
void QuanLyTacGia::xoaTaiViTri(int k) { TacGia::remove(k); }
void QuanLyTacGia::xoaTheoMa(const String& maTacGia) { TacGia::removeID(maTacGia); }
void QuanLyTacGia::suaTheoMa(const String& maTacGia) { TacGia::editID(maTacGia); }
void QuanLyTacGia::xoaTatCa() { TacGia::clear(); }

void QuanLyTacGia::inTomTatMa() { TacGia::inTomTatMa(); }
void QuanLyTacGia::inDanhSach() { TacGia::print(); }
