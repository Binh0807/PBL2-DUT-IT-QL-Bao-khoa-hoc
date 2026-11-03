#include "BaiBaoKH.h"
#include "Sort.h"

int Sort::compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi)
{
    switch (tieuchi) {
        case THEO_MA:     return a.MaBaiBao.compare(b.MaBaiBao);
        case THEO_TEN:    return a.TenBaiBao.compare(b.TenBaiBao);
        case THEO_TACGIA: return a.getTacGia().compare(b.getTacGia());
        case THEO_NXB:    return a.getNXB().compare(b.getNXB());
        case THEO_NAM:    return a.namxuatban - b.namxuatban;
        case THEO_TAPCHI: return a.getTenTapChi().compare(b.getTenTapChi());
    }
    return 0;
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
    int dau = tang ? 1 : -1;
    for (BaiBaoKH* i = BaiBaoKH::head; i && i->next; i = i->next)
        for (BaiBaoKH* j = i->next; j; j = j->next)
            if (compare(*i, *j, tieuchi) * dau > 0) swapData(i, j);
}

void Sort::addSorted(const BaiBaoKH& bb, int tieuchi, bool tang)
{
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
    BaiBaoKH* p = BaiBaoKH::taoNut(bb);
    p->next = cur->next;
    cur->next = p;
    BaiBaoKH::size++;
}
