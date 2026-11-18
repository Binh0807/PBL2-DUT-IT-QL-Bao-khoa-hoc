#ifndef QUANLYTAPCHI_H
#define QUANLYTAPCHI_H

#include "TapChi.h"

class QuanLyTapChi
{
    public:
        static int soLuong();
        static bool rong();
        static TapChi* dau();
        static TapChi* cuoi();

        static TapChi* timTheoMa(const String& maTapChi);
        static void themDau(const TapChi& tc);
        static void themCuoi(const TapChi& tc);
        static void chenTaiViTri(int k, const TapChi& tc);
        static void ghiDeHoacThem(const TapChi& tc);

        static void xoaDau();
        static void xoaCuoi();
        static void xoaTaiViTri(int k);
        static void xoaTheoMa(const String& maTapChi);
        static void suaTheoMa(const String& maTapChi);
        static void xoaTatCa();

        static void inTomTatMa();
        static void inDanhSach();
};

#endif
