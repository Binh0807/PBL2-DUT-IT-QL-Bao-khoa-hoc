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
        static int docFileTacGia(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false)
        {
            return docTacGiaTuFile(tenFile, thayThe, boQuaTrung, hoiTuongTac);
        }
        static int docFileTapChi(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false)
        {
            return docTapChiTuFile(tenFile, thayThe, boQuaTrung, hoiTuongTac);
        }
        static int docFileBaiBao(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false)
        {
            return docBaiBaoTuFile(tenFile, thayThe, boQuaTrung, hoiTuongTac);
        }
        static int docHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        static int xuatTacGia(const String& tenFile);
        static int xuatTapChi(const String& tenFile);
        static int xuatBaiBao(const String& tenFile);
        static int xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        static int docFile(const String& tenFile);
        static int themTuFile(const String& tenFile, bool boQuaTrung = false, bool hoiTuongTac = true);
        static int xuatFile(const String& tenFile);
        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);

        static void xuatBaoCaoTacGia(const String& tenFile = "records/out_tacgia_statistics.txt");
        static void xuatBaoCaoTapChi(const String& tenFile = "records/out_tapchi_statistics.txt");
        static void xuatBaoCaoBaiBao(const String& tenFile = "records/out_baibao_statistics.txt");
        static void xuatTatCaBaoCao();
};

#endif
