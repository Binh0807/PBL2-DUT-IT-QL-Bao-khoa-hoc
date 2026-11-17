#include "BaiBaoKH.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

BaiBaoKH* BaiBaoKH::head = nullptr;
BaiBaoKH* BaiBaoKH::tail = nullptr;
int BaiBaoKH::size = 0;

static const int DO_RONG[8] = { 3, 5, 8, 25, 5, 19, 4, 24 };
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
    : ThucThe(), TenBaiBao(""), namxuatban(0),
      dsMaTacGia(nullptr), dsVaiTro(nullptr), soTacGia(0), next(nullptr) {}

BaiBaoKH::BaiBaoKH(String maBaiBao, String tenBaiBao, int namXB,
                   const String* dsMaTG, const String* dsVT, int soLuongTacGia)
    : ThucThe(), namxuatban(0),
      dsMaTacGia(nullptr), dsVaiTro(nullptr), soTacGia(0), next(nullptr)
{
    setMaBaiBao(maBaiBao);
    setTenBaiBao(tenBaiBao);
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
int BaiBaoKH::getNamxuatban() const { return namxuatban; }
int BaiBaoKH::getSoTacGia() const { return soTacGia; }
BaiBaoKH* BaiBaoKH::getNext() const { return next; }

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

void BaiBaoKH::setNamxuatban(int namXB)
{
    if (namXB != 0 && (namXB < 1900 || namXB > 2100)) {
        throw LoiNgoaiLe("Nam xuat ban phai nam trong khoang 1900..2100 (hoac 0 neu chua ro)");
    }
    namxuatban = namXB;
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
    String vt = NhapLieu::docDong("Vai tro moi (Enter = Dong tac gia, nhap 0 de huy): ", true, true).trim();
    if (vt.empty()) vt = "Dong tac gia";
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

void BaiBaoKH::nhapThongTinChung(const String& maSanCo)
{
    if (!maSanCo.empty()) {
        setMaBaiBao(maSanCo);
    } else {
        while (true) {
            String ma = NhapLieu::docMa("Nhap ma bai bao (chi nhap so hoac ma, VD: 001 -> BB001, nhap 0 de thoat): ", "BB", true);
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
    }
    setTenBaiBao(NhapLieu::docDong("Nhap ten bai bao (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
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

BaiBaoKH* BaiBaoKH::taoBaiBaoTuBanPhim()
{
    String ma;
    while (true) {
        ma = NhapLieu::docMa("Nhap ma bai bao (chi nhap so hoac ma, VD: 001 -> BB001, nhap 0 de thoat): ", "BB", true);
        if (ma.hasChar(' ')) {
            NhapLieu::hoiNhapLaiHayThoat("Ma bai bao khong duoc chua khoang trang");
            continue;
        }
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
    cout << DinhDang::MAU_CYAN << "-> Chon loai bai bao:\n" << DinhDang::MAU_RESET
         << "   1. Bai bao Tap chi (co Ma tap chi, So xuat ban, Tap xuat ban)\n"
         << "   2. Bai bao Hoi nghi (co Ten hoi nghi, Dia diem, Hang CORE)\n";
    int loai = NhapLieu::docSo("   Chon (0 de thoat, 1..2): ", 0, 2);
    if (loai == 0) throw LoiNgoaiLe::taoHuy();

    if (loai == 1) {
        BaiBaoTapChi* bb = new BaiBaoTapChi();
        try {
            bb->nhapThongTinChung(ma);
            bb->nhapDacThuTapChi();
            bb->canhBaoThieuThongTin();
            return bb;
        } catch (...) {
            delete bb;
            throw;
        }
    } else {
        BaiBaoHoiNghi* bb = new BaiBaoHoiNghi();
        try {
            bb->nhapThongTinChung(ma);
            bb->nhapDacThuHoiNghi();
            bb->canhBaoThieuThongTin();
            return bb;
        } catch (...) {
            delete bb;
            throw;
        }
    }
}

static String dinhDangTacGiaDong(const String& maTG)
{
    const TacGia* tg = TacGia::timID(maTG);
    return maTG + ": " + ((tg && !tg->getHoTen().empty()) ? tg->getHoTen() : String("(khong ro)"));
}

void BaiBaoKH::xuatDong(int stt) const
{
    bool laHN = getLoaiBaiBao().equalsIgnoreCase("HOINGHI");
    String loaiHienThi = laHN ? String("HOI NGHI") : String("TAP CHI");
    String maTC = getMaTapChi().empty() ? String("---") : getMaTapChi();
    String noiCB = getNoiCongBoTomTat();
    String namStr = namxuatban > 0 ? String::fromInt(namxuatban) : String("-");
    String tgDau = soTacGia > 0 ? dinhDangTacGiaDong(dsMaTacGia[0]) : String("(chua co)");

    cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canTrai(MaDinhDanh, DO_RONG[1])
         << DinhDang::MAU_CYAN << " | " << (laHN ? DinhDang::MAU_TIM : DinhDang::MAU_VANG) << DinhDang::canTrai(loaiHienThi, DO_RONG[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(TenBaiBao.empty() ? String("-") : TenBaiBao, DO_RONG[3])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(maTC, DO_RONG[4])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(noiCB, DO_RONG[5])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(namStr, DO_RONG[6])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(tgDau, DO_RONG[7])
         << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
    for (int i = 1; i < soTacGia; i++) {
        cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[0])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[1])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[2])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[3])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[4])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[5])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG[6])
             << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(dinhDangTacGiaDong(dsMaTacGia[i]), DO_RONG[7])
             << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
    }
    cout << DinhDang::MAU_XAM << DinhDang::duongKe(DO_RONG, 8) << DinhDang::MAU_RESET;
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
            cout << "  " << stt << ". [" << DinhDang::MAU_XANH_LA << p->MaDinhDanh << DinhDang::MAU_RESET
                 << "] (" << p->getLoaiBaiBao() << ") "
                 << (p->TenBaiBao.empty() ? String("(chua ro ten)") : p->TenBaiBao)
                 << " (" << p->getNoiCongBoTomTat() << ", "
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
        if (p->getMaTapChi().equalsIgnoreCase(maTC)) dem++;
    }
    return dem;
}

String BaiBaoKH::danhSachMaBaiBaoCuaTapChi(const String& maTC)
{
    String kq = "";
    for (BaiBaoKH* p = head; p; p = p->next) {
        if (p->getMaTapChi().equalsIgnoreCase(maTC)) {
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
        if (p->getMaTapChi().equalsIgnoreCase(maTC)) {
            ++stt;
            cout << "  " << stt << ". [" << DinhDang::MAU_XANH_LA << p->MaDinhDanh << DinhDang::MAU_RESET << "] "
                 << (p->TenBaiBao.empty() ? String("(chua ro ten)") : p->TenBaiBao)
                 << " (So: " << p->getSoxuatban() << ", Tap: " << p->getTapxuatban()
                 << ", Nam: " << p->namxuatban
                 << " | Tac gia: " << p->getDanhSachMaTacGia() << ")\n";
        }
    }
}

BaiBaoKH* BaiBaoKH::taoNut(const BaiBaoKH& bb)
{
    BaiBaoKH* p = bb.clone();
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
    BaiBaoKH* moi = taoNut(bb);
    moi->next = p->next;
    if (p == head) {
        head = moi;
    } else {
        BaiBaoKH* prev = head;
        while (prev && prev->next != p) prev = prev->next;
        if (prev) prev->next = moi;
    }
    if (p == tail) tail = moi;
    delete p;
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
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma BB", DO_RONG[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Loai BB", DO_RONG[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ten bai bao", DO_RONG[3]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma TC", DO_RONG[4]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Noi cong bo", DO_RONG[5]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Nam", DO_RONG[6]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Tac gia [Ma: Ten]", DO_RONG[7]) << DinhDang::MAU_CYAN << " |\n"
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
