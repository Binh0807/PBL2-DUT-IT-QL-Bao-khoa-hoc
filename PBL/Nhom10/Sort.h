#ifndef SORT_H
#define SORT_H

#include "BaiBaoKH.h"

class Sort
{
    private:
        static int compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi);
        static void swapData(BaiBaoKH* a, BaiBaoKH* b);
    public:
        static void sort(int tieuchi, bool tang);
        static void addSorted(const BaiBaoKH& bb, int tieuchi, bool tang);
};

#endif
