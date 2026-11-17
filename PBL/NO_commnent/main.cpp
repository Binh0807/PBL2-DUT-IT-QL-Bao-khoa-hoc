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
#include "File.h"

static const char* FILE_MAC_DINH = "records/baibao.txt";
static String fileHienTai = FILE_MAC_DINH;
static bool dbThayDoi = false;

static void hienMenu()
{
    String trangThai = dbThayDoi ? " - Co thay doi chua luu" : "";
    String tieuDe = String("QUAN LY BAI BAO KHOA HOC (Hien co: ") +
                    String::fromInt(BaiBaoKH::getSize()) + " bai bao" + trangThai + ")";
    DinhDang::inTieuDeMenu(tieuDe);
    DinhDang::inDong2Cot("[ HIEN THI & THEM / CHEN ]",      "[ CAP NHAT & THONG KE ]");
    DinhDang::inDong2Cot(" 1. In danh sach bai bao",        "10. Xoa bai bao");
    DinhDang::inDong2Cot(" 2. Them vao dau danh sach",      "11. Sua thong tin bai bao");
    DinhDang::inDong2Cot(" 3. Them vao cuoi danh sach",     "12. Thong ke so luong bai bao");
    DinhDang::inDong2Cot(" 4. Chen tai vi tri bat ky",      "---------------------------------");
    DinhDang::inDong2Cot(" 5. Chen theo thu tu sap xep",    "[ DU LIEU FILE (records/) ]");
    DinhDang::inDong2Cot("---------------------------------", "13. Export du lieu ra file");
    DinhDang::inDong2Cot("[ TRA CUU, LOC & SAP XEP ]",      "14. Nap lai du lieu tu file");
    DinhDang::inDong2Cot(" 6. Tim kiem bai bao",            "15. Nap them du lieu tu file");
    DinhDang::inDong2Cot(" 7. Loc bai bao & Xuat file",     "---------------------------------");
    DinhDang::inDong2Cot(" 8. Sap xep danh sach",           " 0. Thoat chuong trinh");
    DinhDang::inDong2Cot(" 9. Tra cuu & QL Tac gia/Tap chi","");
    DinhDang::inChanMenu();
}

static void xemChiTiet(const ThucThe& doiTuong)
{
    doiTuong.Xuatthongtin();
}

static void xemChiTietTapChi(const TapChi& tc)
{
    cout << "-------------------------------------\n";
    tc.Xuatthongtin();
    int dem = 0;
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->getMaTapChi().equalsIgnoreCase(tc.getMaTapChi())) dem++;
    }
    cout << "So bai bao da dang: " << dem << " bai bao\n";
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->getMaTapChi().equalsIgnoreCase(tc.getMaTapChi())) {
            cout << "  + [" << b->getMaBaiBao() << "] " << b->getTenBaiBao()
                 << " (" << b->getNamxuatban() << ")\n";
        }
    }
    cout << "-------------------------------------\n";
}

static void xemChiTietTacGia(const TacGia& tg)
{
    cout << "-------------------------------------\n";
    tg.Xuatthongtin();
    int dem = 0;
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->coTacGia(tg.getMa())) dem++;
    }
    cout << "So bai bao da gop mat: " << dem << " bai bao\n";
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->coTacGia(tg.getMa())) {
            TapChi* tc = TapChi::timID(b->getMaTapChi());
            String tenTC = tc ? tc->getTenTapChi() : b->getMaTapChi();
            cout << "  + [" << b->getMaBaiBao() << "] " << b->getTenBaiBao()
                 << " (" << tenTC << ", " << b->getNamxuatban() << ")\n";
        }
    }
    cout << "-------------------------------------\n";
}

static void xemChiTietTheoMaBatKy()
{
    while (true) {
        String ma = NhapLieu::docDong("Nhap ma BB / Tap chi / Tac gia de xem chi tiet (Enter hoac 0 de tiep tuc): ", true, true);
        if (ma.empty()) return;
        BaiBaoKH* bb = BaiBaoKH::timID(ma);
        if (bb) {
            xemChiTiet(*bb);
            continue;
        }
        TapChi* tc = TapChi::timID(ma);
        if (tc) {
            xemChiTietTapChi(*tc);
            continue;
        }
        TacGia* tg = TacGia::timID(ma);
        if (tg) {
            xemChiTietTacGia(*tg);
            continue;
        }
        cout << "Khong tim thay doi tuong nao co ma '" << ma << "'.\n";
    }
}

struct KhoiPhucPhuTro
{
    int soTapChiCu;
    int soTacGiaCu;
    KhoiPhucPhuTro() : soTapChiCu(TapChi::getSize()), soTacGiaCu(TacGia::getSize()) {}
    void khoiPhuc() const
    {
        while (TapChi::getSize() > soTapChiCu) TapChi::removelast();
        while (TacGia::getSize() > soTacGiaCu) TacGia::removelast();
    }
};

static void nhapBaiBaoMoi(BaiBaoKH& bb)
{
    ThucThe& t = bb;
    t.Nhapthongtin();
}

static void chucNangThem(bool dau)
{
    do {
        KhoiPhucPhuTro trangThaiCu;
        try {
            cout << "\n--- " << (dau ? "THEM VAO DAU DANH SACH" : "THEM VAO CUOI DANH SACH") << " ---\n";
            BaiBaoKH bb;
            nhapBaiBaoMoi(bb);
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb.getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb.getMaBaiBao() + "'?")) {
                    BaiBaoKH::removeID(bb.getMaBaiBao());
                    if (dau) BaiBaoKH::addfirst(bb);
                    else BaiBaoKH::addlast(bb);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb.getMaBaiBao() << "'.\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan them bai bao '") + bb.getMaBaiBao() + "'?")) {
                    if (dau) BaiBaoKH::addfirst(bb);
                    else BaiBaoKH::addlast(bb);
                    dbThayDoi = true;
                    cout << "Da them bai bao '" << bb.getMaBaiBao() << "'.\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac them.\n";
                }
            }
        } catch (const LoiNgoaiLe& e) {
            trangThaiCu.khoiPhuc();
            if (e.laHuy()) {
                cout << "-> " << e.what() << ".\n";
                return;
            }
            cout << "Loi: " << e.what() << "\n";
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them bai bao khac khong?"));
}

static void chucNangChenViTri()
{
    do {
        KhoiPhucPhuTro trangThaiCu;
        try {
            cout << "\n--- CHEN BAI BAO TAI VI TRI BAT KY ---\n";
            int maxVt = BaiBaoKH::getSize() + 1;
            int k = NhapLieu::docSo(String("Nhap vi tri can chen (1..") + String::fromInt(maxVt) + ", nhap 0 de thoat): ",
                                    0, maxVt);
            if (k == 0) return;

            BaiBaoKH bb;
            nhapBaiBaoMoi(bb);
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb.getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb.getMaBaiBao() + "'?")) {
                    BaiBaoKH::removeID(bb.getMaBaiBao());
                    if (k > BaiBaoKH::getSize() + 1) k = BaiBaoKH::getSize() + 1;
                    BaiBaoKH::add(k, bb);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb.getMaBaiBao() << "' tai vi tri " << k << ".\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb.getMaBaiBao() +
                                      "' tai vi tri " + String::fromInt(k) + "?")) {
                    BaiBaoKH::add(k, bb);
                    dbThayDoi = true;
                    cout << "Da chen bai bao '" << bb.getMaBaiBao() << "' tai vi tri " << k << ".\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac chen.\n";
                }
            }
        } catch (const LoiNgoaiLe& e) {
            trangThaiCu.khoiPhuc();
            if (e.laHuy()) {
                cout << "-> " << e.what() << ".\n";
                return;
            }
            cout << "Loi: " << e.what() << "\n";
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc chen bai bao khac khong?"));
}

static void hienTieuChi()
{
    DinhDang::inTieuDeMenu("CHON TIEU CHI SAP XEP");
    DinhDang::inDong2Cot(" 1. Ma bai bao",            " 5. Ten tap chi");
    DinhDang::inDong2Cot(" 2. Ten bai bao",           " 6. Nha xuat ban");
    DinhDang::inDong2Cot(" 3. Ma tac gia (dau tien)", " 7. Nam xuat ban");
    DinhDang::inDong2Cot(" 4. Ma tap chi",            " 0. Quay lai menu chinh");
    DinhDang::inChanMenu();
}

static void chucNangChenCoThuTu()
{
    do {
        KhoiPhucPhuTro trangThaiCu;
        try {
            hienTieuChi();
            int tc = NhapLieu::docSo("Chon tieu chi sap xep (1..7, 0 de thoat): ", 0, 7);
            if (tc == 0) return;
            int chieu = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan, 0: Thoat): ", 0, 2);
            if (chieu == 0) return;
            bool tang = (chieu == 1);

            BaiBaoKH bb;
            nhapBaiBaoMoi(bb);
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb.getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb.getMaBaiBao() + "'?")) {
                    BaiBaoKH::removeID(bb.getMaBaiBao());
                    Sort::addSorted(bb, tc, tang);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb.getMaBaiBao() << "' theo thu tu.\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb.getMaBaiBao() + "' theo thu tu?")) {
                    Sort::addSorted(bb, tc, tang);
                    dbThayDoi = true;
                    cout << "Da chen bai bao '" << bb.getMaBaiBao() << "' theo thu tu.\n";
                } else {
                    trangThaiCu.khoiPhuc();
                    cout << "Da huy thao tac chen.\n";
                }
            }
        } catch (const LoiNgoaiLe& e) {
            trangThaiCu.khoiPhuc();
            if (e.laHuy()) {
                cout << "-> " << e.what() << ".\n";
                return;
            }
            cout << "Loi: " << e.what() << "\n";
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc chen bai bao khac theo thu tu khong?"));
}

static void chucNangTimKiem()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    while (true) {
        DinhDang::inTieuDeMenu("TIM KIEM BAI BAO THEO CAC TRUONG DU LIEU");
        DinhDang::inDong2Cot("[ TRUONG BAI BAO & TAP CHI ]",  "[ TRUONG TAC GIA ]");
        DinhDang::inDong2Cot(" 1. Ma bai bao",                "10. Ma tac gia");
        DinhDang::inDong2Cot(" 2. Ten bai bao",               "11. Ten tac gia");
        DinhDang::inDong2Cot(" 3. Ma tap chi",                "12. Don vi cong tac");
        DinhDang::inDong2Cot(" 4. Ten tap chi",               "13. Hoc vi tac gia");
        DinhDang::inDong2Cot(" 5. Loai tap chi",              "14. Vai tro tac gia");
        DinhDang::inDong2Cot(" 6. Nha xuat ban",              "15. Lien he (SDT/Email)");
        DinhDang::inDong2Cot(" 7. So xuat ban",               "---------------------------------");
        DinhDang::inDong2Cot(" 8. Tap xuat ban",              " 0. Quay lai menu chinh");
        DinhDang::inDong2Cot(" 9. Nam xuat ban",              "");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon tieu chi tim kiem (0..15): ", 0, 15);
            if (c == 0) return;
            int soKq = 0;
            if (c == 7) {
                int so = NhapLieu::docSo("Nhap so xuat ban (>= 1, nhap 0 de quay lai): ", 0, 100000);
                if (so == 0) continue;
                soKq = Search::searchIssue(so);
            } else if (c == 8) {
                int tap = NhapLieu::docSo("Nhap tap xuat ban (>= 1, nhap 0 de quay lai): ", 0, 100000);
                if (tap == 0) continue;
                soKq = Search::searchVolume(tap);
            } else if (c == 9) {
                int nam = 0;
                while (true) {
                    nam = NhapLieu::docSo("Nhap nam xuat ban (1900..2100, nhap 0 de quay lai): ", 0, 2100);
                    if (nam == 0 || (nam >= 1900 && nam <= 2100)) break;
                    NhapLieu::hoiNhapLaiHayThoat("Nam xuat ban phai nam trong khoang [1900, 2100]");
                }
                if (nam == 0) continue;
                soKq = Search::searchYear(nam);
            } else {
                String key = NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true);
                switch (c) {
                    case 1: soKq = Search::searchByCode(key); break;
                    case 2: soKq = Search::searchName(key); break;
                    case 3: soKq = Search::searchJournalID(key); break;
                    case 4: soKq = Search::searchJournalName(key); break;
                    case 5: soKq = Search::searchJournalType(key); break;
                    case 6: soKq = Search::searchPublisher(key); break;
                    case 10: soKq = Search::searchAuthorID(key); break;
                    case 11: soKq = Search::searchAuthorName(key); break;
                    case 12: soKq = Search::searchAuthorUnit(key); break;
                    case 13: soKq = Search::searchAuthorDegree(key); break;
                    case 14: soKq = Search::searchAuthorRole(key); break;
                    default: soKq = Search::searchAuthorContact(key); break;
                }
            }
            if (soKq == 0) {
                cout << "Khong tim thay mau tin phu hop.\n";
            } else {
                cout << "Tim thay " << soKq << " mau tin.\n";
                if (!(c == 1 && soKq == 1)) {
                    xemChiTietTheoMaBatKy();
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void napDanhSachConTro(BaiBaoKH** ds, int& soLuong)
{
    soLuong = 0;
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        ds[soLuong++] = p;
    }
}

static void xuatKetQuaLocRaFile(BaiBaoKH* const* dsLoc, int soLoc)
{
    while (true) {
        String tenNhap = NhapLieu::docDong("Nhap ten file moi (luu tai records/, khong can .txt, 0 de huy): ", false, true);
        String tenFile = File::chuanHoaTenFile(tenNhap);
        if (tenFile.equalsIgnoreCase("records/tapchi.txt") || tenFile.equalsIgnoreCase("records/tacgia.txt")) {
            NhapLieu::hoiNhapLaiHayThoat("Khong duoc ghi de file danh muc tapchi/tacgia");
            continue;
        }
        if (!NhapLieu::xacNhan(String("Xac nhan xuat ") + String::fromInt(soLoc) +
                               " bai bao da loc ra '" + tenFile + "'?")) {
            cout << "Da huy xuat file.\n";
            return;
        }
        try {
            int n = File::xuatDanhSach(tenFile, dsLoc, soLoc);
            cout << "Da xuat " << n << " bai bao da loc ra file '" << tenFile << "'.\n";
            return;
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) return;
            NhapLieu::hoiNhapLaiHayThoat(e.what());
        }
    }
}

static void chucNangLoc()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    int tong = BaiBaoKH::getSize();
    BaiBaoKH** dsLoc = new BaiBaoKH*[static_cast<size_t>(tong)];
    int soLoc = 0;
    napDanhSachConTro(dsLoc, soLoc);

    while (true) {
        DinhDang::inTieuDeMenu(String("LOC BAI BAO / TAC GIA (Dang xet: ") + String::fromInt(soLoc) + " bai bao)");
        DinhDang::inDong2Cot("[ TRUONG BAI BAO & TAP CHI ]",  "[ TRUONG TAC GIA ]");
        DinhDang::inDong2Cot(" 1. Ma bai bao",                "10. Ma tac gia");
        DinhDang::inDong2Cot(" 2. Ten bai bao",               "11. Ten tac gia");
        DinhDang::inDong2Cot(" 3. Ma tap chi",                "12. Don vi cong tac");
        DinhDang::inDong2Cot(" 4. Ten tap chi",               "13. Hoc vi tac gia");
        DinhDang::inDong2Cot(" 5. Loai tap chi",              "14. Vai tro tac gia");
        DinhDang::inDong2Cot(" 6. Nha xuat ban",              "15. Lien he (SDT/Email)");
        DinhDang::inDong2Cot(" 7. So xuat ban (khoang)",      "---------------------------------");
        DinhDang::inDong2Cot(" 8. Tap xuat ban (khoang)",     " 0. Quay lai menu chinh");
        DinhDang::inDong2Cot(" 9. Nam xuat ban (khoang)",     "");
        DinhDang::inChanMenu();
        try {
            int tc = NhapLieu::docSo("Chon truong can loc (0..15): ", 0, 15);
            if (tc == 0) break;

            String tuKhoa = "";
            int tuSo = 0, denSo = 0;
            if (tc == 7 || tc == 8) {
                tuSo = NhapLieu::docSo("Nhap gia tri bat dau (>= 1, nhap 0 de huy): ", 0, 100000);
                if (tuSo == 0) continue;
                denSo = NhapLieu::docSo(String("Nhap gia tri ket thuc (>=") + String::fromInt(tuSo) + ", nhap 0 de huy): ", 0, 100000);
                if (denSo == 0) continue;
                if (denSo < tuSo) {
                    NhapLieu::hoiNhapLaiHayThoat(String("Gia tri ket thuc phai >= ") + String::fromInt(tuSo));
                    continue;
                }
            } else if (tc == 9) {
                while (true) {
                    tuSo = NhapLieu::docSo("Nhap nam bat dau (1900..2100, nhap 0 de huy): ", 0, 2100);
                    if (tuSo == 0 || (tuSo >= 1900 && tuSo <= 2100)) break;
                    NhapLieu::hoiNhapLaiHayThoat("Nam bat dau phai nam trong khoang [1900, 2100]");
                }
                if (tuSo == 0) continue;
                while (true) {
                    denSo = NhapLieu::docSo(String("Nhap nam ket thuc (") + String::fromInt(tuSo) + "..2100, nhap 0 de huy): ", 0, 2100);
                    if (denSo == 0 || (denSo >= tuSo && denSo <= 2100)) break;
                    NhapLieu::hoiNhapLaiHayThoat(String("Nam ket thuc phai nam trong khoang [") + String::fromInt(tuSo) + ", 2100]");
                }
                if (denSo == 0) continue;
            } else {
                tuKhoa = NhapLieu::docDong("Nhap gia tri / tu khoa can loc (nhap 0 de huy): ", false, true);
            }

            soLoc = Search::locBaiBao(dsLoc, soLoc, tc, tuKhoa, tuSo, denSo);
            if (soLoc == 0) {
                cout << "Khong co bai bao nao thoa man dieu kien loc!\n";
                cout << "-> 1. Dat lai bo loc va loc tiep   0. Quay lai menu chinh\n";
                int chon = NhapLieu::docSo("Chon (0..1): ", 0, 1);
                if (chon == 0) break;
                napDanhSachConTro(dsLoc, soLoc);
                continue;
            }

            cout << "=> Loc duoc " << soLoc << " bai bao hop le.\n";
            cout << "----------------------------------------------------------------------\n"
                 << " 1. Xuat du lieu da loc ra file moi (trong thu muc records/)\n"
                 << " 2. Loc tiep tren danh sach ket qua nay (ket hop them dieu kien)\n"
                 << " 3. Dat lai bo loc (loc lai tren toan bo " << BaiBaoKH::getSize() << " bai bao)\n"
                 << " 4. Xem chi tiet theo ma BB / Tap chi / Tac gia\n"
                 << " 0. Quay lai menu chinh\n"
                 << "----------------------------------------------------------------------\n";
            int hanhDong = NhapLieu::docSo("Chon thao tac tiep theo (0..4): ", 0, 4);
            if (hanhDong == 0) break;
            if (hanhDong == 1) {
                xuatKetQuaLocRaFile(dsLoc, soLoc);
                if (!NhapLieu::hoiTiepTuc("Ban co muon tiep tuc o lai chuc nang Loc khong?")) break;
                napDanhSachConTro(dsLoc, soLoc);
            } else if (hanhDong == 3) {
                napDanhSachConTro(dsLoc, soLoc);
            } else if (hanhDong == 4) {
                xemChiTietTheoMaBatKy();
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) break;
        }
    }
    delete[] dsLoc;
}

static void chucNangTacGia()
{
    while (true) {
        DinhDang::inTieuDeMenu("TRA CUU & QUAN LY TAC GIA / TAP CHI");
        DinhDang::inDong2Cot("[ TAC GIA (NGUOI) ]",            "[ TAP CHI ]");
        DinhDang::inDong2Cot(" 1. Xuat tat ca tac gia & so BB", "10. Xuat danh sach tat ca tap chi");
        DinhDang::inDong2Cot(" 2. Tim theo Ma tac gia",         "11. Chi tiet tap chi theo ma");
        DinhDang::inDong2Cot(" 3. Tim theo Ten tac gia",        "12. Sua thong tin tap chi theo ma");
        DinhDang::inDong2Cot(" 4. Tim theo Don vi cong tac",    "---------------------------------");
        DinhDang::inDong2Cot(" 5. Tim theo Hoc vi",             " 0. Quay lai menu chinh");
        DinhDang::inDong2Cot(" 6. Tim theo Vai tro",            "");
        DinhDang::inDong2Cot(" 7. Tim theo Lien he (SDT/Email)", "");
        DinhDang::inDong2Cot(" 8. Tim theo Bai bao (Ma/Ten BB)", "");
        DinhDang::inDong2Cot(" 9. Sua thong tin tac gia",       "");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..12): ", 0, 12);
            if (c == 0) return;
            if (c == 1) {
                Search::xuatTatCaTacGia();
            } else if (c >= 2 && c <= 8) {
                String key = NhapLieu::docDong("Nhap tu khoa tim kiem tac gia (nhap 0 de quay lai): ", false, true);
                int soKq = 0;
                switch (c) {
                    case 2: soKq = Search::searchTacGiaByID(key); break;
                    case 3: soKq = Search::searchTacGiaByName(key); break;
                    case 4: soKq = Search::searchTacGiaByUnit(key); break;
                    case 5: soKq = Search::searchTacGiaByDegree(key); break;
                    case 6: soKq = Search::searchTacGiaByRole(key); break;
                    case 7: soKq = Search::searchTacGiaByContact(key); break;
                    default: soKq = Search::searchTacGiaByPaper(key); break;
                }
                if (soKq == 0) cout << "Khong tim thay tac gia phu hop.\n";
                else cout << "Tim thay " << soKq << " tac gia phu hop.\n";
            } else if (c == 9) {
                while (true) {
                    String ma = NhapLieu::docDong("Nhap ma tac gia can sua (nhap 0 de huy): ", false, true);
                    TacGia* tg = TacGia::timID(ma);
                    if (!tg) {
                        NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tac gia co ma '") + ma + "'");
                        continue;
                    }
                    String truoc = tg->toDong();
                    xemChiTietTacGia(*tg);
                    tg->Suathongtin();
                    if (tg->toDong() != truoc) {
                        dbThayDoi = true;
                        cout << "Thong tin tac gia sau khi cap nhat:\n";
                        xemChiTietTacGia(*tg);
                    }
                    break;
                }
            } else if (c == 10) {
                TapChi::print();
            } else if (c == 11) {
                while (true) {
                    String ma = NhapLieu::docDong("Nhap ma tap chi can xem chi tiet (nhap 0 de huy): ", false, true);
                    TapChi* tc = TapChi::timID(ma);
                    if (!tc) {
                        NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        continue;
                    }
                    xemChiTietTapChi(*tc);
                    break;
                }
            } else {
                while (true) {
                    String ma = NhapLieu::docDong("Nhap ma tap chi can sua (nhap 0 de huy): ", false, true);
                    TapChi* tc = TapChi::timID(ma);
                    if (!tc) {
                        NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        continue;
                    }
                    String truoc = tc->toDong();
                    xemChiTietTapChi(*tc);
                    tc->Suathongtin();
                    if (tc->toDong() != truoc) {
                        dbThayDoi = true;
                        cout << "Thong tin tap chi sau khi cap nhat:\n";
                        xemChiTietTapChi(*tc);
                    }
                    break;
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangSapXep()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    while (true) {
        hienTieuChi();
        try {
            int tc = NhapLieu::docSo("Chon tieu chi sap xep (0..7): ", 0, 7);
            if (tc == 0) return;
            int chieu = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan, 0: Quay lai): ", 0, 2);
            if (chieu == 0) continue;
            bool tang = (chieu == 1);
            Sort::sort(tc, tang);
            dbThayDoi = true;
            cout << "Da sap xep danh sach.\n";
            BaiBaoKH::print();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangXoa()
{
    do {
        if (BaiBaoKH::isEmpty()) {
            cout << "Danh sach bai bao hien dang rong, khong co gi de xoa!\n";
            return;
        }
        DinhDang::inTieuDeMenu("XOA BAI BAO");
        DinhDang::inDong2Cot(" 1. Xoa phan tu dau",      " 4. Xoa theo ma bai bao");
        DinhDang::inDong2Cot(" 2. Xoa phan tu cuoi",     " 5. Xoa toan bo danh sach");
        DinhDang::inDong2Cot(" 3. Xoa tai vi tri bat ky", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon kieu xoa (0..5): ", 0, 5);
            if (c == 0) return;
            switch (c) {
                case 1: {
                    BaiBaoKH* p = BaiBaoKH::getHead();
                    cout << "Bai bao dau danh sach:\n";
                    xemChiTiet(*p);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao dau '") + p->getMaBaiBao() + "'?")) {
                        BaiBaoKH::removefirst();
                        dbThayDoi = true;
                        cout << "Da xoa. So bai bao con lai: " << BaiBaoKH::getSize() << "\n";
                    } else {
                        cout << "Da huy thao tac xoa.\n";
                    }
                    break;
                }
                case 2: {
                    BaiBaoKH* p = BaiBaoKH::getTail();
                    cout << "Bai bao cuoi danh sach:\n";
                    xemChiTiet(*p);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao cuoi '") + p->getMaBaiBao() + "'?")) {
                        BaiBaoKH::removelast();
                        dbThayDoi = true;
                        cout << "Da xoa. So bai bao con lai: " << BaiBaoKH::getSize() << "\n";
                    } else {
                        cout << "Da huy thao tac xoa.\n";
                    }
                    break;
                }
                case 3: {
                    int k = NhapLieu::docSo(String("Nhap vi tri can xoa (1..") + String::fromInt(BaiBaoKH::getSize()) +
                                            ", nhap 0 de huy): ", 0, BaiBaoKH::getSize());
                    if (k == 0) break;
                    BaiBaoKH* cur = BaiBaoKH::getHead();
                    for (int i = 1; i < k; i++) cur = cur->getNext();
                    cout << "Bai bao tai vi tri " << k << ":\n";
                    xemChiTiet(*cur);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao '") + cur->getMaBaiBao() +
                                          "' tai vi tri " + String::fromInt(k) + "?")) {
                        BaiBaoKH::remove(k);
                        dbThayDoi = true;
                        cout << "Da xoa. So bai bao con lai: " << BaiBaoKH::getSize() << "\n";
                    } else {
                        cout << "Da huy thao tac xoa.\n";
                    }
                    break;
                }
                case 4: {
                    while (true) {
                        String ma = NhapLieu::docDong("Nhap ma bai bao can xoa (nhap 0 de huy): ", false, true);
                        BaiBaoKH* p = Search::searchID(ma);
                        if (!p) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay bai bao co ma '") + ma + "'");
                            continue;
                        }
                        cout << "Bai bao tim thay:\n";
                        xemChiTiet(*p);
                        if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao '") + p->getMaBaiBao() + "'?")) {
                            BaiBaoKH::removeID(ma);
                            dbThayDoi = true;
                            cout << "Da xoa. So bai bao con lai: " << BaiBaoKH::getSize() << "\n";
                        } else {
                            cout << "Da huy thao tac xoa.\n";
                        }
                        break;
                    }
                    break;
                }
                default: {
                    if (NhapLieu::xacNhan(String("Xac nhan XOA TOAN BO ") +
                                          String::fromInt(BaiBaoKH::getSize()) + " bai bao?")) {
                        BaiBaoKH::clear();
                        dbThayDoi = true;
                        cout << "Da xoa toan bo danh sach.\n";
                    } else {
                        cout << "Da huy thao tac xoa toan bo.\n";
                    }
                    break;
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
        if (BaiBaoKH::isEmpty()) break;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa bai bao khac khong?"));
}

static String chuoiTrangThaiBaiBao(const BaiBaoKH& bb)
{
    String kq = bb.toDong();
    TapChi* tc = TapChi::timID(bb.getMaTapChi());
    if (tc) kq = kq + "|" + tc->toDong();
    for (int i = 0; i < bb.getSoTacGia(); i++) {
        TacGia* tg = TacGia::timID(bb.getMaTacGia(i));
        if (tg) kq = kq + "|" + tg->toDong();
    }
    return kq;
}

static void chucNangSua()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    do {
        try {
            BaiBaoKH* p = nullptr;
            while (true) {
                String ma = NhapLieu::docDong("Nhap ma bai bao can sua (nhap 0 de thoat): ", false, true);
                p = Search::searchID(ma);
                if (p) break;
                NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay bai bao co ma '") + ma + "'");
            }
            String truocKhiSua = chuoiTrangThaiBaiBao(*p);
            cout << "\nThong tin hien tai cua bai bao:\n";
            xemChiTiet(*p);
            p->Suathongtin();
            if (chuoiTrangThaiBaiBao(*p) != truocKhiSua) {
                dbThayDoi = true;
            }
            cout << "\nThong tin bai bao sau khi sua:\n";
            xemChiTiet(*p);
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) {
                cout << "-> " << e.what() << ".\n";
                return;
            }
            cout << "Loi: " << e.what() << "\n";
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua bai bao khac khong?"));
}

static void chucNangThongKe()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    DinhDang::inTieuDeMenu("THONG KE SO LUONG BAI BAO");
    DinhDang::inDong2Cot(" 1. Theo nam xuat ban", " 4. Theo tac gia (so BB gop mat)");
    DinhDang::inDong2Cot(" 2. Theo loai tap chi", " 5. Tat ca cac thong ke");
    DinhDang::inDong2Cot(" 3. Theo nha xuat ban", " 0. Quay lai menu chinh");
    DinhDang::inChanMenu();
    int c = NhapLieu::docSo("Chon (0..5): ", 0, 5);
    if (c == 0) return;
    if (c == 1 || c == 5) ThongKe::ThongkeNam();
    if (c == 2 || c == 5) ThongKe::ThongkeLoai();
    if (c == 3 || c == 5) ThongKe::ThongkeNXB();
    if (c == 4 || c == 5) ThongKe::ThongkeTacGia();
}

static void chucNangExport()
{
    while (true) {
        String tenNhap = NhapLieu::docDong("Nhap ten file xuat (luu tai records/, khong can .txt, 0 de thoat): ", false, true);
        String tenFile = File::chuanHoaTenFile(tenNhap);
        if (!NhapLieu::xacNhan(String("Xac nhan xuat du lieu ra file '") + tenFile + "'?")) {
            cout << "Da huy thao tac export.\n";
            return;
        }
        try {
            int n = File::xuatFile(tenFile);
            fileHienTai = tenFile;
            dbThayDoi = false;
            cout << "Da export " << n << " bai bao ra file '" << tenFile << "'.\n";
            return;
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) throw;
            NhapLieu::hoiNhapLaiHayThoat(e.what());
        }
    }
}

static void chucNangNap(bool thayThe)
{
    while (true) {
        String tenNhap = NhapLieu::docDong("Nhap ten file trong thu muc records/ (khong can .txt, 0 de thoat): ", false, true);
        String tenFile = File::chuanHoaTenFile(tenNhap);
        bool laTapChi = tenFile.equalsIgnoreCase("records/tapchi.txt");
        bool laTacGia = tenFile.equalsIgnoreCase("records/tacgia.txt");
        if (laTapChi || laTacGia) {
            String loai = laTapChi ? String("tap chi") : String("tac gia");
            if (!NhapLieu::xacNhan(String("Xac nhan nap du lieu ") + loai + " tu '" + tenFile + "'?")) {
                cout << "Da huy thao tac nap file.\n";
                return;
            }
            try {
                int n = laTapChi ? File::docFileTapChi(tenFile, true) : File::docFileTacGia(tenFile, true);
                if (n > 0) dbThayDoi = true;
                cout << "Da nap them " << n << " " << loai << " tu file '" << tenFile
                     << "' (giu nguyen danh sach bai bao).\n";
                return;
            } catch (const LoiNgoaiLe& e) {
                if (e.laHuy()) throw;
                NhapLieu::hoiNhapLaiHayThoat(e.what());
                continue;
            }
        }
        String cauHoi = thayThe ? (String("Xac nhan XOA danh sach hien tai va nap tu '") + tenFile + "'?")
                                : (String("Xac nhan nap them du lieu tu '") + tenFile + "'?");
        if (!NhapLieu::xacNhan(cauHoi)) {
            cout << "Da huy thao tac nap file.\n";
            return;
        }
        try {
            int n = thayThe ? File::docFile(tenFile) : File::themTuFile(tenFile, true);
            if (thayThe) {
                fileHienTai = tenFile;
                dbThayDoi = false;
            } else if (n > 0) {
                dbThayDoi = true;
            }
            cout << "Da nap " << n << " bai bao tu file '" << tenFile << "'.\n";
            return;
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) throw;
            NhapLieu::hoiNhapLaiHayThoat(e.what());
        }
    }
}

static bool xuLyLuuTruocKhiThoat()
{
    if (!dbThayDoi || cin.eof()) return true;
    while (true) {
        cout << "\nFile hien tai: " << fileHienTai << "\n";
        DinhDang::inTieuDeMenu("DU LIEU DA THAY DOI! BAN MUON LUU TRUOC KHI THOAT?");
        DinhDang::inDong2Cot(" 1. Ghi de file hien tai",        " 3. Huy bo (thoat khong luu)");
        DinhDang::inDong2Cot(" 2. Luu ra file moi (records/)",  " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int chon = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (chon == 0) return false;
            if (chon == 3) {
                cout << "Da huy bo cac thay doi chua luu.\n";
                return true;
            }
            if (chon == 1) {
                int n = File::xuatFile(fileHienTai);
                dbThayDoi = false;
                cout << "Da ghi de " << n << " bai bao vao file '" << fileHienTai << "'.\n";
                return true;
            }
            if (chon == 2) {
                String tenNhap = NhapLieu::docDong("Nhap ten file moi (luu tai records/, khong can .txt, 0 de huy): ", false, true);
                String tenMoi = File::chuanHoaTenFile(tenNhap);
                int n = File::xuatFile(tenMoi);
                fileHienTai = tenMoi;
                dbThayDoi = false;
                cout << "Da luu " << n << " bai bao ra file moi '" << tenMoi << "'.\n";
                return true;
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return true;
        }
    }
}

int main()
{
    try {
        fileHienTai = File::chuanHoaTenFile(FILE_MAC_DINH);
        int n = File::docFile(fileHienTai);
        dbThayDoi = false;
        cout << "Da nap " << n << " bai bao tu file '" << fileHienTai << "' ("
             << TapChi::getSize() << " tap chi, " << TacGia::getSize() << " tac gia).\n";
    } catch (const LoiNgoaiLe&) {
        try {
            fileHienTai = File::chuanHoaTenFile("records/dulieu_mau.txt");
            int n = File::docFile(fileHienTai);
            dbThayDoi = false;
            cout << "Da nap " << n << " bai bao tu file du phong '" << fileHienTai << "'.\n";
        } catch (const LoiNgoaiLe& e2) {
            cout << "Canh bao: " << e2.what() << ". Danh sach bat dau rong.\n";
        }
    }

    int chon = -1;
    do {
        hienMenu();
        try {
            chon = NhapLieu::docSo("Chon chuc nang (0..15): ", 0, 15);
            switch (chon) {
                case 1:
                    BaiBaoKH::print();
                    if (!BaiBaoKH::isEmpty()) xemChiTietTheoMaBatKy();
                    break;
                case 2: chucNangThem(true); break;
                case 3: chucNangThem(false); break;
                case 4: chucNangChenViTri(); break;
                case 5: chucNangChenCoThuTu(); break;
                case 6: chucNangTimKiem(); break;
                case 7: chucNangLoc(); break;
                case 8: chucNangSapXep(); break;
                case 9: chucNangTacGia(); break;
                case 10: chucNangXoa(); break;
                case 11: chucNangSua(); break;
                case 12: chucNangThongKe(); break;
                case 13: chucNangExport(); break;
                case 14: chucNangNap(true); break;
                case 15: chucNangNap(false); break;
                case 0:
                    if (!xuLyLuuTruocKhiThoat()) chon = -1;
                    break;
                default: break;
            }
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) cout << "-> " << e.what() << ".\n";
            else cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) break;
            chon = -1;
        }
    } while (chon != 0);

    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();
    cout << "Tam biet!\n";
    return 0;
}
