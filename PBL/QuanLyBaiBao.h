#ifndef QUANLYBAIBAO_H
#define QUANLYBAIBAO_H

#include "BaiBaoKH.h"

// Lop QuanLyBaiBao: quan ly danh sach da hinh BaiBaoKH* (BaiBaoTapChi, BaiBaoHoiNghi)
class QuanLyBaiBao
{
    public:
        static int soLuong();
        static bool rong();
        static BaiBaoKH* dau();
        static BaiBaoKH* cuoi();

        static BaiBaoKH* timTheoMa(const String& maBaiBao);
        static void themDau(const BaiBaoKH& bb);
        static void themCuoi(const BaiBaoKH& bb);
        static void chenTaiViTri(int k, const BaiBaoKH& bb);
        static void ghiDeHoacThem(const BaiBaoKH& bb);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maBaiBao);
        static void suaTheoMa(const String& maBaiBao);
        static void xoaTatCa();

        static void inDanhSach();
};

#endif
