#include "BaiBaoHoiNghi.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

BaiBaoHoiNghi::BaiBaoHoiNghi()
    : BaiBaoKH(), TenHoiNghi(""), DiaDiem(""), HangCore("") {}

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
    if (TenHoiNghi.empty() && HangCore.empty()) return String("(chua cap nhat)");
    if (HangCore.empty()) return TenHoiNghi;
    if (TenHoiNghi.empty()) return String("(") + HangCore + ")";
    return TenHoiNghi + " (" + HangCore + ")";
}

String BaiBaoHoiNghi::danhSachTruongThieu() const
{
    String thieu = "";
    if (TenBaiBao.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten bai bao";
    if (TenHoiNghi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten hoi nghi";
    if (DiaDiem.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Dia diem";
    if (HangCore.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Hang hoi nghi";
    if (namxuatban <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nam xuat ban";
    if (soTacGia <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "Tac gia";
    return thieu;
}

BaiBaoKH* BaiBaoHoiNghi::clone() const
{
    return new BaiBaoHoiNghi(*this);
}

void BaiBaoHoiNghi::setTenHoiNghi(const String& tenHN) { TenHoiNghi = tenHN; }
void BaiBaoHoiNghi::setDiaDiem(const String& diaDiem) { DiaDiem = diaDiem; }
void BaiBaoHoiNghi::setHangCore(const String& hang) { HangCore = hang; }

void BaiBaoHoiNghi::nhapDacThuHoiNghi()
{
    setTenHoiNghi(NhapLieu::docDong("Nhap ten hoi nghi (VD: NeurIPS 2017 - Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setDiaDiem(NhapLieu::docDong("Nhap dia diem to chuc (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setHangCore(NhapLieu::docDong("Nhap hang hoi nghi (VD: CORE A*, CORE A - Enter de bo qua, 0 de thoat): ", true, true).trim());
    setNamxuatban(NhapLieu::docSoTuyChon("Nhap nam xuat ban (1900..2100, Enter de bo qua): ", 1900, 2100, 0));

    int n = NhapLieu::docSoTuyChon("Nhap so luong tac gia (>= 0, Enter de bo qua): ", 0, 10000, 0);
    giaiPhong();
    if (n > 0) {
        TacGia::inTomTatMa();
        for (int i = 0; i < n; i++) {
            cout << DinhDang::MAU_CYAN << "--- Tac gia thu " << (i + 1) << " ---" << DinhDang::MAU_RESET << "\n";
            nhapMotTacGia(false);
        }
    }
}

void BaiBaoHoiNghi::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThuHoiNghi();
    canhBaoThieuThongTin();
}

void BaiBaoHoiNghi::Xuatthongtin() const
{
    cout << DinhDang::MAU_CYAN << "======================================================================" << DinhDang::MAU_RESET << "\n"
         << "Ma bai bao   : " << DinhDang::MAU_XANH_LA << MaDinhDanh << DinhDang::MAU_RESET
         << " (" << DinhDang::MAU_TIM << "Loai: HOINGHI" << DinhDang::MAU_RESET << ")\n"
         << "Ten bai bao  : " << (TenBaiBao.empty() ? String("(chua cap nhat)") : TenBaiBao) << "\n"
         << "Nam xuat ban : " << (namxuatban > 0 ? String::fromInt(namxuatban) : String("(chua cap nhat)")) << "\n"
         << DinhDang::MAU_VANG << "--- THONG TIN HOI NGHI KHOA HOC ---" << DinhDang::MAU_RESET << "\n"
         << "Ten hoi nghi : " << (TenHoiNghi.empty() ? String("(chua cap nhat)") : TenHoiNghi) << "\n"
         << "Dia diem     : " << (DiaDiem.empty() ? String("(chua cap nhat)") : DiaDiem) << "\n"
         << "Hang hoi nghi: " << (HangCore.empty() ? String("(chua cap nhat)") : HangCore) << "\n";
    inDanhSachTacGiaChiTiet();
    cout << DinhDang::MAU_CYAN << "======================================================================" << DinhDang::MAU_RESET << "\n";
}

void BaiBaoHoiNghi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN BAI BAO HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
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
                    cout << DinhDang::MAU_CYAN << "Ten bai bao hien tai: " << DinhDang::MAU_RESET
                         << (TenBaiBao.empty() ? String("(chua cap nhat)") : TenBaiBao) << "\n";
                    String v = NhapLieu::docDong("Ten bai bao moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi ten bai bao?")) setTenBaiBao(v);
                    break;
                }
                case 2: {
                    cout << DinhDang::MAU_CYAN << "Ten hoi nghi hien tai: " << DinhDang::MAU_RESET
                         << (TenHoiNghi.empty() ? String("(chua cap nhat)") : TenHoiNghi) << "\n";
                    String v = NhapLieu::docDong("Ten hoi nghi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi ten hoi nghi?")) setTenHoiNghi(v);
                    break;
                }
                case 3: {
                    cout << DinhDang::MAU_CYAN << "Dia diem hien tai: " << DinhDang::MAU_RESET
                         << (DiaDiem.empty() ? String("(chua cap nhat)") : DiaDiem) << "\n";
                    String v = NhapLieu::docDong("Dia diem moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi dia diem?")) setDiaDiem(v);
                    break;
                }
                case 4: {
                    cout << DinhDang::MAU_CYAN << "Hang hoi nghi hien tai: " << DinhDang::MAU_RESET
                         << (HangCore.empty() ? String("(chua cap nhat)") : HangCore) << "\n";
                    String v = NhapLieu::docDong("Hang hoi nghi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi hang hoi nghi?")) setHangCore(v);
                    break;
                }
                case 5: {
                    cout << DinhDang::MAU_CYAN << "Nam xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (namxuatban > 0 ? String::fromInt(namxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("Nam xuat ban moi (1900..2100, Enter = 0): ", 1900, 2100, 0);
                    if (NhapLieu::xacNhan("Xac nhan doi nam xuat ban?")) setNamxuatban(v);
                    break;
                }
                case 6:
                    TacGia::inTomTatMa();
                    nhapMotTacGia(true);
                    break;
                case 7: {
                    if (soTacGia <= 1) {
                        DinhDang::inLoi("Bai bao phai con it nhat mot tac gia (hoac chua co tac gia nao), khong the go them!");
                        break;
                    }
                    inDanhSachTacGiaChiTiet();
                    while (true) {
                        String maTG = NhapLieu::docMa("Ma tac gia can xoa khoi bai bao (VD: 01 -> TG01, nhap 0 de huy): ", "TG", true);
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan go tac gia '") + maTG + "' khoi bai bao?")) {
                            removeTacGia(maTG);
                            DinhDang::inThanhCong(String("Da go tac gia '") + maTG + "' khoi bai bao.");
                        }
                        break;
                    }
                    break;
                }
                case 8: {
                    if (soTacGia == 0) {
                        DinhDang::inCanhBao("Bai bao chua co tac gia nao de sua vai tro.");
                        break;
                    }
                    inDanhSachTacGiaChiTiet();
                    while (true) {
                        String maTG = NhapLieu::docMa("Ma tac gia can sua vai tro (VD: 01 -> TG01, nhap 0 de huy): ", "TG", true);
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
            canhBaoThieuThongTin();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String BaiBaoHoiNghi::toDong() const
{
    String kq = String("Ma bai bao: ") + MaDinhDanh + "\nLoai bai bao: HOINGHI";
    if (!TenBaiBao.empty()) kq = kq + "\nTen bai bao: " + TenBaiBao;
    if (!TenHoiNghi.empty()) kq = kq + "\nTen hoi nghi: " + TenHoiNghi;
    if (!DiaDiem.empty()) kq = kq + "\nDia diem: " + DiaDiem;
    if (!HangCore.empty()) kq = kq + "\nHang hoi nghi: " + HangCore;
    if (namxuatban > 0) kq = kq + "\nNam xuat ban: " + String::fromInt(namxuatban);
    if (soTacGia > 0) kq = kq + "\nTac gia: " + getChuoiTacGiaGhiFile();
    return kq;
}
