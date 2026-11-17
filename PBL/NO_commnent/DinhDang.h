#ifndef DINHDANG_H
#define DINHDANG_H

class DinhDang
{
    public:
        static const int RONG_KHUNG = 77;
        static const int RONG_COT = 37;

        static const char* const MAU_RESET;
        static const char* const MAU_DAM;
        static const char* const MAU_DO;
        static const char* const MAU_XANH_LA;
        static const char* const MAU_VANG;
        static const char* const MAU_XANH_DUONG;
        static const char* const MAU_TIM;
        static const char* const MAU_CYAN;
        static const char* const MAU_XAM;

        static String canTrai(const String& s, int w);
        static String canPhai(int giaTri, int w);
        static String canGiua(const String& s, int w);
        static String duongKe(const int* doRong, int soCot);

        static void inTieuDeMenu(const String& tieuDe);
        static void inDong1Cot(const String& noiDung);
        static void inDong2Cot(const String& cotTrai, const String& cotPhai);
        static void inNganCach2Cot();
        static void inChanMenu();

        static void inLoi(const String& msg);
        static void inCanhBao(const String& msg);
        static void inThanhCong(const String& msg);
        static void inThongTin(const String& msg);

        static String chuanHoaMa(const String& ma, const char* tienTo);
};

#endif
