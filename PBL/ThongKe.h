#ifndef THONGKE_H
#define THONGKE_H

// Lop ThongKe: nhom cac ham thong ke
class ThongKe
{
    private:
        static void inDongThongKe(const String& nhom, int soLuong, int tong);
    public:
        static void ThongkeNam();
        static void ThongkeLoai();
        static void ThongkeNXB();
        static void ThongkeTacGia();
};

#endif
