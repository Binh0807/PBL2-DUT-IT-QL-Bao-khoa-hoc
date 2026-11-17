#ifndef NGUOI_H
#define NGUOI_H

#include "String.h"
#include "ThucThe.h"

class Nguoi : public ThucThe
{
    protected:
        String Ma;
        String Ten;
        String LienHe;
        Nguoi* next; 

    public:
        Nguoi();
        Nguoi(String ma, String ten, String lienHe);
        Nguoi(const Nguoi& other);
        Nguoi& operator=(const Nguoi& other);
        virtual ~Nguoi() override {}

        String getMa() const;
        String getTen() const;
        String getLienHe() const;
        Nguoi* getNextNguoi() const; 

        void setMa(String ma);
        void setTen(String ten);
        void setLienHe(String lienHe);
        void setNextNguoi(Nguoi* n);

        String getID() const override;
        void Nhapthongtin() override;
        void Xuatthongtin() const override;
        void Suathongtin() override;
        String toDong() const override;
};

#endif
