class BaiBaoKH;

// Lop Search: nhom cac ham tim kiem bai bao
class Search
{
    private:
        static int timKiemTheoChuoi(const String& key, int loai);
    public:
        static BaiBaoKH* searchID(const String& maBaiBao);
        static int searchName(const String& tenBaiBao);
        static int searchWriter(const String& tacGia);
        static int searchPublisher(const String& nxb);
        static int searchYear(int namXuatBan);
        static int searchJournal(const String& tenTapChi);
};
