#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Search.h"

// Tong do rong bang tac gia = 92 + 25 (vien) = 117 ky tu -> vua khop tren 1 dong console
static const int DO_RONG_TG[8] = { 3, 5, 18, 7, 14, 18, 22, 5 };

BaiBaoKH* Search::searchID(const String& maBaiBao)
{
    return BaiBaoKH::timID(maBaiBao);
}

int Search::inKetQuaBaiBao(const String& key, int loai)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool khop = false;
        if (loai == 1) khop = p->TenBaiBao.containsIgnoreCase(key);
        else if (loai == 2) khop = p->tapChi.getTenTapChi().containsIgnoreCase(key);
        else if (loai == 3) khop = p->tapChi.getNXB().containsIgnoreCase(key);
        else if (loai == 4) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                if (p->dsTacGia[i].getTenTacGia().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 5) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                if (p->dsTacGia[i].getDonVi().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 6) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                if (p->dsTacGia[i].getHocVi().containsIgnoreCase(key)) khop = true;
            }
        } else if (loai == 7) {
            for (int i = 0; i < p->soTacGia && !khop; i++) {
                if (p->dsTacGia[i].getVaiTro().containsIgnoreCase(key)) khop = true;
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
        if (p->tapChi.getMaTapChi().equalsIgnoreCase(maTapChi)) {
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
         << " | " << DinhDang::canTrai("Email", DO_RONG_TG[6])
         << " | " << DinhDang::canTrai("So BB", DO_RONG_TG[7]) << " |\n"
         << line;

    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        for (int i = 0; i < p->soTacGia; i++) {
            const TacGia& tg = p->dsTacGia[i];
            bool daXuat = false;
            for (BaiBaoKH* q = BaiBaoKH::head; q != p && !daXuat; q = q->next) {
                if (q->coTacGia(tg.getMaTacGia())) daXuat = true;
            }
            for (int j = 0; j < i && !daXuat; j++) {
                if (p->dsTacGia[j].getMaTacGia().equalsIgnoreCase(tg.getMaTacGia())) daXuat = true;
            }
            if (daXuat) continue;

            int soBB = 0;
            for (BaiBaoKH* b = p; b; b = b->next) {
                if (b->coTacGia(tg.getMaTacGia())) soBB++;
            }
            ++stt;
            String dv = tg.coDonVi() ? tg.getDonVi() : String("(khong co)");
            cout << "| " << DinhDang::canTrai(String::fromInt(stt), DO_RONG_TG[0])
                 << " | " << DinhDang::canTrai(tg.getMaTacGia(), DO_RONG_TG[1])
                 << " | " << DinhDang::canTrai(tg.getTenTacGia(), DO_RONG_TG[2])
                 << " | " << DinhDang::canTrai(tg.getHocVi(), DO_RONG_TG[3])
                 << " | " << DinhDang::canTrai(tg.getVaiTro(), DO_RONG_TG[4])
                 << " | " << DinhDang::canTrai(dv, DO_RONG_TG[5])
                 << " | " << DinhDang::canTrai(tg.getEmail(), DO_RONG_TG[6])
                 << " | " << DinhDang::canPhai(soBB, DO_RONG_TG[7]) << " |\n";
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
            const TacGia& tg = p->dsTacGia[i];
            bool daXet = false;
            for (BaiBaoKH* q = BaiBaoKH::head; q != p && !daXet; q = q->next) {
                if (q->coTacGia(tg.getMaTacGia())) daXet = true;
            }
            for (int j = 0; j < i && !daXet; j++) {
                if (p->dsTacGia[j].getMaTacGia().equalsIgnoreCase(tg.getMaTacGia())) daXet = true;
            }
            if (daXet) continue;

            bool khop = false;
            if (tieuChi == 1) khop = tg.getMaTacGia().containsIgnoreCase(tuKhoa);
            else if (tieuChi == 2) khop = tg.getTenTacGia().containsIgnoreCase(tuKhoa);
            else if (tieuChi == 3) khop = tg.getDonVi().containsIgnoreCase(tuKhoa);
            else if (tieuChi == 4) khop = tg.getHocVi().containsIgnoreCase(tuKhoa);
            else if (tieuChi == 5) khop = tg.getVaiTro().containsIgnoreCase(tuKhoa);
            else if (tieuChi == 6) khop = tg.getEmail().containsIgnoreCase(tuKhoa);

            if (!khop) continue;

            dem++;
            int soBB = 0;
            for (BaiBaoKH* b = BaiBaoKH::head; b; b = b->next) {
                if (b->coTacGia(tg.getMaTacGia())) soBB++;
            }

            cout << "----------------------------------------------------------------------\n";
            tg.Xuatthongtin();
            cout << "So bai bao da gop mat: " << soBB << " bai bao\n";
            for (BaiBaoKH* b = BaiBaoKH::head; b; b = b->next) {
                for (int k = 0; k < b->soTacGia; k++) {
                    if (b->dsTacGia[k].getMaTacGia().equalsIgnoreCase(tg.getMaTacGia())) {
                        cout << "  + [" << b->MaBaiBao << "] " << b->TenBaiBao
                             << " (" << b->tapChi.getTenTapChi() << ", " << b->namxuatban
                             << " - Vai tro: " << b->dsTacGia[k].getVaiTro() << ")\n";
                        break;
                    }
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
        case 3: return bb.tapChi.getMaTapChi().containsIgnoreCase(tuKhoa);
        case 4: return bb.tapChi.getTenTapChi().containsIgnoreCase(tuKhoa);
        case 5: return bb.tapChi.getLoaiTapChi().containsIgnoreCase(tuKhoa);
        case 6: return bb.tapChi.getNXB().containsIgnoreCase(tuKhoa);
        case 7: return bb.soxuatban >= tuSo && bb.soxuatban <= denSo;
        case 8: return bb.tapxuatban >= tuSo && bb.tapxuatban <= denSo;
        case 9: return bb.namxuatban >= tuSo && bb.namxuatban <= denSo;
        case 10:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getMaTacGia().containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 11:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getTenTacGia().containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 12:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getDonVi().containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 13:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getHocVi().containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 14:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getVaiTro().containsIgnoreCase(tuKhoa)) return true;
            return false;
        case 15:
            for (int i = 0; i < bb.soTacGia; i++)
                if (bb.dsTacGia[i].getEmail().containsIgnoreCase(tuKhoa)) return true;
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
