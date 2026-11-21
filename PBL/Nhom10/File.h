#ifndef FILE_H
#define FILE_H

#include "String.h"
#include "BaiBaoKH.h"

class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);
        static String chuanHoaTenFileDoc(const String& tenFile);
        static String chuanHoaTenFileXuat(const String& tenFile);

        static bool kiemTraThieuThongTinTruocKhiLuu(bool checkTG, bool checkTC, bool checkBB,
                                                    BaiBaoKH* const* dsBB = nullptr, int soBB = 0);

        static int docTacGiaTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);
        static int docTapChiTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);
        static int docBaiBaoTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);

        static int docHeThong(const String& fileTG, const String& fileTC, const String& fileBB);
        static int xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);
};

#endif
