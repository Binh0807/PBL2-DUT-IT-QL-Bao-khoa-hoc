#include "TapChi.h"
#include "BaiBaoKH.h"
#include "TienIch.h"

// ======================== TapChi ========================

TapChi* TapChi::head = nullptr;
TapChi* TapChi::tail = nullptr;
int TapChi::size = 0;

static const int DO_RONG_TC[5] = { 3, 6, 38, 16, 26 };

TapChi::TapChi() : ThucThe(), TenTapChi(""), LoaiTapChi(""), NXB(""), next(nullptr) {}

TapChi::TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb)
    : ThucThe(), next(nullptr)
{
    setMaTapChi(maTapChi);
    setTenTapChi(tenTapChi);
    setLoaiTapChi(loaiTapChi);
    setNXB(nxb);
}

TapChi::TapChi(const TapChi& other)
    : ThucThe(other), TenTapChi(other.TenTapChi), LoaiTapChi(other.LoaiTapChi), NXB(other.NXB), next(nullptr) {}

TapChi& TapChi::operator=(const TapChi& other)
{
    if (this == &other) return *this;
    ThucThe::operator=(other);
    TenTapChi = other.TenTapChi;
    LoaiTapChi = other.LoaiTapChi;
    NXB = other.NXB;
    return *this;
}

TapChi::~TapChi() {}

String TapChi::getMaTapChi() const { return MaDinhDanh; }
String TapChi::getTenTapChi() const { return TenTapChi; }
String TapChi::getLoaiTapChi() const { return LoaiTapChi; }
String TapChi::getNXB() const { return NXB; }
TapChi* TapChi::getNext() const { return next; }

void TapChi::setMaTapChi(String maTapChi)
{
    if (maTapChi.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaDinhDanh = maTapChi;
}

void TapChi::setTenTapChi(String tenTapChi) { TenTapChi = tenTapChi; }
void TapChi::setLoaiTapChi(String loaiTapChi) { LoaiTapChi = loaiTapChi; }
void TapChi::setNXB(String nxb) { NXB = nxb; }

String TapChi::danhSachTruongThieu() const
{
    String thieu = "";
    if (TenTapChi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Ten tap chi";
    if (LoaiTapChi.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Loai tap chi";
    if (NXB.empty()) thieu = thieu + (thieu.empty() ? "" : ", ") + "Nha xuat ban";
    return thieu;
}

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

void TapChi::nhapChiTiet()
{
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setLoaiTapChi(NhapLieu::docDong("Nhap loai tap chi (VD: Tap chi, Hoi nghi - Enter de bo qua, 0 de thoat): ", true, true).trim());
    setNXB(NhapLieu::docDong("Nhap nha xuat ban (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    canhBaoThieuThongTin();
}

void TapChi::nhapThongTinVoiMa(const String& maTapChi)
{
    setMaTapChi(maTapChi);
    nhapChiTiet();
}

void TapChi::Nhapthongtin()
{
    while (true) {
        String ma = NhapLieu::docMa("Nhap ma tap chi (chi nhap so hoac ma, VD: 01 -> TC01, nhap 0 de thoat): ", "TC", true);
        setMaTapChi(ma);
        TapChi* cu = timID(ma);
        if (!cu) break;
        DinhDang::inCanhBao(String("Ma tap chi '") + ma + "' da ton tai trong he thong:");
        cu->Xuatthongtin();
        cout << "-> Ban muon: 1. Ghi de tap chi cu   2. Nhap lai ma tap chi   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            DinhDang::inThongTin(String("-> Se ghi de len tap chi '") + ma + "' sau khi nhap xong.");
            break;
        }
    }
    nhapChiTiet();
}

void TapChi::Xuatthongtin() const
{
    cout << "Ma tap chi  : " << DinhDang::MAU_CYAN << MaDinhDanh << DinhDang::MAU_RESET << "\n"
         << "Ten tap chi : " << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n"
         << "Loai tap chi: " << (LoaiTapChi.empty() ? String("(chua cap nhat)") : LoaiTapChi) << "\n"
         << "Nha xuat ban: " << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n";
}

void TapChi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN TAP CHI HIEN TAI ---");
        Xuatthongtin();
        canhBaoThieuThongTin();
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAP CHI: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ten tap chi",  " 3. Sua nha xuat ban");
        DinhDang::inDong2Cot(" 2. Sua loai tap chi", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..3): ", 0, 3);
        if (c == 0) break;
        try {
            if (c == 1) {
                cout << DinhDang::MAU_CYAN << "Ten tap chi hien tai: " << DinhDang::MAU_RESET
                     << (TenTapChi.empty() ? String("(chua cap nhat)") : TenTapChi) << "\n";
                String v = NhapLieu::docDong("Ten tap chi moi (Enter de giu nguyen, nhap 0 de huy): ", true, true).trim();
                if (v.empty()) DinhDang::inThongTin("-> Giu nguyen ten tap chi cu.");
                else if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
            } else if (c == 2) {
                cout << DinhDang::MAU_CYAN << "Loai tap chi hien tai: " << DinhDang::MAU_RESET
                     << (LoaiTapChi.empty() ? String("(chua cap nhat)") : LoaiTapChi) << "\n";
                String v = NhapLieu::docDong("Loai tap chi moi (Enter de giu nguyen, nhap 0 de huy): ", true, true).trim();
                if (v.empty()) DinhDang::inThongTin("-> Giu nguyen loai tap chi cu.");
                else if (NhapLieu::xacNhan("Xac nhan doi loai tap chi?")) setLoaiTapChi(v);
            } else if (c == 3) {
                cout << DinhDang::MAU_CYAN << "Nha xuat ban hien tai: " << DinhDang::MAU_RESET
                     << (NXB.empty() ? String("(chua cap nhat)") : NXB) << "\n";
                String v = NhapLieu::docDong("Nha xuat ban moi (Enter de giu nguyen, nhap 0 de huy): ", true, true).trim();
                if (v.empty()) DinhDang::inThongTin("-> Giu nguyen nha xuat ban cu.");
                else if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
            }
            canhBaoThieuThongTin();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    } while (c != 0);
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
    cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canTrai(String::fromInt(stt), DO_RONG_TC[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canTrai(MaDinhDanh, DO_RONG_TC[1])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(TenTapChi.empty() ? String("-") : TenTapChi, DO_RONG_TC[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(LoaiTapChi.empty() ? String("-") : LoaiTapChi, DO_RONG_TC[3])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(NXB.empty() ? String("-") : NXB, DO_RONG_TC[4])
         << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
}

String TapChi::toDong() const
{
    String kq = String("Ma tap chi: ") + MaDinhDanh;
    if (!TenTapChi.empty()) kq = kq + "\nTen tap chi: " + TenTapChi;
    if (!LoaiTapChi.empty()) kq = kq + "\nLoai tap chi: " + LoaiTapChi;
    if (!NXB.empty()) kq = kq + "\nNha xuat ban: " + NXB;
    return kq;
}

TapChi* TapChi::taoNut(const TapChi& tc)
{
    TapChi* p = new TapChi(tc);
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
    TapChi* nxt = p->next;
    *p = tc;
    p->next = nxt;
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
    String line = DinhDang::duongKe(DO_RONG_TC, 5);
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG_TC[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ma TC", DO_RONG_TC[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Ten tap chi", DO_RONG_TC[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Loai tap chi", DO_RONG_TC[3]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai("Nha xuat ban", DO_RONG_TC[4]) << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;
}

void TapChi::printFooter() { cout << DinhDang::MAU_CYAN << DinhDang::duongKe(DO_RONG_TC, 5) << DinhDang::MAU_RESET; }

void TapChi::print()
{
    if (!head) { DinhDang::inCanhBao("Danh sach tap chi hien dang rong!"); return; }
    printHeader();
    int stt = 0;
    for (TapChi* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}

// ======================== QuanLyTapChi ========================

int QuanLyTapChi::soLuong() { return TapChi::getSize(); }
bool QuanLyTapChi::rong() { return TapChi::isEmpty(); }
TapChi* QuanLyTapChi::dau() { return TapChi::getHead(); }
TapChi* QuanLyTapChi::cuoi() { return TapChi::getTail(); }

TapChi* QuanLyTapChi::timTheoMa(const String& maTapChi) { return TapChi::timID(maTapChi); }
void QuanLyTapChi::themDau(const TapChi& tc) { TapChi::addfirst(tc); }
void QuanLyTapChi::themCuoi(const TapChi& tc) { TapChi::addlast(tc); }
void QuanLyTapChi::chenTaiViTri(int k, const TapChi& tc) { TapChi::add(k, tc); }
void QuanLyTapChi::ghiDeHoacThem(const TapChi& tc) { TapChi::ghiDeHoacThem(tc); }

void QuanLyTapChi::xoaDau() { TapChi::removefirst(); }
void QuanLyTapChi::xoaCuoi() { TapChi::removelast(); }
void QuanLyTapChi::xoaTaiViTri(int k) { TapChi::remove(k); }
void QuanLyTapChi::xoaTheoMa(const String& maTapChi) { TapChi::removeID(maTapChi); }
void QuanLyTapChi::suaTheoMa(const String& maTapChi) { TapChi::editID(maTapChi); }
void QuanLyTapChi::xoaTatCa() { TapChi::clear(); }

void QuanLyTapChi::inTomTatMa() { TapChi::inTomTatMa(); }
void QuanLyTapChi::inDanhSach() { TapChi::print(); }
