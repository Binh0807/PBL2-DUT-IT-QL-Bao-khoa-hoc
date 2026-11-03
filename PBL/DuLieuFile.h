// Lop DuLieuFile: doc/ghi danh sach BaiBaoKH tu/ra file van ban (.txt)
class DuLieuFile
{
    public:
        static int docFile(const String& tenFile);

        static int themTuFile(const String& tenFile, bool boQuaTrung = true);

        static int xuatFile(const String& tenFile);

        static void xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb);
};
