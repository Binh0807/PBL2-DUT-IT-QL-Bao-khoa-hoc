#include "BaiBaoKH.h"
#include "ThongKe.h"

void ThongKe::inDongThongKe(const String& nhom, int soLuong, int tong)
{
    String ten = nhom.size() > 25 ? nhom.substr(0, 22) + "..." : nhom + String::repeat(' ', 25 - nhom.size());
    String sl = String::fromInt(soLuong);
    if (sl.size() < 5) sl = String::repeat(' ', 5 - sl.size()) + sl;
    int nguyen = tong > 0 ? (soLuong * 100) / tong : 0;
    int le = tong > 0 ? ((soLuong * 1000) / tong) % 10 : 0;
    cout << ten << sl << "  (" << nguyen << "." << le << "%)\n";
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
            if (q->getLoaiTapChi() == p->getLoaiTapChi()) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->getLoaiTapChi() == p->getLoaiTapChi()) dem++;
        inDongThongKe(p->getLoaiTapChi(), dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeNXB()
{
    cout << "\n=== THONG KE THEO NHA XUAT BAN ===\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->getNXB() == p->getNXB()) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->getNXB() == p->getNXB()) dem++;
        inDongThongKe(p->getNXB(), dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}
