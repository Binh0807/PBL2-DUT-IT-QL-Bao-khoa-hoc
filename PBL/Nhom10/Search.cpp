#include "Search.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"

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
            khop = p->TenBaiBao.containsIgnoreCase(key);
        } else if (loai == 2) {
            khop = (tc && tc->getTenTapChi().containsIgnoreCase(key)) ||
                   p->getTenHoiNghi().containsIgnoreCase(key);
        } else if (loai == 3) {
            khop = (tc && tc->getNXB().containsIgnoreCase(key)) ||
                   p->getDiaDiem().containsIgnoreCase(key);
        } else if (loai == 4) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                const TacGia* tg = p->getTacGia(i);
                if (tg && tg->getHoTen().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 5) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                const TacGia* tg = p->getTacGia(i);
                if (tg && tg->getDonVi().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 6) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                const TacGia* tg = p->getTacGia(i);
                if (tg && tg->getHocVi().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 7) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                if (p->dsVaiTro[i].containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 8) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                const TacGia* tg = p->getTacGia(i);
                if (tg && tg->getLinhVuc().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 9) {
            khop = p->getLoaiBaiBao().containsIgnoreCase(key) ||
                   p->getHangCore().containsIgnoreCase(key) ||
                   (tc && (tc->getPhanLoai().containsIgnoreCase(key) ||
                           tc->getLoaiTapChi().containsIgnoreCase(key) ||
                           tc->getThongTinDacThu().containsIgnoreCase(key)));
        }
        if (khop) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchName(const String& tenBaiBao) { return inKetQuaBaiBao(tenBaiBao, 1); }
int Search::searchJournalName(const String& tenTapChi) { return inKetQuaBaiBao(tenTapChi, 2); }
int Search::searchPublisher(const String& nxb) { return inKetQuaBaiBao(nxb, 3); }
int Search::searchAuthorName(const String& tenTacGia) { return inKetQuaBaiBao(tenTacGia, 4); }
int Search::searchAuthorUnit(const String& donVi) { return inKetQuaBaiBao(donVi, 5); }
int Search::searchAuthorDegree(const String& hocVi) { return inKetQuaBaiBao(hocVi, 6); }
int Search::searchAuthorRole(const String& vaiTro) { return inKetQuaBaiBao(vaiTro, 7); }
int Search::searchAuthorField(const String& linhVuc) { return inKetQuaBaiBao(linhVuc, 8); }
int Search::searchJournalType(const String& phanLoai) { return inKetQuaBaiBao(phanLoai, 9); }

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

int Search::traCuuTacGia(int tieuChi, const String& tuKhoa)
{
    int dem = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        bool khop = false;
        if (tieuChi == 1) khop = tg->getMaTacGia().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 2) khop = tg->getHoTen().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 3) khop = tg->getDonVi().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 4) khop = tg->getHocVi().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 5) khop = tg->getLinhVuc().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 6) {
            khop = tg->getEmail().containsIgnoreCase(tuKhoa) ||
                   tg->getSoDienThoai().containsIgnoreCase(tuKhoa) ||
                   tg->getDiaChi().containsIgnoreCase(tuKhoa);
        }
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

int Search::traCuuTapChi(int tieuChi, const String& tuKhoa)
{
    int dem = 0;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        bool khop = false;
        if (tieuChi == 1) khop = tc->getMaTapChi().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 2) khop = tc->getTenTapChi().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 3) khop = tc->getPhanLoai().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 4) khop = tc->getNXB().containsIgnoreCase(tuKhoa);
        else if (tieuChi == 5) {
            khop = tc->getLoaiTapChi().containsIgnoreCase(tuKhoa) ||
                   tc->getThongTinDacThu().containsIgnoreCase(tuKhoa);
        }
        if (khop) {
            dem++;
            tc->xuatChiTietKemBaiBao();
        }
    }
    return dem;
}

bool Search::khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo)
{
    const TapChi* tc = bb.getTapChi();
    switch (tieuChi) {
        case 1: return bb.MaDinhDanh.containsIgnoreCase(tuKhoa);
        case 2: return bb.TenBaiBao.containsIgnoreCase(tuKhoa);
        case 3: return bb.getMaTapChi().containsIgnoreCase(tuKhoa);
        case 4: return (tc && tc->getTenTapChi().containsIgnoreCase(tuKhoa)) ||
                       bb.getTenHoiNghi().containsIgnoreCase(tuKhoa);
        case 5: return bb.getLoaiBaiBao().containsIgnoreCase(tuKhoa) ||
                       bb.getHangCore().containsIgnoreCase(tuKhoa) ||
                       (tc && (tc->getPhanLoai().containsIgnoreCase(tuKhoa) ||
                               tc->getLoaiTapChi().containsIgnoreCase(tuKhoa) ||
                               tc->getThongTinDacThu().containsIgnoreCase(tuKhoa)));
        case 6: return (tc && tc->getNXB().containsIgnoreCase(tuKhoa)) ||
                       bb.getDiaDiem().containsIgnoreCase(tuKhoa);
        case 7: return bb.getSoxuatban() >= tuSo && bb.getSoxuatban() <= denSo;
        case 8: return bb.getTapxuatban() >= tuSo && bb.getTapxuatban() <= denSo;
        case 9: return bb.namxuatban >= tuSo && bb.namxuatban <= denSo;
        case 10:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsMaTacGia[i].containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 11:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && tg->getHoTen().containsIgnoreCase(tuKhoa)) return true;
            }
            return false;
        case 12:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && tg->getDonVi().containsIgnoreCase(tuKhoa)) return true;
            }
            return false;
        case 13:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && tg->getHocVi().containsIgnoreCase(tuKhoa)) return true;
            }
            return false;
        case 14:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && tg->getLinhVuc().containsIgnoreCase(tuKhoa)) return true;
            }
            return false;
        case 15:
            for (int i = 0; i < bb.soTacGia; i++) {
                if (bb.dsVaiTro[i].containsIgnoreCase(tuKhoa)) return true;
            }
            return false;
        case 16:
            for (int i = 0; i < bb.soTacGia; i++) {
                const TacGia* tg = bb.getTacGia(i);
                if (tg && (tg->getEmail().containsIgnoreCase(tuKhoa) ||
                           tg->getSoDienThoai().containsIgnoreCase(tuKhoa) ||
                           tg->getDiaChi().containsIgnoreCase(tuKhoa))) return true;
            }
            return false;
        default:
            return false;
    }
}

int Search::locBaiBao(BaiBaoKH** dsLoc, int soLuongHienTai, int tieuChi,
                      const String& tuKhoa, int tuSo, int denSo)
{
    int dem = 0;
    for (int i = 0; i < soLuongHienTai; i++) {
        if (dsLoc[i] && khopDieuKienLoc(*dsLoc[i], tieuChi, tuKhoa, tuSo, denSo)) {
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
