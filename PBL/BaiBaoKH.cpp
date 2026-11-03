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

// Tong do rong = 85 + 34 (vien) = 119 ky tu -> vua khop tren 1 dong man hinh console
static const int DO_RONG[11] = { 3, 5, 20, 5, 11, 6, 4, 3, 4, 8, 16 };

void BaiBaoKH::giaiPhong()
{
    delete[] dsTacGia;
    dsTacGia = nullptr;
    soTacGia = 0;
}

void BaiBaoKH::sao(const BaiBaoKH& other)
{
    MaBaiBao = other.MaBaiBao;
    TenBaiBao = other.TenBaiBao;
    soxuatban = other.soxuatban;
    tapxuatban = other.tapxuatban;
    namxuatban = other.namxuatban;
    tapChi = other.tapChi;
    dsTacGia = other.soTacGia > 0 ? new TacGia[static_cast<size_t>(other.soTacGia)] : nullptr;
    for (int i = 0; i < other.soTacGia; i++) dsTacGia[i] = other.dsTacGia[i];
    soTacGia = other.soTacGia;
}

BaiBaoKH::BaiBaoKH() : MaBaiBao(""), TenBaiBao(""), soxuatban(0), tapxuatban(0), namxuatban(0),
    tapChi(), dsTacGia(nullptr), soTacGia(0), next(nullptr) {}

BaiBaoKH::BaiBaoKH(String maBaiBao, String tenBaiBao, const TapChi& tc,
                   int soXB, int tapXB, int namXB, const TacGia* dsTG, int soLuongTacGia)
    : soxuatban(0), tapxuatban(0), namxuatban(0), tapChi(tc),
      dsTacGia(nullptr), soTacGia(0), next(nullptr)
{
    setMaBaiBao(maBaiBao);
    setTenBaiBao(tenBaiBao);
    setSoxuatban(soXB);
    setTapxuatban(tapXB);
    setNamxuatban(namXB);
    if (!dsTG || soLuongTacGia < 1) throw LoiNgoaiLe("Bai bao phai co it nhat mot tac gia");
    for (int i = 0; i < soLuongTacGia; i++) addTacGia(dsTG[i]);
}

BaiBaoKH::BaiBaoKH(const BaiBaoKH& other)
    : ThucThe(other), dsTacGia(nullptr), soTacGia(0), next(nullptr)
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
const TapChi& BaiBaoKH::getTapChi() const { return tapChi; }
int BaiBaoKH::getSoTacGia() const { return soTacGia; }
BaiBaoKH* BaiBaoKH::getNext() const { return next; }

const TacGia& BaiBaoKH::getTacGia(int i) const
{
    if (i < 0 || i >= soTacGia) throw LoiNgoaiLe("Chi so tac gia nam ngoai pham vi");
    return dsTacGia[i];
}

bool BaiBaoKH::coTacGia(const String& maTacGia) const
{
    for (int i = 0; i < soTacGia; i++)
        if (dsTacGia[i].getMaTacGia().equalsIgnoreCase(maTacGia)) return true;
    return false;
}

String BaiBaoKH::getDanhSachTenTacGia() const
{
    String kq = "";
    for (int i = 0; i < soTacGia; i++) {
        if (i > 0) kq = kq + ", ";
        kq = kq + dsTacGia[i].getTenTacGia();
    }
    return kq;
}

void BaiBaoKH::setMaBaiBao(String maBaiBao)
{
    if (maBaiBao.empty()) throw LoiNgoaiLe("Ma bai bao khong duoc de trong");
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

void BaiBaoKH::setTapChi(const TapChi& tc)
{
    if (tc.getMaTapChi().empty()) throw LoiNgoaiLe("Tap chi chua co ma tap chi");
    tapChi = tc;
}

void BaiBaoKH::addTacGia(const TacGia& tg)
{
    if (tg.getMaTacGia().empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (coTacGia(tg.getMaTacGia())) throw LoiNgoaiLe(String("Tac gia '") + tg.getMaTacGia() + "' da co trong bai bao");
    TacGia* moi = new TacGia[static_cast<size_t>(soTacGia + 1)];
    for (int i = 0; i < soTacGia; i++) moi[i] = dsTacGia[i];
    moi[soTacGia] = tg;
    delete[] dsTacGia;
    dsTacGia = moi;
    soTacGia++;
}

void BaiBaoKH::ghiDeTacGia(const TacGia& tg)
{
    for (int i = 0; i < soTacGia; i++) {
        if (dsTacGia[i].getMaTacGia().equalsIgnoreCase(tg.getMaTacGia())) {
            dsTacGia[i] = tg;
            return;
        }
    }
    addTacGia(tg);
}

void BaiBaoKH::removeTacGia(const String& maTacGia)
{
    int vt = -1;
    for (int i = 0; i < soTacGia; i++)
        if (dsTacGia[i].getMaTacGia().equalsIgnoreCase(maTacGia)) { vt = i; break; }
    if (vt < 0) throw LoiNgoaiLe(String("Bai bao khong co tac gia '") + maTacGia + "'");
    if (soTacGia <= 1) throw LoiNgoaiLe("Bai bao phai con it nhat mot tac gia");
    TacGia* moi = new TacGia[static_cast<size_t>(soTacGia - 1)];
    for (int i = 0, j = 0; i < soTacGia; i++) {
        if (i != vt) moi[j++] = dsTacGia[i];
    }
    delete[] dsTacGia;
    dsTacGia = moi;
    soTacGia--;
}

void BaiBaoKH::suaTacGia(const String& maTacGia)
{
    for (int i = 0; i < soTacGia; i++) {
        if (dsTacGia[i].getMaTacGia().equalsIgnoreCase(maTacGia)) { dsTacGia[i].Suathongtin(); return; }
    }
    throw LoiNgoaiLe(String("Bai bao khong co tac gia '") + maTacGia + "'");
}

void BaiBaoKH::nhapMotTacGia(bool xacNhanTruocKhiLuu)
{
    String maTG;
    bool ghiDe = false;
    while (true) {
        maTG = NhapLieu::docDong("Nhap ma tac gia (nhap 0 de thoat): ", false, true);
        if (!coTacGia(maTG)) break;
        cout << "Canh bao: Ma tac gia '" << maTG << "' da ton tai trong bai bao nay!\n"
             << "-> Ban muon: 1. Ghi de tac gia nay   2. Nhap lai ma tac gia   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) { ghiDe = true; break; }
    }
    TacGia tg;
    tg.nhapThongTinVoiMa(maTG);
    if (xacNhanTruocKhiLuu) {
        String cauHoi = ghiDe ? (String("Xac nhan ghi de tac gia '") + maTG + "'?")
                              : (String("Xac nhan them tac gia '") + maTG + "'?");
        if (!NhapLieu::xacNhan(cauHoi)) {
            cout << "Da huy thao tac.\n";
            return;
        }
    }
    if (ghiDe) ghiDeTacGia(tg);
    else addTacGia(tg);
}

void BaiBaoKH::Nhapthongtin()
{
    while (true) {
        String ma = NhapLieu::docDong("Nhap ma bai bao (nhap 0 de thoat): ", false, true);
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
    TapChi tc;
    tc.Nhapthongtin();
    setTapChi(tc);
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
    cout << "-------------------------------------\n"
         << "Ma bai bao  : " << MaBaiBao << "\n"
         << "Ten bai bao : " << TenBaiBao << "\n";
    tapChi.Xuatthongtin();
    cout << "So xuat ban : " << soxuatban << "\n"
         << "Tap xuat ban: " << tapxuatban << "\n"
         << "Nam xuat ban: " << namxuatban << "\n"
         << "Tac gia     : " << soTacGia << " nguoi\n";
    for (int i = 0; i < soTacGia; i++) {
        cout << "  - " << dsTacGia[i].getMaTacGia() << " : " << dsTacGia[i].getTenTacGia()
             << " | Hoc vi: " << dsTacGia[i].getHocVi()
             << " | Vai tro: " << dsTacGia[i].getVaiTro()
             << " | Don vi: " << (dsTacGia[i].coDonVi() ? dsTacGia[i].getDonVi() : String("(khong co don vi)"))
             << " | Email: " << dsTacGia[i].getEmail() << "\n";
    }
    cout << "-------------------------------------\n";
}

void BaiBaoKH::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA BAI BAO: ") + MaBaiBao);
        DinhDang::inDong2Cot(" 1. Ten bai bao", " 5. Thong tin tap chi");
        DinhDang::inDong2Cot(" 2. So xuat ban", " 6. Them tac gia");
        DinhDang::inDong2Cot(" 3. Tap xuat ban", " 7. Xoa tac gia");
        DinhDang::inDong2Cot(" 4. Nam xuat ban", " 8. Sua tac gia");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Hoan tat chinh sua");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..8): ", 0, 8);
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
                case 5:
                    tapChi.Suathongtin();
                    break;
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
                            removeTacGia(maTG);
                            cout << "Da xoa tac gia '" << maTG << "'.\n";
                        }
                        break;
                    }
                    break;
                }
                case 8: {
                    while (true) {
                        String maTG = NhapLieu::docDong("Ma tac gia can sua (nhap 0 de huy): ", false, true);
                        if (!coTacGia(maTG)) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Bai bao khong co tac gia '") + maTG + "'");
                            continue;
                        }
                        suaTacGia(maTG);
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

void BaiBaoKH::xuatDong(int stt) const
{
    String tgDau = soTacGia > 0 ? dsTacGia[0].getTenTacGia() : String("");
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(MaBaiBao, DO_RONG[1])
         << " | " << DinhDang::canTrai(TenBaiBao, DO_RONG[2])
         << " | " << DinhDang::canTrai(tapChi.getMaTapChi(), DO_RONG[3])
         << " | " << DinhDang::canTrai(tapChi.getTenTapChi(), DO_RONG[4])
         << " | " << DinhDang::canTrai(tapChi.getLoaiTapChi(), DO_RONG[5])
         << " | " << DinhDang::canPhai(soxuatban, DO_RONG[6])
         << " | " << DinhDang::canPhai(tapxuatban, DO_RONG[7])
         << " | " << DinhDang::canPhai(namxuatban, DO_RONG[8])
         << " | " << DinhDang::canTrai(tapChi.getNXB(), DO_RONG[9])
         << " | " << DinhDang::canTrai(tgDau, DO_RONG[10]) << " |\n";
    for (int i = 1; i < soTacGia; i++) {
        cout << "| " << DinhDang::canTrai("", DO_RONG[0])
             << " | " << DinhDang::canTrai("", DO_RONG[1])
             << " | " << DinhDang::canTrai("", DO_RONG[2])
             << " | " << DinhDang::canTrai("", DO_RONG[3])
             << " | " << DinhDang::canTrai("", DO_RONG[4])
             << " | " << DinhDang::canTrai("", DO_RONG[5])
             << " | " << DinhDang::canTrai("", DO_RONG[6])
             << " | " << DinhDang::canTrai("", DO_RONG[7])
             << " | " << DinhDang::canTrai("", DO_RONG[8])
             << " | " << DinhDang::canTrai("", DO_RONG[9])
             << " | " << DinhDang::canTrai(dsTacGia[i].getTenTacGia(), DO_RONG[10]) << " |\n";
    }
    cout << DinhDang::duongKe(DO_RONG, 11);
}

String BaiBaoKH::getID() const { return MaBaiBao; }

String BaiBaoKH::toDong() const
{
    String kq = MaBaiBao + "|" + TenBaiBao + "|" + tapChi.toDong() + "|" +
                String::fromInt(soxuatban) + "|" + String::fromInt(tapxuatban) + "|" +
                String::fromInt(namxuatban);
    for (int i = 0; i < soTacGia; i++) kq = kq + "\n" + dsTacGia[i].toDong();
    return kq;
}

// ================= Ham noi bo quan ly danh sach =================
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
    if (bb.tapChi.getMaTapChi().empty()) throw LoiNgoaiLe("Bai bao chua co thong tin tap chi");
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

// ================= Quan ly danh sach =================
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
    String line = DinhDang::duongKe(DO_RONG, 11);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma BB", DO_RONG[1])
         << " | " << DinhDang::canTrai("Ten bai bao", DO_RONG[2])
         << " | " << DinhDang::canTrai("Ma TC", DO_RONG[3])
         << " | " << DinhDang::canTrai("Tap chi", DO_RONG[4])
         << " | " << DinhDang::canTrai("Loai", DO_RONG[5])
         << " | " << DinhDang::canTrai("So", DO_RONG[6])
         << " | " << DinhDang::canTrai("Tap", DO_RONG[7])
         << " | " << DinhDang::canTrai("Nam", DO_RONG[8])
         << " | " << DinhDang::canTrai("NXB", DO_RONG[9])
         << " | " << DinhDang::canTrai("Tac gia", DO_RONG[10]) << " |\n"
         << line;
}

void BaiBaoKH::printFooter()
{
    // Moi bai bao trong xuatDong() da in duong ke ngan cach sau khi in het danh sach tac gia
}

void BaiBaoKH::print()
{
    if (!head) { cout << "Danh sach bai bao rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
