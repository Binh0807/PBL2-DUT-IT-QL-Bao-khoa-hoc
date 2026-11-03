#include "String.h"
#include "LoiNgoaiLe.h"

LoiNgoaiLe::LoiNgoaiLe(const String& tb, bool laHuy) : thongBao(tb), huy(laHuy) {}

String LoiNgoaiLe::what() const { return thongBao; }

bool LoiNgoaiLe::laHuy() const { return huy; }

LoiNgoaiLe LoiNgoaiLe::taoHuy()
{
    return LoiNgoaiLe("Da thoat khoi chuc nang hien tai", true);
}
