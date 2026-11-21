#include "BaiBaoKH.h"
#include "TienIch.h"

// ======================== BaiBaoKH ========================

BaiBaoKH* BaiBaoKH::head = nullptr;
BaiBaoKH* BaiBaoKH::tail = nullptr;
int BaiBaoKH::size = 0;

static const int DO_RONG_BB[10] = { 3, 5, 20, 5, 16, 8, 4, 3, 4, 20 };
static const int DO_RONG_TG_BB[8] = { 3, 5, 16, 6, 15, 15, 14, 22 };

void BaiBaoKH::giaiPhong()
{
    delete[] dsMaTacGia;
    delete[] dsVaiTro;
    dsMaTacGia = nullptr;
    dsVaiTro = nullptr;
    soTacGia = 0;
}

void BaiBaoKH::sao(const BaiBaoKH& other)
{
    MaDinhDanh = other.MaDinhDanh;
    TenBaiBao = other.TenBaiBao;
    maTapChi = other.maTapChi;
    soxuatban = other.soxuatban;
    tapxuatban = other.tapxuatban;
    namxuatban = other.namxuatban;
    if (other.soTacGia > 0) {
        size_t n = static_cast<size_t>(other.soTacGia);
        dsMaTacGia = new String[n];
        dsVaiTro = new String[n];
        for (int i = 0; i < other.soTacGia; i++) {
            dsMaTacGia[i] = other.dsMaTacGia[i];
            dsVaiTro[i] = other.dsVaiTro[i];
        }
    } else {
        dsMaTacGia = nullptr;
        dsVaiTro = nullptr;
    }
    soTacGia = other.soTacGia;
}

BaiBaoKH::BaiBaoKH()
    : ThucThe(), TenBaiBao(""), maTapChi(""), soxuatban(0), tapxuatban(0), namxuatban(0),
      dsMaTacGia(nullptr), dsVaiTro(nullptr), soTacGia(0), next(nullptr) {}

BaiBaoKH::BaiBaoKH(String maBaiBao, String tenBaiBao, const String& maTC,
                   int soXB, int tapXB, int namXB,
                   const String* dsMaTG, const String* dsVT, int soLuongTacGia)
    : ThucThe(), maTapChi(""), soxuatban(0), tapxuatban(0), namxuatban(0),
      dsMaTacGia(nullptr), dsVaiTro(nullptr), soTacGia(0), next(nullptr)
{
    setMaBaiBao(maBaiBao);
    setTenBaiBao(tenBaiBao);
    setMaTapChi(maTC);
    setSoxuatban(soXB);
    setTapxuatban(tapXB);
    setNamxuatban(namXB);
    if (dsMaTG && soLuongTacGia > 0) {
        for (int i = 0; i < soLuongTacGia; i++) {
            if (dsMaTG[i].empty()) continue;
            String vt = (dsVT && !dsVT[i].empty()) ? dsVT[i] : String("Dong tac gia");
            addTacGia(dsMaTG[i], vt);
        }
    }
}

BaiBaoKH::BaiBaoKH(const BaiBaoKH& other)
    : ThucThe(other), dsMaTacGia(nullptr), dsVaiTro(nullptr), soTacGia(0), next(nullptr)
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

String BaiBaoKH::getMaBaiBao() const { return MaDinhDanh; }
String BaiBaoKH::getTenBaiBao() const { return TenBaiBao; }
String BaiBaoKH::getMaTapChi() const { return maTapChi; }
int BaiBaoKH::getSoxuatban() const { return soxuatban; }
int BaiBaoKH::getTapxuatban() const { return tapxuatban; }
int BaiBaoKH::getNamxuatban() const { return namxuatban; }
int BaiBaoKH::getSoTacGia() const { return soTacGia; }
BaiBaoKH* BaiBaoKH::getNext() const { return next; }

const TapChi* BaiBaoKH::getTapChi() const
{
    return TapChi::timID(maTapChi);
}

String BaiBaoKH::getTenTapChiTomTat() const
{
    const TapChi* tc = getTapChi();
    if (tc && !tc->getTenTapChi().empty()) return tc->getTenTapChi();
    return maTapChi.empty() ? String("(chua cap nhat)") : maTapChi;
}

const String& BaiBaoKH::getMaTacGia(int i) const
{
    if (i < 0 || i >= soTacGia) throw LoiNgoaiLe("Chi so tac gia nam ngoai pham vi");
    return dsMaTacGia[i];
}

const String& BaiBaoKH::getVaiTro(int i) const
{
    if (i < 0 || i >= soTacGia) throw LoiNgoaiLe("Chi so tac gia nam ngoai pham vi");
    return dsVaiTro[i];
}

const TacGia* BaiBaoKH::getTacGia(int i) const
{
    if (i < 0 || i >= soTacGia) return nullptr;
    return TacGia::timID(dsMaTacGia[i]);
}

bool BaiBaoKH::coTacGia(const String& maTacGia) const
{
    for (int i = 0; i < soTacGia; i++)
        if (dsMaTacGia[i].equalsIgnoreCase(maTacGia)) return true;
    return false;
}

String BaiBaoKH::getVaiTroCuaTacGia(const String& maTacGia) const
{
    for (int i = 0; i < soTacGia; i++)
        if (dsMaTacGia[i].equalsIgnoreCase(maTacGia)) return dsVaiTro[i];
    return "";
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

String BaiBaoKH::getDanhSachTenTacGia() const
{
    String kq = "";
    for (int i = 0; i < soTacGia; i++) {
        if (i > 0) kq = kq + ", ";
        const TacGia* tg = TacGia::timID(dsMaTacGia[i]);
        kq = kq + (tg && !tg->getHoTen().empty() ? tg->getHoTen() : dsMaTacGia[i]);
    }
    return kq;
}

String BaiBaoKH::getChuoiTacGiaGhiFile() const
{
    String kq = "";
    for (int i = 0; i < soTacGia; i++) {
        if (i > 0) kq = kq + ", ";
        kq = kq + dsMaTacGia[i] + ":" + dsVaiTro[i];
    }
    return kq;
}

void BaiBaoKH::setMaBaiBao(const String& maBaiBao)
{
    if (maBaiBao.empty()) throw LoiNgoaiLe("Ma bai bao khong duoc de trong");
    if (maBaiBao.hasChar(' ')) throw LoiNgoaiLe("Ma bai bao khong duoc chua khoang trang");
    setID(maBaiBao);
}

void BaiBaoKH::setTenBaiBao(const String& tenBaiBao) { TenBaiBao = tenBaiBao; }
void BaiBaoKH::setMaTapChi(const String& maTC) { maTapChi = maTC; }

void BaiBaoKH::setSoxuatban(int soXB)
{
    if (soXB < 0) throw LoiNgoaiLe("So xuat ban khong duoc am");
    soxuatban = soXB;
}

void BaiBaoKH::setTapxuatban(int tapXB)
{
    if (tapXB < 0) throw LoiNgoaiLe("Tap xuat ban khong duoc am");
    tapxuatban = tapXB;
}

void BaiBaoKH::setNamxuatban(int namXB)
{
    if (namXB != 0 && (namXB < 1900 || namXB > 2100)) {
        throw LoiNgoaiLe("Nam xuat ban phai nam trong khoang 1900..2100 (hoac 0 neu chua ro)");
    }
    namxuatban = namXB;
}

String BaiBaoKH::danhSachTruongThieu() const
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

bool BaiBaoKH::coThieuThongTin() const
{
    return !danhSachTruongThieu().empty();
}

void BaiBaoKH::canhBaoThieuThongTin() const
{
    String thieu = danhSachTruongThieu();
    if (!thieu.empty()) {
        DinhDang::inCanhBao(String("Bai bao '") + MaDinhDanh + "' con thieu thong tin: " +
                            thieu + ". Ban co the bo sung day du khi can!");
    }
}

void BaiBaoKH::addTacGia(const String& maTG, const String& vaiTro)
{
    if (maTG.empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    String vt = vaiTro.empty() ? String("Dong tac gia") : vaiTro;
    if (coTacGia(maTG)) throw LoiNgoaiLe(String("Tac gia '") + maTG + "' da co trong bai bao");
    size_t n = static_cast<size_t>(soTacGia + 1);
    String* maMoi = new String[n];
    String* vtMoi = new String[n];
    for (int i = 0; i < soTacGia; i++) {
        maMoi[i] = dsMaTacGia[i];
        vtMoi[i] = dsVaiTro[i];
    }
    maMoi[soTacGia] = maTG;
    vtMoi[soTacGia] = vt;
    delete[] dsMaTacGia;
    delete[] dsVaiTro;
    dsMaTacGia = maMoi;
    dsVaiTro = vtMoi;
    soTacGia++;
}

void BaiBaoKH::themTacGia(const String& maTG, const String& vaiTro)
{
    addTacGia(maTG, vaiTro);
}

void BaiBaoKH::ghiDeVaiTroTacGia(const String& maTG, const String& vaiTro)
{
    String vt = vaiTro.empty() ? String("Dong tac gia") : vaiTro;
    for (int i = 0; i < soTacGia; i++) {
        if (dsMaTacGia[i].equalsIgnoreCase(maTG)) {
            dsVaiTro[i] = vt;
            return;
        }
    }
    addTacGia(maTG, vt);
}

void BaiBaoKH::removeTacGia(const String& maTacGia)
{
    int vt = -1;
    for (int i = 0; i < soTacGia; i++)
        if (dsMaTacGia[i].equalsIgnoreCase(maTacGia)) { vt = i; break; }
    if (vt < 0) throw LoiNgoaiLe(String("Bai bao khong co tac gia '") + maTacGia + "'");
    if (soTacGia <= 1) throw LoiNgoaiLe("Bai bao phai con it nhat mot tac gia");
    size_t n = static_cast<size_t>(soTacGia - 1);
    String* maMoi = new String[n];
    String* vtMoi = new String[n];
    for (int i = 0, j = 0; i < soTacGia; i++) {
        if (i != vt) {
            maMoi[j] = dsMaTacGia[i];
            vtMoi[j] = dsVaiTro[i];
            j++;
        }
    }
    delete[] dsMaTacGia;
    delete[] dsVaiTro;
    dsMaTacGia = maMoi;
    dsVaiTro = vtMoi;
    soTacGia--;
}

void BaiBaoKH::suaVaiTroTacGia(const String& maTacGia)
{
    cout << DinhDang::MAU_CYAN << "Vai tro hien tai cua '" << maTacGia << "': " << DinhDang::MAU_RESET
         << getVaiTroCuaTacGia(maTacGia) << "\n";
    String vt = NhapLieu::docDong("Vai tro moi (Enter de giu nguyen, nhap 0 de huy): ", true, true).trim();
    if (vt.empty()) {
        DinhDang::inThongTin("-> Giu nguyen vai tro cu.");
        return;
    }
    if (NhapLieu::xacNhan(String("Xac nhan doi vai tro cua tac gia '") + maTacGia + "'?")) {
        ghiDeVaiTroTacGia(maTacGia, vt);
        DinhDang::inThanhCong(String("Da cap nhat vai tro cho tac gia '") + maTacGia + "'.");
    }
}

void BaiBaoKH::nhapMotTacGia(bool xacNhanTruocKhiLuu)
{
    String maTG;
    bool ghiDe = false;
    while (true) {
        maTG = NhapLieu::docMa("Nhap ma tac gia (chi nhap so hoac ma, VD: 01 -> TG01, nhap 0 de thoat): ", "TG", true);
        if (coTacGia(maTG)) {
            DinhDang::inCanhBao(String("Ma tac gia '") + maTG + "' da co trong bai bao nay (Vai tro: " +
                                getVaiTroCuaTacGia(maTG) + ")!");
            cout << "-> Ban muon: 1. Cap nhat lai vai tro   2. Nhap lai ma tac gia   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) { ghiDe = true; break; }
            continue;
        }

        TacGia* tgTonTai = TacGia::timID(maTG);
        if (tgTonTai) {
            maTG = tgTonTai->getMaTacGia();
            DinhDang::inThanhCong(String("Da lien ket tac gia: [") + maTG + "] " + tgTonTai->getHoTen() +
                                  " (" + tgTonTai->getHocVi() + ")");
            break;
        }

        DinhDang::inCanhBao(String("Ma tac gia '") + maTG + "' chua co trong danh sach TacGia!");
        cout << "-> Ban muon: 1. Tao tac gia moi voi ma '" << maTG << "' ngay   2. Nhap lai ma   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            TacGia tgMoi;
            tgMoi.nhapThongTinVoiMa(maTG);
            TacGia::addLast(tgMoi);
            DinhDang::inThanhCong(String("Da them tac gia '") + maTG + "' vao danh sach TacGia.");
            break;
        }
    }

    String vaiTro = NhapLieu::docDong("Nhap vai tro trong bai bao (Enter = Dong tac gia, nhap 0 de thoat): ", true, true).trim();
    if (vaiTro.empty()) vaiTro = "Dong tac gia";
    if (xacNhanTruocKhiLuu) {
        String cauHoi = ghiDe ? (String("Xac nhan cap nhat vai tro cho tac gia '") + maTG + "'?")
                              : (String("Xac nhan them tac gia '") + maTG + "' vao bai bao?");
        if (!NhapLieu::xacNhan(cauHoi)) {
            DinhDang::inCanhBao("Da huy thao tac.");
            return;
        }
    }
    if (ghiDe) ghiDeVaiTroTacGia(maTG, vaiTro);
    else addTacGia(maTG, vaiTro);
}

String BaiBaoKH::chonHoacTaoMaTapChi(const String& loiNhac)
{
    TapChi::inTomTatMa();
    while (true) {
        String maRaw = NhapLieu::docDong(String(DinhDang::MAU_CYAN) + loiNhac + DinhDang::MAU_RESET, true, true).trim();
        if (maRaw.empty()) return "";
        String maTC = DinhDang::chuanHoaMa(maRaw, "TC");
        if (maTC != maRaw) {
            cout << DinhDang::MAU_XAM << "   -> Da chuan hoa ma: " << maTC << DinhDang::MAU_RESET << "\n";
        }
        TapChi* tc = TapChi::timID(maTC);
        if (tc) {
            DinhDang::inThanhCong(String("Da chon tap chi: [") + tc->getMaTapChi() + "] " + tc->getTenTapChi() +
                                  " (" + tc->getLoaiTapChi() + ")");
            return tc->getMaTapChi();
        }
        DinhDang::inCanhBao(String("Ma tap chi '") + maTC + "' chua co trong danh sach TapChi!");
        cout << "-> Ban muon: 1. Tao tap chi moi voi ma '" << maTC << "' ngay   2. Nhap lai ma   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            TapChi tcMoi;
            tcMoi.nhapThongTinVoiMa(maTC);
            TapChi::addLast(tcMoi);
            DinhDang::inThanhCong(String("Da them tap chi '") + maTC + "' vao danh sach TapChi.");
            return maTC;
        }
    }
}

void BaiBaoKH::inDanhSachTacGiaChiTiet() const
{
    cout << DinhDang::MAU_VANG << "--- DANH SACH TAC GIA (" << soTacGia << " nguoi) ---" << DinhDang::MAU_RESET << "\n";
    if (soTacGia == 0) {
        DinhDang::inCanhBao("  (Bai bao chua co tac gia nao)");
        return;
    }
    String line = DinhDang::duongKe(DO_RONG_TG_BB, 8);
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG_TG_BB[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma TG", DO_RONG_TG_BB[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ho ten", DO_RONG_TG_BB[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Hoc vi", DO_RONG_TG_BB[3]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Vai tro", DO_RONG_TG_BB[4]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Linh vuc", DO_RONG_TG_BB[5]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Don vi", DO_RONG_TG_BB[6]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Lien he", DO_RONG_TG_BB[7]) << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;

    for (int i = 0; i < soTacGia; i++) {
        const TacGia* tg = getTacGia(i);
        String hoTen = tg ? (tg->getHoTen().empty() ? String("-") : tg->getHoTen()) : String("(Chua co ho so)");
        String hocVi = tg ? (tg->getHocVi().empty() ? String("-") : tg->getHocVi()) : String("-");
        String linhVuc = tg ? (tg->getLinhVuc().empty() ? String("-") : tg->getLinhVuc()) : String("-");
        String donVi = (tg && tg->coDonVi()) ? tg->getDonVi() : String("-");
        String lienHe = tg ? tg->getLienHeTomTat() : String("-");
        cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai(String::fromInt(i + 1), DO_RONG_TG_BB[0])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canTrai(dsMaTacGia[i], DO_RONG_TG_BB[1])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(hoTen, DO_RONG_TG_BB[2])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(hocVi, DO_RONG_TG_BB[3])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(dsVaiTro[i], DO_RONG_TG_BB[4])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(linhVuc, DO_RONG_TG_BB[5])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(donVi, DO_RONG_TG_BB[6])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(lienHe, DO_RONG_TG_BB[7])
             << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
    }
    cout << DinhDang::MAU_CYAN << line << DinhDang::MAU_RESET;
}

void BaiBaoKH::Nhapthongtin()
{
    int tgTruoc = TacGia::getSize();
    int tcTruoc = TapChi::getSize();
    try {
        while (true) {
            String ma = NhapLieu::docMa("Nhap ma bai bao (chi nhap so hoac ma, VD: 001 -> BB001, nhap 0 de thoat): ", "BB", true);
            if (ma.hasChar(' ')) {
                NhapLieu::hoiNhapLaiHayThoat("Ma bai bao khong duoc chua khoang trang");
                continue;
            }
            setMaBaiBao(ma);
            BaiBaoKH* cu = timID(ma);
            if (!cu) break;
            DinhDang::inCanhBao(String("Ma bai bao '") + ma + "' da ton tai trong danh sach:");
            cu->Xuatthongtin();
            cout << "-> Ban muon: 1. Ghi de bai bao cu   2. Nhap lai ma bai bao   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) {
                DinhDang::inThongTin(String("-> Se ghi de len bai bao '") + ma + "' sau khi nhap xong.");
                break;
            }
        }
        setTenBaiBao(NhapLieu::docDong("Nhap ten bai bao (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
        setMaTapChi(chonHoacTaoMaTapChi(
            "Nhap ma tap chi (chi nhap so hoac ma, VD: 01 -> TC01, Enter de bo qua, 0 de thoat): "));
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
        canhBaoThieuThongTin();
    } catch (...) {
        while (TacGia::getSize() > tgTruoc) TacGia::removelast();
        while (TapChi::getSize() > tcTruoc) TapChi::removelast();
        throw;
    }
}

void BaiBaoKH::Xuatthongtin() const
{
    cout << DinhDang::MAU_CYAN << "======================================================================" << DinhDang::MAU_RESET << "\n"
         << "Ma bai bao  : " << DinhDang::MAU_XANH_LA << MaDinhDanh << DinhDang::MAU_RESET << "\n"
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

void BaiBaoKH::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN BAI BAO HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
        DinhDang::inTieuDeMenu(String("SUA THONG TIN BAI BAO: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten bai bao",  " 6. Them tac gia vao bai bao");
        DinhDang::inDong2Cot(" 2. Sua so xuat ban",  " 7. Go bo tac gia khoi bai bao");
        DinhDang::inDong2Cot(" 3. Sua tap xuat ban", " 8. Sua vai tro cua tac gia");
        DinhDang::inDong2Cot(" 4. Sua nam xuat ban", " 9. Sua thong tin Tap chi cua BB");
        DinhDang::inDong2Cot(" 5. Doi ma tap chi",   " 0. Hoan tat chinh sua");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..9): ", 0, 9);
        if (c == 0) break;
        try {
            switch (c) {
                case 1: {
                    cout << DinhDang::MAU_CYAN << "Ten bai bao hien tai: " << DinhDang::MAU_RESET
                         << (TenBaiBao.empty() ? String("(chua cap nhat)") : TenBaiBao) << "\n";
                    String v = NhapLieu::docDong("Ten bai bao moi (Enter de giu nguyen, nhap 0 de huy): ", true, true).trim();
                    if (v.empty()) DinhDang::inThongTin("-> Giu nguyen ten bai bao cu.");
                    else if (NhapLieu::xacNhan("Xac nhan doi ten bai bao?")) setTenBaiBao(v);
                    break;
                }
                case 2: {
                    cout << DinhDang::MAU_CYAN << "So xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (soxuatban > 0 ? String::fromInt(soxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("So xuat ban moi (>= 1, Enter de giu nguyen): ", 1, 100000, -1);
                    if (v < 0) DinhDang::inThongTin("-> Giu nguyen so xuat ban cu.");
                    else if (NhapLieu::xacNhan("Xac nhan doi so xuat ban?")) setSoxuatban(v);
                    break;
                }
                case 3: {
                    cout << DinhDang::MAU_CYAN << "Tap xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (tapxuatban > 0 ? String::fromInt(tapxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("Tap xuat ban moi (>= 1, Enter de giu nguyen): ", 1, 100000, -1);
                    if (v < 0) DinhDang::inThongTin("-> Giu nguyen tap xuat ban cu.");
                    else if (NhapLieu::xacNhan("Xac nhan doi tap xuat ban?")) setTapxuatban(v);
                    break;
                }
                case 4: {
                    cout << DinhDang::MAU_CYAN << "Nam xuat ban hien tai: " << DinhDang::MAU_RESET
                         << (namxuatban > 0 ? String::fromInt(namxuatban) : String("(chua cap nhat)")) << "\n";
                    int v = NhapLieu::docSoTuyChon("Nam xuat ban moi (1900..2100, Enter de giu nguyen): ", 1900, 2100, -1);
                    if (v < 0) DinhDang::inThongTin("-> Giu nguyen nam xuat ban cu.");
                    else if (NhapLieu::xacNhan("Xac nhan doi nam xuat ban?")) setNamxuatban(v);
                    break;
                }
                case 5: {
                    cout << DinhDang::MAU_CYAN << "Tap chi hien tai: " << DinhDang::MAU_RESET
                         << (maTapChi.empty() ? String("(chua gan)") : maTapChi) << " - " << getTenTapChiTomTat() << "\n";
                    int tcTruoc = TapChi::getSize();
                    try {
                        String maMoi = chonHoacTaoMaTapChi(
                            "Nhap ma tap chi moi (VD: 01 -> TC01, Enter de giu nguyen, 0 de huy): ");
                        if (maMoi.empty()) {
                            DinhDang::inThongTin("-> Giu nguyen tap chi cu.");
                        } else if (NhapLieu::xacNhan(String("Xac nhan doi sang tap chi '") + maMoi + "'?")) {
                            setMaTapChi(maMoi);
                        } else {
                            while (TapChi::getSize() > tcTruoc) TapChi::removelast();
                        }
                    } catch (...) {
                        while (TapChi::getSize() > tcTruoc) TapChi::removelast();
                        throw;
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
                case 9: {
                    TapChi* tc = maTapChi.empty() ? nullptr : TapChi::timID(maTapChi);
                    if (!tc) {
                        DinhDang::inCanhBao(String("Tap chi '") + maTapChi + "' chua co ho so chi tiet trong danh muc TapChi!");
                        break;
                    }
                    tc->Suathongtin();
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

String BaiBaoKH::toDong() const
{
    String kq = String("Ma bai bao: ") + MaDinhDanh;
    if (!TenBaiBao.empty()) kq = kq + "\nTen bai bao: " + TenBaiBao;
    if (!maTapChi.empty()) kq = kq + "\nMa tap chi: " + maTapChi;
    if (soxuatban > 0) kq = kq + "\nSo xuat ban: " + String::fromInt(soxuatban);
    if (tapxuatban > 0) kq = kq + "\nTap xuat ban: " + String::fromInt(tapxuatban);
    if (namxuatban > 0) kq = kq + "\nNam xuat ban: " + String::fromInt(namxuatban);
    if (soTacGia > 0) kq = kq + "\nTac gia: " + getChuoiTacGiaGhiFile();
    return kq;
}

static String dinhDangTacGiaDong(const String& maTG)
{
    const TacGia* tg = TacGia::timID(maTG);
    return maTG + ": " + ((tg && !tg->getHoTen().empty()) ? tg->getHoTen() : String("(khong ro)"));
}

void BaiBaoKH::xuatDong(int stt) const
{
    const TapChi* tc = getTapChi();
    String maTCStr = maTapChi.empty() ? String("-") : maTapChi;
    String tenTCStr = getTenTapChiTomTat();
    String loaiTCStr = (tc && !tc->getLoaiTapChi().empty()) ? tc->getLoaiTapChi() : String("-");
    String soStr = soxuatban > 0 ? String::fromInt(soxuatban) : String("-");
    String tapStr = tapxuatban > 0 ? String::fromInt(tapxuatban) : String("-");
    String namStr = namxuatban > 0 ? String::fromInt(namxuatban) : String("-");
    String tgDau = soTacGia > 0 ? dinhDangTacGiaDong(dsMaTacGia[0]) : String("(chua co)");

    cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai(String::fromInt(stt), DO_RONG_BB[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canTrai(MaDinhDanh, DO_RONG_BB[1])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(TenBaiBao.empty() ? String("-") : TenBaiBao, DO_RONG_BB[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(maTCStr, DO_RONG_BB[3])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(tenTCStr, DO_RONG_BB[4])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(loaiTCStr, DO_RONG_BB[5])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canPhai(soStr, DO_RONG_BB[6])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canPhai(tapStr, DO_RONG_BB[7])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canPhai(namStr, DO_RONG_BB[8])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(tgDau, DO_RONG_BB[9])
         << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
    for (int i = 1; i < soTacGia; i++) {
        cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[0])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[1])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[2])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[3])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[4])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[5])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[6])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[7])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_BB[8])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(dinhDangTacGiaDong(dsMaTacGia[i]), DO_RONG_BB[9])
             << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
    }
    cout << DinhDang::MAU_XAM << DinhDang::duongKe(DO_RONG_BB, 10) << DinhDang::MAU_RESET;
}

int BaiBaoKH::demBaiBaoCuaTacGia(const String& maTG)
{
    int dem = 0;
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->coTacGia(maTG)) dem++;
    }
    return dem;
}

String BaiBaoKH::danhSachMaBaiBaoCuaTacGia(const String& maTG)
{
    String kq = "";
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->coTacGia(maTG)) {
            if (!kq.empty()) kq = kq + ", ";
            kq = kq + p->MaDinhDanh;
        }
    }
    return kq;
}

void BaiBaoKH::inDanhSachBaiBaoCuaTacGia(const String& maTG)
{
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->coTacGia(maTG)) {
            ++stt;
            cout << "  " << stt << ". [" << DinhDang::MAU_XANH_LA << p->MaDinhDanh << DinhDang::MAU_RESET << "] "
                 << (p->TenBaiBao.empty() ? String("(chua ro ten)") : p->TenBaiBao)
                 << " (" << p->getTenTapChiTomTat() << ", "
                 << (p->namxuatban > 0 ? String::fromInt(p->namxuatban) : String("?"))
                 << " | Vai tro: " << p->getVaiTroCuaTacGia(maTG) << ")\n";
        }
    }
}

bool BaiBaoKH::coBaiBaoChiCoTacGia(const String& maTG, String& maBBLoi)
{
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->soTacGia == 1 && p->coTacGia(maTG)) {
            maBBLoi = p->MaDinhDanh;
            return true;
        }
    }
    return false;
}

void BaiBaoKH::goBoTacGiaKhoiTatCaBaiBao(const String& maTG)
{
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->coTacGia(maTG) && p->soTacGia > 1) {
            p->removeTacGia(maTG);
        }
    }
}

int BaiBaoKH::demBaiBaoCuaTapChi(const String& maTC)
{
    int dem = 0;
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->maTapChi.equalsIgnoreCase(maTC)) dem++;
    }
    return dem;
}

String BaiBaoKH::danhSachMaBaiBaoCuaTapChi(const String& maTC)
{
    String kq = "";
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->maTapChi.equalsIgnoreCase(maTC)) {
            if (!kq.empty()) kq = kq + ", ";
            kq = kq + p->MaDinhDanh;
        }
    }
    return kq;
}

void BaiBaoKH::inDanhSachBaiBaoCuaTapChi(const String& maTC)
{
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->maTapChi.equalsIgnoreCase(maTC)) {
            ++stt;
            cout << "  " << stt << ". [" << DinhDang::MAU_XANH_LA << p->MaDinhDanh << DinhDang::MAU_RESET << "] "
                 << (p->TenBaiBao.empty() ? String("(chua ro ten)") : p->TenBaiBao)
                 << " (So: " << p->soxuatban << ", Tap: " << p->tapxuatban
                 << ", Nam: " << p->namxuatban
                 << " | Tac gia: " << p->getDanhSachMaTacGia() << ")\n";
        }
    }
}

BaiBaoKH* BaiBaoKH::taoNut(const BaiBaoKH& bb)
{
    BaiBaoKH* p = new BaiBaoKH(bb);
    p->next = nullptr;
    return p;
}

void BaiBaoKH::kiemTra(const BaiBaoKH& bb)
{
    if (bb.MaDinhDanh.empty()) throw LoiNgoaiLe("Ma bai bao khong duoc de trong");
    if (timID(bb.MaDinhDanh)) {
        throw LoiNgoaiLe(String("Ma bai bao '") + bb.MaDinhDanh + "' da ton tai");
    }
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
        if (p->MaDinhDanh.equalsIgnoreCase(maBaiBao)) return p;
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

void BaiBaoKH::ghiDeHoacThem(const BaiBaoKH& bb)
{
    BaiBaoKH* p = timID(bb.MaDinhDanh);
    if (!p) {
        addlast(bb);
        return;
    }
    BaiBaoKH* nxt = p->next;
    *p = bb;
    p->next = nxt;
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
    String line = DinhDang::duongKe(DO_RONG_BB, 10);
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG_BB[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma BB", DO_RONG_BB[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ten bai bao", DO_RONG_BB[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma TC", DO_RONG_BB[3]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ten tap chi", DO_RONG_BB[4]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Loai TC", DO_RONG_BB[5]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(String("So"), DO_RONG_BB[6]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(String("Tap"), DO_RONG_BB[7]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(String("Nam"), DO_RONG_BB[8]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Tac gia [Ma: Ten]", DO_RONG_BB[9]) << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;
}

void BaiBaoKH::printFooter() {}

void BaiBaoKH::print()
{
    if (!head) { DinhDang::inCanhBao("Danh sach bai bao rong!"); return; }
    printHeader();
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}

// ======================== QuanLyBaiBao ========================

int QuanLyBaiBao::soLuong() { return BaiBaoKH::getSize(); }
bool QuanLyBaiBao::rong() { return BaiBaoKH::isEmpty(); }
BaiBaoKH* QuanLyBaiBao::dau() { return BaiBaoKH::getHead(); }
BaiBaoKH* QuanLyBaiBao::cuoi() { return BaiBaoKH::getTail(); }

BaiBaoKH* QuanLyBaiBao::timTheoMa(const String& maBaiBao) { return BaiBaoKH::timID(maBaiBao); }
void QuanLyBaiBao::themDau(const BaiBaoKH& bb) { BaiBaoKH::addfirst(bb); }
void QuanLyBaiBao::themCuoi(const BaiBaoKH& bb) { BaiBaoKH::addlast(bb); }
void QuanLyBaiBao::chenTaiViTri(int k, const BaiBaoKH& bb) { BaiBaoKH::add(k, bb); }
void QuanLyBaiBao::ghiDeHoacThem(const BaiBaoKH& bb) { BaiBaoKH::ghiDeHoacThem(bb); }

void QuanLyBaiBao::xoaDau() { BaiBaoKH::removefirst(); }
void QuanLyBaiBao::xoaCuoi() { BaiBaoKH::removelast(); }
void QuanLyBaiBao::xoaTaiViTri(int k) { BaiBaoKH::remove(k); }
void QuanLyBaiBao::xoaTheoMa(const String& maBaiBao) { BaiBaoKH::removeID(maBaiBao); }
void QuanLyBaiBao::suaTheoMa(const String& maBaiBao) { BaiBaoKH::editID(maBaiBao); }
void QuanLyBaiBao::xoaTatCa() { BaiBaoKH::clear(); }

void QuanLyBaiBao::inDanhSach() { BaiBaoKH::print(); }
