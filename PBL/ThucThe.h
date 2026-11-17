#ifndef THUCTHE_H
#define THUCTHE_H

// Lop ThucThe: lop truu tuong (abstract) la goc chung cua cac doi tuong du lieu (TapChi, Nguoi, TacGia, BaiBaoKH).
// Cac ham ao thuan tuy (= 0) bat buoc lop con cai dat -> da hinh: thao tac qua con tro/tham chieu ThucThe.
class ThucThe
{
    public:
        virtual ~ThucThe() {}

        virtual String getID() const = 0;
        virtual void Nhapthongtin() = 0;
        virtual void Xuatthongtin() const = 0;
        virtual void Suathongtin() = 0;
        // Chuyen doi tuong thanh chuoi ban ghi (cac truong ngan cach bang '|') de ghi ra file
        virtual String toDong() const = 0;
};

#endif
