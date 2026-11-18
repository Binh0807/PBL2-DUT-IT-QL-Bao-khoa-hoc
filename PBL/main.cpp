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
    DinhDang::inDong2Cot(" 5. Chen Bai bao co thu tu",            "[ THONG KE & FILE ]");
    DinhDang::inDong2Cot(" 6. Tim kiem Bai bao",                 "14. Thong ke & Xuat bao cao");
    DinhDang::inDong2Cot(" 7. Loc Bai bao & Xuat file",          "15. Nhap/Xuat file rieng & 3 file");
    DinhDang::inDong2Cot(" 8. Sap xep danh sach Bai bao",         "16. Nap/Xuat 1 file tong hop");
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
            DinhDang::inThongTin(String("\n--- ") + (dau ? "THEM BAI BAO VAO DAU DANH SACH" : "THEM BAI BAO VAO CUOI DANH SACH") + " ---");
            bb = BaiBaoKH::taoBaiBaoTuBanPhim();
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            DinhDang::inThongTin("\nThong tin bai bao vua nhap:");
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da ghi de bai bao '") + bb->getMaBaiBao() + "'.");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac ghi de.");
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan them bai bao '") + bb->getMaBaiBao() + "'?")) {
                    if (dau) BaiBaoKH::addfirst(*bb);
                    else BaiBaoKH::addlast(*bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da them bai bao '") + bb->getMaBaiBao() + "'.");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac them.");
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            if (e.laHuy()) {
                DinhDang::inCanhBao(String("-> ") + e.what() + ".");
                return;
            }
            DinhDang::inLoi(e.what());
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
            DinhDang::inThongTin("\n--- CHEN BAI BAO TAI VI TRI BAT KY ---");
            int maxVt = BaiBaoKH::getSize() + 1;
            int k = NhapLieu::docSo(String("Nhap vi tri can chen (1..") + String::fromInt(maxVt) + ", nhap 0 de thoat): ",
                                    0, maxVt);
            if (k == 0) return;

            bb = BaiBaoKH::taoBaiBaoTuBanPhim();
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            DinhDang::inThongTin("\nThong tin bai bao vua nhap:");
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da ghi de bai bao '") + bb->getMaBaiBao() + "'.");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac ghi de.");
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb->getMaBaiBao() +
                                      "' tai vi tri " + String::fromInt(k) + "?")) {
                    BaiBaoKH::add(k, *bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da chen bai bao '") + bb->getMaBaiBao() + "' tai vi tri " + String::fromInt(k) + ".");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac chen.");
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            if (e.laHuy()) {
                DinhDang::inCanhBao(String("-> ") + e.what() + ".");
                return;
            }
            DinhDang::inLoi(e.what());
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
            DinhDang::inThongTin("\nThong tin bai bao vua nhap:");
            xemChiTiet(*bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb->getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb->getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(*bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da ghi de bai bao '") + bb->getMaBaiBao() + "'.");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac ghi de.");
                }
            } else {
                if (NhapLieu::xacNhan(String("Xac nhan chen bai bao '") + bb->getMaBaiBao() + "' theo thu tu?")) {
                    Sort::addSorted(*bb, tc, tang);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da chen bai bao '") + bb->getMaBaiBao() + "' theo thu tu.");
                } else {
                    DinhDang::inCanhBao("Da huy thao tac chen.");
                }
            }
            delete bb;
            bb = nullptr;
        } catch (const LoiNgoaiLe& e) {
            delete bb;
            bb = nullptr;
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            if (e.laHuy()) {
                DinhDang::inCanhBao(String("-> ") + e.what() + ".");
                return;
            }
            DinhDang::inLoi(e.what());
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc chen bai bao khac khong?"));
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
            } else if (c == 1) {
                BaiBaoKH::print();
                String key = NhapLieu::docMa("Nhap ma bai bao (so hoac ma, VD: 001 -> BB001, 0 de quay lai): ", "BB", true);
                BaiBaoKH* p = Search::searchID(key);
                if (p) { xemChiTiet(*p); soKq = 1; }
            } else if (c == 3) {
                TacGia::print();
                String key = NhapLieu::docMa("Nhap ma tac gia (so hoac ma, VD: 01 -> TG01, 0 de quay lai): ", "TG", true);
                soKq = Search::searchAuthorID(key);
            } else if (c == 9) {
                TapChi::print();
                String key = NhapLieu::docMa("Nhap ma tap chi (so hoac ma, VD: 01 -> TC01, 0 de quay lai): ", "TC", true);
                soKq = Search::searchJournalID(key);
            } else {
                String key = NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
                switch (c) {
                    case 2: soKq = Search::searchName(key); break;
                    case 4: soKq = Search::searchAuthorName(key); break;
                    case 5: soKq = Search::searchAuthorUnit(key); break;
                    case 6: soKq = Search::searchAuthorDegree(key); break;
                    case 7: soKq = Search::searchAuthorField(key); break;
                    case 8: soKq = Search::searchAuthorRole(key); break;
                    case 10: soKq = Search::searchJournalName(key); break;
                    case 11: soKq = Search::searchJournalType(key); break;
                    default: soKq = Search::searchPublisher(key); break;
                }
            }
            if (soKq == 0) DinhDang::inCanhBao("Khong tim thay mau tin phu hop.");
            else {
                DinhDang::inThanhCong(String("Tim thay ") + String::fromInt(soKq) + " mau tin.");
                if (c != 1) Search::hoiTruyXuatNhanh();
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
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
        String tenNhap = NhapLieu::docDong("Nhap ten file moi (0 de huy): ", false, true);
        String tenFile = File::chuanHoaTenFileXuat(tenNhap);
        if (!NhapLieu::xacNhan(String("Xac nhan xuat ") + String::fromInt(soLoc) +
                               " bai bao da loc ra '" + tenFile + "'?")) {
            DinhDang::inCanhBao("Da huy xuat file.");
            return;
        }
        try {
            int n = File::xuatDanhSach(tenFile, dsLoc, soLoc);
            DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + tenFile + "', " + String::fromInt(n) + " bai bao).");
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
        DinhDang::inCanhBao("Danh sach bai bao hien dang rong!");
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
            } else if (tc == 1) {
                BaiBaoKH::print();
                tuKhoa = NhapLieu::docMa("Nhap ma bai bao can loc (VD: 001 -> BB001, 0 de huy): ", "BB", true);
            } else if (tc == 3) {
                TapChi::print();
                tuKhoa = NhapLieu::docMa("Nhap ma tap chi can loc (VD: 01 -> TC01, 0 de huy): ", "TC", true);
            } else if (tc == 10) {
                TacGia::print();
                tuKhoa = NhapLieu::docMa("Nhap ma tac gia can loc (VD: 01 -> TG01, 0 de huy): ", "TG", true);
            } else {
                tuKhoa = NhapLieu::docDong("Nhap gia tri / tu khoa can loc (nhap 0 de huy): ", false, true).trim();
            }

            soLoc = Search::locBaiBao(dsLoc, soLoc, tc, tuKhoa, tuSo, denSo);
            if (soLoc == 0) {
                DinhDang::inCanhBao("Khong co bai bao nao thoa man dieu kien loc!");
                cout << "-> 1. Dat lai bo loc va loc tiep   0. Quay lai menu chinh\n";
                int chon = NhapLieu::docSo("Chon (0..1): ", 0, 1);
                if (chon == 0) break;
                napDanhSachConTro(dsLoc, soLoc);
                continue;
            }

            DinhDang::inThanhCong(String("=> Loc duoc ") + String::fromInt(soLoc) + " bai bao hop le.");
            cout << DinhDang::MAU_CYAN << "----------------------------------------------------------------------\n" << DinhDang::MAU_RESET
                 << " 1. Xuat du lieu da loc ra file moi\n"
                 << " 2. Truy xuat chi tiet Ma BB / Ma TC / Ma TG tu ket qua\n"
                 << " 3. Loc tiep tren danh sach ket qua nay (ket hop them dieu kien)\n"
                 << " 4. Dat lai bo loc (loc lai tren toan bo " << BaiBaoKH::getSize() << " bai bao)\n"
                 << " 0. Quay lai menu chinh\n"
                 << DinhDang::MAU_CYAN << "----------------------------------------------------------------------\n" << DinhDang::MAU_RESET;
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
            if (!e.laHuy()) DinhDang::inLoi(e.what());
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
            DinhDang::inThanhCong("Da sap xep danh sach.");
            BaiBaoKH::print();
            Search::hoiTruyXuatNhanh();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangSuaBaiBao()
{
    if (BaiBaoKH::isEmpty()) {
        DinhDang::inCanhBao("Danh sach bai bao hien dang rong!");
        return;
    }
    do {
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        try {
            BaiBaoKH::print();
            BaiBaoKH* p = nullptr;
            while (true) {
                String ma = NhapLieu::docMa("Nhap ma bai bao can sua (so hoac ma, VD: 001 -> BB001, 0 de thoat): ", "BB", true);
                p = Search::searchID(ma);
                if (p) break;
                NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay bai bao co ma '") + ma + "'");
            }
            String truocKhiSua = p->toDong();
            p->Suathongtin();
            if (p->toDong() != truocKhiSua || TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) {
                dbThayDoi = true;
            }
            DinhDang::inThongTin("\nThong tin bai bao sau khi sua:");
            xemChiTiet(*p);
        } catch (const LoiNgoaiLe& e) {
            if (TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
            if (e.laHuy()) {
                DinhDang::inCanhBao(String("-> ") + e.what() + ".");
                return;
            }
            DinhDang::inLoi(e.what());
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua bai bao khac khong?"));
}

static void chucNangXoaBaiBao()
{
    do {
        if (BaiBaoKH::isEmpty()) {
            DinhDang::inCanhBao("Danh sach bai bao hien dang rong, khong co gi de xoa!");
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
                    DinhDang::inThongTin("Bai bao dau danh sach se bi xoa:");
                    xemChiTiet(*p);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao dau '") + p->getMaBaiBao() + "'?")) {
                        BaiBaoKH::removefirst();
                        dbThayDoi = true;
                        DinhDang::inThanhCong(String("Da xoa. So bai bao con lai: ") + String::fromInt(BaiBaoKH::getSize()));
                    } else {
                        DinhDang::inCanhBao("Da huy thao tac xoa.");
                    }
                    break;
                }
                case 2: {
                    BaiBaoKH* p = BaiBaoKH::getTail();
                    DinhDang::inThongTin("Bai bao cuoi danh sach se bi xoa:");
                    xemChiTiet(*p);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao cuoi '") + p->getMaBaiBao() + "'?")) {
                        BaiBaoKH::removelast();
                        dbThayDoi = true;
                        DinhDang::inThanhCong(String("Da xoa. So bai bao con lai: ") + String::fromInt(BaiBaoKH::getSize()));
                    } else {
                        DinhDang::inCanhBao("Da huy thao tac xoa.");
                    }
                    break;
                }
                case 3: {
                    BaiBaoKH::print();
                    int k = NhapLieu::docSo(String("Nhap vi tri can xoa (1..") + String::fromInt(BaiBaoKH::getSize()) +
                                            ", nhap 0 de huy): ", 0, BaiBaoKH::getSize());
                    if (k == 0) break;
                    BaiBaoKH* cur = BaiBaoKH::getHead();
                    for (int i = 1; i < k; i++) cur = cur->getNext();
                    DinhDang::inThongTin(String("Bai bao tai vi tri ") + String::fromInt(k) + " se bi xoa:");
                    xemChiTiet(*cur);
                    if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao '") + cur->getMaBaiBao() +
                                          "' tai vi tri " + String::fromInt(k) + "?")) {
                        BaiBaoKH::remove(k);
                        dbThayDoi = true;
                        DinhDang::inThanhCong(String("Da xoa. So bai bao con lai: ") + String::fromInt(BaiBaoKH::getSize()));
                    } else {
                        DinhDang::inCanhBao("Da huy thao tac xoa.");
                    }
                    break;
                }
                case 4: {
                    BaiBaoKH::print();
                    while (true) {
                        String ma = NhapLieu::docMa("Nhap ma bai bao can xoa (VD: 001 -> BB001, 0 de huy): ", "BB", true);
                        BaiBaoKH* p = Search::searchID(ma);
                        if (!p) {
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay bai bao co ma '") + ma + "'");
                            continue;
                        }
                        DinhDang::inThongTin("Thong tin bai bao tim thay:");
                        xemChiTiet(*p);
                        if (NhapLieu::xacNhan(String("Xac nhan xoa bai bao '") + p->getMaBaiBao() + "'?")) {
                            BaiBaoKH::removeID(ma);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da xoa. So bai bao con lai: ") + String::fromInt(BaiBaoKH::getSize()));
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac xoa.");
                        }
                        break;
                    }
                    break;
                }
                default: {
                    BaiBaoKH::print();
                    if (NhapLieu::xacNhan(String("Xac nhan XOA TOAN BO ") +
                                          String::fromInt(BaiBaoKH::getSize()) + " bai bao?")) {
                        BaiBaoKH::clear();
                        dbThayDoi = true;
                        DinhDang::inThanhCong("Da xoa toan bo danh sach bai bao.");
                    } else {
                        DinhDang::inCanhBao("Da huy thao tac xoa toan bo.");
                    }
                    break;
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
        if (BaiBaoKH::isEmpty()) break;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa bai bao khac khong?"));
}

static void chucNangQuanLyTacGia()
{
    while (true) {
        DinhDang::inTieuDeMenu(String("QUAN LY TAC GIA (Hien co: ") + String::fromInt(TacGia::getSize()) + " tac gia)");
        DinhDang::inDong2Cot(" 1. In DS Tac gia & Truy xuat Ma", " 5. Xoa Tac gia theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tac gia chi tiet",     " 6. Xuat danh sach Tac gia");
        DinhDang::inDong2Cot(" 3. Them / Ghi de Tac gia moi",    " 7. Nhap Tac gia tu file rieng");
        DinhDang::inDong2Cot(" 4. Sua thong tin Tac gia theo Ma", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..7): ", 0, 7);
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
                    String key = (tc == 1)
                        ? NhapLieu::docMa("Nhap ma tac gia (VD: 01 -> TG01, 0 de quay lai): ", "TG", true)
                        : NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
                    int kq = Search::traCuuTacGia(tc, key);
                    if (kq == 0) DinhDang::inCanhBao("Khong tim thay tac gia phu hop.");
                    else DinhDang::inThanhCong(String("Tim thay ") + String::fromInt(kq) + " tac gia phu hop.");
                }
            } else if (c == 3) {
                do {
                    try {
                        TacGia tg;
                        tg.Nhapthongtin();
                        DinhDang::inThongTin("\nThong tin tac gia vua nhap:");
                        xemChiTiet(tg);
                        bool tonTai = (TacGia::timID(tg.getMaTacGia()) != nullptr);
                        String hoi = tonTai ? (String("Xac nhan GHI DE tac gia '") + tg.getMaTacGia() + "'?")
                                            : (String("Xac nhan them tac gia '") + tg.getMaTacGia() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            TacGia::ghiDeHoacThem(tg);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da luu tac gia '") + tg.getMaTacGia() + "'.");
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac.");
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them tac gia khac khong?"));
            } else if (c == 4) {
                if (TacGia::isEmpty()) { DinhDang::inCanhBao("Danh sach tac gia rong!"); continue; }
                do {
                    try {
                        TacGia::print();
                        TacGia* tg = nullptr;
                        while (true) {
                            String ma = NhapLieu::docMa("Nhap ma tac gia can sua (VD: 01 -> TG01, 0 de huy): ", "TG", true);
                            tg = TacGia::timID(ma);
                            if (tg) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tac gia co ma '") + ma + "'");
                        }
                        String truoc = tg->toDong();
                        tg->Suathongtin();
                        if (tg->toDong() != truoc) dbThayDoi = true;
                        tg->xuatChiTietKemBaiBao();
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua tac gia khac khong?"));
            } else if (c == 5) {
                if (TacGia::isEmpty()) { DinhDang::inCanhBao("Danh sach tac gia rong!"); continue; }
                do {
                    try {
                        TacGia::print();
                        TacGia* tg = nullptr;
                        while (true) {
                            String ma = NhapLieu::docMa("Nhap ma tac gia can xoa (VD: 01 -> TG01, 0 de huy): ", "TG", true);
                            tg = TacGia::timID(ma);
                            if (tg) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tac gia co ma '") + ma + "'");
                        }
                        tg->xuatChiTietKemBaiBao();
                        String maBBLoi;
                        if (BaiBaoKH::coBaiBaoChiCoTacGia(tg->getMaTacGia(), maBBLoi)) {
                            DinhDang::inLoi(String("Khong the xoa tac gia '") + tg->getMaTacGia() +
                                            "' vi bai bao '" + maBBLoi + "' chi co duy nhat tac gia nay!");
                            break;
                        }
                        int soBB = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
                        String hoi = soBB > 0
                            ? (String("Tac gia nay dang gop mat trong ") + String::fromInt(soBB) + " bai bao. Xac nhan xoa va go khoi cac bai bao?")
                            : (String("Xac nhan xoa tac gia '") + tg->getMaTacGia() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            String maXoa = tg->getMaTacGia();
                            BaiBaoKH::goBoTacGiaKhoiTatCaBaiBao(maXoa);
                            TacGia::removeID(maXoa);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da xoa tac gia '") + maXoa + "'.");
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac xoa.");
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    if (cin.eof() || TacGia::isEmpty()) break;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa tac gia khac khong?"));
            } else if (c == 6) {
                String ten = NhapLieu::docDong("Nhap ten file xuat DS Tac gia (Enter = tacgia, 0 de huy): ", true, true);
                if (ten.empty()) ten = "tacgia";
                String duongDan = File::chuanHoaTenFileXuat(ten);
                int n = File::xuatTacGia(duongDan);
                DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + duongDan + "', " + String::fromInt(n) + " tac gia).");
            } else if (c == 7) {
                String ten = NhapLieu::docDong("Nhap ten file Tac gia rieng (trong records/, 0 de huy): ", false, true);
                int n = File::docFileTacGia(ten, false, false, true);
                if (n > 0) dbThayDoi = true;
                DinhDang::inThanhCong(String("Hoan tat nap file Tac gia rieng (so tac gia them/cap nhat: ") + String::fromInt(n) + ").");
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangQuanLyTapChi()
{
    while (true) {
        DinhDang::inTieuDeMenu(String("QUAN LY TAP CHI (Hien co: ") + String::fromInt(TapChi::getSize()) + " tap chi)");
        DinhDang::inDong2Cot(" 1. In DS Tap chi & Truy xuat Ma", " 5. Xoa Tap chi theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tap chi chi tiet",     " 6. Xuat danh sach Tap chi");
        DinhDang::inDong2Cot(" 3. Them / Ghi de Tap chi moi",    " 7. Nhap Tap chi tu file rieng");
        DinhDang::inDong2Cot(" 4. Sua thong tin Tap chi theo Ma", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..7): ", 0, 7);
            if (c == 0) return;
            if (c == 1) {
                Search::xuatTatCaTapChi();
                if (!TapChi::isEmpty()) Search::hoiTruyXuatNhanh();
            } else if (c == 2) {
                while (true) {
                    DinhDang::inTieuDeMenu("TRA CUU TAP CHI THEO TIEU CHI");
                    DinhDang::inDong2Cot(" 1. Theo Ma tap chi",             " 4. Theo Nha xuat ban");
                    DinhDang::inDong2Cot(" 2. Theo Ten tap chi",            " 5. Theo Chi tiet (Chi muc/Q/Nganh)");
                    DinhDang::inDong2Cot(" 3. Theo Phan loai (QT/TN)",      " 0. Quay lai");
                    DinhDang::inChanMenu();
                    int tc = NhapLieu::docSo("Chon tieu chi (0..5): ", 0, 5);
                    if (tc == 0) break;
                    String key = (tc == 1)
                        ? NhapLieu::docMa("Nhap ma tap chi (VD: 01 -> TC01, 0 de quay lai): ", "TC", true)
                        : NhapLieu::docDong("Nhap tu khoa (nhap 0 de quay lai): ", false, true).trim();
                    int kq = Search::traCuuTapChi(tc, key);
                    if (kq == 0) DinhDang::inCanhBao("Khong tim thay tap chi phu hop.");
                    else DinhDang::inThanhCong(String("Tim thay ") + String::fromInt(kq) + " tap chi phu hop.");
                }
            } else if (c == 3) {
                do {
                    TapChi* tc = nullptr;
                    try {
                        tc = TapChi::taoTapChiTuBanPhim();
                        DinhDang::inThongTin("\nThong tin tap chi vua nhap:");
                        xemChiTiet(*tc);
                        bool tonTai = (TapChi::timID(tc->getMaTapChi()) != nullptr);
                        String hoi = tonTai ? (String("Xac nhan GHI DE tap chi '") + tc->getMaTapChi() + "'?")
                                            : (String("Xac nhan them tap chi '") + tc->getMaTapChi() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            TapChi::ghiDeHoacThem(*tc);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da luu tap chi '") + tc->getMaTapChi() + "'.");
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac.");
                        }
                    } catch (const LoiNgoaiLe& e) {
                        delete tc;
                        tc = nullptr;
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    delete tc;
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them tap chi khac khong?"));
            } else if (c == 4) {
                if (TapChi::isEmpty()) { DinhDang::inCanhBao("Danh sach tap chi rong!"); continue; }
                do {
                    try {
                        TapChi::print();
                        TapChi* tc = nullptr;
                        while (true) {
                            String ma = NhapLieu::docMa("Nhap ma tap chi can sua (VD: 01 -> TC01, 0 de huy): ", "TC", true);
                            tc = TapChi::timID(ma);
                            if (tc) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        }
                        String truoc = tc->toDong();
                        tc->Suathongtin();
                        if (tc->toDong() != truoc) dbThayDoi = true;
                        tc->xuatChiTietKemBaiBao();
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    if (cin.eof()) return;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc sua tap chi khac khong?"));
            } else if (c == 5) {
                if (TapChi::isEmpty()) { DinhDang::inCanhBao("Danh sach tap chi rong!"); continue; }
                do {
                    try {
                        TapChi::print();
                        TapChi* tc = nullptr;
                        while (true) {
                            String ma = NhapLieu::docMa("Nhap ma tap chi can xoa (VD: 01 -> TC01, 0 de huy): ", "TC", true);
                            tc = TapChi::timID(ma);
                            if (tc) break;
                            NhapLieu::hoiNhapLaiHayThoat(String("Khong tim thay tap chi co ma '") + ma + "'");
                        }
                        tc->xuatChiTietKemBaiBao();
                        int soBB = BaiBaoKH::demBaiBaoCuaTapChi(tc->getMaTapChi());
                        if (soBB > 0) {
                            DinhDang::inLoi(String("Khong the xoa tap chi '") + tc->getMaTapChi() +
                                            "' vi dang co " + String::fromInt(soBB) + " bai bao tham chieu: " +
                                            BaiBaoKH::danhSachMaBaiBaoCuaTapChi(tc->getMaTapChi()) + "!");
                            break;
                        }
                        if (NhapLieu::xacNhan(String("Xac nhan xoa tap chi '") + tc->getMaTapChi() + "'?")) {
                            String maXoa = tc->getMaTapChi();
                            TapChi::removeID(maXoa);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da xoa tap chi '") + maXoa + "'.");
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac xoa.");
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
                    if (cin.eof() || TapChi::isEmpty()) break;
                } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc xoa tap chi khac khong?"));
            } else if (c == 6) {
                String ten = NhapLieu::docDong("Nhap ten file xuat DS Tap chi (Enter = tapchi, 0 de huy): ", true, true);
                if (ten.empty()) ten = "tapchi";
                String duongDan = File::chuanHoaTenFileXuat(ten);
                int n = File::xuatTapChi(duongDan);
                DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + duongDan + "', " + String::fromInt(n) + " tap chi).");
            } else if (c == 7) {
                String ten = NhapLieu::docDong("Nhap ten file Tap chi rieng (trong records/, 0 de huy): ", false, true);
                int n = File::docFileTapChi(ten, false, false, true);
                if (n > 0) dbThayDoi = true;
                DinhDang::inThanhCong(String("Hoan tat nap file Tap chi rieng (so tap chi them/cap nhat: ") + String::fromInt(n) + ").");
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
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
        DinhDang::inDong2Cot(" 3. Theo nha xuat ban",          " 6. Xuat 3 file thong ke");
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
                DinhDang::inThanhCong("Da xuat du lieu tai thu muc /records:");
                cout << "  - records/out_tacgia_statistics.txt\n"
                     << "  - records/out_tapchi_statistics.txt\n"
                     << "  - records/out_baibao_statistics.txt\n";
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangXuatDanhSachDoiTuong()
{
    DinhDang::inTieuDeMenu("XUAT DANH SACH CAC DOI TUONG");
    DinhDang::inDong2Cot(" 1. Xuat DS Tac gia (.txt)",  " 3. Xuat DS Bai bao (.txt)");
    DinhDang::inDong2Cot(" 2. Xuat DS Tap chi (.txt)",  " 4. Xuat ca 3 danh sach");
    DinhDang::inNganCach2Cot();
    DinhDang::inDong1Cot(" 0. Quay lai");
    DinhDang::inChanMenu();
    int c = NhapLieu::docSo("Chon (0..4): ", 0, 4);
    if (c == 0) return;
    if (c == 1) {
        String ten = NhapLieu::docDong("Ten file xuat Tac gia (Enter = tacgia, 0 de huy): ", true, true);
        if (ten.empty()) ten = "tacgia";
        String dd = File::chuanHoaTenFileXuat(ten);
        int n = File::xuatTacGia(dd);
        DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + dd + "', " + String::fromInt(n) + " tac gia).");
    } else if (c == 2) {
        String ten = NhapLieu::docDong("Ten file xuat Tap chi (Enter = tapchi, 0 de huy): ", true, true);
        if (ten.empty()) ten = "tapchi";
        String dd = File::chuanHoaTenFileXuat(ten);
        int n = File::xuatTapChi(dd);
        DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + dd + "', " + String::fromInt(n) + " tap chi).");
    } else if (c == 3) {
        String ten = NhapLieu::docDong("Ten file xuat Bai bao (Enter = baibao, 0 de huy): ", true, true);
        if (ten.empty()) ten = "baibao";
        String dd = File::chuanHoaTenFileXuat(ten);
        int n = File::xuatBaiBao(dd);
        DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + dd + "', " + String::fromInt(n) + " bai bao).");
    } else if (c == 4) {
        int n = File::xuatHeThong("tacgia.txt", "tapchi.txt", "baibao.txt");
        DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (out_tacgia.txt, out_tapchi.txt, out_baibao.txt: ") +
                              String::fromInt(TacGia::getSize()) + " TG, " +
                              String::fromInt(TapChi::getSize()) + " TC, " + String::fromInt(n) +
                              " BB).");
    }
}

static void chucNangHeThong3File()
{
    while (true) {
        DinhDang::inTieuDeMenu("NHAP FILE RIENG & HE THONG 3 FILE");
        DinhDang::inDong2Cot(" 1. Nap lai 3 file mac dinh",         " 5. Nhap file Tac gia rieng (bo sung)");
        DinhDang::inDong2Cot(" 2. Nap lai 3 file tuy chon",         " 6. Nhap file Tap chi rieng (bo sung)");
        DinhDang::inDong2Cot(" 3. Xuat 3 file mac dinh",           " 7. Nhap file Bai bao rieng (bo sung)");
        DinhDang::inDong2Cot(" 4. Xuat 3 file tuy chon",           " 8. Xuat danh sach doi tuong");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon (0..8): ", 0, 8);
            if (c == 0) return;
            if (c == 1 || c == 2) {
                String fTG = (c == 1) ? String(FILE_TACGIA_MD)
                                      : File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Tac gia (trong records/, 0 de huy): ", false, true));
                String fTC = (c == 1) ? String(FILE_TAPCHI_MD)
                                      : File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Tap chi (trong records/, 0 de huy): ", false, true));
                String fBB = (c == 1) ? String(FILE_BAIBAO_MD)
                                      : File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Bai bao (trong records/, 0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan nap du lieu tu bo 3 file: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::docHeThong(fTG, fTC, fBB);
                    fileTGHienTai = fTG;
                    fileTCHienTai = fTC;
                    fileBBHienTai = fBB;
                    cheDo3File = true;
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da nap thanh cong ") + String::fromInt(TacGia::getSize()) + " tac gia, " +
                                          String::fromInt(TapChi::getSize()) + " tap chi, " + String::fromInt(n) + " bai bao.");
                }
            } else if (c == 3 || c == 4) {
                String fTG = (c == 3) ? File::chuanHoaTenFileXuat("tacgia.txt")
                                      : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Tac gia (0 de huy): ", false, true));
                String fTC = (c == 3) ? File::chuanHoaTenFileXuat("tapchi.txt")
                                      : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Tap chi (0 de huy): ", false, true));
                String fBB = (c == 3) ? File::chuanHoaTenFileXuat("baibao.txt")
                                      : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Bai bao (0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan xuat he thong ra: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::xuatHeThong(fTG, fTC, fBB);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da luu du lieu tai thu muc /records (") + String::fromInt(TacGia::getSize()) + " tac gia, " +
                                          String::fromInt(TapChi::getSize()) + " tap chi, " + String::fromInt(n) + " bai bao).");
                }
            } else if (c == 5) {
                String ten = NhapLieu::docDong("Nhap ten file Tac gia rieng (trong records/, 0 de huy): ", false, true);
                int n = File::docFileTacGia(ten, false, false, true);
                if (n > 0) dbThayDoi = true;
                DinhDang::inThanhCong(String("Hoan tat nap file Tac gia rieng (so tac gia them/cap nhat: ") + String::fromInt(n) + ").");
            } else if (c == 6) {
                String ten = NhapLieu::docDong("Nhap ten file Tap chi rieng (trong records/, 0 de huy): ", false, true);
                int n = File::docFileTapChi(ten, false, false, true);
                if (n > 0) dbThayDoi = true;
                DinhDang::inThanhCong(String("Hoan tat nap file Tap chi rieng (so tap chi them/cap nhat: ") + String::fromInt(n) + ").");
            } else if (c == 7) {
                String ten = NhapLieu::docDong("Nhap ten file Bai bao rieng (trong records/, 0 de huy): ", false, true);
                int tgTruoc = TacGia::getSize(), tcTruoc = TapChi::getSize();
                int n = File::docFileBaiBao(ten, false, false, true);
                if (n > 0 || TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) dbThayDoi = true;
                DinhDang::inThanhCong(String("Hoan tat nap file Bai bao rieng (so bai bao them/cap nhat: ") + String::fromInt(n) + ").");
            } else if (c == 8) {
                chucNangXuatDanhSachDoiTuong();
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangFileKichBan()
{
    while (true) {
        DinhDang::inTieuDeMenu("NAP / XUAT 1 FILE TONG HOP");
        DinhDang::inDong2Cot(" 1. Xuat toan bo he thong ra file", " 3. Nap them (gop vao DB) tu 1 file");
        DinhDang::inDong2Cot(" 2. Nap lai (thay the DB) tu 1 file", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (c == 0) return;
            if (c == 1) {
                String tenNhap = NhapLieu::docDong("Nhap ten file xuat (khong can .txt, 0 de huy): ", false, true);
                String tenFile = File::chuanHoaTenFileXuat(tenNhap);
                if (NhapLieu::xacNhan(String("Xac nhan xuat toan bo he thong ra '") + tenFile + "'?")) {
                    int n = File::xuatFile(tenFile);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da xuat du lieu tai thu muc /records (file '") + tenFile + "', " +
                                          String::fromInt(TacGia::getSize()) + " TG, " +
                                          String::fromInt(TapChi::getSize()) + " TC, " +
                                          String::fromInt(n) + " BB).");
                }
            } else {
                String tenNhap = NhapLieu::docDong("Nhap ten file trong thu muc records/ (khong can .txt, 0 de huy): ", false, true);
                String tenFile = File::chuanHoaTenFileDoc(tenNhap);
                bool thayThe = (c == 2);
                String cauHoi = thayThe ? (String("Xac nhan XOA DB hien tai va nap lai tu '") + tenFile + "'?")
                                        : (String("Xac nhan nap them du lieu tu '") + tenFile + "'?");
                if (NhapLieu::xacNhan(cauHoi)) {
                    int tgTruoc = TacGia::getSize(), tcTruoc = TapChi::getSize();
                    int n = thayThe ? File::docFile(tenFile) : File::themTuFile(tenFile, false, true);
                    if (thayThe) {
                        fileTongHopHienTai = tenFile;
                        cheDo3File = false;
                        dbThayDoi = false;
                    } else if (n > 0 || TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) {
                        dbThayDoi = true;
                    }
                    DinhDang::inThanhCong(String("Da nap ") + String::fromInt(n) + " bai bao tu file '" + tenFile + "'.");
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static bool xuLyLuuTruocKhiThoat()
{
    if (!dbThayDoi || cin.eof()) return true;
    while (true) {
        DinhDang::inTieuDeMenu("DU LIEU DA THAY DOI! BAN CO MUON LUU LAI TRUOC KHI THOAT?");
        String muc1 = cheDo3File ? String(" 1. Xuat 3 file mac dinh")
                                 : (String(" 1. Xuat 1 file mac dinh"));
        DinhDang::inDong2Cot(muc1,                             " 3. Huy bo (thoat khong luu)");
        DinhDang::inDong2Cot(" 2. Xuat ra ten file moi",       " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int chon = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (chon == 0) return false;
            if (chon == 3) {
                DinhDang::inCanhBao("Da huy bo cac thay doi chua luu.");
                return true;
            }
            if (chon == 1) {
                if (cheDo3File) {
                    int n = File::xuatHeThong("tacgia.txt", "tapchi.txt", "baibao.txt");
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da luu du lieu tai thu muc /records (out_tacgia.txt, out_tapchi.txt, out_baibao.txt: ") +
                                          String::fromInt(TacGia::getSize()) + " TG, " +
                                          String::fromInt(TapChi::getSize()) + " TC, " + String::fromInt(n) +
                                          " BB).");
                } else {
                    String tenOut = File::chuanHoaTenFileXuat(fileTongHopHienTai);
                    int n = File::xuatFile(tenOut);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da luu du lieu tai thu muc /records (file '") + tenOut + "', " + String::fromInt(n) + " bai bao).");
                }
                return true;
            }
            if (chon == 2) {
                cout << "-> Chon kieu xuat moi: 1. Bo 3 file doc lap (TG/TC/BB)   2. 1 file tong hop\n";
                int kieu = NhapLieu::docSo("   Chon (0 de huy, 1..2): ", 0, 2);
                if (kieu == 0) continue;
                if (kieu == 1) {
                    String fTG = File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Tac gia moi (0 de huy): ", false, true));
                    String fTC = File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Tap chi moi (0 de huy): ", false, true));
                    String fBB = File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Bai bao moi (0 de huy): ", false, true));
                    int n = File::xuatHeThong(fTG, fTC, fBB);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da luu du lieu tai thu muc /records (bo 3 file, ") + String::fromInt(n) + " bai bao).");
                    return true;
                } else {
                    String tenMoi = File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file moi (0 de huy): ", false, true));
                    int n = File::xuatFile(tenMoi);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da luu du lieu tai thu muc /records (file '") + tenMoi + "', " + String::fromInt(n) + " bai bao).");
                    return true;
                }
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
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
        DinhDang::inThanhCong(String("Da nap he thong tu 3 file (records/tacgia.txt, tapchi.txt, baibao.txt): ") +
                              String::fromInt(TacGia::getSize()) + " tac gia, " +
                              String::fromInt(TapChi::getSize()) + " tap chi, " +
                              String::fromInt(n) + " bai bao.");
    } catch (const LoiNgoaiLe&) {
        try {
            fileTongHopHienTai = File::chuanHoaTenFileDoc(FILE_KICHBAN_MD);
            int n = File::docFile(fileTongHopHienTai);
            cheDo3File = false;
            dbThayDoi = false;
            DinhDang::inThanhCong(String("Da nap ") + String::fromInt(n) + " bai bao tu file '" + fileTongHopHienTai + "'.");
        } catch (const LoiNgoaiLe& e) {
            DinhDang::inCanhBao(String(e.what()) + ". Danh sach bat dau rong.");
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
                    BaiBaoKH::print();
                    TapChi::print();
                    TacGia::print();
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
            if (e.laHuy()) DinhDang::inCanhBao(String("-> ") + e.what() + ".");
            else DinhDang::inLoi(e.what());
            if (cin.eof()) break;
            chon = -1;
        }
    } while (chon != 0);

    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();
    DinhDang::inThanhCong("Tam biet!");
    return 0;
}
