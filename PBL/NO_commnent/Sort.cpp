#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Sort.h"

int Sort::compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi)
{
    switch (tieuchi) {
        case THEO_MA:        return a.MaBaiBao.compare(b.MaBaiBao);
        case THEO_TEN:       return a.TenBaiBao.compare(b.TenBaiBao);
        case THEO_MATACGIA:  return a.dsTacGia[0].getMaTacGia().compare(b.dsTacGia[0].getMaTacGia());
        case THEO_MATAPCHI:  return a.tapChi.getMaTapChi().compare(b.tapChi.getMaTapChi());
        case THEO_TENTAPCHI: return a.tapChi.getTenTapChi().compare(b.tapChi.getTenTapChi());
        case THEO_NXB:       return a.tapChi.getNXB().compare(b.tapChi.getNXB());
        case THEO_NAM:       return a.namxuatban - b.namxuatban;
    }
    throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
}

void Sort::swapData(BaiBaoKH* a, BaiBaoKH* b)
{
    BaiBaoKH* na = a->next;
    BaiBaoKH* nb = b->next;
    BaiBaoKH t = *a;
    *a = *b;
    *b = t;
    a->next = na;
    b->next = nb;
}

void Sort::sort(int tieuchi, bool tang)
{
    if (tieuchi < THEO_MA || tieuchi > THEO_NAM) {
        throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
    }
    int dau = tang ? 1 : -1;
    for (BaiBaoKH* i = BaiBaoKH::head; i && i->next; i = i->next)
        for (BaiBaoKH* j = i->next; j; j = j->next)
            if (compare(*i, *j, tieuchi) * dau > 0) swapData(i, j);
}

void Sort::addSorted(const BaiBaoKH& bb, int tieuchi, bool tang)
{
    if (tieuchi < THEO_MA || tieuchi > THEO_NAM) {
        throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
    }
    BaiBaoKH::kiemTra(bb);
    int dau = tang ? 1 : -1;
    if (!BaiBaoKH::head || compare(bb, *BaiBaoKH::head, tieuchi) * dau < 0) {
        BaiBaoKH::addfirst(bb);
        return;
    }
    BaiBaoKH* cur = BaiBaoKH::head;
    while (cur->next && compare(bb, *cur->next, tieuchi) * dau >= 0) cur = cur->next;
    if (!cur->next) {
        BaiBaoKH::addlast(bb);
        return;
    }
    BaiBaoKH::chenSau(cur, bb);
}
