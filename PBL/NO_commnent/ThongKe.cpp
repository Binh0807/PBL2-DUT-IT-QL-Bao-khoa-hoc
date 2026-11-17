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
    String layTruongTapChi(const BaiBaoKH* p, bool layPhanLoai)
    {
        if (p->getLoaiBaiBao().equalsIgnoreCase("HOINGHI")) {
            if (layPhanLoai) return String("HOINGHI (") + p->getHangCore() + ")";
            return p->getTenHoiNghi();
        }
        const TapChi* tc = p->getTapChi();
        if (!tc) return String("(chua ro)");
        if (layPhanLoai) {
            return tc->getPhanLoai() + " (" + tc->getLoaiTapChi() + ")";
        }
        return tc->getNXB();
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
    cout << "\n=== THONG KE THEO LOAI BAI BAO / TAP CHI ===\n";
    int demQT = 0, demTN = 0, demHN = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        if (p->getLoaiBaiBao().equalsIgnoreCase("HOINGHI")) {
            demHN++;
        } else {
            const TapChi* tc = p->getTapChi();
            if (tc && tc->getPhanLoai().equalsIgnoreCase("TRONGNUOC")) demTN++;
            else demQT++;
        }
    }
    if (demQT > 0) inDongThongKe("TAP CHI QUOCTE", demQT, BaiBaoKH::size);
    if (demTN > 0) inDongThongKe("TAP CHI TRONGNUOC", demTN, BaiBaoKH::size);
    if (demHN > 0) inDongThongKe("BAI BAO HOI NGHI (HOINGHI)", demHN, BaiBaoKH::size);

    cout << "--- Chi tiet theo phan hang ---\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String loaiP = layTruongTapChi(p, true);
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) dem++;
        inDongThongKe(String("  + ") + loaiP, dem, BaiBaoKH::size);
    }
    cout << "Tong: " << BaiBaoKH::size << " bai bao\n";
}

void ThongKe::ThongkeNXB()
{
    cout << "\n=== THONG KE THEO NHA XUAT BAN / HOI NGHI ===\n";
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
    int soTacGiaCoBB = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        int dem = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
        if (dem == 0) continue;
        soTacGiaCoBB++;
        String nhan = tg->getMaTacGia() + " - " + tg->getHoTen() + " (" + tg->getHocVi() + ") [" +
                      BaiBaoKH::danhSachMaBaiBaoCuaTacGia(tg->getMaTacGia()) + "]";
        inDongThongKe(nhan, dem, BaiBaoKH::size);
    }
    cout << "Tong: " << soTacGiaCoBB << "/" << TacGia::getSize() << " tac gia co bai bao, "
         << BaiBaoKH::size << " bai bao\n";
}
