#ifndef DINHDANG_H
#define DINHDANG_H

// Lop DinhDang: ho tro can le, ke bang va ve khung menu khi in
class DinhDang
{
    public:
        static const int RONG_KHUNG = 77;
        static const int RONG_COT = 37;

        static String canTrai(const String& s, int w);
        static String canPhai(int giaTri, int w);
        static String canGiua(const String& s, int w);
        static String duongKe(const int* doRong, int soCot);

        static void inTieuDeMenu(const String& tieuDe);
        static void inDong1Cot(const String& noiDung);
        static void inDong2Cot(const String& cotTrai, const String& cotPhai);
        static void inNganCach2Cot();
        static void inChanMenu();
};

#endif
