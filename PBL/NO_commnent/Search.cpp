#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Search.h"

static const int DO_RONG_TG[8] = { 3, 5, 18, 7, 14, 18, 22, 5 };

static bool daXuatTacGiaTruocDo(const BaiBaoKH* p, int idx, const String& maTG)
{
    for (BaiBaoKH* q = BaiBaoKH::getHead(); q != p; q = q->getNext()) {
        if (q->coTacGia(maTG)) return true;
    }
    for (int j = 0; j < idx; j++) {
        if (p->getMaTacGia(j).equalsIgnoreCase(maTG)) return true;
    }
    return false;
}

static bool khopTruongTacGia(const TacGia& tg, int tieuChi, const String& tuKhoa)
{
    switch (tieuChi) {
        case 1: return tg.getMa().containsIgnoreCase(tuKhoa);
        case 2: return tg.getTen().containsIgnoreCase(tuKhoa);
        case 3: return tg.getDonVi().containsIgnoreCase(tuKhoa);
        case 4: return tg.getHocVi().containsIgnoreCase(tuKhoa);
        case 5: return tg.getVaiTro().containsIgnoreCase(tuKhoa);
        case 6: return tg.getLienHe().containsIgnoreCase(tuKhoa);
        default: return false;
    }
}

static int demSoBaiBaoCuaTacGia(const String& maTG)
{
    int soBB = 0;
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->coTacGia(maTG)) soBB++;
    }
    return soBB;
}

static bool tacGiaThamGiaBaiBao(const String& maTG, const String& tuKhoaBaiBao)
{
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->coTacGia(maTG) &&
            (b->getMaBaiBao().containsIgnoreCase(tuKhoaBaiBao) ||
             b->getTenBaiBao().containsIgnoreCase(tuKhoaBaiBao))) {
            return true;
        }
    }
    return false;
}

static bool khopDieuKienTacGia(const TacGia* tg, const String& maTG, int tieuChi, const String& tuKhoa)
{
    if (tieuChi >= 1 && tieuChi <= 6) {
        return tg ? khopTruongTacGia(*tg, tieuChi, tuKhoa)
                  : (tieuChi == 1 && maTG.containsIgnoreCase(tuKhoa));
    }
    if (tieuChi == 7) {
        return tacGiaThamGiaBaiBao(maTG, tuKhoa);
    }
    return false;
}

static void inHeaderBangTacGia(const String& line)
{
    cout << line
         << "| " << DinhDang::canTrai("STT", DO_RONG_TG[0])
         << " | " << DinhDang::canTrai("Ma TG", DO_RONG_TG[1])
         << " | " << DinhDang::canTrai("Ten tac gia", DO_RONG_TG[2])
         << " | " << DinhDang::canTrai("Hoc vi", DO_RONG_TG[3])
         << " | " << DinhDang::canTrai("Vai tro", DO_RONG_TG[4])
         << " | " << DinhDang::canTrai("Don vi cong tac", DO_RONG_TG[5])
         << " | " << DinhDang::canTrai("Lien he", DO_RONG_TG[6])
         << " | " << DinhDang::canTrai("So BB", DO_RONG_TG[7]) << " |\n"
         << line;
}

static void inDongBangTacGia(int stt, const TacGia* tg, const String& maTG, int soBB)
{
    if (tg) {
        String dv = tg->coDonVi() ? tg->getDonVi() : String("(khong co)");
        cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG_TG[0])
             << " | " << DinhDang::canTrai(tg->getMa(), DO_RONG_TG[1])
             << " | " << DinhDang::canTrai(tg->getTen(), DO_RONG_TG[2])
             << " | " << DinhDang::canTrai(tg->getHocVi(), DO_RONG_TG[3])
             << " | " << DinhDang::canTrai(tg->getVaiTro(), DO_RONG_TG[4])
             << " | " << DinhDang::canTrai(dv, DO_RONG_TG[5])
             << " | " << DinhDang::canTrai(tg->getLienHe(), DO_RONG_TG[6])
             << " | " << DinhDang::canPhai(soBB, DO_RONG_TG[7]) << " |\n";
    } else {
        cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG_TG[0])
             << " | " << DinhDang::canTrai(maTG, DO_RONG_TG[1])
             << " | " << DinhDang::canTrai("(chua ro)", DO_RONG_TG[2])
             << " | " << DinhDang::canTrai("", DO_RONG_TG[3])
             << " | " << DinhDang::canTrai("", DO_RONG_TG[4])
             << " | " << DinhDang::canTrai("(khong co)", DO_RONG_TG[5])
             << " | " << DinhDang::canTrai("", DO_RONG_TG[6])
             << " | " << DinhDang::canPhai(soBB, DO_RONG_TG[7]) << " |\n";
    }
}

static void inChiTietTacGia(const TacGia* tg, const String& maTG, int soBB)
{
    cout << "----------------------------------------------------------------------\n";
    if (tg) tg->Xuatthongtin();
    else cout << "Ma      : " << maTG << "\n";
    cout << "So bai bao da gop mat: " << soBB << " bai bao\n";
    for (BaiBaoKH* b = BaiBaoKH::getHead(); b; b = b->getNext()) {
        if (b->coTacGia(maTG)) {
            TapChi* tc = TapChi::timID(b->getMaTapChi());
            String tenTC = tc ? tc->getTenTapChi() : b->getMaTapChi();
            String vaiTro = tg ? tg->getVaiTro() : String("(chua ro)");
            cout << "  + [" << b->getMaBaiBao() << "] " << b->getTenBaiBao()
                 << " (" << tenTC << ", " << b->getNamxuatban()
                 << " - Vai tro: " << vaiTro << ")\n";
        }
    }
}

static int xuLyDuyetTacGia(bool loc, int tieuChi, const String& tuKhoa, bool cheDoChiTiet, const String& line)
{
    int dem = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        String maTG = tg->getMa();
        if (loc && !khopDieuKienTacGia(tg, maTG, tieuChi, tuKhoa)) continue;
        int soBB = demSoBaiBaoCuaTacGia(maTG);
        if (cheDoChiTiet) {
            inChiTietTacGia(tg, maTG, soBB);
        } else {
            if (dem == 0) inHeaderBangTacGia(line);
            inDongBangTacGia(dem + 1, tg, maTG, soBB);
        }
        dem++;
    }
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        for (int i = 0; i < p->getSoTacGia(); i++) {
            const String& maTG = p->getMaTacGia(i);
            if (TacGia::timID(maTG) || daXuatTacGiaTruocDo(p, i, maTG)) continue;
            if (loc && !khopDieuKienTacGia(nullptr, maTG, tieuChi, tuKhoa)) continue;
            int soBB = demSoBaiBaoCuaTacGia(maTG);
            if (cheDoChiTiet) {
                inChiTietTacGia(nullptr, maTG, soBB);
            } else {
                if (dem == 0) inHeaderBangTacGia(line);
                inDongBangTacGia(dem + 1, nullptr, maTG, soBB);
            }
            dem++;
        }
    }
    if (dem > 0) {
        if (cheDoChiTiet) {
            cout << "----------------------------------------------------------------------\n";
        } else {
            cout << line;
        }
    }
    return dem;
}

BaiBaoKH* Search::searchID(const String& maBaiBao)
{
    return BaiBaoKH::timID(maBaiBao);
}

int Search::inKetQuaBaiBao(int tieuChi, const String& key, int giaTriSo)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (khopDieuKienLoc(*p, tieuChi, key, giaTriSo, giaTriSo)) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchByCode(const String& maBaiBao)
{
    int dem = 0;
    BaiBaoKH* duyNhat = nullptr;
    BaiBaoKH* khopChinhXac = nullptr;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (p->MaBaiBao.containsIgnoreCase(maBaiBao)) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
            duyNhat = p;
            if (p->MaBaiBao.equalsIgnoreCase(maBaiBao)) khopChinhXac = p;
        }
    }
    if (dem) {
        BaiBaoKH::printFooter();
        BaiBaoKH* chiTiet = (dem == 1) ? duyNhat : khopChinhXac;
        if (chiTiet) {
            cout << "Chi tiet bai bao:\n";
            chiTiet->Xuatthongtin();
        }
    }
    return dem;
}

int Search::searchName(const String& tenBaiBao) { return inKetQuaBaiBao(2, tenBaiBao); }
int Search::searchJournalID(const String& maTapChi) { return inKetQuaBaiBao(3, maTapChi); }
int Search::searchJournalName(const String& tenTapChi) { return inKetQuaBaiBao(4, tenTapChi); }
int Search::searchJournalType(const String& loaiTapChi) { return inKetQuaBaiBao(5, loaiTapChi); }
int Search::searchPublisher(const String& nxb) { return inKetQuaBaiBao(6, nxb); }
int Search::searchIssue(int soXuatBan) { return inKetQuaBaiBao(7, "", soXuatBan); }
int Search::searchVolume(int tapXuatBan) { return inKetQuaBaiBao(8, "", tapXuatBan); }
int Search::searchYear(int namXuatBan) { return inKetQuaBaiBao(9, "", namXuatBan); }
int Search::searchAuthorID(const String& maTacGia) { return inKetQuaBaiBao(10, maTacGia); }
int Search::searchAuthorName(const String& tenTacGia) { return inKetQuaBaiBao(11, tenTacGia); }
int Search::searchAuthorUnit(const String& donVi) { return inKetQuaBaiBao(12, donVi); }
int Search::searchAuthorDegree(const String& hocVi) { return inKetQuaBaiBao(13, hocVi); }
int Search::searchAuthorRole(const String& vaiTro) { return inKetQuaBaiBao(14, vaiTro); }
int Search::searchAuthorContact(const String& lienHe) { return inKetQuaBaiBao(15, lienHe); }

void Search::xuatTatCaTacGia()
{
    if (!TacGia::head && !BaiBaoKH::head) {
        cout << "Danh sach tac gia rong, chua co du lieu!\n";
        return;
    }
    String line = DinhDang::duongKe(DO_RONG_TG, 8);
    int stt = xuLyDuyetTacGia(false, 0, "", false, line);
    if (stt == 0) {
        cout << "Danh sach tac gia rong, chua co du lieu!\n";
        return;
    }
    cout << "Tong so tac gia: " << stt << " nguoi.\n";
}

int Search::searchTacGiaByID(const String& maTacGia) { return traCuuTacGia(1, maTacGia); }
int Search::searchTacGiaByName(const String& tenTacGia) { return traCuuTacGia(2, tenTacGia); }
int Search::searchTacGiaByUnit(const String& donVi) { return traCuuTacGia(3, donVi); }
int Search::searchTacGiaByDegree(const String& hocVi) { return traCuuTacGia(4, hocVi); }
int Search::searchTacGiaByRole(const String& vaiTro) { return traCuuTacGia(5, vaiTro); }
int Search::searchTacGiaByContact(const String& lienHe) { return traCuuTacGia(6, lienHe); }
int Search::searchTacGiaByPaper(const String& tuKhoaBaiBao) { return traCuuTacGia(7, tuKhoaBaiBao); }

int Search::traCuuTacGia(int tieuChi, const String& tuKhoa)
{
    String line = DinhDang::duongKe(DO_RONG_TG, 8);
    int dem = xuLyDuyetTacGia(true, tieuChi, tuKhoa, false, line);
    if (dem > 0) {
        xuLyDuyetTacGia(true, tieuChi, tuKhoa, true, line);
    }
    return dem;
}

bool Search::khopDieuKienLoc(const BaiBaoKH& bb, int tieuChi, const String& tuKhoa, int tuSo, int denSo)
{
    switch (tieuChi) {
        case 1: return bb.MaBaiBao.containsIgnoreCase(tuKhoa);
        case 2: return bb.TenBaiBao.containsIgnoreCase(tuKhoa);
        case 3: return bb.MaTapChi.containsIgnoreCase(tuKhoa);
        case 4: {
            TapChi* tc = TapChi::timID(bb.MaTapChi);
            return tc && tc->getTenTapChi().containsIgnoreCase(tuKhoa);
        }
        case 5: {
            TapChi* tc = TapChi::timID(bb.MaTapChi);
            return tc && tc->getLoaiTapChi().containsIgnoreCase(tuKhoa);
        }
        case 6: {
            TapChi* tc = TapChi::timID(bb.MaTapChi);
            return tc && tc->getNXB().containsIgnoreCase(tuKhoa);
        }
        case 7: return bb.soxuatban >= tuSo && bb.soxuatban <= denSo;
        case 8: return bb.tapxuatban >= tuSo && bb.tapxuatban <= denSo;
        case 9: return bb.namxuatban >= tuSo && bb.namxuatban <= denSo;
        case 10:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsMaTacGia[i].containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            for (int i = 0; i < bb.soTacGia; i++) {
                TacGia* tg = TacGia::timID(bb.dsMaTacGia[i]);
                if (tg && khopTruongTacGia(*tg, tieuChi - 9, tuKhoa)) return true;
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
