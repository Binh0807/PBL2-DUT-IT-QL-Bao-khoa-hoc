#include "String.h"
#include "LoiNgoaiLe.h"

LoiNgoaiLe::LoiNgoaiLe(const String& tb) : thongBao(tb) {}

String LoiNgoaiLe::what() const { return thongBao; }
