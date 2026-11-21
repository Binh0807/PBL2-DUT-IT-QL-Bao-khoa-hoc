#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include "String.h"
#include "TienIch.h"
#include "ThucThe.h"
#include "TacGia.h"
#include "TapChi.h"
#include "BaiBaoKH.h"
#include "File.h"
#include "Search.h"
#include "Sort.h"
#include "ThongKe.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comdlg32.lib")

#define TAB_MAIN        100
#define IDC_STATUSBAR   101

#define LV_BAIBAO       1001
#define BTN_BB_THEM     1002
#define BTN_BB_SUA      1003
#define BTN_BB_XOA      1004
#define BTN_BB_CHITIET  1005
#define BTN_BB_REFRESH  1006

#define LV_TACGIA       1101
#define BTN_TG_THEM     1102
#define BTN_TG_SUA      1103
#define BTN_TG_XOA      1104
#define BTN_TG_REFRESH  1106

#define LV_TAPCHI       1201
#define BTN_TC_THEM     1202
#define BTN_TC_SUA      1203
#define BTN_TC_XOA      1204
#define BTN_TC_REFRESH  1206

#define CMB_TK_TIEUCHI  1301
#define EDT_TK_TUKHOA   1302
#define BTN_TK_TIMKIEM  1303
#define LV_TIMKIEM      1304

#define LV_THONGKE      1401
#define CMB_TK_LOAITK   1402
#define BTN_TK_THONGKE  1403

#define BTN_FILE_NHAP   1501
#define BTN_FILE_XUAT   1502
#define BTN_FILE_LUU    1503

#define IDC_BB_MA    2001
#define IDC_BB_TEN   2002
#define IDC_BB_MATC  2003
#define IDC_BB_SOXB  2004
#define IDC_BB_TAPXB 2005
#define IDC_BB_NAMXB 2006
#define IDC_BB_DSTG  2007

#define IDC_TG_MA       2101
#define IDC_TG_TEN      2102
#define IDC_TG_HOCVI    2103
#define IDC_TG_LINHVUC  2104
#define IDC_TG_DONVI    2105
#define IDC_TG_EMAIL    2106
#define IDC_TG_SDT      2107
#define IDC_TG_DIACHI   2108

#define IDC_TC_MA   2201
#define IDC_TC_TEN  2202
#define IDC_TC_LOAI 2203
#define IDC_TC_NXB  2204

static HINSTANCE g_hInst;
static HWND g_hMainWnd;
static HWND g_hTab;
static HWND g_hStatus;
static HFONT g_hFont;
static HFONT g_hFontBold;
static bool g_dbThayDoi = false;

static HWND g_hPageBB;
static HWND g_hPageTG;
static HWND g_hPageTC;
static HWND g_hPageTK;
static HWND g_hPageTke;

static const char* FILE_TACGIA_MD = "records/tacgia.txt";
static const char* FILE_TAPCHI_MD = "records/tapchi.txt";
static const char* FILE_BAIBAO_MD = "records/baibao.txt";

static wchar_t* StringToWide(const String& s)
{
    const char* p = s.c_str();
    int len = MultiByteToWideChar(CP_UTF8, 0, p, -1, NULL, 0);
    if (len <= 0) len = 1;
    wchar_t* buf = new wchar_t[len];
    MultiByteToWideChar(CP_UTF8, 0, p, -1, buf, len);
    return buf;
}

static String WideToString(const wchar_t* ws)
{
    if (!ws) return String("");
    int len = WideCharToMultiByte(CP_UTF8, 0, ws, -1, NULL, 0, NULL, NULL);
    if (len <= 0) return String("");
    char* buf = new char[len];
    WideCharToMultiByte(CP_UTF8, 0, ws, -1, buf, len, NULL, NULL);
    String res(buf);
    delete[] buf;
    return res;
}

static String GetEditText(HWND hDlg, int id)
{
    HWND hEdit = GetDlgItem(hDlg, id);
    int len = GetWindowTextLengthW(hEdit);
    if (len <= 0) return String("");
    wchar_t* buf = new wchar_t[len + 2];
    GetWindowTextW(hEdit, buf, len + 1);
    String res = WideToString(buf);
    delete[] buf;
    return res;
}

static void SetEditFromString(HWND hDlg, int id, const String& s)
{
    wchar_t* ws = StringToWide(s);
    SetDlgItemTextW(hDlg, id, ws);
    delete[] ws;
}

static void SetEditFromInt(HWND hDlg, int id, int val)
{
    SetEditFromString(hDlg, id, String::fromInt(val));
}

static int GetEditInt(HWND hDlg, int id)
{
    String s = GetEditText(hDlg, id).trim();
    if (s.empty()) return 0;
    int v = 0;
    for (int i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c < '0' || c > '9') return 0;
        v = v * 10 + (c - '0');
    }
    return v;
}

static void LV_AddColumn(HWND hList, int idx, const wchar_t* title, int width)
{
    LVCOLUMNW col;
    ZeroMemory(&col, sizeof(col));
    col.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    col.iSubItem = idx;
    col.pszText = (LPWSTR)title;
    col.cx = width;
    SendMessageW(hList, LVM_INSERTCOLUMNW, idx, (LPARAM)&col);
}

static int LV_AddItem(HWND hList, int row, const wchar_t* text)
{
    LVITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = 0;
    item.pszText = (LPWSTR)text;
    return (int)SendMessageW(hList, LVM_INSERTITEMW, 0, (LPARAM)&item);
}

static void LV_SetSubItem(HWND hList, int row, int col, const wchar_t* text)
{
    LVITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = col;
    item.pszText = (LPWSTR)text;
    SendMessageW(hList, LVM_SETITEMTEXTW, row, (LPARAM)&item);
}

static void LV_SetSubItemStr(HWND hList, int row, int col, const String& s)
{
    wchar_t* ws = StringToWide(s);
    LV_SetSubItem(hList, row, col, ws);
    delete[] ws;
}

static int LV_GetSelected(HWND hList)
{
    return (int)SendMessageW(hList, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
}

static String LV_GetItemText(HWND hList, int row, int col)
{
    wchar_t buf[256];
    LVITEMW item;
    ZeroMemory(&item, sizeof(item));
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.iSubItem = col;
    item.pszText = buf;
    item.cchTextMax = 255;
    SendMessageW(hList, LVM_GETITEMTEXTW, row, (LPARAM)&item);
    return WideToString(buf);
}

static void UpdateStatusBar()
{
    if (!g_hStatus) return;
    char buf[256];
    sprintf(buf, "  Bai bao: %d  |  Tac gia: %d  |  Tap chi: %d  %s",
            BaiBaoKH::getSize(), TacGia::getSize(), TapChi::getSize(),
            g_dbThayDoi ? "  [* Chua luu]" : "");
    wchar_t* ws = StringToWide(String(buf));
    SendMessageW(g_hStatus, SB_SETTEXTW, 0, (LPARAM)ws);
    delete[] ws;
}

static void RefreshBaiBaoList(HWND hList)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    int stt = 0;
    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        wchar_t* wStt = StringToWide(String::fromInt(++stt));
        int row = LV_AddItem(hList, stt - 1, wStt);
        delete[] wStt;

        LV_SetSubItemStr(hList, row, 1, p->getMaBaiBao());
        LV_SetSubItemStr(hList, row, 2, p->getTenBaiBao().empty() ? String("-") : p->getTenBaiBao());
        LV_SetSubItemStr(hList, row, 3, p->getMaTapChi().empty() ? String("-") : p->getMaTapChi());
        LV_SetSubItemStr(hList, row, 4, p->getTenTapChiTomTat());

        const TapChi* tc = p->getTapChi();
        LV_SetSubItemStr(hList, row, 5, (tc && !tc->getLoaiTapChi().empty()) ? tc->getLoaiTapChi() : String("-"));
        LV_SetSubItemStr(hList, row, 6, p->getSoxuatban() > 0 ? String::fromInt(p->getSoxuatban()) : String("-"));
        LV_SetSubItemStr(hList, row, 7, p->getTapxuatban() > 0 ? String::fromInt(p->getTapxuatban()) : String("-"));
        LV_SetSubItemStr(hList, row, 8, p->getNamxuatban() > 0 ? String::fromInt(p->getNamxuatban()) : String("-"));
        LV_SetSubItemStr(hList, row, 9, p->getDanhSachTenTacGia());
    }
    UpdateStatusBar();
}

static void RefreshTacGiaList(HWND hList)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    int stt = 0;
    for (TacGia* p = TacGia::getHead(); p; p = p->getNext()) {
        wchar_t* wStt = StringToWide(String::fromInt(++stt));
        int row = LV_AddItem(hList, stt - 1, wStt);
        delete[] wStt;

        LV_SetSubItemStr(hList, row, 1, p->getMaTacGia());
        LV_SetSubItemStr(hList, row, 2, p->getHoTen().empty() ? String("-") : p->getHoTen());
        LV_SetSubItemStr(hList, row, 3, p->getHocVi().empty() ? String("-") : p->getHocVi());
        LV_SetSubItemStr(hList, row, 4, p->getLinhVuc().empty() ? String("-") : p->getLinhVuc());
        LV_SetSubItemStr(hList, row, 5, p->getDonVi().empty() ? String("-") : p->getDonVi());
        LV_SetSubItemStr(hList, row, 6, p->getEmail().empty() ? String("-") : p->getEmail());
        LV_SetSubItemStr(hList, row, 7, p->getSoDienThoai().empty() ? String("-") : p->getSoDienThoai());

        int soBB = BaiBaoKH::demBaiBaoCuaTacGia(p->getMaTacGia());
        LV_SetSubItemStr(hList, row, 8, String::fromInt(soBB));
    }
    UpdateStatusBar();
}

static void RefreshTapChiList(HWND hList)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    int stt = 0;
    for (TapChi* p = TapChi::getHead(); p; p = p->getNext()) {
        wchar_t* wStt = StringToWide(String::fromInt(++stt));
        int row = LV_AddItem(hList, stt - 1, wStt);
        delete[] wStt;

        LV_SetSubItemStr(hList, row, 1, p->getMaTapChi());
        LV_SetSubItemStr(hList, row, 2, p->getTenTapChi().empty() ? String("-") : p->getTenTapChi());
        LV_SetSubItemStr(hList, row, 3, p->getLoaiTapChi().empty() ? String("-") : p->getLoaiTapChi());
        LV_SetSubItemStr(hList, row, 4, p->getNXB().empty() ? String("-") : p->getNXB());

        int soBB = BaiBaoKH::demBaiBaoCuaTapChi(p->getMaTapChi());
        LV_SetSubItemStr(hList, row, 5, String::fromInt(soBB));
    }
    UpdateStatusBar();
}

static BaiBaoKH* g_editBaiBao = nullptr;

static INT_PTR CALLBACK DlgThemBaiBaoProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_editBaiBao = (BaiBaoKH*)lp;
        if (g_editBaiBao) {
            SetEditFromString(hDlg, IDC_BB_MA, g_editBaiBao->getMaBaiBao());
            EnableWindow(GetDlgItem(hDlg, IDC_BB_MA), FALSE);
            SetEditFromString(hDlg, IDC_BB_TEN, g_editBaiBao->getTenBaiBao());
            SetEditFromString(hDlg, IDC_BB_MATC, g_editBaiBao->getMaTapChi());
            if (g_editBaiBao->getSoxuatban() > 0) SetEditFromInt(hDlg, IDC_BB_SOXB, g_editBaiBao->getSoxuatban());
            if (g_editBaiBao->getTapxuatban() > 0) SetEditFromInt(hDlg, IDC_BB_TAPXB, g_editBaiBao->getTapxuatban());
            if (g_editBaiBao->getNamxuatban() > 0) SetEditFromInt(hDlg, IDC_BB_NAMXB, g_editBaiBao->getNamxuatban());

            String dsTG;
            for (int i = 0; i < g_editBaiBao->getSoTacGia(); i++) {
                if (i > 0) dsTG = dsTG + ", ";
                dsTG = dsTG + g_editBaiBao->getMaTacGia(i);
                if (!g_editBaiBao->getVaiTro(i).empty()) {
                    dsTG = dsTG + ":" + g_editBaiBao->getVaiTro(i);
                }
            }
            SetEditFromString(hDlg, IDC_BB_DSTG, dsTG);
        }
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wp) == IDOK) {
            String ma = GetEditText(hDlg, IDC_BB_MA).trim();
            if (ma.empty()) {
                MessageBoxW(hDlg, L"Ma bai bao khong duoc de trong!", L"Loi", MB_ICONERROR);
                return TRUE;
            }
            ma = DinhDang::chuanHoaMa(ma, "BB");

            String ten = GetEditText(hDlg, IDC_BB_TEN).trim();
            String maTC = GetEditText(hDlg, IDC_BB_MATC).trim();
            if (!maTC.empty()) maTC = DinhDang::chuanHoaMa(maTC, "TC");
            int soXB = GetEditInt(hDlg, IDC_BB_SOXB);
            int tapXB = GetEditInt(hDlg, IDC_BB_TAPXB);
            int namXB = GetEditInt(hDlg, IDC_BB_NAMXB);

            String dsTGStr = GetEditText(hDlg, IDC_BB_DSTG).trim();
            String maTG[64];
            String vaiTro[64];
            int soTG = 0;

            if (!dsTGStr.empty()) {
                int start = 0;
                for (int i = 0; i <= dsTGStr.size(); i++) {
                    if (i == dsTGStr.size() || dsTGStr[i] == ',') {
                        String muc = dsTGStr.substr(start, i - start).trim();
                        start = i + 1;
                        if (muc.empty() || soTG >= 64) continue;

                        int colonPos = -1;
                        for (int j = 0; j < muc.size(); j++) {
                            if (muc[j] == ':') { colonPos = j; break; }
                        }
                        if (colonPos > 0) {
                            maTG[soTG] = DinhDang::chuanHoaMa(muc.substr(0, colonPos).trim(), "TG");
                            vaiTro[soTG] = muc.substr(colonPos + 1, muc.size() - colonPos - 1).trim();
                        } else {
                            maTG[soTG] = DinhDang::chuanHoaMa(muc, "TG");
                            vaiTro[soTG] = "Dong tac gia";
                        }
                        if (!maTG[soTG].empty()) soTG++;
                    }
                }
            }

            if (!g_editBaiBao && BaiBaoKH::timID(ma)) {
                int ret = MessageBoxW(hDlg, L"Ma bai bao nay da ton tai. Ban co muon ghi de khong?",
                                      L"Xac nhan", MB_YESNO | MB_ICONQUESTION);
                if (ret != IDYES) return TRUE;
            }

            if (!maTC.empty() && !TapChi::timID(maTC)) {
                MessageBoxW(hDlg, L"Ma tap chi khong ton tai trong danh muc! Vui long tao tap chi truoc.",
                            L"Loi", MB_ICONWARNING);
                return TRUE;
            }

            for (int i = 0; i < soTG; i++) {
                if (!TacGia::timID(maTG[i])) {
                    wchar_t* wmaTG = StringToWide(String("Ma tac gia '") + maTG[i] + "' khong ton tai! Vui long tao tac gia truoc.");
                    MessageBoxW(hDlg, wmaTG, L"Loi", MB_ICONWARNING);
                    delete[] wmaTG;
                    return TRUE;
                }
            }

            try {
                BaiBaoKH bb(ma, ten, maTC, soXB, tapXB, namXB,
                            soTG > 0 ? maTG : nullptr,
                            soTG > 0 ? vaiTro : nullptr,
                            soTG);
                BaiBaoKH::ghiDeHoacThem(bb);
                g_dbThayDoi = true;
                MessageBoxW(hDlg, L"Da them/cap nhat bai bao thanh cong!", L"Thanh cong", MB_ICONINFORMATION);
                EndDialog(hDlg, IDOK);
            } catch (const LoiNgoaiLe& e) {
                wchar_t* we = StringToWide(e.what());
                MessageBoxW(hDlg, we, L"Loi", MB_ICONERROR);
                delete[] we;
            }
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

struct MemDialogBuilder {
    BYTE* buf;
    int pos;
    int cap;

    MemDialogBuilder() : pos(0), cap(4096) {
        buf = new BYTE[cap];
        ZeroMemory(buf, cap);
    }
    ~MemDialogBuilder() { delete[] buf; }

    void align(int boundary) {
        while (pos % boundary) buf[pos++] = 0;
    }
    void addWord(WORD w) { *(WORD*)(buf + pos) = w; pos += 2; }
    void addDWord(DWORD d) { *(DWORD*)(buf + pos) = d; pos += 4; }
    void addString(const wchar_t* s) {
        int len = (int)wcslen(s) + 1;
        memcpy(buf + pos, s, len * 2);
        pos += len * 2;
    }
};

static bool ShowBaiBaoDlg(HWND hParent, BaiBaoKH* existing)
{
    const int DLG_W = 300, DLG_H = 280;
    const int LBL_W = 55, EDT_X = 60, EDT_W = 230;

    MemDialogBuilder mb;
    mb.addWord(1);
    mb.addWord(0xFFFF);
    mb.addDWord(0);
    mb.addDWord(WS_EX_DLGMODALFRAME);
    mb.addDWord(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_CAPTION | WS_SYSMENU | WS_POPUP | WS_VISIBLE);
    mb.addWord(16);
    mb.addWord(0); mb.addWord(0);
    mb.addWord(DLG_W); mb.addWord(DLG_H);
    mb.addWord(0);
    mb.addWord(0);
    mb.addString(existing ? L"Sua thong tin Bai bao" : L"Them Bai bao moi");
    mb.addWord(9);
    mb.addWord(400);
    mb.addWord(0);
    mb.addString(L"Segoe UI");

    auto addCtrl = [&](DWORD style, DWORD exStyle, int x, int y, int w, int h, WORD id, const wchar_t* cls, const wchar_t* text) {
        mb.align(4);
        mb.addDWord(0);
        mb.addDWord(exStyle);
        mb.addDWord(style);
        mb.addWord((WORD)x);
        mb.addWord((WORD)y);
        mb.addWord((WORD)w);
        mb.addWord((WORD)h);
        mb.addDWord(id);
        mb.addString(cls);
        mb.addString(text);
        mb.addWord(0);
    };

    int y = 10;
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", L"Ma BB:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, EDT_X, y-2, EDT_W, 14, IDC_BB_MA, L"EDIT", L"");
    y += 20;
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", L"Ten BB:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, EDT_X, y-2, EDT_W, 14, IDC_BB_TEN, L"EDIT", L"");
    y += 20;
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", L"Ma TC:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, EDT_X, y-2, EDT_W, 14, IDC_BB_MATC, L"EDIT", L"");
    y += 20;
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", L"So XB:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_NUMBER, WS_EX_CLIENTEDGE, EDT_X, y-2, 60, 14, IDC_BB_SOXB, L"EDIT", L"");
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 130, y, 35, 10, 0xFFFF, L"STATIC", L"Tap:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_NUMBER, WS_EX_CLIENTEDGE, 170, y-2, 50, 14, IDC_BB_TAPXB, L"EDIT", L"");
    addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 225, y, 30, 10, 0xFFFF, L"STATIC", L"Nam:");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_NUMBER, WS_EX_CLIENTEDGE, 260, y-2, 50, 14, IDC_BB_NAMXB, L"EDIT", L"");
    y += 25;
    addCtrl(WS_CHILD|WS_VISIBLE|SS_LEFT, 0, 5, y, 290, 10, 0xFFFF, L"STATIC", L"DS Tac gia (VD: TG01:Tac gia chinh, TG02):");
    y += 14;
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL|ES_MULTILINE|ES_WANTRETURN|WS_VSCROLL, WS_EX_CLIENTEDGE, 5, y-2, 288, 50, IDC_BB_DSTG, L"EDIT", L"");
    y += 60;

    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON, 0, DLG_W/2-80, y, 70, 18, IDOK, L"BUTTON", L"Luu");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP, 0, DLG_W/2+10, y, 70, 18, IDCANCEL, L"BUTTON", L"Huy");

    INT_PTR result = DialogBoxIndirectParamW(g_hInst, (LPCDLGTEMPLATEW)mb.buf, hParent, DlgThemBaiBaoProc, (LPARAM)existing);
    return result == IDOK;
}

static TacGia* g_editTacGia = nullptr;

static INT_PTR CALLBACK DlgTacGiaProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_editTacGia = (TacGia*)lp;
        if (g_editTacGia) {
            SetEditFromString(hDlg, IDC_TG_MA, g_editTacGia->getMaTacGia());
            EnableWindow(GetDlgItem(hDlg, IDC_TG_MA), FALSE);
            SetEditFromString(hDlg, IDC_TG_TEN, g_editTacGia->getHoTen());
            SetEditFromString(hDlg, IDC_TG_HOCVI, g_editTacGia->getHocVi());
            SetEditFromString(hDlg, IDC_TG_LINHVUC, g_editTacGia->getLinhVuc());
            SetEditFromString(hDlg, IDC_TG_DONVI, g_editTacGia->getDonVi());
            SetEditFromString(hDlg, IDC_TG_EMAIL, g_editTacGia->getEmail());
            SetEditFromString(hDlg, IDC_TG_SDT, g_editTacGia->getSoDienThoai());
            SetEditFromString(hDlg, IDC_TG_DIACHI, g_editTacGia->getDiaChi());
        }
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wp) == IDOK) {
            String ma = GetEditText(hDlg, IDC_TG_MA).trim();
            if (ma.empty()) {
                MessageBoxW(hDlg, L"Ma tac gia khong duoc de trong!", L"Loi", MB_ICONERROR);
                return TRUE;
            }
            ma = DinhDang::chuanHoaMa(ma, "TG");
            String ten = GetEditText(hDlg, IDC_TG_TEN).trim();
            String hocVi = GetEditText(hDlg, IDC_TG_HOCVI).trim();
            String linhVuc = GetEditText(hDlg, IDC_TG_LINHVUC).trim();
            String donVi = GetEditText(hDlg, IDC_TG_DONVI).trim();
            String email = GetEditText(hDlg, IDC_TG_EMAIL).trim();
            String sdt = GetEditText(hDlg, IDC_TG_SDT).trim();
            String diaChi = GetEditText(hDlg, IDC_TG_DIACHI).trim();

            if (!g_editTacGia && TacGia::timID(ma)) {
                int ret = MessageBoxW(hDlg, L"Ma tac gia da ton tai. Ghi de?", L"Xac nhan", MB_YESNO | MB_ICONQUESTION);
                if (ret != IDYES) return TRUE;
            }

            try {
                TacGia tg(ma, ten, donVi, email, sdt, diaChi, hocVi, linhVuc);
                TacGia::ghiDeHoacThem(tg);
                g_dbThayDoi = true;
                MessageBoxW(hDlg, L"Da luu tac gia thanh cong!", L"Thanh cong", MB_ICONINFORMATION);
                EndDialog(hDlg, IDOK);
            } catch (const LoiNgoaiLe& e) {
                wchar_t* we = StringToWide(e.what());
                MessageBoxW(hDlg, we, L"Loi", MB_ICONERROR);
                delete[] we;
            }
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static bool ShowTacGiaDlg(HWND hParent, TacGia* existing)
{
    const int DLG_W = 280, DLG_H = 260;
    const int LBL_W = 55, EDT_X = 60, EDT_W = 210;

    MemDialogBuilder mb;
    mb.addWord(1); mb.addWord(0xFFFF); mb.addDWord(0);
    mb.addDWord(WS_EX_DLGMODALFRAME);
    mb.addDWord(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_CAPTION | WS_SYSMENU | WS_POPUP | WS_VISIBLE);
    mb.addWord(18);
    mb.addWord(0); mb.addWord(0);
    mb.addWord(DLG_W); mb.addWord(DLG_H);
    mb.addWord(0); mb.addWord(0);
    mb.addString(existing ? L"Sua thong tin Tac gia" : L"Them Tac gia moi");
    mb.addWord(9); mb.addWord(400); mb.addWord(0);
    mb.addString(L"Segoe UI");

    auto addCtrl = [&](DWORD style, DWORD exStyle, int x, int y, int w, int h, WORD id, const wchar_t* cls, const wchar_t* text) {
        mb.align(4);
        mb.addDWord(0); mb.addDWord(exStyle); mb.addDWord(style);
        mb.addWord((WORD)x); mb.addWord((WORD)y); mb.addWord((WORD)w); mb.addWord((WORD)h);
        mb.addDWord(id);
        mb.addString(cls); mb.addString(text); mb.addWord(0);
    };

    int y = 10;
    const wchar_t* labels[] = { L"Ma TG:", L"Ho ten:", L"Hoc vi:", L"Linh vuc:", L"Don vi:", L"Email:", L"SDT:", L"Dia chi:" };
    int ids[] = { IDC_TG_MA, IDC_TG_TEN, IDC_TG_HOCVI, IDC_TG_LINHVUC, IDC_TG_DONVI, IDC_TG_EMAIL, IDC_TG_SDT, IDC_TG_DIACHI };
    for (int i = 0; i < 8; i++) {
        addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", labels[i]);
        addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, EDT_X, y-2, EDT_W, 14, ids[i], L"EDIT", L"");
        y += 20;
    }
    y += 5;
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON, 0, DLG_W/2-80, y, 70, 18, IDOK, L"BUTTON", L"Luu");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP, 0, DLG_W/2+10, y, 70, 18, IDCANCEL, L"BUTTON", L"Huy");

    INT_PTR result = DialogBoxIndirectParamW(g_hInst, (LPCDLGTEMPLATEW)mb.buf, hParent, DlgTacGiaProc, (LPARAM)existing);
    return result == IDOK;
}

static TapChi* g_editTapChi = nullptr;

static INT_PTR CALLBACK DlgTapChiProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG:
        g_editTapChi = (TapChi*)lp;
        if (g_editTapChi) {
            SetEditFromString(hDlg, IDC_TC_MA, g_editTapChi->getMaTapChi());
            EnableWindow(GetDlgItem(hDlg, IDC_TC_MA), FALSE);
            SetEditFromString(hDlg, IDC_TC_TEN, g_editTapChi->getTenTapChi());
            SetEditFromString(hDlg, IDC_TC_LOAI, g_editTapChi->getLoaiTapChi());
            SetEditFromString(hDlg, IDC_TC_NXB, g_editTapChi->getNXB());
        }
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wp) == IDOK) {
            String ma = GetEditText(hDlg, IDC_TC_MA).trim();
            if (ma.empty()) {
                MessageBoxW(hDlg, L"Ma tap chi khong duoc de trong!", L"Loi", MB_ICONERROR);
                return TRUE;
            }
            ma = DinhDang::chuanHoaMa(ma, "TC");
            String ten = GetEditText(hDlg, IDC_TC_TEN).trim();
            String loai = GetEditText(hDlg, IDC_TC_LOAI).trim();
            String nxb = GetEditText(hDlg, IDC_TC_NXB).trim();

            if (!g_editTapChi && TapChi::timID(ma)) {
                int ret = MessageBoxW(hDlg, L"Ma tap chi da ton tai. Ghi de?", L"Xac nhan", MB_YESNO | MB_ICONQUESTION);
                if (ret != IDYES) return TRUE;
            }

            try {
                TapChi tc(ma, ten, loai, nxb);
                TapChi::ghiDeHoacThem(tc);
                g_dbThayDoi = true;
                MessageBoxW(hDlg, L"Da luu tap chi thanh cong!", L"Thanh cong", MB_ICONINFORMATION);
                EndDialog(hDlg, IDOK);
            } catch (const LoiNgoaiLe& e) {
                wchar_t* we = StringToWide(e.what());
                MessageBoxW(hDlg, we, L"Loi", MB_ICONERROR);
                delete[] we;
            }
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static bool ShowTapChiDlg(HWND hParent, TapChi* existing)
{
    const int DLG_W = 280, DLG_H = 150;
    const int LBL_W = 55, EDT_X = 60, EDT_W = 210;

    MemDialogBuilder mb;
    mb.addWord(1); mb.addWord(0xFFFF); mb.addDWord(0);
    mb.addDWord(WS_EX_DLGMODALFRAME);
    mb.addDWord(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_CAPTION | WS_SYSMENU | WS_POPUP | WS_VISIBLE);
    mb.addWord(10);
    mb.addWord(0); mb.addWord(0);
    mb.addWord(DLG_W); mb.addWord(DLG_H);
    mb.addWord(0); mb.addWord(0);
    mb.addString(existing ? L"Sua thong tin Tap chi" : L"Them Tap chi moi");
    mb.addWord(9); mb.addWord(400); mb.addWord(0);
    mb.addString(L"Segoe UI");

    auto addCtrl = [&](DWORD style, DWORD exStyle, int x, int y, int w, int h, WORD id, const wchar_t* cls, const wchar_t* text) {
        mb.align(4);
        mb.addDWord(0); mb.addDWord(exStyle); mb.addDWord(style);
        mb.addWord((WORD)x); mb.addWord((WORD)y); mb.addWord((WORD)w); mb.addWord((WORD)h);
        mb.addDWord(id);
        mb.addString(cls); mb.addString(text); mb.addWord(0);
    };

    int y = 10;
    const wchar_t* labels[] = { L"Ma TC:", L"Ten TC:", L"Loai TC:", L"NXB:" };
    int ids[] = { IDC_TC_MA, IDC_TC_TEN, IDC_TC_LOAI, IDC_TC_NXB };
    for (int i = 0; i < 4; i++) {
        addCtrl(WS_CHILD|WS_VISIBLE|SS_RIGHT, 0, 5, y, LBL_W, 10, 0xFFFF, L"STATIC", labels[i]);
        addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, EDT_X, y-2, EDT_W, 14, ids[i], L"EDIT", L"");
        y += 20;
    }
    y += 5;
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON, 0, DLG_W/2-80, y, 70, 18, IDOK, L"BUTTON", L"Luu");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP, 0, DLG_W/2+10, y, 70, 18, IDCANCEL, L"BUTTON", L"Huy");

    INT_PTR result = DialogBoxIndirectParamW(g_hInst, (LPCDLGTEMPLATEW)mb.buf, hParent, DlgTapChiProc, (LPARAM)existing);
    return result == IDOK;
}

static INT_PTR CALLBACK DlgChiTietBBProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_INITDIALOG: {
        BaiBaoKH* bb = (BaiBaoKH*)lp;
        if (!bb) { EndDialog(hDlg, 0); return TRUE; }

        String info = String("Ma bai bao: ") + bb->getMaBaiBao() + "\r\n";
        info = info + "Ten bai bao: " + (bb->getTenBaiBao().empty() ? String("(chua cap nhat)") : bb->getTenBaiBao()) + "\r\n";
        info = info + "So xuat ban: " + (bb->getSoxuatban() > 0 ? String::fromInt(bb->getSoxuatban()) : String("-")) + "\r\n";
        info = info + "Tap xuat ban: " + (bb->getTapxuatban() > 0 ? String::fromInt(bb->getTapxuatban()) : String("-")) + "\r\n";
        info = info + "Nam xuat ban: " + (bb->getNamxuatban() > 0 ? String::fromInt(bb->getNamxuatban()) : String("-")) + "\r\n";
        info = info + "\r\n--- TAP CHI ---\r\n";
        const TapChi* tc = bb->getTapChi();
        if (tc) {
            info = info + "Ma TC: " + tc->getMaTapChi() + "\r\n";
            info = info + "Ten TC: " + tc->getTenTapChi() + "\r\n";
            info = info + "Loai: " + tc->getLoaiTapChi() + "\r\n";
            info = info + "NXB: " + tc->getNXB() + "\r\n";
        } else {
            info = info + "(Chua co thong tin tap chi)\r\n";
        }
        info = info + "\r\n--- TAC GIA (" + String::fromInt(bb->getSoTacGia()) + " nguoi) ---\r\n";
        for (int i = 0; i < bb->getSoTacGia(); i++) {
            const TacGia* tg = bb->getTacGia(i);
            info = info + String::fromInt(i + 1) + ". [" + bb->getMaTacGia(i) + "] ";
            if (tg) {
                info = info + tg->getHoTen() + " (" + tg->getHocVi() + ")";
            } else {
                info = info + "(Chua co ho so)";
            }
            info = info + " - Vai tro: " + bb->getVaiTro(i) + "\r\n";
        }

        SetEditFromString(hDlg, 3001, info);
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK || LOWORD(wp) == IDCANCEL) {
            EndDialog(hDlg, 0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void ShowChiTietBaiBaoDlg(HWND hParent, BaiBaoKH* bb)
{
    const int DLG_W = 300, DLG_H = 250;
    MemDialogBuilder mb;
    mb.addWord(1); mb.addWord(0xFFFF); mb.addDWord(0);
    mb.addDWord(WS_EX_DLGMODALFRAME);
    mb.addDWord(DS_SETFONT | DS_MODALFRAME | DS_CENTER | WS_CAPTION | WS_SYSMENU | WS_POPUP | WS_VISIBLE);
    mb.addWord(2);
    mb.addWord(0); mb.addWord(0);
    mb.addWord(DLG_W); mb.addWord(DLG_H);
    mb.addWord(0); mb.addWord(0);
    mb.addString(L"Chi tiet Bai bao");
    mb.addWord(9); mb.addWord(400); mb.addWord(0);
    mb.addString(L"Segoe UI");

    auto addCtrl = [&](DWORD style, DWORD exStyle, int x, int y, int w, int h, WORD id, const wchar_t* cls, const wchar_t* text) {
        mb.align(4);
        mb.addDWord(0); mb.addDWord(exStyle); mb.addDWord(style);
        mb.addWord((WORD)x); mb.addWord((WORD)y); mb.addWord((WORD)w); mb.addWord((WORD)h);
        mb.addDWord(id);
        mb.addString(cls); mb.addString(text); mb.addWord(0);
    };

    addCtrl(WS_CHILD|WS_VISIBLE|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL, WS_EX_CLIENTEDGE, 5, 5, DLG_W-10, DLG_H-30, 3001, L"EDIT", L"");
    addCtrl(WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_DEFPUSHBUTTON, 0, DLG_W/2-35, DLG_H-22, 70, 16, IDOK, L"BUTTON", L"Dong");

    DialogBoxIndirectParamW(g_hInst, (LPCDLGTEMPLATEW)mb.buf, hParent, DlgChiTietBBProc, (LPARAM)bb);
}

static void DoTimKiem(HWND hParent, int tieuChi, const String& tuKhoa, HWND hList)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    int stt = 0;

    for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
        bool match = false;
        switch (tieuChi) {
        case 0:
            match = p->getMaBaiBao().containsIgnoreCase(tuKhoa);
            break;
        case 1:
            match = p->getTenBaiBao().containsIgnoreCase(tuKhoa);
            break;
        case 2:
            for (int i = 0; i < p->getSoTacGia(); i++) {
                if (p->getMaTacGia(i).containsIgnoreCase(tuKhoa)) { match = true; break; }
            }
            break;
        case 3:
            match = p->getMaTapChi().containsIgnoreCase(tuKhoa);
            break;
        case 4:
            match = p->getTenTapChiTomTat().containsIgnoreCase(tuKhoa);
            break;
        case 5:
        {
            const TapChi* tc = p->getTapChi();
            if (tc) match = tc->getNXB().containsIgnoreCase(tuKhoa);
            break;
        }
        case 6:
        {
            String namStr = String::fromInt(p->getNamxuatban());
            match = namStr.containsIgnoreCase(tuKhoa);
            break;
        }
        }

        if (match) {
            wchar_t* wStt = StringToWide(String::fromInt(++stt));
            int row = LV_AddItem(hList, stt - 1, wStt);
            delete[] wStt;
            LV_SetSubItemStr(hList, row, 1, p->getMaBaiBao());
            LV_SetSubItemStr(hList, row, 2, p->getTenBaiBao().empty() ? String("-") : p->getTenBaiBao());
            LV_SetSubItemStr(hList, row, 3, p->getMaTapChi().empty() ? String("-") : p->getMaTapChi());
            LV_SetSubItemStr(hList, row, 4, p->getNamxuatban() > 0 ? String::fromInt(p->getNamxuatban()) : String("-"));
            LV_SetSubItemStr(hList, row, 5, p->getDanhSachTenTacGia());
        }
    }

    wchar_t msg[128];
    wsprintfW(msg, L"Tim thay %d ket qua.", stt);
    MessageBoxW(hParent, msg, L"Ket qua tim kiem", MB_ICONINFORMATION);
}

static void DoThongKe(HWND hList, int loai)
{
    SendMessageW(hList, LVM_DELETEALLITEMS, 0, 0);
    while (SendMessageW(hList, LVM_DELETECOLUMN, 0, 0));

    if (loai == 0) {
        LV_AddColumn(hList, 0, L"STT", 40);
        LV_AddColumn(hList, 1, L"Nam xuat ban", 100);
        LV_AddColumn(hList, 2, L"So bai bao", 100);

        int years[200]; int counts[200]; int nYears = 0;
        for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
            int nam = p->getNamxuatban();
            if (nam <= 0) continue;
            int found = -1;
            for (int i = 0; i < nYears; i++) {
                if (years[i] == nam) { found = i; break; }
            }
            if (found >= 0) counts[found]++;
            else if (nYears < 200) { years[nYears] = nam; counts[nYears] = 1; nYears++; }
        }
        for (int i = 0; i < nYears - 1; i++)
            for (int j = i + 1; j < nYears; j++)
                if (years[i] > years[j]) {
                    int t = years[i]; years[i] = years[j]; years[j] = t;
                    t = counts[i]; counts[i] = counts[j]; counts[j] = t;
                }
        for (int i = 0; i < nYears; i++) {
            wchar_t* ws = StringToWide(String::fromInt(i + 1));
            int row = LV_AddItem(hList, i, ws); delete[] ws;
            LV_SetSubItemStr(hList, row, 1, String::fromInt(years[i]));
            LV_SetSubItemStr(hList, row, 2, String::fromInt(counts[i]));
        }
    } else if (loai == 1) {
        LV_AddColumn(hList, 0, L"STT", 40);
        LV_AddColumn(hList, 1, L"Loai tap chi", 150);
        LV_AddColumn(hList, 2, L"So bai bao", 100);

        String loais[50]; int lcounts[50]; int nLoais = 0;
        for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
            const TapChi* tc = p->getTapChi();
            String l = tc ? tc->getLoaiTapChi() : String("(Khong ro)");
            if (l.empty()) l = "(Khong ro)";
            int found = -1;
            for (int i = 0; i < nLoais; i++) {
                if (loais[i].equalsIgnoreCase(l)) { found = i; break; }
            }
            if (found >= 0) lcounts[found]++;
            else if (nLoais < 50) { loais[nLoais] = l; lcounts[nLoais] = 1; nLoais++; }
        }
        for (int i = 0; i < nLoais; i++) {
            wchar_t* ws = StringToWide(String::fromInt(i + 1));
            int row = LV_AddItem(hList, i, ws); delete[] ws;
            LV_SetSubItemStr(hList, row, 1, loais[i]);
            LV_SetSubItemStr(hList, row, 2, String::fromInt(lcounts[i]));
        }
    } else if (loai == 2) {
        LV_AddColumn(hList, 0, L"STT", 40);
        LV_AddColumn(hList, 1, L"Nha xuat ban", 200);
        LV_AddColumn(hList, 2, L"So bai bao", 100);

        String nxbs[50]; int ncounts[50]; int nNXBs = 0;
        for (BaiBaoKH* p = BaiBaoKH::getHead(); p; p = p->getNext()) {
            const TapChi* tc = p->getTapChi();
            String n = tc ? tc->getNXB() : String("(Khong ro)");
            if (n.empty()) n = "(Khong ro)";
            int found = -1;
            for (int i = 0; i < nNXBs; i++) {
                if (nxbs[i].equalsIgnoreCase(n)) { found = i; break; }
            }
            if (found >= 0) ncounts[found]++;
            else if (nNXBs < 50) { nxbs[nNXBs] = n; ncounts[nNXBs] = 1; nNXBs++; }
        }
        for (int i = 0; i < nNXBs; i++) {
            wchar_t* ws = StringToWide(String::fromInt(i + 1));
            int row = LV_AddItem(hList, i, ws); delete[] ws;
            LV_SetSubItemStr(hList, row, 1, nxbs[i]);
            LV_SetSubItemStr(hList, row, 2, String::fromInt(ncounts[i]));
        }
    } else {
        LV_AddColumn(hList, 0, L"STT", 40);
        LV_AddColumn(hList, 1, L"Ma TG", 60);
        LV_AddColumn(hList, 2, L"Ho ten", 150);
        LV_AddColumn(hList, 3, L"So bai bao", 80);

        int stt = 0;
        for (TacGia* tg = TacGia::getHead(); tg; tg = tg->getNext()) {
            int soBB = BaiBaoKH::demBaiBaoCuaTacGia(tg->getMaTacGia());
            wchar_t* ws = StringToWide(String::fromInt(++stt));
            int row = LV_AddItem(hList, stt - 1, ws); delete[] ws;
            LV_SetSubItemStr(hList, row, 1, tg->getMaTacGia());
            LV_SetSubItemStr(hList, row, 2, tg->getHoTen().empty() ? String("-") : tg->getHoTen());
            LV_SetSubItemStr(hList, row, 3, String::fromInt(soBB));
        }
    }
}

static LRESULT CALLBACK PageWndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_COMMAND) {
        return SendMessageW(g_hMainWnd, msg, wp, lp);
    }
    return DefWindowProcW(hWnd, msg, wp, lp);
}

static HWND CreateListView(HWND hParent, int id, int x, int y, int w, int h)
{
    HWND hList = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        x, y, w, h, hParent, (HMENU)(LONG_PTR)id, g_hInst, NULL);
    ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);
    if (g_hFont) SendMessageW(hList, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hList;
}

static HWND CreateButton(HWND hParent, int id, const wchar_t* text, int x, int y, int w, int h)
{
    HWND hBtn = CreateWindowExW(0, L"BUTTON", text,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        x, y, w, h, hParent, (HMENU)(LONG_PTR)id, g_hInst, NULL);
    if (g_hFont) SendMessageW(hBtn, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hBtn;
}

static HWND CreateLabel(HWND hParent, const wchar_t* text, int x, int y, int w, int h)
{
    HWND hLbl = CreateWindowExW(0, L"STATIC", text,
        WS_CHILD | WS_VISIBLE,
        x, y, w, h, hParent, NULL, g_hInst, NULL);
    if (g_hFont) SendMessageW(hLbl, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hLbl;
}

static HWND CreateEdit(HWND hParent, int id, int x, int y, int w, int h)
{
    HWND hEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        x, y, w, h, hParent, (HMENU)(LONG_PTR)id, g_hInst, NULL);
    if (g_hFont) SendMessageW(hEdit, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hEdit;
}

static HWND CreateComboBox(HWND hParent, int id, int x, int y, int w, int h)
{
    HWND hCmb = CreateWindowExW(0, L"COMBOBOX", L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST,
        x, y, w, h, hParent, (HMENU)(LONG_PTR)id, g_hInst, NULL);
    if (g_hFont) SendMessageW(hCmb, WM_SETFONT, (WPARAM)g_hFont, TRUE);
    return hCmb;
}

static void CreatePageBaiBao(HWND hParent, RECT rc)
{
    int pw = rc.right - rc.left;
    int ph = rc.bottom - rc.top;
    g_hPageBB = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD | WS_VISIBLE, rc.left, rc.top, pw, ph, hParent, NULL, g_hInst, NULL);
    SetWindowLongPtrW(g_hPageBB, GWLP_WNDPROC, (LONG_PTR)PageWndProc);

    int btnY = 5;
    int btnW = 100, btnH = 28, gap = 8;
    CreateButton(g_hPageBB, BTN_BB_THEM, L"\x2795 Them moi", 5, btnY, btnW, btnH);
    CreateButton(g_hPageBB, BTN_BB_SUA, L"\x270E Sua", 5 + (btnW+gap), btnY, btnW-20, btnH);
    CreateButton(g_hPageBB, BTN_BB_XOA, L"\x2716 Xoa", 5 + 2*(btnW+gap)-20, btnY, btnW-20, btnH);
    CreateButton(g_hPageBB, BTN_BB_CHITIET, L"Chi tiet", 5 + 3*(btnW+gap)-40, btnY, btnW, btnH);
    CreateButton(g_hPageBB, BTN_BB_REFRESH, L"\x21BB Lam moi", 5 + 4*(btnW+gap)-40, btnY, btnW, btnH);

    CreateButton(g_hPageBB, BTN_FILE_NHAP, L"Nhap file", pw - 240, btnY, btnW+10, btnH);
    CreateButton(g_hPageBB, BTN_FILE_XUAT, L"Xuat file", pw - 125, btnY, btnW+10, btnH);

    HWND hList = CreateListView(g_hPageBB, LV_BAIBAO, 5, btnY + btnH + 5, pw - 10, ph - btnH - 15);
    LV_AddColumn(hList, 0, L"STT", 40);
    LV_AddColumn(hList, 1, L"Ma BB", 60);
    LV_AddColumn(hList, 2, L"Ten bai bao", 180);
    LV_AddColumn(hList, 3, L"Ma TC", 55);
    LV_AddColumn(hList, 4, L"Ten tap chi", 130);
    LV_AddColumn(hList, 5, L"Loai TC", 80);
    LV_AddColumn(hList, 6, L"So", 40);
    LV_AddColumn(hList, 7, L"Tap", 40);
    LV_AddColumn(hList, 8, L"Nam", 50);
    LV_AddColumn(hList, 9, L"Tac gia", 180);

    RefreshBaiBaoList(hList);
}

static void CreatePageTacGia(HWND hParent, RECT rc)
{
    int pw = rc.right - rc.left;
    int ph = rc.bottom - rc.top;
    g_hPageTG = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD, rc.left, rc.top, pw, ph, hParent, NULL, g_hInst, NULL);
    SetWindowLongPtrW(g_hPageTG, GWLP_WNDPROC, (LONG_PTR)PageWndProc);

    int btnY = 5, btnW = 100, btnH = 28, gap = 8;
    CreateButton(g_hPageTG, BTN_TG_THEM, L"\x2795 Them moi", 5, btnY, btnW, btnH);
    CreateButton(g_hPageTG, BTN_TG_SUA, L"\x270E Sua", 5 + (btnW+gap), btnY, btnW-20, btnH);
    CreateButton(g_hPageTG, BTN_TG_XOA, L"\x2716 Xoa", 5 + 2*(btnW+gap)-20, btnY, btnW-20, btnH);
    CreateButton(g_hPageTG, BTN_TG_REFRESH, L"\x21BB Lam moi", 5 + 3*(btnW+gap)-40, btnY, btnW, btnH);

    HWND hList = CreateListView(g_hPageTG, LV_TACGIA, 5, btnY + btnH + 5, pw - 10, ph - btnH - 15);
    LV_AddColumn(hList, 0, L"STT", 40);
    LV_AddColumn(hList, 1, L"Ma TG", 60);
    LV_AddColumn(hList, 2, L"Ho ten", 140);
    LV_AddColumn(hList, 3, L"Hoc vi", 80);
    LV_AddColumn(hList, 4, L"Linh vuc", 120);
    LV_AddColumn(hList, 5, L"Don vi", 130);
    LV_AddColumn(hList, 6, L"Email", 150);
    LV_AddColumn(hList, 7, L"SDT", 100);
    LV_AddColumn(hList, 8, L"So BB", 50);

    RefreshTacGiaList(hList);
}

static void CreatePageTapChi(HWND hParent, RECT rc)
{
    int pw = rc.right - rc.left;
    int ph = rc.bottom - rc.top;
    g_hPageTC = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD, rc.left, rc.top, pw, ph, hParent, NULL, g_hInst, NULL);
    SetWindowLongPtrW(g_hPageTC, GWLP_WNDPROC, (LONG_PTR)PageWndProc);

    int btnY = 5, btnW = 100, btnH = 28, gap = 8;
    CreateButton(g_hPageTC, BTN_TC_THEM, L"\x2795 Them moi", 5, btnY, btnW, btnH);
    CreateButton(g_hPageTC, BTN_TC_SUA, L"\x270E Sua", 5 + (btnW+gap), btnY, btnW-20, btnH);
    CreateButton(g_hPageTC, BTN_TC_XOA, L"\x2716 Xoa", 5 + 2*(btnW+gap)-20, btnY, btnW-20, btnH);
    CreateButton(g_hPageTC, BTN_TC_REFRESH, L"\x21BB Lam moi", 5 + 3*(btnW+gap)-40, btnY, btnW, btnH);

    HWND hList = CreateListView(g_hPageTC, LV_TAPCHI, 5, btnY + btnH + 5, pw - 10, ph - btnH - 15);
    LV_AddColumn(hList, 0, L"STT", 40);
    LV_AddColumn(hList, 1, L"Ma TC", 60);
    LV_AddColumn(hList, 2, L"Ten tap chi", 200);
    LV_AddColumn(hList, 3, L"Loai tap chi", 120);
    LV_AddColumn(hList, 4, L"Nha xuat ban", 200);
    LV_AddColumn(hList, 5, L"So BB", 60);

    RefreshTapChiList(hList);
}

static void CreatePageTimKiem(HWND hParent, RECT rc)
{
    int pw = rc.right - rc.left;
    int ph = rc.bottom - rc.top;
    g_hPageTK = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD, rc.left, rc.top, pw, ph, hParent, NULL, g_hInst, NULL);
    SetWindowLongPtrW(g_hPageTK, GWLP_WNDPROC, (LONG_PTR)PageWndProc);

    int y = 8;
    CreateLabel(g_hPageTK, L"Tieu chi:", 5, y + 3, 55, 20);
    HWND hCmb = CreateComboBox(g_hPageTK, CMB_TK_TIEUCHI, 65, y, 150, 200);
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Ma bai bao");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Ten bai bao");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Ma tac gia");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Ma tap chi");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Ten tap chi");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Nha xuat ban");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Nam xuat ban");
    SendMessageW(hCmb, CB_SETCURSEL, 0, 0);

    CreateLabel(g_hPageTK, L"Tu khoa:", 225, y + 3, 55, 20);
    CreateEdit(g_hPageTK, EDT_TK_TUKHOA, 285, y, 200, 24);
    CreateButton(g_hPageTK, BTN_TK_TIMKIEM, L"Tim kiem", 495, y, 100, 26);

    HWND hList = CreateListView(g_hPageTK, LV_TIMKIEM, 5, y + 32, pw - 10, ph - y - 40);
    LV_AddColumn(hList, 0, L"STT", 40);
    LV_AddColumn(hList, 1, L"Ma BB", 60);
    LV_AddColumn(hList, 2, L"Ten bai bao", 200);
    LV_AddColumn(hList, 3, L"Ma TC", 60);
    LV_AddColumn(hList, 4, L"Nam", 60);
    LV_AddColumn(hList, 5, L"Tac gia", 200);
}

static void CreatePageThongKe(HWND hParent, RECT rc)
{
    int pw = rc.right - rc.left;
    int ph = rc.bottom - rc.top;
    g_hPageTke = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD, rc.left, rc.top, pw, ph, hParent, NULL, g_hInst, NULL);
    SetWindowLongPtrW(g_hPageTke, GWLP_WNDPROC, (LONG_PTR)PageWndProc);

    int y = 8;
    CreateLabel(g_hPageTke, L"Thong ke theo:", 5, y + 3, 90, 20);
    HWND hCmb = CreateComboBox(g_hPageTke, CMB_TK_LOAITK, 100, y, 150, 200);
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Nam xuat ban");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Loai tap chi");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Nha xuat ban");
    SendMessageW(hCmb, CB_ADDSTRING, 0, (LPARAM)L"Tac gia");
    SendMessageW(hCmb, CB_SETCURSEL, 0, 0);

    CreateButton(g_hPageTke, BTN_TK_THONGKE, L"Thong ke", 260, y, 100, 26);

    CreateListView(g_hPageTke, LV_THONGKE, 5, y + 32, pw - 10, ph - y - 40);
}

static void ShowTabPage(int idx)
{
    ShowWindow(g_hPageBB, idx == 0 ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hPageTG, idx == 1 ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hPageTC, idx == 2 ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hPageTK, idx == 3 ? SW_SHOW : SW_HIDE);
    ShowWindow(g_hPageTke, idx == 4 ? SW_SHOW : SW_HIDE);
}

static void DoNhapFile(HWND hParent)
{
    try {
        int n = File::docHeThong(FILE_TACGIA_MD, FILE_TAPCHI_MD, FILE_BAIBAO_MD);
        g_dbThayDoi = false;

        wchar_t msg[256];
        wsprintfW(msg, L"Da nhap thanh cong:\n- %d tac gia\n- %d tap chi\n- %d bai bao",
                  TacGia::getSize(), TapChi::getSize(), n);
        MessageBoxW(hParent, msg, L"Nhap du lieu thanh cong", MB_ICONINFORMATION);

        RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
        RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
        RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
    } catch (const LoiNgoaiLe& e) {
        wchar_t* we = StringToWide(e.what());
        MessageBoxW(hParent, we, L"Loi nhap file", MB_ICONERROR);
        delete[] we;
    }
}

static void DoXuatFile(HWND hParent)
{
    try {
        String fTG = File::chuanHoaTenFileXuat("tacgia.txt");
        String fTC = File::chuanHoaTenFileXuat("tapchi.txt");
        String fBB = File::chuanHoaTenFileXuat("baibao.txt");
        int n = File::xuatHeThong(fTG, fTC, fBB);
        g_dbThayDoi = false;

        wchar_t msg[256];
        wsprintfW(msg, L"Da xuat du lieu thanh cong tai /records:\n- %d tac gia\n- %d tap chi\n- %d bai bao",
                  TacGia::getSize(), TapChi::getSize(), n);
        MessageBoxW(hParent, msg, L"Xuat du lieu thanh cong", MB_ICONINFORMATION);
        UpdateStatusBar();
    } catch (const LoiNgoaiLe& e) {
        wchar_t* we = StringToWide(e.what());
        MessageBoxW(hParent, we, L"Loi xuat file", MB_ICONERROR);
        delete[] we;
    }
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_CREATE: {
        g_hFont = CreateFontW(-14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        g_hFontBold = CreateFontW(-14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

        RECT rc;
        GetClientRect(hWnd, &rc);
        g_hTab = CreateWindowExW(0, WC_TABCONTROLW, L"",
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | TCS_TABS,
            0, 0, rc.right, rc.bottom - 24, hWnd, (HMENU)TAB_MAIN, g_hInst, NULL);
        SendMessageW(g_hTab, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        TCITEMW tie;
        tie.mask = TCIF_TEXT;
        tie.pszText = (LPWSTR)L"\U0001F4D1 Bai bao KH";   tie.iImage = -1;
        SendMessageW(g_hTab, TCM_INSERTITEMW, 0, (LPARAM)&tie);
        tie.pszText = (LPWSTR)L"\U0001F464 Tac gia";
        SendMessageW(g_hTab, TCM_INSERTITEMW, 1, (LPARAM)&tie);
        tie.pszText = (LPWSTR)L"\U0001F4DA Tap chi";
        SendMessageW(g_hTab, TCM_INSERTITEMW, 2, (LPARAM)&tie);
        tie.pszText = (LPWSTR)L"\U0001F50D Tim kiem";
        SendMessageW(g_hTab, TCM_INSERTITEMW, 3, (LPARAM)&tie);
        tie.pszText = (LPWSTR)L"\U0001F4CA Thong ke";
        SendMessageW(g_hTab, TCM_INSERTITEMW, 4, (LPARAM)&tie);

        RECT tabRC;
        GetClientRect(g_hTab, &tabRC);
        SendMessageW(g_hTab, TCM_ADJUSTRECT, FALSE, (LPARAM)&tabRC);

        g_hStatus = CreateWindowExW(0, STATUSCLASSNAMEW, L"",
            WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
            0, 0, 0, 0, hWnd, (HMENU)IDC_STATUSBAR, g_hInst, NULL);
        SendMessageW(g_hStatus, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        CreatePageBaiBao(g_hTab, tabRC);
        CreatePageTacGia(g_hTab, tabRC);
        CreatePageTapChi(g_hTab, tabRC);
        CreatePageTimKiem(g_hTab, tabRC);
        CreatePageThongKe(g_hTab, tabRC);

        ShowTabPage(0);
        UpdateStatusBar();
        return 0;
    }

    case WM_SIZE: {
        RECT rc;
        GetClientRect(hWnd, &rc);
        MoveWindow(g_hTab, 0, 0, rc.right, rc.bottom - 24, TRUE);
        SendMessageW(g_hStatus, WM_SIZE, 0, 0);
        return 0;
    }

    case WM_NOTIFY: {
        NMHDR* nmhdr = (NMHDR*)lp;
        if (nmhdr->idFrom == TAB_MAIN && nmhdr->code == TCN_SELCHANGE) {
            int idx = (int)SendMessageW(g_hTab, TCM_GETCURSEL, 0, 0);
            ShowTabPage(idx);
        }
        if (nmhdr->code == NM_DBLCLK) {
            if (nmhdr->idFrom == LV_BAIBAO) {
                int sel = LV_GetSelected(GetDlgItem(g_hPageBB, LV_BAIBAO));
                if (sel >= 0) {
                    String ma = LV_GetItemText(GetDlgItem(g_hPageBB, LV_BAIBAO), sel, 1);
                    BaiBaoKH* bb = BaiBaoKH::timID(ma);
                    if (bb) ShowChiTietBaiBaoDlg(hWnd, bb);
                }
            }
        }
        return 0;
    }

    case WM_COMMAND: {
        int id = LOWORD(wp);

        if (id == BTN_BB_THEM) {
            if (ShowBaiBaoDlg(hWnd, nullptr)) {
                RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
                RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
                RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
            }
        }
        else if (id == BTN_BB_SUA) {
            HWND hList = GetDlgItem(g_hPageBB, LV_BAIBAO);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon bai bao can sua!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            BaiBaoKH* bb = BaiBaoKH::timID(ma);
            if (bb && ShowBaiBaoDlg(hWnd, bb)) {
                RefreshBaiBaoList(hList);
                RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
                RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
            }
        }
        else if (id == BTN_BB_XOA) {
            HWND hList = GetDlgItem(g_hPageBB, LV_BAIBAO);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon bai bao can xoa!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            wchar_t* wma = StringToWide(String("Xac nhan xoa bai bao '") + ma + "'?");
            if (MessageBoxW(hWnd, wma, L"Xac nhan xoa", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                try {
                    BaiBaoKH::removeID(ma);
                    g_dbThayDoi = true;
                    RefreshBaiBaoList(hList);
                    RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
                    RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
                } catch (const LoiNgoaiLe& e) {
                    wchar_t* we = StringToWide(e.what());
                    MessageBoxW(hWnd, we, L"Loi", MB_ICONERROR);
                    delete[] we;
                }
            }
            delete[] wma;
        }
        else if (id == BTN_BB_CHITIET) {
            HWND hList = GetDlgItem(g_hPageBB, LV_BAIBAO);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon bai bao!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            BaiBaoKH* bb = BaiBaoKH::timID(ma);
            if (bb) ShowChiTietBaiBaoDlg(hWnd, bb);
        }
        else if (id == BTN_BB_REFRESH) {
            RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
        }

        else if (id == BTN_TG_THEM) {
            if (ShowTacGiaDlg(hWnd, nullptr))
                RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
        }
        else if (id == BTN_TG_SUA) {
            HWND hList = GetDlgItem(g_hPageTG, LV_TACGIA);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon tac gia can sua!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            TacGia* tg = TacGia::timID(ma);
            if (tg && ShowTacGiaDlg(hWnd, tg)) {
                RefreshTacGiaList(hList);
                RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
            }
        }
        else if (id == BTN_TG_XOA) {
            HWND hList = GetDlgItem(g_hPageTG, LV_TACGIA);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon tac gia can xoa!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);

            String maBBLoi;
            if (BaiBaoKH::coBaiBaoChiCoTacGia(ma, maBBLoi)) {
                wchar_t* we = StringToWide(String("Khong the xoa! Bai bao '") + maBBLoi + "' chi co duy nhat tac gia nay.");
                MessageBoxW(hWnd, we, L"Loi", MB_ICONERROR);
                delete[] we;
                break;
            }

            int soBB = BaiBaoKH::demBaiBaoCuaTacGia(ma);
            String hoi = soBB > 0
                ? (String("Tac gia dang gop mat trong ") + String::fromInt(soBB) + " bai bao. Xac nhan xoa va go khoi cac bai bao?")
                : (String("Xac nhan xoa tac gia '") + ma + "'?");
            wchar_t* whoi = StringToWide(hoi);
            if (MessageBoxW(hWnd, whoi, L"Xac nhan xoa", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                BaiBaoKH::goBoTacGiaKhoiTatCaBaiBao(ma);
                TacGia::removeID(ma);
                g_dbThayDoi = true;
                RefreshTacGiaList(hList);
                RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
            }
            delete[] whoi;
        }
        else if (id == BTN_TG_REFRESH) {
            RefreshTacGiaList(GetDlgItem(g_hPageTG, LV_TACGIA));
        }

        else if (id == BTN_TC_THEM) {
            if (ShowTapChiDlg(hWnd, nullptr))
                RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
        }
        else if (id == BTN_TC_SUA) {
            HWND hList = GetDlgItem(g_hPageTC, LV_TAPCHI);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon tap chi can sua!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            TapChi* tc = TapChi::timID(ma);
            if (tc && ShowTapChiDlg(hWnd, tc)) {
                RefreshTapChiList(hList);
                RefreshBaiBaoList(GetDlgItem(g_hPageBB, LV_BAIBAO));
            }
        }
        else if (id == BTN_TC_XOA) {
            HWND hList = GetDlgItem(g_hPageTC, LV_TAPCHI);
            int sel = LV_GetSelected(hList);
            if (sel < 0) { MessageBoxW(hWnd, L"Vui long chon tap chi can xoa!", L"Thong bao", MB_ICONWARNING); break; }
            String ma = LV_GetItemText(hList, sel, 1);
            int soBB = BaiBaoKH::demBaiBaoCuaTapChi(ma);
            if (soBB > 0) {
                wchar_t* we = StringToWide(String("Khong the xoa! Dang co ") + String::fromInt(soBB) + " bai bao tham chieu tap chi nay.");
                MessageBoxW(hWnd, we, L"Loi", MB_ICONERROR);
                delete[] we;
                break;
            }
            wchar_t* whoi = StringToWide(String("Xac nhan xoa tap chi '") + ma + "'?");
            if (MessageBoxW(hWnd, whoi, L"Xac nhan xoa", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                TapChi::removeID(ma);
                g_dbThayDoi = true;
                RefreshTapChiList(hList);
            }
            delete[] whoi;
        }
        else if (id == BTN_TC_REFRESH) {
            RefreshTapChiList(GetDlgItem(g_hPageTC, LV_TAPCHI));
        }

        else if (id == BTN_TK_TIMKIEM) {
            int tieuChi = (int)SendMessageW(GetDlgItem(g_hPageTK, CMB_TK_TIEUCHI), CB_GETCURSEL, 0, 0);
            String tuKhoa = GetEditText(g_hPageTK, EDT_TK_TUKHOA).trim();
            if (tuKhoa.empty()) {
                MessageBoxW(hWnd, L"Vui long nhap tu khoa tim kiem!", L"Thong bao", MB_ICONWARNING);
                break;
            }
            DoTimKiem(hWnd, tieuChi, tuKhoa, GetDlgItem(g_hPageTK, LV_TIMKIEM));
        }

        else if (id == BTN_TK_THONGKE) {
            int loai = (int)SendMessageW(GetDlgItem(g_hPageTke, CMB_TK_LOAITK), CB_GETCURSEL, 0, 0);
            DoThongKe(GetDlgItem(g_hPageTke, LV_THONGKE), loai);
        }

        else if (id == BTN_FILE_NHAP) {
            if (g_dbThayDoi) {
                int ret = MessageBoxW(hWnd, L"Du lieu hien tai chua luu. Nhap file se thay the du lieu. Tiep tuc?",
                                      L"Canh bao", MB_YESNO | MB_ICONWARNING);
                if (ret != IDYES) break;
            }
            DoNhapFile(hWnd);
        }
        else if (id == BTN_FILE_XUAT) {
            DoXuatFile(hWnd);
        }

        return 0;
    }

    case WM_CLOSE: {
        if (g_dbThayDoi) {
            int ret = MessageBoxW(hWnd, L"Du lieu da thay doi nhung chua luu!\n\nBan co muon luu truoc khi thoat?",
                                  L"Luu du lieu?", MB_YESNOCANCEL | MB_ICONQUESTION);
            if (ret == IDCANCEL) return 0;
            if (ret == IDYES) DoXuatFile(hWnd);
        }
        DestroyWindow(hWnd);
        return 0;
    }

    case WM_DESTROY:
        if (g_hFont) DeleteObject(g_hFont);
        if (g_hFontBold) DeleteObject(g_hFontBold);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hWnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    g_hInst = hInstance;

    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_TAB_CLASSES | ICC_BAR_CLASSES;
    InitCommonControlsEx(&icex);

    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"PBL_BaiBaoKH_GUI";
    wc.hIconSm = LoadIconW(NULL, IDI_APPLICATION);

    if (!RegisterClassExW(&wc)) {
        MessageBoxW(NULL, L"Khong the dang ky window class!", L"Loi", MB_ICONERROR);
        return 1;
    }

    try {
        File::docHeThong(FILE_TACGIA_MD, FILE_TAPCHI_MD, FILE_BAIBAO_MD);
        g_dbThayDoi = false;
    } catch (const LoiNgoaiLe&) {
    }

    g_hMainWnd = CreateWindowExW(0, L"PBL_BaiBaoKH_GUI",
        L"\U0001F4DA QUAN LY BAI BAO KHOA HOC - PBL (Giao dien Windows)",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 1100, 650,
        NULL, NULL, hInstance, NULL);

    if (!g_hMainWnd) {
        MessageBoxW(NULL, L"Khong the tao cua so chinh!", L"Loi", MB_ICONERROR);
        return 1;
    }

    ShowWindow(g_hMainWnd, nCmdShow);
    UpdateWindow(g_hMainWnd);

    MSG msgLoop;
    while (GetMessageW(&msgLoop, NULL, 0, 0)) {
        if (!IsDialogMessageW(g_hMainWnd, &msgLoop)) {
            TranslateMessage(&msgLoop);
            DispatchMessageW(&msgLoop);
        }
    }

    BaiBaoKH::clear();
    TapChi::clear();
    TacGia::clear();

    return (int)msgLoop.wParam;
}