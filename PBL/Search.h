// Lop Search: nhom cac ham tim kiem bai bao khoa hoc
class Search
{
    private:
        static int inKetQuaBaiBao(const String& key, int loai);
    public:
        static BaiBaoKH* searchID(const String& maBaiBao);
        static int searchName(const String& tenBaiBao);
        static int searchAuthorID(const String& maTacGia);
        static int searchAuthorName(const String& tenTacGia);
        static int searchAuthorUnit(const String& donVi);
        static int searchJournalID(const String& maTapChi);
        static int searchJournalName(const String& tenTapChi);
        static int searchPublisher(const String& nxb);
        static int searchYear(int namXuatBan);
};
