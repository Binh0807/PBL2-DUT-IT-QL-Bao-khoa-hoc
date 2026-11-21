#include "Search.h"
#include "TienIch.h"

namespace {
    struct MangChuoiDuyNhat
    {
        String* ds;
        int soLuong;
        int sucChua;

        MangChuoiDuyNhat() : ds(nullptr), soLuong(0), sucChua(0) {}
        ~MangChuoiDuyNhat() { delete[] ds; }

        void them(const String& raw)
        {
            String val = raw.trim();
            if (val.empty()) return;
            for (int i = 0; i < soLuong; i++) {
                if (ds[i].equalsIgnoreCase(val)) return;
            }
            if (soLuong >= sucChua) {
                int capMoi = (sucChua == 0) ? 8 : sucChua * 2;
                String* moi = new String[static_cast<size_t>(capMoi)];
                for (int i = 0; i < soLuong; i++) moi[i] = ds[i];
                delete[] ds;
                ds = moi;
                sucChua = capMoi;
            }
            ds[soLuong++] = val;
        }

    private:
        MangChuoiDuyNhat(const MangChuoiDuyNhat&);
        MangChuoiDuyNhat& operator=(const MangChuoiDuyNhat&);
    };

    bool chonTuMang(const String& tieuDeMenu, const MangChuoiDuyNhat& mang, String& outVal)
    {
        if (mang.soLuong == 0) {
            DinhDang::inCanhBao("Khong co du lieu de lua chon!");
            return false;
        }
        DinhDang::inTieuDeMenu(tieuDeMenu);
        for (int i = 0; i < mang.soLuong; i += 2) {
            String p1 = (i + 1 < 10) ? String(" ") : String("");
            String trai = p1 + String::fromInt(i + 1) + ". " + mang.ds[i];
            String phai = "";
            if (i + 1 < mang.soLuong) {
                String p2 = (i + 2 < 10) ? String(" ") : String("");
                phai = p2 + String::fromInt(i + 2) + ". " + mang.ds[i + 1];
            }
            DinhDang::inDong2Cot(trai, phai);
        }
        DinhDang::inNganCach2Cot();
        DinhDang::inDong1Cot(" 0. Quay lai");
        DinhDang::inChanMenu();
        int chon = NhapLieu::docSo(String("Chon gia tri (0..") + String::fromInt(mang.soLuong) + "): ",
                                   0, mang.soLuong);
        if (chon == 0) return false;
        outVal = mang.ds[chon - 1];
        return true;
    }
}

BaiBaoKH* Search::searchID(const String& maBaiBao)
{
    return BaiBaoKH::timID(maBaiBao);
}

int Search::inKetQuaBaiBao(const String& key, int loai)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool khop = false;
        const TapChi* tc = p->getTapChi();
        if (loai == 1) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                const TacGia* tg = p->getTacGia(i);
                if (tg && tg->getHocVi().equalsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 2) {
            khop = (tc && tc->getLoaiTapChi().equalsIgnoreCase(key));
        } else if (loai == 3) {
            khop = (tc && tc->getNXB().equalsIgnoreCase(key));
        }
        if (khop) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchAuthorDegree(const String& hocVi) { return inKetQuaBaiBao(hocVi, 1); }
int Search::searchJournalType(const String& loaiTC) { return inKetQuaBaiBao(loaiTC, 2); }
int Search::searchPublisher(const String& nxb) { return inKetQuaBaiBao(nxb, 3); }

bool Search::chonHocVi(String& outVal)
{
    MangChuoiDuyNhat ds;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        ds.them(tg->getHocVi());
    }
    return chonTuMang("CHON HOC VI TAC GIA", ds, outVal);
}

bool Search::chonLoaiTapChi(String& outVal)
{
    MangChuoiDuyNhat ds;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        ds.them(tc->getLoaiTapChi());
    }
    return chonTuMang("CHON LOAI TAP CHI", ds, outVal);
}

bool Search::chonNXB(String& outVal)
{
    MangChuoiDuyNhat ds;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        ds.them(tc->getNXB());
    }
    return chonTuMang("CHON NHA XUAT BAN", ds, outVal);
}

int Search::searchAuthorID(const String& maTacGia)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (p->coTacGia(maTacGia)) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchJournalID(const String& maTapChi)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (p->getMaTapChi().equalsIgnoreCase(maTapChi)) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchYear(int namXuatBan)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (p->namxuatban == namXuatBan) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

bool Search::truyXuatTheoMaBatKy(const String& ma)
{
    String maChuan = ma.trim().toUpper();
    if (maChuan.empty()) return false;

    if (maChuan.laToanSo()) {
        BaiBaoKH* bbSo = BaiBaoKH::timID(String("BB") + maChuan);
        TacGia* tgSo = TacGia::timID(String("TG") + maChuan);
        TapChi* tcSo = TapChi::timID(String("TC") + maChuan);
        int soKhop = (bbSo ? 1 : 0) + (tgSo ? 1 : 0) + (tcSo ? 1 : 0);
        if (soKhop == 1) {
            if (bbSo) { bbSo->Xuatthongtin(); return true; }
            if (tgSo) { tgSo->xuatChiTietKemBaiBao(); return true; }
            if (tcSo) { tcSo->xuatChiTietKemBaiBao(); return true; }
        } else if (soKhop > 1) {
            DinhDang::inThongTin(String("So '") + maChuan + "' khop voi nhieu loai ma:");
            if (bbSo) cout << "   1. Bai bao : " << bbSo->getMaBaiBao() << " - " << bbSo->getTenBaiBao() << "\n";
            if (tcSo) cout << "   2. Tap chi : " << tcSo->getMaTapChi() << " - " << tcSo->getTenTapChi() << "\n";
            if (tgSo) cout << "   3. Tac gia : " << tgSo->getMaTacGia() << " - " << tgSo->getHoTen() << "\n";
            int chon = NhapLieu::docSo("Chon loai muon xem (1..3, 0 de huy): ", 0, 3);
            if (chon == 1 && bbSo) { bbSo->Xuatthongtin(); return true; }
            if (chon == 2 && tcSo) { tcSo->xuatChiTietKemBaiBao(); return true; }
            if (chon == 3 && tgSo) { tgSo->xuatChiTietKemBaiBao(); return true; }
            if (chon == 0) return true;
        }
    }

    BaiBaoKH* bb = BaiBaoKH::timID(maChuan);
    if (bb) {
        bb->Xuatthongtin();
        return true;
    }
    TacGia* tg = TacGia::timID(maChuan);
    if (tg) {
        tg->xuatChiTietKemBaiBao();
        return true;
    }
    TapChi* tc = TapChi::timID(maChuan);
    if (tc) {
        tc->xuatChiTietKemBaiBao();
        return true;
    }
    return false;
}

void Search::hoiTruyXuatNhanh()
{
    while (true) {
        try {
            String ma = NhapLieu::docDong(
                String(DinhDang::MAU_CYAN) +
                "[TRUY XUAT TU MA] Nhap Ma BB / Ma TC / Ma TG (hoac chi nhap so, Enter/0 de quay lai): " +
                DinhDang::MAU_RESET,
                true, true).trim();
            if (ma.empty()) return;
            if (!truyXuatTheoMaBatKy(ma)) {
                DinhDang::inLoi(String("Khong tim thay bai bao, tap chi hoac tac gia nao co ma '") + ma.toUpper() + "'.");
            }
        } catch (const LoiNgoaiLe& e) {
            if (e.laHuy()) return;
            DinhDang::inLoi(e.what());
            if (cin.eof()) return;
        }
    }
}

void Search::xuatTatCaTacGia()
{
    TacGia::print();
}

int Search::traCuuTacGia(int tieuChi, const String& giaTri)
{
    int dem = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        bool khop = false;
        if (tieuChi == 1) khop = tg->getMaTacGia().equalsIgnoreCase(giaTri);
        else if (tieuChi == 2) khop = tg->getHocVi().equalsIgnoreCase(giaTri);
        if (khop) {
            dem++;
            tg->xuatChiTietKemBaiBao();
        }
    }
    return dem;
}

void Search::xuatTatCaTapChi()
{
    TapChi::print();
}

int Search::traCuuTapChi(int tieuChi, const String& giaTri)
{
    int dem = 0;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        bool khop = false;
        if (tieuChi == 1) khop = tc->getMaTapChi().equalsIgnoreCase(giaTri);
        else if (tieuChi == 2) khop = tc->getLoaiTapChi().equalsIgnoreCase(giaTri);
        else if (tieuChi == 3) khop = tc->getNXB().equalsIgnoreCase(giaTri);
        if (khop) {
            dem++;
            tc->xuatChiTietKemBaiBao();
        }
    }
    return dem;
}

bool Search::khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& giaTri, int tuSo, int denSo)
{
    const TapChi* tc = bb.getTapChi();
    switch (tieuChi) {
        case 1: return bb.MaDinhDanh.equalsIgnoreCase(giaTri);
        case 2: return bb.getMaTapChi().equalsIgnoreCase(giaTri);
        case 3: return tc && tc->getLoaiTapChi().equalsIgnoreCase(giaTri);
        case 4: return tc && tc->getNXB().equalsIgnoreCase(giaTri);
        case 5: return bb.getSoxuatban() >= tuSo && bb.getSoxuatban() <= denSo;
        case 6: return bb.getTapxuatban() >= tuSo && bb.getTapxuatban() <= denSo;
        case 7: return bb.namxuatban >= tuSo && bb.namxuatban <= denSo;
        case 8:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsMaTacGia[i].equalsIgnoreCase(giaTri)) return true;
            return false;
        case 9:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && tg->getHocVi().equalsIgnoreCase(giaTri)) return true;
            }
            return false;
        default:
            return false;
    }
}

int Search::locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                      const String& giaTri, int tuSo, int denSo)
{
    int dem = 0;
    for (int i = 0; i < soLuongHienTai; i++) {
        if (dsLoc[i] && khopDieuKienLoc(*dsLoc[i], tieuChi, giaTri, tuSo, denSo)) {
            dsLoc[dem++] = dsLoc[i];
        }
    }
    if (dem > 0) {
        BaiBaoKH::printHeader();
        for (int i = 0; i < dem; i++) {
            dsLoc[i]->xuatDong(i + 1);
        }
        BaiBaoKH::printFooter();
    }
    return dem;
}
