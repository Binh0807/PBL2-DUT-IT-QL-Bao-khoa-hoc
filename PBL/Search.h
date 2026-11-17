#ifndef SEARCH_H
#define SEARCH_H

// Lop Search: nhom cac ham tim kiem, loc bai bao khoa hoc va tra cuu tac gia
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

        // Xuat bang danh sach tat ca tac gia kem tat ca thong tin va so bai bao da gop mat
        static void xuatTatCaTacGia();

        // Tra cuu chi tiet tac gia theo tieu chi (1: Ma, 2: Ten, 3: Don vi, 4: Hoc vi, 5: Vai tro, 6: Lien he)
        static int traCuuTacGia(int tieuChi, const String& tuKhoa);

        // Loc danh sach bai bao theo truong cua bai bao / tap chi / tac gia va in ket qua
        static int locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                             const String& tuKhoa, int tuSo = 0, int denSo = 0);
};

#endif
