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

BaiBaoKH* Search::searchID(const String& maBaiBao)
{
    return BaiBaoKH::timID(maBaiBao);
}

int Search::inKetQuaBaiBao(const String& key, int loai)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool khop = false;
        if (loai == 1) {
            khop = p->TenBaiBao.containsIgnoreCase(key);
        } else if (loai == 2 || loai == 3) {
            TapChi* tc = TapChi::timID(p->MaTapChi);
            if (tc) {
                khop = (loai == 2) ? tc->getTenTapChi().containsIgnoreCase(key)
                                   : tc->getNXB().containsIgnoreCase(key);
            }
        } else if (loai >= 4 && loai <= 7) {
            int truongTG = (loai == 4) ? 2 : (loai == 5) ? 3 : (loai == 6) ? 4 : 5;
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                TacGia* tg = TacGia::timID(p->dsMaTacGia[i]);
                if (tg && khopTruongTacGia(*tg, truongTG, key)) khop = true;
            }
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
        if (p->MaTapChi.equalsIgnoreCase(maTapChi)) {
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

void Search::xuatTatCaTacGia()
{
    if (!BaiBaoKH::head) {
        cout << "Danh sach bai bao rong, chua co tac gia nao!\n";
        return;
    }
    String line = DinhDang::duongKe(DO_RONG_TG, 8);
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

    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        for (int i = 0; i < p->soTacGia; i++) {
            const String& maTG = p->dsMaTacGia[i];
            if (daXuatTacGiaTruocDo(p, i, maTG)) continue;

            int soBB = 0;
            for (BaiBaoKH* b = p; b; b = b->next) {
                if (b->coTacGia(maTG)) soBB++;
            }
            ++stt;
            TacGia* tg = TacGia::timID(maTG);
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
    }
    cout << line;
    cout << "Tong so tac gia: " << stt << " nguoi.\n";
}

int Search::traCuuTacGia(int tieuChi, const String& tuKhoa)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        for (int i = 0; i < p->soTacGia; i++) {
            const String& maTG = p->dsMaTacGia[i];
            if (daXuatTacGiaTruocDo(p, i, maTG)) continue;

            TacGia* tg = TacGia::timID(maTG);
            bool khop = tg ? khopTruongTacGia(*tg, tieuChi, tuKhoa)
                           : (tieuChi == 1 && maTG.containsIgnoreCase(tuKhoa));
            if (!khop) continue;

            dem++;
            int soBB = 0;
            for (BaiBaoKH* b = BaiBaoKH::head; b; b = b->next) {
                if (b->coTacGia(maTG)) soBB++;
            }

            cout << "----------------------------------------------------------------------\n";
            if (tg) tg->Xuatthongtin();
            else cout << "Ma      : " << maTG << "\n";
            cout << "So bai bao da gop mat: " << soBB << " bai bao\n";
            for (BaiBaoKH* b = BaiBaoKH::head; b; b = b->next) {
                if (b->coTacGia(maTG)) {
                    TapChi* tc = TapChi::timID(b->MaTapChi);
                    String tenTC = tc ? tc->getTenTapChi() : b->MaTapChi;
                    String vaiTro = tg ? tg->getVaiTro() : String("(chua ro)");
                    cout << "  + [" << b->MaBaiBao << "] " << b->TenBaiBao
                         << " (" << tenTC << ", " << b->namxuatban
                         << " - Vai tro: " << vaiTro << ")\n";
                }
            }
        }
    }
    if (dem > 0) {
        cout << "----------------------------------------------------------------------\n";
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
