#pragma once
#include "String.h"
class LoiNgoaiLe
{
    private:
        String thongBao;
    public:
        LoiNgoaiLe(const String& thongBao);
        String what() const;
};
