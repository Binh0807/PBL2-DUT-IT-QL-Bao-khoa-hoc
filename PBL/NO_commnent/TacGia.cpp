#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TacGia.h"

TacGia::TacGia() : MaTacGia(""), TenTacGia(""), DonVi(""), Email("") {}

TacGia::TacGia(String maTacGia, String tenTacGia, String donVi, String email)
{
    setMaTacGia(maTacGia);
    setTenTacGia(tenTacGia);
    setDonVi(donVi);
    setEmail(email);
}

String TacGia::getMaTacGia() const { return MaTacGia; }
String TacGia::getTenTacGia() const { return TenTacGia; }
String TacGia::getDonVi() const { return DonVi; }
String TacGia::getEmail() const { return Email; }
bool TacGia::coDonVi() const { return !DonVi.empty(); }

void TacGia::setMaTacGia(String maTacGia) {
    if (maTacGia.empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    if (maTacGia.hasChar(' ')) throw LoiNgoaiLe("Ma tac gia khong duoc chua khoang trang");
    MaTacGia = maTacGia;
}

void TacGia::setTenTacGia(String tenTacGia) {
    if (tenTacGia.empty()) throw LoiNgoaiLe("Ten tac gia khong duoc de trong");
    TenTacGia = tenTacGia;
}

void TacGia::setDonVi(String donVi) { DonVi = donVi; }

void TacGia::setEmail(String email) {
    int at = -1;
    for (int i = 0; i < email.size(); i++) {
        if (email[i] == '@') { at = i; break; }
    }
    if (at <= 0 || at == email.size() - 1) throw LoiNgoaiLe("Email khong hop le");
    if (email.hasChar(' ')) throw LoiNgoaiLe("Email khong duoc chua khoang trang");
    Email = email;
}

void TacGia::Nhapthongtin() {
    setMaTacGia(NhapLieu::docDong("Nhap ma tac gia: ", false));
    setTenTacGia(NhapLieu::docDong("Nhap ten tac gia: ", false));
    setDonVi(NhapLieu::docDong("Nhap don vi cong tac (de trong neu khong co): ", true));
    setEmail(NhapLieu::docDong("Nhap email: ", false));
}

void TacGia::Xuatthongtin() const {
    cout << "Ma tac gia  : " << MaTacGia << "\n"
         << "Ten tac gia : " << TenTacGia << "\n"
         << "Don vi      : " << (coDonVi() ? DonVi : String("(khong co)")) << "\n"
         << "Email       : " << Email << "\n";
}

void TacGia::Suathongtin() {
    int c = -1;
    do {
        try {
            DinhDang::inTieuDeMenu("SUA THONG TIN TAC GIA");
            DinhDang::inDong2Cot(" 1. Ten tac gia", " 3. Email");
            DinhDang::inDong2Cot(" 2. Don vi cong tac", " 0. Hoan tat");
            DinhDang::inChanMenu();
            c = NhapLieu::docSo("Chon: ", 0, 3);
            switch (c) {
                case 1: setTenTacGia(NhapLieu::docDong("Ten moi: ", false)); break;
                case 2: setDonVi(NhapLieu::docDong("Don vi moi: ", true)); break;
                case 3: setEmail(NhapLieu::docDong("Email moi: ", false)); break;
                default: break;
            }
        } catch (const LoiNgoaiLe& e) {
            cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
            c = -1;
        }
    } while (c != 0);
}

String TacGia::getID() const { return MaTacGia; }
String TacGia::toDong() const {
    return MaTacGia + "|" + TenTacGia + "|" + DonVi + "|" + Email;
}