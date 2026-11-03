#include <stdio.h>
#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "TapChi.h"
#include "TacGia.h"
#include "BaiBaoKH.h"
#include "DuLieuFile.h"

namespace {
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

    struct MangTacGiaTam
    {
        TacGia* ds;
        MangTacGiaTam(int n) : ds(new TacGia[static_cast<size_t>(n)]) {}
        ~MangTacGiaTam() { delete[] ds; }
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

    void ghiMotBaiBao(FILE* fp, const ThucThe& doiTuong)
    {
        String dong = doiTuong.toDong() + "\n";
        if (fputs(dong.c_str(), fp) < 0) throw LoiNgoaiLe("Loi khi ghi du lieu ra file");
    }
}

int DuLieuFile::themTuFile(const String& tenFile, bool boQuaTrung)
{
    TapTin f(tenFile, "r");
    int demThem = 0;
    String dong;
    while (docDongFile(f.fp, dong)) {
        if (dong.empty() || dong[0] == '#') continue;
        String tr[10];
        if (tachTruong(dong, tr, 10) != 10) {
            throw LoiNgoaiLe(String("Dong bai bao sai dinh dang (can 10 truong): ") + dong);
        }
        int soXB = chuyenSo(tr[6], "so xuat ban");
        int tapXB = chuyenSo(tr[7], "tap xuat ban");
        int namXB = chuyenSo(tr[8], "nam xuat ban");
        int soTG = chuyenSo(tr[9], "so tac gia");
        if (soTG < 1) {
            throw LoiNgoaiLe(String("So tac gia trong file khong hop le: ") + tr[9]);
        }

        TapChi tc(tr[2], tr[3], tr[4], tr[5]);
        MangTacGiaTam dsTG(soTG);
        for (int i = 0; i < soTG; i++) {
            String dongTG;
            while (true) {
                if (!docDongFile(f.fp, dongTG)) {
                    throw LoiNgoaiLe(String("File ket thuc dot ngot khi dang doc tac gia cua bai bao '") + tr[0] + "'");
                }
                if (!dongTG.empty() && dongTG[0] != '#') break;
            }
            String tgTr[4];
            if (tachTruong(dongTG, tgTr, 4) != 4) {
                throw LoiNgoaiLe(String("Dong tac gia sai dinh dang (can 4 truong): ") + dongTG);
            }
            dsTG.ds[i] = TacGia(tgTr[0], tgTr[1], tgTr[2], tgTr[3]);
        }

        BaiBaoKH bb(tr[0], tr[1], tc, soXB, tapXB, namXB, dsTG.ds, soTG);
        if (BaiBaoKH::timID(bb.getMaBaiBao())) {
            if (boQuaTrung) continue;
            throw LoiNgoaiLe(String("Ma bai bao '") + bb.getMaBaiBao() + "' trong file da ton tai trong DB");
        }
        BaiBaoKH::addlast(bb);
        demThem++;
    }
    return demThem;
}

int DuLieuFile::docFile(const String& tenFile)
{
    TapTin kt(tenFile, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    BaiBaoKH::clear();
    return themTuFile(tenFile, false);
}

int DuLieuFile::xuatFile(const String& tenFile)
{
    TapTin f(tenFile, "w");
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        ghiMotBaiBao(f.fp, *p);
        dem++;
    }
    return dem;
}

void DuLieuFile::xuatThemBaiBao(const String& tenFile, const BaiBaoKH& bb)
{
    TapTin f(tenFile, "a");
    ghiMotBaiBao(f.fp, bb);
}
