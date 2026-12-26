// -----------------------------------------------------------------------
// Chromatic
// Integrated Development Environment
//
// Copyright (C) 2001-2026 Franck Charlet.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions
// are met:
//
//  1. Redistributions of source code must retain the above copyright notice,
//     this list of conditions and the following disclaimer.
//
//  2. Redistributions in binary form must reproduce the above copyright notice,
//     this list of conditions and the following disclaimer in the documentation
//     and/or other materials provided with the distribution.
//
// THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS "AS IS" AND
// ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
// IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL FRANCK CHARLET OR CONTRIBUTORS BE LIABLE
// FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
// DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
// OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
// HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
// LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
// OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
// SUCH DAMAGE.
// -----------------------------------------------------------------------
// ChromaticLib.h: declaration of used variables / structures for ChromaticLib.cpp
// -----------------------------------------------------------------------

#ifndef _CHROMATICLIB_H_
#define _CHROMATICLIB_H_

// -----------------------------------------------------------------------
// Includes
#define _WIN32_WINNT 0x0501
#define _WIN32_IE 0x0501

#define HAVE_SSE_REGS
#include <windows.h>
#if (_MSC_VER < 1300)
#define DECLSPEC_DEPRECATED
#endif
#include <CommCtrl.h>
#include <CommDlg.h>
#include <richedit.h>
#include <shlobj.h>
#include <ShellAPI.h>
#include <Winsock.h>
#include <Psapi.h>           // Coming from the platform SDK
#include <Dbghelp.h>         // Coming from the platform SDK
#include <time.h>
#include <string.h>
#include <uxtheme.h>
#include <htmlhelp.h>
#include <dwmapi.h>

// Classes
#include "CList.h"
#include "CStr.h"

// External DLLs
#include "ChromaticSupDLL.h"

#include "../Miscfunctions.h"

// -----------------------------------------------------------------------
// Constants
#undef DARK_MODE

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

#define MB_INFORMATION MB_ICONINFORMATION + MB_OK
#define MB_QUESTION MB_ICONQUESTION + MB_YESNO
#define MB_ERRORQUESTION MB_ICONERROR + MB_YESNO
#define MB_ERROR MB_ICONERROR + MB_OK
#define MB_QUESTIONCANCEL MB_ICONQUESTION + MB_YESNOCANCEL

#define SPLITTER_HORZ 1
#define SPLITTER_VERT 2
#define SPLITTER_RESIZING 1
#define SPLITTER_NORESIZING 0

#define MSG_SPLITTER_RESIZED WM_USER + 100
#define MSG_COLORBOX_CLICKED WM_USER + 101
#define MSG_SPLASH_PAINT WM_USER + 102

#define STATUSBAR_PARTSUNKEN 2
#define STATUSBAR_PARTNORMAL 4
#define STATUSBAR_PARTRAISED 8
#define STATUSBAR_PARTOWNER 16

#define INIT_OK 0
#define INIT_NOEXCONTROLS 1
#define INIT_RICHEDCONTROL10 2
#define INIT_NORICHEDCONTROL 4

#define DUMPBOX_LINELEFT WM_USER + 201
#define DUMPBOX_LINERIGHT WM_USER + 202
#define DUMPBOX_PAGELEFT WM_USER + 203
#define DUMPBOX_PAGERIGHT WM_USER + 204
#define DUMPBOX_LINEUP WM_USER + 205
#define DUMPBOX_LINEDOWN WM_USER + 206
#define DUMPBOX_PAGEUP WM_USER + 207
#define DUMPBOX_PAGEDOWN WM_USER + 208
#define DUMPBOX_POSITIONLEFTRIGHT WM_USER + 209
#define DUMPBOX_POSITIONUPDOWN WM_USER + 210
#define DUMPBOX_TRACKLEFTRIGHT WM_USER + 211
#define DUMPBOX_TRACKUPDOWN WM_USER + 212
#define DUMPBOX_TOP WM_USER + 213
#define DUMPBOX_BOTTOM WM_USER + 214
#define DUMPBOX_LEFT WM_USER + 215
#define DUMPBOX_RIGHT WM_USER + 216

#define MODALDLG_STOCK_EMPTY 0
#define MODALDLG_STOCK_STDCLOSE 1
#define MODALDLG_STOCK_STDOKCANCEL 2
#define MODALDLG_STOCK_WIZARD 3

#define WIZARD_STOCK_STDX 560
#define WIZARD_STOCK_STDY 357
#define WIZARD_STOCK_PICTUREX 200

#define BUTTON_STOCK_CLOSE_ID 1
#define BUTTON_STOCK_OK_ID 1
#define BUTTON_STOCK_FINISH_ID 1
#define BUTTON_STOCK_CANCEL_ID 2
#define BUTTON_STOCK_PREVIOUS_ID 3
#define BUTTON_STOCK_NEXT_ID 4

#define CHILD_MSG_CREATED WM_USER + 217
#define CHILD_MSG_DESTROYED WM_USER + 218
#define CHILD_MSG_SETTITLE WM_USER + 219

#define GRIPBOX_MSG_ASKSIZE WM_USER + 220
#define GRIPBOX_MSG_ASKSTEPS WM_USER + 221
#define GRIPBOX_MSG_RESIZED WM_USER + 222
#define GRIPBOX_TOPLEFT 0
#define GRIPBOX_TOP 1
#define GRIPBOX_TOPRIGHT 2
#define GRIPBOX_BOTTOMLEFT 3
#define GRIPBOX_BOTTOM 4
#define GRIPBOX_BOTTOMRIGHT 5
#define GRIPBOX_LEFT 6
#define GRIPBOX_RIGHT 7

#define GRIPBOX_STATE_RESET 0
#define GRIPBOX_STATE_RESIZING 1

#define CASE_SENSITIVE 0
#define CASE_UNSENSITIVE 1

#define MULTIFILESENUM_FORWARD 0
#define MULTIFILESENUM_BACKWARD 1

#define DATE_GET_SECONDS 1
#define DATE_NO_SECONDS 0

// -----------------------------------------------------------------------
// Structures
typedef struct _MDIDAT
{
    HWND hWnd;
    HWND hClient;
    HWND hDock;
} MDIDAT, *LPMDIDAT;

typedef struct _SPLITTERDAT
{
    HWND hClient;
    HWND hParent;
    int Orientation;
    int Sizing;
    int MinLeftTop;
    int MaxRightBottom;
    int SplitBarSize;
    int StartupPos;
    int OldXPos;
    int OldYPos;
    int OldWndProc;
    int StartDragX;
    int StartDragY;
    int DisplacementX;
    int DisplacementY;
} SPLITTERDAT, *LPSPLITTERDAT;

typedef struct _GRIPBOXDAT
{
    HWND TopLeftBox;
    HWND TopBox;
    HWND TopRightBox;
    HWND BottomLeftBox;
    HWND BottomBox;
    HWND BottomRightBox;
    HWND LeftBox;
    HWND RightBox;
} GRIPBOXDAT, *LPGRIPBOXDAT;

typedef struct _GRIPBOXSQRBOXDAT
{
    int Type;
    int State;
    int StepX;
    int StepY;
    RECT ResizeRect;
    RECT OldRect;
    COLORREF Color;
    LPGRIPBOXDAT Container;
} GRIPBOXSQRBOXDAT, *LPGRIPBOXSQRBOXDAT;

typedef struct _BACKDC
{
    HWND hWnd;
    COLORREF Color;
    HDC hDC;
    HBITMAP Bitmap;
    HGDIOBJ OldObject;
} BACKDC, *LPBACKDC;

typedef struct _DLGTEMPLATE2
{
    DLGTEMPLATE Diag;
    int Padding[6 + 1];
} DLGTEMPLATE2, *LPDLGTEMPLATE2;

typedef struct _NM_TREEVIEWEXPAND
{
    NMHDR hdr;
    int action;
    int itemOld;
    int itemNew;
    int itemNew2;
    int itemNew3;
    int itemNew4;
    int itemNew5;
    int itemNew6;
    int itemNew7;
    int itemNew8;
    int itemNew9;
} NM_TREEVIEWEXPAND, *LPNM_TREEVIEWEXPAND;

typedef struct _FILTERFILE
{
    int FileLength;
    HGLOBAL FileMem;
} FILTERFILE, *LPFILTERFILE;

// -----------------------------------------------------------------------
// Variables
extern HFONT WASerifFont;
extern HFONT WASerifFont10;
extern HFONT WACourrierNewFont9;
extern HFONT WAMarlettFont9;
extern HFONT WAArialFont8;
extern HBRUSH WABgBrush;
extern HWND LastDialog;
extern int WABgColor;
extern int WATxtColor;
extern int ToolTipFont;
extern CHOOSECOLOR MyColor;
extern COLORREF MyCustomColors[17];
extern LOGFONT MyLogFont;
extern CHOOSEFONT MyFont;
extern OPENFILENAME MyOpenFName;
extern OPENFILENAME MySaveFName;
extern HGLOBAL hMemFont;

// -----------------------------------------------------------------------
// Functions declarations
int CALLBACK WidgetInit(HINSTANCE hInst, HICON AppIcon, int vSplitCursor, int hSplitCursor);
void CALLBACK WidgetUnInit(HINSTANCE hInst);
#ifdef DARK_MODE
void SetWindowMode(HWND hwnd);
#else
#define SetWindowMode(x)
#endif
HWND CALLBACK CreateSplashDialog(int DLeft, int DTop, int DWidth, int DHeight, CStr DTitle, HWND hParent, HMENU hMenu, HICON hIcon,
                                   void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WindowProc, int WExStyle, int WStyle, int ShowType);
int CALLBACK CreateStockModalDialog(int TemplateNumber, int DLeft, int DTop, int DWidth, int DHeight, HWND hParent, CStr DTitle, DLGPROC WindowProc, int Centered, int ExtraDatas);
int CALLBACK CreateModalDialog(int DLeft, int DTop, int DWidth, int DHeight, HWND hParent, DLGPROC WindowProc, int ExtraStyle, int Centered);
HWND CALLBACK CreateNonModalDialog(int DLeft, int DTop, int DWidth, int DHeight, HWND hParent, HMENU hMenu, HICON hIcon, CStr DTitle, void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WindowProc, int WExStyle, int WStyle, int ShowType);
LRESULT CALLBACK DialogSetIcon(HWND hWnd, HICON hIcon);
int CALLBACK DialogGetXUnit(void);
int CALLBACK DialogGetYUnit(void);
int CALLBACK DialogXPixelToUnit(int XCoord, int XUnit);
int CALLBACK DialogYPixelToUnit(int YCoord, int YUnit);
int CALLBACK DialogXUnitToPixel(int XCoord, int XUnit);
int CALLBACK DialogYUnitToPixel(int YCoord, int YUnit);
HWND CALLBACK CreateContainer(int SPLeft, int SPTop, int SPWidth, int SPHeight, int CtrlID, HWND hParent, CStr Name, WNDPROC WindowProc);
HWND CALLBACK CreateSplitter(int SPLeft, int SPTop, int SPDim, int CtrlID, LPSPLITTERDAT SplitterStruct, WNDPROC WindowProc);
HWND CALLBACK CreateSplitBar(int SPLeft, int SPTop, int SPWidth, int SPHeight, HWND hParent, int CtrlID, LPSPLITTERDAT SplitStruct);
HWND CALLBACK CreateMDIDialog(int MDILeft, int MDITop, int MDIWidth, int MDIHeight, HWND hParent, HMENU hMenu, HICON hIcon, CStr MDITitle, 
                                void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WindowProc, int ExtraStyle, int ShowType);
HWND CALLBACK CreateMDIChildDialog(HWND hParent, CStr CTitle, HICON hIcon, 
                                     void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WindowProc, int ExtraStyle, int ZeroPos, CStr CustomClass);
HWND CALLBACK CreateToolBar(int TBLeft, int TBTop, int TBWidth, int TBHeight, HWND hParent, HIMAGELIST hImageList, int CtrlID, int StdBitmapsType, WNDPROC WindowProc, int ExtraStyle, int ExtendedStyle);
int CALLBACK ToolBarAddButton(HWND hToolbar, CStr ButtonText, int TBButtonID, int ImgIndex, int ButtonStyle, int ButtonState, int NoImage);
int CALLBACK ToolBarGetButton(HWND hToolbar, int TBButtonID, LPTBBUTTON ButtonStruct);
int CALLBACK ToolBarGetButtonXSize(HWND hToolbar);
int CALLBACK ToolBarGetButtonYSize(HWND hToolbar);
int CALLBACK ToolBarGetButtonsCount(HWND hToolbar);
int CALLBACK ToolBarGetRowsCount(HWND hToolbar);
HIMAGELIST CALLBACK ToolBarGetImagelist(HWND hToolbar);
int CALLBACK ToolBarAddSeparator(HWND hToolbar, int TBButtonID);
int CALLBACK ToolBarGetNotifiedToolTip(int lParam);
int CALLBACK ToolBarGetNotifiedDropDownItem(int lParam);
void CALLBACK ToolBarDisplayToolTip(CStr TextToShow, int lParam);
int CALLBACK ToolBarResize(HWND hToolbar);
int CALLBACK ToolBarSetButtonPressed(HWND hToolbar, int TBButtonID, int Pressed);
int CALLBACK ToolBarSetButtonChecked(HWND hToolbar, int TBButtonID, int Checked);
int CALLBACK ToolBarSetButtonEnabled(HWND hToolbar, int TBButtonID, int EnableState);
int CALLBACK ToolBarIsButtonPressed(HWND hToolbar, int TBButtonID);
int CALLBACK ToolBarIsButtonChecked(HWND hToolbar, int TBButtonID);
int CALLBACK ToolBarDisplayPopupMenu(HWND hToolbar, int TBButtonID, HMENU hMenu, HWND hParent);
int CALLBACK ToolBarGetYSize(HWND hToolbar);
int CALLBACK ToolBarGetXSize(HWND hToolbar);
int CALLBACK ToolBarGetButtonXPosition(HWND hToolbar, int TBButtonID);
int CALLBACK ToolBarGetXYSize(HWND hToolbar, LPSIZE TBSize);
int CALLBACK ToolBarGetRealPos(HWND hToolbar, LPPOINT TBPosition);
int CALLBACK ToolBarGetButtonXYPos(HWND hToolbar, int TBButtonID, LPPOINT TBPosition);
int CALLBACK ToolBarGetButtonIndexXSize(HWND hToolbar, int TBButtonID);
int CALLBACK ToolBarGetXPadding(HWND hToolbar);
int CALLBACK ToolBarGetYPadding(HWND hToolbar);
int CALLBACK ToolBarGetNotifiedHotItem(int lParam);
int CALLBACK ToolBarRemoveButton(HWND hToolbar,int ButtonID);
int CALLBACK ToolBarSetButtonBitmap(HWND hToolbar, int TBButtonID, int BtnIndex);
HIMAGELIST CALLBACK CreateImageList(int IconWidth, int IconHeight, int MaxIcon);
void CALLBACK ImageListDestroy(HIMAGELIST hImageList);
int CALLBACK ImageListAddIcon(HIMAGELIST hImageList, int IconNumber);
int CALLBACK ImageListGetIconsCount(HIMAGELIST hImageList);
HICON CALLBACK ImageListGetIcon(HIMAGELIST hImageList, int IconIdx);
HWND CALLBACK CreateSysTab(int FLeft, int FTop, int FWidth, int FHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, HIMAGELIST hImageList, int ExtraStyle);
int CALLBACK SysTabAddItem(HWND htab, CStr TabText, int TabIndex, int ImgIndex);
int CALLBACK SysTabGetCurrentItem(HWND htab);
HIMAGELIST CALLBACK SysTabGetImagelist(HWND htab);
int CALLBACK SysTabSetCurrentItem(HWND htab, int TabItem);
extern int (*WAPreTranslateHook)(MSG *);
int CALLBACK SysTabSetFocusItem(HWND htab, int TabItem);
int CALLBACK SysTabHighLightItem(HWND htab, int TabItem, int HighState);
int CALLBACK SysTabItemsCount(HWND htab);
int CALLBACK SysTabGetRowsCount(HWND htab);
int CALLBACK SysTabSetSeparators(HWND htab, int Enable);
int CALLBACK SysTabSetItemsSize(HWND htab,int Width,int Height);
int CALLBACK SysTabRemoveItem(HWND htab,int ItemIndex);
int CALLBACK SysTabSetMinWidth(HWND htab,int Width);
int CALLBACK SysTabSetPadding(HWND htab,int Width,int Height);
HWND CALLBACK CreateTrackBar(int PBLeft, int PBTop, int PBWidth, int PBHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int TBMin, int TBMax, int ExtraStyle);
int CALLBACK TrackBarSetRange(HWND hTrackBar, int TBMin, int TBMax, int Redraw);
int CALLBACK TrackBarSetPos(HWND hTrackBar, int TBNewPos);
int CALLBACK TrackBarGetPos(HWND hTrackBar);
int CALLBACK TrackBarSetTicks(HWND hTrackBar, int TicksFreq);
HWND CALLBACK TrackBarGetToolTips(HWND hTrackBar);
HWND CALLBACK CreateToolTip(HWND hParent, int CtrlID, int ExtraStyle);
int CALLBACK ToolTipAddTool(HWND hToolTip, HWND hWndOwner, int ID, int ExtraStyle);
HWND CALLBACK CreateUpDown(int PBLeft, int PBTop, int PBWidth, int PBHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
HWND CALLBACK CreateProgressBar(int PBLeft, int PBTop, int PBWidth, int PBHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int PBMin, int PBMax, int ExtraStyle);
int CALLBACK ProgressBarSetRange(HWND hProgressBar, int PBMin, int PBMax);
int CALLBACK ProgressBarSetRelPos(HWND hProgressBar, int PBNewPos);
HWND CALLBACK CreateStatusBar(CStr SBText, int RaiseType, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK StatusBarSetParts(HWND hStatusBar, int SBNbParts, int *PartsArray);
int CALLBACK StatusBarSetText(HWND hStatusBar, int SBPart, int RaiseType, CStr SBText, int OwnerDatas);
int CALLBACK StatusBarGetYSize(HWND hStatusBar);
HWND CALLBACK CreateColorBox(int LLeft, int LTop, int LWidth, int LHeight, HWND hParent, int CtrlID, COLORREF Color, int ExtraStyle);
COLORREF CALLBACK ColorBoxGetColor(HWND hWnd);
int CALLBACK ColorBoxSetColor(HWND hWnd, COLORREF Color);
HWND CALLBACK CreateDumpBox(int LLeft, int LTop, int LWidth, int LHeight, HWND hParent, int CtrlID, HFONT hFont, int MaxX, int MaxY, int PageValueX, int PageValueY, WNDPROC WindowProc, int ExtraStyle, int ExtraExStyle);
void CALLBACK DumpBoxResize(HWND hWnd, int left, int top, int Width, int Height);
int CALLBACK DumpBoxScrollDown(HWND hWnd, int Lines, int Factor, int Integral);
int CALLBACK DumpBoxScrollUp(HWND hWnd, int Lines, int Factor, int Integral);
int CALLBACK DumpBoxGetVisibleLines(HWND hWnd, int Factor, int Intregral);
int CALLBACK DumpBoxGetVisibleColumns(HWND hWnd, int Factor, int Integral);
LPGRIPBOXDAT CALLBACK CreateGripBox(int LLeft, int LTop, int LWidth, int LHeight, HWND hParent, int CtrlID, COLORREF Color, int ExtraStyle);
COLORREF CALLBACK GripBoxGetColor(LPGRIPBOXDAT GripDats);
void CALLBACK GripBoxSetColor(LPGRIPBOXDAT GripDats, COLORREF Color);
void CALLBACK GripBoxClose(LPGRIPBOXDAT GripDats);
void CALLBACK GripBoxVisible(LPGRIPBOXDAT GripDats, int CState);
void CALLBACK GripBoxResize(LPGRIPBOXDAT GripDats, LPRECT NewSizeRect);
HWND CALLBACK CreateLabel(int LLeft, int LTop, int LWidth, int LHeight, HWND hParent, CStr LText, int CtrlID, WNDPROC WindowProc, int ExtraStyle, HFONT hFont);
HGDIOBJ CALLBACK LabelGetImage(HWND hLabel, int ImageType);
HWND CALLBACK CreatePictureBox(int LLeft, int LTop, int LWidth, int LHeight, HWND hParent, HGDIOBJ hPicture, int PictureType, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK PictureBoxChangeIcon(HWND hPictureBox, HICON IconHandle);
int CALLBACK PictureBoxChangeImage(HWND hPictureBox, HANDLE ImageHandle);
HWND CALLBACK CreateFrame(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK FrameRefreshToolbar(HWND hToolbar);
HWND CALLBACK CreateButton(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, int ImgType, HICON hImage, WNDPROC WindowProc, int ExtraStyle, int ExtraExStyle);
int CALLBACK ButtonSetIcon(HWND hbutton, int ImType, HICON hImage);
HANDLE CALLBACK ButtonGetImage(HWND hbutton, int ImageType);
int CALLBACK ButtonGetState(HWND hbutton);
HWND CALLBACK CreateIPBox(int IPBLeft, int IPBTop, int IPBWidth, int IPBHeight, HWND hParent, int IPAddress, int CtrlID, WNDPROC WindowProc, int ExtraStyle, int SetBorder, HFONT hFont);
int CALLBACK IPBoxClearIP(HWND hIPBox);
int CALLBACK IPBoxGetIP(HWND hIPBox);
int CALLBACK IPBoxSetIP(HWND hIPBox, int IPAddress);
int CALLBACK IPBoxSetFocus(HWND hIPBox, int FieldNumber);
int CALLBACK IPBoxSetRange(HWND hIPBox, int FieldNumber, int LowValue, int HighValue);
int CALLBACK IPBoxIsBlank(HWND hIPBox);
HWND CALLBACK CreateRichTextBox(int EDLeft, int EDTop, int EDWidth, int EDHeight, HWND hParent, CStr EDText, int CtrlID, WNDPROC WindowProc, int ExtraStyle, int SetBorder);
HWND CALLBACK CreateTextBox(int EDLeft, int EDTop, int EDWidth, int EDHeight, HWND hParent, CStr EDText, int CtrlID, WNDPROC WindowProc, int ExtraStyle, int ExtraExStyle);
int CALLBACK TextBoxGetLen(HWND hTextBox);
int CALLBACK TextBoxSetMaxLen(HWND hTextBox, int TBMaxLen);
int CALLBACK TextBoxGetMaxLen(HWND hTextBox);
int CALLBACK TextBoxGetTextHandle(HWND hTextBox);
void CALLBACK TextBoxAddText(HWND hTextBox, CStr TbText);
int CALLBACK TextBoxSelText(HWND hTextBox, int NbrToSel);
int CALLBACK TextBoxRemoveSel(HWND hTextBox);
int CALLBACK TextBoxSetCaretPos(HWND hTextBox, int PosToSel);
int CALLBACK TextBoxLinesCount(HWND hTextBox);
int CALLBACK TextBoxGetMarginWidth(HWND hTextBox);
int CALLBACK TextBoxGetFirstVisibleLine(HWND hTextBox);
int CALLBACK TextBoxIsModified(HWND hTextBox);
int CALLBACK TextBoxGetCurrentOptions(HWND hTextBox);
CStr CALLBACK TextBoxGetPasswordChar(HWND hTextBox);
int CALLBACK TextBoxSetPasswordChar(HWND hTextBox, CStr PassChar);
int CALLBACK TextBoxGetSelection(HWND hTextBox);
int CALLBACK TextBoxGetScrollPos(HWND hTextBox);
int CALLBACK TextBoxGetBreakProcAddress(HWND hTextBox);
int CALLBACK TextBoxCanPaste(HWND hTextBox);
int CALLBACK TextBoxCanUndo(HWND hTextBox);
HWND CALLBACK CreateHexBox(int EDLeft, int EDTop, int EDWidth, int EDHeight, HWND hParent, CStr EDText, int CtrlID, int MaxDigits, int ExtraStyle, int ExtraExStyle);
HWND CALLBACK CreateCheckBox(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, int ExtraStyle, int UndefState);
int CALLBACK CheckBoxGetState(HWND hCB);
int CALLBACK CheckBoxSetState(HWND hCB, int CheckedState);
HWND CALLBACK CreateRebar(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, WNDPROC WindowProc, int CtrlID, int ExtraStyle);
int CALLBACK RebarAddBand(HWND hRebar, HWND hChild, CStr RBText, int RBYSize, int ExtraStyle, int MinSize);
int CALLBACK RebarRemoveBand(HWND hRebar, int BandNumber);
int CALLBACK RebarGetXSize(HWND hRebar);
int CALLBACK RebarGetYSize(HWND hRebar);
int CALLBACK RebarResize(HWND hRebar);
int CALLBACK RebarSetBackColor(HWND hRebar, COLORREF RBColor);
int CALLBACK RebarSetTextColor(HWND hRebar, COLORREF RBColor);
int CALLBACK RebarBandVisible(HWND hRebar, int RBBand, int RBVisible);
int CALLBACK RebarGetBandsCount(HWND hRebar);
int CALLBACK RebarGetHeight(HWND hRebar);
COLORREF CALLBACK RebarGetBackGroundColor(HWND hRebar);
int CALLBACK RebarGetRowsCount(HWND hRebar);
int CALLBACK RebarGetToolTips(HWND hRebar);
COLORREF CALLBACK RebarGetTextColor(HWND hRebar);
int CALLBACK RebarGetPalette(HWND hRebar);
HIMAGELIST CALLBACK RebarGetImageList(HWND hRebar);
HWND CALLBACK CreatePager(int PLeft, int PTop, int PWidth, int PHeight, HWND hParent, HWND hChild, int CtrlID, int ExtraStyle);
void CALLBACK PagerDisplaySetSize(LPNMPGCALCSIZE lParam, LPSIZE PGNewSize);
int CALLBACK PagerMaximizeX(HWND hPager, int ChildYSize);
int CALLBACK PagerMaximizeY(HWND hPager, int ChildXSize);
HWND CALLBACK PagerGetNotifiedChild(int lParam);
int CALLBACK PagerSetBackColor(HWND hPager, COLORREF Color);
COLORREF CALLBACK PagerGetBackColor(HWND hPager);
int CALLBACK PagerGetBorderSize(HWND hPager);
int CALLBACK PagerGetButtonSize(HWND hPager);
int CALLBACK PagerGetScrollPos(HWND hPager);
int CALLBACK PagerGetOrientation(HWND hPager);
int CALLBACK PagerSetOrientation(HWND hPager, int Orientation);
int CALLBACK PagerChangeOrientation(HWND hPager, LPNMPGCALCSIZE CalcSizeNotify, int NewOrientation, LPSIZE NewSize);
HWND CALLBACK CreateClient(HWND hParent, HMENU hMenuWindowList, HICON hIcon);
int CALLBACK ClientResize(HWND hClient, int AddX, int AddY, int SubX, int SubY);
HWND CALLBACK ClientGetActiveChild(HWND hClient);
HWND CALLBACK ClientSetNextChild(HWND hClient);
HWND CALLBACK ClientSetPreviousChild(HWND hClient);
int CALLBACK ClientTileHorizontal(HWND hClient);
int CALLBACK ClientTileVertical(HWND hClient);
int CALLBACK ClientTileCascade(HWND hClient);
int CALLBACK ClientTileArrangeIconic(HWND hClient);
HWND CALLBACK CreateRadioButton(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK RadioButtonGetState(HWND hRB);
int CALLBACK RadioButtonSetState(HWND hRB, int CheckedState);
HWND CALLBACK CreateListView(int LVLeft, int LVTop, int LVWidth, int LVHeight, HWND hParent, int CtrlID, HIMAGELIST hImageList, WNDPROC WindowProc, int ExtraStyle, int WStyle, int ExtraExStyle);
int CALLBACK ListViewAddCol(HWND hListview, CStr LVColText, int LVWidth, int ColPosition);
int CALLBACK ListViewSetColWidth(HWND hListview, int LVColNumber, int LVWidth);
int CALLBACK ListViewGetColWidth(HWND hListview, int LVColNumber);
int CALLBACK ListViewSetScroll(HWND hLV, int DeltaX, int DeltaY);
int CALLBACK ListViewClear(HWND hLV);
int CALLBACK ListViewDetachImageList(HWND hLV);
int CALLBACK ListViewAddItem(HWND hListview, CStr LVItemText, int LVItemPos, int LVImage);
int CALLBACK ListViewDeleteItem(HWND hListview, int LVItemPos);
int CALLBACK ListViewSetSubItem(HWND hListview, CStr LVItemText, int LVItemPos, int LVSubItemPos);
int CALLBACK ListViewSetSubItemImage(HWND hListview, int LVItemImage, int LVItemPos, int LVSubItemPos);
int CALLBACK ListViewGetSubItemImage(HWND hListview, int LVItemPos, int LVSubItemPos);
int CALLBACK ListViewEditValidated(int lParam);
CStr CALLBACK ListViewGetEditResult(int lParam);
int CALLBACK ListViewItemCount(HWND hListview);
int CALLBACK ListViewSelItemCount(HWND hListview);
int CALLBACK ListViewMultiSelFirstItem(HWND hListview);
int CALLBACK ListViewGetItemSelState(HWND hListview, int LVItemIndex);
HWND CALLBACK ListViewSetEditModeOn(HWND hListview, int LVItemIndex, int ExtraEditStyle);
int CALLBACK ListViewSetItemSel(HWND hListview, int LVItemIndex);
int CALLBACK ListViewSetItemHighlight(HWND hListview, int LVItemIndex, int Enable);
HWND CALLBACK ListViewGetEditControl(HWND hListview);
int CALLBACK ListViewSetItemFocus(HWND hListview, int LVItemIndex);
int CALLBACK ListViewGetItemUnderCursor(HWND hListview);
int CALLBACK ListViewGetFirstFocusItem(HWND hListview);
int CALLBACK ListViewGetSelItem(HWND hListview, int LVIndex);
CStr CALLBACK ListViewGetSelItemText(HWND hListview, int LVSubItemNumber);
int CALLBACK ListViewSetSelItemText(HWND hListview, CStr LVItemText, int LVSubItemNumber);
int CALLBACK ListViewCheckBoxItemDoubleClick(HWND hListview);
CStr CALLBACK ListViewGetItemText(HWND hListview, int LVItemIndex, int LVSubItemNumber);
HICON CALLBACK ListViewGetItemIcon(HWND hListview, int LVItemIndex, int LVSubItemNumber);
int CALLBACK ListViewGetNotifiedColumnIndex(int lParam);
int CALLBACK ListViewSort(HWND hListview, int LVSubItemNumber, PFNLVCOMPARE SortProc);
int CALLBACK ListViewReOrder(HWND hListview);
CStr CALLBACK ListViewGetHeaderLabel(HWND hListview, int LVColNumber);
int CALLBACK ListViewGetHeaderPosition(HWND hListview, int LVColNumber);
int CALLBACK ListViewSetHeaderPosition(HWND hListview, int LVColNumber, int NewPosition);
int CALLBACK ListViewSetBackColor(HWND hListview, COLORREF LVColor);
COLORREF CALLBACK ListViewGetBackColor(HWND hListview);
COLORREF CALLBACK ListViewGetTextBackColor(HWND hListview);
COLORREF CALLBACK ListViewGetTextColor(HWND hListview);
int CALLBACK ListViewGetToolTips(HWND hListview);
int CALLBACK ListViewGetTopIndex(HWND hListview);
int CALLBACK ListViewGetCountPerPage(HWND hListview);
int CALLBACK ListViewGetExStyle(HWND hListview);
HWND CALLBACK ListViewGetSysHeader(HWND hListview);
int CALLBACK ListViewGetHotCursor(HWND hListview);
HIMAGELIST CALLBACK ListViewGetImageList(HWND hListview, int ListType);
int CALLBACK ListViewSetItemCheckbox(HWND hListview, int LVItemIndex, int LVCheckState);
int CALLBACK ListViewGetItemCheckbox(HWND hListview, int LVItemIndex);
int CALLBACK ListViewIsCheckboxNotify(HWND hListview, int LVItemIndex);
int CALLBACK ListViewFindItem(HWND hListview, CStr LVItemText);
int CALLBACK ListViewFindSubItem(HWND hListview, CStr TextToFind, int SubItemNbr, int SearchCase);
int CALLBACK ListViewBeginDrag(int lParam, HWND hParent, LPPOINT DragRect);
int CALLBACK ListViewMoveDrag(LPPOINT DragRect);
void CALLBACK ListViewEndDrag(HWND hParent);
int CALLBACK ListViewPasteAutoEdit(HWND hListview, int wParam, int ExtraEditStyle);
HWND CALLBACK CreateTreeView(int TVLeft, int TVTop, int TVWidth, int TVHeight, HWND hParent, int CtrlID, HIMAGELIST hImageList, WNDPROC WindowProc, int ExtraStyle, int ExtraExStyle);
HTREEITEM CALLBACK TreeViewAddItem(HWND hTreeView, CStr TVItemText, HTREEITEM TVParent, HTREEITEM TVChildPos, int TVImage, int TVSelImage, int ExtraStyle, int RefreshParentAfterAdd);
int CALLBACK TreeViewSetToolTips(HWND hTreeView, int hToolTips);
int CALLBACK TreeViewGetToolTips(HWND hTreeView);
int CALLBACK TreeViewSetIndent(HWND hTreeView, int TVIndent);
int CALLBACK TreeViewRemoveItem(HWND hTreeView, HTREEITEM hItem);
int CALLBACK TreeViewSetBackColor(HWND hTreeView, COLORREF TVColor);
int CALLBACK TreeViewGetExpandingState(int lParam);
HTREEITEM CALLBACK TreeViewGetExpandingItem(int lParam);
HTREEITEM CALLBACK TreeViewGetDeletedItem(int lParam);
int CALLBACK TreeViewSetItemIcon(HWND hTreeView, HTREEITEM hItem, int IconNumber);
int CALLBACK TreeViewSetItemExpandedState(HWND hTreeView, HTREEITEM hItem, int ExpandState);
int CALLBACK TreeViewGetItemExpandedState(HWND hTreeView, HTREEITEM hItem);
int CALLBACK TreeViewSetSingleExpandState(HWND hTreeView, int ExpandState);
HTREEITEM CALLBACK TreeViewGetSelectedItem(HWND hTreeView);
HTREEITEM CALLBACK TreeViewGetItemFromPos(HWND hTreeView, int XPos, int YPos);
int CALLBACK TreeViewSetSelectedItem(HWND hTreeView, HTREEITEM hItem);
CStr CALLBACK TreeViewGetItemText(HWND hTreeView, HTREEITEM hItem);
int CALLBACK TreeViewSetItemText(HWND hTreeView, HTREEITEM hItem, CStr ItemText);
HTREEITEM CALLBACK TreeViewGetItemParent(HWND hTreeView, HTREEITEM hItem);
HTREEITEM CALLBACK TreeViewGetRoot(HWND hTreeView);
int CALLBACK TreeViewGetItemCount(HWND hTreeView);
int CALLBACK TreeViewGetVisibleCount(HWND hTreeView);
HTREEITEM CALLBACK TreeViewGetFirstItemChild(HWND hTreeView, HTREEITEM hItem);
HTREEITEM CALLBACK TreeViewGetNextItem(HWND hTreeView, HTREEITEM hItem);
HTREEITEM CALLBACK TreeViewGetPreviousItem(HWND hTreeView, HTREEITEM hItem);
int CALLBACK TreeViewSearchItemText(HWND hTreeView, HTREEITEM hNode, CStr ItemText);
int CALLBACK TreeViewSearchChildPartialText(HWND hTreeView, HTREEITEM hNode, CStr ItemText);
int CALLBACK TreeViewGetChildItemsCount(HWND hTreeView, HTREEITEM hNode);
int CALLBACK TreeViewGetSelChildItemPos(HWND hTreeView, HTREEITEM hNode, HTREEITEM hParent);
int CALLBACK TreeViewGetItemLevel(HWND hTreeView, HTREEITEM hNode);
COLORREF CALLBACK TreeViewGetBackColor(HWND hTreeView);
int CALLBACK TreeViewGetItemTextRect(HWND hTreeView, HTREEITEM hItem, LPRECT ItemRect);
int CALLBACK TreeViewGetItemRect(HWND hTreeView, HTREEITEM hItem, LPRECT ItemRect);
HWND CALLBACK TreeViewGetEditControl(HWND hTreeView);
HIMAGELIST CALLBACK TreeViewGetImageList(HWND hTreeView, int ListType);
int CALLBACK TreeViewGetIndent(HWND hTreeView);
COLORREF CALLBACK TreeViewGetInsertMarkColor(HWND hTreeView);
COLORREF CALLBACK TreeViewGetLineColor(HWND hTreeView);
COLORREF CALLBACK TreeViewGetTextColor(HWND hTreeView);
int CALLBACK TreeViewGetItemHeight(HWND hTreeView);
int CALLBACK TreeViewGetScrollTime(HWND hTreeView);
HWND CALLBACK CreateFictive(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, HICON hImage);
HWND CALLBACK CreateToolTip(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
HWND CALLBACK CreateAnimation(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
HWND CALLBACK CreateHotkey(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int InvalidCombination, int ValidCombination, int VirtualKey, int Modifiers, int ExtraStyle);
int CALLBACK HotkeySetRules(HWND hHotkey, int InvalidCombination, int ValidCombination);
int CALLBACK HotkeySetKey(HWND hHotkey, int VirtualKey, int Modifiers);
HWND CALLBACK CreateDateTimePicker(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
HWND CALLBACK CreateMonthCalendar(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
HWND CALLBACK CreateHeader(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK WAHeaderAddItem(HWND hHeader, CStr HeaderText, int Headerwidth, int HeaderPosition, int ExtraStyle);
HWND CALLBACK CreateExComboBox(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, HIMAGELIST hImageList, int ExtraStyle);
int CALLBACK WAExCBSetImageList(HWND hExCB, HIMAGELIST hImageList);
HWND CALLBACK CreateComboBox(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, CStr BText, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK ComboBoxAddItem(HWND hCB, CStr CBItemText, int CBItemIndex);
int CALLBACK ComboBoxDeleteItem(HWND hCB, int CBItemIndex);
int CALLBACK ComboBoxReset(HWND hCB);
int CALLBACK ComboBoxSetMaxLen(HWND hCB, int TBMaxLen);
int CALLBACK ComboBoxCount(HWND hCB);
int CALLBACK ComboBoxGetIndex(HWND hCB);
int CALLBACK ComboBoxSetIndex(HWND hCB, int CBIndex);
CStr CALLBACK ComboBoxGetItem(HWND hCB, int CBIndex);
CStr CALLBACK ComboBoxGetCurrentItem(HWND hCB);
int CALLBACK ComboBoxItemExist(HWND hCB, CStr CBItem);
int CALLBACK ComboBoxGetItemData(HWND hLB, int CBIndex);
void ComboBoxSaveInIniFile(HWND hCombo, CStr EntryToAdd, CStr IniKey, CStr IniFile);
void ComboBoxFillFromIniFile(HWND hCombo, CStr IniKey, CStr IniFile);
HWND CALLBACK CreateListBox(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int DragOn, int ExtraStyle, int ExtraExStyle);
int CALLBACK ListBoxAddItem(HWND hLB, CStr LBItemText, int LBItemIndex);
int CALLBACK ListBoxReset(HWND hLB);
int CALLBACK ListBoxSetHorzScrollWidth(HWND hLB, int LBWidth);
int CALLBACK ListBoxSetColumnsWidth(HWND hLB, int LBWidth);
int CALLBACK ListBoxCount(HWND hLB);
int CALLBACK ListBoxGetTopIndex(HWND hLB);
int CALLBACK ListBoxSetTopIndex(HWND hLB, int LBIndex);
int CALLBACK ListBoxSetItemData(HWND hLB, int LBIndex, int LBDat);
int CALLBACK ListBoxGetItemData(HWND hLB, int LBIndex);
int CALLBACK ListBoxIsItemSelected(HWND hLB, int LBIndex);
int CALLBACK ListBoxGetSelItemIndex(HWND hLB);
int CALLBACK ListBoxSetIndex(HWND hLB, int LBIndex);
CStr CALLBACK ListBoxGetCurrentItem(HWND hLB);
CStr CALLBACK ListBoxGetItem(HWND hLB, int LBIndex);
int CALLBACK ListBoxDeleteItem(HWND hLB, int LBIndex);
int CALLBACK ListBoxReplaceItem(HWND hLB, int LBIndex, CStr LBNewItemText);
int CALLBACK ListBoxReplaceSelItem(HWND hLB, CStr LBNewItemText);
void CALLBACK ListBoxProcessDrag(HWND hLB, int Message, int lParam, int DragCursor);
int CALLBACK ListBoxSelItemDown(HWND hLB);
int CALLBACK ListBoxSelItemUp(HWND hLB);
int CALLBACK ListBoxSelItemRemove(HWND hLB);
int CALLBACK ListBoxItemExist(HWND hListBox, CStr CBItem);
int CALLBACK ListBoxItemUnderCursor(HWND hListBox);
HWND CALLBACK CreateScrollBar(int BLeft, int BTop, int BWidth, int BHeight, HWND hParent, int CtrlID, WNDPROC WindowProc, int ExtraStyle);
int CALLBACK ScrollBarGetMinRange(HWND hWnd, int ScrollBarType);
int CALLBACK ScrollBarGetMaxRange(HWND hWnd, int ScrollBarType);
int CALLBACK ScrollBarGetPageRange(HWND hWnd, int ScrollBarType);
int CALLBACK ScrollBarSetPageRange(HWND hWnd, int ScrollBarType, int PageValue);
int CALLBACK ScrollBarSetMinMaxRange(HWND hWnd, int ScrollBarType, int nMin, int nMax);
void CALLBACK ScrollBarShowHide(HWND hWnd, int ObjWidth, int ObjHeight, int Useclient);
HWND CALLBACK CreateDockingBox(CStr Title, WNDPROC WindowProc, HWND hRoot, char *IniFile);
int CALLBACK DockingBoxWasVisible(CStr DockName, CStr IniFile);
void CALLBACK DockingBoxRepaint(HWND hWnd);
int CALLBACK DockingBoxGetState(HWND hDock);
void CALLBACK DockingBoxRemove(HWND hDock);
void CALLBACK DockingBoxShow(HWND hDock, int MaxXSize, int MaxYSize, int DefaultXSize, int DefaultYSize, int DefaultState);
CStr CALLBACK MenuGetString(HMENU hMenu, int ItemID);
int CALLBACK MenuEnable(HMENU hMenu, int ItemPosition, int Enable);
int CALLBACK MenuSetDefaultItem(HMENU hMenu, int ItemPosition);
int CALLBACK MenuSetItemState(HMENU hMenu, int ItemState, int ItemID);
int CALLBACK MenuSetItemType(HMENU hMenu, int ItemType, int ItemID);
int CALLBACK MenuSetItemText(HMENU hMenu, CStr ItemText, int ItemID);
int CALLBACK MenuAddSeparator(HMENU hMenu);
int CALLBACK MenuAddString(HMENU hMenu, CStr ItemText, int ItemID, int Enabled);
int CALLBACK ScreenWidth(void);
int CALLBACK ScreenHeight(void);
void CALLBACK ScreenRectToClient(HWND hWnd, LPRECT RectToFill);
HCURSOR CALLBACK CursorSetWait(void);
HCURSOR CALLBACK CursorSetNo(void);
HCURSOR CALLBACK CursorSetCross(void);
HCURSOR CALLBACK CursorSetNormal(void);
int CALLBACK CursorDisable(void);
int CALLBACK CursorEnable(int OldCursorState);
CStr CALLBACK IniReadKey(CStr Section, CStr Key, CStr File);
int CALLBACK IniReadBoolKey(CStr Section, CStr Key, CStr File);
int CALLBACK IniWriteSection(CStr Section, CStr Key, CStr File);
int CALLBACK IniDeleteKey(CStr Section, CStr Key, CStr File);
int CALLBACK IniWriteKey(CStr Section, CStr Key, CStr Value, CStr File);
int CALLBACK MiscClipBoardCopyText(CStr Txt);
CStr CALLBACK MiscClipBoardPasteText(void);
int CALLBACK MiscClipBoardIsEmpty(void);
void CALLBACK MiscShellAddFileToRecents(CStr FileName);
int CALLBACK MathGenerateRandomNumber(int MaxNumber);
int CALLBACK MiscWaitEvents(HWND hClient, HACCEL hAccelerator, HWND hWndAccelerators);
int CALLBACK MiscMsgBox(HWND hParent, CStr MBText, int MBType, CStr MBTitle);
int CALLBACK MiscSendBroadCastMsg(int BDMessage);
void CALLBACK MiscDoEvents(HWND hClient, HACCEL hAccelerator, HWND hWndAccelerators);
HRESULT CALLBACK MiscObtainGUID(LPGUID GUIDToObtain);
HGLOBAL CALLBACK MiscAllocMem(int Amount);
int CALLBACK MiscFreeMem(void *MemHandle);
void CALLBACK MiscCopyMemLoop(void *MemSource, void *MemDest, int Length, int MemLeftOffset, int RepeatCount);
void CALLBACK MiscCopyMemWithOffsets(void *MemSource, void *MemDest, int Length, int SourceOffset, int DestOffset);
int CALLBACK MiscGetOSClass(void);
CStr CALLBACK DateGetNow(int ReportsSeconds);
CStr CALLBACK DateGetYear(void);
CStr CALLBACK DateGetMonth(void);
CStr CALLBACK DateGetDay(void);
CStr CALLBACK DateGetHour(void);
CStr CALLBACK DateGetMinutes(void);
CStr CALLBACK DateGetSeconds(void);
CStr CALLBACK DateGetFormat(CStr DateFormat);
CStr CALLBACK DateGetTimeFormat(CStr DateFormat);
int CALLBACK DateStringToDate(CStr StrDate, FILETIME *DestDate);
int CALLBACK StringFilterNonPrintableChars(int ASCIIChar, int CorrectChar);
int CALLBACK StringIsLabel(CStr AsmText, int Allow_Space);
int CALLBACK StringIsHexaDecimal(CStr HexaText);
int CALLBACK StringIsDecimal(CStr DecText, int MaxLen);
int CALLBACK StringIsLabelChar(CStr CLetter);
int CALLBACK StringIsDigitChar(CStr Letter);
int CALLBACK StringIsHexaChar(CStr Letter);
int CALLBACK StringIsAlphaChar(CStr Letter);
int CALLBACK StringIsBlankChar(CStr Letter);
int CALLBACK StringIsOpenBracketChar(CStr Letter);
int CALLBACK StringIsCloseBracketChar(CStr Letter);
int CALLBACK StringIsUnderLineChar(CStr Letter);
int CALLBACK StringIsDotChar(CStr Letter);
int CALLBACK StringIsQuoteChar(CStr Letter);
int CALLBACK StringIsCommaChar(CStr Letter);
int CALLBACK StringIsArobasChar(CStr Letter);
int CALLBACK StringIsSpaceChar(CStr Letter);
int CALLBACK StringIsEOL(CStr Letter);
CStr CALLBACK StringNumberComplement(int Nbr, int Complement);
CStr CALLBACK StringHexNumberComplement(int Nbr, int Complement);
CStr CALLBACK StringOctNumberComplement(int Nbr, int Complement);
CStr CALLBACK StringBinNumberComplement(int Nbr, int Complement);
void CALLBACK StringFree(int StringToFree);
int CALLBACK StringLen(int StringToCalc);
CStr CALLBACK StringCat(CStr String1, CStr String2);
CStr CALLBACK StringDecToString(int DecimalNbr);
int CALLBACK StringStringToDec(CStr DecString);
int CALLBACK StringStringToHex(CStr HexString);
int CALLBACK StringCount(CStr MaIn_String, CStr StringToCount, int CountStart, int CompareType);
CStr CALLBACK StringReplace(CStr MaIn_String, CStr StringToFind, CStr StringToReplace, int ReplaceStart, int RepCount, int CompareType);
CStr CALLBACK StringHex32(int Number);
CStr CALLBACK StringHex16(int Number);
CStr CALLBACK StringHex8(int Number);
CStr CALLBACK StringCopy(CStr DestString, CStr SourceString, int SourceStringLen, int DestStringLen);
CStr CALLBACK StringCopyAppendZero(CStr DestString, CStr SourceString);
CStr CALLBACK StringCopyFixed(CStr DestString, CStr SourceString);
CStr CALLBACK StringClear(CStr DestString, int DestStringLen);
CStr CALLBACK StringAppend(CStr DestString, CStr SourceString);
int * CALLBACK StringSplit(CStr StrToSplit, CStr StrSplitter);
int CALLBACK StringGetSplitUBound(int * SplitMem);
CStr CALLBACK StringGetSplitElement(CStr StrFromSplit, int *SplitMem, int Element);
void CALLBACK StringReleaseSplit(int *SplitMem);
CStr CALLBACK StringJoin(CStr StrFromSplit, int *SplitMem, CStr JoIn_String, int FirstElement, int ElementLimit);
CStr CALLBACK StringConvertToCStr(char *StringToConvert);
char * CALLBACK StringCStrConvertToString(CStr StringToConvert);
int CALLBACK StringCountLines(CStr StringToCount, int Length);
int CALLBACK StringGetLinesOffsets(CStr StringToCount);
void CALLBACK StringFillHexBytes(int Source, char *Dest, int Length, int Offset, int LineOffset, int NbrLines, int ElementsOffset);
void CALLBACK StringFillHexWords(int Source, char *Dest, int Length, int Offset, int LineOffset, int NbrLines, int ElementsOffset);
void CALLBACK StringFillHexDWords(int Source, char *Dest, int Length, int Offset, int LineOffset, int NbrLines, int ElementsOffset);
void CALLBACK StringFileNameToLabel(char *FileName);
int CALLBACK FileGetWriteTime(CStr FileName, LPFILETIME FileWriteTime);
int CALLBACK FileGetCreationTime(CStr FileName, LPFILETIME FileCreationTime);
int CALLBACK FileGetAccessedTime(CStr FileName, LPFILETIME FileAccessedTime);
CStr CALLBACK FileGetExtension(CStr FileName);
CStr CALLBACK FileRemoveExtension(CStr FileName);
CStr CALLBACK FileReplaceExtension(CStr FileName, CStr NewExtension);
CStr CALLBACK FileGetDirectory(CStr FileName);
CStr CALLBACK FileGetFileName(CStr FileName);
HANDLE CALLBACK FileOpenR(CStr FileName);
HANDLE CALLBACK FileOpenW(CStr FileName, int FilePos);
HANDLE CALLBACK FileOpenWAppend(CStr FileName);
int CALLBACK FileClose(HANDLE hFile);
HANDLE CALLBACK FileCreateEmpty(CStr FileName, int Security);
int CALLBACK FileWriteBuffer(HANDLE FileHandle, LPCVOID BufferToWrite, int LenToWrite);
int CALLBACK FileWriteBufferVB(HANDLE FileHandle, CStr BufferToWrite, int LenToWrite);
int CALLBACK FileWriteLine(HANDLE FileHandle, CStr LineToWrite);
int CALLBACK FileIsDirectory(CStr FileToSearch);
int CALLBACK FileGetSize(CStr FileName);
int CALLBACK FileExist(CStr FileToSearch);
int CALLBACK FileIsReadOnly(CStr FileToCheck);
int CALLBACK FileIsUnix(CStr FileToCheck);
HGLOBAL CALLBACK FileLoadIntoMem(CStr FileName, int *BytesRead);
int CALLBACK FileSaveFromMem(CStr FileName, int MemToSave, int LenToSave);
CStr CALLBACK FileDir(CStr *PathName = 0,int Attributes = FILE_ATTRIBUTE_NORMAL);
int CALLBACK RegistryUpdateKey(HKEY KeyRoot, CStr KeyName, CStr SubKeyName, CStr SubKeyValue, int KeyType);
int CALLBACK RegistryDeleteKey(HKEY KeyRoot, CStr KeyName, CStr SubKeyName, int KeyType);
CStr CALLBACK RegistryGetKeyValue(HKEY KeyRoot, CStr KeyName, CStr SubKeyRef);
void CALLBACK GDIFillWindow(HWND hWnd, COLORREF Color);
void CALLBACK GDIFillWindowFromBrush(HWND hWnd, HBRUSH EraseBrush);
void CALLBACK GDIFillWindowFromBrushAndhDC(HWND hWnd, HDC hDC, HBRUSH EraseBrush);
HBRUSH CALLBACK GDICreateColorBrush(COLORREF Color);
HFONT CALLBACK GDIObtainFont(CStr FontNameToObtain, int FontSizeToObtain, HWND hWnd, int Bold, int Italic);
int CALLBACK GDIGetFontWidth(HWND hWnd, HFONT hFont);
int CALLBACK GDIGetFontHeight(HWND hWnd, HFONT hFont);
void CALLBACK GDIDrawHorzSep(HWND hWnd, int X, int Y, int Width);
void CALLBACK GDIDrawVertSep(HWND hWnd, int X, int Y, int Height);
void CALLBACK GDIDrawLine(HWND hWnd, int X1, int Y1, int X2, int Y2, COLORREF LineColor);
void CALLBACK GDIDrawLineXOR(HWND hWnd, int X1, int Y1, int X2, int Y2, COLORREF LineColor);
int CALLBACK GDIDrawPixel(HWND hWnd, int X, int Y, int PixelColor);
void CALLBACK GDIWriteText(HDC hDC, int X, int Y, CStr Text, int TextColor, HFONT hTextFont, int TextTransparent, int BackGroundColor);
void CALLBACK GDIWriteClippedText(HDC hDC, int X, int Y, int Width, int Height, CStr Text, int TextColor, HFONT hTextFont, int TextTransparent, int BackGroundColor);
int CALLBACK GDIGetTextWidth(HWND hWnd, HFONT hFont, CStr Txt);
int CALLBACK GDIGetTextHeight(HWND hWnd, HFONT hFont, CStr Txt);
HDC CALLBACK GDICreateBackDC(LPBACKDC BackStruct);
void CALLBACK GDIDestroyBackDC(LPBACKDC BackStruct);
int CALLBACK GDIBlitBackDC(LPRECT Dimensions, LPBACKDC BackStruct);
int CALLBACK GDIColorCalcLuminosity(COLORREF Color, int LuminosityFactor);
HFONT CALLBACK GDIGetSerif(void);
HFONT CALLBACK GDIGetSerif10(void);
HFONT CALLBACK GDIGetCourierNew9(void);
int CALLBACK ControlNextHook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int CALLBACK ControlSendMessage(HWND hWnd, int Command, int lParam);
int CALLBACK ControlHeight(HWND hWnd);
int CALLBACK ControlClientTop(HWND hWnd);
int CALLBACK ControlClientLeft(HWND hWnd);
int CALLBACK ControlClientWidth(HWND hWnd);
int CALLBACK ControlClientHeight(HWND hWnd);
int CALLBACK ControlBringToTop(HWND hWnd);
int CALLBACK ControlBringToBottom(HWND hWnd);
int CALLBACK ControlSetTopMost(HWND hWnd);
int CALLBACK ControlRemTopMost(HWND hWnd);
void CALLBACK ControlRefresh(HWND hWnd);
void CALLBACK ControlRefreshLocal(HWND hWnd);
void CALLBACK ControlRepaint(HWND hWnd);
int CALLBACK ControlResize(HWND hControl, int CtlLeft, int CtlTop, int CtlWidth, int CtlHeight);
int CALLBACK ControlFreeze(HWND hControl, int FreezeState);
void CALLBACK ControlBound(HWND hParentControl, int &CtlLeft, int &CtlTop, int &CtlWidth, int &CtlHeight);
int CALLBACK ControlEnable(HWND hWnd, int CState);
int CALLBACK ControlVisible(HWND hWnd, int CState);
int CALLBACK ControlIsVisible(HWND hWnd);
int CALLBACK ControlIsEnabled(HWND hWnd);
CStr CALLBACK ControlGetText(HWND hWnd);
int CALLBACK ControlGetTextLen(HWND hWnd);
int CALLBACK ControlSetText(HWND hWnd, CStr TextToSet);
int CALLBACK ControlSetTextByAddr(HWND hWnd, int TextToSet);
int CALLBACK ControlGetNotifiedMsg(int lParam);
HWND CALLBACK ControlGetNotifiedhWnd(int lParam);
int CALLBACK ControlGetNotifiedID(int lParam);
int CALLBACK ControlTop(HWND hWnd);
int CALLBACK ControlLeft(HWND hWnd);
int CALLBACK ControlWidth(HWND hWnd);
HWND CALLBACK ControlGetHwndFromPoint(void);
int CALLBACK ControlGetNotifiedCommand(int wParam);
int CALLBACK ControlGetXMousePos(int lParam);
int CALLBACK ControlGetYMousePos(int lParam);
int CALLBACK ControlSetSerif8(HWND hWnd);
HFONT CALLBACK ControlGetFont(HWND hWnd);
HICON CALLBACK ControlGetIcon(HWND hWnd, int IconType);
int CALLBACK ControlGetHotKey(HWND hWnd);
int CALLBACK ControlSetFont(HWND hWnd, HFONT hFont);
int CALLBACK ControlSetFontNoRedraw(HWND hWnd, HFONT hFont);
int CALLBACK ControlIsWindowChild(HWND hWnd);
CStr CALLBACK ControlGetClassName(HWND hWnd);
int CALLBACK ControlSetClassCursor(HWND hWnd, HCURSOR hCursor);
int CALLBACK ControlHookWin(HWND hWnd, WNDPROC WindowProc);
int CALLBACK ControlUnHookWin(HWND hWnd);
int CALLBACK ControlGetWindowState(HWND hWnd);
int CALLBACK ControlClose(HWND hWnd);
LRESULT CALLBACK ControlCallwindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int ComDlgChooseColor(HWND hWnd, int DefaultCol);
CStr ComDlgGetOpenFileName(HWND  hWnd, CStr OFilters, CStr InitDir, int MultiSelect, CStr DefaultDir);
CStr ComDlgGetSaveFileName(HWND hWnd, CStr OFilters, CStr InitDir, CStr DefaultDir);
int ComDlgChooseFont(HWND hWnd, CStr FntName, int FntSize, int FixedOnly);
CStr ComDlgBrowseForFolder(HWND hWnd, CStr Title);
CStr ComDlgParseMultiFilesSelection(CStr SelectedFiles, int (CALLBACK *EnumProc)(char *, int), int SearchDirection, int UserValue);
extern "C" int CALLBACK AllocMem(int MemSize);
extern "C" void CALLBACK FreeMem(int MemHandle);

#endif
