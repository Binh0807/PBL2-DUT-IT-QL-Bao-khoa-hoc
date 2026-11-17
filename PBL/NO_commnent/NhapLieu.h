#ifndef NHAPLIEU_H
#define NHAPLIEU_H

class NhapLieu
{
    public:
        static void hoiNhapLaiHayThoat(const String& thongBaoLoi);
        static int docSo(const String& loiNhac, int nhoNhat, int lonNhat);
        static String docDong(const String& loiNhac, bool choPhepRong, bool choPhep0DeThoat = false);
        static bool xacNhan(const String& cauHoi);
        static bool hoiTiepTuc(const String& cauHoi);
};

#endif
