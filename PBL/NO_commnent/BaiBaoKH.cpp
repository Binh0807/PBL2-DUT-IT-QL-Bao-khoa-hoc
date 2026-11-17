#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"

BaiBaoKH* BaiBaoKH::head = nullptr;
BaiBaoKH* BaiBaoKH::tail = nullptr;
int BaiBaoKH::size = 0;

static const int DO_RONG[8] = { 3, 5, 26, 5, 4, 3, 4, 10 };

static void damBaoTapChiTonTai(const String& maTC)
{
    if (TapChi::timID(maTC)) return;
    cout << "Ma tap chi '" << maTC << "' chua co trong danh sach TapChi. Nhap thong tin tap chi moi:\n";
    TapChi tcMoi;
    tcMoi.setMaTapChi(maTC);
    tcMoi.setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (nhap 0 de thoat): ", false, true));
    tcMoi.setLoaiTapChi(NhapLieu::docDong("Nhap loai tap chi (nhap 0 de thoat): ", false, true));
    tcMoi.setNXB(NhapLieu::docDong("Nhap nha xuat ban (nhap 0 de thoat): ", false, true));
    TapChi::addlast(tcMoi);
}

static void damBaoTacGiaTonTai(const String& maTG)
{
    if (TacGia::timID(maTG)) return;
    cout << "Ma tac gia '" << maTG << "' chua co trong danh sach TacGia. Nhap thong tin tac gia moi:\n";
    TacGia tgMoi;
    tgMoi.nhapThongTinVoiMa(maTG);
    TacGia::addlast(tgMoi);
}

void BaiBaoKH::giaiPhong()
{
    delete[] dsMaTacGia;
    dsMaTacGia = nullptr;
    soTacGia = 0;
}

void BaiBaoKH::sao(const BaiBaoKH& other)
{
    MaBaiBao = other.MaBaiBao;
    TenBaiBao = other.TenBaiBao;
    soxuatban = other.soxuatban;
    tapxuatban = other.tapxuatban;
    namxuatban = other.namxuatban;
    MaTapChi = other.MaTapChi;
    dsMaTacGia = other.soTacGia > 0 ? new String[static_cast<size_t>(other.soTacGia)] : nullptr;
    for (int i = 0; i < other.soTacGia; i++) dsMaTacGia[i] = other.dsMaTacGia[i];
    soTacGia = other.soTacGia;
}

BaiBaoKH::BaiBaoKH() : MaBaiBao(""), TenBaiBao(""), soxuatban(0), tapxuatban(0), namxuatban(0),
    MaTapChi(""), dsMaTacGia(nullptr), soTacGia(0), next(nullptr) {}

BaiBaoKH::BaiBaoKH(String maBaiBao, String tenBaiBao, const String& maTapChi,
                   int soXB, int tapXB, int namXB, const String* dsMaTG, int soLuongTacGia)
    : soxuatban(0), tapxuatban(0), namxuatban(0), MaTapChi(""),
      dsMaTacGia(nullptr), soTacGia(0), next(nullptr)
{
    setMaBaiBao(maBaiBao);
    setTenBaiBao(tenBaiBao);
    setMaTapChi(maTapChi);
    setSoxuatban(soXB);
    setTapxuatban(tapXB);
    setNamxuatban(namXB);
    if (!dsMaTG || soLuongTacGia < 1) throw LoiNgoaiLe("Bai bao phai co it nhat mot tac gia");
    for (int i = 0; i < soLuongTacGia; i++) addMaTacGia(dsMaTG[i]);
}

BaiBaoKH::BaiBaoKH(const BaiBaoKH& other)
    : ThucThe(other), dsMaTacGia(nullptr), soTacGia(0), next(nullptr)
{
    sao(other);
}

BaiBaoKH& BaiBaoKH::operator=(const BaiBaoKH& other)
{
    if (this == &other) return *this;
    giaiPhong();
    sao(other);
    return *this;
}

BaiBaoKH::~BaiBaoKH() { giaiPhong(); }

String BaiBaoKH::getMaBaiBao() const { return MaBaiBao; }
String BaiBaoKH::getTenBaiBao() const { return TenBaiBao; }
int BaiBaoKH::getSoxuatban() const { return soxuatban; }
int BaiBaoKH::getTapxuatban() const { return tapxuatban; }
int BaiBaoKH::getNamxuatban() const { return namxuatban; }
String BaiBaoKH::getMaTapChi() const { return MaTapChi; }
int BaiBaoKH::getSoTacGia() const { return soTacGia; }
BaiBaoKH* BaiBaoKH::getNext() const { return next; }

const String& BaiBaoKH::getMaTacGia(int i) const
{
    if (i < 0 || i >= soTacGia) throw LoiNgoaiLe("Chi so tac gia nam ngoai pham vi");
    return dsMaTacGia[i];
}

bool BaiBaoKH::coTacGia(const String& maTacGia) const
{
    for (int i = 0; i < soTacGia; i++)
        if (dsMaTacGia[i].equalsIgnoreCase(maTacGia)) return true;
    return false;
}

String BaiBaoKH::getDanhSachMaTacGia() const
{
    String kq = "";
    for (int i = 0; i < soTacGia; i++) {
        if (i > 0) kq = kq + ", ";
        kq = kq + dsMaTacGia[i];
    }
    return kq;
}

void BaiBaoKH::setMaBaiBao(String maBaiBao)
{
    if (maBaiBao.empty()) throw LoiNgoaiLe("Ma bai bao khong duoc de trong");
    if (maBaiBao.hasChar(' ')) throw LoiNgoaiLe("Ma bai bao khong duoc chua khoang trang");
    MaBaiBao = maBaiBao;
}

void BaiBaoKH::setTenBaiBao(String tenBaiBao)
{
    if (tenBaiBao.empty()) throw LoiNgoaiLe("Ten bai bao khong duoc de trong");
    TenBaiBao = tenBaiBao;
}

void BaiBaoKH::setSoxuatban(int soXB)
{
    if (soXB < 1) throw LoiNgoaiLe("So xuat ban phai la so duong");
    soxuatban = soXB;
}

void BaiBaoKH::setTapxuatban(int tapXB)
{
    if (tapXB < 1) throw LoiNgoaiLe("Tap xuat ban phai la so duong");
    tapxuatban = tapXB;
}

void BaiBaoKH::setNamxuatban(int namXB)
{
    if (namXB < 1900 || namXB > 2100) throw LoiNgoaiLe("Nam xuat ban phai nam trong khoang 1900..2100");
    namxuatban = namXB;
}

void BaiBaoKH::setMaTapChi(const String& maTapChi)
{
    if (maTapChi.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaTapChi = maTapChi;
}

void BaiBaoKH::addMaTacGia(const String& maTG)
{
    if (maTG.empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (coTacGia(maTG)) throw LoiNgoaiLe(String("Tac gia '") + maTG + "' da co trong bai bao");
    String* moi = new String[static_cast<size_t>(soTacGia + 1)];
    for (int i = 0; i < soTacGia; i++) moi[i] = dsMaTacGia[i];
    moi[soTacGia] = maTG;
    delete[] dsMaTacGia;
    dsMaTacGia = moi;
    soTacGia++;
}

void BaiBaoKH::ghiDeMaTacGia(int i, const String& maTG)
{
    if (i < 0 || i >= soTacGia) throw LoiNgoaiLe("Chi so tac gia nam ngoai pham vi");
    if (maTG.empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (maTG.hasChar(' ')) throw LoiNgoaiLe("Ma tac gia khong duoc chua khoang trang");
    dsMaTacGia[i] = maTG;
}

void BaiBaoKH::removeMaTacGia(const String& maTG)
{
    int vt = -1;
    for (int i = 0; i < soTacGia; i++)
        if (dsMaTacGia[i].equalsIgnoreCase(maTG)) { vt = i; break; }
    if (vt < 0) throw LoiNgoaiLe(String("Bai bao khong co tac gia '") + maTG + "'");
    if (soTacGia <= 1) throw LoiNgoaiLe("Bai bao phai con it nhat mot tac gia");
    String* moi = new String[static_cast<size_t>(soTacGia - 1)];
    for (int i = 0, j = 0; i < soTacGia; i++) {
        if (i != vt) moi[j++] = dsMaTacGia[i];
    }
    delete[] dsMaTacGia;
    dsMaTacGia = moi;
    soTacGia--;
}

void BaiBaoKH::suaMaTacGia(const String& maTacGiaCu, const String& maTacGiaMoi)
{
    if (maTacGiaMoi.empty()) throw LoiNgoaiLe("Ma tac gia moi khong duoc de trong");
    if (maTacGiaMoi.hasChar(' ')) throw LoiNgoaiLe("Ma tac gia moi khong duoc chua khoang trang");
    if (!maTacGiaCu.equalsIgnoreCase(maTacGiaMoi) && coTacGia(maTacGiaMoi)) {
        throw LoiNgoaiLe(String("Tac gia '") + maTacGiaMoi + "' da co trong bai bao");
    }
    for (int i = 0; i < soTacGia; i++) {
        if (dsMaTacGia[i].equalsIgnoreCase(maTacGiaCu)) {
            dsMaTacGia[i] = maTacGiaMoi;
            return;
        }
    }
    throw LoiNgoaiLe(String("Bai bao khong co tac gia '") + maTacGiaCu + "'");
}

void BaiBaoKH::nhapMotTacGia(bool xacNhanTruocKhiLuu)
{
    String maTG;
    while (true) {
        maTG = NhapLieu::docDong("Nhap ma tac gia (nhap 0 de thoat): ", false, true);
        if (maTG.hasChar(' ')) {
            NhapLieu::hoiNhapLaiHayThoat("Ma tac gia khong duoc chua khoang trang");
            continue;
        }
        if (coTacGia(maTG)) {
            NhapLieu::hoiNhapLaiHayThoat(String("Ma tac gia '") + maTG + "' da co trong bai bao nay");
            continue;
        }
        break;
    }
    if (xacNhanTruocKhiLuu) {
        if (!NhapLieu::xacNhan(String("Xac nhan them tac gia '") + maTG + "'?")) {
            cout << "Da huy thao tac.\n";
            return;
        }
    }
    damBaoTacGiaTonTai(maTG);
    addMaTacGia(maTG);
}

void BaiBaoKH::Nhapthongtin()
{
    while (true) {
        String ma = NhapLieu::docDong("Nhap ma bai bao (nhap 0 de thoat): ", false, true);
        if (ma.hasChar(' ')) {
            NhapLieu::hoiNhapLaiHayThoat("Ma bai bao khong duoc chua khoang trang");
            continue;
        }
        setMaBaiBao(ma);
        if (!timID(ma)) break;
        cout << "Canh bao: Ma bai bao '" << ma << "' da ton tai trong danh sach!\n"
             << "-> Ban muon: 1. Ghi de bai bao cu   2. Nhap lai ma bai bao   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            cout << "-> Se ghi de len bai bao '" << ma << "' sau khi nhap xong va xac nhan.\n";
            break;
        }
    }
    setTenBaiBao(NhapLieu::docDong("Nhap ten bai bao (nhap 0 de thoat): ", false, true));
    String maTC;
    while (true) {
        maTC = NhapLieu::docDong("Nhap ma tap chi (nhap 0 de thoat): ", false, true);
        if (maTC.hasChar(' ')) {
            NhapLieu::hoiNhapLaiHayThoat("Ma tap chi khong duoc chua khoang trang");
            continue;
        }
        break;
    }
    setMaTapChi(maTC);
    damBaoTapChiTonTai(maTC);
    setSoxuatban(NhapLieu::docSo("Nhap so xuat ban (>= 1): ", 1, 100000));
    setTapxuatban(NhapLieu::docSo("Nhap tap xuat ban (>= 1): ", 1, 100000));
    setNamxuatban(NhapLieu::docSo("Nhap nam xuat ban (1900..2100): ", 1900, 2100));
    int n = NhapLieu::docSo("Nhap so luong tac gia (>= 1): ", 1, 10000);
    giaiPhong();
    for (int i = 0; i < n; i++) {
        cout << "--- Tac gia thu " << (i + 1) << " ---\n";
        nhapMotTacGia(false);
    }
}

void BaiBaoKH::Xuatthongtin() const
{
    TapChi* tc = TapChi::timID(MaTapChi);
    cout << "-------------------------------------\n"
         << "Ma bai bao  : " << MaBaiBao << "\n"
         << "Ten bai bao : " << TenBaiBao << "\n"
         << "Ma tap chi  : " << MaTapChi << "\n";
    if (tc) {
        cout << "Ten tap chi : " << tc->getTenTapChi() << "\n"
             << "Loai tap chi: " << tc->getLoaiTapChi() << "\n"
             << "Nha xuat ban: " << tc->getNXB() << "\n";
    }
    cout << "So xuat ban : " << soxuatban << "\n"
         << "Tap xuat ban: " << tapxuatban << "\n"
         << "Nam xuat ban: " << namxuatban << "\n"
         << "Tac gia     : " << soTacGia << " nguoi\n";
    for (int i = 0; i < soTacGia; i++) {
        TacGia* tg = TacGia::timID(dsMaTacGia[i]);
        if (tg) {
            String dv = tg->coDonVi() ? tg->getDonVi() : String("(khong co)");
            cout << "  - " << tg->getMa() << " : " << tg->getTen()
                 << " | Hoc vi: " << tg->getHocVi()
                 << " | Vai tro: " << tg->getVaiTro()
                 << " | Don vi: " << dv
                 << " | Lien he: " << tg->getLienHe() << "\n";
        } else {
            cout << "  - " << dsMaTacGia[i] << "\n";
        }
    }
    cout << "-------------------------------------\n";
}

void BaiBaoKH::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA BAI BAO: ") + MaBaiBao);
        DinhDang::inDong2Cot(" 1. Ten bai bao",            " 6. Them tac gia");
        DinhDang::inDong2Cot(" 2. So xuat ban",            " 7. Xoa tac gia");
        DinhDang::inDong2Cot(" 3. Tap xuat ban",           " 8. Sua ma tac gia");
        DinhDang::inDong2Cot(" 4. Nam xuat ban",           " 9. Sua chi tiet tac gia");
        DinhDang::inDong2Cot(" 5. Ma tap chi",             "10. Sua chi tiet tap chi");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Hoan tat chinh sua");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..10): ", 0, 10);
        if (c == 0) break;
        try {
            switch (c) {
                case 1: {
                    String v = NhapLieu::docDong("Ten bai bao moi (nhap 0 de huy): ", false, true);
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
                    String v = NhapLieu::docDong("Ma tap chi moi (nhap 0 de huy): ", false, true);
                    if (v.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
                    if (NhapLieu::xacNhan("Xac nhan doi ma tap chi?")) {
                        damBaoTapChiTonTai(v);
                        setMaTapChi(v);
                    }
                    break;
                }
                case 6:
                    nhapMotTacGia(true);
                    break;
                case 7: {
                    if (soTacGia <= 1) {
                        cout << "Loi: Bai bao phai con it nhat mot tac gia, khong the xoa them!\n";
                        break;
                    }
                    while (true) {
                        String maTG = NhapLieu::docDong("Ma tac gia can xoa (nhap 0 de huy): ", false, true);
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan xoa tac gia '") + maTG + "'?")) {
                            removeMaTacGia(maTG);
                            cout << "Da xoa tac gia '" << maTG << "'.\n";
                        }
                        break;
                    }
                    break;
                }
                case 8: {
                    while (true) {
                        String maCu = NhapLieu::docDong("Ma tac gia can sua (nhap 0 de huy): ", false, true);
                        if (!coTacGia(maCu)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maCu + "'");
                            continue;
                        }
                        String maMoi = NhapLieu::docDong("Ma tac gia moi (nhap 0 de huy): ", false, true);
                        if (maMoi.hasChar(' ')) {
                            NhapLieu::hoiNhapLaiHayThoat("Ma tac gia moi khong duoc chua khoang trang");
                            continue;
                        }
                        if (!maCu.equalsIgnoreCase(maMoi) && coTacGia(maMoi)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Tac gia '") + maMoi + "' da co trong bai bao");
                            continue;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan doi ma tac gia '") + maCu + "' thanh '" + maMoi + "'?")) {
                            damBaoTacGiaTonTai(maMoi);
                            suaMaTacGia(maCu, maMoi);
                        }
                        break;
                    }
                    break;
                }
                case 9: {
                    while (true) {
                        String maTG = NhapLieu::docDong("Nhap ma tac gia can sua chi tiet (nhap 0 de huy): ", false, true);
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        TacGia* tg = TacGia::timID(maTG);
                        if (!tg) {
                            cout << "Tac gia '" << maTG << "' chua co ho so chi tiet.\n";
                            break;
                        }
                        tg->Suathongtin();
                        break;
                    }
                    break;
                }
                case 10: {
                    TapChi* tc = TapChi::timID(MaTapChi);
                    if (!tc) {
                        cout << "Tap chi '" << MaTapChi << "' chua co ho so chi tiet.\n";
                        break;
                    }
                    tc->Suathongtin();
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

void BaiBaoKH::xuatDong(int stt) const
{
    String tgDau = soTacGia > 0 ? dsMaTacGia[0] : String("");
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(MaBaiBao, DO_RONG[1])
         << " | " << DinhDang::canTrai(TenBaiBao, DO_RONG[2])
         << " | " << DinhDang::canTrai(MaTapChi, DO_RONG[3])
         << " | " << DinhDang::canPhai(soxuatban, DO_RONG[4])
         << " | " << DinhDang::canPhai(tapxuatban, DO_RONG[5])
         << " | " << DinhDang::canPhai(namxuatban, DO_RONG[6])
         << " | " << DinhDang::canTrai(tgDau, DO_RONG[7]) << " |\n";
    for (int i = 1; i < soTacGia; i++) {
        cout << "| " << DinhDang::canTrai("", DO_RONG[0])
             << " | " << DinhDang::canTrai("", DO_RONG[1])
             << " | " << DinhDang::canTrai("", DO_RONG[2])
             << " | " << DinhDang::canTrai("", DO_RONG[3])
             << " | " << DinhDang::canTrai("", DO_RONG[4])
             << " | " << DinhDang::canTrai("", DO_RONG[5])
             << " | " << DinhDang::canTrai("", DO_RONG[6])
             << " | " << DinhDang::canTrai(dsMaTacGia[i], DO_RONG[7]) << " |\n";
    }
    cout << DinhDang::duongKe(DO_RONG, 8);
}

String BaiBaoKH::getID() const { return MaBaiBao; }

String BaiBaoKH::toDong() const
{
    String kq = MaBaiBao + "|" + TenBaiBao + "|" + MaTapChi + "|" +
                String::fromInt(soxuatban) + "|" + String::fromInt(tapxuatban) + "|" +
                String::fromInt(namxuatban) + "|" + String::fromInt(soTacGia);
    for (int i = 0; i < soTacGia; i++) kq = kq + "|" + dsMaTacGia[i];
    return kq;
}

BaiBaoKH* BaiBaoKH::taoNut(const BaiBaoKH& bb)
{
    BaiBaoKH* p = new BaiBaoKH(bb);
    p->next = nullptr;
    return p;
}

void BaiBaoKH::kiemTra(const BaiBaoKH& bb)
{
    if (bb.MaBaiBao.empty()) throw LoiNgoaiLe("Ma bai bao khong duoc de trong");
    if (timID(bb.MaBaiBao)) {
        throw LoiNgoaiLe(String("Ma bai bao '") + bb.MaBaiBao + "' da ton tai");
    }
    if (bb.soTacGia < 1) throw LoiNgoaiLe("Bai bao phai co it nhat mot tac gia");
    if (bb.MaTapChi.empty()) throw LoiNgoaiLe("Bai bao chua co ma tap chi");
}

void BaiBaoKH::goBo(BaiBaoKH* target)
{
    if (!target) throw LoiNgoaiLe("Khong tim thay bai bao can xoa");
    if (target == head) {
        head = head->next;
        if (!head) tail = nullptr;
    } else {
        BaiBaoKH* cur = head;
        while (cur && cur->next != target) cur = cur->next;
        if (!cur) throw LoiNgoaiLe("Danh sach bai bao bi loi lien ket");
        cur->next = target->next;
        if (target == tail) tail = cur;
    }
    delete target;
    size--;
}

void BaiBaoKH::chenSau(BaiBaoKH* cur, const BaiBaoKH& bb)
{
    BaiBaoKH* p = taoNut(bb);
    p->next = cur->next;
    cur->next = p;
    size++;
}

int BaiBaoKH::getSize() { return size; }
bool BaiBaoKH::isEmpty() { return head == nullptr; }
BaiBaoKH* BaiBaoKH::getHead() { return head; }
BaiBaoKH* BaiBaoKH::getTail() { return tail; }

BaiBaoKH* BaiBaoKH::timID(const String& maBaiBao)
{
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->MaBaiBao.equalsIgnoreCase(maBaiBao)) return p;
    }
    return nullptr;
}

void BaiBaoKH::clear()
{
    while (head) {
        BaiBaoKH* t = head;
        head = head->next;
        delete t;
    }
    tail = nullptr;
    size = 0;
}

void BaiBaoKH::addfirst(const BaiBaoKH& bb)
{
    kiemTra(bb);
    BaiBaoKH* p = taoNut(bb);
    p->next = head;
    head = p;
    if (!tail) tail = p;
    size++;
}

void BaiBaoKH::addlast(const BaiBaoKH& bb)
{
    kiemTra(bb);
    BaiBaoKH* p = taoNut(bb);
    if (!head) head = tail = p;
    else { tail->next = p; tail = p; }
    size++;
}

void BaiBaoKH::add(int k, const BaiBaoKH& bb)
{
    if (k < 1 || k > size + 1) {
        throw LoiNgoaiLe(String("Vi tri chen khong hop le (1..") + String::fromInt(size + 1) + ")");
    }
    if (k == 1) { addfirst(bb); return; }
    if (k == size + 1) { addlast(bb); return; }
    kiemTra(bb);
    BaiBaoKH* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->next;
    chenSau(cur, bb);
}

void BaiBaoKH::removefirst()
{
    if (!head) throw LoiNgoaiLe("Danh sach bai bao rong");
    goBo(head);
}

void BaiBaoKH::removelast()
{
    if (!head) throw LoiNgoaiLe("Danh sach bai bao rong");
    goBo(tail);
}

void BaiBaoKH::remove(int k)
{
    if (k < 1 || k > size) {
        throw LoiNgoaiLe(String("Vi tri xoa khong hop le (1..") + String::fromInt(size) + ")");
    }
    BaiBaoKH* cur = head;
    for (int i = 1; i < k; i++) cur = cur->next;
    goBo(cur);
}

void BaiBaoKH::removeID(const String& maBaiBao)
{
    BaiBaoKH* target = timID(maBaiBao);
    if (!target) throw LoiNgoaiLe(String("Khong tim thay bai bao co ma '") + maBaiBao + "'");
    goBo(target);
}

void BaiBaoKH::editID(const String& maBaiBao)
{
    BaiBaoKH* p = timID(maBaiBao);
    if (!p) throw LoiNgoaiLe(String("Khong tim thay bai bao co ma '") + maBaiBao + "'");
    p->Suathongtin();
}

void BaiBaoKH::printHeader()
{
    String line = DinhDang::duongKe(DO_RONG, 8);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma BB", DO_RONG[1])
         << " | " << DinhDang::canTrai("Ten bai bao", DO_RONG[2])
         << " | " << DinhDang::canTrai("Ma TC", DO_RONG[3])
         << " | " << DinhDang::canTrai("So", DO_RONG[4])
         << " | " << DinhDang::canTrai("Tap", DO_RONG[5])
         << " | " << DinhDang::canTrai("Nam", DO_RONG[6])
         << " | " << DinhDang::canTrai("Ma tac gia", DO_RONG[7]) << " |\n"
         << line;
}

void BaiBaoKH::printFooter()
{
}

void BaiBaoKH::print()
{
    if (!head) { cout << "Danh sach bai bao rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
