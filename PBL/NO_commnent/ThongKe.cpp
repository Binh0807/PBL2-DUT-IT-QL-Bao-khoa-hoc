#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "ThongKe.h"

namespace {
    String layTruongTapChi(const BaiBaoKH* p, bool layLoai)
    {
        TapChi* tc = TapChi::timID(p->getMaTapChi());
        if (!tc) return String("(chua ro)");
        return layLoai ? tc->getLoaiTapChi() : tc->getNXB();
    }
}

void ThongKe::inDongThongKe(const String& nhom, int soLuong, int tong)
{
    int nguyen = tong > 0 ? (soLuong * 100) / tong : 0;
    int le = tong > 0 ? ((soLuong * 1000) / tong) % 10 : 0;
    cout << DinhDang::canTrai(nhom, 40) << DinhDang::canPhai(soLuong, 5)
         << "  (" << nguyen << "." << le << "%)\n";
}

void ThongKe::ThongkeNam()
{
    cout << "\n=== THONG KE THEO NAM XUAT BAN ===\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->namxuatban == p->namxuatban) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->namxuatban == p->namxuatban) dem++;
        inDongThongKe(String::fromInt(p->namxuatban), dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeLoai()
{
    cout << "\n=== THONG KE THEO LOAI TAP CHI ===\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String loaiP = layTruongTapChi(p, true);
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) dem++;
        inDongThongKe(loaiP, dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeNXB()
{
    cout << "\n=== THONG KE THEO NHA XUAT BAN ===\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String nxbP = layTruongTapChi(p, false);
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (layTruongTapChi(q, false) == nxbP) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (layTruongTapChi(q, false) == nxbP) dem++;
        inDongThongKe(nxbP, dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeTacGia()
{
    cout << "\n=== THONG KE SO BAI BAO THEO TAC GIA ===\n";
    int soTacGiaKhacNhau = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        for (int i = 0; i < p->soTacGia; i++) {
            const String& maTG = p->dsMaTacGia[i];
            bool daDem = false;
            for (BaiBaoKH* q = BaiBaoKH::head; q != p && !daDem; q = q->next) {
                if (q->coTacGia(maTG)) daDem = true;
            }
            for (int j = 0; j < i && !daDem; j++) {
                if (p->dsMaTacGia[j].equalsIgnoreCase(maTG)) daDem = true;
            }
            if (daDem) continue;
            soTacGiaKhacNhau++;
            int dem = 0;
            for (BaiBaoKH* b = p; b; b = b->next) {
                if (b->coTacGia(maTG)) dem++;
            }
            TacGia* tg = TacGia::timID(maTG);
            if (tg) {
                inDongThongKe(tg->getMa() + " - " + tg->getTen() + " (" + tg->getHocVi() + ")", dem, BaiBaoKH::size);
            } else {
                inDongThongKe(maTG, dem, BaiBaoKH::size);
            }
        }
    }
    cout << "Tong: " << soTacGiaKhacNhau << " tac gia, " << BaiBaoKH::size << " bai bao\n";
}
