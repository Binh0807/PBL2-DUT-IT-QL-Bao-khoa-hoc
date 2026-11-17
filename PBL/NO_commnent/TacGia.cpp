#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "TacGia.h"

TacGia::TacGia() : Nguoi(), DonVi(""), HocVi(""), VaiTro("") {}

TacGia::TacGia(String maTacGia, String tenTacGia, String lienHe, String donVi, String hocVi, String vaiTro)
    : Nguoi(maTacGia, tenTacGia, lienHe)
{
    setDonVi(donVi);
    setHocVi(hocVi);
    setVaiTro(vaiTro);
}

String TacGia::getDonVi() const { return DonVi; }
String TacGia::getHocVi() const { return HocVi; }
String TacGia::getVaiTro() const { return VaiTro; }
bool TacGia::coDonVi() const { return !DonVi.empty(); }

void TacGia::setDonVi(String donVi)
{
    DonVi = donVi;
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

void TacGia::nhapThongTinVoiMa(const String& maTacGia)
{
    setMa(maTacGia);
    setTen(NhapLieu::docDong("Nhap ten tac gia (nhap 0 de thoat): ", false, true));
    setLienHe(NhapLieu::docDong("Nhap thong tin lien he - Email/SDT (nhap 0 de thoat): ", false, true));
    setDonVi(NhapLieu::docDong("Nhap don vi cong tac (de trong neu khong co, nhap 0 de thoat): ", true, true));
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
    Nguoi::Xuatthongtin();
    cout << "Hoc vi      : " << HocVi << "\n"
         << "Vai tro     : " << VaiTro << "\n"
         << "Don vi      : " << (coDonVi() ? DonVi : String("(khong co)")) << "\n";
}

void TacGia::Suathongtin()
{
    int c = -1;
    do {
        DinhDang::inTieuDeMenu(String("SUA THONG TIN TAC GIA: ") + getMa());
        DinhDang::inDong2Cot(" 1. Ten tac gia", " 4. Hoc vi");
        DinhDang::inDong2Cot(" 2. Don vi cong tac", " 5. Vai tro");
        DinhDang::inDong2Cot(" 3. Thong tin lien he", " 0. Quay lai");
        DinhDang::inChanMenu();
        c = NhapLieu::docSo("Chon truong can sua (0..5): ", 0, 5);
        if (c == 0) break;
        try {
            if (c == 1) {
                String tenMoi = NhapLieu::docDong("Ten moi (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi ten tac gia?")) setTen(tenMoi);
            } else if (c == 2) {
                String dvMoi = NhapLieu::docDong("Don vi moi (de trong de xoa, nhap 0 de huy): ", true, true);
                if (NhapLieu::xacNhan("Xac nhan doi don vi cong tac?")) setDonVi(dvMoi);
            } else if (c == 3) {
                String lhMoi = NhapLieu::docDong("Lien he moi - Email/SDT (nhap 0 de huy): ", false, true);
                if (NhapLieu::xacNhan("Xac nhan doi thong tin lien he?")) setLienHe(lhMoi);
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

String TacGia::toDong() const
{
    return Nguoi::toDong() + "|" + DonVi + "|" + HocVi + "|" + VaiTro;
}
