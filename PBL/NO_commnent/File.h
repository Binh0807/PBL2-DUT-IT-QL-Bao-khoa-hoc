#ifndef FILE_H
#define FILE_H

class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);

        static int docFile(const String& tenFile);

        static int themTuFile(const String& tenFile, bool boQuaTrung = true);

        static int docFileTapChi(const String& tenFile = "records/tapchi.txt", bool boQuaTrung = true);

        static int docFileTacGia(const String& tenFile = "records/tacgia.txt", bool boQuaTrung = true);

        static int xuatFile(const String& tenFile);

        static int xuatFileTapChi(const String& tenFile = "records/tapchi.txt");

        static int xuatFileTacGia(const String& tenFile = "records/tacgia.txt");

        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);

        static void xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb);
};

#endif
