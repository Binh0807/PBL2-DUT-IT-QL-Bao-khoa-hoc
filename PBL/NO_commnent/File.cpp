#include <stdio.h>
#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"
#include "DinhDang.h"
#include "ThucThe.h"
#include "Nguoi.h"
#include "TacGia.h"
#include "TapChi.h"
#include "BaiBaoKH.h"
#include "File.h"

namespace {
    static const char* DONG_NGAN_CACH = "---\n";
    static const char* DONG_KET_PHAN  = "====\n";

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

    void ghiChuoi(FILE* fp, const String& s)
    {
        if (fputs(s.c_str(), fp) < 0) throw LoiNgoaiLe("Loi khi ghi du lieu ra file");
    }

    bool laDongPhanCach(const String& s)
    {
        if (s.empty()) return false;
        for (int i = 0; i < s.size(); i++) {
            if (s[i] != '-' && s[i] != '=' && s[i] != ' ' && s[i] != '\t') return false;
        }
        return true;
    }

    bool tachKeyValue(const String& dong, String& key, String& val)
    {
        int pos = -1;
        for (int i = 0; i < dong.size(); i++) {
            if (dong[i] == '|') return false;
            if (dong[i] == ':') { pos = i; break; }
        }
        if (pos <= 0) return false;
        key = dong.substr(0, pos).trim();
        val = dong.substr(pos + 1, dong.size() - pos - 1).trim();
        return !key.empty();
    }

    int tachTruongPipe(const String& dong, String* ds, int maxTruong)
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
        String t = s.trim();
        if (t.empty()) throw LoiNgoaiLe(String("Truong '") + tenTruong + "' trong file bi rong");
        int i = 0;
        bool am = false;
        if (t[0] == '-') { am = true; i = 1; }
        else if (t[0] == '+') { i = 1; }
        if (i >= t.size()) throw LoiNgoaiLe(String("Gia tri so khong hop le o truong '") + tenTruong + "'");
        int kq = 0;
        for (; i < t.size(); i++) {
            if (t[i] < '0' || t[i] > '9') {
                throw LoiNgoaiLe(String("Gia tri '") + t + "' khong phai so nguyen o truong '" + tenTruong + "'");
            }
            kq = kq * 10 + (t[i] - '0');
        }
        return am ? -kq : kq;
    }

    struct BoDemTacGia
    {
        bool dangNhap;
        String ma, hoTen, hocVi, linhVuc, donVi, email, sdt, diaChi;

        BoDemTacGia() { reset(); }
        void reset()
        {
            dangNhap = false;
            ma = hoTen = hocVi = linhVuc = donVi = email = sdt = diaChi = "";
        }

        void luu(bool boQuaTrung, int& dem)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            if (TacGia::timID(ma)) {
                if (boQuaTrung) { reset(); return; }
                throw LoiNgoaiLe(String("Ma tac gia '") + ma + "' bi trung trong file");
            }
            if (hocVi.empty()) hocVi = "TS";
            if (linhVuc.empty()) linhVuc = "Khoa hoc may tinh";
            TacGia tg(ma, hoTen, donVi, email, sdt, diaChi, hocVi, linhVuc);
            TacGia::addLast(tg);
            dem++;
            reset();
        }
    };

    struct BoDemTapChi
    {
        bool dangNhap;
        String ma, phanLoai, ten, nxb, chiMuc, quartile, impactFactor, issn, diemHDGS, nganh;

        BoDemTapChi() { reset(); }
        void reset()
        {
            dangNhap = false;
            ma = phanLoai = ten = nxb = chiMuc = quartile = impactFactor = issn = diemHDGS = nganh = "";
        }

        void luu(bool boQuaTrung, int& dem)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            if (TapChi::timID(ma)) {
                if (boQuaTrung) { reset(); return; }
                throw LoiNgoaiLe(String("Ma tap chi '") + ma + "' bi trung trong file");
            }
            if (phanLoai.equalsIgnoreCase("TRONGNUOC")) {
                if (issn.empty()) issn = "N/A";
                if (diemHDGS.empty()) diemHDGS = "0.5";
                if (nganh.empty()) nganh = "Cong nghe thong tin";
                TapChiTrongNuoc tc(ma, ten, nxb, issn, diemHDGS, nganh);
                TapChi::addLast(tc);
            } else {
                if (chiMuc.empty()) chiMuc = "ISI";
                if (quartile.empty()) quartile = "Q1";
                if (impactFactor.empty()) impactFactor = "N/A";
                TapChiQuocTe tc(ma, ten, nxb, chiMuc, quartile, impactFactor);
                TapChi::addLast(tc);
            }
            dem++;
            reset();
        }
    };

    struct BoDemBaiBao
    {
        bool dangNhap;
        String ma, loaiBB, ten, maTC, soStr, tapStr, namStr;
        String tenHoiNghi, diaDiem, hangCore;
        String dsMaTG[64];
        String dsVaiTro[64];
        int soTG;

        BoDemBaiBao() { reset(); }
        void reset()
        {
            dangNhap = false;
            ma = loaiBB = ten = maTC = soStr = tapStr = namStr = "";
            tenHoiNghi = diaDiem = hangCore = "";
            soTG = 0;
        }

        void themChuoiTacGia(const String& chuoi)
        {
            int batDau = 0;
            for (int i = 0; i <= chuoi.size(); i++) {
                if (i == chuoi.size() || chuoi[i] == ',') {
                    String muc = chuoi.substr(batDau, i - batDau).trim();
                    batDau = i + 1;
                    if (muc.empty() || soTG >= 64) continue;

                    int ngoacMo = -1, ngoacDong = -1, haiCham = -1;
                    for (int j = 0; j < muc.size(); j++) {
                        if (muc[j] == '(' && ngoacMo < 0) ngoacMo = j;
                        if (muc[j] == ')') ngoacDong = j;
                        if (muc[j] == ':' && haiCham < 0) haiCham = j;
                    }
                    if (ngoacMo > 0 && ngoacDong > ngoacMo) {
                        dsMaTG[soTG] = muc.substr(0, ngoacMo).trim();
                        dsVaiTro[soTG] = muc.substr(ngoacMo + 1, ngoacDong - ngoacMo - 1).trim();
                    } else if (haiCham > 0) {
                        dsMaTG[soTG] = muc.substr(0, haiCham).trim();
                        dsVaiTro[soTG] = muc.substr(haiCham + 1, muc.size() - haiCham - 1).trim();
                    } else {
                        dsMaTG[soTG] = muc;
                        dsVaiTro[soTG] = "Dong tac gia";
                    }
                    if (!dsMaTG[soTG].empty()) soTG++;
                }
            }
        }

        void luu(bool boQuaTrung, int& dem)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            if (BaiBaoKH::timID(ma)) {
                if (boQuaTrung) { reset(); return; }
                throw LoiNgoaiLe(String("Ma bai bao '") + ma + "' bi trung trong file");
            }
            for (int i = 0; i < soTG; i++) {
                if (!TacGia::timID(dsMaTG[i])) {
                    throw LoiNgoaiLe(String("Bai bao '") + ma + "' tham chieu Ma tac gia '" + dsMaTG[i] + "' chua co trong danh sach TacGia");
                }
            }
            int namXB = chuyenSo(namStr, "nam xuat ban");
            bool laHoiNghi = loaiBB.equalsIgnoreCase("HOINGHI") || (!tenHoiNghi.empty() && maTC.empty());
            if (laHoiNghi) {
                if (tenHoiNghi.empty()) tenHoiNghi = "Hoi nghi Khoa hoc";
                if (diaDiem.empty()) diaDiem = "N/A";
                if (hangCore.empty()) hangCore = "CORE A";
                BaiBaoHoiNghi bb(ma, ten, namXB, tenHoiNghi, diaDiem, hangCore, dsMaTG, dsVaiTro, soTG);
                BaiBaoKH::addlast(bb);
            } else {
                if (!TapChi::timID(maTC)) {
                    throw LoiNgoaiLe(String("Bai bao '") + ma + "' tham chieu Ma tap chi '" + maTC + "' chua co trong danh sach TapChi");
                }
                int soXB = chuyenSo(soStr, "so xuat ban");
                int tapXB = chuyenSo(tapStr, "tap xuat ban");
                BaiBaoTapChi bb(ma, ten, maTC, soXB, tapXB, namXB, dsMaTG, dsVaiTro, soTG);
                BaiBaoKH::addlast(bb);
            }
            dem++;
            reset();
        }
    };

    void napDongPipeCu(const String* tr, int soTr, BaiBaoTapChi& bbPipe, bool& dangDocPipe,
                       bool boQuaTrung, int& demBB)
    {
        if (soTr == 9 || soTr == 10) {
            if (dangDocPipe) {
                if (!BaiBaoKH::timID(bbPipe.getMaBaiBao())) {
                    BaiBaoKH::addlast(bbPipe);
                    demBB++;
                } else if (!boQuaTrung) {
                    throw LoiNgoaiLe(String("Ma bai bao '") + bbPipe.getMaBaiBao() + "' da ton tai");
                }
                dangDocPipe = false;
            }
            String maTC = tr[2].trim();
            if (!TapChi::timID(maTC)) {
                String loaiTC = tr[4].trim();
                int gach = -1;
                for (int i = 0; i < loaiTC.size(); i++) if (loaiTC[i] == '-') { gach = i; break; }
                String chiMuc = gach > 0 ? loaiTC.substr(0, gach) : loaiTC;
                String quartile = (gach >= 0 && gach + 1 < loaiTC.size()) ? loaiTC.substr(gach + 1, loaiTC.size() - gach - 1) : String("Q1");
                TapChiQuocTe tc(maTC, tr[3].trim(), tr[5].trim(), chiMuc, quartile, "N/A");
                TapChi::addLast(tc);
            }
            int soXB = chuyenSo(tr[6], "so xuat ban");
            int tapXB = chuyenSo(tr[7], "tap xuat ban");
            int namXB = chuyenSo(tr[8], "nam xuat ban");
            bbPipe = BaiBaoTapChi();
            bbPipe.setMaBaiBao(tr[0].trim());
            bbPipe.setTenBaiBao(tr[1].trim());
            bbPipe.setMaTapChi(maTC);
            bbPipe.setSoxuatban(soXB);
            bbPipe.setTapxuatban(tapXB);
            bbPipe.setNamxuatban(namXB);
            dangDocPipe = true;
        } else if (soTr == 6 || soTr == 4) {
            if (!dangDocPipe) throw LoiNgoaiLe("Dong tac gia khong thuoc bai bao nao");
            String maTG = tr[0].trim();
            String hocVi = (soTr == 6 && !tr[4].trim().empty()) ? tr[4].trim() : String("TS");
            String vaiTro = (soTr == 6 && !tr[5].trim().empty()) ? tr[5].trim() : String("Dong tac gia");
            if (!TacGia::timID(maTG)) {
                String tr2 = tr[2].trim();
                String tr3 = tr[3].trim();
                String email = "", sdt = "", diaChi = "", donVi = "";
                if (tr3.hasChar('@')) { donVi = tr2; email = tr3; }
                else if (tr2.hasChar('@')) { email = tr2; donVi = tr3; }
                else if (Nguoi::laSDTHopLe(tr3)) { donVi = tr2; sdt = tr3; }
                else { donVi = tr2; diaChi = tr3; }
                TacGia tg(maTG, tr[1].trim(), donVi, email, sdt, diaChi, hocVi, "Khoa hoc may tinh");
                TacGia::addLast(tg);
            }
            bbPipe.themTacGia(maTG, vaiTro);
        }
    }

    int docNoiDungFile(const String& tenFile, const String& phanMacDinh, bool boQuaTrung, bool chiDemBB)
    {
        TapTin f(tenFile, "r");
        String phan = phanMacDinh;
        BoDemTacGia tgTam;
        BoDemTapChi tcTam;
        BoDemBaiBao bbTam;
        BaiBaoTapChi bbPipe;
        bool dangDocPipe = false;
        int demTG = 0, demTC = 0, demBB = 0;

        String dong;
        while (docDongFile(f.fp, dong)) {
            String s = dong.trim();
            if (s.empty()) continue;

            if (s[0] == '#') {
                tgTam.luu(boQuaTrung, demTG);
                tcTam.luu(boQuaTrung, demTC);
                bbTam.luu(boQuaTrung, demBB);
                if (s.containsIgnoreCase("TACGIA")) phan = "tacgia";
                else if (s.containsIgnoreCase("TAPCHI")) phan = "tapchi";
                else if (s.containsIgnoreCase("BAIBAO")) phan = "baibao";
                continue;
            }

            if (laDongPhanCach(s)) {
                tgTam.luu(boQuaTrung, demTG);
                tcTam.luu(boQuaTrung, demTC);
                bbTam.luu(boQuaTrung, demBB);
                continue;
            }

            String key, val;
            if (tachKeyValue(s, key, val)) {
                if (phan == "tacgia" || (phan.empty() && key.equalsIgnoreCase("Ma tac gia"))) {
                    phan = "tacgia";
                    if (key.equalsIgnoreCase("Ma tac gia") || key.equalsIgnoreCase("Ma TG") || key.equalsIgnoreCase("Ma")) {
                        if (tgTam.dangNhap) tgTam.luu(boQuaTrung, demTG);
                        tgTam.dangNhap = true;
                        tgTam.ma = val;
                    } else if (key.equalsIgnoreCase("Ho ten") || key.equalsIgnoreCase("Ten tac gia")) {
                        tgTam.hoTen = val;
                    } else if (key.equalsIgnoreCase("Hoc vi")) {
                        tgTam.hocVi = val;
                    } else if (key.equalsIgnoreCase("Linh vuc") || key.equalsIgnoreCase("Chuyen nganh")) {
                        tgTam.linhVuc = val;
                    } else if (key.equalsIgnoreCase("Don vi") || key.equalsIgnoreCase("Don vi cong tac")) {
                        tgTam.donVi = val;
                    } else if (key.equalsIgnoreCase("Email")) {
                        tgTam.email = val;
                    } else if (key.equalsIgnoreCase("SDT") || key.equalsIgnoreCase("So dien thoai")) {
                        tgTam.sdt = val;
                    } else if (key.equalsIgnoreCase("Dia chi")) {
                        tgTam.diaChi = val;
                    }
                } else if (phan == "tapchi" || (phan.empty() && key.equalsIgnoreCase("Ma tap chi"))) {
                    phan = "tapchi";
                    if (key.equalsIgnoreCase("Ma tap chi") || key.equalsIgnoreCase("Ma TC")) {
                        if (tcTam.dangNhap) tcTam.luu(boQuaTrung, demTC);
                        tcTam.dangNhap = true;
                        tcTam.ma = val;
                    } else if (key.equalsIgnoreCase("Phan loai") || key.equalsIgnoreCase("Loai hinh")) {
                        tcTam.phanLoai = val;
                    } else if (key.equalsIgnoreCase("Ten tap chi")) {
                        tcTam.ten = val;
                    } else if (key.equalsIgnoreCase("Nha xuat ban") || key.equalsIgnoreCase("NXB")) {
                        tcTam.nxb = val;
                    } else if (key.equalsIgnoreCase("Chi muc")) {
                        tcTam.chiMuc = val;
                    } else if (key.equalsIgnoreCase("Quartile")) {
                        tcTam.quartile = val;
                    } else if (key.equalsIgnoreCase("Impact Factor") || key.equalsIgnoreCase("IF")) {
                        tcTam.impactFactor = val;
                    } else if (key.equalsIgnoreCase("ISSN")) {
                        tcTam.issn = val;
                    } else if (key.equalsIgnoreCase("Diem HDGS") || key.equalsIgnoreCase("Diem HDGSNN")) {
                        tcTam.diemHDGS = val;
                    } else if (key.equalsIgnoreCase("Nganh") || key.equalsIgnoreCase("Nganh xet duyet")) {
                        tcTam.nganh = val;
                    }
                } else if (phan == "baibao" || (phan.empty() && key.equalsIgnoreCase("Ma bai bao"))) {
                    phan = "baibao";
                    if (key.equalsIgnoreCase("Ma bai bao") || key.equalsIgnoreCase("Ma BB")) {
                        if (bbTam.dangNhap) bbTam.luu(boQuaTrung, demBB);
                        bbTam.dangNhap = true;
                        bbTam.ma = val;
                    } else if (key.equalsIgnoreCase("Loai bai bao") || key.equalsIgnoreCase("Loai BB")) {
                        bbTam.loaiBB = val;
                    } else if (key.equalsIgnoreCase("Ten bai bao")) {
                        bbTam.ten = val;
                    } else if (key.equalsIgnoreCase("Ma tap chi") || key.equalsIgnoreCase("Ma TC")) {
                        bbTam.maTC = val;
                    } else if (key.equalsIgnoreCase("So xuat ban")) {
                        bbTam.soStr = val;
                    } else if (key.equalsIgnoreCase("Tap xuat ban")) {
                        bbTam.tapStr = val;
                    } else if (key.equalsIgnoreCase("Ten hoi nghi")) {
                        bbTam.tenHoiNghi = val;
                    } else if (key.equalsIgnoreCase("Dia diem") || key.equalsIgnoreCase("Dia diem to chuc")) {
                        bbTam.diaDiem = val;
                    } else if (key.equalsIgnoreCase("Hang hoi nghi") || key.equalsIgnoreCase("Hang CORE")) {
                        bbTam.hangCore = val;
                    } else if (key.equalsIgnoreCase("Nam xuat ban")) {
                        bbTam.namStr = val;
                    } else if (key.equalsIgnoreCase("Tac gia")) {
                        bbTam.themChuoiTacGia(val);
                    }
                } else {
                    throw LoiNgoaiLe(String("Dong khong xac dinh duoc phan du lieu: ") + s);
                }
                continue;
            }

            String tr[11];
            int soTr = tachTruongPipe(s, tr, 10);
            if (soTr == 9 || soTr == 10 || soTr == 6 || soTr == 4) {
                napDongPipeCu(tr, soTr, bbPipe, dangDocPipe, boQuaTrung, demBB);
            } else {
                throw LoiNgoaiLe(String("Dong du lieu sai dinh dang: ") + s);
            }
        }

        tgTam.luu(boQuaTrung, demTG);
        tcTam.luu(boQuaTrung, demTC);
        bbTam.luu(boQuaTrung, demBB);
        if (dangDocPipe) {
            if (!BaiBaoKH::timID(bbPipe.getMaBaiBao())) {
                BaiBaoKH::addlast(bbPipe);
                demBB++;
            } else if (!boQuaTrung) {
                throw LoiNgoaiLe(String("Ma bai bao '") + bbPipe.getMaBaiBao() + "' da ton tai");
            }
        }

        if (chiDemBB) return demBB;
        if (phanMacDinh == "tacgia") return demTG;
        if (phanMacDinh == "tapchi") return demTC;
        return demBB;
    }

    void ghiMotThucThe(FILE* fp, const ThucThe& doiTuong)
    {
        String khoi = doiTuong.toDong() + "\n" + DONG_NGAN_CACH;
        ghiChuoi(fp, khoi);
    }
}

String File::chuanHoaTenFile(const String& tenFile)
{
    if (tenFile.empty()) throw LoiNgoaiLe("Ten file khong duoc de trong");
    String s = tenFile.trim();
    while (s.size() >= 8 && (s.substr(0, 8).equalsIgnoreCase("records/") || s.substr(0, 8).equalsIgnoreCase("records\\"))) {
        s = s.substr(8, s.size() - 8).trim();
    }
    if (s.empty()) throw LoiNgoaiLe("Ten file khong hop le");
    if (s.size() < 4 || !s.substr(s.size() - 4, 4).equalsIgnoreCase(".txt")) {
        s = s + ".txt";
    }
    return String("records/") + s;
}

int File::docTacGiaTuFile(const String& tenFile, bool thayThe, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) TacGia::clear();
    return docNoiDungFile(tenChuan, "tacgia", boQuaTrung, false);
}

int File::docTapChiTuFile(const String& tenFile, bool thayThe, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) TapChi::clear();
    return docNoiDungFile(tenChuan, "tapchi", boQuaTrung, false);
}

int File::docBaiBaoTuFile(const String& tenFile, bool thayThe, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) BaiBaoKH::clear();
    return docNoiDungFile(tenChuan, "baibao", boQuaTrung, true);
}

int File::docHeThong(const String& fileTG, const String& fileTC, const String& fileBB)
{
    String cTG = chuanHoaTenFile(fileTG);
    String cTC = chuanHoaTenFile(fileTC);
    String cBB = chuanHoaTenFile(fileBB);
    { TapTin f1(cTG, "r"); }
    { TapTin f2(cTC, "r"); }
    { TapTin f3(cBB, "r"); }

    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();

    docNoiDungFile(cTG, "tacgia", false, false);
    docNoiDungFile(cTC, "tapchi", false, false);
    return docNoiDungFile(cBB, "baibao", false, true);
}

int File::xuatTacGia(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "#TACGIA\n");
    int dem = 0;
    for (TacGia* p = TacGia::getHead(); p; p = p->getNext()) {
        ghiMotThucThe(f.fp, *p);
        dem++;
    }
    ghiChuoi(f.fp, DONG_KET_PHAN);
    return dem;
}

int File::xuatTapChi(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "#TAPCHI\n");
    int dem = 0;
    for (TapChi* p = TapChi::getHead(); p; p = p->getNext()) {
        ghiMotThucThe(f.fp, *p);
        dem++;
    }
    ghiChuoi(f.fp, DONG_KET_PHAN);
    return dem;
}

int File::xuatBaiBao(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "#BAIBAO\n");
    int dem = 0;
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        ghiMotThucThe(f.fp, *p);
        dem++;
    }
    ghiChuoi(f.fp, DONG_KET_PHAN);
    return dem;
}

int File::xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB)
{
    xuatTacGia(fileTG);
    xuatTapChi(fileTC);
    return xuatBaiBao(fileBB);
}

int File::themTuFile(const String& tenFile, bool boQuaTrung)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    return docNoiDungFile(tenChuan, "", boQuaTrung, true);
}

int File::docFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    { TapTin kt(tenChuan, "r"); }
    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();
    return docNoiDungFile(tenChuan, "", false, true);
}

int File::xuatFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "#TACGIA\n");
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        ghiMotThucThe(f.fp, *tg);
    }
    ghiChuoi(f.fp, String(DONG_KET_PHAN) + "\n#TAPCHI\n");
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        ghiMotThucThe(f.fp, *tc);
    }
    ghiChuoi(f.fp, String(DONG_KET_PHAN) + "\n#BAIBAO\n");
    int dem = 0;
    for (BaiBaoKH* bb = BaiBaoKH::getHead(); bb; bb = bb->getNext()) {
        ghiMotThucThe(f.fp, *bb);
        dem++;
    }
    ghiChuoi(f.fp, DONG_KET_PHAN);
    return dem;
}

int File::xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");

    ghiChuoi(f.fp, "#TACGIA\n");
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        bool duocDung = false;
        for (int i = 0; i < soLuong && !duocDung; i++) {
            if (ds[i] && ds[i]->coTacGia(tg->getMaTacGia())) duocDung = true;
        }
        if (duocDung) ghiMotThucThe(f.fp, *tg);
    }
    ghiChuoi(f.fp, String(DONG_KET_PHAN) + "\n#TAPCHI\n");

    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        bool duocDung = false;
        for (int i = 0; i < soLuong && !duocDung; i++) {
            if (ds[i] && ds[i]->getMaTapChi().equalsIgnoreCase(tc->getMaTapChi())) duocDung = true;
        }
        if (duocDung) ghiMotThucThe(f.fp, *tc);
    }
    ghiChuoi(f.fp, String(DONG_KET_PHAN) + "\n#BAIBAO\n");

    int dem = 0;
    for (int i = 0; i < soLuong; i++) {
        if (ds[i]) {
            ghiMotThucThe(f.fp, *ds[i]);
            dem++;
        }
    }
    ghiChuoi(f.fp, DONG_KET_PHAN);
    return dem;
}

void File::xuatBaoCaoTacGia(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, "                    BAO CAO THONG KE DANH MUC TAC GIA\n");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, String("Tong so tac gia trong he thong: ") + String::fromInt(TacGia::getSize()) + "\n\n");

    int stt = 0;
    for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
        ++stt;
        int soBB = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
        String dsBB = BaiBaoKH::danhSachMaBaiBaoCuaTacGia(tg->getMaTacGia());
        if (dsBB.empty()) dsBB = "(chua co)";
        String dong = String::fromInt(stt) + ". [" + tg->getMaTacGia() + "] " + tg->getHoTen() +
                      " (" + tg->getHocVi() + " - " + tg->getLinhVuc() + ")\n" +
                      "   Don vi : " + (tg->coDonVi() ? tg->getDonVi() : String("(chua cap nhat)")) + "\n" +
                      "   Lien he: " + tg->getLienHeTomTat() + "\n" +
                      "   So bai bao da viet: " + String::fromInt(soBB) + " | Danh sach Ma BB: " + dsBB + "\n" +
                      "--------------------------------------------------------------------------------\n";
        ghiChuoi(f.fp, dong);
    }
}

void File::xuatBaoCaoTapChi(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, "                    BAO CAO THONG KE DANH MUC TAP CHI\n");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, String("Tong so tap chi trong he thong: ") + String::fromInt(TapChi::getSize()) + "\n\n");

    int stt = 0;
    for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
        ++stt;
        int soBB = BaiBaoKH::demBaiBaoCuaTapChi(tc->getMaTapChi());
        String dsBB = BaiBaoKH::danhSachMaBaiBaoCuaTapChi(tc->getMaTapChi());
        if (dsBB.empty()) dsBB = "(chua co)";
        String dong = String::fromInt(stt) + ". [" + tc->getMaTapChi() + "] " + tc->getTenTapChi() +
                      " (" + tc->getPhanLoai() + ")\n" +
                      "   Nha xuat ban : " + tc->getNXB() + "\n" +
                      "   Thong tin    : " + tc->getThongTinDacThu() + "\n" +
                      "   So bai bao   : " + String::fromInt(soBB) + " | Danh sach Ma BB: " + dsBB + "\n" +
                      "--------------------------------------------------------------------------------\n";
        ghiChuoi(f.fp, dong);
    }
}

void File::xuatBaoCaoBaiBao(const String& tenFile)
{
    String tenChuan = chuanHoaTenFile(tenFile);
    TapTin f(tenChuan, "w");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, "                  BAO CAO THONG KE BAI BAO KHOA HOC\n");
    ghiChuoi(f.fp, "================================================================================\n");
    ghiChuoi(f.fp, String("Tong so bai bao trong he thong: ") + String::fromInt(BaiBaoKH::getSize()) + "\n\n");

    int stt = 0;
    for (BaiBaoKH* bb = BaiBaoKH::getHead(); bb; bb = bb->getNext()) {
        ++stt;
        String dong = String::fromInt(stt) + ". [" + bb->getMaBaiBao() + "] (" + bb->getLoaiBaiBao() + ") " + bb->getTenBaiBao() + "\n" +
                      "   Noi cong bo : " + bb->getNoiCongBoTomTat() + " | Nam: " + String::fromInt(bb->getNamxuatban()) + "\n" +
                      "   Tac gia     : " + bb->getDanhSachMaTacGia() + " (" + bb->getDanhSachTenTacGia() + ")\n" +
                      "--------------------------------------------------------------------------------\n";
        ghiChuoi(f.fp, dong);
    }
}

void File::xuatTatCaBaoCao()
{
    xuatBaoCaoTacGia();
    xuatBaoCaoTapChi();
    xuatBaoCaoBaiBao();
}
