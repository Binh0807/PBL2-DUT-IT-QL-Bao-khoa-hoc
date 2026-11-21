#ifndef THONGKE_H
#define THONGKE_H

#include "String.h"

// Lop ThongKe: nhom cac ham thong ke hien thi duoi dang bang co tieu de (STT, Tieu de, So luong, Phan tram)
class ThongKe
{
    private:
        static void inDauBangThongKe(const String& tieuDeBang, const String& tenCotTieuDe);
        static void inDongThongKe(int stt, const String& tieuDe, int soLuong, int tong);
        static void inChanBangThongKe(const String& nhanTong, int soLuongTong, const String& phanTramTong);
    public:
        static void ThongkeNam();
        static void ThongkeLoai();
        static void ThongkeNXB();
        static void ThongkeTacGia();
};

#endif
