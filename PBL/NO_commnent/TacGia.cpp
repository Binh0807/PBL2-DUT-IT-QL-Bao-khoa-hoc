#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"

TacGia::TacGia() : MaTacGia(""), TenTacGia(""), DonVi(""), Email(""), HocVi(""), VaiTro("") {}

TacGia::TacGia(String maTacGia, String tenTacGia, String donVi, String email, String hocVi, String vaiTro)
{
    setMaTacGia(maTacGia);
    setTenTacGia(tenTacGia);
    setDonVi(donVi);
    setEmail(email);
    setHocVi(hocVi);
    setVaiTro(vaiTro);
}

String TacGia::getMaTacGia() const { return MaTacGia; }
String TacGia::getTenTacGia() const { return TenTacGia; }
String TacGia::getDonVi() const { return DonVi; }
String TacGia::getEmail() const { return Email; }
String TacGia::getHocVi() const { return HocVi; }
String TacGia::getVaiTro() const { return VaiTro; }
bool TacGia::coDonVi() const { return !DonVi.empty(); }

void TacGia::setMaTacGia(String maTacGia)
{
    if (maTacGia.empty()) throw LoiNgoaiLe("Ma tac gia khong duoc de trong");
    MaTacGia = maTacGia;
}

void TacGia::setTenTacGia(String tenTacGia)
{
    if (tenTacGia.empty()) throw LoiNgoaiLe("Ten tac gia khong duoc de trong");
    TenTacGia = tenTacGia;
}

void TacGia::setDonVi(String donVi)
{
    DonVi = donVi;
}

void TacGia::setEmail(String email)
{
    int at = -1;
    for (int i = 0; i < email.size(); i++) {
        if (email[i] == '@') { at = i; break; }
    }
    if (at <= 0 || at == email.size() - 1) throw LoiNgoaiLe("Email khong hop le (phai co dang ten@ten-mien)");
    if (email.hasChar(' ')) throw LoiNgoaiLe("Email khong duoc chua khoang trang");
    Email = email;
}

void TacGia::setHocVi(String hocVi)
{
    if (hocVi.empty()) throw LoiNgoaiLe("Hoc vi cua tac gia khong duoc de trong");
    HocVi = hocVi;
}

void TacGia::setVaiTro(String vaiTro)
{
    if (vaiTro.empty()) throw LoiNgoaiLe("Vai tro cua tac gia khong duoc de trong");
    VaiTro = vaiTro;
}

void TacGia::nhapEmailHopLe(const char* loiNhac)
{
    while (true) {
        String emailMoi = NhapLieu::docDong(loiNhac, false, true);
        try {
            setEmail(emailMoi);
            break;
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) throw;
            NhapLieu::hoiNhapLaiHayThoat(e.what());
        }
    }
}

void TacGia::nhapThongTinVoiMa(const String& maTacGia)
{
    setMaTacGia(maTacGia);
    setTenTacGia(NhapLieu::docDong("Nhap ten tac gia (nhap 0 de thoat): ", false, true));
    setDonVi(NhapLieu::docDong("Nhap don vi cong tac (de trong neu khong co, nhap 0 de thoat): ", true, true));
    nhapEmailHopLe("Nhap email (nhap 0 de thoat): ");
    setHocVi(NhapLieu::docDong("Nhap hoc vi (VD: GS.TS, PGS.TS, TS, ThS, CN - nhap 0 de thoat): ", false, true));
    setVaiTro(NhapLieu::docDong("Nhap vai tro (VD: Tac gia chinh, Dong tac gia, Tac gia lien he - nhap 0 de thoat): ", false, true));
}

void TacGia::Nhapthongtin()
{
    String ma = NhapLieu::docDong("Nhap ma tac gia (nhap 0 de thoat): ", false, true);
    nhapThongTinVoiMa(ma);
}

void TacGia::Xuatthongtin() const
{
    cout << "Ma tac gia  : " << MaTacGia << "\n"
         << "Ten tac gia : " << TenTacGia << "\n"
         << "Hoc vi      : " << HocVi << "\n"
         << "Vai tro     : " << VaiTro << "\n"
         << "Don vi      : " << (coDonVi() ? DonVi : String("(khong co)")) << "\n"
         << "Email       : " << Email << "\n";
}

void TacGia::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAC GIA: ") + MaTacGia);
        DinhDang::inDong2Cot(" 1. Ten tac gia", " 4. Hoc vi");
        DinhDang::inDong2Cot(" 2. Don vi cong tac", " 5. Vai tro");
        DinhDang::inDong2Cot(" 3. Email", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..5): ", 0, 5);
        if (c == 0) break;
        try {
            if (c == 1) {
                String tenMoi = NhapLieu::docDong("Ten moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi ten tac gia?")) setTenTacGia(tenMoi);
            } else if (c == 2) {
                String dvMoi = NhapLieu::docDong("Don vi moi (de trong de xoa, nhap 0 de huy): ", true, true);
                if (NhapLieu::xacNhan("Xac nhan doi don vi cong tac?")) setDonVi(dvMoi);
            } else if (c == 3) {
                TacGia tam = *this;
                tam.nhapEmailHopLe("Email moi (nhap 0 de huy): ");
                if (NhapLieu::xacNhan("Xac nhan doi email?")) setEmail(tam.getEmail());
            } else if (c == 4) {
                String hvMoi = NhapLieu::docDong("Hoc vi moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi hoc vi?")) setHocVi(hvMoi);
            } else if (c == 5) {
                String vtMoi = NhapLieu::docDong("Vai tro moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi vai tro?")) setVaiTro(vtMoi);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    } while (c != 0);
}

String TacGia::getID() const { return MaTacGia; }

String TacGia::toDong() const
{
    return MaTacGia + "|" + TenTacGia + "|" + DonVi + "|" + Email + "|" + HocVi + "|" + VaiTro;
}
