#ifndef SEARCH_H
#define SEARCH_H

#include "String.h"
#include "BaiBaoKH.h"

class Search
{
    private:
        static int inKetQuaBaiBao(const String& key, int loai);
        static bool khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo);

    public:
        static BaiBaoKH* searchID(const String& maBaiBao);
        static int searchAuthorID(const String& maTacGia);
        static int searchAuthorDegree(const String& hocVi);
        static int searchJournalID(const String& maTapChi);
        static int searchJournalType(const String& phanLoai);
        static int searchPublisher(const String& nxb);
        static int searchYear(int namXuatBan);

        static bool chonHocVi(String& outVal);
        static bool chonLoaiTapChi(String& outVal);
        static bool chonNXB(String& outVal);

        static bool truyXuatTheoMaBatKy(const String& ma);
        static bool xuLyTruyXuatNhanhTheoMa(const String& ma) { return truyXuatTheoMaBatKy(ma); }
        static void hoiTruyXuatNhanh();

        static void xuatTatCaTacGia();
        static int traCuuTacGia(int tieuChi, const String& giaTri);

        static void xuatTatCaTapChi();
        static int traCuuTapChi(int tieuChi, const String& giaTri);

        static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                             const String& giaTri, int tuSo = 0, int denSo = 0);
};

#endif
