#include "QuanLyBaiBao.h"

int QuanLyBaiBao::soLuong() { return BaiBaoKH::getSize(); }
bool QuanLyBaiBao::rong() { return BaiBaoKH::isEmpty(); }
BaiBaoKH* QuanLyBaiBao::dau() { return BaiBaoKH::getHead(); }
BaiBaoKH* QuanLyBaiBao::cuoi() { return BaiBaoKH::getTail(); }

BaiBaoKH* QuanLyBaiBao::timTheoMa(const String& maBaiBao) { return BaiBaoKH::timID(maBaiBao); }
void QuanLyBaiBao::themDau(const BaiBaoKH& bb) { BaiBaoKH::addfirst(bb); }
void QuanLyBaiBao::themCuoi(const BaiBaoKH& bb) { BaiBaoKH::addlast(bb); }
void QuanLyBaiBao::chenTaiViTri(int k, const BaiBaoKH& bb) { BaiBaoKH::add(k, bb); }
void QuanLyBaiBao::ghiDeHoacThem(const BaiBaoKH& bb) { BaiBaoKH::ghiDeHoacThem(bb); }

void QuanLyBaiBao::xoaDau() { BaiBaoKH::removefirst(); }
void QuanLyBaiBao::xoaCuoi() { BaiBaoKH::removelast(); }
void QuanLyBaiBao::xoaTaiViTri(int k) { BaiBaoKH::remove(k); }
void QuanLyBaiBao::xoaTheoMa(const String& maBaiBao) { BaiBaoKH::removeID(maBaiBao); }
void QuanLyBaiBao::suaTheoMa(const String& maBaiBao) { BaiBaoKH::editID(maBaiBao); }
void QuanLyBaiBao::xoaTatCa() { BaiBaoKH::clear(); }

void QuanLyBaiBao::inDanhSach() { BaiBaoKH::print(); }
