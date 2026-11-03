#include "BaiBaoKH.h"
#include "Search.h"

BaiBaoKH* Search::searchID(const String& maBaiBao)
{
    String key = maBaiBao.toLower();
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next)
        if (p->MaBaiBao.toLower() == key) return p;
    return nullptr;
}

int Search::timKiemTheoChuoi(const String& key, int loai)
{
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String val = (loai == 1) ? p->TenBaiBao
                   : (loai == 2) ? p->getTacGia()
                   : (loai == 3) ? p->getNXB()
                                 : p->getTenTapChi();
        if (val.containsIgnoreCase(key)) {
            if (dem == 0) BaiBaoKH::printHeader();
            p->xuatDong(++dem);
        }
    }
    if (dem) BaiBaoKH::printFooter();
    return dem;
}

int Search::searchName(const String& tenBaiBao) { return timKiemTheoChuoi(tenBaiBao, 1); }
int Search::searchWriter(const String& tacGia) { return timKiemTheoChuoi(tacGia, 2); }
int Search::searchPublisher(const String& nxb) { return timKiemTheoChuoi(nxb, 3); }
int Search::searchJournal(const String& tenTapChi) { return timKiemTheoChuoi(tenTapChi, 4); }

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
