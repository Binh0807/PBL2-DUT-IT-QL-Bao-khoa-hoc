#ifndef NHAPLIEU_H
#define NHAPLIEU_H

// Lop NhapLieu: nhap du lieu an toan tu ban phim.
// Khi du lieu khong hop le, lap tuc thong bao va cho nguoi dung chon Nhap lai (1) hoac Thoat (0).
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
