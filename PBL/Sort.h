#ifndef SORT_H
#define SORT_H

#include "BaiBaoKH.h"

// Lop Sort: nhom cac ham sap xep va chen co thu tu bai bao khoa hoc
class Sort
{
    private:
        static int compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi);
        static void swapData(BaiBaoKH* a, BaiBaoKH* b);
    public:
        // tang = true: tang dan, false: giam dan
        static void sort(int tieuchi, bool tang);
        static void addSorted(const BaiBaoKH& bb, int tieuchi, bool tang);
};

#endif
