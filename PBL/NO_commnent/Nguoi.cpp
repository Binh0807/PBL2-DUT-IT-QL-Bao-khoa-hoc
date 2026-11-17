#include "Nguoi.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

Nguoi::Nguoi() : Ma(""), Ten(""), LienHe(""), next(nullptr) {}

Nguoi::Nguoi(String ma, String ten, String lienHe) : next(nullptr) {
    setMa(ma);
    setTen(ten);
    setLienHe(lienHe);
}

Nguoi::Nguoi(const Nguoi& other) 
    : ThucThe(other), Ma(other.Ma), Ten(other.Ten), LienHe(other.LienHe), next(nullptr) {}

Nguoi& Nguoi::operator=(const Nguoi& other) {
    if (this == &other) return *this;
    Ma = other.Ma;
    Ten = other.Ten;
    LienHe = other.LienHe;
    return *this;
}

String Nguoi::getMa() const { return Ma; }
String Nguoi::getTen() const { return Ten; }
String Nguoi::getLienHe() const { return LienHe; }
Nguoi* Nguoi::getNextNguoi() const { return next; }

void Nguoi::setNextNguoi(Nguoi* n) { next = n; }

void Nguoi::setMa(String ma) {
    if (ma.empty()) throw LoiNgoaiLe("Ma khong duoc de trong");
    if (ma.hasChar(' ')) throw LoiNgoaiLe("Ma khong duoc chua khoang trang");
    Ma = ma;
}

void Nguoi::setTen(String ten) {
    if (ten.empty()) throw LoiNgoaiLe("Ten khong duoc de trong");
    Ten = ten;
}

void Nguoi::setLienHe(String lienHe) {
    if (lienHe.empty()) throw LoiNgoaiLe("Thong tin lien he khong duoc de trong");
    LienHe = lienHe; 
}

String Nguoi::getID() const { return Ma; }

void Nguoi::Nhapthongtin() {
    setMa(NhapLieu::docDong("Nhap ma: ", false, true));
    setTen(NhapLieu::docDong("Nhap ho ten: ", false, true));
    setLienHe(NhapLieu::docDong("Nhap thong tin lien he (SDT/Email): ", false, true));
}

void Nguoi::Xuatthongtin() const {
    cout << "Ma      : " << Ma << "\n"
         << "Ten     : " << Ten << "\n"
         << "Lien he : " << LienHe << "\n";
}

void Nguoi::Suathongtin() {
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN CO BAN: ") + Ma);
        DinhDang::inDong2Cot(" 1. Sua ten", " 2. Sua thong tin lien he");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Hoan tat");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon: ", 0, 2);
        try {
            if (c == 1) {
                String v = NhapLieu::docDong("Ten moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi ten?")) setTen(v);
            } else if (c == 2) {
                String v = NhapLieu::docDong("Lien he moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi thong tin lien he?")) setLienHe(v);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String Nguoi::toDong() const {
    return Ma + "|" + Ten + "|" + LienHe;
}