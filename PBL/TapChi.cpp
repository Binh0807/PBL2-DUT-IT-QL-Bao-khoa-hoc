#include "TapChi.h"
#include "BaiBaoKH.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

TapChi* TapChi::head = nullptr;
TapChi* TapChi::tail = nullptr;
int TapChi::size = 0;

static const int DO_RONG[6] = { 3, 5, 9, 33, 18, 30 };

static void kiemTraKhongRong(const String& giaTri, const char* tenTruong)
{
    if (giaTri.empty()) throw LoiNgoaiLe(String(tenTruong) + " khong duoc de trong");
}

TapChi::TapChi() : ThucThe(), TenTapChi(""), NXB(""), next(nullptr) {}

TapChi::TapChi(String maTapChi, String tenTapChi, String nxb) : ThucThe(), next(nullptr)
{
    setMaTapChi(maTapChi);
    setTenTapChi(tenTapChi);
    setNXB(nxb);
}

TapChi::TapChi(const TapChi& other)
    : ThucThe(other), TenTapChi(other.TenTapChi), NXB(other.NXB), next(nullptr) {}

TapChi& TapChi::operator=(const TapChi& other)
{
    if (this == &other) return *this;
    ThucThe::operator=(other);
    TenTapChi = other.TenTapChi;
    NXB = other.NXB;
    return *this;
}

TapChi::~TapChi() {}

String TapChi::getMaTapChi() const { return MaDinhDanh; }
String TapChi::getTenTapChi() const { return TenTapChi; }
String TapChi::getNXB() const { return NXB; }
TapChi* TapChi::getNext() const { return next; }

void TapChi::setMaTapChi(String maTapChi)
{
    kiemTraKhongRong(maTapChi, "Ma tap chi");
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaDinhDanh = maTapChi;
}

void TapChi::setTenTapChi(String tenTapChi)
{
    kiemTraKhongRong(tenTapChi, "Ten tap chi");
    TenTapChi = tenTapChi;
}

void TapChi::setNXB(String nxb)
{
    kiemTraKhongRong(nxb, "Nha xuat ban");
    NXB = nxb;
}

void TapChi::nhapThongTinChung(const String& maSanCo)
{
    if (!maSanCo.empty()) {
        setMaTapChi(maSanCo);
    } else {
        while (true) {
            String ma = NhapLieu::docDong("Nhap ma tap chi (VD: TC01, nhap 0 de thoat): ", false, true).trim();
            setMaTapChi(ma);
            if (!timID(ma)) break;
            cout << "Canh bao: Ma tap chi '" << ma << "' da ton tai trong danh sach!\n"
                 << "-> Ban muon: 1. Ghi de tap chi cu   2. Nhap lai ma tap chi   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) {
                cout << "-> Se ghi de len tap chi '" << ma << "' sau khi nhap xong va xac nhan.\n";
                break;
            }
        }
    }
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (nhap 0 de thoat): ", false, true).trim());
    setNXB(NhapLieu::docDong("Nhap nha xuat ban (nhap 0 de thoat): ", false, true).trim());
}

void TapChi::suaThongTinChung()
{
    int c = NhapLieu::docSo("Chon (1: Ten tap chi, 2: Nha xuat ban, 0: Huy): ", 0, 2);
    if (c == 1) {
        String v = NhapLieu::docDong("Ten tap chi moi (nhap 0 de huy): ", false, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
    } else if (c == 2) {
        String v = NhapLieu::docDong("Nha xuat ban moi (nhap 0 de huy): ", false, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
    }
}

void TapChi::xuatChiTietKemBaiBao() const
{
    cout << "======================================================================\n";
    Xuatthongtin();
    int soBB = BaiBaoKH::demBaiBaoCuaTapChi(MaDinhDanh);
    cout << "--- CAC BAI BAO DA DANG TREN TAP CHI (" << soBB << " bai bao) ---\n";
    if (soBB == 0) {
        cout << "  (Chua co bai bao nao tren tap chi nay trong he thong)\n";
    } else {
        BaiBaoKH::inDanhSachBaiBaoCuaTapChi(MaDinhDanh);
    }
    cout << "======================================================================\n";
}

void TapChi::xuatDong(int stt) const
{
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(MaDinhDanh, DO_RONG[1])
         << " | " << DinhDang::canTrai(getPhanLoai(), DO_RONG[2])
         << " | " << DinhDang::canTrai(TenTapChi, DO_RONG[3])
         << " | " << DinhDang::canTrai(NXB, DO_RONG[4])
         << " | " << DinhDang::canTrai(getThongTinXepHang(), DO_RONG[5]) << " |\n";
}

TapChi* TapChi::taoTapChiTuBanPhim(const String& maSanCo)
{
    String ma = maSanCo;
    if (ma.empty()) {
        while (true) {
            ma = NhapLieu::docDong("Nhap ma tap chi (VD: TC01, nhap 0 de thoat): ", false, true).trim();
            if (ma.hasChar(' ')) {
                NhapLieu::hoiNhapLaiHayThoat("Ma tap chi khong duoc chua khoang trang");
                continue;
            }
            if (!timID(ma)) break;
            cout << "Canh bao: Ma tap chi '" << ma << "' da ton tai!\n"
                 << "-> Ban muon: 1. Ghi de tap chi cu   2. Nhap lai ma   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) break;
        }
    }
    cout << "-> Chon loai hinh tap chi:\n"
         << "   1. Tap chi Quoc te (ISI / SCIE / Scopus, Quartile, Impact Factor)\n"
         << "   2. Tap chi Trong nuoc (ISSN, Diem HDGSNN, Nganh xet duyet)\n";
    int loai = NhapLieu::docSo("   Chon (0 de thoat, 1..2): ", 0, 2);
    if (loai == 0) throw LoiNgoaiLe::taoHuy();

    if (loai == 1) {
        TapChiQuocTe* tc = new TapChiQuocTe();
        try {
            tc->nhapThongTinChung(ma);
            tc->nhapDacThu();
            return tc;
        } catch (...) {
            delete tc;
            throw;
        }
    } else {
        TapChiTrongNuoc* tc = new TapChiTrongNuoc();
        try {
            tc->nhapThongTinChung(ma);
            tc->nhapDacThu();
            return tc;
        } catch (...) {
            delete tc;
            throw;
        }
    }
}

TapChi* TapChi::taoNut(const TapChi& tc)
{
    TapChi* p = tc.clone();
    p->next = nullptr;
    return p;
}

TapChi* TapChi::timID(const String& maTapChi)
{
    for (TapChi* p = head; p; p = p->next) {
        if (p->MaDinhDanh.equalsIgnoreCase(maTapChi)) return p;
    }
    return nullptr;
}

void TapChi::kiemTra(const TapChi& tc)
{
    if (tc.MaDinhDanh.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    if (timID(tc.MaDinhDanh)) {
        throw LoiNgoaiLe(String("Ma tap chi '") + tc.MaDinhDanh + "' da ton tai");
    }
}

void TapChi::chenSau(TapChi* cur, const TapChi& tc)
{
    TapChi* p = taoNut(tc);
    p->next = cur->next;
    cur->next = p;
    size++;
}

void TapChi::addfirst(const TapChi& tc)
{
    kiemTra(tc);
    TapChi* p = taoNut(tc);
    p->next = head;
    head = p;
    if (!tail) tail = p;
    size++;
}

void TapChi::addFirst(const TapChi& tc) { addfirst(tc); }

void TapChi::addlast(const TapChi& tc)
{
    kiemTra(tc);
    TapChi* p = taoNut(tc);
    if (!head) head = tail = p;
    else { tail->next = p; tail = p; }
    size++;
}

void TapChi::addLast(const TapChi& tc) { addlast(tc); }

void TapChi::add(int k, const TapChi& tc)
{
    if (k < 1 || k > size + 1) {
        throw LoiNgoaiLe(String("Vi tri chen khong hop le (1..") + String::fromInt(size + 1) + ")");
    }
    if (k == 1) { addfirst(tc); return; }
    if (k == size + 1) { addlast(tc); return; }
    kiemTra(tc);
    TapChi* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->next;
    chenSau(cur, tc);
}

void TapChi::ghiDeHoacThem(const TapChi& tc)
{
    TapChi* p = timID(tc.MaDinhDanh);
    if (!p) {
        addlast(tc);
        return;
    }
    TapChi* moi = taoNut(tc);
    moi->next = p->next;
    if (p == head) {
        head = moi;
    } else {
        TapChi* prev = head;
        while (prev && prev->next != p) prev = prev->next;
        if (prev) prev->next = moi;
    }
    if (p == tail) tail = moi;
    delete p;
}

void TapChi::goBo(TapChi* target)
{
    if (!target) throw LoiNgoaiLe("Khong tim thay tap chi can xoa");
    if (target == head) {
        head = head->next;
        if (!head) tail = nullptr;
    } else {
        TapChi* cur = head;
        while (cur && cur->next != target) cur = cur->next;
        if (!cur) throw LoiNgoaiLe("Danh sach tap chi bi loi lien ket");
        cur->next = target->next;
        if (target == tail) tail = cur;
    }
    delete target;
    size--;
}

void TapChi::removefirst()
{
    if (!head) throw LoiNgoaiLe("Danh sach tap chi rong");
    goBo(head);
}

void TapChi::removelast()
{
    if (!head) throw LoiNgoaiLe("Danh sach tap chi rong");
    goBo(tail);
}

void TapChi::remove(int k)
{
    if (k < 1 || k > size) {
        throw LoiNgoaiLe(String("Vi tri xoa khong hop le (1..") + String::fromInt(size) + ")");
    }
    TapChi* cur = head;
    for (int i = 1; i < k; i++) cur = cur->next;
    goBo(cur);
}

void TapChi::removeID(const String& maTapChi)
{
    TapChi* target = timID(maTapChi);
    if (!target) throw LoiNgoaiLe(String("Khong tim thay tap chi co ma '") + maTapChi + "'");
    goBo(target);
}

void TapChi::clear()
{
    while (head) {
        TapChi* t = head;
        head = head->next;
        delete t;
    }
    tail = nullptr;
    size = 0;
}

int TapChi::getSize() { return size; }
bool TapChi::isEmpty() { return head == nullptr; }
TapChi* TapChi::getHead() { return head; }
TapChi* TapChi::getTail() { return tail; }

void TapChi::editID(const String& maTapChi)
{
    TapChi* p = timID(maTapChi);
    if (!p) throw LoiNgoaiLe(String("Khong tim thay tap chi co ma '") + maTapChi + "'");
    p->Suathongtin();
}

void TapChi::inTomTatMa()
{
    if (!head) {
        cout << "(Danh sach TapChi hien dang rong)\n";
        return;
    }
    cout << "Danh sach ma Tap chi hien co (" << size << "): ";
    int dem = 0;
    for (TapChi* p = head; p; p = p->next) {
        if (dem > 0) cout << ", ";
        cout << p->getMaTapChi();
        dem++;
        if (dem >= 12 && p->next) {
            cout << ", ...";
            break;
        }
    }
    cout << "\n";
}

void TapChi::printHeader()
{
    String line = DinhDang::duongKe(DO_RONG, 6);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma TC", DO_RONG[1])
         << " | " << DinhDang::canTrai("Phan loai", DO_RONG[2])
         << " | " << DinhDang::canTrai("Ten tap chi", DO_RONG[3])
         << " | " << DinhDang::canTrai("Nha xuat ban", DO_RONG[4])
         << " | " << DinhDang::canTrai("Thong tin dac thu (QT / TN)", DO_RONG[5]) << " |\n"
         << line;
}

void TapChi::printFooter() { cout << DinhDang::duongKe(DO_RONG, 6); }

void TapChi::print()
{
    if (!head) { cout << "Danh sach tap chi rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (TapChi* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
