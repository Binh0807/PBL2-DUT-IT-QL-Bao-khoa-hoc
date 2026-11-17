#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "Nguoi.h"
#include "TacGia.h"
#include "TapChi.h"
#include "BaiBaoKH.h"
#include "Search.h"
#include "Sort.h"
#include "ThongKe.h"
#include "File.h"

static const char* FILE_TACGIA_MD  = "records/tacgia.txt";
static const char* FILE_TAPCHI_MD  = "records/tapchi.txt";
static const char* FILE_BAIBAO_MD  = "records/baibao.txt";
static const char* FILE_KICHBAN_MD = "records/dulieu_mau.txt";

static String fileTGHienTai      = FILE_TACGIA_MD;
static String fileTCHienTai      = FILE_TAPCHI_MD;
static String fileBBHienTai      = FILE_BAIBAO_MD;
static String fileTongHopHienTai = FILE_KICHBAN_MD;
static bool cheDo3File           = true;
static bool dbThayDoi            = false;

static void hienMenu()
{
    String trangThai = dbThayDoi ? " [*]" : "";
    String tieuDe = String("QUAN LY BAI BAO KHOA HOC (BB: ") + String::fromInt(BaiBaoKH::getSize()) +
                    " | TC: " + String::fromInt(TapChi::getSize()) +
                    " | TG: " + String::fromInt(TacGia::getSize()) + trangThai + ")";
    DinhDang::inTieuDeMenu(tieuDe);
    DinhDang::inDong2Cot("[ QUAN LY BAI BAO (BaiBaoKH) ]",       "[ TAC GIA & TAP CHI ]");
    DinhDang::inDong2Cot(" 1. In DS Bai bao & Truy xuat Ma",     "11. Quan ly Tac gia (DS/Them/Sua)");
    DinhDang::inDong2Cot(" 2. Them Bai bao vao dau DS",           "12. Quan ly Tap chi (DS/Them/Sua)");
    DinhDang::inDong2Cot(" 3. Them Bai bao vao cuoi DS",          "13. Truy xuat nhanh theo Ma");
    DinhDang::inDong2Cot(" 4. Chen Bai bao tai vi tri k",         "-------------------------------------");
    DinhDang::inDong2Cot(" 5. Chen Bai bao co thu tu",            "[ THONG KE & DA FILE (records/) ]");
    DinhDang::inDong2Cot(" 6. Tim kiem Bai bao",                 "14. Thong ke & Xuat bao cao");
    DinhDang::inDong2Cot(" 7. Loc Bai bao & Xuat file",           "15. Nap/Xuat he thong 3 file");
    DinhDang::inDong2Cot(" 8. Sap xep danh sach Bai bao",         "16. Nap/Xuat 1 file kich ban");
    DinhDang::inDong2Cot(" 9. Sua thong tin Bai bao",             "-------------------------------------");
    DinhDang::inDong2Cot("10. Xoa Bai bao",                       " 0. Thoat chuong trinh");
    DinhDang::inChanMenu();
}

static void xemChiTiet(const ThucThe& doiTuong)
{
    doiTuong.Xuatthongtin();
}

static void chucNangThem(bool dau)
{
    do {
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        BaiBaoKH* bb = nullptr;
        try {
            cout << "\n--- " << (dau ? "THEM BAI BAO VAO DAU DANH SACH" : "THEM BAI BAO VAO CUOI DANH SACH") << " ---\n";
            bb = BaiBaoKH::taoBaiBaoTuBanPhim();
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb->getMaBaiBao() << "'.\n";
                } else {
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan them bai bao '") + bb->getMaBaiBao() + "'?")) {
                    if (dau) BaiBaoKH::addfirst(*bb);
                    else BaiBaoKH::addlast(*bb);
                    dbThayDoi = true;
                    cout << "Da them bai bao '" << bb->getMaBaiBao() << "'.\n";
                } else {
                    cout << "Da huy thao tac them.\n";
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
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
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        BaiBaoKH* bb = nullptr;
        try {
            cout << "\n--- CHEN BAI BAO TAI VI TRI BAT KY ---\n";
            int maxVt = BaiBaoKH::getSize() + 1;
            int k = NhapLieu::docSo(String("Nhap vi tri can chen (1..") + String::fromInt(maxVt) + ", nhap 0 de thoat): ",
                                    0, maxVt);
            if (k == 0) return;

            bb = BaiBaoKH::taoBaiBaoTuBanPhim();
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb->getMaBaiBao() << "'.\n";
                } else {
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb->getMaBaiBao() +
                                      "' tai vi tri " + String::fromInt(k) + "?")) {
                    BaiBaoKH::add(k, *bb);
                    dbThayDoi = true;
                    cout << "Da chen bai bao '" << bb->getMaBaiBao() << "' tai vi tri " << k << ".\n";
                } else {
                    cout << "Da huy thao tac chen.\n";
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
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
    DinhDang::inDong2Cot(" 1. Ma bai bao",            " 5. Ten tap chi / Hoi nghi");
    DinhDang::inDong2Cot(" 2. Ten bai bao",           " 6. Nha xuat ban / Hoi nghi");
    DinhDang::inDong2Cot(" 3. Ma tac gia (dau tien)", " 7. Nam xuat ban");
    DinhDang::inDong2Cot(" 4. Ma tap chi",            " 0. Quay lai menu chinh");
    DinhDang::inChanMenu();
}

static void chucNangChenCoThuTu()
{
    do {
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        BaiBaoKH* bb = nullptr;
        try {
            hienTieuChi();
            int tc = NhapLieu::docSo("Chon tieu chi sap xep (1..7, 0 de thoat): ", 0, 7);
            if (tc == 0) return;
            int chieu = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan, 0: Thoat): ", 0, 2);
            if (chieu == 0) return;
            bool tang = (chieu == 1);

            bb = BaiBaoKH::taoBaiBaoTuBanPhim();
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            cout << "\nThong tin bai bao vua nhap:\n";
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    cout << "Da ghi de bai bao '" << bb->getMaBaiBao() << "'.\n";
                } else {
                    cout << "Da huy thao tac ghi de.\n";
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb->getMaBaiBao() + "' theo thu tu?")) {
                    Sort::addSorted(*bb, tc, tang);
                    dbThayDoi = true;
                    cout << "Da chen bai bao '" << bb->getMaBaiBao() << "' theo thu tu.\n";
                } else {
                    cout << "Da huy thao tac chen.\n";
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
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
    while (true) {
        DinhDang::inTieuDeMenu("TIM KIEM BAI BAO THEO TIEU CHI");
        DinhDang::inDong2Cot(" 1. Ma bai bao",      " 8. Vai tro tac gia");
        DinhDang::inDong2Cot(" 2. Ten bai bao",     " 9. Ma tap chi");
        DinhDang::inDong2Cot(" 3. Ma tac gia",      "10. Ten tap chi");
        DinhDang::inDong2Cot(" 4. Ten tac gia",     "11. Phan loai tap chi (QT/TN)");
        DinhDang::inDong2Cot(" 5. Don vi cong tac", "12. Nha xuat ban");
        DinhDang::inDong2Cot(" 6. Hoc vi tac gia",  "13. Nam xuat ban");
        DinhDang::inDong2Cot(" 7. Linh vuc TG",     " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon tieu chi tim kiem (0..13): ", 0, 13);
            if (c == 0) return;
            int soKq = 0;
            if (c == 13) {
                soKq = Search::searchYear(NhapLieu::docSo("Nhap nam xuat ban (1900..2100): ", 1900, 2100));
            } else {
                String key = NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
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
                    case 6: soKq = Search::searchAuthorDegree(key); break;
                    case 7: soKq = Search::searchAuthorField(key); break;
                    case 8: soKq = Search::searchAuthorRole(key); break;
                    case 9: soKq = Search::searchJournalID(key); break;
                    case 10: soKq = Search::searchJournalName(key); break;
                    case 11: soKq = Search::searchJournalType(key); break;
                    default: soKq = Search::searchPublisher(key); break;
                }
            }
            if (soKq == 0) cout << "Khong tim thay mau tin phu hop.\n";
            else {
                cout << "Tim thay " << soKq << " mau tin.\n";
                if (c != 1) Search::hoiTruyXuatNhanh();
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
        DinhDang::inDong2Cot(" 5. Loai / Dac thu tap chi",    "14. Linh vuc tac gia");
        DinhDang::inDong2Cot(" 6. Nha xuat ban",              "15. Vai tro tac gia trong BB");
        DinhDang::inDong2Cot(" 7. So xuat ban (khoang)",      "16. Lien he (Email/SDT/Dia chi)");
        DinhDang::inDong2Cot(" 8. Tap xuat ban (khoang)",     "-------------------------------------");
        DinhDang::inDong2Cot(" 9. Nam xuat ban (khoang)",     " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int tc = NhapLieu::docSo("Chon truong can loc (0..16): ", 0, 16);
            if (tc == 0) break;

            String tuKhoa = "";
            int tuSo = 0, denSo = 0;
            if (tc == 7 || tc == 8) {
                tuSo = NhapLieu::docSo("Nhap gia tri bat dau (>= 1): ", 1, 100000);
                denSo = NhapLieu::docSo(String("Nhap gia tri ket thuc (>=") + String::fromInt(tuSo) + "): ", tuSo, 100000);
            } else if (tc == 9) {
                tuSo = NhapLieu::docSo("Nhap nam bat dau (1900..2100): ", 1900, 2100);
                denSo = NhapLieu::docSo(String("Nhap nam ket thuc (") + String::fromInt(tuSo) + "..2100): ", tuSo, 2100);
            } else {
                tuKhoa = NhapLieu::docDong("Nhap gia tri / tu khoa can loc (nhap 0 de huy): ", false, true).trim();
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
                 << " 2. Truy xuat chi tiet Ma BB / Ma TC / Ma TG tu ket qua\n"
                 << " 3. Loc tiep tren danh sach ket qua nay (ket hop them dieu kien)\n"
                 << " 4. Dat lai bo loc (loc lai tren toan bo " << BaiBaoKH::getSize() << " bai bao)\n"
                 << " 0. Quay lai menu chinh\n"
                 << "----------------------------------------------------------------------\n";
            int hanhDong = NhapLieu::docSo("Chon thao tac tiep theo (0..4): ", 0, 4);
            if (hanhDong == 0) break;
            if (hanhDong == 1) {
                xuatKetQuaLocRaFile(dsLoc, soLoc);
                if (!NhapLieu::hoiTiepTuc("Ban co muon tiep tuc o lai chuc nang Loc khong?")) break;
                napDanhSachConTro(dsLoc, soLoc);
            } else if (hanhDong == 2) {
                Search::hoiTruyXuatNhanh();
            } else if (hanhDong == 4) {
                napDanhSachConTro(dsLoc, soLoc);
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) break;
        }
    }
    delete[] dsLoc;
}

static void chucNangSapXep()
{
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
            Search::hoiTruyXuatNhanh();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangSuaBaiBao()
{
    if (BaiBaoKH::isEmpty()) {
        cout << "Danh sach bai bao hien dang rong!\n";
        return;
    }
    do {
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        try {
            BaiBaoKH* p = nullptr;
            while (true) {
                String ma = NhapLieu::docDong("Nhap ma bai bao can sua (nhap 0 de thoat): ", false, true).trim();
                p = Search::searchID(ma);
                if (p) break;
                NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay bai bao co ma '") + ma + "'");
            }
            String truocKhiSua = p->toDong();
            cout << "\nThong tin hien tai cua bai bao:\n";
            xemChiTiet(*p);
            p->Suathongtin();
            if (p->toDong() != truocKhiSua || TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) {
                dbThayDoi = true;
            }
            cout << "\nThong tin bai bao sau khi sua:\n";
            xemChiTiet(*p);
        } catch (const LoiNgoaiLe& e) {
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            if (e.laHuy()) {
                cout << "-> " << e.what() << ".\n";
                return;
            }
            cout << "Loi: " << e.what() << "\n";
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua bai bao khac khong?"));
}

static void chucNangXoaBaiBao()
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
                        String ma = NhapLieu::docDong("Nhap ma bai bao can xoa (nhap 0 de huy): ", false, true).trim();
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
                        cout << "Da xoa toan bo danh sach bai bao.\n";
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

static void chucNangQuanLyTacGia()
{
    while (true) {
        DinhDang::inTieuDeMenu(String("QUAN LY TAC GIA (Hien co: ") + String::fromInt(TacGia::getSize()) + " tac gia)");
        DinhDang::inDong2Cot(" 1. In DS Tac gia & Truy xuat Ma", " 4. Sua thong tin Tac gia theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tac gia chi tiet",     " 5. Xoa Tac gia theo Ma");
        DinhDang::inDong2Cot(" 3. Them / Ghi de Tac gia moi",    " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..5): ", 0, 5);
            if (c == 0) return;
            if (c == 1) {
                Search::xuatTatCaTacGia();
                if (!TacGia::isEmpty()) Search::hoiTruyXuatNhanh();
            } else if (c == 2) {
                while (true) {
                    DinhDang::inTieuDeMenu("TRA CUU TAC GIA THEO TIEU CHI");
                    DinhDang::inDong2Cot(" 1. Theo Ma tac gia",             " 5. Theo Linh vuc nghien cuu");
                    DinhDang::inDong2Cot(" 2. Theo Ho ten",                 " 6. Theo Lien he (Email/SDT/DC)");
                    DinhDang::inDong2Cot(" 3. Theo Don vi cong tac",        " 0. Quay lai");
                    DinhDang::inDong2Cot(" 4. Theo Hoc vi",                 "");
                    DinhDang::inChanMenu();
                    int tc = NhapLieu::docSo("Chon tieu chi (0..6): ", 0, 6);
                    if (tc == 0) break;
                    String key = NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
                    int kq = Search::traCuuTacGia(tc, key);
                    if (kq == 0) cout << "Khong tim thay tac gia phu hop.\n";
                    else cout << "Tim thay " << kq << " tac gia phu hop.\n";
                }
            } else if (c == 3) {
                do {
                    try {
                        TacGia tg;
                        tg.Nhapthongtin();
                        cout << "\nThong tin tac gia vua nhap:\n";
                        xemChiTiet(tg);
                        bool tonTai = (TacGia::timID(tg.getMaTacGia()) != nullptr);
                        String hoi = tonTai ? (String("Xac nhan GHI DE tac gia '") + tg.getMaTacGia() + "'?")
                                            : (String("Xac nhan them tac gia '") + tg.getMaTacGia() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            TacGia::ghiDeHoacThem(tg);
                            dbThayDoi = true;
                            cout << "Da luu tac gia '" << tg.getMaTacGia() << "'.\n";
                        } else {
                            cout << "Da huy thao tac.\n";
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them tac gia khac khong?"));
            } else if (c == 4) {
                if (TacGia::isEmpty()) { cout << "Danh sach tac gia rong!\n"; continue; }
                do {
                    try {
                        TacGia* tg = nullptr;
                        while (true) {
                            String ma = NhapLieu::docDong("Nhap ma tac gia can sua (nhap 0 de huy): ", false, true).trim();
                            tg = TacGia::timID(ma);
                            if (tg) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tac gia co ma '") + ma + "'");
                        }
                        String truoc = tg->toDong();
                        tg->xuatChiTietKemBaiBao();
                        tg->Suathongtin();
                        if (tg->toDong() != truoc) dbThayDoi = true;
                        tg->xuatChiTietKemBaiBao();
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua tac gia khac khong?"));
            } else if (c == 5) {
                if (TacGia::isEmpty()) { cout << "Danh sach tac gia rong!\n"; continue; }
                do {
                    try {
                        TacGia* tg = nullptr;
                        while (true) {
                            String ma = NhapLieu::docDong("Nhap ma tac gia can xoa (nhap 0 de huy): ", false, true).trim();
                            tg = TacGia::timID(ma);
                            if (tg) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tac gia co ma '") + ma + "'");
                        }
                        String maBBLoi;
                        if (BaiBaoKH::coBaiBaoChiCoTacGia(tg->getMaTacGia(), maBBLoi)) {
                            cout << "Loi: Khong the xoa tac gia '" << tg->getMaTacGia()
                                 << "' vi bai bao '" << maBBLoi << "' chi co duy nhat tac gia nay!\n";
                            break;
                        }
                        tg->xuatChiTietKemBaiBao();
                        int soBB = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
                        String hoi = soBB > 0
                            ? (String("Tac gia nay dang gop mat trong ") + String::fromInt(soBB) + " bai bao. Xac nhan xoa va go khoi cac bai bao?")
                            : (String("Xac nhan xoa tac gia '") + tg->getMaTacGia() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            String maXoa = tg->getMaTacGia();
                            BaiBaoKH::goBoTacGiaKhoiTatCaBaiBao(maXoa);
                            TacGia::removeID(maXoa);
                            dbThayDoi = true;
                            cout << "Da xoa tac gia '" << maXoa << "'.\n";
                        } else {
                            cout << "Da huy thao tac xoa.\n";
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    if (cin.eof() || TacGia::isEmpty()) break;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa tac gia khac khong?"));
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangQuanLyTapChi()
{
    while (true) {
        DinhDang::inTieuDeMenu(String("QUAN LY TAP CHI (Hien co: ") + String::fromInt(TapChi::getSize()) + " tap chi)");
        DinhDang::inDong2Cot(" 1. In DS Tap chi & Truy xuat Ma", " 4. Sua thong tin Tap chi theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tap chi chi tiet",     " 5. Xoa Tap chi theo Ma");
        DinhDang::inDong2Cot(" 3. Them / Ghi de Tap chi moi",    " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..5): ", 0, 5);
            if (c == 0) return;
            if (c == 1) {
                Search::xuatTatCaTapChi();
                if (!TapChi::isEmpty()) Search::hoiTruyXuatNhanh();
            } else if (c == 2) {
                while (true) {
                    DinhDang::inTieuDeMenu("TRA CUU TAP CHI THEO TIEU CHI");
                    DinhDang::inDong2Cot(" 1. Theo Ma tap chi",             " 4. Theo Nha xuat ban");
                    DinhDang::inDong2Cot(" 2. Theo Ten tap chi",            " 5. Theo Chi tiet (Chi muc/ISSN/Q)");
                    DinhDang::inDong2Cot(" 3. Theo Phan loai (QT/TN)",      " 0. Quay lai");
                    DinhDang::inChanMenu();
                    int tc = NhapLieu::docSo("Chon tieu chi (0..5): ", 0, 5);
                    if (tc == 0) break;
                    String key = NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
                    int kq = Search::traCuuTapChi(tc, key);
                    if (kq == 0) cout << "Khong tim thay tap chi phu hop.\n";
                    else cout << "Tim thay " << kq << " tap chi phu hop.\n";
                }
            } else if (c == 3) {
                do {
                    TapChi* tc = nullptr;
                    try {
                        tc = TapChi::taoTapChiTuBanPhim();
                        cout << "\nThong tin tap chi vua nhap:\n";
                        xemChiTiet(*tc);
                        bool tonTai = (TapChi::timID(tc->getMaTapChi()) != nullptr);
                        String hoi = tonTai ? (String("Xac nhan GHI DE tap chi '") + tc->getMaTapChi() + "'?")
                                            : (String("Xac nhan them tap chi '") + tc->getMaTapChi() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            TapChi::ghiDeHoacThem(*tc);
                            dbThayDoi = true;
                            cout << "Da luu tap chi '" << tc->getMaTapChi() << "'.\n";
                        } else {
                            cout << "Da huy thao tac.\n";
                        }
                    } catch (const LoiNgoaiLe& e) {
                        delete tc;
                        tc = nullptr;
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    delete tc;
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them tap chi khac khong?"));
            } else if (c == 4) {
                if (TapChi::isEmpty()) { cout << "Danh sach tap chi rong!\n"; continue; }
                do {
                    try {
                        TapChi* tc = nullptr;
                        while (true) {
                            String ma = NhapLieu::docDong("Nhap ma tap chi can sua (nhap 0 de huy): ", false, true).trim();
                            tc = TapChi::timID(ma);
                            if (tc) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        }
                        String truoc = tc->toDong();
                        tc->xuatChiTietKemBaiBao();
                        tc->Suathongtin();
                        if (tc->toDong() != truoc) dbThayDoi = true;
                        tc->xuatChiTietKemBaiBao();
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua tap chi khac khong?"));
            } else if (c == 5) {
                if (TapChi::isEmpty()) { cout << "Danh sach tap chi rong!\n"; continue; }
                do {
                    try {
                        TapChi* tc = nullptr;
                        while (true) {
                            String ma = NhapLieu::docDong("Nhap ma tap chi can xoa (nhap 0 de huy): ", false, true).trim();
                            tc = TapChi::timID(ma);
                            if (tc) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        }
                        int soBB = BaiBaoKH::demBaiBaoCuaTapChi(tc->getMaTapChi());
                        if (soBB > 0) {
                            cout << "Loi: Khong the xoa tap chi '" << tc->getMaTapChi()
                                 << "' vi dang co " << soBB << " bai bao tham chieu: "
                                 << BaiBaoKH::danhSachMaBaiBaoCuaTapChi(tc->getMaTapChi()) << "!\n";
                            break;
                        }
                        tc->xuatChiTietKemBaiBao();
                        if (NhapLieu::xacNhan(String("Xac nhan xoa tap chi '") + tc->getMaTapChi() + "'?")) {
                            String maXoa = tc->getMaTapChi();
                            TapChi::removeID(maXoa);
                            dbThayDoi = true;
                            cout << "Da xoa tap chi '" << maXoa << "'.\n";
                        } else {
                            cout << "Da huy thao tac xoa.\n";
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        cout << "Loi: " << e.what() << "\n";
                    }
                    if (cin.eof() || TapChi::isEmpty()) break;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa tap chi khac khong?"));
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangThongKe()
{
    while (true) {
        DinhDang::inTieuDeMenu("THONG KE & XUAT BAO CAO THONG KE");
        DinhDang::inDong2Cot(" 1. Theo nam xuat ban",          " 4. Theo tac gia (so BB gop mat)");
        DinhDang::inDong2Cot(" 2. Theo loai tap chi (QT/TN)",  " 5. Xem tat ca thong ke tren man hinh");
        DinhDang::inDong2Cot(" 3. Theo nha xuat ban",          " 6. Xuat 3 file thong ke (records/)");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon (0..6): ", 0, 6);
            if (c == 0) return;
            if (c == 1 || c == 5) ThongKe::ThongkeNam();
            if (c == 2 || c == 5) ThongKe::ThongkeLoai();
            if (c == 3 || c == 5) ThongKe::ThongkeNXB();
            if (c == 4 || c == 5) ThongKe::ThongkeTacGia();
            if (c == 6) {
                File::xuatTatCaBaoCao();
                cout << "Da xuat 3 file thong ke vao thu muc records/:\n"
                     << "  - records/tacgia_statistics.txt\n"
                     << "  - records/tapchi_statistics.txt\n"
                     << "  - records/baibao_statistics.txt\n";
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangHeThong3File()
{
    while (true) {
        DinhDang::inTieuDeMenu("QUAN LY HE THONG 3 FILE DOC LAP (records/)");
        DinhDang::inDong2Cot(" 1. Nap 3 file mac dinh (TG/TC/BB)", " 3. Luu ra 3 file mac dinh");
        DinhDang::inDong2Cot(" 2. Nap 3 file tuy chon (records/)", " 4. Luu ra 3 file tuy chon");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon (0..4): ", 0, 4);
            if (c == 0) return;
            if (c == 1 || c == 2) {
                String fTG = (c == 1) ? String(FILE_TACGIA_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file Tac gia (trong records/, khong can .txt, 0 de huy): ", false, true));
                String fTC = (c == 1) ? String(FILE_TAPCHI_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file Tap chi (trong records/, khong can .txt, 0 de huy): ", false, true));
                String fBB = (c == 1) ? String(FILE_BAIBAO_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file Bai bao (trong records/, khong can .txt, 0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan nap du lieu tu bo 3 file: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::docHeThong(fTG, fTC, fBB);
                    fileTGHienTai = fTG;
                    fileTCHienTai = fTC;
                    fileBBHienTai = fBB;
                    cheDo3File = true;
                    dbThayDoi = false;
                    cout << "Da nap thanh cong " << TacGia::getSize() << " tac gia, "
                         << TapChi::getSize() << " tap chi, " << n << " bai bao.\n";
                }
            } else {
                String fTG = (c == 3) ? String(FILE_TACGIA_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file xuat Tac gia (khong can .txt, 0 de huy): ", false, true));
                String fTC = (c == 3) ? String(FILE_TAPCHI_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file xuat Tap chi (khong can .txt, 0 de huy): ", false, true));
                String fBB = (c == 3) ? String(FILE_BAIBAO_MD)
                                      : File::chuanHoaTenFile(NhapLieu::docDong("Ten file xuat Bai bao (khong can .txt, 0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan ghi he thong ra: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::xuatHeThong(fTG, fTC, fBB);
                    fileTGHienTai = fTG;
                    fileTCHienTai = fTC;
                    fileBBHienTai = fBB;
                    cheDo3File = true;
                    dbThayDoi = false;
                    cout << "Da luu " << TacGia::getSize() << " tac gia, "
                         << TapChi::getSize() << " tap chi, " << n << " bai bao.\n";
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static void chucNangFileKichBan()
{
    while (true) {
        DinhDang::inTieuDeMenu("NAP / XUAT 1 FILE KICH BAN HOAC TONG HOP (records/)");
        DinhDang::inDong2Cot(" 1. Export toan bo ra 1 file (.txt)", " 3. Nap them (gop vao DB) tu 1 file");
        DinhDang::inDong2Cot(" 2. Nap lai (thay the DB) tu 1 file", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (c == 0) return;
            String tenNhap = NhapLieu::docDong("Nhap ten file trong thu muc records/ (khong can .txt, 0 de huy): ", false, true);
            String tenFile = File::chuanHoaTenFile(tenNhap);
            if (c == 1) {
                if (NhapLieu::xacNhan(String("Xac nhan xuat toan bo he thong ra '") + tenFile + "'?")) {
                    int n = File::xuatFile(tenFile);
                    if (!cheDo3File && tenFile.equalsIgnoreCase(fileTongHopHienTai)) dbThayDoi = false;
                    cout << "Da xuat " << TacGia::getSize() << " TG, " << TapChi::getSize()
                         << " TC, " << n << " BB ra file '" << tenFile << "'.\n";
                }
            } else {
                bool thayThe = (c == 2);
                String cauHoi = thayThe ? (String("Xac nhan XOA DB hien tai va nap lai tu '") + tenFile + "'?")
                                        : (String("Xac nhan nap them du lieu tu '") + tenFile + "'?");
                if (NhapLieu::xacNhan(cauHoi)) {
                    int n = thayThe ? File::docFile(tenFile) : File::themTuFile(tenFile, true);
                    if (thayThe) {
                        fileTongHopHienTai = tenFile;
                        cheDo3File = false;
                        dbThayDoi = false;
                    } else if (n > 0) {
                        dbThayDoi = true;
                    }
                    cout << "Da nap " << n << " bai bao tu file '" << tenFile << "'.\n";
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) cout << "Loi: " << e.what() << "\n";
            if (cin.eof()) return;
        }
    }
}

static bool xuLyLuuTruocKhiThoat()
{
    if (!dbThayDoi || cin.eof()) return true;
    while (true) {
        DinhDang::inTieuDeMenu("DU LIEU DA THAY DOI! BAN MUON LUU TRUOC KHI THOAT?");
        String muc1 = cheDo3File ? String(" 1. Ghi de bo 3 file (TG/TC/BB)")
                                 : (String(" 1. Ghi de (") + fileTongHopHienTai + ")");
        DinhDang::inDong2Cot(muc1,                             " 3. Huy bo (thoat khong luu)");
        DinhDang::inDong2Cot(" 2. Luu ra file moi (records/)", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int chon = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (chon == 0) return false;
            if (chon == 3) {
                cout << "Da huy bo cac thay doi chua luu.\n";
                return true;
            }
            if (chon == 1) {
                if (cheDo3File) {
                    int n = File::xuatHeThong(fileTGHienTai, fileTCHienTai, fileBBHienTai);
                    dbThayDoi = false;
                    cout << "Da ghi de " << TacGia::getSize() << " TG, " << TapChi::getSize()
                         << " TC, " << n << " BB vao bo 3 file.\n";
                } else {
                    int n = File::xuatFile(fileTongHopHienTai);
                    dbThayDoi = false;
                    cout << "Da ghi de " << n << " bai bao vao file '" << fileTongHopHienTai << "'.\n";
                }
                return true;
            }
            if (chon == 2) {
                cout << "-> Chon kieu luu moi: 1. Bo 3 file doc lap (TG/TC/BB)   2. 1 file tong hop\n";
                int kieu = NhapLieu::docSo("   Chon (0 de huy, 1..2): ", 0, 2);
                if (kieu == 0) continue;
                if (kieu == 1) {
                    String fTG = File::chuanHoaTenFile(NhapLieu::docDong("Ten file Tac gia moi (0 de huy): ", false, true));
                    String fTC = File::chuanHoaTenFile(NhapLieu::docDong("Ten file Tap chi moi (0 de huy): ", false, true));
                    String fBB = File::chuanHoaTenFile(NhapLieu::docDong("Ten file Bai bao moi (0 de huy): ", false, true));
                    int n = File::xuatHeThong(fTG, fTC, fBB);
                    fileTGHienTai = fTG;
                    fileTCHienTai = fTC;
                    fileBBHienTai = fBB;
                    cheDo3File = true;
                    dbThayDoi = false;
                    cout << "Da luu " << n << " bai bao ra bo 3 file moi.\n";
                    return true;
                } else {
                    String tenMoi = File::chuanHoaTenFile(NhapLieu::docDong("Ten file moi (0 de huy): ", false, true));
                    int n = File::xuatFile(tenMoi);
                    fileTongHopHienTai = tenMoi;
                    cheDo3File = false;
                    dbThayDoi = false;
                    cout << "Da luu " << n << " bai bao ra file moi '" << tenMoi << "'.\n";
                    return true;
                }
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
        int n = File::docHeThong(FILE_TACGIA_MD, FILE_TAPCHI_MD, FILE_BAIBAO_MD);
        cheDo3File = true;
        dbThayDoi = false;
        cout << "Da nap he thong tu 3 file (records/tacgia.txt, tapchi.txt, baibao.txt): "
             << TacGia::getSize() << " tac gia, "
             << TapChi::getSize() << " tap chi, "
             << n << " bai bao.\n";
    } catch (const LoiNgoaiLe&) {
        try {
            fileTongHopHienTai = File::chuanHoaTenFile(FILE_KICHBAN_MD);
            int n = File::docFile(fileTongHopHienTai);
            cheDo3File = false;
            dbThayDoi = false;
            cout << "Da nap " << n << " bai bao tu file '" << fileTongHopHienTai << "'.\n";
        } catch (const LoiNgoaiLe& e) {
            cout << "Canh bao: " << e.what() << ". Danh sach bat dau rong.\n";
        }
    }

    int chon = -1;
    do {
        hienMenu();
        try {
            chon = NhapLieu::docSo("Chon chuc nang (0..16): ", 0, 16);
            switch (chon) {
                case 1:
                    BaiBaoKH::print();
                    if (!BaiBaoKH::isEmpty()) Search::hoiTruyXuatNhanh();
                    break;
                case 2: chucNangThem(true); break;
                case 3: chucNangThem(false); break;
                case 4: chucNangChenViTri(); break;
                case 5: chucNangChenCoThuTu(); break;
                case 6: chucNangTimKiem(); break;
                case 7: chucNangLoc(); break;
                case 8: chucNangSapXep(); break;
                case 9: chucNangSuaBaiBao(); break;
                case 10: chucNangXoaBaiBao(); break;
                case 11: chucNangQuanLyTacGia(); break;
                case 12: chucNangQuanLyTapChi(); break;
                case 13:
                    TapChi::inTomTatMa();
                    TacGia::inTomTatMa();
                    Search::hoiTruyXuatNhanh();
                    break;
                case 14: chucNangThongKe(); break;
                case 15: chucNangHeThong3File(); break;
                case 16: chucNangFileKichBan(); break;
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
