#include"String.h"
#include"LoiNgoaiLe.h"
#include"NhapLieu.h"
#include"Nguoi.h"
#include"DinhDang.h"

Nguoi::Nguoi() : Ma("") , Ten(""), LienHe("")
{
}

Nguoi::Nguoi(String ma, String ten, String lienHe)
{
    setMa(ma);
    setTen(ten);
    setLienHe(lienHe);
}
String Nguoi::getMa() const {return Ma;}
String Nguoi::getTen() const { return Ten; }
String Nguoi::getLienHe() const { return LienHe; }

void Nguoi::setMa(String ma)
{
    if (ma.empty()) throw LoiNgoaiLe("Ma khong duoc de trong");
    if (ma.hasChar(' ')) throw LoiNgoaiLe("Ma khong duoc chua khoang trang");
    Ma = ma;
}

void Nguoi::setTen(String ten) {
    if( ten.empty()) throw LoiNgoaiLe("Ten khong duoc de trong");
    Ten = ten;
}
void Nguoi::setLienHe(String lienHe){
    if (lienHe.empty()) throw LoiNgoaiLe("Thong tin lien he khong duoc de trong");
    LienHe = lienHe;
}
String Nguoi::getID() const { return ma ;}
void Nguoi::Nhapthongtin(){
    setMa(NhapLieu::docDong("Nhap ma: ", false, true));
    setTen(NhapLieu::docDong("Nhap ho ten:" , false, true));
    setLienHe(NhapLieu::docDong("Nhap thong tin lien he (Email/SDT) : "), false, true);
}
void Nguoi::Xuatthongtin(){
    cout << "Ma      : " << Ma << "\n"
         << "Ten     : " << Ten << "\n"
         << "Lien he : " << LienHe << "\n";
}
void Nguoi::Suathongtin(){
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN CO BAN: ") + Ma);
        DinhDang::inDong2Cot(" 1. Sua ten", " 2. Sua thong tin lien he");
        DinhDang::inDong1Cot(" 0. Hoan tat");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon: ", 0, 2);
        try {
            if (c == 1) setTen(NhapLieu::docDong("Ten moi: ", false, true));
            else if (c == 2) setLienHe(NhapLieu::docDong("Lien he moi: ", false, true));
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
        }
    } while (c != 0);
}
String Nguoi::toDong() const{
    return Ma + "|" + Ten + "|" + LienHe;
}
