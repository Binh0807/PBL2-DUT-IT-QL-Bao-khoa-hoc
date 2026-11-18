#ifndef SEARCH_H
#define SEARCH_H

#include "String.h"
#include "BaiBaoKH.h"

// Lop Search: nhom cac ham tim kiem, truy xuat nhanh (drill-down), loc bai bao va tra cuu tac gia / tap chi
class Search
{
    private:
        static int inKetQuaBaiBao(const String& key, int loai);
        static bool khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo);

    public:
        static BaiBaoKH* searchID(const String& maBaiBao);
        static int searchName(const String& tenBaiBao);
        static int searchAuthorID(const String& maTacGia);
        static int searchAuthorName(const String& tenTacGia);
        static int searchAuthorUnit(const String& donVi);
        static int searchAuthorDegree(const String& hocVi);
        static int searchAuthorField(const String& linhVuc);
        static int searchAuthorRole(const String& vaiTro);
        static int searchJournalID(const String& maTapChi);
        static int searchJournalName(const String& tenTapChi);
        static int searchJournalType(const String& phanLoai);
        static int searchPublisher(const String& nxb);
        static int searchYear(int namXuatBan);

        // Truy xuat bat ky doi tuong nao (BaiBaoKH, TacGia, TapChi) theo ma dinh danh
        static bool truyXuatTheoMaBatKy(const String& ma);
        static bool xuLyTruyXuatNhanhTheoMa(const String& ma) { return truyXuatTheoMaBatKy(ma); }
        static void hoiTruyXuatNhanh();

        static void xuatTatCaTacGia();
        static int traCuuTacGia(int tieuChi, const String& tuKhoa);

        static void xuatTatCaTapChi();
        static int traCuuTapChi(int tieuChi, const String& tuKhoa);

        static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                             const String& tuKhoa, int tuSo = 0, int denSo = 0);
};

#endif
