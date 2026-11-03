#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Search.h"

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
