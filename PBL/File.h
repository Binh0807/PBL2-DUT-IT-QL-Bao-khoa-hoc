#ifndef FILE_H
#define FILE_H

#include "String.h"
#include "BaiBaoKH.h"

// Lop File: quan ly da file nhap/xuat (tacgia.txt, tapchi.txt, baibao.txt) va bao cao thong ke trong records/
class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);

        // Nap / xuat dong bo bo 3 file he thong trong records/
        static int docTacGiaTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false);
        static int docTapChiTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false);
        static int docBaiBaoTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false);
        static int docFileTacGia(const String& tenFile, bool thayThe = true, bool boQuaTrung = false)
        {
            return docTacGiaTuFile(tenFile, thayThe, boQuaTrung);
        }
        static int docFileTapChi(const String& tenFile, bool thayThe = true, bool boQuaTrung = false)
        {
            return docTapChiTuFile(tenFile, thayThe, boQuaTrung);
        }
        static int docFileBaiBao(const String& tenFile, bool thayThe = true, bool boQuaTrung = false)
        {
            return docBaiBaoTuFile(tenFile, thayThe, boQuaTrung);
        }
        static int docHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        static int xuatTacGia(const String& tenFile);
        static int xuatTapChi(const String& tenFile);
        static int xuatBaiBao(const String& tenFile);
        static int xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        // Nap / xuat 1 file kich ban tong hop (ho tro ca dinh dang Key: Value moi lan dinh dang '|' cu)
        static int docFile(const String& tenFile);
        static int themTuFile(const String& tenFile, bool boQuaTrung = true);
        static int xuatFile(const String& tenFile);
        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);

        // Xuat cac file bao cao thong ke (*_statistics.txt) vao records/
        static void xuatBaoCaoTacGia(const String& tenFile = "records/tacgia_statistics.txt");
        static void xuatBaoCaoTapChi(const String& tenFile = "records/tapchi_statistics.txt");
        static void xuatBaoCaoBaiBao(const String& tenFile = "records/baibao_statistics.txt");
        static void xuatTatCaBaoCao();
};

#endif
