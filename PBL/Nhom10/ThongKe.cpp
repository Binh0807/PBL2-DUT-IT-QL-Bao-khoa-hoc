#include "String.h"
#include "TienIch.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "ThongKe.h"

namespace {
    const int DO_RONG_TK[4] = { 4, 52, 10, 12 };

    String layTruongTapChi(const BaiBaoKH* p, bool layLoai)
    {
        const TapChi* tc = p->getTapChi();
        if (!tc) return String("(chua ro)");
        if (layLoai) {
            return tc->getLoaiTapChi().empty() ? String("(chua ro)") : tc->getLoaiTapChi();
        }
        return tc->getNXB().empty() ? String("(chua ro)") : tc->getNXB();
    }
}

void ThongKe::inDauBangThongKe(const String& tieuDeBang, const String& tenCotTieuDe)
{
    String line = DinhDang::duongKe(DO_RONG_TK, 4);
    cout << "\n" << DinhDang::MAU_CYAN << tieuDeBang << "\n"
         << line
         << "| " << DinhDang::MAU_VANG << DinhDang::canTrai("STT", DO_RONG_TK[0]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(tenCotTieuDe, DO_RONG_TK[1]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(String("So luong"), DO_RONG_TK[2]) << DinhDang::MAU_CYAN
         << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(String("Phan tram"), DO_RONG_TK[3]) << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;
}

void ThongKe::inDongThongKe(int stt, const String& tieuDe, int soLuong, int tong)
{
    long long phanMuoi = tong > 0 ? (static_cast<long long>(soLuong) * 1000) / tong : 0;
    int nguyen = static_cast<int>(phanMuoi / 10);
    int le = static_cast<int>(phanMuoi % 10);
    String pct = String::fromInt(nguyen) + "." + String::fromInt(le) + "%";

    cout << DinhDang::MAU_CYAN << "| " << DinhDang::MAU_RESET << DinhDang::canPhai(stt, DO_RONG_TK[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_RESET << DinhDang::canTrai(tieuDe, DO_RONG_TK[1])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canPhai(soLuong, DO_RONG_TK[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(pct, DO_RONG_TK[3])
         << DinhDang::MAU_CYAN << " |" << DinhDang::MAU_RESET << "\n";
}

void ThongKe::inChanBangThongKe(const String& nhanTong, int soLuongTong, const String& phanTramTong)
{
    String line = DinhDang::duongKe(DO_RONG_TK, 4);
    cout << DinhDang::MAU_CYAN << line
         << "| " << DinhDang::MAU_RESET << DinhDang::canTrai("", DO_RONG_TK[0])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canTrai(nhanTong, DO_RONG_TK[1])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_XANH_LA << DinhDang::canPhai(soLuongTong, DO_RONG_TK[2])
         << DinhDang::MAU_CYAN << " | " << DinhDang::MAU_VANG << DinhDang::canPhai(phanTramTong, DO_RONG_TK[3])
         << DinhDang::MAU_CYAN << " |\n"
         << line << DinhDang::MAU_RESET;
}

void ThongKe::ThongkeNam()
{
    if (BaiBaoKH::isEmpty()) {
        DinhDang::inCanhBao("Danh sach bai bao rong, khong co du lieu de thong ke!");
        return;
    }
    inDauBangThongKe("=== BANG THONG KE BAI BAO THEO NAM XUAT BAN ===", "Tieu de (Nam xuat ban)");
    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (q->namxuatban == p->namxuatban) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (q->namxuatban == p->namxuatban) dem++;
        String nhan = (p->namxuatban > 0) ? (String("Nam ") + String::fromInt(p->namxuatban)) : String("(Chua ro nam)");
        inDongThongKe(++stt, nhan, dem, BaiBaoKH::size);
    }
    inChanBangThongKe("TONG CONG", BaiBaoKH::size, "100.0%");
}

void ThongKe::ThongkeLoai()
{
    if (BaiBaoKH::isEmpty()) {
        DinhDang::inCanhBao("Danh sach bai bao rong, khong co du lieu de thong ke!");
        return;
    }
    inDauBangThongKe("=== BANG THONG KE THEO LOAI TAP CHI ===", "Tieu de (Loai tap chi)");
    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String loaiP = layTruongTapChi(p, true);
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (layTruongTapChi(q, true) == loaiP) dem++;
        inDongThongKe(++stt, loaiP, dem, BaiBaoKH::size);
    }
    inChanBangThongKe("TONG CONG", BaiBaoKH::size, "100.0%");
}

void ThongKe::ThongkeNXB()
{
    if (BaiBaoKH::isEmpty()) {
        DinhDang::inCanhBao("Danh sach bai bao rong, khong co du lieu de thong ke!");
        return;
    }
    inDauBangThongKe("=== BANG THONG KE THEO NHA XUAT BAN ===", "Tieu de (Nha xuat ban)");
    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::head; p; p = p->next) {
        String nxbP = layTruongTapChi(p, false);
        bool daDem = false;
        for (BaiBaoKH* q = BaiBaoKH::head; q != p; q = q->next)
            if (layTruongTapChi(q, false) == nxbP) { daDem = true; break; }
        if (daDem) continue;
        int dem = 0;
        for (BaiBaoKH* q = p; q; q = q->next)
            if (layTruongTapChi(q, false) == nxbP) dem++;
        inDongThongKe(++stt, nxbP, dem, BaiBaoKH::size);
    }
    inChanBangThongKe("TONG CONG", BaiBaoKH::size, "100.0%");
}

void ThongKe::ThongkeTacGia()
{
    if (BaiBaoKH::isEmpty() || TacGia::isEmpty()) {
        DinhDang::inCanhBao("Chua du du lieu bai bao / tac gia de thong ke!");
        return;
    }
    inDauBangThongKe("=== BANG THONG KE SO BAI BAO THEO TAC GIA ===", "Tieu de (Tac gia & Ma BB tham gia)");
    int stt = 0;
    int soTacGiaCoBB = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        int dem = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
        if (dem == 0) continue;
        soTacGiaCoBB++;
        String nhan = tg->getMaTacGia() + " - " + tg->getHoTen() + " (" + tg->getHocVi() + ") [" +
                      BaiBaoKH::danhSachMaBaiBaoCuaTacGia(tg->getMaTacGia()) + "]";
        inDongThongKe(++stt, nhan, dem, BaiBaoKH::size);
    }
    String tongNhan = String("TONG CONG (") + String::fromInt(soTacGiaCoBB) + "/" +
                      String::fromInt(TacGia::getSize()) + " tac gia co BB)";
    inChanBangThongKe(tongNhan, BaiBaoKH::size, "100.0%");
    cout << DinhDang::MAU_XAM
         << "* Ghi chu: Phan tram tinh theo ty le bai bao tac gia tham gia tren tong so "
         << BaiBaoKH::size << " bai bao.\n" << DinhDang::MAU_RESET;
}
