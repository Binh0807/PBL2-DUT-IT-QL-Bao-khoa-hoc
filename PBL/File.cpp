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

    // Sao luu file hien co sang <tenFile>.bak truoc khi ghi de de tranh mat du lieu neu gap loi
    bool taoFileDuPhong(const String& tenFile)
    {
        FILE* src = fopen(tenFile.c_str(), "rb");
        if (!src) return false;
        String tenBak = tenFile + ".bak";
        FILE* dst = fopen(tenBak.c_str(), "wb");
        if (!dst) {
            fclose(src);
            throw LoiNgoaiLe(String("Khong the tao file du phong '") + tenBak + "'");
        }
        char buf[4096];
        size_t n = 0;
        bool loi = false;
        while ((n = fread(buf, 1, sizeof(buf), src)) > 0) {
            if (fwrite(buf, 1, n, dst) != n) {
                loi = true;
                break;
            }
        }
        if (ferror(src)) loi = true;
        fclose(src);
        if (fclose(dst) != 0) loi = true;
        if (loi) {
            throw LoiNgoaiLe(String("Loi khi sao luu du lieu ra '") + tenBak + "'");
        }
        return true;
    }

    // Ghi file an toan qua file tam (.tmp) ket hop sao luu (.bak) truoc khi thay the file goc
    struct TapTinGhiAnToan
    {
        String tenDich;
        String tenTam;
        FILE* fp;
        bool daLuu;

        TapTinGhiAnToan(const String& tenFile, bool taoBak)
            : tenDich(tenFile), tenTam(tenFile + ".tmp"), fp(nullptr), daLuu(false)
        {
            if (taoBak) taoFileDuPhong(tenDich);
            fp = fopen(tenTam.c_str(), "w");
            if (!fp) throw LoiNgoaiLe(String("Khong the mo file tam '") + tenTam + "'");
        }

        void hoanTat()
        {
            if (!fp) return;
            bool loi = (fflush(fp) != 0) || (ferror(fp) != 0);
            if (fclose(fp) != 0) loi = true;
            fp = nullptr;
            if (loi) {
                remove(tenTam.c_str());
                throw LoiNgoaiLe(String("Loi ghi du lieu vao file '") + tenDich + "'");
            }
            FILE* kt = fopen(tenDich.c_str(), "rb");
            if (kt) {
                fclose(kt);
                if (remove(tenDich.c_str()) != 0) {
                    remove(tenTam.c_str());
                    throw LoiNgoaiLe(String("Khong the cap nhat file '") + tenDich + "'");
                }
            }
            if (rename(tenTam.c_str(), tenDich.c_str()) != 0) {
                throw LoiNgoaiLe(String("Khong the luu file '") + tenDich + "'");
            }
            daLuu = true;
        }

        ~TapTinGhiAnToan()
        {
            if (fp) fclose(fp);
            if (!daLuu) remove(tenTam.c_str());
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

    int chuyenSoTuyChon(const String& s, const char* tenTruong)
    {
        String t = s.trim();
        if (t.empty()) return 0;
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

    String taoSoHaiChuSo(int n)
    {
        if (n < 10) return String("0") + String::fromInt(n);
        return String::fromInt(n);
    }

    String sinhMaTacGiaTuDong()
    {
        int stt = TacGia::getSize() + 1;
        while (true) {
            String ma = String("TG") + taoSoHaiChuSo(stt);
            if (!TacGia::timID(ma)) return ma;
            stt++;
        }
    }

    String sinhMaTapChiTuDong()
    {
        int stt = TapChi::getSize() + 1;
        while (true) {
            String ma = String("TC") + taoSoHaiChuSo(stt);
            if (!TapChi::timID(ma)) return ma;
            stt++;
        }
    }

    struct DanhSachMaNap
    {
        String* ds;
        int soLuong;
        int sucChua;

        DanhSachMaNap() : ds(nullptr), soLuong(0), sucChua(0) {}
        ~DanhSachMaNap() { delete[] ds; }

        void them(const String& ma)
        {
            for (int i = 0; i < soLuong; i++) {
                if (ds[i].equalsIgnoreCase(ma)) return;
            }
            if (soLuong >= sucChua) {
                int capMoi = (sucChua == 0) ? 16 : sucChua * 2;
                String* moi = new String[static_cast<size_t>(capMoi)];
                for (int i = 0; i < soLuong; i++) moi[i] = ds[i];
                delete[] ds;
                ds = moi;
                sucChua = capMoi;
            }
            ds[soLuong++] = ma;
        }
    };

    struct KetQuaNap
    {
        DanhSachMaNap dsTG;
        DanhSachMaNap dsTC;
        DanhSachMaNap dsBB;
        // 0: hoi tung muc, 1: ghi de tat ca, 2: bo qua (giu DB) tat ca
        int cheDoTrungTG;
        int cheDoTrungTC;
        int cheDoTrungBB;
        String tomTatThieu;
        int soThieu;

        KetQuaNap() : cheDoTrungTG(0), cheDoTrungTC(0), cheDoTrungBB(0), tomTatThieu(""), soThieu(0) {}

        void ghiNhanThieu(const String& loai, const String& ma, const String& truongThieu)
        {
            if (truongThieu.empty()) return;
            soThieu++;
            String muc = loai + " [" + ma + "] (" + truongThieu + ")";
            if (tomTatThieu.empty()) tomTatThieu = muc;
            else tomTatThieu = tomTatThieu + "; " + muc;
        }
    };

    // Tra ve: 1 = Ghi de, 0 = Giu DB (bo qua); nem taoHuy() neu chon dung doc file
    int hoiGhiDeKhiTrung(const String& loai, const String& ma,
                         const ThucThe& trongDB, const ThucThe& trongFile, int& cheDoTatCa)
    {
        if (cheDoTatCa == 1) return 1;
        if (cheDoTatCa == 2) return 0;

        DinhDang::inCanhBao(String("Phat hien trung ma ") + loai + " '" + ma + "' khi nap tu file!");
        cout << DinhDang::MAU_CYAN << "--- [1] DU LIEU HIEN CO TRONG DB ---" << DinhDang::MAU_RESET << "\n";
        trongDB.Xuatthongtin();
        cout << DinhDang::MAU_VANG << "--- [2] DU LIEU TRONG FILE RECORD ---" << DinhDang::MAU_RESET << "\n";
        trongFile.Xuatthongtin();
        cout << DinhDang::MAU_CYAN << "-> Ban muon xu ly nhu the nao?" << DinhDang::MAU_RESET << "\n"
             << "   1. Ghi de du lieu trong DB bang ban ghi tu file\n"
             << "   2. Giu nguyen du lieu trong DB (bo qua ban ghi trong file)\n"
             << "   3. Ghi de TAT CA cac ma trung tiep theo\n"
             << "   4. Giu nguyen DB cho TAT CA cac ma trung tiep theo\n"
             << "   0. Dung viec nap file ngay\n";
        int chon = NhapLieu::docSo("   Chon (0..4): ", 0, 4);
        if (chon == 0) throw LoiNgoaiLe::taoHuy();
        if (chon == 1) return 1;
        if (chon == 2) return 0;
        if (chon == 3) { cheDoTatCa = 1; return 1; }
        cheDoTatCa = 2;
        return 0;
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

        void luu(bool boQuaTrung, bool hoiTuongTac, int& dem, KetQuaNap& kq)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            String maChuan = DinhDang::chuanHoaMa(ma, "TG");
            TacGia tgMoi(maChuan, hoTen, donVi, email, sdt, diaChi, hocVi, linhVuc);
            TacGia* cu = TacGia::timID(maChuan);
            if (cu) {
                if (hoiTuongTac) {
                    int quyetDinh = hoiGhiDeKhiTrung("Tac gia", maChuan, *cu, tgMoi, kq.cheDoTrungTG);
                    if (quyetDinh == 0) { reset(); return; }
                    TacGia::ghiDeHoacThem(tgMoi);
                    kq.ghiNhanThieu("TG", maChuan, tgMoi.danhSachTruongThieu());
                    kq.dsTG.them(maChuan);
                    dem++;
                    reset();
                    return;
                }
                if (boQuaTrung) { reset(); return; }
                throw LoiNgoaiLe(String("Ma tac gia '") + maChuan + "' bi trung trong file");
            }
            TacGia::addLast(tgMoi);
            if (hoiTuongTac) kq.ghiNhanThieu("TG", maChuan, tgMoi.danhSachTruongThieu());
            kq.dsTG.them(maChuan);
            dem++;
            reset();
        }
    };

    struct BoDemTapChi
    {
        bool dangNhap;
        String ma, phanLoai, ten, nxb, chiMuc, quartile, impactFactor, nganh;

        BoDemTapChi() { reset(); }
        void reset()
        {
            dangNhap = false;
            ma = phanLoai = ten = nxb = chiMuc = quartile = impactFactor = nganh = "";
        }

        void luu(bool boQuaTrung, bool hoiTuongTac, int& dem, KetQuaNap& kq)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            String maChuan = DinhDang::chuanHoaMa(ma, "TC");
            TapChi* tcMoi = nullptr;
            if (phanLoai.equalsIgnoreCase("TRONGNUOC")) {
                tcMoi = new TapChiTrongNuoc(maChuan, ten, nxb, nganh);
            } else {
                tcMoi = new TapChiQuocTe(maChuan, ten, nxb, chiMuc, quartile, impactFactor);
            }
            try {
                TapChi* cu = TapChi::timID(maChuan);
                if (cu) {
                    if (hoiTuongTac) {
                        int quyetDinh = hoiGhiDeKhiTrung("Tap chi", maChuan, *cu, *tcMoi, kq.cheDoTrungTC);
                        if (quyetDinh == 0) {
                            delete tcMoi;
                            reset();
                            return;
                        }
                        TapChi::ghiDeHoacThem(*tcMoi);
                        kq.ghiNhanThieu("TC", maChuan, tcMoi->danhSachTruongThieu());
                        kq.dsTC.them(maChuan);
                        dem++;
                        delete tcMoi;
                        reset();
                        return;
                    }
                    delete tcMoi;
                    if (boQuaTrung) { reset(); return; }
                    throw LoiNgoaiLe(String("Ma tap chi '") + maChuan + "' bi trung trong file");
                }
                TapChi::addLast(*tcMoi);
                if (hoiTuongTac) kq.ghiNhanThieu("TC", maChuan, tcMoi->danhSachTruongThieu());
                kq.dsTC.them(maChuan);
                dem++;
                delete tcMoi;
            } catch (...) {
                delete tcMoi;
                throw;
            }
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
                    String maTG;
                    if (ngoacMo > 0 && ngoacDong > ngoacMo) {
                        maTG = muc.substr(0, ngoacMo).trim();
                        dsVaiTro[soTG] = muc.substr(ngoacMo + 1, ngoacDong - ngoacMo - 1).trim();
                    } else if (haiCham > 0) {
                        maTG = muc.substr(0, haiCham).trim();
                        dsVaiTro[soTG] = muc.substr(haiCham + 1, muc.size() - haiCham - 1).trim();
                    } else {
                        maTG = muc;
                        dsVaiTro[soTG] = "Dong tac gia";
                    }
                    maTG = DinhDang::chuanHoaMa(maTG, "TG");
                    if (!maTG.empty()) {
                        dsMaTG[soTG] = maTG;
                        soTG++;
                    }
                }
            }
        }

        void xuLyThieuThamChieu(const String& maChuan, bool laHoiNghi, KetQuaNap& kq)
        {
            if (!laHoiNghi) {
                String maTCChuan = maTC.empty() ? String("") : DinhDang::chuanHoaMa(maTC, "TC");
                if (maTCChuan.empty() || !TapChi::timID(maTCChuan)) {
                    if (maTCChuan.empty()) {
                        DinhDang::inCanhBao(String("Bai bao tap chi '") + maChuan + "' trong file chua co thong tin Tap chi!");
                    } else {
                        DinhDang::inCanhBao(String("Bai bao '") + maChuan + "' tham chieu Ma tap chi '" +
                                            maTCChuan + "' chua co trong DB!");
                    }
                    if (NhapLieu::xacNhan("Ban co muon nhap thong tin Tap chi nay (chuong trinh tu gan ma) ngay khong?")) {
                        String maGan = maTCChuan.empty() ? sinhMaTapChiTuDong() : maTCChuan;
                        DinhDang::inThongTin(String("-> Chuong trinh tu dong gan ma Tap chi: ") + maGan);
                        TapChi* tcMoi = TapChi::taoTapChiTuBanPhim(maGan);
                        TapChi::addLast(*tcMoi);
                        delete tcMoi;
                        kq.dsTC.them(maGan);
                        maTC = maGan;
                        DinhDang::inThanhCong(String("Da them Tap chi '") + maGan + "' vao DB.");
                    } else {
                        maTC = maTCChuan;
                    }
                } else {
                    maTC = maTCChuan;
                }
            }

            if (soTG == 0) {
                DinhDang::inCanhBao(String("Bai bao '") + maChuan + "' trong file chua co thong tin Tac gia!");
                if (NhapLieu::xacNhan(String("Ban co muon nhap Tac gia cho bai bao '") + maChuan + "' (tu gan ma) ngay khong?")) {
                    String maGan = sinhMaTacGiaTuDong();
                    DinhDang::inThongTin(String("-> Chuong trinh tu dong gan ma Tac gia: ") + maGan);
                    TacGia tgMoi;
                    tgMoi.nhapThongTinVoiMa(maGan);
                    TacGia::addLast(tgMoi);
                    kq.dsTG.them(maGan);
                    String vt = NhapLieu::docDong("Nhap vai tro trong bai bao (Enter = Tac gia chinh, 0 de huy): ", true, true).trim();
                    if (vt.empty()) vt = "Tac gia chinh";
                    dsMaTG[0] = maGan;
                    dsVaiTro[0] = vt;
                    soTG = 1;
                    DinhDang::inThanhCong(String("Da them Tac gia '") + maGan + "' vao DB.");
                }
            } else {
                for (int i = 0; i < soTG; i++) {
                    if (!TacGia::timID(dsMaTG[i])) {
                        DinhDang::inCanhBao(String("Bai bao '") + maChuan + "' tham chieu Ma tac gia '" +
                                            dsMaTG[i] + "' chua co trong DB!");
                        if (NhapLieu::xacNhan(String("Ban co muon nhap thong tin cho Tac gia '") + dsMaTG[i] + "' (tu gan ma) ngay khong?")) {
                            TacGia tgMoi;
                            tgMoi.nhapThongTinVoiMa(dsMaTG[i]);
                            TacGia::addLast(tgMoi);
                            kq.dsTG.them(dsMaTG[i]);
                            DinhDang::inThanhCong(String("Da them Tac gia '") + dsMaTG[i] + "' vao DB.");
                        }
                    }
                }
            }
        }

        void luu(bool boQuaTrung, bool hoiTuongTac, int& dem, KetQuaNap& kq)
        {
            if (!dangNhap) return;
            if (ma.empty()) { reset(); return; }
            String maChuan = DinhDang::chuanHoaMa(ma, "BB");
            int namXB = chuyenSoTuyChon(namStr, "nam xuat ban");
            bool laHoiNghi = loaiBB.equalsIgnoreCase("HOINGHI") || (!tenHoiNghi.empty() && maTC.empty());

            if (hoiTuongTac) {
                xuLyThieuThamChieu(maChuan, laHoiNghi, kq);
            } else {
                for (int i = 0; i < soTG; i++) {
                    if (!TacGia::timID(dsMaTG[i])) {
                        throw LoiNgoaiLe(String("Bai bao '") + maChuan + "' tham chieu Ma tac gia '" +
                                         dsMaTG[i] + "' chua co trong danh sach TacGia");
                    }
                }
                if (!laHoiNghi && !maTC.empty() && !TapChi::timID(maTC)) {
                    throw LoiNgoaiLe(String("Bai bao '") + maChuan + "' tham chieu Ma tap chi '" +
                                     maTC + "' chua co trong danh sach TapChi");
                }
            }

            BaiBaoKH* bbMoi = nullptr;
            if (laHoiNghi) {
                bbMoi = new BaiBaoHoiNghi(maChuan, ten, namXB, tenHoiNghi, diaDiem, hangCore, dsMaTG, dsVaiTro, soTG);
            } else {
                int soXB = chuyenSoTuyChon(soStr, "so xuat ban");
                int tapXB = chuyenSoTuyChon(tapStr, "tap xuat ban");
                bbMoi = new BaiBaoTapChi(maChuan, ten, maTC, soXB, tapXB, namXB, dsMaTG, dsVaiTro, soTG);
            }

            try {
                BaiBaoKH* cu = BaiBaoKH::timID(maChuan);
                if (cu) {
                    if (hoiTuongTac) {
                        int quyetDinh = hoiGhiDeKhiTrung("Bai bao", maChuan, *cu, *bbMoi, kq.cheDoTrungBB);
                        if (quyetDinh == 0) {
                            delete bbMoi;
                            reset();
                            return;
                        }
                        BaiBaoKH::ghiDeHoacThem(*bbMoi);
                        kq.ghiNhanThieu("BB", maChuan, bbMoi->danhSachTruongThieu());
                        kq.dsBB.them(maChuan);
                        dem++;
                        delete bbMoi;
                        reset();
                        return;
                    }
                    delete bbMoi;
                    if (boQuaTrung) { reset(); return; }
                    throw LoiNgoaiLe(String("Ma bai bao '") + maChuan + "' bi trung trong file");
                }
                BaiBaoKH::addlast(*bbMoi);
                if (hoiTuongTac) kq.ghiNhanThieu("BB", maChuan, bbMoi->danhSachTruongThieu());
                kq.dsBB.them(maChuan);
                dem++;
                delete bbMoi;
            } catch (...) {
                delete bbMoi;
                throw;
            }
            reset();
        }
    };

    void napDongPipeCu(const String* tr, int soTr, BaiBaoTapChi& bbPipe, bool& dangDocPipe,
                       bool boQuaTrung, bool hoiTuongTac, int& demBB, KetQuaNap& kq)
    {
        if (soTr == 9 || soTr == 10) {
            if (dangDocPipe) {
                BaiBaoKH* cu = BaiBaoKH::timID(bbPipe.getMaBaiBao());
                if (!cu) {
                    BaiBaoKH::addlast(bbPipe);
                    kq.dsBB.them(bbPipe.getMaBaiBao());
                    demBB++;
                } else if (hoiTuongTac) {
                    if (hoiGhiDeKhiTrung("Bai bao", bbPipe.getMaBaiBao(), *cu, bbPipe, kq.cheDoTrungBB) == 1) {
                        BaiBaoKH::ghiDeHoacThem(bbPipe);
                        kq.dsBB.them(bbPipe.getMaBaiBao());
                        demBB++;
                    }
                } else if (!boQuaTrung) {
                    throw LoiNgoaiLe(String("Ma bai bao '") + bbPipe.getMaBaiBao() + "' da ton tai");
                }
                dangDocPipe = false;
            }
            String maTC = DinhDang::chuanHoaMa(tr[2].trim(), "TC");
            if (!TapChi::timID(maTC)) {
                String loaiTC = tr[4].trim();
                int gach = -1;
                for (int i = 0; i < loaiTC.size(); i++) if (loaiTC[i] == '-') { gach = i; break; }
                String chiMuc = gach > 0 ? loaiTC.substr(0, gach) : loaiTC;
                String quartile = (gach >= 0 && gach + 1 < loaiTC.size()) ? loaiTC.substr(gach + 1, loaiTC.size() - gach - 1) : String("Q1");
                TapChiQuocTe tc(maTC, tr[3].trim(), tr[5].trim(), chiMuc, quartile, "");
                TapChi::addLast(tc);
                kq.dsTC.them(maTC);
            }
            int soXB = chuyenSoTuyChon(tr[6], "so xuat ban");
            int tapXB = chuyenSoTuyChon(tr[7], "tap xuat ban");
            int namXB = chuyenSoTuyChon(tr[8], "nam xuat ban");
            bbPipe = BaiBaoTapChi();
            bbPipe.setMaBaiBao(DinhDang::chuanHoaMa(tr[0].trim(), "BB"));
            bbPipe.setTenBaiBao(tr[1].trim());
            bbPipe.setMaTapChi(maTC);
            bbPipe.setSoxuatban(soXB);
            bbPipe.setTapxuatban(tapXB);
            bbPipe.setNamxuatban(namXB);
            dangDocPipe = true;
        } else if (soTr == 6 || soTr == 4) {
            if (!dangDocPipe) throw LoiNgoaiLe("Dong tac gia khong thuoc bai bao nao");
            String maTG = DinhDang::chuanHoaMa(tr[0].trim(), "TG");
            String hocVi = (soTr == 6) ? tr[4].trim() : String("");
            String vaiTro = (soTr == 6 && !tr[5].trim().empty()) ? tr[5].trim() : String("Dong tac gia");
            if (!TacGia::timID(maTG)) {
                String tr2 = tr[2].trim();
                String tr3 = tr[3].trim();
                String email = "", sdt = "", diaChi = "", donVi = "";
                if (tr3.hasChar('@')) { donVi = tr2; email = tr3; }
                else if (tr2.hasChar('@')) { email = tr2; donVi = tr3; }
                else if (Nguoi::laSDTHopLe(tr3)) { donVi = tr2; sdt = tr3; }
                else { donVi = tr2; diaChi = tr3; }
                TacGia tg(maTG, tr[1].trim(), donVi, email, sdt, diaChi, hocVi, "");
                TacGia::addLast(tg);
                kq.dsTG.them(maTG);
            }
            bbPipe.themTacGia(maTG, vaiTro);
        }
    }

    void inDanhSachMoiNap(const KetQuaNap& kq)
    {
        if (kq.dsTG.soLuong > 0) {
            DinhDang::inThanhCong(String("Danh sach Tac gia duoc nap them / cap nhat (") +
                                  String::fromInt(kq.dsTG.soLuong) + "):");
            TacGia::printHeader();
            for (int i = 0; i < kq.dsTG.soLuong; i++) {
                const TacGia* tg = TacGia::timID(kq.dsTG.ds[i]);
                if (tg) tg->xuatDong(i + 1);
            }
            TacGia::printFooter();
        }
        if (kq.dsTC.soLuong > 0) {
            DinhDang::inThanhCong(String("Danh sach Tap chi duoc nap them / cap nhat (") +
                                  String::fromInt(kq.dsTC.soLuong) + "):");
            TapChi::printHeader();
            for (int i = 0; i < kq.dsTC.soLuong; i++) {
                const TapChi* tc = TapChi::timID(kq.dsTC.ds[i]);
                if (tc) tc->xuatDong(i + 1);
            }
            TapChi::printFooter();
        }
        if (kq.dsBB.soLuong > 0) {
            DinhDang::inThanhCong(String("Danh sach Bai bao duoc nap them / cap nhat (") +
                                  String::fromInt(kq.dsBB.soLuong) + "):");
            BaiBaoKH::printHeader();
            for (int i = 0; i < kq.dsBB.soLuong; i++) {
                const BaiBaoKH* bb = BaiBaoKH::timID(kq.dsBB.ds[i]);
                if (bb) bb->xuatDong(i + 1);
            }
            BaiBaoKH::printFooter();
        }
        if (kq.dsTG.soLuong == 0 && kq.dsTC.soLuong == 0 && kq.dsBB.soLuong == 0) {
            DinhDang::inCanhBao("Khong co doi tuong moi nao duoc nap them.");
        } else if (kq.soThieu > 0) {
            // Chi in duy nhat 1 canh bao tong hop cho tat ca du lieu vua nap bi thieu truong
            DinhDang::inCanhBao(String("Co ") + String::fromInt(kq.soThieu) +
                                " doi tuong vua nap chua day du thong tin: " + kq.tomTatThieu);
        }
    }

    int docNoiDungFile(const String& tenFile, const String& phanMacDinh,
                       bool boQuaTrung, bool chiDemBB, bool hoiTuongTac, bool khoaLoai)
    {
        TapTin f(tenFile, "r");
        String phan = phanMacDinh;
        BoDemTacGia tgTam;
        BoDemTapChi tcTam;
        BoDemBaiBao bbTam;
        BaiBaoTapChi bbPipe;
        bool dangDocPipe = false;
        int demTG = 0, demTC = 0, demBB = 0;
        KetQuaNap kq;

        String dong;
        while (docDongFile(f.fp, dong)) {
            String s = dong.trim();
            if (s.empty()) continue;

            if (s[0] == '#') {
                tgTam.luu(boQuaTrung, hoiTuongTac, demTG, kq);
                tcTam.luu(boQuaTrung, hoiTuongTac, demTC, kq);
                bbTam.luu(boQuaTrung, hoiTuongTac, demBB, kq);
                String phanMoi = phan;
                if (s.containsIgnoreCase("TACGIA")) phanMoi = "tacgia";
                else if (s.containsIgnoreCase("TAPCHI")) phanMoi = "tapchi";
                else if (s.containsIgnoreCase("BAIBAO")) phanMoi = "baibao";
                if (khoaLoai && !phanMacDinh.empty() && phanMoi != phanMacDinh) {
                    throw LoiNgoaiLe(String("File nay chua du lieu '") + phanMoi +
                                     "', khong khop loai file don le '" + phanMacDinh + "'!");
                }
                phan = phanMoi;
                continue;
            }

            if (laDongPhanCach(s)) {
                tgTam.luu(boQuaTrung, hoiTuongTac, demTG, kq);
                tcTam.luu(boQuaTrung, hoiTuongTac, demTC, kq);
                bbTam.luu(boQuaTrung, hoiTuongTac, demBB, kq);
                continue;
            }

            String key, val;
            if (tachKeyValue(s, key, val)) {
                if (phan == "tacgia" || (phan.empty() && (key.equalsIgnoreCase("Ma tac gia") || key.equalsIgnoreCase("Ma TG")))) {
                    if (khoaLoai && phanMacDinh != "tacgia") {
                        throw LoiNgoaiLe(String("Dong du lieu Tac gia khong hop le trong file don le '") + phanMacDinh + "'");
                    }
                    phan = "tacgia";
                    if (key.equalsIgnoreCase("Ma tac gia") || key.equalsIgnoreCase("Ma TG") || key.equalsIgnoreCase("Ma")) {
                        if (tgTam.dangNhap) tgTam.luu(boQuaTrung, hoiTuongTac, demTG, kq);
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
                } else if (phan == "tapchi" || (phan.empty() && (key.equalsIgnoreCase("Ma tap chi") || key.equalsIgnoreCase("Ma TC")))) {
                    if (khoaLoai && phanMacDinh != "tapchi") {
                        throw LoiNgoaiLe(String("Dong du lieu Tap chi khong hop le trong file don le '") + phanMacDinh + "'");
                    }
                    phan = "tapchi";
                    if (key.equalsIgnoreCase("Ma tap chi") || key.equalsIgnoreCase("Ma TC") || key.equalsIgnoreCase("Ma")) {
                        if (tcTam.dangNhap) tcTam.luu(boQuaTrung, hoiTuongTac, demTC, kq);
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
                    } else if (key.equalsIgnoreCase("Nganh") || key.equalsIgnoreCase("Nganh xet duyet")) {
                        tcTam.nganh = val;
                    }
                } else if (phan == "baibao" || (phan.empty() && (key.equalsIgnoreCase("Ma bai bao") || key.equalsIgnoreCase("Ma BB")))) {
                    if (khoaLoai && phanMacDinh != "baibao") {
                        throw LoiNgoaiLe(String("Dong du lieu Bai bao khong hop le trong file don le '") + phanMacDinh + "'");
                    }
                    phan = "baibao";
                    if (key.equalsIgnoreCase("Ma bai bao") || key.equalsIgnoreCase("Ma BB") || key.equalsIgnoreCase("Ma")) {
                        if (bbTam.dangNhap) bbTam.luu(boQuaTrung, hoiTuongTac, demBB, kq);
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
                napDongPipeCu(tr, soTr, bbPipe, dangDocPipe, boQuaTrung, hoiTuongTac, demBB, kq);
            } else {
                throw LoiNgoaiLe(String("Dong du lieu sai dinh dang: ") + s);
            }
        }

        tgTam.luu(boQuaTrung, hoiTuongTac, demTG, kq);
        tcTam.luu(boQuaTrung, hoiTuongTac, demTC, kq);
        bbTam.luu(boQuaTrung, hoiTuongTac, demBB, kq);
        if (dangDocPipe) {
            BaiBaoKH* cu = BaiBaoKH::timID(bbPipe.getMaBaiBao());
            if (!cu) {
                BaiBaoKH::addlast(bbPipe);
                kq.dsBB.them(bbPipe.getMaBaiBao());
                demBB++;
            } else if (hoiTuongTac) {
                if (hoiGhiDeKhiTrung("Bai bao", bbPipe.getMaBaiBao(), *cu, bbPipe, kq.cheDoTrungBB) == 1) {
                    BaiBaoKH::ghiDeHoacThem(bbPipe);
                    kq.dsBB.them(bbPipe.getMaBaiBao());
                    demBB++;
                }
            } else if (!boQuaTrung) {
                throw LoiNgoaiLe(String("Ma bai bao '") + bbPipe.getMaBaiBao() + "' da ton tai");
            }
        }

        if (hoiTuongTac) {
            inDanhSachMoiNap(kq);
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

    int xuatTacGiaNoiBo(const String& tenChuan)
    {
        TapTinGhiAnToan f(tenChuan, true);
        ghiChuoi(f.fp, "#TACGIA\n");
        int dem = 0;
        for (TacGia* p = TacGia::getHead(); p; p = p->getNext()) {
            ghiMotThucThe(f.fp, *p);
            dem++;
        }
        ghiChuoi(f.fp, DONG_KET_PHAN);
        f.hoanTat();
        return dem;
    }

    int xuatTapChiNoiBo(const String& tenChuan)
    {
        TapTinGhiAnToan f(tenChuan, true);
        ghiChuoi(f.fp, "#TAPCHI\n");
        int dem = 0;
        for (TapChi* p = TapChi::getHead(); p; p = p->getNext()) {
            ghiMotThucThe(f.fp, *p);
            dem++;
        }
        ghiChuoi(f.fp, DONG_KET_PHAN);
        f.hoanTat();
        return dem;
    }

    int xuatBaiBaoNoiBo(const String& tenChuan)
    {
        TapTinGhiAnToan f(tenChuan, true);
        ghiChuoi(f.fp, "#BAIBAO\n");
        int dem = 0;
        for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
            ghiMotThucThe(f.fp, *p);
            dem++;
        }
        ghiChuoi(f.fp, DONG_KET_PHAN);
        f.hoanTat();
        return dem;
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

String File::chuanHoaTenFileDoc(const String& tenFile)
{
    return chuanHoaTenFile(tenFile);
}

String File::chuanHoaTenFileXuat(const String& tenFile)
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
    if (!(s.size() >= 4 && s.substr(0, 4).equalsIgnoreCase("out_")) &&
        !(s.size() >= 4 && s.substr(0, 4).equalsIgnoreCase("out-"))) {
        s = String("out_") + s;
    }
    return String("records/") + s;
}

bool File::kiemTraThieuThongTinTruocKhiLuu(bool checkTG, bool checkTC, bool checkBB,
                                           BaiBaoKH* const* dsBB, int soBB)
{
    int soThieu = 0;
    String chiTiet = "";
    auto themThieu = [&](const String& loai, const String& ma, const String& dsTruong) {
        if (dsTruong.empty()) return;
        soThieu++;
        String muc = loai + " [" + ma + "] (" + dsTruong + ")";
        if (chiTiet.empty()) chiTiet = muc;
        else chiTiet = chiTiet + "; " + muc;
    };

    if (checkTG) {
        for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
            themThieu("TG", tg->getMaTacGia(), tg->danhSachTruongThieu());
        }
    }
    if (checkTC) {
        for (TapChi* tc = TapChi::getHead(); tc; tc = tc->getNext()) {
            themThieu("TC", tc->getMaTapChi(), tc->danhSachTruongThieu());
        }
    }
    if (checkBB) {
        if (dsBB != nullptr) {
            for (int i = 0; i < soBB; i++) {
                if (dsBB[i]) themThieu("BB", dsBB[i]->getMaBaiBao(), dsBB[i]->danhSachTruongThieu());
            }
        } else {
            for (BaiBaoKH* bb = BaiBaoKH::getHead(); bb; bb = bb->getNext()) {
                themThieu("BB", bb->getMaBaiBao(), bb->danhSachTruongThieu());
            }
        }
    }
    if (soThieu == 0) return true;
    DinhDang::inCanhBao(String("Co ") + String::fromInt(soThieu) +
                        " doi tuong thieu thong tin truoc khi luu file: " + chiTiet);
    return NhapLieu::xacNhan("Ban van muon tiep tuc luu file voi du lieu hien tai?");
}

int File::docTacGiaTuFile(const String& tenFile, bool thayThe, bool boQuaTrung, bool hoiTuongTac)
{
    String tenChuan = chuanHoaTenFileDoc(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) TacGia::clear();
    return docNoiDungFile(tenChuan, "tacgia", boQuaTrung, false, hoiTuongTac, !thayThe && hoiTuongTac);
}

int File::docTapChiTuFile(const String& tenFile, bool thayThe, bool boQuaTrung, bool hoiTuongTac)
{
    String tenChuan = chuanHoaTenFileDoc(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) TapChi::clear();
    return docNoiDungFile(tenChuan, "tapchi", boQuaTrung, false, hoiTuongTac, !thayThe && hoiTuongTac);
}

int File::docBaiBaoTuFile(const String& tenFile, bool thayThe, bool boQuaTrung, bool hoiTuongTac)
{
    String tenChuan = chuanHoaTenFileDoc(tenFile);
    TapTin kt(tenChuan, "r");
    fclose(kt.fp);
    kt.fp = nullptr;
    if (thayThe) BaiBaoKH::clear();
    return docNoiDungFile(tenChuan, "baibao", boQuaTrung, true, hoiTuongTac, !thayThe && hoiTuongTac);
}

int File::docHeThong(const String& fileTG, const String& fileTC, const String& fileBB)
{
    String cTG = chuanHoaTenFileDoc(fileTG);
    String cTC = chuanHoaTenFileDoc(fileTC);
    String cBB = chuanHoaTenFileDoc(fileBB);
    { TapTin f1(cTG, "r"); }
    { TapTin f2(cTC, "r"); }
    { TapTin f3(cBB, "r"); }

    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();

    docNoiDungFile(cTG, "tacgia", false, false, false, false);
    docNoiDungFile(cTC, "tapchi", false, false, false, false);
    return docNoiDungFile(cBB, "baibao", false, true, false, false);
}

int File::xuatTacGia(const String& tenFile)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(true, false, false)) {
        throw LoiNgoaiLe::taoHuy();
    }
    return xuatTacGiaNoiBo(chuanHoaTenFileXuat(tenFile));
}

int File::xuatTapChi(const String& tenFile)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(false, true, false)) {
        throw LoiNgoaiLe::taoHuy();
    }
    return xuatTapChiNoiBo(chuanHoaTenFileXuat(tenFile));
}

int File::xuatBaiBao(const String& tenFile)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(false, false, true)) {
        throw LoiNgoaiLe::taoHuy();
    }
    return xuatBaiBaoNoiBo(chuanHoaTenFileXuat(tenFile));
}

int File::xuatHeThong(const String& fileTG, const String& fileTC, const String& fileBB)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(true, true, true)) {
        throw LoiNgoaiLe::taoHuy();
    }
    xuatTacGiaNoiBo(chuanHoaTenFileXuat(fileTG));
    xuatTapChiNoiBo(chuanHoaTenFileXuat(fileTC));
    return xuatBaiBaoNoiBo(chuanHoaTenFileXuat(fileBB));
}

int File::themTuFile(const String& tenFile, bool boQuaTrung, bool hoiTuongTac)
{
    String tenChuan = chuanHoaTenFileDoc(tenFile);
    return docNoiDungFile(tenChuan, "", boQuaTrung, true, hoiTuongTac, false);
}

int File::docFile(const String& tenFile)
{
    String tenChuan = chuanHoaTenFileDoc(tenFile);
    { TapTin kt(tenChuan, "r"); }
    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();
    return docNoiDungFile(tenChuan, "", false, true, false, false);
}

int File::xuatFile(const String& tenFile)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(true, true, true)) {
        throw LoiNgoaiLe::taoHuy();
    }
    String tenChuan = chuanHoaTenFileXuat(tenFile);
    TapTinGhiAnToan f(tenChuan, true);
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
    f.hoanTat();
    return dem;
}

int File::xuatDanhSach(const String& tenFile, BaiBaoKH* const* ds, int soLuong)
{
    if (!kiemTraThieuThongTinTruocKhiLuu(false, false, true, ds, soLuong)) {
        throw LoiNgoaiLe::taoHuy();
    }
    String tenChuan = chuanHoaTenFileXuat(tenFile);
    TapTinGhiAnToan f(tenChuan, true);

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
    f.hoanTat();
    return dem;
}

void File::xuatBaoCaoTacGia(const String& tenFile)
{
    String tenChuan = chuanHoaTenFileXuat(tenFile);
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
    String tenChuan = chuanHoaTenFileXuat(tenFile);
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
    String tenChuan = chuanHoaTenFileXuat(tenFile);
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
    if (!kiemTraThieuThongTinTruocKhiLuu(true, true, true)) {
        throw LoiNgoaiLe::taoHuy();
    }
    xuatBaoCaoTacGia();
    xuatBaoCaoTapChi();
    xuatBaoCaoBaiBao();
}
