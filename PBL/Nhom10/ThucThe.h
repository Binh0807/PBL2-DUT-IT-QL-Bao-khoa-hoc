#ifndef THUCTHE_H
#define THUCTHE_H

#include "String.h"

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
        virtual String toDong() const = 0;
};

#endif
