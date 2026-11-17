#ifndef THUCTHE_H
#define THUCTHE_H

class ThucThe
{
    public:
        virtual ~ThucThe() {}

        virtual String getID() const = 0;
        virtual void Nhapthongtin() = 0;
        virtual void Xuatthongtin() const = 0;
        virtual void Suathongtin() = 0;
        virtual String toDong() const = 0;
};

#endif
