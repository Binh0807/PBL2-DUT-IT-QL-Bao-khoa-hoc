#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "ThongKe.h"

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
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->tapChi.getLoaiTapChi() == p->tapChi.getLoaiTapChi()) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->tapChi.getLoaiTapChi() == p->tapChi.getLoaiTapChi()) dem++;
        inDongThongKe(p->tapChi.getLoaiTapChi(), dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeNXB()
{
    cout << "\n=== THONG KE THEO NHA XUAT BAN ===\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->tapChi.getNXB() == p->tapChi.getNXB()) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->tapChi.getNXB() == p->tapChi.getNXB()) dem++;
        inDongThongKe(p->tapChi.getNXB(), dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeTacGia()
{
    cout << "\n=== THONG KE SO BAI BAO THEO TAC GIA ===\n";
    int soTacGiaKhacNhau = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        for (int i = 0; i < p->soTacGia; i++) {
            const TacGia& tg = p->dsTacGia[i];
            bool daDem = false;
            for (BaiBaoKH* q = BaiBaoKH::head; q != p && !daDem; q = q->next) {
                if (q->coTacGia(tg.getMaTacGia())) daDem = true;
            }
            for (int j = 0; j < i && !daDem; j++) {
                if (p->dsTacGia[j].getMaTacGia().equalsIgnoreCase(tg.getMaTacGia())) daDem = true;
            }
            if (daDem) continue;
            soTacGiaKhacNhau++;
            int dem = 0;
            for (BaiBaoKH* b = p; b; b = b->next) {
                if (b->coTacGia(tg.getMaTacGia())) dem++;
            }
            inDongThongKe(tg.getMaTacGia() + " - " + tg.getTenTacGia() + " (" + tg.getHocVi() + ")", dem, BaiBaoKH::size);
        }
    }
    cout << "Tong: " << soTacGiaKhacNhau << " tac gia, " << BaiBaoKH::size << " bai bao\n";
}
