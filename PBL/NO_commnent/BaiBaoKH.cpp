#include "BaiBaoKH.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

BaiBaoKH* BaiBaoKH::head = nullptr;
BaiBaoKH* BaiBaoKH::tail = nullptr;
int BaiBaoKH::size = 0;

static const int DO_RONG[8] = { 3, 5, 8, 25, 5, 19, 4, 24 };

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
    if (!dsMaTG || soLuongTacGia < 1) throw LoiNgoaiLe("Bai bao phai co it nhat mot tac gia");
    for (int i = 0; i < soLuongTacGia; i++) {
        String vt = (dsVT && !dsVT[i].empty()) ? dsVT[i] : String("Dong tac gia");
        addTacGia(dsMaTG[i], vt);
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
        kq = kq + (tg ? tg->getHoTen() : dsMaTacGia[i]);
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

void BaiBaoKH::setTenBaiBao(const String& tenBaiBao)
{
    if (tenBaiBao.empty()) throw LoiNgoaiLe("Ten bai bao khong duoc de trong");
    TenBaiBao = tenBaiBao;
}

void BaiBaoKH::setNamxuatban(int namXB)
{
    if (namXB < 1900 || namXB > 2100) throw LoiNgoaiLe("Nam xuat ban phai nam trong khoang 1900..2100");
    namxuatban = namXB;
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
    String vt = NhapLieu::docDong("Vai tro moi (VD: Tac gia chinh, Tac gia lien he, Dong tac gia - nhap 0 de huy): ", false, true).trim();
    if (NhapLieu::xacNhan(String("Xac nhan doi vai tro cua tac gia '") + maTacGia + "'?")) {
        ghiDeVaiTroTacGia(maTacGia, vt);
        cout << "Da cap nhat vai tro cho tac gia '" << maTacGia << "'.\n";
    }
}

void BaiBaoKH::nhapMotTacGia(bool xacNhanTruocKhiLuu)
{
    String maTG;
    bool ghiDe = false;
    while (true) {
        maTG = NhapLieu::docDong("Nhap ma tac gia (VD: TG01, nhap 0 de thoat): ", false, true).trim();
        if (coTacGia(maTG)) {
            cout << "Canh bao: Ma tac gia '" << maTG << "' da co trong bai bao nay!\n"
                 << "-> Ban muon: 1. Cap nhat lai vai tro   2. Nhap lai ma tac gia   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) { ghiDe = true; break; }
            continue;
        }

        TacGia* tgTonTai = TacGia::timID(maTG);
        if (tgTonTai) {
            maTG = tgTonTai->getMaTacGia();
            cout << "-> Da lien ket tac gia: [" << maTG << "] " << tgTonTai->getHoTen()
                 << " (" << tgTonTai->getHocVi() << ")\n";
            break;
        }

        cout << "Canh bao: Ma tac gia '" << maTG << "' chua co trong danh sach TacGia!\n"
             << "-> Ban muon: 1. Tao tac gia moi voi ma '" << maTG << "' ngay   2. Nhap lai ma   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            TacGia tgMoi;
            tgMoi.nhapThongTinVoiMa(maTG);
            TacGia::addLast(tgMoi);
            cout << "-> Da them tac gia '" << maTG << "' vao danh sach TacGia.\n";
            break;
        }
    }

    String vaiTro = NhapLieu::docDong("Nhap vai tro trong bai bao (VD: Tac gia chinh, Tac gia lien he, Dong tac gia - nhap 0 de thoat): ", false, true).trim();
    if (xacNhanTruocKhiLuu) {
        String cauHoi = ghiDe ? (String("Xac nhan cap nhat vai tro cho tac gia '") + maTG + "'?")
                              : (String("Xac nhan them tac gia '") + maTG + "' vao bai bao?");
        if (!NhapLieu::xacNhan(cauHoi)) {
            cout << "Da huy thao tac.\n";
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
            String ma = NhapLieu::docDong("Nhap ma bai bao (VD: BB001, nhap 0 de thoat): ", false, true).trim();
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
    }
    setTenBaiBao(NhapLieu::docDong("Nhap ten bai bao (nhap 0 de thoat): ", false, true).trim());
}

void BaiBaoKH::inDanhSachTacGiaChiTiet() const
{
    cout << "--- DANH SACH TAC GIA (" << soTacGia << " nguoi) ---\n";
    for (int i = 0; i < soTacGia; i++) {
        const TacGia* tg = getTacGia(i);
        cout << "  " << (i + 1) << ". [" << dsMaTacGia[i] << "] ";
        if (tg) {
            cout << tg->getHoTen() << " (" << tg->getHocVi() << ")"
                 << " | Vai tro: " << dsVaiTro[i]
                 << " | Linh vuc: " << tg->getLinhVuc() << "\n"
                 << "     Don vi: " << (tg->coDonVi() ? tg->getDonVi() : String("(khong co)"))
                 << " | Lien he: " << tg->getLienHeTomTat() << "\n";
        } else {
            cout << "(Khong tim thay ho so tac gia) | Vai tro: " << dsVaiTro[i] << "\n";
        }
    }
}

BaiBaoKH* BaiBaoKH::taoBaiBaoTuBanPhim()
{
    String ma;
    while (true) {
        ma = NhapLieu::docDong("Nhap ma bai bao (VD: BB001, nhap 0 de thoat): ", false, true).trim();
        if (ma.hasChar(' ')) {
            NhapLieu::hoiNhapLaiHayThoat("Ma bai bao khong duoc chua khoang trang");
            continue;
        }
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
    cout << "-> Chon loai bai bao:\n"
         << "   1. Bai bao Tap chi (co Ma tap chi, So xuat ban, Tap xuat ban)\n"
         << "   2. Bai bao Hoi nghi (co Ten hoi nghi, Dia diem, Hang CORE)\n";
    int loai = NhapLieu::docSo("   Chon (0 de thoat, 1..2): ", 0, 2);
    if (loai == 0) throw LoiNgoaiLe::taoHuy();

    if (loai == 1) {
        BaiBaoTapChi* bb = new BaiBaoTapChi();
        try {
            bb->nhapThongTinChung(ma);
            bb->nhapDacThuTapChi();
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
    return maTG + ": " + (tg ? tg->getHoTen() : String("(khong ro)"));
}

void BaiBaoKH::xuatDong(int stt) const
{
    String loaiHienThi = getLoaiBaiBao().equalsIgnoreCase("HOINGHI") ? String("HOI NGHI") : String("TAP CHI");
    String maTC = getMaTapChi().empty() ? String("---") : getMaTapChi();
    String noiCB = getNoiCongBoTomTat();
    String tgDau = soTacGia > 0 ? dinhDangTacGiaDong(dsMaTacGia[0]) : String("");

    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(MaDinhDanh, DO_RONG[1])
         << " | " << DinhDang::canTrai(loaiHienThi, DO_RONG[2])
         << " | " << DinhDang::canTrai(TenBaiBao, DO_RONG[3])
         << " | " << DinhDang::canTrai(maTC, DO_RONG[4])
         << " | " << DinhDang::canTrai(noiCB, DO_RONG[5])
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
             << " | " << DinhDang::canTrai(dinhDangTacGiaDong(dsMaTacGia[i]), DO_RONG[7]) << " |\n";
    }
    cout << DinhDang::duongKe(DO_RONG, 8);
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
            cout << "  " << stt << ". [" << p->MaDinhDanh << "] (" << p->getLoaiBaiBao() << ") "
                 << p->TenBaiBao << " (" << p->getNoiCongBoTomTat() << ", " << p->namxuatban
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
            cout << "  " << stt << ". [" << p->MaDinhDanh << "] " << p->TenBaiBao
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
    if (bb.soTacGia < 1) throw LoiNgoaiLe("Bai bao phai co it nhat mot tac gia");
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
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma BB", DO_RONG[1])
         << " | " << DinhDang::canTrai("Loai BB", DO_RONG[2])
         << " | " << DinhDang::canTrai("Ten bai bao", DO_RONG[3])
         << " | " << DinhDang::canTrai("Ma TC", DO_RONG[4])
         << " | " << DinhDang::canTrai("Noi cong bo", DO_RONG[5])
         << " | " << DinhDang::canTrai("Nam", DO_RONG[6])
         << " | " << DinhDang::canTrai("Tac gia [Ma: Ten]", DO_RONG[7]) << " |\n"
         << line;
}

void BaiBaoKH::printFooter() {}

void BaiBaoKH::print()
{
    if (!head) { cout << "Danh sach bai bao rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
