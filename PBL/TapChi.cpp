#include "TapChi.h"
#include "BaiBaoKH.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

#include "ThucThe.h"
#include "TapChi.h"
#include"BaiBaoKH.h"


TapChi* TapChi::head = nullptr;
TapChi* TapChi::tail = nullptr;
int TapChi::size = 0;

static const int DO_RONG[6] = { 3, 5, 9, 33, 18, 30 };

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
    if (maTapChi.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaDinhDanh = maTapChi;
}

void TapChi::setTenTapChi(String tenTapChi) { TenTapChi = tenTapChi; }
void TapChi::setNXB(String nxb) { NXB = nxb; }

bool TapChi::coThieuThongTin() const
{
    return !danhSachTruongThieu().empty();
}

void TapChi::canhBaoThieuThongTin() const
{
    String thieu = danhSachTruongThieu();
    if (!thieu.empty()) {
        DinhDang::inCanhBao(String("Tap chi '") + MaDinhDanh + "' con thieu thong tin: " +
                            thieu + ". Ban co the bo sung day du khi can!");
    }
}

void TapChi::nhapThongTinChung(const String& maSanCo)
{
    if (!maSanCo.empty()) {
        setMaTapChi(maSanCo);
    } else {
        while (true) {
            String ma = NhapLieu::docMa("Nhap ma tap chi (chi nhap so hoac ma, VD: 01 -> TC01, nhap 0 de thoat): ", "TC", true);
            setMaTapChi(ma);
            TapChi* cu = timID(ma);
            if (!cu) break;
            DinhDang::inCanhBao(String("Ma tap chi '") + ma + "' da ton tai trong danh sach:");
            cu->Xuatthongtin();
            cout << "-> Ban muon: 1. Ghi de tap chi cu   2. Nhap lai ma tap chi   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) {
                DinhDang::inThongTin(String("-> Se ghi de len tap chi '") + ma + "' sau khi nhap xong.");
                break;
            }
        }
    }
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setNXB(NhapLieu::docDong("Nhap nha xuat ban (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
}

void TapChi::suaThongTinChung()
{
    int c = NhapLieu::docSo("Chon (1: Ten tap chi, 2: Nha xuat ban, 0: Huy): ", 0, 2);
    if (c == 1) {
        cout << DinhDang::MAU_CYAN << "Ten tap chi hien tai: " << DinhDang::MAU_RESET
             << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n";
        String v = NhapLieu::docDong("Ten tap chi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
    } else if (c == 2) {
        cout << DinhDang::MAU_CYAN << "Nha xuat ban hien tai: " << DinhDang::MAU_RESET
             << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n";
        String v = NhapLieu::docDong("Nha xuat ban moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
    }
}

void TapChi::xuatChiTietKemBaiBao() const
{
    cout << DinhDang::MAU_CYAN << "======================================================================\n" << DinhDang::MAU_RESET;
    Xuatthongtin();
    int soBB = BaiBaoKH::demBaiBaoCuaTapChi(MaDinhDanh);
    cout << DinhDang::MAU_VANG << "--- CAC BAI BAO DA DANG TREN TAP CHI (" << soBB << " bai bao) ---" << DinhDang::MAU_RESET << "\n";
    if (soBB == 0) {
        cout << "  (Chua co bai bao nao tren tap chi nay trong he thong)\n";
    } else {
        BaiBaoKH::inDanhSachBaiBaoCuaTapChi(MaDinhDanh);
    }
    cout << DinhDang::MAU_CYAN << "======================================================================\n" << DinhDang::MAU_RESET;
}

void TapChi::xuatDong(int stt) const
{
    cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canTrai(MaDinhDanh, DO_RONG[1])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(getPhanLoai(), DO_RONG[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(TenTapChi.empty() ? String("-") : TenTapChi, DO_RONG[3])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(NXB.empty() ? String("-") : NXB, DO_RONG[4])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(getThongTinXepHang(), DO_RONG[5])
         << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
}

TapChi* TapChi::taoTapChiTuBanPhim(const String& maSanCo)
{
    String ma = maSanCo;
    if (ma.empty()) {
        while (true) {
            ma = NhapLieu::docMa("Nhap ma tap chi (chi nhap so hoac ma, VD: 01 -> TC01, nhap 0 de thoat): ", "TC", true);
            if (ma.hasChar(' ')) {
                NhapLieu::hoiNhapLaiHayThoat("Ma tap chi khong duoc chua khoang trang");
                continue;
            }
            TapChi* cu = timID(ma);
            if (!cu) break;
            DinhDang::inCanhBao(String("Ma tap chi '") + ma + "' da ton tai trong he thong:");
            cu->Xuatthongtin();
            cout << "-> Ban muon: 1. Ghi de tap chi cu   2. Nhap lai ma   0. Thoat\n";
            int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
            if (chon == 0) throw LoiNgoaiLe::taoHuy();
            if (chon == 1) break;
        }
    }
    cout << DinhDang::MAU_CYAN << "-> Chon loai hinh tap chi:\n" << DinhDang::MAU_RESET
         << "   1. Tap chi Quoc te (ISI / SCIE / Scopus, Quartile, Impact Factor)\n"
         << "   2. Tap chi Trong nuoc (Nganh xet duyet)\n";
    int loai = NhapLieu::docSo("   Chon (0 de thoat, 1..2): ", 0, 2);
    if (loai == 0) throw LoiNgoaiLe::taoHuy();

    if (loai == 1) {
        TapChiQuocTe* tc = new TapChiQuocTe();
        try {
            tc->nhapThongTinChung(ma);
            tc->nhapDacThu();
            tc->canhBaoThieuThongTin();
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
            tc->canhBaoThieuThongTin();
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
    int soBB = BaiBaoKH::demBaiBaoCuaTapChi(target->MaDinhDanh);
    if (soBB > 0) {
        throw LoiNgoaiLe(String("Khong the xoa tap chi '") + target->MaDinhDanh +
                         "' vi dang co " + String::fromInt(soBB) + " bai bao tham chieu: " +
                         BaiBaoKH::danhSachMaBaiBaoCuaTapChi(target->MaDinhDanh));
    }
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
    print();
}

void TapChi::printHeader()
{
    String line = DinhDang::duongKe(DO_RONG, 6);
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma TC", DO_RONG[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Phan loai", DO_RONG[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ten tap chi", DO_RONG[3]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Nha xuat ban", DO_RONG[4]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Thong tin dac thu (QT / TN)", DO_RONG[5]) << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;
}

void TapChi::printFooter() { cout << DinhDang::MAU_CYAN << DinhDang::duongKe(DO_RONG, 6) << DinhDang::MAU_RESET; }

void TapChi::print()
{
    if (!head) { DinhDang::inCanhBao("Danh sach tap chi hien dang rong!"); return; }
    printHeader();
    int stt = 0;
    for (TapChi* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
