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
    int kq = 0;
    switch (tieuchi) {
        case THEO_MA:
            return a.MaBaiBao.toLower().compare(b.MaBaiBao.toLower());
        case THEO_TEN:
            kq = a.TenBaiBao.toLower().compare(b.TenBaiBao.toLower());
            break;
        case THEO_MATACGIA: {
            String sa = a.soTacGia > 0 ? a.dsMaTacGia[0].toLower() : String("");
            String sb = b.soTacGia > 0 ? b.dsMaTacGia[0].toLower() : String("");
            kq = sa.compare(sb);
            break;
        }
        case THEO_MATAPCHI:
            kq = a.MaTapChi.toLower().compare(b.MaTapChi.toLower());
            break;
        case THEO_TENTAPCHI: {
            TapChi* tca = TapChi::timID(a.MaTapChi);
            TapChi* tcb = TapChi::timID(b.MaTapChi);
            String sa = (tca ? tca->getTenTapChi() : a.MaTapChi).toLower();
            String sb = (tcb ? tcb->getTenTapChi() : b.MaTapChi).toLower();
            kq = sa.compare(sb);
            break;
        }
        case THEO_NXB: {
            TapChi* tca = TapChi::timID(a.MaTapChi);
            TapChi* tcb = TapChi::timID(b.MaTapChi);
            String sa = tca ? tca->getNXB().toLower() : String("");
            String sb = tcb ? tcb->getNXB().toLower() : String("");
            kq = sa.compare(sb);
            break;
        }
        case THEO_NAM:
            kq = a.namxuatban - b.namxuatban;
            break;
        default:
            throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
    }
    if (kq != 0) return kq;
    return a.MaBaiBao.toLower().compare(b.MaBaiBao.toLower());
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
    bool daSapXep = true;
    for (BaiBaoKH* p = BaiBaoKH::head; p && p->next; p = p->next) {
        if (compare(*p, *p->next, tieuchi) * dau > 0) {
            daSapXep = false;
            break;
        }
    }
    if (!daSapXep) Sort::sort(tieuchi, tang);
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
