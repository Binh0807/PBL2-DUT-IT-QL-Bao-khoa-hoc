#ifndef QUANLYTACGIA_H
#define QUANLYTACGIA_H

#include "TacGia.h"

class QuanLyTacGia
{
    public:
        static int soLuong();
        static bool rong();
        static TacGia* dau();
        static TacGia* cuoi();

        static TacGia* timTheoMa(const String& maTacGia);
        static void themDau(const TacGia& tg);
        static void themCuoi(const TacGia& tg);
        static void chenTaiViTri(int k, const TacGia& tg);
        static void ghiDeHoacThem(const TacGia& tg);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maTacGia);
        static void suaTheoMa(const String& maTacGia);
        static void xoaTatCa();

        static void inTomTatMa();
        static void inDanhSach();
};

#endif
