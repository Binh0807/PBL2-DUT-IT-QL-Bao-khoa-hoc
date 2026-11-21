#ifndef THUCTHE_H
#define THUCTHE_H

#include "String.h"

// Lop ThucThe: lop co so (abstract) cua moi doi tuong du lieu (Nguoi, TacGia, TapChi, BaiBaoKH).
// Chua thuoc tinh chung MaDinhDanh (khoa chinh) de cac doi tuong lien ket voi nhau qua ma.
// Cac ham ao thuan tuy (= 0) bat buoc lop con cai dat -> da hinh: thao tac qua con tro/tham chieu ThucThe.
class ThucThe
{
    protected:
        String MaDinhDanh;

    public:
        ThucThe() : MaDinhDanh("") {}
        ThucThe(const ThucThe& other) : MaDinhDanh(other.MaDinhDanh) {}
        ThucThe& operator=(const ThucThe& other)
        {
            if (this != &other) MaDinhDanh = other.MaDinhDanh;
            return *this;
        }
        virtual ~ThucThe() {}

        virtual String getID() const { return MaDinhDanh; }
        void setID(const String& ma) { MaDinhDanh = ma; }

        virtual void Nhapthongtin() = 0;
        virtual void Xuatthongtin() const = 0;
        virtual void Suathongtin() = 0;
        // Chuyen doi tuong thanh khoi ban ghi dang "Ten truong: Gia tri" (moi truong 1 dong) de ghi ra file
        virtual String toDong() const = 0;
};

#endif
