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
            if (layPhanLoai) {
                String hc = p->getHangCore().empty() ? String("Chua ro") : p->getHangCore();
                return String("HOINGHI (") + hc + ")";
            }
            return p->getTenHoiNghi().empty() ? String("(chua ro)") : p->getTenHoiNghi();
        }
        const TapChi* tc = p->getTapChi();
        if (!tc) return String("(chua ro)");
        if (layPhanLoai) {
            return tc->getPhanLoai() + " (" + tc->getLoaiTapChi() + ")";
        }
        return tc->getNXB().empty() ? String("(chua ro)") : tc->getNXB();
    }
}

void ThongKe::inDongThongKe(const String& nhom, int soLuong, int tong)
{
    int nguyen = tong > 0 ? (soLuong * 100) / tong : 0;
    int le = tong > 0 ? ((soLuong * 1000) / tong) % 10 : 0;
    cout << DinhDang::canTrai(nhom, 40)
         << DinhDang::MAU_XANH_LA << DinhDang::canPhai(soLuong, 5) << DinhDang::MAU_RESET
         << "  (" << DinhDang::MAU_VANG << nguyen << "." << le << "%" << DinhDang::MAU_RESET << ")\n";
}

void ThongKe::ThongkeNam()
{
    cout << "\n" << DinhDang::MAU_CYAN << "=== THONG KE THEO NAM XUAT BAN ===" << DinhDang::MAU_RESET << "\n";
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->namxuatban == p->namxuatban) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->namxuatban == p->namxuatban) dem++;
        String nhan = (p->namxuatban > 0) ? String::fromInt(p->namxuatban) : String("(Chua ro nam)");
        inDongThongKe(nhan, dem, BaiBaoKH::size);
    }
    cout << DinhDang::MAU_VANG << "Tong: " << BaiBaoKH::size << " bai bao" << DinhDang::MAU_RESET << "\n";
}

void ThongKe::ThongkeLoai()
{
    cout << "\n" << DinhDang::MAU_CYAN << "=== THONG KE THEO LOAI BAI BAO / TAP CHI ===" << DinhDang::MAU_RESET << "\n";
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

    cout << DinhDang::MAU_XAM << "--- Chi tiet theo phan hang ---" << DinhDang::MAU_RESET << "\n";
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
    cout << DinhDang::MAU_VANG << "Tong: " << BaiBaoKH::size << " bai bao" << DinhDang::MAU_RESET << "\n";
}

void ThongKe::ThongkeNXB()
{
    cout << "\n" << DinhDang::MAU_CYAN << "=== THONG KE THEO NHA XUAT BAN / HOI NGHI ===" << DinhDang::MAU_RESET << "\n";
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
    cout << DinhDang::MAU_VANG << "Tong: " << BaiBaoKH::size << " bai bao" << DinhDang::MAU_RESET << "\n";
}

void ThongKe::ThongkeTacGia()
{
    cout << "\n" << DinhDang::MAU_CYAN << "=== THONG KE SO BAI BAO THEO TAC GIA ===" << DinhDang::MAU_RESET << "\n";
    int soTacGiaCoBB = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        int dem = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
        if (dem == 0) continue;
        soTacGiaCoBB++;
        String nhan = tg->getMaTacGia() + " - " + tg->getHoTen() + " (" + tg->getHocVi() + ") [" +
                      BaiBaoKH::danhSachMaBaiBaoCuaTacGia(tg->getMaTacGia()) + "]";
        inDongThongKe(nhan, dem, BaiBaoKH::size);
    }
    cout << DinhDang::MAU_VANG << "Tong: " << soTacGiaCoBB << "/" << TacGia::getSize() << " tac gia co bai bao, "
         << BaiBaoKH::size << " bai bao" << DinhDang::MAU_RESET << "\n";
}
