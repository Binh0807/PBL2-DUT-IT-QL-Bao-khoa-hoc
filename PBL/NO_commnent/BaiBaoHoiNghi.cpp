#include "BaiBaoHoiNghi.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

BaiBaoHoiNghi::BaiBaoHoiNghi()
    : BaiBaoKH(), TenHoiNghi(""), DiaDiem(""), HangCore("CORE A") {}

BaiBaoHoiNghi::BaiBaoHoiNghi(String maBaiBao, String tenBaiBao, int namXB,
                             String tenHoiNghi, String diaDiem, String hangCore,
                             const String* dsMaTG, const String* dsVT, int soLuongTacGia)
    : BaiBaoKH(maBaiBao, tenBaiBao, namXB, dsMaTG, dsVT, soLuongTacGia)
{
    setTenHoiNghi(tenHoiNghi);
    setDiaDiem(diaDiem);
    setHangCore(hangCore);
}

BaiBaoHoiNghi::BaiBaoHoiNghi(const BaiBaoHoiNghi& other)
    : BaiBaoKH(other), TenHoiNghi(other.TenHoiNghi), DiaDiem(other.DiaDiem), HangCore(other.HangCore) {}

BaiBaoHoiNghi& BaiBaoHoiNghi::operator=(const BaiBaoHoiNghi& other)
{
    if (this == &other) return *this;
    BaiBaoKH::operator=(other);
    TenHoiNghi = other.TenHoiNghi;
    DiaDiem = other.DiaDiem;
    HangCore = other.HangCore;
    return *this;
}

String BaiBaoHoiNghi::getLoaiBaiBao() const { return "HOINGHI"; }
String BaiBaoHoiNghi::getTenHoiNghi() const { return TenHoiNghi; }
String BaiBaoHoiNghi::getDiaDiem() const { return DiaDiem; }
String BaiBaoHoiNghi::getHangCore() const { return HangCore; }

String BaiBaoHoiNghi::getNoiCongBoTomTat() const
{
    return TenHoiNghi + " (" + HangCore + ")";
}

BaiBaoKH* BaiBaoHoiNghi::clone() const
{
    return new BaiBaoHoiNghi(*this);
}

void BaiBaoHoiNghi::setTenHoiNghi(const String& tenHN)
{
    if (tenHN.empty()) throw LoiNgoaiLe("Ten hoi nghi khong duoc de trong");
    TenHoiNghi = tenHN;
}

void BaiBaoHoiNghi::setDiaDiem(const String& diaDiem)
{
    if (diaDiem.empty()) throw LoiNgoaiLe("Dia diem to chuc khong duoc de trong");
    DiaDiem = diaDiem;
}

void BaiBaoHoiNghi::setHangCore(const String& hang)
{
    HangCore = hang.empty() ? String("CORE A") : hang;
}

void BaiBaoHoiNghi::nhapDacThuHoiNghi()
{
    setTenHoiNghi(NhapLieu::docDong("Nhap ten hoi nghi (VD: NeurIPS 2017, CVPR 2024 - nhap 0 de thoat): ", false, true).trim());
    setDiaDiem(NhapLieu::docDong("Nhap dia diem to chuc (nhap 0 de thoat): ", false, true).trim());
    String hang = NhapLieu::docDong("Nhap hang hoi nghi (VD: CORE A*, CORE A, CORE B - Enter = CORE A, 0 de thoat): ", true, true).trim();
    setHangCore(hang);
    setNamxuatban(NhapLieu::docSo("Nhap nam xuat ban (1900..2100): ", 1900, 2100));

    int n = NhapLieu::docSo("Nhap so luong tac gia (>= 1): ", 1, 10000);
    giaiPhong();
    TacGia::inTomTatMa();
    for (int i = 0; i < n; i++) {
        cout << "--- Tac gia thu " << (i + 1) << " ---\n";
        nhapMotTacGia(false);
    }
}

void BaiBaoHoiNghi::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThuHoiNghi();
}

void BaiBaoHoiNghi::Xuatthongtin() const
{
    cout << "======================================================================\n"
         << "Ma bai bao   : " << MaDinhDanh << " (Loai: HOINGHI)\n"
         << "Ten bai bao  : " << TenBaiBao << "\n"
         << "Nam xuat ban : " << namxuatban << "\n"
         << "--- THONG TIN HOI NGHI KHOA HOC ---\n"
         << "Ten hoi nghi : " << TenHoiNghi << "\n"
         << "Dia diem     : " << DiaDiem << "\n"
         << "Hang hoi nghi: " << HangCore << "\n";
    inDanhSachTacGiaChiTiet();
    cout << "======================================================================\n";
}

void BaiBaoHoiNghi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA BAI BAO HOI NGHI: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten bai bao", " 5. Sua nam xuat ban");
        DinhDang::inDong2Cot(" 2. Sua ten hoi nghi", " 6. Them tac gia vao bai bao");
        DinhDang::inDong2Cot(" 3. Sua dia diem to chuc", " 7. Go bo tac gia khoi bai bao");
        DinhDang::inDong2Cot(" 4. Sua hang hoi nghi", " 8. Sua vai tro cua tac gia");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Hoan tat chinh sua");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..8): ", 0, 8);
        if (c == 0) break;
        try {
            switch (c) {
                case 1: {
                    String v = NhapLieu::docDong("Ten bai bao moi (nhap 0 de huy): ", false, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi ten bai bao?")) setTenBaiBao(v);
                    break;
                }
                case 2: {
                    String v = NhapLieu::docDong("Ten hoi nghi moi (nhap 0 de huy): ", false, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi ten hoi nghi?")) setTenHoiNghi(v);
                    break;
                }
                case 3: {
                    String v = NhapLieu::docDong("Dia diem moi (nhap 0 de huy): ", false, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi dia diem?")) setDiaDiem(v);
                    break;
                }
                case 4: {
                    String v = NhapLieu::docDong("Hang hoi nghi moi (nhap 0 de huy): ", false, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi hang hoi nghi?")) setHangCore(v);
                    break;
                }
                case 5: {
                    int v = NhapLieu::docSo("Nam xuat ban moi (1900..2100): ", 1900, 2100);
                    if (NhapLieu::xacNhan("Xac nhan doi nam xuat ban?")) setNamxuatban(v);
                    break;
                }
                case 6:
                    TacGia::inTomTatMa();
                    nhapMotTacGia(true);
                    break;
                case 7: {
                    if (soTacGia <= 1) {
                        cout << "Loi: Bai bao phai con it nhat mot tac gia, khong the xoa them!\n";
                        break;
                    }
                    while (true) {
                        String maTG = NhapLieu::docDong("Ma tac gia can xoa khoi bai bao (nhap 0 de huy): ", false, true).trim();
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan go tac gia '") + maTG + "' khoi bai bao?")) {
                            removeTacGia(maTG);
                            cout << "Da go tac gia '" << maTG << "' khoi bai bao.\n";
                        }
                        break;
                    }
                    break;
                }
                case 8: {
                    while (true) {
                        String maTG = NhapLieu::docDong("Ma tac gia can sua vai tro (nhap 0 de huy): ", false, true).trim();
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        suaVaiTroTacGia(maTG);
                        break;
                    }
                    break;
                }
                default: break;
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String BaiBaoHoiNghi::toDong() const
{
    return String("Ma bai bao: ") + MaDinhDanh +
           "\nLoai bai bao: HOINGHI" +
           "\nTen bai bao: " + TenBaiBao +
           "\nTen hoi nghi: " + TenHoiNghi +
           "\nDia diem: " + DiaDiem +
           "\nHang hoi nghi: " + HangCore +
           "\nNam xuat ban: " + String::fromInt(namxuatban) +
           "\nTac gia: " + getChuoiTacGiaGhiFile();
}
