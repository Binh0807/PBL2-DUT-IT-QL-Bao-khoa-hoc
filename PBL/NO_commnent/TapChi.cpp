#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include"BaiBaoKH.h"

TapChi* TapChi::head = nullptr;
TapChi* TapChi::tail = nullptr;
int TapChi::size = 0;

static const int DO_RONG[5] = { 3, 6, 32, 10, 18 };

static void kiemTraKhongRong(const String& giaTri, const char* tenTruong)
{
    if (giaTri.empty()) throw LoiNgoaiLe(String(tenTruong) + " khong duoc de trong");
}

TapChi::TapChi() : MaTapChi(""), TenTapChi(""), LoaiTapChi(""), NXB(""), next(nullptr) {}

TapChi::TapChi(String maTapChi, String tenTapChi, String loaiTapChi, String nxb)
    : next(nullptr)
{
    setMaTapChi(maTapChi);
    setTenTapChi(tenTapChi);
    setLoaiTapChi(loaiTapChi);
    setNXB(nxb);
}

TapChi::TapChi(const TapChi& other)
    : ThucThe(other), MaTapChi(other.MaTapChi), TenTapChi(other.TenTapChi),
      LoaiTapChi(other.LoaiTapChi), NXB(other.NXB), next(nullptr)
{
}

TapChi& TapChi::operator=(const TapChi& other)
{
    if (this == &other) return *this;
    MaTapChi = other.MaTapChi;
    TenTapChi = other.TenTapChi;
    LoaiTapChi = other.LoaiTapChi;
    NXB = other.NXB;
    return *this;
}

TapChi::~TapChi() {}

String TapChi::getMaTapChi() const { return MaTapChi; }
String TapChi::getTenTapChi() const { return TenTapChi; }
String TapChi::getLoaiTapChi() const { return LoaiTapChi; }
String TapChi::getNXB() const { return NXB; }
TapChi* TapChi::getNext() const { return next; }

void TapChi::setMaTapChi(String maTapChi)
{
    kiemTraKhongRong(maTapChi, "Ma tap chi");
    if (maTapChi.hasChar(' ')) throw LoiNgoaiLe("Ma tap chi khong duoc chua khoang trang");
    MaTapChi = maTapChi;
}
void TapChi::setTenTapChi(String tenTapChi) { kiemTraKhongRong(tenTapChi, "Ten tap chi"); TenTapChi = tenTapChi; }
void TapChi::setLoaiTapChi(String loaiTapChi) { kiemTraKhongRong(loaiTapChi, "Loai tap chi"); LoaiTapChi = loaiTapChi; }
void TapChi::setNXB(String nxb) { kiemTraKhongRong(nxb, "Nha xuat ban"); NXB = nxb; }

void TapChi::Nhapthongtin()
{
    setMaTapChi(NhapLieu::docDong("Nhap ma tap chi (nhap 0 de thoat): ", false, true));
    setTenTapChi(NhapLieu::docDong("Nhap ten tap chi (nhap 0 de thoat): ", false, true));
    setLoaiTapChi(NhapLieu::docDong("Nhap loai tap chi (nhap 0 de thoat): ", false, true));
    setNXB(NhapLieu::docDong("Nhap nha xuat ban (nhap 0 de thoat): ", false, true));
}

void TapChi::Xuatthongtin() const
{
    cout << "Ma tap chi  : " << MaTapChi << "\n"
         << "Ten tap chi : " << TenTapChi << "\n"
         << "Loai tap chi: " << LoaiTapChi << "\n"
         << "Nha xuat ban: " << NXB << "\n";
}

void TapChi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAP CHI: ") + MaTapChi);
        DinhDang::inDong2Cot(" 1. Ten tap chi", " 3. Nha xuat ban");
        DinhDang::inDong2Cot(" 2. Loai tap chi", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..3): ", 0, 3);
        if (c == 0) break;
        try {
            if (c == 1) {
                String v = NhapLieu::docDong("Ten tap chi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi ten tap chi?")) setTenTapChi(v);
            } else if (c == 2) {
                String v = NhapLieu::docDong("Loai tap chi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi loai tap chi?")) setLoaiTapChi(v);
            } else if (c == 3) {
                String v = NhapLieu::docDong("Nha xuat ban moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi nha xuat ban?")) setNXB(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

void TapChi::xuatDong(int stt) const
{
    cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG[0])
         << " | " << DinhDang::canTrai(MaTapChi, DO_RONG[1])
         << " | " << DinhDang::canTrai(TenTapChi, DO_RONG[2])
         << " | " << DinhDang::canTrai(LoaiTapChi, DO_RONG[3])
         << " | " << DinhDang::canTrai(NXB, DO_RONG[4]) << " |\n";
}

String TapChi::getID() const { return MaTapChi; }

String TapChi::toDong() const
{
    return MaTapChi + "|" + TenTapChi + "|" + LoaiTapChi + "|" + NXB;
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
        if (p->MaTapChi.equalsIgnoreCase(maTapChi)) return p;
    }
    return nullptr;
}

void TapChi::kiemTra(const TapChi& tc)
{
    if (tc.MaTapChi.empty()) throw LoiNgoaiLe("Ma tap chi khong duoc de trong");
    if (timID(tc.MaTapChi)) {
        throw LoiNgoaiLe(String("Ma tap chi '") + tc.MaTapChi + "' da ton tai");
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

void TapChi::addlast(const TapChi& tc)
{
    kiemTra(tc);
    TapChi* p = taoNut(tc);
    if (!head) head = tail = p;
    else { tail->next = p; tail = p; }
    size++;
}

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

void TapChi::goBo(TapChi* target)
{
    if (!target) throw LoiNgoaiLe("Khong tim thay tap chi can xoa");
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b ; b =b->getNext()){
        if ( b->getMaTapChi() . equalsIgnoreCase(target->getMaTapChi())) {
            throw LoiNgoaiLe(String("Khong the xoa! Tap chi nay dang duoc su dung trong bai bao ") + b->getMaBaiBao());
        }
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

void TapChi::printHeader()
{
    String line = DinhDang::duongKe(DO_RONG, 5);
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG[0])
         << " | " << DinhDang::canTrai("Ma TC", DO_RONG[1])
         << " | " << DinhDang::canTrai("Ten tap chi", DO_RONG[2])
         << " | " << DinhDang::canTrai("Loai TC", DO_RONG[3])
         << " | " << DinhDang::canTrai("Nha xuat ban", DO_RONG[4]) << " |\n"
         << line;
}

void TapChi::printFooter()
{
    cout << DinhDang::duongKe(DO_RONG, 5);
}

void TapChi::print()
{
    if (!head) { cout << "Danh sach tap chi rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (TapChi* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
