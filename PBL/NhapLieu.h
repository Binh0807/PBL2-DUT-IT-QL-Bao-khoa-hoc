#ifndef NHAPLIEU_H
#define NHAPLIEU_H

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
