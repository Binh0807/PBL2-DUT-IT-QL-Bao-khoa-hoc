#include "QuanLyTapChi.h"

int QuanLyTapChi::soLuong() { return TapChi::getSize(); }
bool QuanLyTapChi::rong() { return TapChi::isEmpty(); }
TapChi* QuanLyTapChi::dau() { return TapChi::getHead(); }
TapChi* QuanLyTapChi::cuoi() { return TapChi::getTail(); }

TapChi* QuanLyTapChi::timTheoMa(const String& maTapChi) { return TapChi::timID(maTapChi); }
void QuanLyTapChi::themDau(const TapChi& tc) { TapChi::addfirst(tc); }
void QuanLyTapChi::themCuoi(const TapChi& tc) { TapChi::addlast(tc); }
void QuanLyTapChi::chenTaiViTri(int k, const TapChi& tc) { TapChi::add(k, tc); }
void QuanLyTapChi::ghiDeHoacThem(const TapChi& tc) { TapChi::ghiDeHoacThem(tc); }

void QuanLyTapChi::xoaDau() { TapChi::removefirst(); }
void QuanLyTapChi::xoaCuoi() { TapChi::removelast(); }
void QuanLyTapChi::xoaTaiViTri(int k) { TapChi::remove(k); }
void QuanLyTapChi::xoaTheoMa(const String& maTapChi) { TapChi::removeID(maTapChi); }
void QuanLyTapChi::suaTheoMa(const String& maTapChi) { TapChi::editID(maTapChi); }
void QuanLyTapChi::xoaTatCa() { TapChi::clear(); }

void QuanLyTapChi::inTomTatMa() { TapChi::inTomTatMa(); }
void QuanLyTapChi::inDanhSach() { TapChi::print(); }
