#include "String.h"
#include "TienIch.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "Sort.h"

int Sort::compare(const BaiBaoKH& a, const BaiBaoKH& b, int tieuchi)
{
    switch (tieuchi) {
        case THEO_MA:        return a.MaDinhDanh.compare(b.MaDinhDanh);
        case THEO_TEN:       return a.TenBaiBao.compare(b.TenBaiBao);
        case THEO_MATACGIA: {
            String sa = a.soTacGia > 0 ? a.dsMaTacGia[0] : String("");
            String sb = b.soTacGia > 0 ? b.dsMaTacGia[0] : String("");
            return sa.compare(sb);
        }
        case THEO_MATAPCHI:  return a.maTapChi.compare(b.maTapChi);
        case THEO_TENTAPCHI: {
            const TapChi* tca = a.getTapChi();
            const TapChi* tcb = b.getTapChi();
            String sa = tca ? tca->getTenTapChi() : a.maTapChi;
            String sb = tcb ? tcb->getTenTapChi() : b.maTapChi;
            return sa.compare(sb);
        }
        case THEO_NXB: {
            const TapChi* tca = a.getTapChi();
            const TapChi* tcb = b.getTapChi();
            String sa = tca ? tca->getNXB() : String("");
            String sb = tcb ? tcb->getNXB() : String("");
            return sa.compare(sb);
        }
        case THEO_NAM:       return a.namxuatban - b.namxuatban;
    }
    throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
}

void Sort::swapData(BaiBaoKH*, BaiBaoKH*) {}

void Sort::sort(int tieuchi, bool tang)
{
    if (tieuchi < THEO_MA || tieuchi > THEO_NAM) {
        throw LoiNgoaiLe("Tieu chi sap xep bai bao khong hop le");
    }
    if (!BaiBaoKH::head || !BaiBaoKH::head->next) return;
    int dau = tang ? 1 : -1;
    BaiBaoKH* sorted = nullptr;
    BaiBaoKH* cur = BaiBaoKH::head;
    while (cur) {
        BaiBaoKH* nxt = cur->next;
        if (!sorted || compare(*cur, *sorted, tieuchi) * dau < 0) {
            cur->next = sorted;
            sorted = cur;
        } else {
            BaiBaoKH* p = sorted;
            while (p->next && compare(*cur, *p->next, tieuchi) * dau >= 0) {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = nxt;
    }
    BaiBaoKH::head = sorted;
    BaiBaoKH* t = sorted;
    while (t && t->next) t = t->next;
    BaiBaoKH::tail = t;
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
