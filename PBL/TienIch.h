#ifndef TIENICH_H
#define TIENICH_H

#include "String.h"

// Lop LoiNgoaiLe: ngoai le tu dinh nghia cua chuong trinh (ho tro danh dau thao tac huy/thoat)
class LoiNgoaiLe
{
    private:
        String thongBao;
        bool huy;
    public:
        LoiNgoaiLe(const String& thongBao, bool laHuy = false);
        String what() const;
        bool laHuy() const;
        static LoiNgoaiLe taoHuy();
};

// Lop DinhDang: ho tro can le, ke bang, mau ANSI va chuan hoa ma dinh danh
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
        static String canPhai(const String& s, int w);
        static String canGiua(const String& s, int w);
        static String duongKe(const int* doRong, int soCot);

        static void inTieuDeMenu(const String& tieuDe);
        static void inDong1Cot(const String& noiDung);
        static void inDong2Cot(const String& cotTrai, const String& cotPhai);
        static void inNganCach2Cot();
        static void inChanMenu();

        // In thong bao co mau sac de de quan sat
        static void inLoi(const String& msg);
        static void inCanhBao(const String& msg);
        static void inThanhCong(const String& msg);
        static void inThongTin(const String& msg);

        // Chuan hoa ma: chi nhap so -> tu them tien to (VD: 001 -> BB001), thuong -> HOA
        static String chuanHoaMa(const String& ma, const char* tienTo);
};

// Lop NhapLieu: nhap du lieu an toan tu ban phim.
// Khi du lieu khong hop le, lap tuc thong bao va cho nguoi dung chon Nhap lai (1) hoac Thoat (0).
class NhapLieu
{
    public:
        static void hoiNhapLaiHayThoat(const String& thongBaoLoi);
        static int docSo(const String& loiNhac, int nhoNhat, int lonNhat);
        static int docSoTuyChon(const String& loiNhac, int nhoNhat, int lonNhat, int giaTriMacDinh = 0);
        static double docSoThucTuyChon(const String& loiNhac, double nhoNhat, double giaTriMacDinh = 0.0);
        static String docDong(const String& loiNhac, bool choPhepRong, bool choPhep0DeThoat = false);
        static String docMa(const String& loiNhac, const char* tienTo, bool choPhep0DeThoat = true);
        static bool xacNhan(const String& cauHoi);
        static bool hoiTiepTuc(const String& cauHoi);
};

#endif
