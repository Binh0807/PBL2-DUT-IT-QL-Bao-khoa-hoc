#ifndef SEARCH_H
#define SEARCH_H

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
        static int searchAuthorRole(const String& vaiTro);
        static int searchJournalID(const String& maTapChi);
        static int searchJournalName(const String& tenTapChi);
        static int searchPublisher(const String& nxb);
        static int searchYear(int namXuatBan);

        static void xuatTatCaTacGia();

        static int traCuuTacGia(int tieuChi, const String& tuKhoa);

        static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                             const String& tuKhoa, int tuSo = 0, int denSo = 0);
};

#endif
