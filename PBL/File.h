#ifndef FILE_H
#define FILE_H

// Lop File: doc/ghi danh sach BaiBaoKH tu/ra file van ban (.txt) trong thu muc records/
class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);

        static int docFile(const String& tenFile);

        static int themTuFile(const String& tenFile, bool boQuaTrung = true);

        static int xuatFile(const String& tenFile);

        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);

        static void xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb);
};

#endif
