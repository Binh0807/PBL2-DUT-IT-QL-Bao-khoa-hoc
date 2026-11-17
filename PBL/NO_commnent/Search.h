#ifndef SEARCH_H
#define SEARCH_H

class Search
{
    private:
        static int inKetQuaBaiBao(int tieuChi, const String& key, int giaTriSo = 0);
        static bool khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo);
    public:
        static BaiBaoKH* searchID(const String& maBaiBao);
        static int searchByCode(const String& maBaiBao);
        static int searchName(const String& tenBaiBao);
        static int searchIssue(int soXuatBan);
        static int searchVolume(int tapXuatBan);
        static int searchYear(int namXuatBan);
        static int searchJournalID(const String& maTapChi);
        static int searchJournalName(const String& tenTapChi);
        static int searchJournalType(const String& loaiTapChi);
        static int searchPublisher(const String& nxb);
        static int searchAuthorID(const String& maTacGia);
        static int searchAuthorName(const String& tenTacGia);
        static int searchAuthorUnit(const String& donVi);
        static int searchAuthorDegree(const String& hocVi);
        static int searchAuthorRole(const String& vaiTro);
        static int searchAuthorContact(const String& lienHe);

        static void xuatTatCaTacGia();

        static int searchTacGiaByID(const String& maTacGia);
        static int searchTacGiaByName(const String& tenTacGia);
        static int searchTacGiaByUnit(const String& donVi);
        static int searchTacGiaByDegree(const String& hocVi);
        static int searchTacGiaByRole(const String& vaiTro);
        static int searchTacGiaByContact(const String& lienHe);
        static int searchTacGiaByPaper(const String& tuKhoaBaiBao);
        static int traCuuTacGia(int tieuChi, const String& tuKhoa);

        static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                             const String& tuKhoa, int tuSo = 0, int denSo = 0);
};

#endif
