#ifndef FILE_H
#define FILE_H

#include "String.h"
#include "BaiBaoKH.h"

// Lop File: quan ly nhap va xuat du lieu trong thu muc records/ (file xuat tu dong them tien to out_)
class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);
        static String chuanHoaTenFileDoc(const String& tenFile);
        static String chuanHoaTenFileXuat(const String& tenFile);

        // Kiem tra cac doi tuong bi thieu thong tin truoc khi luu file; chi in 1 canh bao tong hop
        static bool kiemTraThieuThongTinTruocKhiLuu(bool checkTG, bool checkTC, bool checkBB,
                                                    BaiBaoKH* const* dsBB = nullptr, int soBB = 0);

        // Nap / xuat tung loai file doc lap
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

        // Nap / xuat 1 file kich ban tong hop (ho tro ca dinh dang Key: Value moi lan dinh dang '|' cu)
        static int docFile(const String& tenFile);
        static int themTuFile(const String& tenFile, bool boQuaTrung = false, bool hoiTuongTac = true);
        static int xuatFile(const String& tenFile);
        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);

        // Xuat cac file bao cao thong ke (records/out_*_statistics.txt)
        static void xuatBaoCaoTacGia(const String& tenFile = "records/out_tacgia_statistics.txt");
        static void xuatBaoCaoTapChi(const String& tenFile = "records/out_tapchi_statistics.txt");
        static void xuatBaoCaoBaiBao(const String& tenFile = "records/out_baibao_statistics.txt");
        static void xuatTatCaBaoCao();
};

#endif
