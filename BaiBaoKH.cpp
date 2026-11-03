#include "BaiBaoKH.h"
#include "Search.h"

BaiBaoKH* BaiBaoKH::head = nullptr;
BaiBaoKH* BaiBaoKH::tail = nullptr;
int BaiBaoKH::size = 0;

static String canTrai(const String& s, int w)
{
    if (s.size() > w) return w > 3 ? s.substr(0, w - 3) + "..." : s.substr(0, w);
    return s + String::repeat(' ', w - s.size());
}

static String canPhai(int val, int w)
{
    String s = String::fromInt(val);
    if (s.size() >= w) return s;
    return String::repeat(' ', w - s.size()) + s;
}

// ================= Doi tuong bai bao =================
BaiBaoKH::BaiBaoKH() : TapChi(), TacGia(), MaBaiBao(""), TenBaiBao(""),
    soxuatban(0), tapxuatban(0), namxuatban(0), next(nullptr) {}

BaiBaoKH::BaiBaoKH(String maBaiBao, String tenBaiBao, String tenTapChi, String loaiTapChi,
                   int soXB, int tapXB, int namXB, String nxb, String tacGia)
    : TapChi(tenTapChi, loaiTapChi, nxb), TacGia(tacGia),
      MaBaiBao(maBaiBao), TenBaiBao(tenBaiBao),
      soxuatban(soXB), tapxuatban(tapXB), namxuatban(namXB), next(nullptr) {}

String BaiBaoKH::getMaBaiBao() const { return MaBaiBao; }
String BaiBaoKH::getTenBaiBao() const { return TenBaiBao; }
int BaiBaoKH::getSoxuatban() const { return soxuatban; }
int BaiBaoKH::getTapxuatban() const { return tapxuatban; }
int BaiBaoKH::getNamxuatban() const { return namxuatban; }
BaiBaoKH* BaiBaoKH::getNext() const { return next; }

void BaiBaoKH::setMaBaiBao(String maBaiBao) { MaBaiBao = maBaiBao; }
void BaiBaoKH::setTenBaiBao(String tenBaiBao) { TenBaiBao = tenBaiBao; }
void BaiBaoKH::setSoxuatban(int soXB) { soxuatban = soXB; }
void BaiBaoKH::setTapxuatban(int tapXB) { tapxuatban = tapXB; }
void BaiBaoKH::setNamxuatban(int namXB) { namxuatban = namXB; }

void BaiBaoKH::Nhapthongtin()
{
    cout << "Nhap ma bai bao: ";
    String::getline(cin, MaBaiBao);
    cout << "Nhap ten bai bao: ";
    String::getline(cin, TenBaiBao);
    TapChi::Nhapthongtin();
    cout << "Nhap so xuat ban: "; cin >> soxuatban;
    cout << "Nhap tap xuat ban: "; cin >> tapxuatban;
    cout << "Nhap nam xuat ban: "; cin >> namxuatban;
    TacGia::Nhapthongtin();
}

void BaiBaoKH::Xuatthongtin() const
{
    cout << "-------------------------------------\n"
         << "Ma bai bao  : " << MaBaiBao << "\n"
         << "Ten bai bao : " << TenBaiBao << "\n";
    TapChi::Xuatthongtin();
    cout << "So xuat ban : " << soxuatban << "\n"
         << "Tap xuat ban: " << tapxuatban << "\n"
         << "Nam xuat ban: " << namxuatban << "\n";
    TacGia::Xuatthongtin();
    cout << "-------------------------------------\n";
}

void BaiBaoKH::Suathongtin()
{
    int c = 0;
    do {
        cout << "\n1. Ten bai bao  2. So xuat ban  3. Tap xuat ban  4. Nam xuat ban\n"
             << "5. Thong tin tap chi  6. Tac gia  0. Xong\nChon: ";
        cin >> c;
        switch (c) {
            case 1: cout << "Ten bai bao moi: "; String::getline(cin, TenBaiBao); break;
            case 2: cout << "So xuat ban moi: "; cin >> soxuatban; break;
            case 3: cout << "Tap xuat ban moi: "; cin >> tapxuatban; break;
            case 4: cout << "Nam xuat ban moi: "; cin >> namxuatban; break;
            case 5: TapChi::Suathongtin(); break;
            case 6: TacGia::Suathongtin(); break;
            default: break;
        }
    } while (c != 0);
}

void BaiBaoKH::xuatDong(int stt) const
{
    cout << "| " << canTrai(String::fromInt(stt), 4)
         << " | " << canTrai(MaBaiBao, 7)
         << " | " << canTrai(TenBaiBao, 26)
         << " | " << canTrai(getTenTapChi(), 18)
         << " | " << canTrai(getLoaiTapChi(), 11)
         << " | " << canPhai(soxuatban, 4)
         << " | " << canPhai(tapxuatban, 4)
         << " | " << canPhai(namxuatban, 5)
         << " | " << canTrai(getNXB(), 12)
         << " | " << canTrai(getTacGia(), 18) << " |\n";
}

istream& operator>>(istream& is, BaiBaoKH& bb) { bb.Nhapthongtin(); return is; }
ostream& operator<<(ostream& os, const BaiBaoKH& bb) { bb.Xuatthongtin(); return os; }

BaiBaoKH* BaiBaoKH::taoNut(const BaiBaoKH& bb)
{
    BaiBaoKH* p = new BaiBaoKH(bb);
    p->next = nullptr;
    return p;
}

// ================= Quan ly danh sach =================
int BaiBaoKH::getSize() { return size; }
bool BaiBaoKH::isEmpty() { return head == nullptr; }
BaiBaoKH* BaiBaoKH::getHead() { return head; }
BaiBaoKH* BaiBaoKH::getTail() { return tail; }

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
    BaiBaoKH* p = taoNut(bb);
    p->next = head;
    head = p;
    if (!tail) tail = p;
    size++;
}

void BaiBaoKH::addlast(const BaiBaoKH& bb)
{
    BaiBaoKH* p = taoNut(bb);
    if (!head) head = tail = p;
    else { tail->next = p; tail = p; }
    size++;
}

bool BaiBaoKH::add(int k, const BaiBaoKH& bb)
{
    if (k < 1 || k > size + 1) return false;
    if (k == 1) { addfirst(bb); return true; }
    if (k == size + 1) { addlast(bb); return true; }
    BaiBaoKH* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->next;
    BaiBaoKH* p = taoNut(bb);
    p->next = cur->next;
    cur->next = p;
    size++;
    return true;
}

bool BaiBaoKH::removefirst()
{
    if (!head) return false;
    BaiBaoKH* t = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete t;
    size--;
    return true;
}

bool BaiBaoKH::removelast()
{
    if (!head) return false;
    if (head == tail) return removefirst();
    BaiBaoKH* cur = head;
    while (cur->next != tail) cur = cur->next;
    delete tail;
    tail = cur;
    tail->next = nullptr;
    size--;
    return true;
}

bool BaiBaoKH::remove(int k)
{
    if (k < 1 || k > size) return false;
    if (k == 1) return removefirst();
    if (k == size) return removelast();
    BaiBaoKH* cur = head;
    for (int i = 1; i < k - 1; i++) cur = cur->next;
    BaiBaoKH* t = cur->next;
    cur->next = t->next;
    delete t;
    size--;
    return true;
}

bool BaiBaoKH::removeID(const String& maBaiBao)
{
    BaiBaoKH* target = Search::searchID(maBaiBao);
    if (!target) return false;
    if (target == head) return removefirst();
    BaiBaoKH* cur = head;
    while (cur && cur->next != target) cur = cur->next;
    if (!cur) return false;
    cur->next = target->next;
    if (target == tail) tail = cur;
    delete target;
    size--;
    return true;
}

bool BaiBaoKH::editID(const String& maBaiBao)
{
    BaiBaoKH* p = Search::searchID(maBaiBao);
    if (!p) return false;
    p->Suathongtin();
    return true;
}

// ================= In danh sach =================
void BaiBaoKH::printHeader()
{
    String line = "+------+---------+----------------------------+--------------------+-------------+------+------+-------+--------------+--------------------+\n";
    cout << line
         << "| " << canTrai("STT", 4)
         << " | " << canTrai("Ma", 7)
         << " | " << canTrai("Ten bai bao", 26)
         << " | " << canTrai("Tap chi", 18)
         << " | " << canTrai("Loai", 11)
         << " | " << canTrai("So", 4)
         << " | " << canTrai("Tap", 4)
         << " | " << canTrai("Nam", 5)
         << " | " << canTrai("NXB", 12)
         << " | " << canTrai("Tac gia", 18) << " |\n" << line;
}

void BaiBaoKH::printFooter()
{
    cout << "+------+---------+----------------------------+--------------------+-------------+------+------+-------+--------------+--------------------+\n";
}

void BaiBaoKH::print()
{
    if (!head) { cout << "Danh sach rong!\n"; return; }
    printHeader();
    int stt = 0;
    for (BaiBaoKH* p = head; p; p = p->next) p->xuatDong(++stt);
    printFooter();
}
