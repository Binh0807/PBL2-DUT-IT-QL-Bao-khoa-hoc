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
    String docEmailHopLe(const String& loiNhac)
    {
        while (true) {
            String s = NhapLieu::docDong(loiNhac, false, true).trim();
            if (Nguoi::laEmailHopLe(s)) return s;
            NhapLieu::hoiNhapLaiHayThoat("Email khong hop le (can dang ten@ten-mien.com, khong co khoang trang)");
        }
    }

    String docSDTHopLe(const String& loiNhac)
    {
        while (true) {
            String s = NhapLieu::docDong(loiNhac, false, true).trim();
            if (Nguoi::laSDTHopLe(s)) return s;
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
    kiemTraLienHe();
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

void Nguoi::setNextNguoi(Nguoi* n) { next = n; }

void Nguoi::setMa(String ma)
{
    if (ma.empty()) throw LoiNgoaiLe("Ma khong duoc de trong");
    if (ma.hasChar(' ')) throw LoiNgoaiLe("Ma khong duoc chua khoang trang");
    MaDinhDanh = ma;
}

void Nguoi::setTen(String ten)
{
    if (ten.empty()) throw LoiNgoaiLe("Ho ten khong duoc de trong");
    HoTen = ten;
}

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
    if (Email.empty() && SoDienThoai.empty() && DiaChi.empty()) {
        throw LoiNgoaiLe("Phai co it nhat mot thong tin lien he (Email, So dien thoai hoac Dia chi)");
    }
}

void Nguoi::nhapLienHe()
{
    cout << "-> Chon hinh thuc quan ly lien he:\n"
         << "   1. Chi nhap Email\n"
         << "   2. Chi nhap So dien thoai\n"
         << "   3. Nhap ca Email va So dien thoai\n"
         << "   4. Chi nhap Dia chi\n";
    int kenh = NhapLieu::docSo("   Chon (0 de thoat, 1..4): ", 0, 4);
    if (kenh == 0) throw LoiNgoaiLe::taoHuy();

    String email = "";
    String sdt = "";
    String diaChi = "";
    if (kenh == 1 || kenh == 3) email = docEmailHopLe("Nhap Email (nhap 0 de thoat): ");
    if (kenh == 2 || kenh == 3) sdt = docSDTHopLe("Nhap So dien thoai (9-11 chu so, nhap 0 de thoat): ");
    if (kenh == 4) diaChi = NhapLieu::docDong("Nhap Dia chi (nhap 0 de thoat): ", false, true).trim();
    else diaChi = NhapLieu::docDong("Nhap Dia chi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim();

    Email = email;
    SoDienThoai = sdt;
    DiaChi = diaChi;
}

void Nguoi::suaTruongNguoi(int loai)
{
    if (loai == 1) {
        String v = NhapLieu::docDong("Ho ten moi (nhap 0 de huy): ", false, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi ho ten?")) setTen(v);
    } else if (loai == 2) {
        String v = NhapLieu::docDong("Don vi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi don vi?")) setDonVi(v);
    } else if (loai == 3) {
        String v;
        while (true) {
            v = NhapLieu::docDong("Email moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
            if (v.empty() || laEmailHopLe(v)) break;
            NhapLieu::hoiNhapLaiHayThoat("Email khong hop le (can dang ten@ten-mien.com)");
        }
        if (NhapLieu::xacNhan("Xac nhan doi email?")) {
            String cu = Email;
            Email = v;
            try { kiemTraLienHe(); } catch (const LoiNgoaiLe&) { Email = cu; throw; }
        }
    } else if (loai == 4) {
        String v;
        while (true) {
            v = NhapLieu::docDong("So dien thoai moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
            if (v.empty() || laSDTHopLe(v)) break;
            NhapLieu::hoiNhapLaiHayThoat("So dien thoai khong hop le (phai co 9-11 chu so)");
        }
        if (NhapLieu::xacNhan("Xac nhan doi so dien thoai?")) {
            String cu = SoDienThoai;
            SoDienThoai = v;
            try { kiemTraLienHe(); } catch (const LoiNgoaiLe&) { SoDienThoai = cu; throw; }
        }
    } else if (loai == 5) {
        String v = NhapLieu::docDong("Dia chi moi (Enter de xoa, nhap 0 de huy): ", true, true).trim();
        if (NhapLieu::xacNhan("Xac nhan doi dia chi?")) {
            String cu = DiaChi;
            DiaChi = v;
            try { kiemTraLienHe(); } catch (const LoiNgoaiLe&) { DiaChi = cu; throw; }
        }
    }
}

void Nguoi::Nhapthongtin()
{
    setMa(NhapLieu::docDong("Nhap ma (nhap 0 de thoat): ", false, true).trim());
    setTen(NhapLieu::docDong("Nhap ho ten (nhap 0 de thoat): ", false, true).trim());
    setDonVi(NhapLieu::docDong("Nhap don vi (Enter de bo qua, nhap 0 de thoat): ", true, true).trim());
    nhapLienHe();
}

void Nguoi::Xuatthongtin() const
{
    cout << "Ma         : " << MaDinhDanh << "\n"
         << "Ho ten     : " << HoTen << "\n"
         << "Don vi     : " << (coDonVi() ? DonVi : String("(chua cap nhat)")) << "\n"
         << "Email      : " << (coEmail() ? Email : String("(chua cap nhat)")) << "\n"
         << "So dien thoai: " << (coSDT() ? SoDienThoai : String("(chua cap nhat)")) << "\n"
         << "Dia chi    : " << (coDiaChi() ? DiaChi : String("(chua cap nhat)")) << "\n";
}

void Nguoi::Suathongtin()
{
    int c = -1;
    do {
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
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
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
