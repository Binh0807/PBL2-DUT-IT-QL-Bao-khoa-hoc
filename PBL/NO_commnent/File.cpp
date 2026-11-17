#include <stdio.h>
#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "File.h"

namespace {
    static const char* DONG_NGAN_CACH = "----------------------------------------------------------------------\n";

    struct TapTin
    {
        FILE* fp;
        TapTin(const String& tenFile, const char* mode) : fp(fopen(tenFile.c_str(), mode))
        {
            if (!fp) throw LoiNgoaiLe(String("Khong the mo file '") + tenFile + "'");
        }
        ~TapTin()
        {
            if (fp) fclose(fp);
        }
    };

    bool docDongFile(FILE* fp, String& dong)
    {
        int cap = 128;
        int len = 0;
        char* buf = new char[static_cast<size_t>(cap)];
        int ch = 0;
        bool coKyTu = false;
        while ((ch = fgetc(fp)) != -1) {
            coKyTu = true;
            if (ch == '\n') break;
            if (ch == '\r') continue;
            if (len + 1 >= cap) {
                cap *= 2;
                char* moi = new char[static_cast<size_t>(cap)];
                for (int i = 0; i < len; i++) moi[i] = buf[i];
                delete[] buf;
                buf = moi;
            }
            buf[len++] = static_cast<char>(ch);
        }
        buf[len] = '\0';
        dong = buf;
        delete[] buf;
        return coKyTu;
    }

    bool laDongBoQua(const String& dong)
    {
        if (dong.empty() || dong[0] == '#') return true;
        bool toanKyTuKe = true;
        for (int i = 0; i < dong.size(); i++) {
            char c = dong[i];
            if (c != '-' && c != '=' && c != ' ' && c != '\t') {
                toanKyTuKe = false;
                break;
            }
        }
        return toanKyTuKe;
    }

    int tachTruong(const String& dong, String* ds, int maxTruong)
    {
        int soTruong = 0;
        int batDau = 0;
        for (int i = 0; i <= dong.size(); i++) {
            if (i == dong.size() || dong[i] == '|') {
                if (soTruong >= maxTruong) return soTruong + 1;
                ds[soTruong++] = dong.substr(batDau, i - batDau);
                batDau = i + 1;
            }
        }
        return soTruong;
    }

    bool laSoNguyenDuong(const String& s)
    {
        if (s.empty()) return false;
        for (int i = 0; i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') return false;
        }
        return true;
    }

    bool laLienHe(const String& s)
    {
        if (s.empty()) return false;
        if (s.hasChar('@')) return true;
        bool coChuSo = false;
        for (int i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c >= '0' && c <= '9') { coChuSo = true; continue; }
            if (c != '+' && c != '-' && c != ' ' && c != '.' && c != '(' && c != ')') return false;
        }
        return coChuSo;
    }

    int chuyenSo(const String& s, const char* tenTruong)
    {
        if (s.empty()) throw LoiNgoaiLe(String("Truong '") + tenTruong + "' trong file bi rong");
        int i = 0;
        bool am = false;
        if (s[0] == '-') { am = true; i = 1; }
        else if (s[0] == '+') { i = 1; }
        if (i >= s.size()) throw LoiNgoaiLe(String("Gia tri so khong hop le o truong '") + tenTruong + "'");
        int kq = 0;
        for (; i < s.size(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                throw LoiNgoaiLe(String("Gia tri '") + s + "' khong phai so nguyen o truong '" + tenTruong + "'");
            }
            kq = kq * 10 + (s[i] - '0');
        }
        return am ? -kq : kq;
    }

    bool laDongBaiBaoRutGon(const String* tr, int soTr)
    {
        if (soTr < 8) return false;
        if (!laSoNguyenDuong(tr[3]) || !laSoNguyenDuong(tr[4]) ||
            !laSoNguyenDuong(tr[5]) || !laSoNguyenDuong(tr[6])) {
            return false;
        }
        int soTG = chuyenSo(tr[6], "so tac gia");
        return soTG >= 1 && soTr == 7 + soTG;
    }

    void luuBaiBaoTam(BaiBaoKH& bb, bool& dangDocBB, bool boQuaTrung, int& demThem)
    {
        if (!dangDocBB) return;
        if (bb.getSoTacGia() < 1) {
            throw LoiNgoaiLe(String("Bai bao '") + bb.getMaBaiBao() + "' trong file khong co tac gia nao");
        }
        if (BaiBaoKH::timID(bb.getMaBaiBao())) {
            if (boQuaTrung) {
                dangDocBB = false;
                return;
            }
            throw LoiNgoaiLe(String("Ma bai bao '") + bb.getMaBaiBao() + "' trong file da ton tai trong DB");
        }
        BaiBaoKH::addlast(bb);
        demThem++;
        dangDocBB = false;
    }

    bool fileTonTai(const String& tenFile)
    {
        FILE* fp = fopen(tenFile.c_str(), "r");
        if (!fp) return false;
        fclose(fp);
        return true;
    }

    TacGia taoTacGiaTuTruong(const String* tr, int soTr)
    {
        bool daoLienHe = laLienHe(tr[2]) && !laLienHe(tr[3]);
        String donVi = daoLienHe ? tr[3] : tr[2];
        String lienHe = daoLienHe ? tr[2] : tr[3];
        String hocVi = (soTr == 6) ? tr[4] : String("TS");
        String vaiTro = (soTr == 6) ? tr[5] : String("Dong tac gia");
        return TacGia(tr[0], tr[1], lienHe, donVi, hocVi, vaiTro);
    }

    bool themHoacCapNhatTacGia(const TacGia& tg)
    {
        TacGia* cu = TacGia::timID(tg.getMa());
        if (cu) {
            if (!cu->coDonVi() && tg.coDonVi()) cu->setDonVi(tg.getDonVi());
            return false;
        }
        TacGia::addlast(tg);
        return true;
    }

    void ghiMotBaiBao(FILE* fp, const BaiBaoKH& bb)
    {
        TapChi* tc = TapChi::timID(bb.getMaTapChi());
        String tenTC = tc ? tc->getTenTapChi() : String("(chua ro)");
        String loaiTC = tc ? tc->getLoaiTapChi() : String("(chua ro)");
        String nxb = tc ? tc->getNXB() : String("(chua ro)");

        String dong = bb.getMaBaiBao() + "|" + bb.getTenBaiBao() + "|" +
                      bb.getMaTapChi() + "|" + tenTC + "|" + loaiTC + "|" + nxb + "|" +
                      String::fromInt(bb.getSoxuatban()) + "|" +
                      String::fromInt(bb.getTapxuatban()) + "|" +
                      String::fromInt(bb.getNamxuatban()) + "\n";

        for (int i = 0; i < bb.getSoTacGia(); i++) {
            const String& maTG = bb.getMaTacGia(i);
            TacGia* tg = TacGia::timID(maTG);
            if (tg) {
                dong = dong + tg->getMa() + "|" + tg->getTen() + "|" +
                       tg->getDonVi() + "|" + tg->getLienHe() + "|" +
                       tg->getHocVi() + "|" + tg->getVaiTro() + "\n";
            } else {
                dong = dong + maTG + "|(chua ro)||N/A|TS|Dong tac gia\n";
            }
        }
        dong = dong + DONG_NGAN_CACH;
        if (fputs(dong.c_str(), fp) < 0) throw LoiNgoaiLe("Loi khi ghi du lieu ra file");
    }
}

String File::chuanHoaTenFile(const String& tenFile)
{
    if (tenFile.empty()) throw LoiNgoaiLe("Ten file khong duoc de trong");
    int viTriGach = -1;
    for (int i = 0; i < tenFile.size(); i++) {
        if (tenFile[i] == '/' || tenFile[i] == '\\') viTriGach = i;
    }
    String tenGoc = (viTriGach >= 0) ? tenFile.substr(viTriGach + 1, tenFile.size() - viTriGach - 1) : tenFile;
    if (tenGoc.empty()) throw LoiNgoaiLe("Ten file khong hop le");
    if (tenGoc.size() < 4 || !tenGoc.substr(tenGoc.size() - 4, 4).equalsIgnoreCase(".txt")) {
        tenGoc = tenGoc + ".txt";
    }
    return String("records/") + tenGoc;
}

int File::docFileTapChi(const String& tenFile, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "r");
    int dem = 0;
    String dong;
    while (docDongFile(f.fp, dong)) {
        if (laDongBoQua(dong)) continue;
        String tr[64];
        int soTr = tachTruong(dong, tr, 63);
        if (soTr != 4) throw LoiNgoaiLe(String("Dong tap chi sai dinh dang: ") + dong);
        TapChi tc(tr[0], tr[1], tr[2], tr[3]);
        if (TapChi::timID(tc.getMaTapChi())) {
            if (!boQuaTrung) {
                throw LoiNgoaiLe(String("Ma tap chi '") + tc.getMaTapChi() + "' bi trung trong file");
            }
            continue;
        }
        TapChi::addlast(tc);
        dem++;
    }
    return dem;
}

int File::docFileTacGia(const String& tenFile, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "r");
    int dem = 0;
    String dong;
    while (docDongFile(f.fp, dong)) {
        if (laDongBoQua(dong)) continue;
        String tr[64];
        int soTr = tachTruong(dong, tr, 63);
        if (soTr != 6 && soTr != 4) throw LoiNgoaiLe(String("Dong tac gia sai dinh dang: ") + dong);
        TacGia tg = taoTacGiaTuTruong(tr, soTr);
        TacGia* cu = TacGia::timID(tg.getMa());
        if (cu) {
            if (!cu->coDonVi() && tg.coDonVi()) cu->setDonVi(tg.getDonVi());
            if (!boQuaTrung) {
                throw LoiNgoaiLe(String("Ma tac gia '") + tg.getMa() + "' bi trung trong file");
            }
            continue;
        }
        TacGia::addlast(tg);
        dem++;
    }
    return dem;
}

int File::themTuFile(const String& tenFile, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "r");
    int soBBCu = BaiBaoKH::getSize();
    int soTCCu = TapChi::getSize();
    int soTGCu = TacGia::getSize();
    int demThem = 0;
    String dong;
    BaiBaoKH bbHienTai;
    bool dangDocBB = false;
    bool choTacGiaDongSau = false;
    bool daThuNapPhuTro = false;

    try {
        while (docDongFile(f.fp, dong)) {
            if (laDongBoQua(dong)) continue;
            String tr[64];
            int soTr = tachTruong(dong, tr, 63);
            if (laDongBaiBaoRutGon(tr, soTr)) {
                if (!daThuNapPhuTro) {
                    daThuNapPhuTro = true;
                    if (!tenChuan.equalsIgnoreCase("records/tapchi.txt") && fileTonTai("records/tapchi.txt")) {
                        docFileTapChi("records/tapchi.txt", true);
                    }
                    if (!tenChuan.equalsIgnoreCase("records/tacgia.txt") && fileTonTai("records/tacgia.txt")) {
                        docFileTacGia("records/tacgia.txt", true);
                    }
                }
                luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
                int soXB = chuyenSo(tr[3], "so xuat ban");
                int tapXB = chuyenSo(tr[4], "tap xuat ban");
                int namXB = chuyenSo(tr[5], "nam xuat ban");
                int soTG = chuyenSo(tr[6], "so tac gia");

                bbHienTai = BaiBaoKH();
                bbHienTai.setMaBaiBao(tr[0]);
                bbHienTai.setTenBaiBao(tr[1]);
                bbHienTai.setMaTapChi(tr[2]);
                bbHienTai.setSoxuatban(soXB);
                bbHienTai.setTapxuatban(tapXB);
                bbHienTai.setNamxuatban(namXB);
                for (int i = 0; i < soTG; i++) bbHienTai.addMaTacGia(tr[7 + i]);
                dangDocBB = true;
                choTacGiaDongSau = false;
            } else if (soTr == 9 || soTr == 10) {
                luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
                int soXB = chuyenSo(tr[6], "so xuat ban");
                int tapXB = chuyenSo(tr[7], "tap xuat ban");
                int namXB = chuyenSo(tr[8], "nam xuat ban");
                TapChi tc(tr[2], tr[3], tr[4], tr[5]);
                if (!TapChi::timID(tc.getMaTapChi())) TapChi::addlast(tc);

                bbHienTai = BaiBaoKH();
                bbHienTai.setMaBaiBao(tr[0]);
                bbHienTai.setTenBaiBao(tr[1]);
                bbHienTai.setMaTapChi(tc.getMaTapChi());
                bbHienTai.setSoxuatban(soXB);
                bbHienTai.setTapxuatban(tapXB);
                bbHienTai.setNamxuatban(namXB);
                dangDocBB = true;
                choTacGiaDongSau = true;
            } else if (soTr == 6) {
                TacGia tg = taoTacGiaTuTruong(tr, soTr);
                themHoacCapNhatTacGia(tg);
                if (choTacGiaDongSau && dangDocBB) {
                    bbHienTai.addMaTacGia(tg.getMa());
                } else {
                    luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
                }
            } else if (soTr == 4) {
                if (choTacGiaDongSau && dangDocBB) {
                    TacGia tg = taoTacGiaTuTruong(tr, soTr);
                    themHoacCapNhatTacGia(tg);
                    bbHienTai.addMaTacGia(tg.getMa());
                } else {
                    if (laLienHe(tr[2]) || laLienHe(tr[3])) {
                        throw LoiNgoaiLe(String("Dong tac gia khong thuoc bai bao nao: ") + dong);
                    }
                    luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
                    TapChi tc(tr[0], tr[1], tr[2], tr[3]);
                    if (!TapChi::timID(tc.getMaTapChi())) TapChi::addlast(tc);
                }
            } else {
                throw LoiNgoaiLe(String("Dong du lieu sai dinh dang: ") + dong);
            }
        }
        luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
        return demThem;
    } catch (...) {
        while (BaiBaoKH::getSize() > soBBCu) BaiBaoKH::removelast();
        while (TapChi::getSize() > soTCCu) TapChi::removelast();
        while (TacGia::getSize() > soTGCu) TacGia::removelast();
        throw;
    }
}

int File::docFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;

    BaiBaoKH* oldBBHead = BaiBaoKH::head;
    BaiBaoKH* oldBBTail = BaiBaoKH::tail;
    int oldBBSize = BaiBaoKH::size;
    BaiBaoKH::head = nullptr;
    BaiBaoKH::tail = nullptr;
    BaiBaoKH::size = 0;

    TapChi* oldTCHead = TapChi::head;
    TapChi* oldTCTail = TapChi::tail;
    int oldTCSize = TapChi::size;
    TapChi::head = nullptr;
    TapChi::tail = nullptr;
    TapChi::size = 0;

    TacGia* oldTGHead = TacGia::head;
    TacGia* oldTGTail = TacGia::tail;
    int oldTGSize = TacGia::size;
    TacGia::head = nullptr;
    TacGia::tail = nullptr;
    TacGia::size = 0;

    try {
        int dem = themTuFile(tenChuan, false);
        while (oldBBHead) {
            BaiBaoKH* t = oldBBHead;
            oldBBHead = oldBBHead->next;
            delete t;
        }
        while (oldTCHead) {
            TapChi* t = oldTCHead;
            oldTCHead = oldTCHead->next;
            delete t;
        }
        while (oldTGHead) {
            TacGia* t = oldTGHead;
            oldTGHead = oldTGHead->getNext();
            delete t;
        }
        return dem;
    } catch (...) {
        BaiBaoKH::clear();
        TapChi::clear();
        TacGia::clear();
        BaiBaoKH::head = oldBBHead;
        BaiBaoKH::tail = oldBBTail;
        BaiBaoKH::size = oldBBSize;
        TapChi::head = oldTCHead;
        TapChi::tail = oldTCTail;
        TapChi::size = oldTCSize;
        TacGia::head = oldTGHead;
        TacGia::tail = oldTGTail;
        TacGia::size = oldTGSize;
        throw;
    }
}

int File::xuatFileTapChi(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    int dem = 0;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        String dong = tc->toDong() + "\n";
        if (fputs(dong.c_str(), f.fp) < 0) throw LoiNgoaiLe("Loi khi ghi file tap chi");
        dem++;
    }
    return dem;
}

int File::xuatFileTacGia(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    int dem = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        String dong = tg->toDong() + "\n";
        if (fputs(dong.c_str(), f.fp) < 0) throw LoiNgoaiLe("Loi khi ghi file tac gia");
        dem++;
    }
    return dem;
}

int File::xuatFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    if (tenChuan.equalsIgnoreCase("records/tapchi.txt")) return xuatFileTapChi(tenChuan);
    if (tenChuan.equalsIgnoreCase("records/tacgia.txt")) return xuatFileTacGia(tenChuan);

    TapTin f(tenChuan, "w");
    int dem = 0;
    bool xuatTachBang = tenChuan.equalsIgnoreCase("records/baibao.txt");
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        if (xuatTachBang) {
            String dong = p->toDong() + "\n";
            if (fputs(dong.c_str(), f.fp) < 0) throw LoiNgoaiLe("Loi khi ghi du lieu bai bao ra file");
        } else {
            ghiMotBaiBao(f.fp, *p);
        }
        dem++;
    }
    xuatFileTapChi("records/tapchi.txt");
    xuatFileTacGia("records/tacgia.txt");
    return dem;
}

int File::xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    int dem = 0;
    for (int i = 0; i < soLuong; i++) {
        if (ds[i]) {
            ghiMotBaiBao(f.fp, *ds[i]);
            dem++;
        }
    }
    return dem;
}

void File::xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "a");
    ghiMotBaiBao(f.fp, bb);
}
