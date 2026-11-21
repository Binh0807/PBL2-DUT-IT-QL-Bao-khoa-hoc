#include "String.h"
#include "TienIch.h"
#include "ThucThe.h"
#include "TacGia.h"
#include "TapChi.h"
#include "BaiBaoKH.h"
#include "Search.h"
#include "Sort.h"
#include "ThongKe.h"
#include "File.h"

static const char* FILE_TACGIA_MD = "records/tacgia.txt";
static const char* FILE_TAPCHI_MD = "records/tapchi.txt";
static const char* FILE_BAIBAO_MD = "records/baibao.txt";

static bool dbThayDoi = false;

static void hienMenu()
{
    String trangThai = dbThayDoi ? " [*]" : "";
    String tieuDe = String("QUAN LY BAI BAO KHOA HOC (BB: ") + String::fromInt(BaiBaoKH::getSize()) +
                    " | TC: " + String::fromInt(TapChi::getSize()) +
                    " | TG: " + String::fromInt(TacGia::getSize()) + trangThai + ")";
    DinhDang::inTieuDeMenu(tieuDe);
    DinhDang::inDong2Cot("[ QUAN LY BAI BAO KHOA HOC ]",         "[ TRA CUU, SAP XEP & THONG KE ]");
    DinhDang::inDong2Cot(" 1. Xem DS Bai bao & Chi tiet theo Ma", " 7. Tim kiem Bai bao theo tieu chi");
    DinhDang::inDong2Cot(" 2. Them / Chen Bai bao moi",           " 8. Loc Bai bao da dieu kien");
    DinhDang::inDong2Cot(" 3. Sua thong tin Bai bao",             " 9. Sap xep danh sach Bai bao");
    DinhDang::inDong2Cot(" 4. Xoa Bai bao",                       "10. Thong ke du lieu");
    DinhDang::inNganCach2Cot();
    DinhDang::inDong2Cot("[ DANH MUC TAC GIA & TAP CHI ]",       "[ TEP TIN DU LIEU & HE THONG ]");
    DinhDang::inDong2Cot(" 5. Quan ly danh muc Tac gia",          "11. Quan ly File du lieu");
    DinhDang::inDong2Cot(" 6. Quan ly danh muc Tap chi",          " 0. Thoat chuong trinh");
    DinhDang::inChanMenu();
}

static void xemChiTiet(const ThucThe& doiTuong)
{
    doiTuong.Xuatthongtin();
}

static void khoiPhucDanhMucPhu(int tgTruoc, int tcTruoc)
{
    while (TacGia::getSize() > tgTruoc) TacGia::removelast();
    while (TapChi::getSize() > tcTruoc) TapChi::removelast();
}

static void hienTieuChiSapXep()
{
    DinhDang::inTieuDeMenu("CHON TIEU CHI SAP XEP");
    DinhDang::inDong2Cot(" 1. Ma bai bao",            " 5. Ten tap chi");
    DinhDang::inDong2Cot(" 2. Ten bai bao",           " 6. Nha xuat ban");
    DinhDang::inDong2Cot(" 3. Ma tac gia",            " 7. Nam xuat ban");
    DinhDang::inDong2Cot(" 4. Ma tap chi",            " 0. Quay lai");
    DinhDang::inChanMenu();
}

// cheDo: 1 = dau, 2 = cuoi, 3 = vi tri k, 4 = co thu tu
static void thucHienThemBaiBao(int cheDo)
{
    const char* tieuDe = (cheDo == 1) ? "\n--- THEM BAI BAO VAO DAU DANH SACH ---"
                       : (cheDo == 2) ? "\n--- THEM BAI BAO VAO CUOI DANH SACH ---"
                       : (cheDo == 3) ? "\n--- CHEN BAI BAO TAI VI TRI BAT KY ---"
                                      : "\n--- CHEN BAI BAO CO THU TU SAP XEP ---";
    do {
        int tgTruoc = TacGia::getSize();
        int tcTruoc = TapChi::getSize();
        try {
            DinhDang::inThongTin(tieuDe);
            int viTri = 0;
            int tieuChi = 1;
            bool tang = true;

            if (cheDo == 3) {
                int maxVt = BaiBaoKH::getSize() + 1;
                viTri = NhapLieu::docSo(String("Nhap vi tri can chen (1..") + String::fromInt(maxVt) + ", nhap 0 de thoat): ",
                                        0, maxVt);
                if (viTri == 0) return;
            } else if (cheDo == 4) {
                hienTieuChiSapXep();
                tieuChi = NhapLieu::docSo("Chon tieu chi sap xep (1..7, 0 de thoat): ", 0, 7);
                if (tieuChi == 0) return;
                int chieu = NhapLieu::docSo("Thu tu (1: Tang dan, 2: Giam dan, 0: Thoat): ", 0, 2);
                if (chieu == 0) return;
                tang = (chieu == 1);
            }

            BaiBaoKH bb;
            bb.Nhapthongtin();
            DinhDang::inThongTin("\nThong tin bai bao vua nhap:");
            xemChiTiet(bb);

            BaiBaoKH* tonTai = BaiBaoKH::timID(bb.getMaBaiBao());
            if (tonTai) {
                if (NhapLieu::xacNhan(String("Xac nhan GHI DE len bai bao '") + bb.getMaBaiBao() + "'?")) {
                    BaiBaoKH::ghiDeHoacThem(bb);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da ghi de bai bao '") + bb.getMaBaiBao() + "'.");
                } else {
                    khoiPhucDanhMucPhu(tgTruoc, tcTruoc);
                    DinhDang::inCanhBao("Da huy thao tac ghi de.");
                }
            } else {
                String hoi = (cheDo == 3)
                    ? (String("Xac nhan chen bai bao '") + bb.getMaBaiBao() + "' tai vi tri " + String::fromInt(viTri) + "?")
                    : (cheDo == 4)
                    ? (String("Xac nhan chen bai bao '") + bb.getMaBaiBao() + "' theo thu tu?")
                    : (String("Xac nhan them bai bao '") + bb.getMaBaiBao() + "'?");
                if (NhapLieu::xacNhan(hoi)) {
                    if (cheDo == 1) BaiBaoKH::addfirst(bb);
                    else if (cheDo == 2) BaiBaoKH::addlast(bb);
                    else if (cheDo == 3) BaiBaoKH::add(viTri, bb);
                    else Sort::addSorted(bb, tieuChi, tang);
                    dbThayDoi = true;
                    DinhDang::inThanhCong(String("Da luu bai bao '") + bb.getMaBaiBao() + "'.");
                } else {
                    khoiPhucDanhMucPhu(tgTruoc, tcTruoc);
                    DinhDang::inCanhBao("Da huy thao tac them bai bao.");
                }
            }
        } catch (const LoiNgoaiLe& e) {
            khoiPhucDanhMucPhu(tgTruoc, tcTruoc);
            if (e.laHuy()) {
                DinhDang::inCanhBao(String("-> ") + e.what() + ".");
                return;
            }
            DinhDang::inLoi(e.what());
        }
        if (cin.eof()) return;
    } while (NhapLieu::hoiTiepTuc("Ban co muon tiep tuc them bai bao khac khong?"));
}

static void chucNangThemBaiBao()
{
    while (true) {
        DinhDang::inTieuDeMenu("THEM / CHEN BAI BAO MOI");
        DinhDang::inDong2Cot(" 1. Them vao dau danh sach",  " 3. Chen tai vi tri bat ky");
        DinhDang::inDong2Cot(" 2. Them vao cuoi danh sach", " 4. Chen co thu tu sap xep");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon kieu them/chen (0..4): ", 0, 4);
            if (c == 0) return;
            thucHienThemBaiBao(c);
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
            const TapChi* tcPtr = p->getTapChi();
            String tcTruocSua = tcPtr ? tcPtr->toDong() : String("");
            p->Suathongtin();
            tcPtr = p->getTapChi();
            String tcSauSua = tcPtr ? tcPtr->toDong() : String("");
            if (p->toDong() != truocKhiSua || tcSauSua != tcTruocSua ||
                TacGia::getSize() != tgTruoc || TapChi::getSize() != tcTruoc) {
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
        DinhDang::inTieuDeMenu(String("QUAN LY DANH MUC TAC GIA (Hien co: ") + String::fromInt(TacGia::getSize()) + ")");
        DinhDang::inDong2Cot(" 1. In DS Tac gia & Truy xuat Ma", " 4. Sua thong tin Tac gia theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tac gia theo tieu chi", " 5. Xoa Tac gia theo Ma");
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
                    DinhDang::inDong2Cot(" 1. Theo Ma tac gia", " 2. Theo Hoc vi");
                    DinhDang::inNganCach2Cot();
                    DinhDang::inDong1Cot(" 0. Quay lai");
                    DinhDang::inChanMenu();
                    int tc = NhapLieu::docSo("Chon tieu chi (0..2): ", 0, 2);
                    if (tc == 0) break;
                    String key = "";
                    if (tc == 1) {
                        TacGia::print();
                        key = NhapLieu::docMa("Nhap ma tac gia (VD: 01 -> TG01, 0 de quay lai): ", "TG", true);
                    } else {
                        if (!Search::chonHocVi(key)) continue;
                    }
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
        DinhDang::inTieuDeMenu(String("QUAN LY DANH MUC TAP CHI (Hien co: ") + String::fromInt(TapChi::getSize()) + ")");
        DinhDang::inDong2Cot(" 1. In DS Tap chi & Truy xuat Ma", " 4. Sua thong tin Tap chi theo Ma");
        DinhDang::inDong2Cot(" 2. Tra cuu Tap chi theo tieu chi", " 5. Xoa Tap chi theo Ma");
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
                    DinhDang::inDong2Cot(" 1. Theo Ma tap chi",         " 3. Theo Nha xuat ban");
                    DinhDang::inDong2Cot(" 2. Theo Loai tap chi",        " 0. Quay lai");
                    DinhDang::inChanMenu();
                    int tc = NhapLieu::docSo("Chon tieu chi (0..3): ", 0, 3);
                    if (tc == 0) break;
                    String key = "";
                    if (tc == 1) {
                        TapChi::print();
                        key = NhapLieu::docMa("Nhap ma tap chi (VD: 01 -> TC01, 0 de quay lai): ", "TC", true);
                    } else if (tc == 2) {
                        if (!Search::chonLoaiTapChi(key)) continue;
                    } else {
                        if (!Search::chonNXB(key)) continue;
                    }
                    int kq = Search::traCuuTapChi(tc, key);
                    if (kq == 0) DinhDang::inCanhBao("Khong tim thay tap chi phu hop.");
                    else DinhDang::inThanhCong(String("Tim thay ") + String::fromInt(kq) + " tap chi phu hop.");
                }
            } else if (c == 3) {
                do {
                    try {
                        TapChi tc;
                        tc.Nhapthongtin();
                        DinhDang::inThongTin("\nThong tin tap chi vua nhap:");
                        xemChiTiet(tc);
                        bool tonTai = (TapChi::timID(tc.getMaTapChi()) != nullptr);
                        String hoi = tonTai ? (String("Xac nhan GHI DE tap chi '") + tc.getMaTapChi() + "'?")
                                            : (String("Xac nhan them tap chi '") + tc.getMaTapChi() + "'?");
                        if (NhapLieu::xacNhan(hoi)) {
                            TapChi::ghiDeHoacThem(tc);
                            dbThayDoi = true;
                            DinhDang::inThanhCong(String("Da luu tap chi '") + tc.getMaTapChi() + "'.");
                        } else {
                            DinhDang::inCanhBao("Da huy thao tac.");
                        }
                    } catch (const LoiNgoaiLe& e) {
                        if (e.laHuy()) break;
                        DinhDang::inLoi(e.what());
                    }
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
            }
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangTimKiem()
{
    while (true) {
        DinhDang::inTieuDeMenu("TIM KIEM BAI BAO THEO TIEU CHI");
        DinhDang::inDong2Cot(" 1. Ma bai bao",            " 5. Loai tap chi");
        DinhDang::inDong2Cot(" 2. Ma tac gia",            " 6. Nha xuat ban");
        DinhDang::inDong2Cot(" 3. Hoc vi tac gia",        " 7. Nam xuat ban");
        DinhDang::inDong2Cot(" 4. Ma tap chi",            " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon tieu chi tim kiem (0..7): ", 0, 7);
            if (c == 0) return;
            int soKq = 0;
            String key = "";
            if (c == 1) {
                BaiBaoKH::print();
                key = NhapLieu::docMa("Nhap ma bai bao (so hoac ma, VD: 001 -> BB001, 0 de quay lai): ", "BB", true);
                BaiBaoKH* p = Search::searchID(key);
                if (p) { xemChiTiet(*p); soKq = 1; }
            } else if (c == 2) {
                TacGia::print();
                key = NhapLieu::docMa("Nhap ma tac gia (so hoac ma, VD: 01 -> TG01, 0 de quay lai): ", "TG", true);
                soKq = Search::searchAuthorID(key);
            } else if (c == 3) {
                if (!Search::chonHocVi(key)) continue;
                soKq = Search::searchAuthorDegree(key);
            } else if (c == 4) {
                TapChi::print();
                key = NhapLieu::docMa("Nhap ma tap chi (so hoac ma, VD: 01 -> TC01, 0 de quay lai): ", "TC", true);
                soKq = Search::searchJournalID(key);
            } else if (c == 5) {
                if (!Search::chonLoaiTapChi(key)) continue;
                soKq = Search::searchJournalType(key);
            } else if (c == 6) {
                if (!Search::chonNXB(key)) continue;
                soKq = Search::searchPublisher(key);
            } else {
                soKq = Search::searchYear(NhapLieu::docSo("Nhap nam xuat ban (1900..2100): ", 1900, 2100));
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
        String tenNhap = NhapLieu::docDong("Nhap ten file xuat DS da loc (tu dong luu records/out_<ten>.txt, 0 de huy): ", false, true);
        String tenFile = File::chuanHoaTenFileXuat(tenNhap);
        if (!NhapLieu::xacNhan(String("Xac nhan xuat ") + String::fromInt(soLoc) +
                               " bai bao da loc (kem tac gia & tap chi lien quan) ra '" + tenFile + "'?")) {
            DinhDang::inCanhBao("Da huy xuat file.");
            return;
        }
        try {
            int n = File::xuatDanhSach(tenFile, dsLoc, soLoc);
            DinhDang::inThanhCong(String("Da xuat DS bai bao da loc ra file '") + tenFile + "' (" + String::fromInt(n) + " bai bao).");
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
        DinhDang::inTieuDeMenu(String("LOC BAI BAO DA DIEU KIEN (Dang xet: ") + String::fromInt(soLoc) + " bai bao)");
        DinhDang::inDong2Cot("[ TRUONG BAI BAO & TAP CHI ]",  "[ KHOANG SO & TAC GIA ]");
        DinhDang::inDong2Cot(" 1. Ma bai bao",                " 6. Tap xuat ban");
        DinhDang::inDong2Cot(" 2. Ma tap chi",                " 7. Nam xuat ban");
        DinhDang::inDong2Cot(" 3. Loai tap chi",              " 8. Ma tac gia");
        DinhDang::inDong2Cot(" 4. Nha xuat ban",              " 9. Hoc vi tac gia");
        DinhDang::inDong2Cot(" 5. So xuat ban",               " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int tc = NhapLieu::docSo("Chon truong can loc (0..9): ", 0, 9);
            if (tc == 0) break;

            String giaTri = "";
            int tuSo = 0, denSo = 0;
            if (tc == 5 || tc == 6) {
                tuSo = NhapLieu::docSo("Nhap gia tri bat dau (>= 1): ", 1, 100000);
                denSo = NhapLieu::docSo(String("Nhap gia tri ket thuc (>=") + String::fromInt(tuSo) + "): ", tuSo, 100000);
            } else if (tc == 7) {
                tuSo = NhapLieu::docSo("Nhap nam bat dau (1900..2100): ", 1900, 2100);
                denSo = NhapLieu::docSo(String("Nhap nam ket thuc (") + String::fromInt(tuSo) + "..2100): ", tuSo, 2100);
            } else if (tc == 1) {
                BaiBaoKH::print();
                giaTri = NhapLieu::docMa("Nhap ma bai bao can loc (VD: 001 -> BB001, 0 de huy): ", "BB", true);
            } else if (tc == 2) {
                TapChi::print();
                giaTri = NhapLieu::docMa("Nhap ma tap chi can loc (VD: 01 -> TC01, 0 de huy): ", "TC", true);
            } else if (tc == 3) {
                if (!Search::chonLoaiTapChi(giaTri)) continue;
            } else if (tc == 4) {
                if (!Search::chonNXB(giaTri)) continue;
            } else if (tc == 8) {
                TacGia::print();
                giaTri = NhapLieu::docMa("Nhap ma tac gia can loc (VD: 01 -> TG01, 0 de huy): ", "TG", true);
            } else {
                if (!Search::chonHocVi(giaTri)) continue;
            }

            soLoc = Search::locBaiBao(dsLoc, soLoc, tc, giaTri, tuSo, denSo);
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
                 << " 1. Xuat DS bai bao da loc ra file\n"
                 << " 2. Truy xuat chi tiet Ma BB / Ma TC / Ma TG tu ket qua\n"
                 << " 3. Loc tiep tren ket qua hien tai\n"
                 << " 4. Dat lai bo loc\n"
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
        hienTieuChiSapXep();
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

static void chucNangThongKe()
{
    while (true) {
        DinhDang::inTieuDeMenu("THONG KE DU LIEU");
        DinhDang::inDong2Cot(" 1. Theo nam xuat ban", " 4. Theo tac gia");
        DinhDang::inDong2Cot(" 2. Theo loai tap chi", " 5. Xem tat ca bang thong ke");
        DinhDang::inDong2Cot(" 3. Theo nha xuat ban", " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon bang thong ke (0..5): ", 0, 5);
            if (c == 0) return;
            if (c == 1 || c == 5) ThongKe::ThongkeNam();
            if (c == 2 || c == 5) ThongKe::ThongkeLoai();
            if (c == 3 || c == 5) ThongKe::ThongkeNXB();
            if (c == 4 || c == 5) ThongKe::ThongkeTacGia();
        } catch (const LoiNgoaiLe& e) {
            if (!e.laHuy()) DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

static void chucNangQuanLyFile()
{
    while (true) {
        DinhDang::inTieuDeMenu("QUAN LY FILE DU LIEU");
        DinhDang::inDong2Cot(" 1. Nhap bo du lieu", " 2. Xuat bo du lieu");
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int c = NhapLieu::docSo("Chon chuc nang (0..2): ", 0, 2);
            if (c == 0) return;
            if (c == 1) {
                String fTG = File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Tac gia (trong records/, 0 de huy): ", false, true));
                String fTC = File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Tap chi (trong records/, 0 de huy): ", false, true));
                String fBB = File::chuanHoaTenFileDoc(NhapLieu::docDong("Ten file Bai bao (trong records/, 0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan nhap bo du lieu tu 3 file: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::docHeThong(fTG, fTC, fBB);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da nhap thanh cong bo du lieu: ") + String::fromInt(TacGia::getSize()) + " tac gia, " +
                                          String::fromInt(TapChi::getSize()) + " tap chi, " + String::fromInt(n) + " bai bao.");
                }
            } else if (c == 2) {
                cout << "-> 1. Xuat ten mac dinh (out_tacgia, out_tapchi, out_baibao)   2. Xuat ten tuy chon   0. Huy\n";
                int kieu = NhapLieu::docSo("   Chon (0..2): ", 0, 2);
                if (kieu == 0) continue;
                String fTG = (kieu == 1) ? File::chuanHoaTenFileXuat("tacgia.txt")
                                         : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Tac gia (0 de huy): ", false, true));
                String fTC = (kieu == 1) ? File::chuanHoaTenFileXuat("tapchi.txt")
                                         : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Tap chi (0 de huy): ", false, true));
                String fBB = (kieu == 1) ? File::chuanHoaTenFileXuat("baibao.txt")
                                         : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file xuat Bai bao (0 de huy): ", false, true));
                if (NhapLieu::xacNhan(String("Xac nhan xuat bo du lieu ra: ") + fTG + ", " + fTC + ", " + fBB + "?")) {
                    int n = File::xuatHeThong(fTG, fTC, fBB);
                    dbThayDoi = false;
                    DinhDang::inThanhCong(String("Da xuat bo du lieu tai /records (") + String::fromInt(TacGia::getSize()) + " TG, " +
                                          String::fromInt(TapChi::getSize()) + " TC, " + String::fromInt(n) + " BB).");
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
        DinhDang::inDong2Cot(" 1. Xuat bo du lieu mac dinh",   " 3. Thoat khong luu");
        DinhDang::inDong2Cot(" 2. Xuat bo du lieu voi ten moi",       " 0. Quay lai menu chinh");
        DinhDang::inChanMenu();
        try {
            int chon = NhapLieu::docSo("Chon (0..3): ", 0, 3);
            if (chon == 0) return false;
            if (chon == 3) {
                DinhDang::inCanhBao("Da huy bo cac thay doi chua luu.");
                return true;
            }
            String fTG = (chon == 1) ? File::chuanHoaTenFileXuat("tacgia.txt")
                                     : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Tac gia moi (0 de huy): ", false, true));
            String fTC = (chon == 1) ? File::chuanHoaTenFileXuat("tapchi.txt")
                                     : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Tap chi moi (0 de huy): ", false, true));
            String fBB = (chon == 1) ? File::chuanHoaTenFileXuat("baibao.txt")
                                     : File::chuanHoaTenFileXuat(NhapLieu::docDong("Ten file Bai bao moi (0 de huy): ", false, true));
            int n = File::xuatHeThong(fTG, fTC, fBB);
            dbThayDoi = false;
            DinhDang::inThanhCong(String("Da luu du lieu tai /records (") + String::fromInt(TacGia::getSize()) + " TG, " +
                                  String::fromInt(TapChi::getSize()) + " TC, " + String::fromInt(n) + " BB).");
            return true;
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
        dbThayDoi = false;
        DinhDang::inThanhCong(String("Da nap he thong tu 3 file (records/tacgia.txt, tapchi.txt, baibao.txt): ") +
                              String::fromInt(TacGia::getSize()) + " tac gia, " +
                              String::fromInt(TapChi::getSize()) + " tap chi, " +
                              String::fromInt(n) + " bai bao.");
    } catch (const LoiNgoaiLe& e) {
        DinhDang::inCanhBao(String(e.what()) + ". Danh sach bat dau rong.");
    }

    int chon = -1;
    do {
        hienMenu();
        try {
            chon = NhapLieu::docSo("Chon chuc nang (0..11): ", 0, 11);
            switch (chon) {
                case 1:
                    BaiBaoKH::print();
                    if (!BaiBaoKH::isEmpty()) Search::hoiTruyXuatNhanh();
                    break;
                case 2: chucNangThemBaiBao(); break;
                case 3: chucNangSuaBaiBao(); break;
                case 4: chucNangXoaBaiBao(); break;
                case 5: chucNangQuanLyTacGia(); break;
                case 6: chucNangQuanLyTapChi(); break;
                case 7: chucNangTimKiem(); break;
                case 8: chucNangLoc(); break;
                case 9: chucNangSapXep(); break;
                case 10: chucNangThongKe(); break;
                case 11: chucNangQuanLyFile(); break;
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
