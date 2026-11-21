#ifndef WINGUI_H
#define WINGUI_H

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include "String.h"
#include "BaiBaoKH.h"
#include "TacGia.h"
#include "TapChi.h"
#include "File.h"
#include "Search.h"
#include "Sort.h"
#include "ThongKe.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(linker, "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

// ============================================================
// Control IDs
// ============================================================

// Tab IDs
#define TAB_MAIN            100

// Bai Bao tab controls
#define LV_BAIBAO           1001
#define BTN_BB_THEM         1002
#define BTN_BB_SUA          1003
#define BTN_BB_XOA          1004
#define BTN_BB_CHITIET      1005
#define BTN_BB_REFRESH      1006

// Tac Gia tab controls
#define LV_TACGIA           1101
#define BTN_TG_THEM         1102
#define BTN_TG_SUA          1103
#define BTN_TG_XOA          1104
#define BTN_TG_REFRESH      1106

// Tap Chi tab controls
#define LV_TAPCHI           1201
#define BTN_TC_THEM         1202
#define BTN_TC_SUA          1203
#define BTN_TC_XOA          1204
#define BTN_TC_REFRESH      1206

// Tim Kiem tab controls
#define CMB_TK_TIEUCHI      1301
#define EDT_TK_TUKHOA       1302
#define BTN_TK_TIMKIEM      1303
#define LV_TIMKIEM          1304

// Thong Ke tab controls
#define BTN_TK_NAM          1401
#define BTN_TK_LOAI         1402
#define BTN_TK_NXB          1403
#define BTN_TK_TACGIA       1404
#define LV_THONGKE          1405

// File management
#define BTN_FILE_NHAP       1501
#define BTN_FILE_XUAT       1502

// Status bar
#define IDC_STATUSBAR       1600

// Dialog controls for Bai Bao
#define IDC_BB_MA           2001
#define IDC_BB_TEN          2002
#define IDC_BB_MATC         2003
#define IDC_BB_SOXB         2004
#define IDC_BB_TAPXB        2005
#define IDC_BB_NAMXB        2006
#define IDC_BB_DSTG         2007
#define IDC_BB_THEMTG       2008
#define IDC_BB_XOATG        2009
#define IDC_BB_LV_TG        2010
#define IDOK_BB             2099

// Dialog controls for Tac Gia
#define IDC_TG_MA           2101
#define IDC_TG_TEN          2102
#define IDC_TG_HOCVI        2103
#define IDC_TG_LINHVUC      2104
#define IDC_TG_DONVI        2105
#define IDC_TG_EMAIL        2106
#define IDC_TG_SDT          2107
#define IDC_TG_DIACHI       2108
#define IDOK_TG             2199

// Dialog controls for Tap Chi
#define IDC_TC_MA           2201
#define IDC_TC_TEN          2202
#define IDC_TC_LOAI         2203
#define IDC_TC_NXB          2204
#define IDOK_TC             2299

// ============================================================
// Utility Helpers
// ============================================================

// Convert our custom String to wchar_t
wchar_t* StringToWide(const String& s);
// Convert wchar_t to our custom String
String WideToString(const wchar_t* ws);
// Get text from edit control as String
String GetEditText(HWND hDlg, int id);
// Set text to edit control from String
void SetEditFromString(HWND hDlg, int id, const String& s);
// Set text to edit control from int
void SetEditFromInt(HWND hDlg, int id, int val);

// ============================================================
// ListView helpers
// ============================================================
void RefreshBaiBaoList(HWND hList);
void RefreshTacGiaList(HWND hList);
void RefreshTapChiList(HWND hList);
void UpdateStatusBar(HWND hStatus);

// ============================================================
// Dialog procedures
// ============================================================
INT_PTR CALLBACK DlgThemBaiBao(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgSuaBaiBao(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgChiTietBaiBao(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgThemTacGia(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgSuaTacGia(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgThemTapChi(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
INT_PTR CALLBACK DlgSuaTapChi(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);

// ============================================================
// Main window
// ============================================================
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int RunGUI(HINSTANCE hInstance);

#endif
