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

    void ghiMotBaiBao(FILE* fp, const ThucThe& doiTuong)
    {
        String dong = doiTuong.toDong() + "\n" + DONG_NGAN_CACH;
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

int File::themTuFile(const String& tenFile, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "r");
    int demThem = 0;
    String dong;
    BaiBaoKH bbHienTai;
    bool dangDocBB = false;

    while (docDongFile(f.fp, dong)) {
        if (laDongBoQua(dong)) continue;
        String tr[11];
        int soTr = tachTruong(dong, tr, 10);
        if (soTr == 9 || soTr == 10) {
            luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
            int soXB = chuyenSo(tr[6], "so xuat ban");
            int tapXB = chuyenSo(tr[7], "tap xuat ban");
            int namXB = chuyenSo(tr[8], "nam xuat ban");
            TapChi tc(tr[2], tr[3], tr[4], tr[5]);

            bbHienTai = BaiBaoKH();
            bbHienTai.setMaBaiBao(tr[0]);
            bbHienTai.setTenBaiBao(tr[1]);
            bbHienTai.setTapChi(tc);
            bbHienTai.setSoxuatban(soXB);
            bbHienTai.setTapxuatban(tapXB);
            bbHienTai.setNamxuatban(namXB);
            dangDocBB = true;
        } else if (soTr == 6) {
            if (!dangDocBB) {
                throw LoiNgoaiLe(String("Dong tac gia khong thuoc bai bao nao: ") + dong);
            }
            bbHienTai.addTacGia(TacGia(tr[0], tr[1], tr[2], tr[3], tr[4], tr[5]));
        } else if (soTr == 4) {
            if (!dangDocBB) {
                throw LoiNgoaiLe(String("Dong tac gia khong thuoc bai bao nao: ") + dong);
            }
            bbHienTai.addTacGia(TacGia(tr[0], tr[1], tr[2], tr[3], "TS", "Dong tac gia"));
        } else {
            throw LoiNgoaiLe(String("Dong du lieu sai dinh dang: ") + dong);
        }
    }
    luuBaiBaoTam(bbHienTai, dangDocBB, boQuaTrung, demThem);
    return demThem;
}

int File::docFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    BaiBaoKH::clear();
    return themTuFile(tenChuan, false);
}

int File::xuatFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        ghiMotBaiBao(f.fp, *p);
        dem++;
    }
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
