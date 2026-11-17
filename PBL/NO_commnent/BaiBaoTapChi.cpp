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
    return tc ? tc->getTenTapChi() : maTapChi;
}

BaiBaoKH* BaiBaoTapChi::clone() const
{
    return new BaiBaoTapChi(*this);
}

void BaiBaoTapChi::setMaTapChi(const String& maTC)
{
    if (maTC.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    maTapChi = maTC;
}

void BaiBaoTapChi::setSoxuatban(int soXB)
{
    if (soXB < 1) throw LoiNgoaiLe("So xuat ban phai la so duong");
    soxuatban = soXB;
}

void BaiBaoTapChi::setTapxuatban(int tapXB)
{
    if (tapXB < 1) throw LoiNgoaiLe("Tap xuat ban phai la so duong");
    tapxuatban = tapXB;
}

void BaiBaoTapChi::nhapDacThuTapChi()
{
    TapChi::inTomTatMa();
    while (true) {
        String maTC = NhapLieu::docDong("Nhap ma tap chi (nhap 0 de thoat): ", false, true).trim();
        TapChi* tc = TapChi::timID(maTC);
        if (tc) {
            setMaTapChi(tc->getMaTapChi());
            cout << "-> Da chon tap chi: [" << tc->getMaTapChi() << "] " << tc->getTenTapChi()
                 << " (" << tc->getPhanLoai() << ")\n";
            break;
        }
        cout << "Canh bao: Ma tap chi '" << maTC << "' chua co trong danh sach TapChi!\n"
             << "-> Ban muon: 1. Tao tap chi moi voi ma '" << maTC << "' ngay   2. Nhap lai ma   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            TapChi* tcMoi = TapChi::taoTapChiTuBanPhim(maTC);
            TapChi::addLast(*tcMoi);
            delete tcMoi;
            setMaTapChi(maTC);
            cout << "-> Da them tap chi '" << maTC << "' vao danh sach TapChi.\n";
            break;
        }
    }

    setSoxuatban(NhapLieu::docSo("Nhap so xuat ban (>= 1): ", 1, 100000));
    setTapxuatban(NhapLieu::docSo("Nhap tap xuat ban (>= 1): ", 1, 100000));
    setNamxuatban(NhapLieu::docSo("Nhap nam xuat ban (1900..2100): ", 1900, 2100));

    int n = NhapLieu::docSo("Nhap so luong tac gia (>= 1): ", 1, 10000);
    giaiPhong();
    TacGia::inTomTatMa();
    for (int i = 0; i < n; i++) {
        cout << "--- Tac gia thu " << (i + 1) << " ---\n";
        nhapMotTacGia(false);
    }
}

void BaiBaoTapChi::Nhapthongtin()
{
    nhapThongTinChung();
    nhapDacThuTapChi();
}

void BaiBaoTapChi::Xuatthongtin() const
{
    cout << "======================================================================\n"
         << "Ma bai bao  : " << MaDinhDanh << " (Loai: TAPCHI)\n"
         << "Ten bai bao : " << TenBaiBao << "\n"
         << "So xuat ban : " << soxuatban << " | Tap: " << tapxuatban << " | Nam: " << namxuatban << "\n";
    cout << "--- THONG TIN TAP CHI (Ma: " << maTapChi << ") ---\n";
    const TapChi* tc = getTapChi();
    if (tc) tc->Xuatthongtin();
    else cout << "  (Chua co thong tin tap chi trong danh muc TapChi)\n";
    inDanhSachTacGiaChiTiet();
    cout << "======================================================================\n";
}

void BaiBaoTapChi::Suathongtin()
{
    int c = -1;
    do {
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
                    String v = NhapLieu::docDong("Ten bai bao moi (nhap 0 de huy): ", false, true).trim();
                    if (NhapLieu::xacNhan("Xac nhan doi ten bai bao?")) setTenBaiBao(v);
                    break;
                }
                case 2: {
                    int v = NhapLieu::docSo("So xuat ban moi (>= 1): ", 1, 100000);
                    if (NhapLieu::xacNhan("Xac nhan doi so xuat ban?")) setSoxuatban(v);
                    break;
                }
                case 3: {
                    int v = NhapLieu::docSo("Tap xuat ban moi (>= 1): ", 1, 100000);
                    if (NhapLieu::xacNhan("Xac nhan doi tap xuat ban?")) setTapxuatban(v);
                    break;
                }
                case 4: {
                    int v = NhapLieu::docSo("Nam xuat ban moi (1900..2100): ", 1900, 2100);
                    if (NhapLieu::xacNhan("Xac nhan doi nam xuat ban?")) setNamxuatban(v);
                    break;
                }
                case 5: {
                    TapChi::inTomTatMa();
                    while (true) {
                        String maTC = NhapLieu::docDong("Nhap ma tap chi moi (nhap 0 de huy): ", false, true).trim();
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

String BaiBaoTapChi::toDong() const
{
    return String("Ma bai bao: ") + MaDinhDanh +
           "\nLoai bai bao: TAPCHI" +
           "\nTen bai bao: " + TenBaiBao +
           "\nMa tap chi: " + maTapChi +
           "\nSo xuat ban: " + String::fromInt(soxuatban) +
           "\nTap xuat ban: " + String::fromInt(tapxuatban) +
           "\nNam xuat ban: " + String::fromInt(namxuatban) +
           "\nTac gia: " + getChuoiTacGiaGhiFile();
}
