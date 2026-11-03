#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Search.h"
#include "Sort.h"
#include "ThongKe.h"
#include "DuLieuFile.h"

static const char* FILE_MAC_DINH = "dulieu_mau.txt";

static void hienMenu()
{
    String tieuDe = String("QUAN LY BAI BAO KHOA HOC (Hien co: ") +
                    String::fromInt(BaiBaoKH::getSize()) + " bai bao)";
    DinhDang::inTieuDeMenu(tieuDe);
    DinhDang::inDong2Cot("[ HIEN THI & THEM / CHEN ]",      "[ CAP NHAT & THONG KE ]");
    DinhDang::inDong2Cot(" 1. In danh sach bai bao",        " 8. Xoa bai bao");
    DinhDang::inDong2Cot(" 2. Them vao dau danh sach",      " 9. Sua thong tin bai bao");
    DinhDang::inDong2Cot(" 3. Them vao cuoi danh sach",     "10. Thong ke so luong bai bao");
    DinhDang::inDong2Cot(" 4. Chen tai vi tri bat ky",      "---------------------------------");
    DinhDang::inDong2Cot(" 5. Chen theo thu tu sap xep",    "[ DU LIEU FILE & HE THONG ]");
    DinhDang::inDong2Cot("---------------------------------", "11. Export du lieu ra file");
    DinhDang::inDong2Cot("[ TRA CUU & SAP XEP ]",           "12. Nap lai du lieu tu file");
    DinhDang::inDong2Cot(" 6. Tim kiem bai bao",            "13. Nap them du lieu tu file");
    DinhDang::inDong2Cot(" 7. Sap xep danh sach",           " 0. Thoat chuong trinh");
    DinhDang::inChanMenu();
}

static void xemChiTiet(const ThucThe& doiTuong)
{
    doiTuong.Xuatthongtin();
}

static void nhapBaiBaoMoi(BaiBaoKH& bb)
{
    ThucThe& t = bb;
    t.Nhapthongtin();
}

static void chucNangThem(bool dau)
{
    BaiBaoKH bb;
    nhapBaiBaoMoi(bb);
    if (dau) BaiBaoKH::addfirst(bb);
    else BaiBaoKH::addlast(bb);
    cout << "Da them bai bao '" << bb.getMaBaiBao() << "'.\n";
}

static void chucNangChenViTri()
{
    int k = NhapLieu::docSo(String("Nhap vi tri can chen (1..") + String::fromInt(BaiBaoKH::getSize() + 1) + "): ",
                            1, BaiBaoKH::getSize() + 1);
    BaiBaoKH bb;
    nhapBaiBaoMoi(bb);
    BaiBaoKH::add(k, bb);
    cout << "Da chen bai bao '" << bb.getMaBaiBao() << "' tai vi tri " << k << ".\n";
}

static void hienTieuChi()
{
    DinhDang::inTieuDeMenu("CHON TIEU CHI SAP XEP");
    DinhDang::inDong2Cot(" 1. Ma bai bao",            " 5. Ten tap chi");
    DinhDang::inDong2Cot(" 2. Ten bai bao",           " 6. Nha xuat ban");
    DinhDang::inDong2Cot(" 3. Ma tac gia (dau tien)", " 7. Nam xuat ban");
    DinhDang::inDong2Cot(" 4. Ma tap chi",            "");
    DinhDang::inChanMenu();
}

static void chucNangChenCoThuTu()
{
    hienTieuChi();
    int tc = NhapLieu::docSo("Chon tieu chi sap xep (1..7): ", 1, 7);
    bool tang = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan): ", 1, 2) == 1;
    BaiBaoKH bb;
    nhapBaiBaoMoi(bb);
    Sort::addSorted(bb, tc, tang);
    cout << "Da chen bai bao '" << bb.getMaBaiBao() << "' theo thu tu.\n";
}

static void chucNangTimKiem()
{
    DinhDang::inTieuDeMenu("TIM KIEM BAI BAO THEO TIEU CHI");
    DinhDang::inDong2Cot(" 1. Ma bai bao",      " 6. Ma tap chi");
    DinhDang::inDong2Cot(" 2. Ten bai bao",     " 7. Ten tap chi");
    DinhDang::inDong2Cot(" 3. Ma tac gia",      " 8. Nha xuat ban");
    DinhDang::inDong2Cot(" 4. Ten tac gia",     " 9. Nam xuat ban");
    DinhDang::inDong2Cot(" 5. Don vi cong tac", "");
    DinhDang::inChanMenu();
    int c = NhapLieu::docSo("Chon tieu chi tim kiem (1..9): ", 1, 9);
    int soKq = 0;
    if (c == 9) {
        soKq = Search::searchYear(NhapLieu::docSo("Nhap nam xuat ban: ", 1900, 2100));
    } else {
        String key = NhapLieu::docDong("Nhap tu khoa: ", false);
        switch (c) {
            case 1: {
                BaiBaoKH* p = Search::searchID(key);
                if (p) { xemChiTiet(*p); soKq = 1; }
                break;
            }
            case 2: soKq = Search::searchName(key); break;
            case 3: soKq = Search::searchAuthorID(key); break;
            case 4: soKq = Search::searchAuthorName(key); break;
            case 5: soKq = Search::searchAuthorUnit(key); break;
            case 6: soKq = Search::searchJournalID(key); break;
            case 7: soKq = Search::searchJournalName(key); break;
            default: soKq = Search::searchPublisher(key); break;
        }
    }
    if (soKq == 0) cout << "Khong tim thay mau tin phu hop.\n";
    else cout << "Tim thay " << soKq << " mau tin.\n";
}

static void chucNangSapXep()
{
    hienTieuChi();
    int tc = NhapLieu::docSo("Chon tieu chi sap xep (1..7): ", 1, 7);
    bool tang = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan): ", 1, 2) == 1;
    Sort::sort(tc, tang);
    cout << "Da sap xep danh sach.\n";
    BaiBaoKH::print();
}

static void chucNangXoa()
{
    DinhDang::inTieuDeMenu("XOA BAI BAO");
    DinhDang::inDong2Cot(" 1. Xoa phan tu dau",     " 4. Xoa theo ma bai bao");
    DinhDang::inDong2Cot(" 2. Xoa phan tu cuoi",    " 5. Xoa toan bo danh sach");
    DinhDang::inDong2Cot(" 3. Xoa tai vi tri bat ky", "");
    DinhDang::inChanMenu();
    int c = NhapLieu::docSo("Chon (1..5): ", 1, 5);
    switch (c) {
        case 1: BaiBaoKH::removefirst(); break;
        case 2: BaiBaoKH::removelast(); break;
        case 3: BaiBaoKH::remove(NhapLieu::docSo(String("Nhap vi tri (1..") + String::fromInt(BaiBaoKH::getSize()) + "): ",
                                                 1, BaiBaoKH::getSize() > 0 ? BaiBaoKH::getSize() : 1)); break;
        case 4: BaiBaoKH::removeID(NhapLieu::docDong("Nhap ma bai bao can xoa: ", false)); break;
        default: BaiBaoKH::clear(); break;
    }
    cout << "Da xoa. So bai bao con lai: " << BaiBaoKH::getSize() << "\n";
}

static void chucNangSua()
{
    String ma = NhapLieu::docDong("Nhap ma bai bao can sua: ", false);
    BaiBaoKH* p = Search::searchID(ma);
    if (!p) throw LoiNgoaiLe(String("Khong tim thay bai bao co ma '") + ma + "'");
    xemChiTiet(*p);
    BaiBaoKH::editID(ma);
    cout << "Thong tin sau khi sua:\n";
    xemChiTiet(*p);
}

static void chucNangThongKe()
{
    DinhDang::inTieuDeMenu("THONG KE SO LUONG BAI BAO");
    DinhDang::inDong2Cot(" 1. Theo nam xuat ban", " 4. Theo tac gia");
    DinhDang::inDong2Cot(" 2. Theo loai tap chi", " 5. Tat ca cac thong ke");
    DinhDang::inDong2Cot(" 3. Theo nha xuat ban", "");
    DinhDang::inChanMenu();
    int c = NhapLieu::docSo("Chon (1..5): ", 1, 5);
    if (c == 1 || c == 5) ThongKe::ThongkeNam();
    if (c == 2 || c == 5) ThongKe::ThongkeLoai();
    if (c == 3 || c == 5) ThongKe::ThongkeNXB();
    if (c == 4 || c == 5) ThongKe::ThongkeTacGia();
}

static void chucNangExport()
{
    String ten = NhapLieu::docDong("Nhap ten file xuat (vd: export.txt): ", false);
    int n = DuLieuFile::xuatFile(ten);
    cout << "Da export " << n << " bai bao ra file '" << ten << "'.\n";
}

static void chucNangNap(bool thayThe)
{
    String ten = NhapLieu::docDong("Nhap ten file du lieu: ", false);
    int n = thayThe ? DuLieuFile::docFile(ten) : DuLieuFile::themTuFile(ten, true);
    cout << "Da nap " << n << " bai bao tu file '" << ten << "'.\n";
}

int main()
{
    try {
        int n = DuLieuFile::docFile(FILE_MAC_DINH);
        cout << "Da nap " << n << " bai bao tu file '" << FILE_MAC_DINH << "'.\n";
    } catch (const LoiNgoaiLe& e) {
        cout << "Canh bao: " << e.what() << ". Danh sach bat dau rong.\n";
    }

    int chon = -1;
    do {
        hienMenu();
        try {
            chon = NhapLieu::docSo("Chon chuc nang (0..13): ", 0, 13);
            switch (chon) {
                case 1: BaiBaoKH::print(); break;
                case 2: chucNangThem(true); break;
                case 3: chucNangThem(false); break;
                case 4: chucNangChenViTri(); break;
                case 5: chucNangChenCoThuTu(); break;
                case 6: chucNangTimKiem(); break;
                case 7: chucNangSapXep(); break;
                case 8: chucNangXoa(); break;
                case 9: chucNangSua(); break;
                case 10: chucNangThongKe(); break;
                case 11: chucNangExport(); break;
                case 12: chucNangNap(true); break;
                case 13: chucNangNap(false); break;
                default: break;
            }
        } catch (const LoiNgoaiLe& e) {
            cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) break;
            chon = -1;
        }
    } while (chon != 0);

    BaiBaoKH::clear();
    cout << "Tam biet!\n";
    return 0;
}
