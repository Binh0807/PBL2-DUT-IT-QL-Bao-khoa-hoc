#include "TacGia.h"
#include "BaiBaoKH.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

TacGia* TacGia::head = nullptr;
TacGia* TacGia::tail = nullptr;
int TacGia::size = 0;

static const int DO_RONG[8] = { 3, 5, 18, 6, 15, 22, 4, 19 };

TacGia::TacGia() : Nguoi(), HocVi(""), LinhVuc("") {}

TacGia::TacGia(String maTacGia, String tenTacGia, String donVi, String email, String sdt,
               String diaChi, String hocVi, String linhVuc)
    : Nguoi(maTacGia, tenTacGia, donVi, email, sdt, diaChi)
{
    setHocVi(hocVi);
    setLinhVuc(linhVuc);
}

TacGia::TacGia(const TacGia& other)
    : Nguoi(other), HocVi(other.HocVi), LinhVuc(other.LinhVuc)
{
    setNextNguoi(nullptr);
}

TacGia& TacGia::operator=(const TacGia& other)
{
    if (this == &other) return *this;
    Nguoi::operator=(other);
    HocVi = other.HocVi;
    LinhVuc = other.LinhVuc;
    return *this;
}

TacGia::~TacGia() {}

String TacGia::getMaTacGia() const { return getMa(); }
String TacGia::getHoTen() const { return getTen(); }
String TacGia::getHocVi() const { return HocVi; }
String TacGia::getLinhVuc() const { return LinhVuc; }
String TacGia::getLienHeTomTat() const { return getLienHe(); }
TacGia* TacGia::getNext() const { return static_cast<TacGia*>(getNextNguoi()); }

void TacGia::setHocVi(String hocVi)
{
    if (hocVi.empty()) throw LoiNgoaiLe("Hoc vi cua tac gia khong duoc de trong");
    HocVi = hocVi;
}

void TacGia::setLinhVuc(String linhVuc)
{
    if (linhVuc.empty()) throw LoiNgoaiLe("Linh vuc nghien cuu khong duoc de trong");
    LinhVuc = linhVuc;
}

void TacGia::nhapChiTiet()
{
    setTen(NhapLieu::docDong("Nhap ho ten tac gia (nhap 0 de thoat): ", false, true).trim());
    setHocVi(NhapLieu::docDong("Nhap hoc vi (VD: GS.TS, PGS.TS, TS, ThS, CN - nhap 0 de thoat): ", false, true).trim());
    setLinhVuc(NhapLieu::docDong("Nhap linh vuc nghien cuu (nhap 0 de thoat): ", false, true).trim());
    setDonVi(NhapLieu::docDong("Nhap don vi cong tac (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    nhapLienHe();
}

void TacGia::nhapThongTinVoiMa(const String& maTacGia)
{
    setMa(maTacGia);
    nhapChiTiet();
}

void TacGia::Nhapthongtin()
{
    while (true) {
        String ma = NhapLieu::docDong("Nhap ma tac gia (VD: TG01, nhap 0 de thoat): ", false, true).trim();
        setMa(ma);
        if (!timID(ma)) break;
        cout << "Canh bao: Ma tac gia '" << ma << "' da ton tai trong danh sach!\n"
             << "-> Ban muon: 1. Ghi de tac gia cu   2. Nhap lai ma tac gia   0. Thoat\n";
        int chon = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) {
            cout << "-> Se ghi de len tac gia '" << ma << "' sau khi nhap xong va xac nhan.\n";
            break;
        }
    }
    nhapChiTiet();
}

void TacGia::Xuatthongtin() const
{
    cout << "Ma tac gia   : " << MaDinhDanh << "\n"
         << "Ho ten       : " << HoTen << "\n"
         << "Hoc vi       : " << HocVi << "\n"
         << "Linh vuc     : " << LinhVuc << "\n"
         << "Don vi       : " << (coDonVi() ? DonVi : String("(chua cap nhat)")) << "\n"
         << "Email        : " << (coEmail() ? Email : String("(chua cap nhat)")) << "\n"
         << "So dien thoai: " << (coSDT() ? SoDienThoai : String("(chua cap nhat)")) << "\n"
         << "Dia chi      : " << (coDiaChi() ? DiaChi : String("(chua cap nhat)")) << "\n";
}

void TacGia::xuatChiTietKemBaiBao() const
{
    cout << "======================================================================\n";
    Xuatthongtin();
    int soBB = BaiBaoKH::demBaiBaoCuaTacGia(MaDinhDanh);
    cout << "--- CAC BAI BAO DA GOP MAT (" << soBB << " bai bao) ---\n";
    if (soBB == 0) {
        cout << "  (Chua tham gia bai bao nao trong he thong)\n";
    } else {
        BaiBaoKH::inDanhSachBaiBaoCuaTacGia(MaDinhDanh);
    }
    cout << "======================================================================\n";
}

void TacGia::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAC GIA: ") + getMa());
        DinhDang::inDong2Cot(" 1. Sua ho ten", " 5. Sua email");
        DinhDang::inDong2Cot(" 2. Sua hoc vi", " 6. Sua so dien thoai");
        DinhDang::inDong2Cot(" 3. Sua linh vuc", " 7. Sua dia chi");
        DinhDang::inDong2Cot(" 4. Sua don vi", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..7): ", 0, 7);
        if (c == 0) break;
        try {
            if (c == 2) {
                String v = NhapLieu::docDong("Hoc vi moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi hoc vi?")) setHocVi(v);
            } else if (c == 3) {
                String v = NhapLieu::docDong("Linh vuc moi (nhap 0 de huy): ", false, true).trim();
                if (NhapLieu::xacNhan("Xac nhan doi linh vuc?")) setLinhVuc(v);
            } else {
                int loai = (c == 1) ? 1 : (c == 4) ? 2 : (c == 5) ? 3 : (c == 6) ? 4 : 5;
                suaTruongNguoi(loai);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

void TacGia::xuatDong(int stt) const
{
    int soBB = BaiBaoKH::demBaiBaoCuaTacGia(MaDinhDanh);
    String dsMaBB = BaiBaoKH::danhSachMaBaiBaoCuaTacGia(MaDinhDanh);
    if (dsMaBB.empty()) dsMaBB = "-";
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(getMa(), DO_RONG[1])
         << " | " << DinhDang::canTrai(getTen(), DO_RONG[2])
         << " | " << DinhDang::canTrai(HocVi, DO_RONG[3])
         << " | " << DinhDang::canTrai(coDonVi() ? DonVi : String("-"), DO_RONG[4])
         << " | " << DinhDang::canTrai(getLienHe(), DO_RONG[5])
         << " | " << DinhDang::canPhai(soBB, DO_RONG[6])
         << " | " << DinhDang::canTrai(dsMaBB, DO_RONG[7]) << " |\n";
}

String TacGia::toDong() const
{
    String kq = String("Ma tac gia: ") + MaDinhDanh + "\nHo ten: " + HoTen +
                "\nHoc vi: " + HocVi + "\nLinh vuc: " + LinhVuc;
    if (coDonVi()) kq = kq + "\nDon vi: " + DonVi;
    if (coEmail()) kq = kq + "\nEmail: " + Email;
    if (coSDT()) kq = kq + "\nSDT: " + SoDienThoai;
    if (coDiaChi()) kq = kq + "\nDia chi: " + DiaChi;
    return kq;
}

TacGia* TacGia::taoNut(const TacGia& tg)
{
    TacGia* p = new TacGia(tg);
    p->setNextNguoi(nullptr);
    return p;
}

TacGia* TacGia::timID(const String& maTacGia)
{
    for (TacGia* p = head; p; p = p->getNext()) {
        if (p->getMa().equalsIgnoreCase(maTacGia)) return p;
    }
    return nullptr;
}

void TacGia::kiemTra(const TacGia& tg)
{
    if (tg.getMa().empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (timID(tg.getMa())) throw LoiNgoaiLe(String("Ma tac gia '") + tg.getMa() + "' da ton tai");
}

void TacGia::chenSau(TacGia* cur, const TacGia& tg)
{
    TacGia* p = taoNut(tg);
    p->setNextNguoi(cur->getNext());
    cur->setNextNguoi(p);
    size++;
}

void TacGia::addfirst(const TacGia& tg)
{
    kiemTra(tg);
    TacGia* p = taoNut(tg);
    p->setNextNguoi(head);
    head = p;
    if (!tail) tail = p;
    size++;
}

void TacGia::addFirst(const TacGia& tg) { addfirst(tg); }

void TacGia::addlast(const TacGia& tg)
{
    kiemTra(tg);
    TacGia* p = taoNut(tg);
    if (!head) head = tail = p;
    else { tail->setNextNguoi(p); tail = p; }
    size++;
}

void TacGia::addLast(const TacGia& tg) { addlast(tg); }

void TacGia::add(int k, const TacGia& tg)
{
    if (k < 1 || k > size + 1) throw LoiNgoaiLe("Vi tri chen khong hop le");
    if (k == 1) { addfirst(tg); return; }
    if (k == size + 1) { addlast(tg); return; }
    kiemTra(tg);
    TacGia* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->getNext();
    chenSau(cur, tg);
}

void TacGia::ghiDeHoacThem(const TacGia& tg)
{
    TacGia* p = timID(tg.getMa());
    if (p) *p = tg;
    else addlast(tg);
}

void TacGia::goBo(TacGia* target)
{
    if (!target) throw LoiNgoaiLe("Khong tim thay tac gia can xoa");
    if (target == head) {
        head = head->getNext();
        if (!head) tail = nullptr;
    } else {
        TacGia* cur = head;
        while (cur && cur->getNext() != target) cur = cur->getNext();
        if (!cur) throw LoiNgoaiLe("Loi lien ket danh sach tac gia");
        cur->setNextNguoi(target->getNext());
        if (target == tail) tail = cur;
    }
    delete target;
    size--;
}

void TacGia::removefirst()
{
    if (!head) throw LoiNgoaiLe("Danh sach tac gia rong");
    goBo(head);
}

void TacGia::removelast()
{
    if (!head) throw LoiNgoaiLe("Danh sach tac gia rong");
    goBo(tail);
}

void TacGia::remove(int k)
{
    if (k < 1 || k > size) throw LoiNgoaiLe("Vi tri xoa khong hop le");
    TacGia* cur = head;
    for (int i = 1; i < k; i++) cur = cur->getNext();
    goBo(cur);
}

void TacGia::removeID(const String& maTacGia)
{
    TacGia* target = timID(maTacGia);
    if (!target) throw LoiNgoaiLe(String("Khong tim thay tac gia ma '") + maTacGia + "'");
    goBo(target);
}

void TacGia::editID(const String& maTacGia)
{
    TacGia* p = timID(maTacGia);
    if (!p) throw LoiNgoaiLe(String("Khong tim thay tac gia ma '") + maTacGia + "'");
    p->Suathongtin();
}

void TacGia::clear()
{
    while (head) {
        TacGia* t = head;
        head = head->getNext();
        delete t;
    }
    tail = nullptr;
    size = 0;
}

int TacGia::getSize() { return size; }
bool TacGia::isEmpty() { return head == nullptr; }
TacGia* TacGia::getHead() { return head; }
TacGia* TacGia::getTail() { return tail; }

void TacGia::inTomTatMa()
{
    if (!head) {
        cout << "(Danh sach TacGia hien dang rong)\n";
        return;
    }
    cout << "Danh sach ma Tac gia hien co (" << size << "): ";
    int dem = 0;
    for (TacGia* p = head; p; p = p->getNext()) {
        if (dem > 0) cout << ", ";
        cout << p->getMa();
        dem++;
        if (dem >= 12 && p->getNext()) {
            cout << ", ...";
            break;
        }
    }
    cout << "\n";
}

void TacGia::printHeader()
{
    String line = DinhDang::duongKe(DO_RONG, 8);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma TG", DO_RONG[1])
         << " | " << DinhDang::canTrai("Ho ten", DO_RONG[2])
         << " | " << DinhDang::canTrai("Hoc vi", DO_RONG[3])
         << " | " << DinhDang::canTrai("Don vi", DO_RONG[4])
         << " | " << DinhDang::canTrai("Lien he (Email/SDT/DC)", DO_RONG[5])
         << " | " << DinhDang::canTrai("SoBB", DO_RONG[6])
         << " | " << DinhDang::canTrai("Cac Ma BB gop mat", DO_RONG[7]) << " |\n"
         << line;
}

void TacGia::printFooter() { cout << DinhDang::duongKe(DO_RONG, 8); }

void TacGia::print()
{
    if (!head) { cout << "Danh sach tac gia hien dang rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (TacGia* p = head; p; p = p->getNext()) p->xuatDong(++stt);
    printFooter();
}
