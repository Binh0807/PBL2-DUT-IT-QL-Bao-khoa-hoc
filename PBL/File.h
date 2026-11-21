#ifndef FILE_H
#define FILE_H

#include "String.h"
#include "BaiBaoKH.h"

// Lop File: quan ly nhap va xuat du lieu trong thu muc records/ (file xuat tu dong them tien to out_)
// Ho tro sao luu va khoi phuc du lieu trong bo nho (rollback) neu qua trinh nap file that bai.
class File
{
    public:
        static String chuanHoaTenFile(const String& tenFile);
        static String chuanHoaTenFileDoc(const String& tenFile);
        static String chuanHoaTenFileXuat(const String& tenFile);

        // Kiem tra cac doi tuong bi thieu thong tin truoc khi luu file; chi in 1 canh bao tong hop
        static bool kiemTraThieuThongTinTruocKhiLuu(bool checkTG, bool checkTC, bool checkBB,
                                                    BaiBaoKH* const* dsBB = nullptr, int soBB = 0);

        // Nap tung loai file doc lap (co bao ve rollback du lieu cu neu doc that bai)
        static int docTacGiaTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);
        static int docTapChiTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);
        static int docBaiBaoTuFile(const String& tenFile, bool thayThe = true, bool boQuaTrung = false, bool hoiTuongTac = false);

        // Nap / luu toan bo he thong theo bo 3 file doc lap (tacgia, tapchi, baibao)
        static int docHeThong(const String& fileTG, const String& fileTC, const String& fileBB);
        static int xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB);

        // Xuat danh sach bai bao da loc (kem tac gia & tap chi lien quan) ra file trong records/
        static int xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong);
};

#endif
