class BaiBaoKH;

// Lop Sort: nhom cac ham sap xep va chen co thu tu
class Sort
{
    private:
        static int compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi);
        static void swapData(BaiBaoKH* a, BaiBaoKH* b);
    public:
        static void sort(int tieuchi, bool tang);
        static void addSorted(const BaiBaoKH& bb, int tieuchi, bool tang);
};
