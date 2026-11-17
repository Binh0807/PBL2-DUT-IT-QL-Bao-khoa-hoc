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
        case THEO_MATACGIA:  return a.dsMaTacGia[0].compare(b.dsMaTacGia[0]);
        case THEO_MATAPCHI:  return a.MaTapChi.compare(b.MaTapChi);
        case THEO_TENTAPCHI: {
            TapChi* tca = TapChi::timID(a.MaTapChi);
            TapChi* tcb = TapChi::timID(b.MaTapChi);
            String sa = tca ? tca->getTenTapChi() : a.MaTapChi;
            String sb = tcb ? tcb->getTenTapChi() : b.MaTapChi;
            return sa.compare(sb);
        }
        case THEO_NXB: {
            TapChi* tca = TapChi::timID(a.MaTapChi);
            TapChi* tcb = TapChi::timID(b.MaTapChi);
            String sa = tca ? tca->getNXB() : String("");
            String sb = tcb ? tcb->getNXB() : String("");
            return sa.compare(sb);
        }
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
