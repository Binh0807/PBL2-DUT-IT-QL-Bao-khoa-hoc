#include "Nguoi.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

bool Nguoi::laEmailHopLe(const String& s)
{
    int at = -1;
    for (int i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == ' ' || c == '\t') return false;
        if (c == '@') {
            if (at >= 0) return false;
            at = i;
        }
    }
    if (at < 1 || at == s.size() - 1) return false;
    int dot = -1;
    for (int i = at + 1; i < s.size(); i++) {
        if (s[i] == '.') dot = i;
    }
    return dot > at + 1 && dot < s.size() - 1;
}

bool Nguoi::laSDTHopLe(const String& s)
{
    int soChuSo = 0;
    for (int i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c >= '0' && c <= '9') { soChuSo++; continue; }
        if (c == '+' && i == 0) continue;
        if (c == ' ' || c == '.' || c == '-') continue;
        return false;
    }
    return soChuSo >= 9 && soChuSo <= 11;
}

namespace {
    String docEmailTuyChon(const String& loiNhac)
    {
        while (true) {
            String s = NhapLieu::docDong(loiNhac, true, true).trim();
            if (s.empty() || Nguoi::laEmailHopLe(s)) return s;
            NhapLieu::hoiNhapLaiHayThoat("Email khong hop le (can dang ten@ten-mien.com, khong co khoang trang)");
        }
    }

    String docSDTTuyChon(const String& loiNhac)
    {
        while (true) {
            String s = NhapLieu::docDong(loiNhac, true, true).trim();
            if (s.empty() || Nguoi::laSDTHopLe(s)) return s;
            NhapLieu::hoiNhapLaiHayThoat("So dien thoai khong hop le (phai co 9-11 chu so)");
        }
    }
}

Nguoi::Nguoi() : HoTen(""), DonVi(""), Email(""), SoDienThoai(""), DiaChi(""), next(nullptr) {}

Nguoi::Nguoi(String ma, String ten, String donVi, String email, String sdt, String diaChi) : next(nullptr)
{
    setMa(ma);
    setTen(ten);
    setDonVi(donVi);
    setEmail(email);
    setSoDienThoai(sdt);
    setDiaChi(diaChi);
}

Nguoi::Nguoi(const Nguoi& other)
    : ThucThe(other), HoTen(other.HoTen), DonVi(other.DonVi), Email(other.Email),
      SoDienThoai(other.SoDienThoai), DiaChi(other.DiaChi), next(nullptr) {}

Nguoi& Nguoi::operator=(const Nguoi& other)
{
    if (this == &other) return *this;
    ThucThe::operator=(other);
    HoTen = other.HoTen;
    DonVi = other.DonVi;
    Email = other.Email;
    SoDienThoai = other.SoDienThoai;
    DiaChi = other.DiaChi;
    return *this;
}

String Nguoi::getMa() const { return MaDinhDanh; }
String Nguoi::getTen() const { return HoTen; }
String Nguoi::getDonVi() const { return DonVi; }
String Nguoi::getEmail() const { return Email; }
String Nguoi::getSoDienThoai() const { return SoDienThoai; }
String Nguoi::getDiaChi() const { return DiaChi; }
Nguoi* Nguoi::getNextNguoi() const { return next; }

String Nguoi::getLienHe() const
{
    String kq = "";
    if (coEmail()) kq = Email;
    if (coSDT()) kq = kq + (kq.empty() ? "" : " | ") + "SDT: " + SoDienThoai;
    if (coDiaChi()) kq = kq + (kq.empty() ? "" : " | ") + "DC: " + DiaChi;
    return kq.empty() ? String("(chua cap nhat)") : kq;
}

bool Nguoi::coDonVi() const { return !DonVi.empty(); }
bool Nguoi::coEmail() const { return !Email.empty(); }
bool Nguoi::coSDT() const { return !SoDienThoai.empty(); }
bool Nguoi::coDiaChi() const { return !DiaChi.empty(); }
bool Nguoi::coLienHe() const { return coEmail() || coSDT() || coDiaChi(); }

void Nguoi::setNextNguoi(Nguoi* n) { next = n; }

void Nguoi::setMa(String ma)
{
    if (ma.empty()) throw LoiNgoaiLe("Ma khong duoc de trong");
    if (ma.hasChar(' ')) throw LoiNgoaiLe("Ma khong duoc chua khoang trang");
    MaDinhDanh = ma;
}

void Nguoi::setTen(String ten) { HoTen = ten; }
void Nguoi::setDonVi(String donVi) { DonVi = donVi; }

void Nguoi::setEmail(String email)
{
    if (!email.empty() && !laEmailHopLe(email)) {
        throw LoiNgoaiLe(String("Email '") + email + "' khong hop le (can dang ten@ten-mien.com)");
    }
    Email = email;
}

void Nguoi::setSoDienThoai(String sdt)
{
    if (!sdt.empty() && !laSDTHopLe(sdt)) {
        throw LoiNgoaiLe(String("So dien thoai '") + sdt + "' khong hop le (phai co 9-11 chu so)");
    }
    SoDienThoai = sdt;
}

void Nguoi::setDiaChi(String diaChi) { DiaChi = diaChi; }

void Nguoi::kiemTraLienHe() const
{
    // Cho phep bo trong cac thong tin khong phai MaDinhDanh (canh bao nhac nho o tang nhap/luu).
}

void Nguoi::nhapLienHe()
{
    cout << DinhDang::MAU_CYAN << "-> Chon hinh thuc quan ly lien he (Enter o moi buoc neu muon bo qua):\n" << DinhDang::MAU_RESET
         << "   1. Chi nhap Email\n"
         << "   2. Chi nhap So dien thoai\n"
         << "   3. Nhap ca Email va So dien thoai\n"
         << "   4. Chi nhap Dia chi\n"
         << "   5. Bo qua tat ca thong tin lien he\n";
    int kenh = NhapLieu::docSo("   Chon (0 de thoat, 1..5): ", 0, 5);
    if (kenh == 0) throw LoiNgoaiLe::taoHuy();

    String email = "";
    String sdt = "";
    String diaChi = "";
    if (kenh == 1 || kenh == 3) {
        email = docEmailTuyChon("Nhap Email (Enter de bo qua, nhap 0 de thoat): ");
    }
    if (kenh == 2 || kenh == 3) {
        sdt = docSDTTuyChon("Nhap So dien thoai (9-11 chu so, Enter de bo qua, nhap 0 de thoat): ");
    }
    if (kenh == 4) {
        diaChi = NhapLieu::docDong("Nhap Dia chi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim();
    } else if (kenh != 5) {
        diaChi = NhapLieu::docDong("Nhap Dia chi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim();
    }

    Email = email;
    SoDienThoai = sdt;
    DiaChi = diaChi;
}

void Nguoi::suaTruongNguoi(int loai)
{
    if (loai == 1) {
        cout << DinhDang::MAU_CYAN << "Ho ten hien tai: " << DinhDang::MAU_RESET
             << (HoTen.empty() ? String("(rong)") : HoTen) << "\n";
        String v = NhapLieu::docDong("Ho ten moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi ho ten?")) setTen(v);
    } else if (loai == 2) {
        cout << DinhDang::MAU_CYAN << "Don vi hien tai: " << DinhDang::MAU_RESET
             << (coDonVi() ? DonVi : String("(chua cap nhat)")) << "\n";
        String v = NhapLieu::docDong("Don vi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi don vi?")) setDonVi(v);
    } else if (loai == 3) {
        cout << DinhDang::MAU_CYAN << "Email hien tai: " << DinhDang::MAU_RESET
             << (coEmail() ? Email : String("(chua cap nhat)")) << "\n";
        String v = docEmailTuyChon("Email moi (Enter de xoa, nhap 0 de huy): ");
        if (NhapLieu::xacNhan("Xac nhan doi email?")) setEmail(v);
    } else if (loai == 4) {
        cout << DinhDang::MAU_CYAN << "So dien thoai hien tai: " << DinhDang::MAU_RESET
             << (coSDT() ? SoDienThoai : String("(chua cap nhat)")) << "\n";
        String v = docSDTTuyChon("So dien thoai moi (Enter de xoa, nhap 0 de huy): ");
        if (NhapLieu::xacNhan("Xac nhan doi so dien thoai?")) setSoDienThoai(v);
    } else if (loai == 5) {
        cout << DinhDang::MAU_CYAN << "Dia chi hien tai: " << DinhDang::MAU_RESET
             << (coDiaChi() ? DiaChi : String("(chua cap nhat)")) << "\n";
        String v = NhapLieu::docDong("Dia chi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi dia chi?")) setDiaChi(v);
    }
}

void Nguoi::Nhapthongtin()
{
    setMa(NhapLieu::docDong("Nhap ma (nhap 0 de thoat): ", false, true).trim());
    setTen(NhapLieu::docDong("Nhap ho ten (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    setDonVi(NhapLieu::docDong("Nhap don vi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    nhapLienHe();
}

void Nguoi::Xuatthongtin() const
{
    cout << "Ma         : " << DinhDang::MAU_CYAN << MaDinhDanh << DinhDang::MAU_RESET << "\n"
         << "Ho ten     : " << (HoTen.empty() ? String("(chua cap nhat)") : HoTen) << "\n"
         << "Don vi     : " << (coDonVi() ? DonVi : String("(chua cap nhat)")) << "\n"
         << "Email      : " << (coEmail() ? Email : String("(chua cap nhat)")) << "\n"
         << "So dien thoai: " << (coSDT() ? SoDienThoai : String("(chua cap nhat)")) << "\n"
         << "Dia chi    : " << (coDiaChi() ? DiaChi : String("(chua cap nhat)")) << "\n";
}

void Nguoi::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inThongTin("\n--- THONG TIN HIEN TAI ---");
        Xuatthongtin();
        DinhDang::inTieuDeMenu(String("SUA THONG TIN: ") + MaDinhDanh);
        DinhDang::inDong2Cot(" 1. Sua ho ten", " 4. Sua so dien thoai");
        DinhDang::inDong2Cot(" 2. Sua don vi", " 5. Sua dia chi");
        DinhDang::inDong2Cot(" 3. Sua email", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..5): ", 0, 5);
        if (c == 0) break;
        try {
            suaTruongNguoi(c);
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String Nguoi::toDong() const
{
    String kq = String("Ma: ") + MaDinhDanh + "\nHo ten: " + HoTen;
    if (coDonVi()) kq = kq + "\nDon vi: " + DonVi;
    if (coEmail()) kq = kq + "\nEmail: " + Email;
    if (coSDT()) kq = kq + "\nSDT: " + SoDienThoai;
    if (coDiaChi()) kq = kq + "\nDia chi: " + DiaChi;
    return kq;
}
