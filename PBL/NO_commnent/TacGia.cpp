#include "TacGia.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

TacGia* TacGia::head = nullptr;
TacGia* TacGia::tail = nullptr;
int TacGia::size = 0;

static const int DO_RONG[6] = { 3, 5, 20, 15, 10, 20 };

TacGia::TacGia() : Nguoi(), DonVi(""), HocVi(""), VaiTro("") {}

TacGia::TacGia(String maTacGia, String tenTacGia, String lienHe, String donVi, String hocVi, String vaiTro)
    : Nguoi(maTacGia, tenTacGia, lienHe)
{
    setDonVi(donVi);
    setHocVi(hocVi);
    setVaiTro(vaiTro);
}

TacGia::TacGia(const TacGia& other)
    : Nguoi(other), DonVi(other.DonVi), HocVi(other.HocVi), VaiTro(other.VaiTro)
{
    setNextNguoi(nullptr);
}

TacGia& TacGia::operator=(const TacGia& other)
{
    if (this == &other) return *this;
    Nguoi::operator=(other);
    DonVi = other.DonVi;
    HocVi = other.HocVi;
    VaiTro = other.VaiTro;
    return *this;
}

TacGia::~TacGia() {}

String TacGia::getDonVi() const { return DonVi; }
String TacGia::getHocVi() const { return HocVi; }
String TacGia::getVaiTro() const { return VaiTro; }
bool TacGia::coDonVi() const { return !DonVi.empty(); }

TacGia* TacGia::getNext() const { return static_cast<TacGia*>(getNextNguoi()); }

void TacGia::setDonVi(String donVi) { DonVi = donVi; }

void TacGia::setHocVi(String hocVi) {
    if (hocVi.empty()) throw LoiNgoaiLe("Hoc vi cua tac gia khong duoc de trong");
    HocVi = hocVi;
}

void TacGia::setVaiTro(String vaiTro) {
    if (vaiTro.empty()) throw LoiNgoaiLe("Vai tro cua tac gia khong duoc de trong");
    VaiTro = vaiTro;
}

void TacGia::nhapThongTinVoiMa(const String& maTacGia) {
    setMa(maTacGia);
    setTen(NhapLieu::docDong("Nhap ten tac gia (nhap 0 de thoat): ", false, true));
    setLienHe(NhapLieu::docDong("Nhap thong tin lien he (SDT/Email, nhap 0 de thoat): ", false, true));
    setHocVi(NhapLieu::docDong("Nhap hoc vi (VD: GS.TS, TS, ThS, CN - nhap 0 de thoat): ", false, true));
    setVaiTro(NhapLieu::docDong("Nhap vai tro (VD: Tac gia chinh, Dong tac gia - nhap 0 de thoat): ", false, true));
    setDonVi(NhapLieu::docDong("Nhap don vi cong tac (de trong neu khong co, nhap 0 de thoat): ", true, true));
}

void TacGia::Nhapthongtin() {
    String ma = NhapLieu::docDong("Nhap ma tac gia (nhap 0 de thoat): ", false, true);
    nhapThongTinVoiMa(ma);
}

void TacGia::Xuatthongtin() const {
    Nguoi::Xuatthongtin();
    cout << "Hoc vi  : " << HocVi << "\n"
         << "Vai tro : " << VaiTro << "\n"
         << "Don vi  : " << (coDonVi() ? DonVi : String("(khong co)")) << "\n";
}

void TacGia::Suathongtin() {
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAC GIA: ") + getMa());
        DinhDang::inDong2Cot(" 1. Thong tin co ban (Ten/LH)", " 3. Sua vai tro");
        DinhDang::inDong2Cot(" 2. Sua hoc vi", " 4. Sua don vi");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..4): ", 0, 4);
        if (c == 0) break;
        try {
            if (c == 1) {
                Nguoi::Suathongtin();
            } else if (c == 2) {
                String v = NhapLieu::docDong("Hoc vi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi hoc vi?")) setHocVi(v);
            } else if (c == 3) {
                String v = NhapLieu::docDong("Vai tro moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi vai tro?")) setVaiTro(v);
            } else if (c == 4) {
                String v = NhapLieu::docDong("Don vi moi (de trong de xoa, nhap 0 de huy): ", true, true);
                if (NhapLieu::xacNhan("Xac nhan doi don vi?")) setDonVi(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

void TacGia::xuatDong(int stt) const {
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(getMa(), DO_RONG[1])
         << " | " << DinhDang::canTrai(getTen(), DO_RONG[2])
         << " | " << DinhDang::canTrai(getLienHe(), DO_RONG[3])
         << " | " << DinhDang::canTrai(HocVi, DO_RONG[4])
         << " | " << DinhDang::canTrai(VaiTro, DO_RONG[5]) << " |\n";
}

String TacGia::toDong() const {
    return Nguoi::toDong() + "|" + DonVi + "|" + HocVi + "|" + VaiTro;
}

TacGia* TacGia::taoNut(const TacGia& tg) {
    TacGia* p = new TacGia(tg);
    p->setNextNguoi(nullptr);
    return p;
}

TacGia* TacGia::timID(const String& maTacGia) {
    for (TacGia* p = head; p; p = p->getNext()) {
        if (p->getMa().equalsIgnoreCase(maTacGia)) return p;
    }
    return nullptr;
}

void TacGia::kiemTra(const TacGia& tg) {
    if (tg.getMa().empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (timID(tg.getMa())) throw LoiNgoaiLe(String("Ma tac gia '") + tg.getMa() + "' da ton tai");
}

void TacGia::chenSau(TacGia* cur, const TacGia& tg) {
    TacGia* p = taoNut(tg);
    p->setNextNguoi(cur->getNext());
    cur->setNextNguoi(p);
    size++;
}

void TacGia::addfirst(const TacGia& tg) {
    kiemTra(tg);
    TacGia* p = taoNut(tg);
    p->setNextNguoi(head);
    head = p;
    if (!tail) tail = p;
    size++;
}

void TacGia::addlast(const TacGia& tg) {
    kiemTra(tg);
    TacGia* p = taoNut(tg);
    if (!head) head = tail = p;
    else { tail->setNextNguoi(p); tail = p; }
    size++;
}

void TacGia::add(int k, const TacGia& tg) {
    if (k < 1 || k > size + 1) throw LoiNgoaiLe(String("Vi tri chen khong hop le"));
    if (k == 1) { addfirst(tg); return; }
    if (k == size + 1) { addlast(tg); return; }
    kiemTra(tg);
    TacGia* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->getNext();
    chenSau(cur, tg);
}

void TacGia::goBo(TacGia* target) {
    if (!target) throw LoiNgoaiLe("Khong tim thay tac gia can xoa");
    for ( BaiBaoKH* b = BaiBaoKH::getHead(); b ; b = b->getNext()){
        if( b -> coTacGia(target -> getMa())){
            throw LoiNgoaiLe(String("Khong the xoa! Tac gia nay dang duoc su dung trong bai bao") + b->getMaBaiBao());
        }
    }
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

void TacGia::removefirst() {
    if (!head) throw LoiNgoaiLe("Danh sach tac gia rong");
    goBo(head);
}

void TacGia::removelast() {
    if (!head) throw LoiNgoaiLe("Danh sach tac gia rong");
    goBo(tail);
}

void TacGia::remove(int k) {
    if (k < 1 || k > size) throw LoiNgoaiLe("Vi tri xoa khong hop le");
    TacGia* cur = head;
    for (int i = 1; i < k; i++) cur = cur->getNext();
    goBo(cur);
}

void TacGia::removeID(const String& maTacGia) {
    TacGia* target = timID(maTacGia);
    if (!target) throw LoiNgoaiLe(String("Khong tim thay tac gia ma '") + maTacGia + "'");
    goBo(target);
}

void TacGia::editID(const String& maTacGia) {
    TacGia* p = timID(maTacGia);
    if (!p) throw LoiNgoaiLe(String("Khong tim thay tac gia ma '") + maTacGia + "'");
    p->Suathongtin();
}

void TacGia::clear() {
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

void TacGia::printHeader() {
    String line = DinhDang::duongKe(DO_RONG, 6);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma TG", DO_RONG[1])
         << " | " << DinhDang::canTrai("Ten tac gia", DO_RONG[2])
         << " | " << DinhDang::canTrai("SDT/Email", DO_RONG[3])
         << " | " << DinhDang::canTrai("Hoc vi", DO_RONG[4])
         << " | " << DinhDang::canTrai("Vai tro", DO_RONG[5]) << " |\n"
         << line;
}

void TacGia::printFooter() {}

void TacGia::print() {
    if (!head) { cout << "Danh sach tac gia hien dang rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (TacGia* p = head; p; p = p->getNext()) p->xuatDong(++stt);
    printFooter();
}