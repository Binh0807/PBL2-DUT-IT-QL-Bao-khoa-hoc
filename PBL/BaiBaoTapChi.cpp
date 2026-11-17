#include "BaiBaoTapChi.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

BaiBaoTapChi::BaiBaoTapChi()
    : BaiBaoKH(), maTapChi(""), soxuatban(0), tapxuatban(0) {}

BaiBaoTapChi::BaiBaoTapChi(String maBaiBao, String tenBaiBao, const String& maTC,
                           int soXB, int tapXB, int namXB,
                           const String* dsMaTG, const String* dsVT, int soLuongTacGia)
    : BaiBaoKH(maBaiBao, tenBaiBao, namXB, dsMaTG, dsVT, soLuongTacGia),
      maTapChi(""), soxuatban(0), tapxuatban(0)
{
    setMaTapChi(maTC);
    setSoxuatban(soXB);
    setTapxuatban(tapXB);
}

BaiBaoTapChi::BaiBaoTapChi(const BaiBaoTapChi& other)
    : BaiBaoKH(other), maTapChi(other.maTapChi), soxuatban(other.soxuatban), tapxuatban(other.tapxuatban) {}

BaiBaoTapChi& BaiBaoTapChi::operator=(const BaiBaoTapChi& other)
{
    if (this == &other) return *this;
    BaiBaoKH::operator=(other);
    maTapChi = other.maTapChi;
    soxuatban = other.soxuatban;
    tapxuatban = other.tapxuatban;
    return *this;
}

String BaiBaoTapChi::getLoaiBaiBao() const { return "TAPCHI"; }
String BaiBaoTapChi::getMaTapChi() const { return maTapChi; }
int BaiBaoTapChi::getSoxuatban() const { return soxuatban; }
int BaiBaoTapChi::getTapxuatban() const { return tapxuatban; }

const TapChi* BaiBaoTapChi::getTapChi() const
{
    return TapChi::timID(maTapChi);
}

String BaiBaoTapChi::getNoiCongBoTomTat() const
{
    const TapChi* tc = getTapChi();
    if (tc && !tc->getTenTapChi().empty()) return tc->getTenTapChi();
    return maTapChi.empty() ? String("(chua cap nhat)") : maTapChi;
}

String BaiBaoTapChi::danhSachTruongThieu() const
{
    String thieu = "";
    if (TenBaiBao.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten bai bao";
    if (maTapChi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ma tap chi";
    if (soxuatban <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "So xuat ban";
    if (tapxuatban <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "Tap xuat ban";
    if (namxuatban <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nam xuat ban";
    if (soTacGia <= 0) thieu = thieu + (thieu.empty() ? "" : ", ") + "Tac gia";
    return thieu;
}

BaiBaoKH* BaiBaoTapChi::clone() const
{
    return new BaiBaoTapChi(*this);
}

void BaiBaoTapChi::setMaTapChi(const String& maTC) { maTapChi = maTC; }

void BaiBaoTapChi::setSoxuatban(int soXB)
{
    if (soXB < 0) throw LoiNgoaiLe("So xuat ban khong duoc am");
    soxuatban = soXB;
}

void BaiBaoTapChi::setTapxuatban(int tapXB)
{
    if (tapXB < 0) throw LoiNgoaiLe("Tap xuat ban khong duoc am");
    tapxuatban = tapXB;
}

void BaiBaoTapChi::nhapDacThuTapChi()
{
    TapChi::inTomTatMa();
    while (true) {
        String maRaw = NhapLieu::docDong(
            String(DinhDang::MAU_CYAN) + "Nhap ma tap chi (chi nhap so hoac ma, VD: 01 -> TC01, Enter de bo qua, 0 de thoat): " + DinhDang::MAU_RESET,
            true, true).trim();
        if (maRaw.empty()) {
            setMaTapChi("");
            break;
        }
        String maTC = DinhDang::chuanHoaMa(maRaw, "TC");
        if (maTC != maRaw) {
            cout << DinhDang::MAU_XAM << "   -> Da chuan hoa ma: " << maTC << DinhDang::MAU_RESET << "\n";
        }
        TapChi* tc = TapChi::timID(maTC);
        if (tc) {
            setMaTapChi(tc->getMaTapChi());
            DinhDang::inThanhCong(String("Da chon tap chi: [") + tc->getMaTapChi() + "] " + tc->getTenTapChi() +
                                  " (" + tc->getPhanLoai() + ")");
            break;
        }
        DinhDang::inCanhBao(String("Ma tap chi '") + maTC + "' chua co trong danh sach TapChi!");
        cout << "-> Ban muon: 1. Tao tap chi moi voi ma '" << maTC << "' ngay   2. Nhap lai ma   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            TapChi* tcMoi = TapChi::taoTapChiTuBanPhim(maTC);
            TapChi::addLast(*tcMoi);
            delete tcMoi;
            setMaTapChi(maTC);
            DinhDang::inThanhCong(String("Da them tap chi '") + maTC + "' vao danh sach TapChi.");
            break;
        }
    }

    setSoxuatban(NhapLieu::docSoTuyChon("Nhap so xuat ban (>= 1, Enter de bo qua): ", 1, 100000, 0));
    setTapxuatban(NhapLieu::docSoTuyChon("Nhap tap xuat ban (>= 1, Enter de bo qua): ", 1, 100000, 0));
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

void BaiBaoTapChi::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThuTapChi();
    canhBaoThieuThongTin();
}

void BaiBaoTapChi::Xuatthongtin() const
{
    cout << DinhDang::MAU_CYAN << "======================================================================" << DinhDang::MAU_RESET << "\n"
         << "Ma bai bao  : " << DinhDang::MAU_XANH_LA << MaDinhDanh << DinhDang::MAU_RESET
         << " (" << DinhDang::MAU_VANG << "Loai: TAPCHI" << DinhDang::MAU_RESET << ")\n"
         << "Ten bai bao : " << (TenBaiBao.empty() ? String("(chua cap nhat)") : TenBaiBao) << "\n"
         << "So xuat ban : " << (soxuatban > 0 ? String::fromInt(soxuatban) : String("(chua cap nhat)"))
         << " | Tap: " << (tapxuatban > 0 ? String::fromInt(tapxuatban) : String("(chua cap nhat)"))
         << " | Nam: " << (namxuatban > 0 ? String::fromInt(namxuatban) : String("(chua cap nhat)")) << "\n";
    cout << DinhDang::MAU_VANG << "--- THONG TIN TAP CHI (Ma: "
         << (maTapChi.empty() ? String("(chua gan)") : maTapChi) << ") ---" << DinhDang::MAU_RESET << "\n";
    const TapChi* tc = maTapChi.empty() ? nullptr : getTapChi();
    if (tc) tc->Xuatthongtin();
    else cout << "  (Chua co thong tin tap chi trong danh muc TapChi)\n";
    inDanhSachTacGiaChiTiet();
    cout << DinhDang::MAU_CYAN << "======================================================================" << DinhDang::MAU_RESET << "\n";
}

void BaiBaoTapChi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN BAI BAO HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
        DinhDang::inTieuDeMenu(String("SUA BAI BAO TAP CHI: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten bai bao", " 5. Doi tap chi dang bai");
        DinhDang::inDong2Cot(" 2. Sua so xuat ban", " 6. Them tac gia vao bai bao");
        DinhDang::inDong2Cot(" 3. Sua tap xuat ban", " 7. Go bo tac gia khoi bai bao");
        DinhDang::inDong2Cot(" 4. Sua nam xuat ban", " 8. Sua vai tro cua tac gia");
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
                    cout << DinhDang::MAU_CYAN << "So xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (soxuatban > 0 ? String::fromInt(soxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("So xuat ban moi (>= 1, Enter = 0): ", 1, 100000, 0);
                    if (NhapLieu::xacNhan("Xac nhan doi so xuat ban?")) setSoxuatban(v);
                    break;
                }
                case 3: {
                    cout << DinhDang::MAU_CYAN << "Tap xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (tapxuatban > 0 ? String::fromInt(tapxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("Tap xuat ban moi (>= 1, Enter = 0): ", 1, 100000, 0);
                    if (NhapLieu::xacNhan("Xac nhan doi tap xuat ban?")) setTapxuatban(v);
                    break;
                }
                case 4: {
                    cout << DinhDang::MAU_CYAN << "Nam xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (namxuatban > 0 ? String::fromInt(namxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("Nam xuat ban moi (1900..2100, Enter = 0): ", 1900, 2100, 0);
                    if (NhapLieu::xacNhan("Xac nhan doi nam xuat ban?")) setNamxuatban(v);
                    break;
                }
                case 5: {
                    cout << DinhDang::MAU_CYAN << "Tap chi hien tai: " << DinhDang::MAU_RESET
                         << (maTapChi.empty() ? String("(chua gan)") : maTapChi) << " - " << getNoiCongBoTomTat() << "\n";
                    TapChi::inTomTatMa();
                    while (true) {
                        String maTC = NhapLieu::docMa("Nhap ma tap chi moi (chi nhap so hoac ma, VD: 01 -> TC01, nhap 0 de huy): ", "TC", true);
                        TapChi* tc = TapChi::timID(maTC);
                        if (!tc) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + maTC + "'");
                            continue;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan doi tap chi sang [") + tc->getMaTapChi() + "] " + tc->getTenTapChi() + "?")) {
                            setMaTapChi(tc->getMaTapChi());
                        }
                        break;
                    }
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

String BaiBaoTapChi::toDong() const
{
    String kq = String("Ma bai bao: ") + MaDinhDanh + "\nLoai bai bao: TAPCHI";
    if (!TenBaiBao.empty()) kq = kq + "\nTen bai bao: " + TenBaiBao;
    if (!maTapChi.empty()) kq = kq + "\nMa tap chi: " + maTapChi;
    if (soxuatban > 0) kq = kq + "\nSo xuat ban: " + String::fromInt(soxuatban);
    if (tapxuatban > 0) kq = kq + "\nTap xuat ban: " + String::fromInt(tapxuatban);
    if (namxuatban > 0) kq = kq + "\nNam xuat ban: " + String::fromInt(namxuatban);
    if (soTacGia > 0) kq = kq + "\nTac gia: " + getChuoiTacGiaGhiFile();
    return kq;
}
