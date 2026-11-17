#ifndef LOINGOAILE_H
#define LOINGOAILE_H

// Lop LoiNgoaiLe: ngoai le tu dinh nghia cua chuong trinh (ho tro danh dau thao tac huy/thoat)
class LoiNgoaiLe
{
    private:
        String thongBao;
        bool huy;
    public:
        LoiNgoaiLe(const String& thongBao, bool laHuy = false);
        String what() const;
        bool laHuy() const;
        static LoiNgoaiLe taoHuy();
};

#endif
