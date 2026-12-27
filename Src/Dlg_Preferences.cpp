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
// Dlg_Preferences.cpp: Preferences form
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
// Includes
#include "Classes/WALib.h"
#include "MDI_Form.h"
#include "MsgCodeMax.h"
#include "MiscFunctions.h"
#include "Globals.h"
#include "Statusbar.h"
#include "Menus.h"
#include "Languages.h"
#include "ImageLists.h"
#include "ConstRes.h"
#include "ConstMisc.h"
#include "Splitters.h"
#include "APIDb.h"
#include "Crypt.h"
#include "MDI_Childs.h"
#include "Text.h"
#include "Dlg_Preferences.h"
#include "Dlg_EnterValue.h"
#include "Dlg_Registry.h"

// -----------------------------------------------------------------------
// Constants
#define TOOLTIP_ID 1000
#define MAX_TABS 4

#define EXT_REPLACE 1
#define EXT_INSERT 2
#define EXT_DELETE 3

#define BACKUP_SELDIR 4
#define BACKUP_DELETE 5

#define PROFILE_LOAD 6
#define PROFILE_SAVE 7

#define FOLDER_CHOOSE 8

#define FTPACC_CREATE 9
#define FTPACC_SAVE 10
#define FTPACC_DELETE 11

#define DEBUGGER_VALID 12

#define EXT_REPLACE_LANG 13
#define EXT_INSERT_LANG 14
#define EXT_DELETE_LANG 15
#define EXT_UP_LANG 16
#define EXT_DOWN_LANG 17

// -----------------------------------------------------------------------
// Variables
HWND FRMPreferencesSysTab;
HWND FRMPreferencesCmdOk;
HWND FRMPreferencesCmdCancel;
HWND FRMPreferenceshwnd;

// Controls (Page 1)
HWND FRMPreferencesPageEditor;
HWND FRMPreferencesPageFileExtensions;
HWND FRMPreferencesPageOther;
HWND FRMPreferencesPageFont;
HWND FRMPreferencesPageAutoSave;
HWND FRMPreferencesPageEditor2;
HWND FRMPreferencesPageLineNumbering;
HWND FRMPreferencesPageBackup;
HWND FRMPreferencesChkLeftMargin;
HWND FRMPreferencesChkWhiteSpaces;
HWND FRMPreferencesChkHighlightLine;
HWND FRMPreferencesChkCursorwrap;
HWND FRMPreferencesChkSyntaxHighlighting;
HWND FRMPreferencesChkLanguageScopeIndent;
HWND FRMPreferencesChkTextDragAndDrop;
HWND FRMPreferencesChkSmoothScrolling;
HWND FRMPreferencesChkLineNumberTooltip;
HWND FRMPreferencesChkCaretAlwaysVisible;
HWND FRMPreferencesChkTabsToSpaces;
HWND FRMPreferencesChkAutoCorrectKeywords;
HWND FRMPreferencesChkHorizontalSplitter;
HWND FRMPreferencesChkDetectChange;
HWND FRMPreferencesChkRememberState;
HWND FRMPreferencesChkUNIX;
HWND FRMPreferencesChkAutoZoom;
HWND FRMPreferencesChkOutputDates;
HWND FRMPreferencesCbLines;
HWND FRMPreferencesTxtLines;
HWND FRMPreferencesTxtFileExt;
HWND FRMPreferencesLbFileExt;
HWND FRMPreferencesTbFileExt;
HWND FRMPreferencesLbFont;
HWND FRMPreferencesCmdFontChoose;
HWND FRMPreferencesTabulations;
HWND FRMPreferencesRecentFiles;
HWND FRMPreferencesRecentProjects;
HWND FRMPreferencesCbSave;
HWND FRMPreferencesChkVerbose;
HWND FRMPreferencesChkSaveAll;
HWND FRMPreferencesChkMultiplesInst;
HWND FRMPreferencesChkRemember;
HWND FRMPreferencesChkBakFiles;
HWND FRMPreferencesChkDecorateBak;
HWND FRMPreferencesChkAcceptFiles;
HWND FRMPreferencesChkAutoMax;
HWND FRMPreferencesChkAutoClean;
HWND FRMPreferencesChkMinimize;
HWND FRMPreferencesChkOnTop;
HWND FRMPreferencesChkSaveBk;
HWND FRMPreferencesTxtBackupDir;
HWND FRMPreferencesTbBackup;

// Controls (Page 2)
HWND FRMPreferencesPageColors;
HWND FRMPreferencesPageAPIHelp;
HWND FRMPreferencesPageSDKHelp;
HWND FRMPreferencesPageCodeMax;
HWND FRMPreferencesPageDDKHelp;
HWND FRMPreferencesPageDirectXSDKHelp;
HWND FRMPreferencesPageExtrasLayouts;
HWND FRMPreferencesCodeMax;
HWND FRMPreferencesCbColors;
HWND FRMPreferencesTbColors;
HWND FRMPreferencesColBackGround;
HWND FRMPreferencesColLineNumber;
HWND FRMPreferencesColNumber;
HWND FRMPreferencesColStrings;
HWND FRMPreferencesColComments;
HWND FRMPreferencesColKeywords;
HWND FRMPreferencesColDirectives;
HWND FRMPreferencesColAPIHighlighting;
HWND FRMPreferencesColExtraHighLight1;
HWND FRMPreferencesColExtraHighLight2;
HWND FRMPreferencesColExtraHighLight3;
HWND FRMPreferencesColLuminosity;
HWND FRMPreferencesColToolTip;
HWND FRMPreferencesColNormalText;
HWND FRMPreferencesColMargin;
HWND FRMPreferencesColHighlightText;
HWND FRMPreferencesColRegisters;
HWND FRMPreferencesColExtraFunctions;
HWND FRMPreferencesColScopeKeywords;
HWND FRMPreferencesColSeparators;
HWND FRMPreferencesChkItalic;
HWND FRMPreferencesTxtWindowsAPI;
HWND FRMPreferencesCmdWindowsAPI;
HWND FRMPreferencesTxtMSDN;
HWND FRMPreferencesCmdMSDN;
HWND FRMPreferencesTxtDDK;
HWND FRMPreferencesCmdDDK;
HWND FRMPreferencesTxtDirectXSDK;
HWND FRMPreferencesCmdDirectXSDK;
HWND FRMPreferencesCbDefLang;
HWND FRMPreferencesCmdRegs;

// Controls (Page 3)
HWND FRMPreferencesPageFolders;
HWND FRMPreferencesPageProjects;
HWND FRMPreferencesPageProtoGen;
HWND FRMPreferencesStepListView;
HWND FRMPreferencesTxtROOTDIR;
HWND FRMPreferencesTxtBINDIR;
HWND FRMPreferencesTxtINCLUDEDIR;
HWND FRMPreferencesTxtLIBDIR;
HWND FRMPreferencesTxtHELPDIR;
HWND FRMPreferencesTbROOTDIR;
HWND FRMPreferencesTbBINDIR;
HWND FRMPreferencesTbINCLUDEDIR;
HWND FRMPreferencesTbLIBDIR;
HWND FRMPreferencesTbHELPDIR;
HWND FRMPreferencesTxtPROJECTSDIR;
HWND FRMPreferencesTbPROJECTSDIR;
HWND FRMPreferencesTxtArgs;
HWND FRMPreferencesCbDebugger;
HWND FRMPreferencesCmdDebugger;
HWND FRMPreferencesTbValidDebugger;
HWND FRMPreferencesCbSkin;
HWND FRMPreferencesTxtGenProg;
HWND FRMPreferencesCmdGenProg;
HWND FRMPreferencesTxtGenSource;
HWND FRMPreferencesTxtGenDest;

// Controls (Page 4)
HWND FRMPreferencesPageFTPManage;
HWND FRMPreferencesPageAccountInfos;
HWND FRMPreferencesPageTransfersTypes;
HWND FRMPreferencesCbAccounts;
HWND FRMPreferencesTbAccounts;
HWND FRMPreferencesTxtIP;
HWND FRMPreferencesChkAnonymous;
HWND FRMPreferencesTxtUserName;
HWND FRMPreferencesTxtPassword;
HWND FRMPreferencesCbPasswordType;
HWND FRMPreferencesTxtInitialPath;
HWND FRMPreferencesTxtFTPPort;
HWND FRMPreferencesTxtFTPTimeOut;
HWND FRMPreferencesRBASCII;
HWND FRMPreferencesRBBinary;
HWND FRMPreferencesChkPassive;

// Controls (Page 5)
HWND FRMPreferencesPageCodingHelp;
HWND FRMPreferencesPageExtrasLayouts2;
HWND FRMPreferencesChkWinAPITooltipInfos;
HWND FRMPreferencesChkUseFncDB;
HWND FRMPreferencesChkUseConstDB;
HWND FRMPreferencesTxtAPILines;
HWND FRMPreferencesChkShowSplash;
HWND FRMPreferencesChkTVSingle;
HWND FRMPreferencesChkTVTool;
HWND FRMPreferencesChkRecentDoc;
HWND FRMPreferencesChkAutoOut;
HWND FRMPreferencesChkUseFileDir;
HWND FRMPreferencesChkCreateDrop;
HWND FRMPreferencesChkSaveProjectState;
HWND FRMPreferencesChkConfirmBeforeExit;
HWND FRMPreferencesChkSaveFontWhenExiting;
HWND FRMPreferencesPageLanguages;
HWND FRMPreferencesTbLanguages;
HWND FRMPreferencesLbLanguages;
HWND FRMPreferencesTxtLanguageFile;
HWND FRMPreferencesTxtLanguageExtensions;
HWND FRMPreferencesLbLanguageFile;
HWND FRMPreferencesLbLanguageExtensions;
HWND FRMPreferencesLbLanguageDescName;
HWND FRMPreferencesLbLanguageDescCopyright;
HWND FRMPreferencesLbLanguageDescComment;

// Other variables
CStr FRMPreferencesRetVal;
HFONT LblFont;

// Profiles variables
COLORREF Prof_BackColor;
COLORREF Prof_NormText;
COLORREF Prof_HighText;
COLORREF Prof_MarginColor;
COLORREF Prof_LinesColor;
COLORREF Prof_NumbersColorValue;
COLORREF Prof_StringsColorValue;
COLORREF Prof_CommentsColorValue;
// Scope keywords
COLORREF Prof_KeyWordsColorValue;
COLORREF Prof_APIHighColor;
// FRMPreferencesColKeywords
COLORREF Prof_ColorAValue;
// FRMPreferencesColSeparators
COLORREF Prof_ColorBValue;
// FRMPreferencesColDirectives
COLORREF Prof_ColorCValue;
// FRMPreferencesColRegisters
COLORREF Prof_ColorDValue;
// FRMPreferencesColExtraFunctions
COLORREF Prof_ColorEValue;
// FRMPreferencesColExtraHighLight1
COLORREF Prof_ColorFValue;
// FRMPreferencesColExtraHighLight2
COLORREF Prof_ColorGValue;
// FRMPreferencesColExtraHighLight3
COLORREF Prof_ColorHValue;

// Used for luminosity
COLORREF Orig_Prof_BackColor;
COLORREF Orig_Prof_NormText;
COLORREF Orig_Prof_HighText;
COLORREF Orig_Prof_MarginColor;
COLORREF Orig_Prof_LinesColor;
COLORREF Orig_Prof_NumbersColorValue;
COLORREF Orig_Prof_StringsColorValue;
COLORREF Orig_Prof_CommentsColorValue;
COLORREF Orig_Prof_KeyWordsColorValue;
COLORREF Orig_Prof_APIHighColor;
COLORREF Orig_Prof_ColorAValue;
COLORREF Orig_Prof_ColorBValue;
COLORREF Orig_Prof_ColorCValue;
COLORREF Orig_Prof_ColorDValue;
COLORREF Orig_Prof_ColorEValue;
COLORREF Orig_Prof_ColorFValue;
COLORREF Orig_Prof_ColorGValue;
COLORREF Orig_Prof_ColorHValue;

int Prof_ItalicComment;
int Prof_Luminosity;

int FRMPreferencesFirstTab;

CM_RANGE LineRange;
CStr NewAccountName;
int FRMPreferencesInFtpCreation;

CStr PrefsGenProg;
CStr PrefsGenCmd;
CStr PrefsGenDest;

CStr PrfCurrentSkin;
CList <char *> PrgSkinArray;
CList <HWND> PrgSkinLabels;
CList <HWND> PrgSkinControls;
CList <char *> PrgSkinControlsDest;
CList <HWND> SkinListViews;

HWND Assigned_ToolTip;

CStr OldCurFontName;
int OldCurFontSize;

// -----------------------------------------------------------------------
// Private functions
LRESULT CALLBACK FRMPreferencesFrameGeneral(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameColors(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameExtensions(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesCMHook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameCodeMax(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameManagment(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RadioHook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameMain(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameBuilding(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK PropStepListViewProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK FRMPreferencesFrameLanguages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
CStr Get_LanguageFileName(int Idx);
CStr Get_LanguageExtensions(int Idx);
void AddNewDebugger(HWND hCombo, CStr Debugger);
void Dispatch_LanguageName(int Idx);
int Is_LanguagePresent(CStr Name);
CStr Get_Store_LanguageName(void);
CStr Get_Store_LanguageExtensions(void);
int Save_Language_Idx(HWND hwnd);

// -----------------------------------------------------------------------
// Display preferences according to Tab argument
void DisplayPreferences(int Tab)
{
    FRMPreferencesFirstTab = Tab;
    CreateModalDialog(-1, -1, 527, 370, hMDIform.hWnd, FRMPreferencesProc, WS_BORDER | WS_CAPTION | WS_SYSMENU, 1);
    if(RefreshPreferences == 0)
    {
        CurFontName = OldCurFontName;
        CurFontSize = OldCurFontSize;
    }
    TextReFont(NULL);
    if(RefreshPreferences == 1)
    {
        RefreshChilds();
    }
    if(NbForms != 0) RefreshStatusBar(CurrentForm);
    else ClearStatusBarParts();
}

// -----------------------------------------------------------------------
// Initialize Form
int CALLBACK FRMPreferencesProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT CreatePs;
    int i = 0;
    CStr BufString;
    int LbOldIdx = 0;
    CStr Name;
    CStr Extensions;
    CStr Name1;
    CStr Name2;

    switch(uMsg)
    {
        case WM_SYSCOLORCHANGE:
            ListViewSetBackColor(FRMPreferencesStepListView, GetSysColor(COLOR_WINDOW));
            for(i = 0; i < SkinListViews.Amount(); i++)
            {
                if(SkinListViews.Get(i)->Content != 0) ListViewSetBackColor(SkinListViews.Get(i)->Content, GetSysColor(COLOR_WINDOW));
            }
            break;
        case WM_INITDIALOG:
            FRMPreferencesInFtpCreation = 0;
            RefreshPreferences = 0;
            OldCurFontName = CurFontName;
            OldCurFontSize = CurFontSize;
            FRMPreferenceshwnd = hwndDlg;
            ControlSetText(hwndDlg, AppTitle + (CStr) " preferences");
            FRMPreferencesSysTab = CreateSysTab(2, 1, 520, 334, hwndDlg, 0, 0, GlobalImageList1, WS_TABSTOP | TCS_BUTTONS | TCS_FLATBUTTONS | TCS_HOTTRACK);
            SysTabSetSeparators(FRMPreferencesSysTab, 0);
            SysTabAddItem(FRMPreferencesSysTab, "General", 0, ICON_PROPERTIES);
            SysTabAddItem(FRMPreferencesSysTab, "Editor layouts", 1, ICON_COLORS);
            SysTabAddItem(FRMPreferencesSysTab, "Compiler/Assembler", 2, ICON_ASM);
            SysTabAddItem(FRMPreferencesSysTab, "FTP accounts", 3, ICON_EARTH);
            SysTabAddItem(FRMPreferencesSysTab, "Extras options", 4, ICON_STAR);
            CreatePreferencesPage1(hwndDlg);
            CreatePreferencesPage2(hwndDlg);
            CreatePreferencesPage3(hwndDlg);
            CreatePreferencesPage4(hwndDlg);
            CreatePreferencesPage5(hwndDlg);
            BuildFTP(FRMPreferencesCbAccounts);
            FRMPreferencesCmdOk = CreateButton(368, 344, 77, 23, hwndDlg, "Ok", 1, 0, 0, 0, BS_DEFPUSHBUTTON | WS_GROUP | WS_TABSTOP, Buttons_StaticEdge);
            FRMPreferencesCmdCancel = CreateButton(447, 344, 77, 23, hwndDlg, "Cancel", 2, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
            FillProfil();
            FillPreferences();
            Fillskins();
            FillCurrentSkin();
            FillDefLanguage();
            FillLanguagesList();
            FRMPreferencesInitCodeMax(FRMPreferencesCodeMax);
            SysTabSetCurrentItem(FRMPreferencesSysTab, FRMPreferencesFirstTab);
            FRMPreferencesChangeCurrentTab();
            FreezeTimer = 1;
			SetWindowMode(hwndDlg);
            return(1);
        case WM_SIZE:
            ListBoxSetHorzScrollWidth(FRMPreferencesLbFileExt, ControlWidth(FRMPreferencesLbFileExt) * 2);
            ListBoxSetHorzScrollWidth(FRMPreferencesLbLanguages, ControlWidth(FRMPreferencesLbLanguages) * 2);
            break;
        case WM_NOTIFY:
            switch(ControlGetNotifiedMsg(lParam))
            {
                case TCN_SELCHANGE:
                    FRMPreferencesChangeCurrentTab();
                    return(0);
                case TTN_NEEDTEXT:
                    switch(ControlGetNotifiedID(lParam))
                    {
                        case BACKUP_SELDIR:
                            ToolBarDisplayToolTip("Select new backup dir", lParam);
                            return(0);
                        case BACKUP_DELETE:
                            ToolBarDisplayToolTip("Empty selected dir", lParam);
                            return(0);
                        case EXT_REPLACE:
                        case EXT_REPLACE_LANG:
                            ToolBarDisplayToolTip("Replace entry", lParam);
                            return(0);
                        case EXT_INSERT:
                        case EXT_INSERT_LANG:
                            ToolBarDisplayToolTip("Insert new entry", lParam);
                            return(0);
                        case EXT_DELETE:
                        case EXT_DELETE_LANG:
                            ToolBarDisplayToolTip("Delete entry", lParam);
                            return(0);
                        case PROFILE_LOAD:
                            ToolBarDisplayToolTip("Load selected colors profile", lParam);
                            return(0);
                        case PROFILE_SAVE:
                            ToolBarDisplayToolTip("Save colors profile", lParam);
                            return(0);
                        case FOLDER_CHOOSE:
                            ToolBarDisplayToolTip("Select a directory", lParam);
                            return(0);
                        case FTPACC_CREATE:
                            ToolBarDisplayToolTip("Create a new account", lParam);
                            return(0);
                        case FTPACC_SAVE:
                            ToolBarDisplayToolTip("Update current account", lParam);
                            return(0);
                        case FTPACC_DELETE:
                            ToolBarDisplayToolTip("Delete current account", lParam);
                            return(0);
                        case DEBUGGER_VALID:
                            ToolBarDisplayToolTip("Add entry into list", lParam);
                            return(0);
                        case EXT_UP_LANG:
                            ToolBarDisplayToolTip("Move entry up", lParam);
                            return(0);
                        case EXT_DOWN_LANG:
                            ToolBarDisplayToolTip("Move entry down", lParam);
                            return(0);

                    }
            }
            break;
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesCmdOk)
            {
                if(!Save_Language_Idx(hwndDlg))
                {
                    return(0);
                }
                if(FRMPreferencesInFtpCreation == 1)
                {
                    if(MiscMsgBox(hwndDlg, "Current FTP account not saved.\rSave it now ?", MB_QUESTION, Requesters) == IDYES) SaveFTPProps();
                }
                SavePrefs();
                RefreshPreferences = 1;
                ControlClose(hwndDlg);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdCancel)
            {
                ControlClose(hwndDlg);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdMSDN)
            {
                GetHelpFile(FRMPreferencesTxtMSDN);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdDDK)
            {
                GetHelpFile(FRMPreferencesTxtDDK);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdWindowsAPI)
            {
                GetHelpFile(FRMPreferencesTxtWindowsAPI);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdDirectXSDK)
            {
                GetHelpFile(FRMPreferencesTxtDirectXSDK);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdRegs)
            {
                CreateModalDialog(-1, -1, 334, 215, FRMPreferenceshwnd, FRMRegsProc, WS_BORDER | WS_CAPTION | WS_SYSMENU, 1);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdGenProg)
            {
                GetGenProtoProg();
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesCmdDebugger)
            {
                GetDebugger(FRMPreferencesCbDebugger);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbBackup)
            {
                switch(wParam)
                {
                    case BACKUP_SELDIR:
                        FRMPreferencesSelectBakDir();
                        return(0);
                    case BACKUP_DELETE:
                        ControlSetText(FRMPreferencesTxtBackupDir, "");
                        return(0);
                }
            }
            else if((HWND) lParam == FRMPreferencesTbFileExt)
            {
                switch(wParam)
                {
                    case EXT_REPLACE:
                        if(ListBoxCount(FRMPreferencesLbFileExt) != 0)
                        {
                            LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbFileExt);
                            if(ControlGetText(FRMPreferencesTxtFileExt).Len() != 0)
                            {
                                if(ListBoxGetSelItemIndex(FRMPreferencesLbFileExt) != -1)
                                {
                                    ListBoxReplaceItem(FRMPreferencesLbFileExt, ListBoxGetSelItemIndex(FRMPreferencesLbFileExt), ControlGetText(FRMPreferencesTxtFileExt));
                                    ListBoxSetIndex(FRMPreferencesLbFileExt, LbOldIdx);
                                    FillDefLanguage();
                                    SetFocus(FRMPreferencesLbFileExt);
                                }
                            }
                        }
                        return(0);
                    case EXT_INSERT:
                        LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbFileExt);
                        if(ControlGetText(FRMPreferencesTxtFileExt).Len() != 0)
                        {
                            if(ListBoxGetSelItemIndex(FRMPreferencesLbFileExt) != -1)
                            {
AddFileExt:                     ListBoxAddItem(FRMPreferencesLbFileExt, ControlGetText(FRMPreferencesTxtFileExt), ListBoxGetSelItemIndex(FRMPreferencesLbFileExt));
                                ListBoxSetIndex(FRMPreferencesLbFileExt, LbOldIdx);
                                FillDefLanguage();
                                SetFocus(FRMPreferencesLbFileExt);
                            }
                            else
                            {
                                LbOldIdx = ListBoxCount(FRMPreferencesLbFileExt);
                                ListBoxSetIndex(FRMPreferencesLbFileExt, ListBoxCount(FRMPreferencesLbFileExt));
                                goto AddFileExt;
                            }
                        }
                        return(0);
                    case EXT_DELETE:
                        LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbFileExt);
                        if(ListBoxCount(FRMPreferencesLbFileExt) != 0)
                        {
                            if(ListBoxGetSelItemIndex(FRMPreferencesLbFileExt) != -1)
                            {
                                ListBoxDeleteItem(FRMPreferencesLbFileExt, ListBoxGetSelItemIndex(FRMPreferencesLbFileExt));
                                if(ListBoxCount(FRMPreferencesLbFileExt) != 0)
                                {
                                    if(LbOldIdx > (ListBoxCount(FRMPreferencesLbFileExt) - 1)) LbOldIdx = ListBoxCount(FRMPreferencesLbFileExt) - 1;
                                    if(LbOldIdx != -1) ListBoxSetIndex(FRMPreferencesLbFileExt, LbOldIdx);
                                    ControlSetText(FRMPreferencesTxtFileExt, ListBoxGetItem(FRMPreferencesLbFileExt, ListBoxGetSelItemIndex(FRMPreferencesLbFileExt)));
                                    FillDefLanguage();
                                    SetFocus(FRMPreferencesLbFileExt);
                                }
                                else
                                {
                                    ControlSetText(FRMPreferencesTxtFileExt, "");
                                    FillDefLanguage();
                                }
                            }
                            if(ListBoxCount(FRMPreferencesLbFileExt) == 0) SetFocus(FRMPreferencesTxtFileExt);
                        }
                        else
                        {
                            SetFocus(FRMPreferencesTxtFileExt);
                        }
                        return(0);
                }
            }
            else if((HWND) lParam == FRMPreferencesTbColors)
            {
                switch(wParam)
                {
                    case PROFILE_LOAD:
                        if(ControlGetText(FRMPreferencesCbColors).Len() == 0)
                        {
                            MiscMsgBox(FRMPreferenceshwnd, "Select a profile name.", MB_ERROR, Requesters);
                            SetFocus(FRMPreferencesCbColors);
                        }
                        else
                        {
                            LoadColorsProfile(ControlGetText(FRMPreferencesCbColors));
                        }
                        return(0);
                    case PROFILE_SAVE:
                        if(SaveColorsProfile(ControlGetText(FRMPreferencesCbColors)) == 0)
                        {
                            MiscMsgBox(FRMPreferenceshwnd, "Enter a profile name.", MB_ERROR, Requesters);
                            SetFocus(FRMPreferencesCbColors);
                        }
                        return(0);
                }
            }
            else if((HWND) lParam == FRMPreferencesTbROOTDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtROOTDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbBINDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtBINDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbINCLUDEDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtINCLUDEDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbLIBDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtLIBDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbHELPDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtHELPDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbPROJECTSDIR)
            {
                FRMPreferencesChooseROOTDIR(FRMPreferencesTxtPROJECTSDIR);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbValidDebugger)
            {
                // Add teh entry into the list
                BufString = ControlGetText(FRMPreferencesCbDebugger);
                ComboBoxSaveInIniFile(FRMPreferencesCbDebugger, BufString, "ExtDebuggers", MainIniFile);
                AddNewDebugger(FRMPreferencesCbDebugger, BufString);
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbAccounts)
            {
                switch(wParam)
                {
                    // New FTP account
                    case FTPACC_CREATE:
                        FRMPreferencesInFtpCreation = 0;
                        // Ask user for a new account name
                        NewAccountName = MiscInputBox(FRMPreferenceshwnd, "Enter new FTP account name", ICON_ASKDIR, "", 0, INPUTBOX_SIMPLETEXT, "");
                        if(NewAccountName.Len() != 0)
                        {
                            if(ComboBoxItemExist(FRMPreferencesCbAccounts, NewAccountName) != -1)
                            {
                                MiscMsgBox(FRMPreferenceshwnd, "This account already exists.", MB_ERROR, Requesters);
                                return(0);
                            }
                            ComboBoxSetIndex(FRMPreferencesCbAccounts, ComboBoxAddItem(FRMPreferencesCbAccounts, NewAccountName, -1));
                            ResetFTPProps();
                            FRMPreferencesInFtpCreation = 1;
                        }
                        SetFocus(FRMPreferencesTxtIP);
                        return(0);
                    // Save FTP account
                    case FTPACC_SAVE:
                        SaveFTPProps();
                        FRMPreferencesInFtpCreation = 0;
                        return(0);
                    // Delete FTP account
                    case FTPACC_DELETE:
                        if(ComboBoxCount(FRMPreferencesCbAccounts) != 0)
                        {
                            if(MiscMsgBox(FRMPreferenceshwnd, "Do you really want to delete this account ?", MB_QUESTION, Requesters) == IDYES) {
                                DeleteAccountFromIni(ControlGetText(FRMPreferencesCbAccounts));
                                ComboBoxDeleteItem(FRMPreferencesCbAccounts, ComboBoxGetIndex(FRMPreferencesCbAccounts));
                                if(ComboBoxCount(FRMPreferencesCbAccounts) != 0)
                                {
                                    ComboBoxSetIndex(FRMPreferencesCbAccounts, 0);
                                    FillFTPProps();
                                }
                                else
                                {
                                    ResetFTPProps();
                                    ComboBoxSetIndex(FRMPreferencesCbAccounts, -1);
                                }
                            }
                        }
                        FRMPreferencesInFtpCreation = 0;
                        return(0);
                }
            }
            else if((HWND) lParam == FRMPreferencesCmdFontChoose)
            {
                FRMPreferencesSelectFont();
                return(0);
            }
            else if((HWND) lParam == FRMPreferencesTbLanguages)
            {
                switch(wParam)
                {
                    case EXT_REPLACE_LANG:
                        if(ListBoxCount(FRMPreferencesLbLanguages) != 0)
                        {
                            LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbLanguages);
                            if(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages) != -1)
                            {
                                Name = Get_Store_LanguageName();
                                if(Name.Len())
                                {
                                    Extensions = Get_Store_LanguageExtensions();
                                    if(Extensions.Len())
                                    {
                                        ListBoxReplaceItem(FRMPreferencesLbLanguages,
                                                           ListBoxGetSelItemIndex(FRMPreferencesLbLanguages),
                                                           Name + (CStr) " (" + Extensions + (CStr) ")");
                                        ListBoxSetIndex(FRMPreferencesLbLanguages, LbOldIdx);
                                        SetFocus(FRMPreferencesLbLanguages);
                                    }
                                    else
                                    {
                                        MiscMsgBox(hwndDlg, "Invalid language extensions.", MB_ERROR, Requesters);
                                    }
                                }
                                else
                                {
                                    MiscMsgBox(hwndDlg, "Invalid language name.", MB_ERROR, Requesters);
                                }
                            }
                        }
                        return(0);
                    case EXT_INSERT_LANG:
                        LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbLanguages);
                        Name = Get_Store_LanguageName();
                        if(Name.Len())
                        {
                            Extensions = Get_Store_LanguageExtensions();
                            if(Extensions.Len())
                            {
                                if(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages) != -1)
                                {
                                    if(!Is_LanguagePresent(Name))
                                    {
AddLanguage:                            ListBoxAddItem(FRMPreferencesLbLanguages, Name + (CStr) " (" + Extensions + (CStr) ")",
                                                       ListBoxGetSelItemIndex(FRMPreferencesLbLanguages));
                                        ListBoxSetIndex(FRMPreferencesLbLanguages, LbOldIdx);
                                        SetFocus(FRMPreferencesLbLanguages);
                                    }
                                    else
                                    {
                                        MiscMsgBox(hwndDlg, "Language already exists.", MB_ERROR, Requesters);
                                    }
                                }
                                else
                                {
                                    LbOldIdx = ListBoxCount(FRMPreferencesLbLanguages);
                                    ListBoxSetIndex(FRMPreferencesLbLanguages, ListBoxCount(FRMPreferencesLbLanguages));
                                    goto AddLanguage;
                                }
                            }
                            else
                            {
                                MiscMsgBox(hwndDlg, "Invalid language extensions.", MB_ERROR, Requesters);
                            }
                        }
                        else
                        {
                            MiscMsgBox(hwndDlg, "Invalid language name.", MB_ERROR, Requesters);
                        }
                        return(0);
                    case EXT_DELETE_LANG:
                        LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbLanguages);
                        if(ListBoxCount(FRMPreferencesLbLanguages) != 0)
                        {
                            if(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages) != -1)
                            {
                                ListBoxDeleteItem(FRMPreferencesLbLanguages, ListBoxGetSelItemIndex(FRMPreferencesLbLanguages));
                                if(ListBoxCount(FRMPreferencesLbLanguages) != 0)
                                {
                                    if(LbOldIdx > (ListBoxCount(FRMPreferencesLbLanguages) - 1)) LbOldIdx = ListBoxCount(FRMPreferencesLbLanguages) - 1;
                                    if(LbOldIdx != -1) ListBoxSetIndex(FRMPreferencesLbLanguages, LbOldIdx);
                                    Dispatch_LanguageName(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages));
                                    SetFocus(FRMPreferencesLbLanguages);
                                }
                                else
                                {
                                    Dispatch_LanguageName(0);
                                    SetFocus(FRMPreferencesTxtFileExt);
                                }
                            }
                            if(ListBoxCount(FRMPreferencesLbLanguages) == 0) SetFocus(FRMPreferencesLbLanguages);
                        }
                        else
                        {
                            SetFocus(FRMPreferencesLbLanguages);
                        }
                        return(0);
                    case EXT_UP_LANG:
                        if(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages) != -1)
                        {
                            LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbLanguages);
                            if(LbOldIdx > 0)
                            {
                                Name1 = ListBoxGetItem(FRMPreferencesLbLanguages, LbOldIdx);
                                Name2 = ListBoxGetItem(FRMPreferencesLbLanguages, LbOldIdx - 1);
                                ListBoxReplaceItem(FRMPreferencesLbLanguages, LbOldIdx - 1, Name1);
                                ListBoxReplaceItem(FRMPreferencesLbLanguages, LbOldIdx, Name2);
                                ListBoxSetIndex(FRMPreferencesLbLanguages, LbOldIdx - 1);
                                SetFocus(FRMPreferencesLbLanguages);
                            }
                        }
                        return(0);
                    case EXT_DOWN_LANG:
                        if(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages) != -1)
                        {
                            LbOldIdx = ListBoxGetSelItemIndex(FRMPreferencesLbLanguages);
                            if(LbOldIdx < ListBoxCount(FRMPreferencesLbLanguages) - 1)
                            {
                                Name1 = ListBoxGetItem(FRMPreferencesLbLanguages, LbOldIdx);
                                Name2 = ListBoxGetItem(FRMPreferencesLbLanguages, LbOldIdx + 1);
                                ListBoxReplaceItem(FRMPreferencesLbLanguages, LbOldIdx + 1, Name1);
                                ListBoxReplaceItem(FRMPreferencesLbLanguages, LbOldIdx, Name2);
                                ListBoxSetIndex(FRMPreferencesLbLanguages, LbOldIdx + 1);
                                SetFocus(FRMPreferencesLbLanguages);
                            }
                        }
                        return(0);
                }
            }
            break;
        case WM_PAINT:
            BeginPaint(hwndDlg, &CreatePs);
            GDIDrawHorzSep(hwndDlg, 0, 337, 527);
            EndPaint(hwndDlg, &CreatePs);
            break;
        case WM_CLOSE:
            if(LblFont != 0) DeleteObject(LblFont);
            FreezeTimer = 0;
            EndDialog(hwndDlg, 0);
            FocusOnActiveChild();
            break;
    }
    return(0);
}

// -----------------------------------------------------------------------
// Create first preferences page
void CreatePreferencesPage1(HWND hParent)
{
    FRMPreferencesPageEditor = CreateFrame(4, 26, 155, 306, hParent, "Editor", 0, 0, 0);
    FRMPreferencesPageFileExtensions = CreateFrame(161, 26, 232, 183, hParent, "Files extensions", 0, &FRMPreferencesFrameExtensions, 0);
    FRMPreferencesPageFont = CreateFrame(161, 209, 232, 41, hParent, "Font", 0, 0, 0);
    FRMPreferencesPageLineNumbering = CreateFrame(161, 250, 232, 41, hParent, "Lines numbering", 0, 0, 0);
    FRMPreferencesPageOther = CreateFrame(395, 26, 128, 72, hParent, "Other", 0, 0, 0);
    FRMPreferencesPageAutoSave = CreateFrame(395, 98, 128, 56, hParent, "AutoSave", 0, 0, 0);
    FRMPreferencesPageEditor2 = CreateFrame(395, 154, 128, 178, hParent, "Editor", 0, &FRMPreferencesFrameGeneral, 0);
    FRMPreferencesPageBackup = CreateFrame(161, 291, 232, 41, hParent, "Default backup directory", 0, 0, 0);
    FRMPreferencesChkLeftMargin = CreateCheckBox(11, 21 - 7, 140, 15, FRMPreferencesPageEditor, "Left margin", 11, 0, WS_TABSTOP | WS_GROUP, 0);
    FRMPreferencesChkWhiteSpaces = CreateCheckBox(11, 37 - 7, 140, 15, FRMPreferencesPageEditor, "White spaces", 12, 0, WS_TABSTOP, 0);
    FRMPreferencesChkHighlightLine = CreateCheckBox(11, 53 - 7, 140, 15, FRMPreferencesPageEditor, "Highlight selected line", 13, 0, WS_TABSTOP, 0);
    FRMPreferencesChkCursorwrap = CreateCheckBox(11, 69 - 7, 140, 15, FRMPreferencesPageEditor, "Cursor wrap", 14, 0, WS_TABSTOP, 0);
    FRMPreferencesChkSyntaxHighlighting = CreateCheckBox(11, 85 - 7, 140, 15, FRMPreferencesPageEditor, "Syntax highlighting", 15, 0, WS_TABSTOP, 0);
    FRMPreferencesChkLanguageScopeIndent = CreateCheckBox(11, 101 - 7, 140, 15, FRMPreferencesPageEditor, "Language scope indent", 16, 0, WS_TABSTOP, 0);
    FRMPreferencesChkTextDragAndDrop = CreateCheckBox(11, 117 - 7, 140, 15, FRMPreferencesPageEditor, "Text drag and drop", 17, 0, WS_TABSTOP, 0);
    CheckBoxSetState(FRMPreferencesChkTextDragAndDrop, 1);
    FRMPreferencesChkSmoothScrolling = CreateCheckBox(11, 133 - 7, 140, 15, FRMPreferencesPageEditor, "Smooth scrolling", 18, 0, WS_TABSTOP, 0);
    FRMPreferencesChkLineNumberTooltip = CreateCheckBox(11, 149 - 7, 140, 15, FRMPreferencesPageEditor, "Line number tooltip", 19, 0, WS_TABSTOP, 0);
    FRMPreferencesChkCaretAlwaysVisible = CreateCheckBox(11, 165 - 7, 140, 15, FRMPreferencesPageEditor, "Caret always visible", 20, 0, WS_TABSTOP, 0);
    FRMPreferencesChkTabsToSpaces = CreateCheckBox(11, 181 - 7, 140, 15, FRMPreferencesPageEditor, "Tabs to spaces", 21, 0, WS_TABSTOP, 0);
    FRMPreferencesChkHorizontalSplitter = CreateCheckBox(11, 197 - 7, 140, 15, FRMPreferencesPageEditor, "Horizontal splitter", 23, 0, WS_TABSTOP, 0);
    FRMPreferencesChkDetectChange = CreateCheckBox(11, 213- 7, 140, 15, FRMPreferencesPageEditor, "File change detection", 24, 0, WS_TABSTOP, 0);
    FRMPreferencesChkRememberState = CreateCheckBox(11, 229 - 7, 140, 15, FRMPreferencesPageEditor, "Remember last state", 25, 0, WS_TABSTOP, 0);
    FRMPreferencesChkUNIX = CreateCheckBox(11, 245 - 7, 140, 15, FRMPreferencesPageEditor, "Auto convert Unix files", 26, 0, WS_TABSTOP, 0);
    FRMPreferencesChkAutoZoom = CreateCheckBox(11, 261 - 7, 140, 15, FRMPreferencesPageEditor, "Auto focus opened files", 27, 0, WS_TABSTOP, 0);
    FRMPreferencesChkOutputDates = CreateCheckBox(11, 277 - 7, 140, 15, FRMPreferencesPageEditor, "Date prefix in output", 28, 0, WS_TABSTOP, 0);
    FRMPreferencesChkSaveAll = CreateCheckBox(11, 293 - 7, 140, 15, FRMPreferencesPageEditor, "Save before user cmd", 29, 0, WS_TABSTOP, 0);
    FRMPreferencesCbLines = CreateComboBox(39, 15, 84, 150, FRMPreferencesPageLineNumbering, "", 30, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    ComboBoxAddItem(FRMPreferencesCbLines, "(None)", -1);
    ComboBoxAddItem(FRMPreferencesCbLines, "Binary", -1);
    ComboBoxAddItem(FRMPreferencesCbLines, "Decimal", -1);
    ComboBoxAddItem(FRMPreferencesCbLines, "Hexadecimal", -1);
    ComboBoxAddItem(FRMPreferencesCbLines, "Octal", -1);
    ComboBoxSetIndex(FRMPreferencesCbLines, 0);
    CreateLabel(5, 18, 33, 15, FRMPreferencesPageLineNumbering, "Style :", 0, 0, 0, 0);
    CreateLabel(126, 18, 44, 15, FRMPreferencesPageLineNumbering, "Start at :", 0, 0, 0, 0);
    FRMPreferencesTxtLines = CreateTextBox(172, 15, 54, 20, FRMPreferencesPageLineNumbering, "", 31, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    FRMPreferencesTxtFileExt = CreateTextBox(5, 15, 222, 20, FRMPreferencesPageFileExtensions, "", 32, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesLbFileExt = CreateListBox(4, 36, 197, 143, FRMPreferencesPageFileExtensions, 33, 0, 0, WS_TABSTOP | WS_HSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbFileExt = CreateToolBar(203 + 161, 37 + 26, 25, 72, hParent, GlobalImageList1, 34, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBSTYLE_WRAPABLE | WS_TABSTOP | TBS_FIXEDLENGTH, 0);
    ToolBarAddButton(FRMPreferencesTbFileExt, "", EXT_REPLACE, ICON_REPLACE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbFileExt, "", EXT_INSERT, ICON_INSERT, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbFileExt, "", EXT_DELETE, ICON_DELETE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    FRMPreferencesLbFont = CreateLabel(7, 17, 195, 15, FRMPreferencesPageFont, "", 0, 0, 0, 0);
    FRMPreferencesCmdFontChoose = CreateButton(202 + 161, 14 + 209, 25, 21, hParent, "...", 35, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
    CreateLabel(27, 12, 63, 15, FRMPreferencesPageOther, "Tabulations :", 0, 0, 0, 0);
    FRMPreferencesTabulations = CreateTextBox(92, 10, 27, 20, FRMPreferencesPageOther, "", 36, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    CreateLabel(26, 31, 63, 15, FRMPreferencesPageOther, "Recent files :", 0, 0, 0, 0);
    FRMPreferencesRecentFiles = CreateTextBox(92, 29, 27, 20, FRMPreferencesPageOther, "", 37, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    CreateLabel(7, 50, 84, 15, FRMPreferencesPageOther, "Recent projects :", 0, 0, 0, 0);
    FRMPreferencesRecentProjects = CreateTextBox(92, 48, 27, 20, FRMPreferencesPageOther, "", 38, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    FRMPreferencesCbSave = CreateComboBox(7, 14, 114, 150, FRMPreferencesPageAutoSave, "", 39, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    ComboBoxAddItem(FRMPreferencesCbSave, "(None)", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "1 minute", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "2 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "5 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "10 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "15 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "30 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "45 minutes", -1);
    ComboBoxAddItem(FRMPreferencesCbSave, "1 hour", -1);
    ComboBoxSetIndex(FRMPreferencesCbSave, 0);
    FRMPreferencesChkVerbose = CreateCheckBox(7, 37, 115, 15, FRMPreferencesPageAutoSave, "Display files to save", 40, 0, WS_TABSTOP, 0);
    FRMPreferencesChkMultiplesInst = CreateCheckBox(5, 9 + 5, 120, 15, FRMPreferencesPageEditor2, "Multiple instances", 41, 0, WS_TABSTOP, 0);
    FRMPreferencesChkRemember = CreateCheckBox(5, 25 + 5, 120, 15, FRMPreferencesPageEditor2, "Remember last pos", 42, 0, WS_TABSTOP, 0);
    FRMPreferencesChkBakFiles = CreateCheckBox(5, 41 + 5, 120, 15, FRMPreferencesPageEditor2, "Create .BAK files", 43, 0, WS_TABSTOP, 0);
    FRMPreferencesChkDecorateBak = CreateCheckBox(5, 57 + 5, 120, 15, FRMPreferencesPageEditor2, "Decorate .BAK files", 44, 0, WS_TABSTOP, 0);
    FRMPreferencesChkAcceptFiles = CreateCheckBox(5, 73 + 5, 120, 15, FRMPreferencesPageEditor2, "Accept dropped files", 45, 0, WS_TABSTOP, 0);
    FRMPreferencesChkAutoMax = CreateCheckBox(5, 89 + 5, 118, 15, FRMPreferencesPageEditor2, "Auto maximize childs", 46, 0, WS_TABSTOP, 0);
    FRMPreferencesChkAutoClean = CreateCheckBox(5, 105 + 5, 118, 15, FRMPreferencesPageEditor2, "Auto clear output", 47, 0, WS_TABSTOP, 0);
    FRMPreferencesChkMinimize = CreateCheckBox(5, 121 + 5, 118, 15, FRMPreferencesPageEditor2, "Minimize to systray", 48, 0, WS_TABSTOP, 0);
    FRMPreferencesChkOnTop = CreateCheckBox(5, 137 + 5, 118, 15, FRMPreferencesPageEditor2, "Always on top", 49, 0, WS_TABSTOP, 0);
    FRMPreferencesChkSaveBk = CreateCheckBox(5, 153 + 5, 118, 15, FRMPreferencesPageEditor2, "Save bookmarks", 50, 0, WS_TABSTOP, 0);
    FRMPreferencesTxtBackupDir = CreateTextBox(6, 14, 169, 20, FRMPreferencesPageBackup, "", 50, 0, ES_READONLY | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbBackup = CreateToolBar(177 + 161, 13 + 291, 50, 24, hParent, GlobalImageList1, 51, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | WS_TABSTOP | TBS_FIXEDLENGTH, 0);
    ToolBarAddButton(FRMPreferencesTbBackup, "", BACKUP_SELDIR, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbBackup, "", BACKUP_DELETE, ICON_DELETE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
}

// -----------------------------------------------------------------------
// Create second preferences page
void CreatePreferencesPage2(HWND hParent)
{
    FRMPreferencesPageColors = CreateFrame(4, 26, 257, 210, hParent, "Editor colors", 0, &FRMPreferencesFrameColors, 0);
    FRMPreferencesPageAPIHelp = CreateFrame(263, 26, 260, 43, hParent, "Processor mnemonics help", 0, 0, 0);
    FRMPreferencesPageSDKHelp = CreateFrame(263, 69, 260, 43, hParent, "MSDN/Platform SDK help", 0, 0, 0);
    FRMPreferencesPageDDKHelp = CreateFrame(263, 112, 260, 43, hParent, "Windows DDK help", 0, 0, 0);
    FRMPreferencesPageDirectXSDKHelp = CreateFrame(263, 155, 260, 43, hParent, "DirectX SDK help", 0, 0, 0);
    FRMPreferencesPageExtrasLayouts = CreateFrame(263, 198, 260, 38, hParent, "Extra layouts", 0, 0, 0);
    FRMPreferencesPageCodeMax = CreateFrame(6 - 2, 235, 518, 97, hParent, "", 0, &FRMPreferencesFrameCodeMax, 0);
    FRMPreferencesCodeMax = CreateCodeMax(0, 4, 518, 93, FRMPreferencesPageCodeMax, ApphInstance, 0);
    ControlHookWin(FRMPreferencesCodeMax, &FRMPreferencesCMHook);
    FRMPreferencesCbColors = CreateComboBox(7, 14, 116, 150, FRMPreferencesPageColors, "", 0, 0, CBS_DROPDOWN | WS_TABSTOP);
    FRMPreferencesTbColors = CreateToolBar(125 + 4 , 13 + 26, 50, 24, hParent, GlobalImageList1, 3, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | WS_TABSTOP | TBS_FIXEDLENGTH, 0);
    ToolBarAddButton(FRMPreferencesTbColors, "", PROFILE_LOAD, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbColors, "", PROFILE_SAVE, ICON_SAVE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(7, 39, 97, 15, FRMPreferencesPageColors, "Background :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 1), 97, 15, FRMPreferencesPageColors, "Lines numbers :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 2), 97, 15, FRMPreferencesPageColors, "Numbers :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 3), 97, 15, FRMPreferencesPageColors, "Strings :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 4), 97, 15, FRMPreferencesPageColors, "Comments :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 5), 97, 15, FRMPreferencesPageColors, "Keywords :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 6), 97, 15, FRMPreferencesPageColors, "Directives :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 7), 97, 15, FRMPreferencesPageColors, "API highlighting :", 0, 0, 0, 0);
    CreateLabel(7, 39 + (16 * 8), 97, 15, FRMPreferencesPageColors, "Extra keywords :", 0, 0, 0, 0);
    CreateLabel(131, 39, 97, 15, FRMPreferencesPageColors, "Normal text :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 1), 97, 15, FRMPreferencesPageColors, "Margin :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 2), 97, 15, FRMPreferencesPageColors, "Highlight text :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 3), 97, 15, FRMPreferencesPageColors, "Registers :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 4), 97, 15, FRMPreferencesPageColors, "Extra functions :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 5), 97, 15, FRMPreferencesPageColors, "Scope keywords :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 6), 97, 15, FRMPreferencesPageColors, "Separators :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 7), 97, 15, FRMPreferencesPageColors, "Extra keywords :", 0, 0, 0, 0);
    CreateLabel(131, 39 + (16 * 8), 97, 15, FRMPreferencesPageColors, "Extra keywords :", 0, 0, 0, 0);
    FRMPreferencesColBackGround = CreateColorBox(96, 38, 26, 15, FRMPreferencesPageColors, 2, 0, 0);
    FRMPreferencesColLineNumber = CreateColorBox(96, 38 + (16 * 1), 26, 15, FRMPreferencesPageColors, 3, 0, 0);
    FRMPreferencesColNumber = CreateColorBox(96, 38 + (16 * 2), 26, 15, FRMPreferencesPageColors, 4, 0, 0);
    FRMPreferencesColStrings = CreateColorBox(96, 38 + (16 * 3), 26, 15, FRMPreferencesPageColors, 5, 0, 0);
    FRMPreferencesColComments = CreateColorBox(96, 38 + (16 * 4), 26, 15, FRMPreferencesPageColors, 6, 0, 0);
    FRMPreferencesColKeywords = CreateColorBox(96, 38 + (16 * 5), 26, 15, FRMPreferencesPageColors, 7, 0, 0);
    FRMPreferencesColDirectives = CreateColorBox(96, 38 + (16 * 6), 26, 15, FRMPreferencesPageColors, 8, 0, 0);
    FRMPreferencesColAPIHighlighting = CreateColorBox(96, 38 + (16 * 7), 26, 15, FRMPreferencesPageColors, 9, 0, 0);
    FRMPreferencesColExtraHighLight1 = CreateColorBox(96, 38 + (16 * 8), 26, 15, FRMPreferencesPageColors, 10, 0, 0);
    FRMPreferencesColNormalText = CreateColorBox(221, 38, 26, 15, FRMPreferencesPageColors, 11, 0, 0);
    FRMPreferencesColMargin = CreateColorBox(221, 38 + (16 * 1), 26, 15, FRMPreferencesPageColors, 12, 0, 0);
    FRMPreferencesColHighlightText = CreateColorBox(221, 38 + (16 * 2), 26, 15, FRMPreferencesPageColors, 13, 0, 0);
    FRMPreferencesColRegisters = CreateColorBox(221, 38 + (16 * 3), 26, 15, FRMPreferencesPageColors, 14, 0, 0);
    FRMPreferencesColExtraFunctions = CreateColorBox(221, 38 + (16 * 4), 26, 15, FRMPreferencesPageColors, 15, 0, 0);
    FRMPreferencesColScopeKeywords = CreateColorBox(221, 38 + (16 * 5), 26, 15, FRMPreferencesPageColors, 16, 0, 0);
    FRMPreferencesColSeparators = CreateColorBox(221, 38 + (16 * 6), 26, 15, FRMPreferencesPageColors, 17, 0, 0);
    FRMPreferencesColExtraHighLight2 = CreateColorBox(221, 38 + (16 * 7), 26, 15, FRMPreferencesPageColors, 18, 0, 0);
    FRMPreferencesColExtraHighLight3 = CreateColorBox(221, 38 + (16 * 8), 26, 15, FRMPreferencesPageColors, 19, 0, 0);
    FRMPreferencesColLuminosity = CreateTrackBar(2, 187, 152, 20, FRMPreferencesPageColors, 20, 0, 0, 200, TBS_NOTICKS | TBS_TOOLTIPS | TBS_BOTH);
    TrackBarSetPos(FRMPreferencesColLuminosity, 100);
    Assigned_ToolTip = TrackBarGetToolTips(FRMPreferencesColLuminosity);
    FRMPreferencesChkItalic = CreateCheckBox(155, 188, 97, 15, FRMPreferencesPageColors, "Italic comments", 20, 0, WS_TABSTOP, 0);
    FRMPreferencesTxtWindowsAPI = CreateTextBox(5, 16, 223, 20, FRMPreferencesPageAPIHelp, "", 21, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesCmdWindowsAPI = CreateButton(230 + 263, 16 + 26, 25, 21, hParent, "...", 22, 0, 0, 0, WS_TABSTOP | WS_GROUP, Buttons_StaticEdge);
    FRMPreferencesTxtMSDN = CreateTextBox(5, 16, 223, 20, FRMPreferencesPageSDKHelp, "", 23, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesCmdMSDN = CreateButton(230 + 263, 16 + 69, 25, 21, hParent, "...", 24, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
    FRMPreferencesTxtDDK = CreateTextBox(5, 16, 223, 20, FRMPreferencesPageDDKHelp, "", 25, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesCmdDDK = CreateButton(230 + 263, 16 + 112, 25, 21, hParent, "...", 26, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
    FRMPreferencesTxtDirectXSDK = CreateTextBox(5, 16, 223, 20, FRMPreferencesPageDirectXSDKHelp, "", 27, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesCmdDirectXSDK = CreateButton(230 + 263, 16 + 155, 25, 21, hParent, "...", 28, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
    CreateLabel(5, 15, 97, 15, FRMPreferencesPageExtrasLayouts, "Default language :", 0, 0, 0, 0);
    FRMPreferencesCbDefLang = CreateComboBox(100, 12, 87, 150, FRMPreferencesPageExtrasLayouts, "", 29, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    FRMPreferencesCmdRegs = CreateButton(189 + 263, 12 + 198, 66, 21, hParent, "Extensions", 30, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
}

// -----------------------------------------------------------------------
// Create third preferences page
void CreatePreferencesPage3(HWND hParent)
{
    FRMPreferencesPageFolders = CreateFrame(4, 26, 275, 212, hParent, "Select folders", 0, 0, 0);
    FRMPreferencesPageProjects = CreateFrame(281, 26, 242, 306, hParent, "Project building", 0, &FRMPreferencesFrameBuilding, 0);
    FRMPreferencesPageProtoGen = CreateFrame(4, 238, 275, 94, hParent, "Prototypes generator", 0, 0, 0);
    CreateLabel(6, 13, 236, 15, FRMPreferencesPageFolders, "Main directory [ROOTDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtROOTDIR = CreateTextBox(6, 26, 236, 20, FRMPreferencesPageFolders, "", 1, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbROOTDIR = CreateToolBar(244 + 4, 25 + 26, 25, 23, hParent, GlobalImageList1, 3, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbROOTDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 13 + 32, 236, 15, FRMPreferencesPageFolders, "Bin directory [BINDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtBINDIR = CreateTextBox(6, 26 + 32, 236, 20, FRMPreferencesPageFolders, "", 3, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbBINDIR = CreateToolBar(244 + 4, 25 + 26 + 32, 25, 23, hParent, GlobalImageList1, 4, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbBINDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 13 + (32 * 2), 236, 15, FRMPreferencesPageFolders, "Include directory [INCLUDEDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtINCLUDEDIR = CreateTextBox(6, 26 + (32 * 2), 236, 20, FRMPreferencesPageFolders, "", 5, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbINCLUDEDIR = CreateToolBar(244 + 4, 25 + 26 + (32 * 2), 25, 23, hParent, GlobalImageList1, 6, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbINCLUDEDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 13 + (32 * 3), 236, 15, FRMPreferencesPageFolders, "Lib/Units directory [LIBDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtLIBDIR = CreateTextBox(6, 26 + (32 * 3), 236, 20, FRMPreferencesPageFolders, "", 7, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbLIBDIR = CreateToolBar(244 + 4, 25 + 26 + (32 * 3), 25, 23, hParent, GlobalImageList1, 8, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbLIBDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 13 + (32 * 4), 236, 15, FRMPreferencesPageFolders, "Help directory [HELPDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtHELPDIR = CreateTextBox(6, 26 + (32 * 4), 236, 20, FRMPreferencesPageFolders, "", 9, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbHELPDIR = CreateToolBar(244 + 4, 25 + 26 + (32 * 4), 25, 23, hParent, GlobalImageList1, 10, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbHELPDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 13 + (32 * 5), 236, 15, FRMPreferencesPageFolders, "Projects directory [PROJECTSDIR] :", 0, 0, 0, 0);
    FRMPreferencesTxtPROJECTSDIR = CreateTextBox(6, 26 + (32 * 5), 236, 20, FRMPreferencesPageFolders, "", 11, 0, ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesTbPROJECTSDIR = CreateToolBar(244 + 4, 25 + 26 + (32 * 5), 25, 23, hParent, GlobalImageList1, 12, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbPROJECTSDIR, "", FOLDER_CHOOSE, ICON_OPEN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(6, 20, 106, 15, FRMPreferencesPageProtoGen, "Program :", 0, 0, 0, 0);
    FRMPreferencesTxtGenProg = CreateTextBox(58, 17, 183, 20, FRMPreferencesPageProtoGen, "", 13, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    FRMPreferencesCmdGenProg = CreateButton(243 + 4, 17 + 238, 25, 21, hParent, "...", 14, 0, 0, 0, WS_TABSTOP, Buttons_StaticEdge);
    CreateLabel(6, 20 + 25, 106, 15, FRMPreferencesPageProtoGen, "Source :", 0, 0, 0, 0);
    FRMPreferencesTxtGenSource = CreateTextBox(58, 17 + 25, 210, 20, FRMPreferencesPageProtoGen, "", 15, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    CreateLabel(6, 20 + 25 + 25, 106, 15, FRMPreferencesPageProtoGen, "Dest. :", 0, 0, 0, 0);
    FRMPreferencesTxtGenDest = CreateTextBox(58, 17 + 25 + 25, 210, 20, FRMPreferencesPageProtoGen, "", 16, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    CreateLabel(7, 13, 145, 15, FRMPreferencesPageProjects, "Debugger :", 0, 0, 0, 0);
    FRMPreferencesCbDebugger = CreateComboBox(7, 28, 177, 150, FRMPreferencesPageProjects, "", 17, 0, CBS_DROPDOWN | WS_TABSTOP);
    ComboBoxFillFromIniFile(FRMPreferencesCbDebugger, "ExtDebuggers", MainIniFile);
    FRMPreferencesCmdDebugger = CreateButton(177 + 289, 28 + 26, 25, 21, hParent, "...", 18, 0, 0, 0, WS_TABSTOP | WS_GROUP, Buttons_StaticEdge);
    FRMPreferencesTbValidDebugger = CreateToolBar(181 + 289 + 22, 25 + 28, 25, 23, hParent, GlobalImageList1, 19, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbValidDebugger, "", DEBUGGER_VALID, ICON_INSERT, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    CreateLabel(7, 52, 131, 15, FRMPreferencesPageProjects, "Run arguments :", 0, 0, 0, 0);
    FRMPreferencesTxtArgs = CreateTextBox(7, 65, 130, 20, FRMPreferencesPageProjects, "", 20, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    CreateLabel(7, 88, 131, 15, FRMPreferencesPageProjects, "Building skin :", 0, 0, 0, 0);
    FRMPreferencesCbSkin = CreateComboBox(7, 103, 130, 150, FRMPreferencesPageProjects, "", 21, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    FRMPreferencesStepListView = CreateListView(140, 52, 95, 72, FRMPreferencesPageProjects, 22, 0, &PropStepListViewProc, LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES | LVS_EX_LABELTIP, LVS_REPORT | LVS_SINGLESEL | LVS_NOCOLUMNHEADER | WS_TABSTOP, WS_EX_STATICEDGE);
    ListViewAddCol(FRMPreferencesStepListView, "", 76, 0);
    ListViewAddItem(FRMPreferencesStepListView, "Build Res.", 0, -1);
    ListViewAddItem(FRMPreferencesStepListView, "Compile", 1, -1);
    ListViewAddItem(FRMPreferencesStepListView, "Link", 2, -1);
    ListViewAddItem(FRMPreferencesStepListView, "Cleanup", 3, -1);
}

// -----------------------------------------------------------------------
// Create fourth preferences page
void CreatePreferencesPage4(HWND hParent)
{
    FRMPreferencesPageFTPManage = CreateFrame(4, 26, 519, 49, hParent, "Managment", 0, &FRMPreferencesFrameManagment, 0);
    FRMPreferencesPageAccountInfos = CreateFrame(4, 75, 303, 170 + 17 + 8 + 20, hParent, "Account informations", 0, &FRMPreferencesFrameMain, 0);
    FRMPreferencesPageTransfersTypes = CreateFrame(318, 75, 205, 69, hParent, "Transfers type", 0, 0, 0);
    CreateLabel(9, 20, 78, 15, FRMPreferencesPageFTPManage, "Account name :", 0, 0, 0, 0);

    FRMPreferencesCbAccounts = CreateComboBox(90, 17, 152, 150, FRMPreferencesPageFTPManage, "", 0, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    FRMPreferencesTbAccounts = CreateToolBar(244 + 4, 16 + 26, 84, 23, hParent, GlobalImageList1, 3, -1, 0, TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBS_FIXEDLENGTH | WS_TABSTOP, 0);
    ToolBarAddButton(FRMPreferencesTbAccounts, "", FTPACC_CREATE, ICON_ASKDIR, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbAccounts, "", FTPACC_SAVE, ICON_SAVE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbAccounts, "", FTPACC_DELETE, ICON_DELETE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);

    CreateLabel(9, 20, 116, 15, FRMPreferencesPageAccountInfos, "Domain or IP address :", 0, 0, 0, 0);
    CreateLabel(9, 45 + 17, 116, 15, FRMPreferencesPageAccountInfos, "User name :", 0, 0, 0, 0);
    CreateLabel(9, 71 + 17, 116, 15, FRMPreferencesPageAccountInfos, "Password :", 0, 0, 0, 0);
    CreateLabel(9, 95 + 17, 116, 15, FRMPreferencesPageAccountInfos, "Save password :", 0, 0, 0, 0);
    CreateLabel(9, 112 + 17 + 8, 116, 15, FRMPreferencesPageAccountInfos, "Initial path :", 0, 0, 0, 0);
    CreateLabel(9, 137 + 17 + 8, 56, 15, FRMPreferencesPageAccountInfos, "FTP port :", 0, 0, 0, 0);
    FRMPreferencesTxtIP = CreateTextBox(124, 17, 170, 20, FRMPreferencesPageAccountInfos, "", 2, 0, ES_AUTOHSCROLL | WS_TABSTOP, WS_EX_STATICEDGE);
    FRMPreferencesChkAnonymous = CreateCheckBox(124, 41, 129, 15, FRMPreferencesPageAccountInfos, "Anonymous login", 3, 0, WS_TABSTOP, 0);
    FRMPreferencesTxtUserName = CreateTextBox(124, 42 + 17, 170, 20, FRMPreferencesPageAccountInfos, "", 4, 0, ES_AUTOHSCROLL | WS_TABSTOP, WS_EX_STATICEDGE);
    FRMPreferencesTxtPassword = CreateTextBox(124, 67 + 17, 170, 20, FRMPreferencesPageAccountInfos, "", 5, 0, ES_AUTOHSCROLL | WS_TABSTOP | ES_PASSWORD, WS_EX_STATICEDGE);
    FRMPreferencesCbPasswordType = CreateComboBox(205, 92 + 17, 89, 150, FRMPreferencesPageAccountInfos, "", 0, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
    ComboBoxAddItem(FRMPreferencesCbPasswordType, "Don't save", -1);
    ComboBoxAddItem(FRMPreferencesCbPasswordType, "Plain text", -1);
    ComboBoxAddItem(FRMPreferencesCbPasswordType, "Encrypted", -1);
    FRMPreferencesTxtInitialPath = CreateTextBox(124, 109 + 17 + 8, 170, 20, FRMPreferencesPageAccountInfos, "", 7, 0, ES_AUTOHSCROLL | WS_TABSTOP, WS_EX_STATICEDGE);
    FRMPreferencesTxtFTPPort = CreateTextBox(249, 134 + 17 + 8, 45, 20, FRMPreferencesPageAccountInfos, "", 8, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    CreateLabel(9, 162 + 17 + 8, 116, 15, FRMPreferencesPageAccountInfos, "Connection timeout :", 0, 0, 0, 0);
    FRMPreferencesTxtFTPTimeOut = CreateTextBox(249, 159 + 17 + 8, 45, 20, FRMPreferencesPageAccountInfos, "", 9, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    FRMPreferencesRBASCII = CreateRadioButton(21, 21, 75, 17, FRMPreferencesPageTransfersTypes, "ASCII type", 10, 0, WS_TABSTOP | WS_GROUP);
    FRMPreferencesRBBinary = CreateRadioButton(105, 21, 81, 17, FRMPreferencesPageTransfersTypes, "Binary type", 11, 0, WS_TABSTOP);
    FRMPreferencesChkPassive = CreateCheckBox(21, 42, 103, 15, FRMPreferencesPageTransfersTypes, "Passive transfers", 12, 0, WS_TABSTOP, 0);
    RadioButtonSetState(FRMPreferencesRBBinary, 1);
}

// -----------------------------------------------------------------------
// Create fifth preferences page
void CreatePreferencesPage5(HWND hParent)
{
    FRMPreferencesPageCodingHelp = CreateFrame(4, 26, 185, 118, hParent, "Coding help", 0, 0, 0);
    FRMPreferencesPageExtrasLayouts2 = CreateFrame(4, 144, 185, 188, hParent, "Extras layouts", 0, 0, 0);
   
    FRMPreferencesChkAutoCorrectKeywords = CreateCheckBox(11, 18, 160, 15, FRMPreferencesPageCodingHelp, "Auto correct keywords", 22, 0, WS_TABSTOP, 0);
    FRMPreferencesChkWinAPITooltipInfos = CreateCheckBox(11, 18 + (18 * 1), 160, 15, FRMPreferencesPageCodingHelp, "Display functions tooltips", 2, 0, WS_TABSTOP | WS_GROUP, 0);
    CreateLabel(37, 18 + (18 * 2) + 3, 110, 15, FRMPreferencesPageCodingHelp, "lines in keywords list", 0, 0, 0, 0);
    FRMPreferencesTxtAPILines = CreateTextBox(11, 18 + (18 * 2), 20, 20, FRMPreferencesPageCodingHelp, "", 3, 0, WS_TABSTOP | ES_NUMBER, WS_EX_STATICEDGE);
    FRMPreferencesChkUseFncDB = CreateCheckBox(11, 18 + (18 * 3) + 5, 160, 15, FRMPreferencesPageCodingHelp, "Use functions database", 4, 0, WS_TABSTOP, 0);
    FRMPreferencesChkUseConstDB = CreateCheckBox(11, 18 + + (18 * 4) + 5, 160, 15, FRMPreferencesPageCodingHelp, "Use constants database", 5, 0, WS_TABSTOP, 0);

    FRMPreferencesChkShowSplash = CreateCheckBox(11, 19, 160, 15, FRMPreferencesPageExtrasLayouts2, "Show splash screen", 6, 0, WS_TABSTOP | WS_GROUP, 0);
    FRMPreferencesChkTVSingle = CreateCheckBox(11, 19 + (16 * 1), 160, 15, FRMPreferencesPageExtrasLayouts2, "Single click expand treeview", 7, 0, WS_TABSTOP | WS_GROUP, 0);
    FRMPreferencesChkTVTool = CreateCheckBox(11, 19 + (16 * 2), 160, 15, FRMPreferencesPageExtrasLayouts2, "Tooltips in treeview", 8, 0, WS_TABSTOP, 0);
    FRMPreferencesChkRecentDoc = CreateCheckBox(11, 19 + (16 * 3), 160, 15, FRMPreferencesPageExtrasLayouts2, "Store in Windows docs", 9, 0, WS_TABSTOP, 0);
    FRMPreferencesChkAutoOut = CreateCheckBox(11, 19 + (16 * 4), 160, 15, FRMPreferencesPageExtrasLayouts2, "Silent output", 10, 0, WS_TABSTOP, 0);
    FRMPreferencesChkUseFileDir = CreateCheckBox(11, 19 + (16 * 5), 160, 15, FRMPreferencesPageExtrasLayouts2, "Use files directories", 11, 0, WS_TABSTOP, 0);
    FRMPreferencesChkCreateDrop = CreateCheckBox(11, 19 + (16 * 6), 160, 15, FRMPreferencesPageExtrasLayouts2, "New window for dropped files", 12, 0, WS_TABSTOP, 0);
    FRMPreferencesChkSaveProjectState = CreateCheckBox(11, 19 + (16 * 7), 160, 15, FRMPreferencesPageExtrasLayouts2, "Save project state", 13, 0, WS_TABSTOP, 0);
    FRMPreferencesChkConfirmBeforeExit = CreateCheckBox(11, 19 + (16 * 8), 160, 15, FRMPreferencesPageExtrasLayouts2, "Confirm before exit", 14, 0, WS_TABSTOP, 0);
    FRMPreferencesChkSaveFontWhenExiting = CreateCheckBox(11, 19 + (16 * 9), 160, 15, FRMPreferencesPageExtrasLayouts2, "Save font when exiting", 15, 0, WS_TABSTOP, 0);

    FRMPreferencesPageLanguages = CreateFrame(191, 26, 234, 306, hParent, "Languages", 16, &FRMPreferencesFrameLanguages, 0);

    FRMPreferencesTbLanguages = CreateToolBar(396, 16 + 27, 25, 136,
                                             hParent,
                                             GlobalImageList1,
                                             17, -1, 0,
                                             TBSTYLE_TOOLTIPS | CCS_NORESIZE | TBSTYLE_FLAT | TBSTYLE_WRAPABLE | WS_TABSTOP | TBS_FIXEDLENGTH,
                                             0);
    ToolBarAddButton(FRMPreferencesTbLanguages, "", EXT_REPLACE_LANG, ICON_REPLACE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbLanguages, "", EXT_INSERT_LANG, ICON_INSERT, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbLanguages, "", EXT_DELETE_LANG, ICON_DELETE, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddSeparator(FRMPreferencesTbLanguages, 0);
    ToolBarAddButton(FRMPreferencesTbLanguages, "", EXT_UP_LANG, ICON_UP, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    ToolBarAddButton(FRMPreferencesTbLanguages, "", EXT_DOWN_LANG, ICON_DOWN, TBSTYLE_BUTTON, TBSTATE_ENABLED, 1);
    FRMPreferencesLbLanguages = CreateListBox(4, 16, 199, 143, FRMPreferencesPageLanguages, 18, 0, 0, WS_TABSTOP | WS_HSCROLL, WS_EX_STATICEDGE);
    
    FRMPreferencesLbLanguageFile = CreateLabel(5, 158, 195, 15, FRMPreferencesPageLanguages, "Filename", 0, 0, 0, 0);
    FRMPreferencesTxtLanguageFile = CreateTextBox(5, 170, 224, 20, FRMPreferencesPageLanguages, "", 19, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
    
    FRMPreferencesLbLanguageExtensions = CreateLabel(5, 188, 195, 15, FRMPreferencesPageLanguages, "Extensions", 0, 0, 0, 0);
    FRMPreferencesTxtLanguageExtensions = CreateTextBox(5, 200, 224, 20, FRMPreferencesPageLanguages, "", 20, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);

    FRMPreferencesLbLanguageDescName = CreateLabel(5, 222, 195, 15, FRMPreferencesPageLanguages, "", 0, 0, 0, 0);
    FRMPreferencesLbLanguageDescCopyright = CreateLabel(5, 237, 195, 15, FRMPreferencesPageLanguages, "", 0, 0, 0, 0);
    FRMPreferencesLbLanguageDescComment = CreateLabel(5, 252, 195, 50, FRMPreferencesPageLanguages, "", 0, 0, 0, 0);
}

// -----------------------------------------------------------------------
// Fill the profiles combo
void FillProfil(void)
{
    int i = 0;
    
    ComboBoxReset(FRMPreferencesCbColors);
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("Profiles", "Prof" + (CStr) StringNumberComplement(i, 3).Get_String(), ColorsIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        ComboBoxAddItem(FRMPreferencesCbColors, FRMPreferencesRetVal, -1);
    }
}

// -----------------------------------------------------------------------
// Retrieve the preferences data
void FillPreferences(void)
{
    int i = 0;

    FRMPreferencesRetVal = IniReadKey("Layout", "AutoSaveDelay", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ComboBoxSetIndex(FRMPreferencesCbSave, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "VerboseSave", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkVerbose, FRMPreferencesRetVal.Get_Int());
    ControlSetText(FRMPreferencesTxtROOTDIR, IniReadKey("Dirs", DirsRepl[DIR_ROOT], MainIniFile));
    ControlSetText(FRMPreferencesTxtBINDIR, IniReadKey("Dirs", DirsRepl[DIR_BIN], MainIniFile));
    ControlSetText(FRMPreferencesTxtINCLUDEDIR, IniReadKey("Dirs", DirsRepl[DIR_INCLUDE], MainIniFile));
    ControlSetText(FRMPreferencesTxtLIBDIR, IniReadKey("Dirs", DirsRepl[DIR_LIB], MainIniFile));
    ControlSetText(FRMPreferencesTxtHELPDIR, IniReadKey("Dirs", DirsRepl[DIR_HELP], MainIniFile));
    ControlSetText(FRMPreferencesTxtPROJECTSDIR, IniReadKey("Dirs", DirsRepl[DIR_PROJECTS], MainIniFile));
    FRMPreferencesRetVal = IniReadKey("Layout", "LinesStyle", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ComboBoxSetIndex(FRMPreferencesCbLines, FRMPreferencesRetVal.Get_Int());
    ControlSetText(FRMPreferencesTxtLines, "0");
    FRMPreferencesRetVal = IniReadKey("Layout", "LinesStart", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ControlSetText(FRMPreferencesTxtLines, FRMPreferencesRetVal);
    ControlSetText(FRMPreferencesTabulations, "8");
    FRMPreferencesRetVal = IniReadKey("Layout", "Tabs", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ControlSetText(FRMPreferencesTabulations, FRMPreferencesRetVal);

    // Added fallback for non existant colors (should put default ones)
    FRMPreferencesRetVal = IniReadKey("Layout", "BackColor", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColBackGround, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColBackGround, CurBackColor);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "NormText", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColNormalText, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColNormalText, CurNormTextColor);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "HighText", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColHighlightText, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColHighlightText, CurHighTextColor);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "MarginColor", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColMargin, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColMargin, CurMarginColor);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "LinesColor", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColLineNumber, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColLineNumber, CurLineColor);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "APIHighColor", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ColorBoxSetColor(FRMPreferencesColAPIHighlighting, FRMPreferencesRetVal.Get_Hex());
    }
    else
    {
        ColorBoxSetColor(FRMPreferencesColAPIHighlighting, APIColor);
    }
    ColorBoxSetColor(FRMPreferencesColNumber, LangNumbersColor);
    ColorBoxSetColor(FRMPreferencesColStrings, LangStringsColor);
    ColorBoxSetColor(FRMPreferencesColComments, LangCommentsColor);
    ColorBoxSetColor(FRMPreferencesColScopeKeywords, LangKeyWordsColor);
    ColorBoxSetColor(FRMPreferencesColKeywords, LangColorAColor);
    ColorBoxSetColor(FRMPreferencesColDirectives, LangColorCColor);
    ColorBoxSetColor(FRMPreferencesColRegisters, LangColorDColor);
    ColorBoxSetColor(FRMPreferencesColExtraFunctions, LangColorEColor);
    ColorBoxSetColor(FRMPreferencesColSeparators, LangColorBColor);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight1, LangColorFColor);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight2, LangColorGColor);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight3, LangColorHColor);
    Prof_BackColor = ColorBoxGetColor(FRMPreferencesColBackGround);
    Orig_Prof_BackColor = Prof_BackColor;
    Prof_NormText = ColorBoxGetColor(FRMPreferencesColNormalText);
    Orig_Prof_NormText = Prof_NormText;
    Prof_HighText = ColorBoxGetColor(FRMPreferencesColHighlightText);
    Orig_Prof_HighText = Prof_HighText;
    Prof_MarginColor = ColorBoxGetColor(FRMPreferencesColMargin);
    Orig_Prof_MarginColor = Prof_MarginColor;
    Prof_LinesColor = ColorBoxGetColor(FRMPreferencesColLineNumber);
    Orig_Prof_LinesColor = Prof_LinesColor;
    Prof_APIHighColor = ColorBoxGetColor(FRMPreferencesColAPIHighlighting);
    Orig_Prof_APIHighColor = Prof_APIHighColor;
    Prof_NumbersColorValue = ColorBoxGetColor(FRMPreferencesColNumber);
    Orig_Prof_NumbersColorValue = Prof_NumbersColorValue;
    Prof_StringsColorValue = ColorBoxGetColor(FRMPreferencesColStrings);
    Orig_Prof_StringsColorValue = Prof_StringsColorValue;
    Prof_CommentsColorValue = ColorBoxGetColor(FRMPreferencesColComments);
    Orig_Prof_CommentsColorValue = Prof_CommentsColorValue;
    Prof_KeyWordsColorValue = ColorBoxGetColor(FRMPreferencesColScopeKeywords);
    Orig_Prof_KeyWordsColorValue = Prof_KeyWordsColorValue;
    Prof_ColorAValue = ColorBoxGetColor(FRMPreferencesColKeywords);
    Orig_Prof_ColorAValue = Prof_ColorAValue;
    Prof_ColorBValue = ColorBoxGetColor(FRMPreferencesColSeparators);
    Orig_Prof_ColorBValue = Prof_ColorBValue;
    Prof_ColorCValue = ColorBoxGetColor(FRMPreferencesColDirectives);
    Orig_Prof_ColorCValue = Prof_ColorCValue;
    Prof_ColorDValue = ColorBoxGetColor(FRMPreferencesColRegisters);
    Orig_Prof_ColorDValue = Prof_ColorDValue;
    Prof_ColorEValue = ColorBoxGetColor(FRMPreferencesColExtraFunctions);
    Orig_Prof_ColorEValue = Prof_ColorEValue;
    Prof_ColorFValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight1);
    Orig_Prof_ColorFValue = Prof_ColorFValue;
    Prof_ColorGValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight2);
    Orig_Prof_ColorGValue = Prof_ColorGValue;
    Prof_ColorHValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight3);
    Orig_Prof_ColorHValue = Prof_ColorHValue;
    FRMPreferencesRetVal = IniReadKey("Layout", "CommentItalic", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkItalic, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "Margin", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkLeftMargin, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "WhiteSpace", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkWhiteSpaces, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "HighLight", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkHighlightLine, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "WordWrap", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkCursorwrap, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "Syntax", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSyntaxHighlighting, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "IndentScope", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkLanguageScopeIndent, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "EnDragDrop", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkTextDragAndDrop, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "APIToolTip", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkWinAPITooltipInfos, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "SmoothScrolling", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSmoothScrolling, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "LineToolTip", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkLineNumberTooltip, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "FollowScrolling", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkCaretAlwaysVisible, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "ExpandTabs", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkTabsToSpaces, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoCorrect", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAutoCorrectKeywords, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "HorizSplit", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkHorizontalSplitter, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "DetectChange", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkDetectChange, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "RememberState", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkRememberState, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoConvUNIX", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkUNIX, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoZoomFiles", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAutoZoom, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "OutputDates", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkOutputDates, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoSave", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSaveAll, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "Multiple", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkMultiplesInst, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "Remember", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkRemember, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "CreateBak", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkBakFiles, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "DecorateBak", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkDecorateBak, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AcceptFiles", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAcceptFiles, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoMax", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAutoMax, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AutoClear", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAutoClean, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "UseSysTray", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkMinimize, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "AlwaysOnTop", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkOnTop, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "SaveBookmarks", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSaveBk, FRMPreferencesRetVal.Get_Int());
    ControlSetText(FRMPreferencesTxtBackupDir, IniReadKey("Layout", "BackupDir", MainIniFile));
    SetBackupEn();
    FRMPreferencesRetVal = IniReadKey("Layout", "Recent", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ControlSetText(FRMPreferencesRecentFiles, FRMPreferencesRetVal);
    }
    else
    {
        ControlSetText(FRMPreferencesRecentFiles, MaxRecent);
    }
    FRMPreferencesRetVal = IniReadKey("Layout", "RecentPrj", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ControlSetText(FRMPreferencesRecentProjects, FRMPreferencesRetVal);
    }
    else
    {
        ControlSetText(FRMPreferencesRecentProjects, MaxRecentPrj);
    }
    SetFontView();
    for(i = 0; i < RegisteredExts.Amount(); i++)
    {
        ListBoxAddItem(FRMPreferencesLbFileExt, RegisteredExts.Get(i)->Content, -1);
    }
    if(ListBoxCount(FRMPreferencesLbFileExt) != 0)
    {
        ListBoxSetIndex(FRMPreferencesLbFileExt, 0);
        ControlSetText(FRMPreferencesTxtFileExt, ListBoxGetItem(FRMPreferencesLbFileExt, ListBoxGetSelItemIndex(FRMPreferencesLbFileExt)));
    }
    ControlSetText(FRMPreferencesTxtArgs, IniReadKey("Layout", "PrjArg", MainIniFile));
    ControlSetText(FRMPreferencesCbDebugger, IniReadKey("Layout", "PrjDebugger", MainIniFile));
    ControlSetText(FRMPreferencesTxtWindowsAPI, IniReadKey("Layout", "ProcHelp", MainIniFile));
    ControlSetText(FRMPreferencesTxtMSDN, IniReadKey("Layout", "MSDNHelp", MainIniFile));
    ControlSetText(FRMPreferencesTxtDDK, IniReadKey("Layout", "DDKHelp", MainIniFile));
    ControlSetText(FRMPreferencesTxtDirectXSDK, IniReadKey("Layout", "DirectXSDKHelp", MainIniFile));
    FRMPreferencesRetVal = IniReadKey("Layout", "TVToolTips", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkTVTool, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "WinRecent", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkRecentDoc, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "SilentAuto", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkAutoOut, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "UseFileDir", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkUseFileDir, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "NewWindowOnDrop", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkCreateDrop, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "SaveProjectState", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSaveProjectState, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "ConfirmBeforeExit", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkConfirmBeforeExit, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "SaveFontWhenExiting", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkSaveFontWhenExiting, FRMPreferencesRetVal.Get_Int());
    // Load building steps
    FRMPreferencesRetVal = IniReadKey("Layout", "StepRes", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ListViewSetItemCheckbox(FRMPreferencesStepListView, 0, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "StepAsm", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ListViewSetItemCheckbox(FRMPreferencesStepListView, 1, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "StepLink", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ListViewSetItemCheckbox(FRMPreferencesStepListView, 2, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "StepClean", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) ListViewSetItemCheckbox(FRMPreferencesStepListView, 3, FRMPreferencesRetVal.Get_Int());
    // Load prototypes generator datas
    PrefsGenProg = IniReadKey("Layout", "GenProto", MainIniFile);
    PrefsGenCmd = IniReadKey("Layout", "GenCmd", MainIniFile);
    PrefsGenDest = IniReadKey("Layout", "GenDest", MainIniFile);
    ControlSetText(FRMPreferencesTxtGenProg, PrefsGenProg);
    ControlSetText(FRMPreferencesTxtGenSource, PrefsGenCmd);
    ControlSetText(FRMPreferencesTxtGenDest, PrefsGenDest);
    FRMPreferencesRetVal = IniReadKey("Layout", "UseDbFnc", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkUseFncDB, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "UseDbConst", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkUseConstDB, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "DbLinesNumbers", MainIniFile);
    // Put a default value (6 lines)
    if(FRMPreferencesRetVal.Len() == 0) FRMPreferencesRetVal = "6";
    ControlSetText(FRMPreferencesTxtAPILines, FRMPreferencesRetVal);
    FRMPreferencesRetVal = IniReadKey("Layout", "ShowSplash", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkShowSplash, FRMPreferencesRetVal.Get_Int());
    FRMPreferencesRetVal = IniReadKey("Layout", "TVSingle", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkTVSingle, FRMPreferencesRetVal.Get_Int());
}

// -----------------------------------------------------------------------
// Save the current font
void SaveFont(void)
{
    if(IniReadBoolKey("Layout", "SaveFontWhenExiting", MainIniFile))
	{
        IniWriteKey("Layout", "FontName", CurFontName, MainIniFile);
		IniWriteKey("Layout", "FontSize", CurFontSize, MainIniFile);
	}
}

// -----------------------------------------------------------------------
// Save the preferences
void SavePrefs(void)
{
    int i = 0;
    int k = 0;
    CStr TmpSkinName;
    int SkinValue = 0;
    int RadioValue = 0;
    CStr TextBoxValue;
    CStr TmpBakDir;
    CStr TmpHelpWinAPI;
    CStr TmpHelpMSDN;
    CStr TmpHelpDDK;
    CStr TmpHelpDirectXSDK;
    CStr DefLangToStore;
    CStr BufString;

    RegisteredExts.Erase();
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("Extensions", "Ext" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        if(FRMPreferencesRetVal.Len()  == 0) break;
        IniDeleteKey("Extensions", "Ext" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
    }
    for(i = 0; i <= (int) ListBoxCount(FRMPreferencesLbFileExt) - 1; i++)
    {
        RegisteredExts.Add(ListBoxGetItem(FRMPreferencesLbFileExt, i).Get_String());
        IniWriteKey("Extensions", "Ext" + (CStr) StringNumberComplement(i, 3).Get_String(), RegisteredExts.Get(i)->Content, MainIniFile);
    }
    // Correct extensions size
    //ReDim Preserve RegisteredExts(i)

    // Editor
    IniWriteKey("Layout", "Margin", CheckBoxGetState(FRMPreferencesChkLeftMargin), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkLeftMargin) == 0) LeftM = 0;
    else LeftM = 1;
    IniWriteKey("Layout", "WhiteSpace", CheckBoxGetState(FRMPreferencesChkWhiteSpaces), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkWhiteSpaces) == 0) White = 0;
    else White = 1;
    IniWriteKey("Layout", "Highlight", CheckBoxGetState(FRMPreferencesChkHighlightLine), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkHighlightLine) == 0) ShowH = 0;
    else ShowH = 1;
    IniWriteKey("Layout", "WordWrap", CheckBoxGetState(FRMPreferencesChkCursorwrap), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkCursorwrap) == 0) Wrap = 0;
    else Wrap = 1;
    IniWriteKey("Layout", "Syntax", CheckBoxGetState(FRMPreferencesChkSyntaxHighlighting), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkSyntaxHighlighting) == 0) SyntaxH = 0;
    else SyntaxH = 1;
    IniWriteKey("Layout", "IndentScope", CheckBoxGetState(FRMPreferencesChkLanguageScopeIndent), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkLanguageScopeIndent) == 0) IndentScope = 0;
    else IndentScope = 1;
    IniWriteKey("Layout", "EnDragDrop", CheckBoxGetState(FRMPreferencesChkTextDragAndDrop), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkTextDragAndDrop) == 0) EnDragDrop = 0;
    else EnDragDrop = 1;
    IniWriteKey("Layout", "APIToolTip", CheckBoxGetState(FRMPreferencesChkWinAPITooltipInfos), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkWinAPITooltipInfos) == 0) APITTip = 0;
    else APITTip = 1;
    IniWriteKey("Layout", "SmoothScrolling", CheckBoxGetState(FRMPreferencesChkSmoothScrolling), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkSmoothScrolling) == 0) Smooth = 0;
    else Smooth = 1;
    IniWriteKey("Layout", "LineToolTip", CheckBoxGetState(FRMPreferencesChkLineNumberTooltip), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkLineNumberTooltip) == 0) LineTTip = 0;
    else LineTTip = 1;
    IniWriteKey("Layout", "FollowScrolling", CheckBoxGetState(FRMPreferencesChkCaretAlwaysVisible), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkCaretAlwaysVisible) == 0) CursorFollow = 0;
    else CursorFollow = 1;
    IniWriteKey("Layout", "ExpandTabs", CheckBoxGetState(FRMPreferencesChkTabsToSpaces), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkTabsToSpaces) == 0) AutoExpand = 0;
    else AutoExpand = 1;
    IniWriteKey("Layout", "AutoCorrect", CheckBoxGetState(FRMPreferencesChkAutoCorrectKeywords), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkAutoCorrectKeywords) == 0) AutoCorrectKey = 0;
    else AutoCorrectKey = 1;
    IniWriteKey("Layout", "HorizSplit", CheckBoxGetState(FRMPreferencesChkHorizontalSplitter), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkHorizontalSplitter) == 0) HorizSplit = 0;
    else HorizSplit = 1;
    IniWriteKey("Layout", "DetectChange", CheckBoxGetState(FRMPreferencesChkDetectChange), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkDetectChange) == 0) DetectChange = 0;
    else DetectChange = 1;
    IniWriteKey("Layout", "RememberState", CheckBoxGetState(FRMPreferencesChkRememberState), MainIniFile);
    IniWriteKey("Layout", "AutoConvUNIX", CheckBoxGetState(FRMPreferencesChkUNIX), MainIniFile);
    IniWriteKey("Layout", "AutoZoomFiles", CheckBoxGetState(FRMPreferencesChkAutoZoom), MainIniFile);
    IniWriteKey("Layout", "OutputDates", CheckBoxGetState(FRMPreferencesChkOutputDates), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkOutputDates) == 0) OutputDates = 0;
    else OutputDates = 1;
    
    // Lines numbering
    IniWriteKey("Layout", "LinesStyle", ComboBoxGetIndex(FRMPreferencesCbLines), MainIniFile);
    LnStyle = ComboBoxGetIndex(FRMPreferencesCbLines);
    if(ControlGetText(FRMPreferencesTxtLines).Len() == 0) ControlSetText(FRMPreferencesTxtLines, "0");
    IniWriteKey("Layout", "LinesStart", ControlGetText(FRMPreferencesTxtLines), MainIniFile);
    LnStart = ControlGetText(FRMPreferencesTxtLines).Get_Int();

    // Font
    IniWriteKey("Layout", "FontName", CurFontName, MainIniFile);
    IniWriteKey("Layout", "FontSize", CurFontSize, MainIniFile);

    // Other
    if(ControlGetText(FRMPreferencesTabulations).Len() == 0) ControlSetText(FRMPreferencesTabulations, "8");
    IniWriteKey("Layout", "Tabs", ControlGetText(FRMPreferencesTabulations), MainIniFile);
    Tabulations = ControlGetText(FRMPreferencesTabulations).Get_Int();
    if(ControlGetText(FRMPreferencesRecentFiles).Len() == 0) ControlSetText(FRMPreferencesRecentFiles, "12");
    IniWriteKey("Layout", "Recent", ControlGetText(FRMPreferencesRecentFiles), MainIniFile);
    MaxRecent = ControlGetText(FRMPreferencesRecentFiles).Get_Int();
    if(ControlGetText(FRMPreferencesRecentProjects).Len() == 0) ControlSetText(FRMPreferencesRecentProjects, "5");
    IniWriteKey("Layout", "RecentPrj", ControlGetText(FRMPreferencesRecentProjects), MainIniFile);
    MaxRecentPrj = ControlGetText(FRMPreferencesRecentProjects).Get_Int();

    // AutoSave delay
    IniWriteKey("Layout", "AutoSaveDelay", ComboBoxGetIndex(FRMPreferencesCbSave), MainIniFile);
    AutoSaveDelay = ComboBoxGetIndex(FRMPreferencesCbSave);
    IniWriteKey("Layout", "VerboseSave", CheckBoxGetState(FRMPreferencesChkVerbose), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkVerbose) == 0) VerboseSave = 0;
    else VerboseSave = 1;
    FRMPreferencesRetVal = IniReadKey("Layout", "VerboseSave", MainIniFile);
    if(FRMPreferencesRetVal.Len() != 0) CheckBoxSetState(FRMPreferencesChkVerbose, FRMPreferencesRetVal.Get_Int());
    
    // General
    IniWriteKey("Layout", "AutoSave", CheckBoxGetState(FRMPreferencesChkSaveAll), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkSaveAll) == 0) AutoSave = 0;
    else AutoSave = 1;
    IniWriteKey("Layout", "Multiple", CheckBoxGetState(FRMPreferencesChkMultiplesInst), MainIniFile);
    IniWriteKey("Layout", "Remember", CheckBoxGetState(FRMPreferencesChkRemember), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkRemember) == 0) Remember = 0;
    else Remember = 1;
    IniWriteKey("Layout", "CreateBak", CheckBoxGetState(FRMPreferencesChkBakFiles), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkBakFiles) == 0) CreateBak = 0;
    else CreateBak = 1;
    IniWriteKey("Layout", "DecorateBak", CheckBoxGetState(FRMPreferencesChkDecorateBak), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkDecorateBak) == 0) DecorateBak = 0;
    else DecorateBak = 1;
    IniWriteKey("Layout", "AcceptFiles", CheckBoxGetState(FRMPreferencesChkAcceptFiles), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkAcceptFiles) == 0) AcceptFiles = 0;
    else AcceptFiles = 1;
    
    // Set client state
    DragAcceptFiles(hMDIform.hClient, AcceptFiles);
    IniWriteKey("Layout", "AutoMax", CheckBoxGetState(FRMPreferencesChkAutoMax), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkAutoMax) == 0) AutoMaximizeChilds = 0;
    else AutoMaximizeChilds = 1;
    IniWriteKey("Layout", "AutoClear", CheckBoxGetState(FRMPreferencesChkAutoClean), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkAutoClean) == 0) AutoClearOut = 0;
    else AutoClearOut = 1;
    
    IniWriteKey("Layout", "UseSysTray", CheckBoxGetState(FRMPreferencesChkMinimize), MainIniFile);
    IniWriteKey("Layout", "AlwaysOnTop", CheckBoxGetState(FRMPreferencesChkOnTop), MainIniFile);
    IniWriteKey("Layout", "SaveBookmarks", CheckBoxGetState(FRMPreferencesChkSaveBk), MainIniFile);
    IniWriteKey("Layout", "ShowSplash", CheckBoxGetState(FRMPreferencesChkShowSplash), MainIniFile);
    IniWriteKey("Layout", "TVSingle", CheckBoxGetState(FRMPreferencesChkTVSingle), MainIniFile);
    
    // Refresh the treeview's expand type
    SetTreeviewExpand();
    IniWriteKey("Layout", "UseDbFnc", CheckBoxGetState(FRMPreferencesChkUseFncDB), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkUseFncDB) == 0) UseDbFnc = 0;
    else UseDbFnc = 1;
    IniWriteKey("Layout", "UseDbConst", CheckBoxGetState(FRMPreferencesChkUseConstDB), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkUseConstDB) == 0) UseDbConst = 0;
    else UseDbConst = 1;
    
    // Number of lines in API fncs/constants popup list
    if(ControlGetText(FRMPreferencesTxtAPILines).Len() == 0) ControlSetText(FRMPreferencesTxtAPILines, "1");
    IniWriteKey("Layout", "DbLinesNumbers", ControlGetText(FRMPreferencesTxtAPILines), MainIniFile);
    DbLinesNumbers = ControlGetText(FRMPreferencesTxtAPILines).Get_Int();
    
    IniWriteKey("Layout", "TVToolTips", CheckBoxGetState(FRMPreferencesChkTVTool), MainIniFile);
    // Refresh the treeview's tooltips
    SetTreeviewTT();

    IniWriteKey("Layout", "WinRecent", CheckBoxGetState(FRMPreferencesChkRecentDoc), MainIniFile);
    IniWriteKey("Layout", "SilentAuto", CheckBoxGetState(FRMPreferencesChkAutoOut), MainIniFile);
    IniWriteKey("Layout", "UseFileDir", CheckBoxGetState(FRMPreferencesChkUseFileDir), MainIniFile);
    IniWriteKey("Layout", "NewWindowOnDrop", CheckBoxGetState(FRMPreferencesChkCreateDrop), MainIniFile);
    IniWriteKey("Layout", "SaveProjectState", CheckBoxGetState(FRMPreferencesChkSaveProjectState), MainIniFile);
    IniWriteKey("Layout", "ConfirmBeforeExit", CheckBoxGetState(FRMPreferencesChkConfirmBeforeExit), MainIniFile);
    IniWriteKey("Layout", "SaveFontWhenExiting", CheckBoxGetState(FRMPreferencesChkSaveFontWhenExiting), MainIniFile);

    // Default backup directory
    TmpBakDir = ControlGetText(FRMPreferencesTxtBackupDir);
    TmpBakDir = ChangeAbsolutePaths(TmpBakDir);
    IniWriteKey("Layout", "BackupDir", TmpBakDir, MainIniFile);
    ControlSetText(FRMPreferencesTxtBackupDir, TmpBakDir);

    // Help files
    TmpHelpWinAPI = ControlGetText(FRMPreferencesTxtWindowsAPI);
    TmpHelpMSDN = ControlGetText(FRMPreferencesTxtMSDN);
    TmpHelpDDK = ControlGetText(FRMPreferencesTxtDDK);
    TmpHelpDirectXSDK = ControlGetText(FRMPreferencesTxtDirectXSDK);
    TmpHelpWinAPI = ChangeAbsolutePaths(TmpHelpWinAPI);
    TmpHelpMSDN = ChangeAbsolutePaths(TmpHelpMSDN);
    TmpHelpDDK = ChangeAbsolutePaths(TmpHelpDDK);
    TmpHelpDirectXSDK = ChangeAbsolutePaths(TmpHelpDirectXSDK);
    IniWriteKey("Layout", "ProcHelp", TmpHelpWinAPI, MainIniFile);
    IniWriteKey("Layout", "MSDNHelp", TmpHelpMSDN, MainIniFile);
    IniWriteKey("Layout", "DDKHelp", TmpHelpDDK, MainIniFile);
    IniWriteKey("Layout", "DirectXSDKHelp", TmpHelpDirectXSDK, MainIniFile);
    ControlSetText(FRMPreferencesTxtWindowsAPI, TmpHelpWinAPI);
    ControlSetText(FRMPreferencesTxtMSDN, TmpHelpMSDN);

    // Refresh masm directories
    free(Dirs[DIR_ROOT]);
    Dirs[DIR_ROOT] = _strdup(ControlGetText(FRMPreferencesTxtROOTDIR).Get_String());
    IniWriteKey("Dirs", DirsRepl[DIR_ROOT], Dirs[DIR_ROOT], MainIniFile);
    free(Dirs[DIR_BIN]);
    Dirs[DIR_BIN] = _strdup(ControlGetText(FRMPreferencesTxtBINDIR).Get_String());
    IniWriteKey("Dirs", DirsRepl[DIR_BIN], Dirs[DIR_BIN], MainIniFile);
    free(Dirs[DIR_INCLUDE]);
    Dirs[DIR_INCLUDE] = _strdup(ControlGetText(FRMPreferencesTxtINCLUDEDIR).Get_String());
    IniWriteKey("Dirs",DirsRepl[DIR_INCLUDE], Dirs[DIR_INCLUDE], MainIniFile);
    free(Dirs[DIR_LIB]);
    Dirs[DIR_LIB] = _strdup(ControlGetText(FRMPreferencesTxtLIBDIR).Get_String());
    IniWriteKey("Dirs", DirsRepl[DIR_LIB], Dirs[DIR_LIB], MainIniFile);
    free(Dirs[DIR_HELP]);
    Dirs[DIR_HELP] = _strdup(ControlGetText(FRMPreferencesTxtHELPDIR).Get_String());
    IniWriteKey("Dirs", DirsRepl[DIR_HELP], Dirs[DIR_HELP], MainIniFile);
    free(Dirs[DIR_PROJECTS]);
    Dirs[DIR_PROJECTS] = _strdup(ControlGetText(FRMPreferencesTxtPROJECTSDIR).Get_String());
    // Set it by default just in case
    if(strlen(Dirs[DIR_PROJECTS]) == 0)
    {
        free(Dirs[DIR_PROJECTS]);
        BufString = AppPath + (CStr) "\\Projects";
        Dirs[DIR_PROJECTS] = _strdup(BufString.Get_String());
    }
    IniWriteKey("Dirs", DirsRepl[DIR_PROJECTS], Dirs[DIR_PROJECTS], MainIniFile);
    
    // Save colors
    Prof_BackColor = ColorBoxGetColor(FRMPreferencesColBackGround);
    Prof_NormText = ColorBoxGetColor(FRMPreferencesColNormalText);
    Prof_HighText = ColorBoxGetColor(FRMPreferencesColHighlightText);
    Prof_MarginColor = ColorBoxGetColor(FRMPreferencesColMargin);
    Prof_LinesColor = ColorBoxGetColor(FRMPreferencesColLineNumber);
    Prof_NumbersColorValue = ColorBoxGetColor(FRMPreferencesColNumber);
    Prof_StringsColorValue = ColorBoxGetColor(FRMPreferencesColStrings);
    Prof_CommentsColorValue = ColorBoxGetColor(FRMPreferencesColComments);
    Prof_KeyWordsColorValue = ColorBoxGetColor(FRMPreferencesColScopeKeywords);
    Prof_APIHighColor = ColorBoxGetColor(FRMPreferencesColAPIHighlighting);
    Prof_ColorAValue = ColorBoxGetColor(FRMPreferencesColKeywords);
    Prof_ColorBValue = ColorBoxGetColor(FRMPreferencesColSeparators);
    Prof_ColorCValue = ColorBoxGetColor(FRMPreferencesColDirectives);
    Prof_ColorDValue = ColorBoxGetColor(FRMPreferencesColRegisters);
    Prof_ColorEValue = ColorBoxGetColor(FRMPreferencesColExtraFunctions);
    Prof_ColorFValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight1);
    Prof_ColorGValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight2);
    Prof_ColorHValue = ColorBoxGetColor(FRMPreferencesColExtraHighLight3);
    
    // Change global colors variables
    CurBackColor = Prof_BackColor;
    CurMarginColor = Prof_MarginColor;
    CurNormTextColor = Prof_NormText;
    CurHighTextColor = Prof_HighText;
    CurLineColor = Prof_LinesColor;
    APIColor = Prof_APIHighColor;
    LangNumbersColor = Prof_NumbersColorValue;
    LangStringsColor = Prof_StringsColorValue;
    LangCommentsColor = Prof_CommentsColorValue;
    LangColorAColor = Prof_ColorAValue;
    LangColorBColor = Prof_ColorBValue;
    LangColorCColor = Prof_ColorCValue;
    LangColorDColor = Prof_ColorDValue;
    LangColorEColor = Prof_ColorEValue;
    LangColorFColor = Prof_ColorFValue;
    LangColorGColor = Prof_ColorGValue;
    LangColorHColor = Prof_ColorHValue;
    LangKeyWordsColor = Prof_KeyWordsColorValue;
 
    IniWriteKey("Layout", "BackColor", "0x" + (CStr) BufString.Hex_To_String(Prof_BackColor).Get_String(), MainIniFile);
    IniWriteKey("Layout", "NormText", "0x" + (CStr) BufString.Hex_To_String(Prof_NormText).Get_String(), MainIniFile);
    IniWriteKey("Layout", "HighText", "0x" + (CStr) BufString.Hex_To_String(Prof_HighText).Get_String(), MainIniFile);
    IniWriteKey("Layout", "MarginColor", "0x" + (CStr) BufString.Hex_To_String(Prof_MarginColor).Get_String(), MainIniFile);
    IniWriteKey("Layout", "LinesColor", "0x" + (CStr) BufString.Hex_To_String(Prof_LinesColor).Get_String(), MainIniFile);
    IniWriteKey("Layout", "NumbersColorValue", "0x" + (CStr) BufString.Hex_To_String(Prof_NumbersColorValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "APIHighColor", "0x" + (CStr) BufString.Hex_To_String(Prof_APIHighColor).Get_String(), MainIniFile);
    IniWriteKey("Layout", "StringsColorValue", "0x" + (CStr) BufString.Hex_To_String(Prof_StringsColorValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "CommentsColorValue", "0x" + (CStr) BufString.Hex_To_String(Prof_CommentsColorValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "KeyWordsColorValue", "0x" + (CStr) BufString.Hex_To_String(Prof_KeyWordsColorValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorAValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorAValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorBValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorBValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorCValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorCValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorDValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorDValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorEValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorEValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorFValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorFValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorGValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorGValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "ColorHValue", "0x" + (CStr) BufString.Hex_To_String(Prof_ColorHValue).Get_String(), MainIniFile);
    IniWriteKey("Layout", "CommentItalic", CheckBoxGetState(FRMPreferencesChkItalic), MainIniFile);
    if(CheckBoxGetState(FRMPreferencesChkItalic) == 0) ItalicFont = 0;
    else ItalicFont = 1;
   
    // Save prototypes generator datas
    IniWriteKey("Layout", "GenProto", ControlGetText(FRMPreferencesTxtGenProg), MainIniFile);
    IniWriteKey("Layout", "GenCmd", ControlGetText(FRMPreferencesTxtGenSource), MainIniFile);
    IniWriteKey("Layout", "GenDest", ControlGetText(FRMPreferencesTxtGenDest), MainIniFile);

    // Project building
    IniWriteKey("Layout", "PrjArg", ControlGetText(FRMPreferencesTxtArgs), MainIniFile);
    IniWriteKey("Layout", "PrjDebugger", ControlGetText(FRMPreferencesCbDebugger), MainIniFile);
    // Save the list of debuggers now
    //ComboBoxSaveInIniFile(FRMPreferencesCbDebugger, ControlGetText(FRMPreferencesCbDebugger), "ExtDebuggers", MainIniFile);
    //AddNewDebugger(FRMPreferencesCbDebugger, ControlGetText(FRMPreferencesCbDebugger));

    // Save building steps
    IniWriteKey("Layout", "StepRes", ListViewGetItemCheckbox(FRMPreferencesStepListView, 0), MainIniFile);
    IniWriteKey("Layout", "StepAsm", ListViewGetItemCheckbox(FRMPreferencesStepListView, 1), MainIniFile);
    IniWriteKey("Layout", "StepLink", ListViewGetItemCheckbox(FRMPreferencesStepListView, 2), MainIniFile);
    IniWriteKey("Layout", "StepClean", ListViewGetItemCheckbox(FRMPreferencesStepListView, 3), MainIniFile);
    
    // Get skin filename
    if(ComboBoxCount(FRMPreferencesCbSkin) != 0)
    {
        TmpSkinName = PrgSkinArray.Get(ComboBoxGetIndex(FRMPreferencesCbSkin))->Content;
    }
    // Save skin
    for(i = 0; i < PrgSkinControlsDest.Amount(); i++)
    {
        BufString = PrgSkinControlsDest.Get(i)->Content;
        BufString = BufString.Left(5).Upper_Case();
        if(BufString == "COMBO")
        {
            SkinValue = ComboBoxGetIndex(PrgSkinControls.Get(i)->Content);
            IniWriteKey("CURRENT", PrgSkinControlsDest.Get(i)->Content, SkinValue, TmpSkinName);
        }
        else if(BufString == "CHECK")
        {
            SkinValue = CheckBoxGetState(PrgSkinControls.Get(i)->Content);
            IniWriteKey("CURRENT", PrgSkinControlsDest.Get(i)->Content, SkinValue, TmpSkinName);
        }
        else if(BufString == "TEXTB")
        {
            TextBoxValue = ControlGetText(PrgSkinControls.Get(i)->Content);
            IniWriteKey("CURRENT", PrgSkinControlsDest.Get(i)->Content, TextBoxValue, TmpSkinName);
        }
        else if(BufString == "LISTC")
        {
            for(k = 0; k <= (int) ListViewItemCount(PrgSkinControls.Get(i)->Content); k++)
            {
                BufString = PrgSkinControlsDest.Get(i)->Content;
                BufString = BufString + (CStr) StringNumberComplement(k, 3).Get_String();
                IniWriteKey("CURRENT", BufString, ListViewGetItemCheckbox(PrgSkinControls.Get(i)->Content, k), TmpSkinName);
            }
        }
        else if(BufString == "RADIO")
        {
            SkinValue = RadioButtonGetState(PrgSkinControls.Get(i)->Content);
            if(SkinValue != 0)
            {
                BufString = PrgSkinControlsDest.Get(i)->Content;
                BufString = BufString.Mid(9);
                RadioValue = BufString.Get_Int();
                BufString = PrgSkinControlsDest.Get(i)->Content;
                BufString = BufString.Left(8);
                IniWriteKey("CURRENT", BufString, RadioValue, TmpSkinName);
            }
        }
    }
    TmpSkinName = ChangeAbsolutePaths(TmpSkinName);
    IniWriteKey("BuildSkins", "CurrentSkin", TmpSkinName, SkinsIniFile);

    // Set main window on top or not
    if(CheckBoxGetState(FRMPreferencesChkOnTop) == 1) ControlSetTopMost(hMDIform.hWnd);
    else ControlRemTopMost(hMDIform.hWnd);
    
    // Save default selected language
    DefLangToStore = ControlGetText(FRMPreferencesCbDefLang);
    if(DefLangToStore.Len() == 0) DefLangToStore = "";
    IniWriteKey("RefLanguages", "DefLang", DefLangToStore, LanguagesIniFile);

    // Re-init the autosave timer
    RefreshTimer(hMDIform.hWnd);
}

// -----------------------------------------------------------------------
// Enable/Disable backup directory selection
void SetBackupEn(void)
{
    switch(CheckBoxGetState(FRMPreferencesChkBakFiles))
    {
        case 0:
            ToolBarSetButtonEnabled(FRMPreferencesTbBackup, BACKUP_SELDIR, 0);
            ToolBarSetButtonEnabled(FRMPreferencesTbBackup, BACKUP_DELETE, 0);
            ControlEnable(FRMPreferencesChkDecorateBak, 0);
            break;
        case 1:
            ToolBarSetButtonEnabled(FRMPreferencesTbBackup, BACKUP_SELDIR, 1);
            ToolBarSetButtonEnabled(FRMPreferencesTbBackup, BACKUP_DELETE, 1);
            ControlEnable(FRMPreferencesChkDecorateBak, 1);
            break;
    }
}

// -----------------------------------------------------------------------
// View the font Name/Size
void SetFontView(void)
{
    ControlSetText(FRMPreferencesLbFont, CurFontName + (CStr) " (" + (CStr) CurFontSize + (CStr) ")");
    if(LblFont != 0) DeleteObject(LblFont);
    LblFont = GDIObtainFont(CurFontName, CurFontSize, hMDIform.hWnd, 0, 0);
}

// -----------------------------------------------------------------------
// General Frame hook proc
LRESULT CALLBACK FRMPreferencesFrameGeneral(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesChkBakFiles)
            {
                SetBackupEn();
                return(0);
            }
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Colors Frame hook proc
LRESULT CALLBACK FRMPreferencesFrameColors(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    int Luminosity;

    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesChkItalic)
            {
                FRMPreferencesSetItalicComments(FRMPreferencesCodeMax, CheckBoxGetState(FRMPreferencesChkItalic));
                return(0);
            }
            break;
        case MSG_COLORBOX_CLICKED:
            if((HWND) wParam == FRMPreferencesColBackGround)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColLineNumber)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColNumber)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColStrings)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColComments)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColKeywords)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColDirectives)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColAPIHighlighting)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColNormalText)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColMargin)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColHighlightText)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColRegisters)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColExtraFunctions)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColScopeKeywords)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColSeparators)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesChkItalic)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColExtraHighLight1)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColExtraHighLight2)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            else if((HWND) wParam == FRMPreferencesColExtraHighLight3)
            {
                FRMPreferencesSetColor((HWND) wParam);
                return(0);
            }
            break;
        case WM_NOTIFY:
            switch(ControlGetNotifiedMsg(lParam))
            {
                case TTN_NEEDTEXT:
                    if(Assigned_ToolTip != NULL)
                    {
                        if(ControlGetNotifiedhWnd(lParam) == Assigned_ToolTip)
                        {
                            Luminosity = TrackBarGetPos(FRMPreferencesColLuminosity);
                            ToolBarDisplayToolTip("Luminosity: " + (CStr) Luminosity + (CStr) "%", lParam);
                            return(0);
                        }
                    }
                }
            break;
        case WM_HSCROLL:
            switch(wParam & 0xFFFF)
            {
                case TB_THUMBPOSITION:
                case TB_THUMBTRACK:
                case TB_TOP:
                case TB_BOTTOM:
                case TB_LINEUP:
                case TB_LINEDOWN:
                case TB_PAGEUP:
                case TB_PAGEDOWN:           
                    Prof_Luminosity = TrackBarGetPos(FRMPreferencesColLuminosity);
                    ColorBoxSetColor(FRMPreferencesColBackGround, GDIColorCalcLuminosity(Orig_Prof_BackColor, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColNormalText, GDIColorCalcLuminosity(Orig_Prof_NormText, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColHighlightText, GDIColorCalcLuminosity(Orig_Prof_HighText, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColMargin, GDIColorCalcLuminosity(Orig_Prof_MarginColor, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColLineNumber, GDIColorCalcLuminosity(Orig_Prof_LinesColor, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColNumber, GDIColorCalcLuminosity(Orig_Prof_NumbersColorValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColStrings, GDIColorCalcLuminosity(Orig_Prof_StringsColorValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColComments, GDIColorCalcLuminosity(Orig_Prof_CommentsColorValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColScopeKeywords, GDIColorCalcLuminosity(Orig_Prof_KeyWordsColorValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColAPIHighlighting, GDIColorCalcLuminosity(Orig_Prof_APIHighColor, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColKeywords, GDIColorCalcLuminosity(Orig_Prof_ColorAValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColSeparators, GDIColorCalcLuminosity(Orig_Prof_ColorBValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColDirectives, GDIColorCalcLuminosity(Orig_Prof_ColorCValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColRegisters, GDIColorCalcLuminosity(Orig_Prof_ColorDValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColExtraFunctions, GDIColorCalcLuminosity(Orig_Prof_ColorEValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColExtraHighLight1, GDIColorCalcLuminosity(Orig_Prof_ColorFValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColExtraHighLight2, GDIColorCalcLuminosity(Orig_Prof_ColorGValue, Prof_Luminosity));
                    ColorBoxSetColor(FRMPreferencesColExtraHighLight3, GDIColorCalcLuminosity(Orig_Prof_ColorHValue, Prof_Luminosity));
                    BuildPreview(FRMPreferencesCodeMax);
                    GdiFlush();
                    return(0);
            }
            break;
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Pick up a new color
void FRMPreferencesSetColor(HWND hwnd)
{
    if(ComDlgChooseColor(FRMPreferenceshwnd, ColorBoxGetColor(hwnd)) != 0)
    {
        ColorBoxSetColor(hwnd, MyColor.rgbResult);
        BuildPreview(FRMPreferencesCodeMax);
    }
}

// -----------------------------------------------------------------------
// Extensions Frame hook proc
LRESULT CALLBACK FRMPreferencesFrameExtensions(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesLbFileExt)
            {
                ControlSetText(FRMPreferencesTxtFileExt,
                               ListBoxGetItem(FRMPreferencesLbFileExt,
                               ListBoxGetSelItemIndex(FRMPreferencesLbFileExt)));
                return(0);
            } 
            break;
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Languages Frame hook proc
LRESULT CALLBACK FRMPreferencesFrameLanguages(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesLbLanguages)
            {
                Dispatch_LanguageName(ListBoxGetSelItemIndex(FRMPreferencesLbLanguages));
                return(0);
            } 
            break;
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Init minima properties for codemax preview
void FRMPreferencesInitCodeMax(HWND hwnd)
{
    CStr BufString;
    
    CM_SetReadOnly(hwnd, 1);
    CM_ShowScrollBar(hwnd, 0, 1);
    CM_ShowScrollBar(hwnd, 1, 1);
    CM_EnableSplitter(hwnd, 0, 1);
    CM_EnableGlobalProps(hwnd, 1);
    CM_EnableColumnSel(hwnd, 0);
    CM_EnableHideSel(hwnd, 0);
    CM_SetLanguage(hwnd, "Cpp");
	BufString = "int main(int argc, char *argv[]) {\r\n";
    BufString = BufString + (CStr) "    printf(\"Hello world\\n\");\r\n";
    BufString = BufString + (CStr) "    return(0); /* Good bye world */\r\n";
	BufString = BufString + (CStr) "}\r\n";
    CM_SetText(hwnd,BufString.Get_String());
}

// -----------------------------------------------------------------------
// Build the codemax preview control
void BuildPreview(HWND hwnd)
{
    ControlSetFont(hwnd, LblFont);
    CM_EnableSelBounds(hwnd, CheckBoxGetState(FRMPreferencesChkCursorwrap));
    CM_EnableLeftMargin(hwnd, CheckBoxGetState(FRMPreferencesChkLeftMargin));
    CM_EnableWhitespaceDisplay(hwnd, CheckBoxGetState(FRMPreferencesChkWhiteSpaces));
    SetLines(hwnd);
    if(CheckBoxGetState(FRMPreferencesChkHighlightLine) != 0) CM_SetHighlightedLine(hwnd, FRMPreferencesGetCurrentLineNumber(hwnd));
    else CM_SetHighlightedLine(hwnd, -1);
    if(ControlGetText(FRMPreferencesTabulations).Len() == 0) CM_SetTabSize(hwnd, 8);
    else CM_SetTabSize(hwnd, ControlGetText(FRMPreferencesTabulations).Get_Int());
    switch(CheckBoxGetState(FRMPreferencesChkLanguageScopeIndent))
    {
        case 0:
            CM_SetAutoIndentMode(hwnd, CM_INDENT_OFF);
            break;
        case 1:
            CM_SetAutoIndentMode(hwnd, CM_INDENT_SCOPE);
            break;
    }
    CM_EnableColorSyntax(hwnd, CheckBoxGetState(FRMPreferencesChkSyntaxHighlighting));
    CM_EnableLineToolTips(hwnd, CheckBoxGetState(FRMPreferencesChkLineNumberTooltip));
    CM_EnableSmoothScrolling(hwnd, CheckBoxGetState(FRMPreferencesChkSmoothScrolling));
    FRMPreferencesSetCodeMaxColors(hwnd);
    FRMPreferencesSetItalicComments(hwnd, CheckBoxGetState(FRMPreferencesChkItalic));
    CM_EnableSplitter(hwnd, 1, CheckBoxGetState(FRMPreferencesChkHorizontalSplitter));
}

// -----------------------------------------------------------------------
// Select context help files
void GetHelpFile(HWND hwnd)
{
    CStr LdFile;
    CStr OpFilters;

    OpFilters = "Help files (*.hlp;*.chm;*.col)|*.hlp;*.chm;*.col";
    LdFile = ComDlgGetOpenFileName(FRMPreferenceshwnd, OpFilters, "", 0, CurrentDir);
    if(LdFile.Len() == 0) return;
    LdFile = ChangeAbsolutePaths(LdFile);
    ControlSetText(hwnd, LdFile);
}

// -----------------------------------------------------------------------
// Select prototype generator
void GetGenProtoProg(void)
{
    CStr LdFile;
    CStr OpFilters;
 
    OpFilters = "Exe files (*.exe;*.com)|*.exe;*.com";
    LdFile = ComDlgGetOpenFileName(FRMPreferenceshwnd, OpFilters, "", 0, CurrentDir);
    if(LdFile.Len() == 0) return;
    LdFile = ChangeAbsolutePaths(LdFile);
    ControlSetText(FRMPreferencesTxtGenProg, LdFile);
}

// -----------------------------------------------------------------------
// Select a font
void FRMPreferencesSelectFont(void)
{
    CStr FName;
    int i = 0;

    if(ComDlgChooseFont(FRMPreferenceshwnd, CurFontName, CurFontSize, 1) != 0)
    {
        for(i = 0; i <= LF_FACESIZE - 1; i++)
        {
            if(MyLogFont.lfFaceName[i] == 0) break;
            FName = FName + FName.Chr(MyLogFont.lfFaceName[i]);
        }
        if(FName.Len() == 0) return;
        CurFontName = FName;
        CurFontSize = MyFont.iPointSize / 10;
        SetFontView();
    }
}

// -----------------------------------------------------------------------
// Choose Masm32 directories
void FRMPreferencesChooseROOTDIR(HWND hwnd)
{
    CStr NewROOTDIR;
    CStr NewMAsmCaption;
    CStr BufString;

    if(hwnd == FRMPreferencesTxtROOTDIR) NewMAsmCaption = "Select main directory...";
    else if(hwnd == FRMPreferencesTxtBINDIR) NewMAsmCaption = "Select binaries directory...";
    else if(hwnd == FRMPreferencesTxtINCLUDEDIR) NewMAsmCaption = "Select includes directory...";
    else if(hwnd == FRMPreferencesTxtLIBDIR) NewMAsmCaption = "Select libraries/units directory...";
    else if(hwnd == FRMPreferencesTxtHELPDIR) NewMAsmCaption = "Select help directory...";
    else if(hwnd == FRMPreferencesTxtPROJECTSDIR) NewMAsmCaption = "Select Chromatic projects directory...";
    NewROOTDIR = ComDlgBrowseForFolder(FRMPreferenceshwnd, NewMAsmCaption);
    if(NewROOTDIR.Len() != 0)
    {
        ControlSetText(hwnd, NewROOTDIR);
        if(hwnd == FRMPreferencesTxtROOTDIR)
        {
            BufString = "Populate directories from '" + (CStr) NewROOTDIR + (CStr) "' ?";
            if(MiscMsgBox(FRMPreferenceshwnd, BufString, MB_QUESTION, Requesters) == IDYES)
            {
                if(strcmp(NewROOTDIR.Right(1).Get_String(), "\\") == 0) NewROOTDIR = NewROOTDIR.Left(NewROOTDIR.Len() - 1);
                if(FileExist(NewROOTDIR + (CStr) "\\bin\\win32"))
                {
                    ControlSetText(FRMPreferencesTxtBINDIR, NewROOTDIR + (CStr) "\\bin\\win32");
                }
                else
                {
                    if(FileExist(NewROOTDIR + (CStr) "\\bin"))
                    {
                        ControlSetText(FRMPreferencesTxtBINDIR, NewROOTDIR + (CStr) "\\bin");
                    }
                    else
                    {
                        ControlSetText(FRMPreferencesTxtBINDIR, "");
                    }
                }
                if(FileExist(NewROOTDIR + (CStr) "\\include"))
                {
                    ControlSetText(FRMPreferencesTxtINCLUDEDIR, NewROOTDIR + (CStr) "\\include");
                }
                else
                {
                    ControlSetText(FRMPreferencesTxtINCLUDEDIR, "");
                }
                if(FileExist(NewROOTDIR + (CStr) "\\lib"))
                {
                    ControlSetText(FRMPreferencesTxtLIBDIR, NewROOTDIR + (CStr) "\\lib");
                }
                else
                {
                    if(FileExist(NewROOTDIR + (CStr) "\\units\\win32\\rtl"))
                    {
                        ControlSetText(FRMPreferencesTxtLIBDIR, NewROOTDIR + (CStr) "\\units\\win32\\rtl");
                    }
                    else
                    {
                        if(FileExist(NewROOTDIR + (CStr) "\\units\\win32"))
                        {
                            ControlSetText(FRMPreferencesTxtLIBDIR, NewROOTDIR + (CStr) "\\units\\win32");
                        }
                        else
                        {
                            if(FileExist(NewROOTDIR + (CStr) "\\units"))
                            {
                                ControlSetText(FRMPreferencesTxtLIBDIR, NewROOTDIR + (CStr) "\\units");
                            }
                            else
                            {
                                ControlSetText(FRMPreferencesTxtLIBDIR, "");
                            }
                        }
                    }
                }
                if(FileExist(NewROOTDIR + (CStr) "\\help"))
                {
                    ControlSetText(FRMPreferencesTxtHELPDIR, NewROOTDIR + (CStr) "\\help");
                }
                else
                {
                    if(FileExist(NewROOTDIR + (CStr) "\\doc"))
                    {
                        ControlSetText(FRMPreferencesTxtHELPDIR, NewROOTDIR + (CStr) "\\doc");
                    }
                    else
                    {
                        ControlSetText(FRMPreferencesTxtHELPDIR, "");
                    }
                }
            }
        }
    }
}

// -----------------------------------------------------------------------
// Load profiles datas
void LoadColorsProfile(CStr ProfileName)
{
    CStr RetColProf;
    CStr RetValProf;
    CStr BufString;

    // Load profiles datas
    RetColProf = IniReadKey(ProfileName, "BackColor", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_BackColor = RetColProf.Get_Hex();
    Orig_Prof_BackColor = Prof_BackColor;
    RetColProf = IniReadKey(ProfileName, "NormText", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_NormText = RetColProf.Get_Hex();
    Orig_Prof_NormText = Prof_NormText;
    RetColProf = IniReadKey(ProfileName, "HighText", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_HighText = RetColProf.Get_Hex();
    Orig_Prof_HighText = Prof_HighText;
    RetColProf = IniReadKey(ProfileName, "MarginColor", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_MarginColor = RetColProf.Get_Hex();
    Orig_Prof_MarginColor = Prof_MarginColor;
    RetColProf = IniReadKey(ProfileName, "LinesColor", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_LinesColor = RetColProf.Get_Hex();
    Orig_Prof_LinesColor = Prof_LinesColor;
    RetColProf = IniReadKey(ProfileName, "NumbersColorValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_NumbersColorValue = RetColProf.Get_Hex();
    Orig_Prof_NumbersColorValue = Prof_NumbersColorValue;
    RetColProf = IniReadKey(ProfileName, "StringsColorValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_StringsColorValue = RetColProf.Get_Hex();
    Orig_Prof_StringsColorValue = Prof_StringsColorValue;
    RetColProf = IniReadKey(ProfileName, "CommentsColorValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_CommentsColorValue = RetColProf.Get_Hex();
    Orig_Prof_CommentsColorValue = Prof_CommentsColorValue;
    RetColProf = IniReadKey(ProfileName, "KeyWordsColorValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_KeyWordsColorValue = RetColProf.Get_Hex();
    Orig_Prof_KeyWordsColorValue = Prof_KeyWordsColorValue;
    RetColProf = IniReadKey(ProfileName, "APIHighColor", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_APIHighColor = RetColProf.Get_Hex();
    Orig_Prof_APIHighColor = Prof_APIHighColor;
    RetColProf = IniReadKey(ProfileName, "ColorAValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_ColorAValue = RetColProf.Get_Hex();
    Orig_Prof_ColorAValue = Prof_ColorAValue;
    RetColProf = IniReadKey(ProfileName, "ColorBValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_ColorBValue = RetColProf.Get_Hex();
    Orig_Prof_ColorBValue = Prof_ColorBValue;
    RetColProf = IniReadKey(ProfileName, "ColorCValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_ColorCValue = RetColProf.Get_Hex();
    Orig_Prof_ColorCValue = Prof_ColorCValue;
    RetColProf = IniReadKey(ProfileName, "ColorDValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_ColorDValue = RetColProf.Get_Hex();
    Orig_Prof_ColorDValue = Prof_ColorDValue;
    RetColProf = IniReadKey(ProfileName, "ColorEValue", ColorsIniFile);
    if(RetColProf.Len() == 0) goto ProfileCorrupted;
    Prof_ColorEValue = RetColProf.Get_Hex();
    Orig_Prof_ColorEValue = Prof_ColorEValue;

    RetValProf = IniReadKey(ProfileName, "ItalicComment", ColorsIniFile);
    if(RetValProf.Len() == 0) goto ProfileCorrupted;
    Prof_ItalicComment = RetValProf.Get_Int();

    // Handle new profile keys
    RetColProf = IniReadKey(ProfileName, "ColorFValue", ColorsIniFile);
    if(RetColProf.Len() == 0) RetColProf = "0";
    Prof_ColorFValue = RetColProf.Get_Hex();
    RetColProf = IniReadKey(ProfileName, "ColorGValue", ColorsIniFile);
    if(RetColProf.Len() == 0) RetColProf = "0";
    Prof_ColorGValue = RetColProf.Get_Hex();
    RetColProf = IniReadKey(ProfileName, "ColorHValue", ColorsIniFile);
    if(RetColProf.Len() == 0) RetColProf = "0";
    Prof_ColorHValue = RetColProf.Get_Hex();
    
    ColorBoxSetColor(FRMPreferencesColBackGround, Prof_BackColor);
    ColorBoxSetColor(FRMPreferencesColNormalText, Prof_NormText);
    ColorBoxSetColor(FRMPreferencesColHighlightText, Prof_HighText);
    ColorBoxSetColor(FRMPreferencesColMargin, Prof_MarginColor);
    ColorBoxSetColor(FRMPreferencesColLineNumber, Prof_LinesColor);
    ColorBoxSetColor(FRMPreferencesColNumber, Prof_NumbersColorValue);
    ColorBoxSetColor(FRMPreferencesColStrings, Prof_StringsColorValue);
    ColorBoxSetColor(FRMPreferencesColComments, Prof_CommentsColorValue);
    ColorBoxSetColor(FRMPreferencesColScopeKeywords, Prof_KeyWordsColorValue);
    ColorBoxSetColor(FRMPreferencesColAPIHighlighting, Prof_APIHighColor);
    ColorBoxSetColor(FRMPreferencesColKeywords, Prof_ColorAValue);
    ColorBoxSetColor(FRMPreferencesColDirectives, Prof_ColorCValue);
    ColorBoxSetColor(FRMPreferencesColRegisters, Prof_ColorDValue);
    ColorBoxSetColor(FRMPreferencesColExtraFunctions, Prof_ColorEValue);
    ColorBoxSetColor(FRMPreferencesColSeparators, Prof_ColorBValue);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight1, Prof_ColorFValue);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight2, Prof_ColorGValue);
    ColorBoxSetColor(FRMPreferencesColExtraHighLight3, Prof_ColorHValue);
    
    // Reset slider
    TrackBarSetPos(FRMPreferencesColLuminosity, 100);
    CheckBoxSetState(FRMPreferencesChkItalic, Prof_ItalicComment);
    BuildPreview(FRMPreferencesCodeMax);
    return;
ProfileCorrupted:
    MiscMsgBox(FRMPreferenceshwnd, "Color profile corrupted or missing.", MB_ERROR, Requesters);
    SetFocus(FRMPreferencesCbColors);
}

// -----------------------------------------------------------------------
// Save profiles datas
int SaveColorsProfile(CStr ProfileName)
{
    CStr ProfNameToRegister;
    int i = 0;
    int NoReg = 0;
    CStr UProfName;
    CStr BufString;

    ProfNameToRegister = StringReplace(ProfileName.Trim(), "\t", "", 1, -1, Binary_Compare);
    if(ProfNameToRegister.Len() == 0) return(0);
    UProfName = ProfNameToRegister;
    NoReg = 0;
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("Profiles", "Prof" + (CStr) StringNumberComplement(i, 3).Get_String(), ColorsIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        if(_strcmpi(FRMPreferencesRetVal.Get_String(), UProfName.Get_String()) == 0)
        {
            NoReg = 1;
            if(MiscMsgBox(FRMPreferenceshwnd, "Profile already exists. Overwrite it ?", MB_QUESTION, Requesters) == IDNO)
            {
                NoReg = 2;
                break;
            }
            else
            {
                break;
            }
        }
    }
    switch(NoReg)
    {
        // New profil
        case 0:
            // Register name
            IniWriteKey("Profiles", "Prof" + (CStr) StringNumberComplement(i, 3).Get_String(), ProfNameToRegister, ColorsIniFile);
            break;
        case 2:
            return(1);
    }
    IniWriteKey(ProfNameToRegister, "BackColor", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColBackGround)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "NormText", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColNormalText)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "HighText", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColHighlightText)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "MarginColor", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColMargin)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "LinesColor", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColLineNumber)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "NumbersColorValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColNumber)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "StringsColorValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColStrings)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "CommentsColorValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColComments)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "KeyWordsColorValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColScopeKeywords)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "APIHighColor", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColAPIHighlighting)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorAValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColKeywords)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorBValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColSeparators)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorCValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColDirectives)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorDValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColRegisters)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorEValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColExtraFunctions)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorFValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColExtraHighLight1)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorGValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColExtraHighLight2)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ColorHValue", "0x" + (CStr) BufString.Hex_To_String(ColorBoxGetColor(FRMPreferencesColExtraHighLight3)).Get_String(), ColorsIniFile);
    IniWriteKey(ProfNameToRegister, "ItalicComment", CheckBoxGetState(FRMPreferencesChkItalic), ColorsIniFile);
    FillProfil();
    ControlSetText(FRMPreferencesCbColors, ProfNameToRegister);
    BufString = "Profile '" + (CStr) ProfNameToRegister + (CStr) "' saved.";
    MiscMsgBox(FRMPreferenceshwnd, BufString, MB_INFORMATION, Requesters);
    return(1);
}

// -----------------------------------------------------------------------
// Set line displaying
void SetLines(HWND hWnd)
{
    CStr LnSt;

    LnSt = ControlGetText(FRMPreferencesTxtLines);
    if(LnSt.Len() == 0)
    {
        LnSt = "0";
        ControlSetText(FRMPreferencesTxtLines, LnSt);
    }
    SetCodeMaxLineStyle(hWnd, ComboBoxGetIndex(FRMPreferencesCbLines));
}

// -----------------------------------------------------------------------
// Retrieve current line number
int FRMPreferencesGetCurrentLineNumber(HWND hwnd)
{
    CM_GetSel(hwnd, &LineRange, 1);
    return(LineRange.posStart.nLine);
}

// -----------------------------------------------------------------------
// Set comment font style
void FRMPreferencesSetItalicComments(HWND hwnd, int Italic)
{
    CM_FONTSTYLES PrevFontStyle;
    
    memset(&PrevFontStyle, 0, sizeof(PrevFontStyle));
    switch(Italic)
    {
        case 0:
            PrevFontStyle.byComment = CM_FONT_NORMAL;
            break;
        case 1:
            PrevFontStyle.byComment = CM_FONT_ITALIC;
            break;
    }
    PrevFontStyle.byKeyword = CM_FONT_NORMAL;
    PrevFontStyle.byLineNumber = CM_FONT_NORMAL;
    PrevFontStyle.byNumber = CM_FONT_NORMAL;
    PrevFontStyle.byOperator = CM_FONT_NORMAL;
    PrevFontStyle.byScopeKeyword = CM_FONT_NORMAL;
    PrevFontStyle.byString = CM_FONT_NORMAL;
    PrevFontStyle.byExtra1 = CM_FONT_NORMAL;
    PrevFontStyle.byExtra2 = CM_FONT_NORMAL;
    PrevFontStyle.byExtra3 = CM_FONT_NORMAL;
    PrevFontStyle.byTagAttributeName = CM_FONT_NORMAL;
    PrevFontStyle.byTagElementName = CM_FONT_NORMAL;
    PrevFontStyle.byTagEntity = CM_FONT_NORMAL;
    PrevFontStyle.byTagText = CM_FONT_NORMAL;
    PrevFontStyle.byText = CM_FONT_NORMAL;
    CM_SetFontStyles(hwnd, &PrevFontStyle);
}

// -----------------------------------------------------------------------
// Set comment font style
void FRMPreferencesSetCodeMaxColors(HWND hwnd)
{
    CM_COLORS PrevColsToSet;

    memset(&PrevColsToSet, 0, sizeof(PrevColsToSet));
    PrevColsToSet.crText = ColorBoxGetColor(FRMPreferencesColNormalText);
    PrevColsToSet.crTextBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crBookmark = 0xDD7766;
    PrevColsToSet.crBookmarkBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crBreakpoint = 0x0011DD;
    PrevColsToSet.crBreakpointBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crComment = ColorBoxGetColor(FRMPreferencesColComments);
    PrevColsToSet.crCommentBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crKeyword = ColorBoxGetColor(FRMPreferencesColKeywords);
    PrevColsToSet.crKeywordBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crNumber = ColorBoxGetColor(FRMPreferencesColNumber);
    PrevColsToSet.crNumberBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crOperator = ColorBoxGetColor(FRMPreferencesColSeparators);
    PrevColsToSet.crOperatorBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crScopeKeyword = ColorBoxGetColor(FRMPreferencesColScopeKeywords);
    PrevColsToSet.crScopeKeywordBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crString = ColorBoxGetColor(FRMPreferencesColStrings);
    PrevColsToSet.crStringBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crTagAttributeName = ColorBoxGetColor(FRMPreferencesColDirectives);
    PrevColsToSet.crTagAttributeNameBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crTagElementName = ColorBoxGetColor(FRMPreferencesColRegisters);
    PrevColsToSet.crTagElementNameBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crExtra1 = ColorBoxGetColor(FRMPreferencesColExtraHighLight1);
    PrevColsToSet.crExtra1Bk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crExtra2 = ColorBoxGetColor(FRMPreferencesColExtraHighLight2);
    PrevColsToSet.crExtra2Bk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crExtra3 = ColorBoxGetColor(FRMPreferencesColExtraHighLight3);
    PrevColsToSet.crExtra3Bk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crLineNumber = ColorBoxGetColor(FRMPreferencesColLineNumber);
    PrevColsToSet.crLineNumberBk = ColorBoxGetColor(FRMPreferencesColMargin);
    PrevColsToSet.crTagEntity = ColorBoxGetColor(FRMPreferencesColExtraFunctions);
    PrevColsToSet.crTagEntityBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crTagTextBk = ColorBoxGetColor(FRMPreferencesColBackGround);
    PrevColsToSet.crHighlightedLine = ColorBoxGetColor(FRMPreferencesColHighlightText);
    PrevColsToSet.crLeftMargin = ColorBoxGetColor(FRMPreferencesColMargin);
    PrevColsToSet.crVDividerLines = ColorBoxGetColor(FRMPreferencesColMargin);
    PrevColsToSet.crHDividerLines = ColorBoxGetColor(FRMPreferencesColMargin);
    PrevColsToSet.crWindow = ColorBoxGetColor(FRMPreferencesColBackGround);
    // Set colors
    CM_SetColors(hwnd, &PrevColsToSet);
}

// -----------------------------------------------------------------------
// Preferences CodeMax hook proc
LRESULT CALLBACK FRMPreferencesCMHook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    int c = GetFontSizeKeys(uMsg, wParam, lParam);
    if(c)
    {
        SetFontSize(hWnd, (c == 1) ? +1 : (c == 2) ? -1 : 0);
        return(0);
    }

    switch(uMsg)
    {
        case WM_CONTEXTMENU:
            return(0);
        case WM_DROPFILES:
            return(0);
        case WM_MENUSELECT:
            return(0);
        case WM_EXITMENULOOP:
            return(0);
        case WM_COMMAND:
            return(0);
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Select the default backup directory
void FRMPreferencesSelectBakDir(void)
{
    CStr NewBakDir;
    
    NewBakDir = ComDlgBrowseForFolder(FRMPreferenceshwnd, "Select default .BAK directory...");
    if(NewBakDir.Len() != 0)
    {
        NewBakDir = ChangeAbsolutePaths(NewBakDir);
        ControlSetText(FRMPreferencesTxtBackupDir, NewBakDir);
    }
}

// -----------------------------------------------------------------------
// CodeMax frame hook proc
LRESULT CALLBACK FRMPreferencesFrameCodeMax(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_NOTIFY:
            switch(ControlGetNotifiedMsg(lParam))
            {
                case CMN_SELCHANGE:
                    if(CheckBoxGetState(FRMPreferencesChkHighlightLine) == 1)
                    {
                        LoadCurrentSel(FRMPreferencesCodeMax);
                        if(CodeMaxCurRange.posStart.nLine != (int) CM_GetHighlightedLine(FRMPreferencesCodeMax)) CM_SetHighlightedLine(FRMPreferencesCodeMax, CodeMaxCurRange.posStart.nLine);
                    }
                    break;
                case CMN_VSCROLL:
                    FRMPreferencesConfineCaret();
                    break;
                case CMN_SHOWPROPS:
                    return(1);
                case CMN_REGISTEREDCMD:
                    return(0);
            }
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Managment frame hook proc
LRESULT CALLBACK FRMPreferencesFrameManagment(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesCbAccounts)
            {
                if(ControlGetNotifiedCommand(wParam) == CBN_SELCHANGE)
                {
                    FRMPreferencesInFtpCreation = 0;
                    FillFTPProps();
                    SetFocus(FRMPreferencesTxtIP);
                }
                return(0);
            } 
            break;
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Main frame hook proc
LRESULT CALLBACK FRMPreferencesFrameMain(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesChkAnonymous)
            {
                SetAnonymousState(0);
                return(0);
            }
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Make caret always visible
void FRMPreferencesConfineCaret(void)
{
    int ViCount = 0;
    int ViTop = 0;

    if(CheckBoxGetState(FRMPreferencesChkCaretAlwaysVisible) == 1)
    {
        LoadCurrentSel(FRMPreferencesCodeMax);
        CodeMaxCurRange.posStart.nLine = CodeMaxCurRange.posEnd.nLine;
        CodeMaxCurRange.posStart.nCol = CodeMaxCurRange.posEnd.nCol;
        ViCount = CM_GetVisibleLineCount(FRMPreferencesCodeMax, CM_GetCurrentView(FRMPreferencesCodeMax), 1);
        ViTop = CM_GetTopIndex(FRMPreferencesCodeMax, CM_GetCurrentView(FRMPreferencesCodeMax));
        if(CodeMaxCurRange.posStart.nLine < (int) ViTop)
        {
            CodeMaxCurRange.posStart.nLine = ViTop;
            CodeMaxCurRange.posEnd.nLine = ViTop;
            CM_SetSel(FRMPreferencesCodeMax, &CodeMaxCurRange, 1);
            return;
        }
        if(CodeMaxCurRange.posStart.nLine >= (int) (ViTop + ViCount))
        {
            CodeMaxCurRange.posStart.nLine = ViTop + ViCount - 1;
            CodeMaxCurRange.posEnd.nLine = ViTop + ViCount - 1;
            CM_SetSel(FRMPreferencesCodeMax, &CodeMaxCurRange, 1);
            return;
        }
    }
}
    
// -----------------------------------------------------------------------
// Refresh the codemax childs
BOOL CALLBACK EnumRefreshChilds(HWND hWnd, LPARAM lParam)
{
    if(NbForms == 0)
    {
        return(0);
    }
    else
    {
        if(ControlIsWindowChild(hWnd) == 1)
        {
            if(GetWindowLong(hWnd, GWL_USERDATA) != 0)
            {
                ChildStruct = LoadStructure(hWnd);
                if(CMGetRealFile(ChildStruct->RFile).Len() != 0)
                {
                    // hChildCodeMax can be null in case of a custom child
                    if(ChildStruct->hChildCodeMax != NULL)
                    {
                        SetCodeMaxColors(ChildStruct->hChildCodeMax);
                        if(ChildStruct->CodeMaxPropertiesHook != NULL)
                        {
                            // Run hook
                            ChildStruct->CodeMaxPropertiesHook(ChildStruct->hChildCodeMax);
                        }
                    }
                }
            }
        }
        return(1);
    }
}

void RefreshChilds(void)
{
    if(NbForms != 0) EnumChildWindows(hMDIform.hClient, &EnumRefreshChilds, 0);
}

// -----------------------------------------------------------------------
// Build ftp accounts list
void BuildFTP(HWND hComboBox)
{
    FillFTPCombo(hComboBox);
    if(ComboBoxCount(FRMPreferencesCbAccounts) != 0)
    {
        ComboBoxSetIndex(FRMPreferencesCbAccounts, 0);
        FillFTPProps();
    }
}

// -----------------------------------------------------------------------
// Fill all ftp account fields
void FillFTPProps(void)
{
    CStr AccountName;
    CStr DecryptedPass;

    AccountName = ControlGetText(FRMPreferencesCbAccounts);
    if(AccountName.Len() == 0) return;
    ControlSetText(FRMPreferencesTxtIP, IniReadKey(AccountName, "FTPIP", FtpAccountsIniFile));
    FRMPreferencesRetVal = IniReadKey(AccountName, "FTPAnon", FtpAccountsIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        CheckBoxSetState(FRMPreferencesChkAnonymous, FRMPreferencesRetVal.Get_Int());
    }
    else
    {
        CheckBoxSetState(FRMPreferencesChkAnonymous, 0);
    }
    SetAnonymousState(1);
    ControlSetText(FRMPreferencesTxtUserName, IniReadKey(AccountName, "FTPUserName", FtpAccountsIniFile));
    FRMPreferencesRetVal = IniReadKey(AccountName, "FTPSavePass", FtpAccountsIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        ComboBoxSetIndex(FRMPreferencesCbPasswordType, FRMPreferencesRetVal.Get_Int());
        switch(FRMPreferencesRetVal.Get_Int())
        {
            case 0:
                ControlSetText(FRMPreferencesTxtPassword, "");
                break;
            case 1:
                ControlSetText(FRMPreferencesTxtPassword, IniReadKey(AccountName, "FTPUserPass", FtpAccountsIniFile));
                break;
            case 2:
                // Load password and decrypt it
                DecryptedPass = IniReadKey(AccountName, "FTPUserPass", FtpAccountsIniFile);
                ControlSetText(FRMPreferencesTxtPassword, DecryptPassword(DecryptedPass));
                break;
        }
    }
    else
    {
        ComboBoxSetIndex(FRMPreferencesCbPasswordType, 0);
        ControlSetText(FRMPreferencesTxtPassword, "");
    }
    ControlSetText(FRMPreferencesTxtInitialPath, IniReadKey(AccountName, "FTPPath", FtpAccountsIniFile));
    ControlSetText(FRMPreferencesTxtFTPPort, IniReadKey(AccountName, "FTPPort", FtpAccountsIniFile));
    
    ControlSetText(FRMPreferencesTxtFTPTimeOut, IniReadKey(AccountName, "FTPTimeOut", FtpAccountsIniFile));
    FRMPreferencesRetVal = IniReadKey(AccountName, "FTPTransfersType", FtpAccountsIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        switch(FRMPreferencesRetVal.Get_Int())
        {
            case 1:
                RadioButtonSetState(FRMPreferencesRBASCII, 1);
                RadioButtonSetState(FRMPreferencesRBBinary, 0);
                break;
            case 2:
                RadioButtonSetState(FRMPreferencesRBBinary, 1);
                RadioButtonSetState(FRMPreferencesRBASCII, 0);
                break;
        }
    }
    else
    {
        RadioButtonSetState(FRMPreferencesRBASCII, 0);
        RadioButtonSetState(FRMPreferencesRBBinary, 1);
    }
    FRMPreferencesRetVal = IniReadKey(AccountName, "FTPPassive", FtpAccountsIniFile);
    if(FRMPreferencesRetVal.Len() != 0)
    {
        CheckBoxSetState(FRMPreferencesChkPassive, FRMPreferencesRetVal.Get_Int());
    }
    else
    {
        CheckBoxSetState(FRMPreferencesChkPassive, 0);
    }
}

// -----------------------------------------------------------------------
// Reset all ftp account fields
void ResetFTPProps(void)
{
    ControlSetText(FRMPreferencesTxtIP, "");
    CheckBoxSetState(FRMPreferencesChkAnonymous, 0);
    SetAnonymousState(0);
    ControlSetText(FRMPreferencesTxtUserName, "");
    ComboBoxSetIndex(FRMPreferencesCbPasswordType, 0);
    ControlSetText(FRMPreferencesTxtPassword, "");
    ControlSetText(FRMPreferencesTxtInitialPath, "");
    ControlSetText(FRMPreferencesTxtFTPPort, "");
    ControlSetText(FRMPreferencesTxtFTPTimeOut, "");
    RadioButtonSetState(FRMPreferencesRBASCII, 0);
    RadioButtonSetState(FRMPreferencesRBBinary, 1);
    CheckBoxSetState(FRMPreferencesChkPassive, 0);
}

// -----------------------------------------------------------------------
// Enable/Disable anonymous state
void SetAnonymousState(int DontFocus)
{
    switch(CheckBoxGetState(FRMPreferencesChkAnonymous))
    {
        case 0:
            ControlEnable(FRMPreferencesTxtUserName, 1);
            ControlEnable(FRMPreferencesTxtPassword, 1);
            ControlEnable(FRMPreferencesCbPasswordType, 1);
            if(DontFocus == 0) SetFocus(FRMPreferencesTxtUserName);
            break;
        case 1:
            ControlEnable(FRMPreferencesTxtUserName, 0);
            ControlEnable(FRMPreferencesTxtPassword, 0);
            ControlEnable(FRMPreferencesCbPasswordType, 0);
            break;
    }
}

// -----------------------------------------------------------------------
// Save all ftp account fields
void SaveFTPProps(void)
{
    int i = 0;
    CStr AccountName;
    CStr BufString;
    
    AccountName = ControlGetText(FRMPreferencesCbAccounts);
    if(AccountName.Len() == 0) return;
    // Search account key
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("FTPAccounts", "FTPAccount" + (CStr) StringNumberComplement(i, 3).Get_String(), FtpAccountsIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        if(_strcmpi(AccountName.Get_String(), FRMPreferencesRetVal.Get_String()) == 0) break;
    }
    // Add account name
    IniWriteKey("FTPAccounts", "FTPAccount" + (CStr) StringNumberComplement(i, 3).Get_String(), AccountName, FtpAccountsIniFile);
    // Save account datas
    IniWriteKey(AccountName, "FTPIP", ControlGetText(FRMPreferencesTxtIP), FtpAccountsIniFile);
    IniWriteKey(AccountName, "FTPAnon", CheckBoxGetState(FRMPreferencesChkAnonymous), FtpAccountsIniFile);
    IniWriteKey(AccountName, "FTPUserName", ControlGetText(FRMPreferencesTxtUserName), FtpAccountsIniFile);
    switch(ComboBoxGetIndex(FRMPreferencesCbPasswordType))
    {
        case 0:
            IniWriteKey(AccountName, "FTPUserPass", "", FtpAccountsIniFile);
            break;
        case 1:
            IniWriteKey(AccountName, "FTPUserPass", ControlGetText(FRMPreferencesTxtPassword), FtpAccountsIniFile);
            break;
        case 2:
            IniWriteKey(AccountName, "FTPUserPass", CryptPassword(ControlGetText(FRMPreferencesTxtPassword)), FtpAccountsIniFile);
            break;
    }
    IniWriteKey(AccountName, "FTPSavePass ", ComboBoxGetIndex(FRMPreferencesCbPasswordType), FtpAccountsIniFile);
    IniWriteKey(AccountName, "FTPPath", ControlGetText(FRMPreferencesTxtInitialPath), FtpAccountsIniFile);
    IniWriteKey(AccountName, "FTPPort", ControlGetText(FRMPreferencesTxtFTPPort), FtpAccountsIniFile);
    IniWriteKey(AccountName, "FTPTimeOut", ControlGetText(FRMPreferencesTxtFTPTimeOut), FtpAccountsIniFile);
    switch(RadioButtonGetState(FRMPreferencesRBASCII))
    {
        case 1:
            IniWriteKey(AccountName, "FTPTransfersType", "1", FtpAccountsIniFile);
            break;
    }
    switch(RadioButtonGetState(FRMPreferencesRBBinary))
    {
        case 1:
            IniWriteKey(AccountName, "FTPTransfersType", "2", FtpAccountsIniFile);
            break;
    }
    IniWriteKey(AccountName, "FTPPassive", CheckBoxGetState(FRMPreferencesChkPassive), FtpAccountsIniFile);
    BufString = "FTP account '" + (CStr) AccountName + (CStr) "' updated.",
    MiscMsgBox(FRMPreferenceshwnd, BufString, MB_INFORMATION, Requesters);
}

// -----------------------------------------------------------------------
/*
// -----------------------------------------------------------------------
// Show the controls of the selected page
void FRMPreferencesChangeCurrentTab(void)
{
    HWND Page0[] = { FRMPreferencesPageEditor, FRMPreferencesPageFileExtensions, FRMPreferencesTbFileExt, FRMPreferencesPageOther, FRMPreferencesPageFont, FRMPreferencesCmdFontChoose, FRMPreferencesPageAutoSave, FRMPreferencesPageEditor2, FRMPreferencesPageLineNumbering, FRMPreferencesPageBackup, FRMPreferencesTbBackup };
    HWND Page1[] = { FRMPreferencesPageColors, FRMPreferencesTbColors, FRMPreferencesPageAPIHelp, FRMPreferencesCmdWindowsAPI, FRMPreferencesPageCodeMax, FRMPreferencesPageExtrasLayouts, FRMPreferencesCmdRegs };
    HWND Page2[] = { FRMPreferencesPageCodingHelp, FRMPreferencesPageLanguages, FRMPreferencesTbLanguages, FRMPreferencesLbLanguages, FRMPreferencesTxtLanguageFile, FRMPreferencesTxtLanguageExtensions, FRMPreferencesLbLanguageFile, FRMPreferencesLbLanguageExtensions, FRMPreferencesLbLanguageDescName, FRMPreferencesLbLanguageDescCopyright, FRMPreferencesLbLanguageDescComment, FRMPreferencesPageExtrasLayouts2 };
    int Cur = SysTabGetCurrentItem(FRMPreferencesSysTab);
    int i;

    for(i = 0; i < sizeof(Page0) / sizeof(HWND); i++) ControlVisible(Page0[i], Cur == 0);
    for(i = 0; i < sizeof(Page1) / sizeof(HWND); i++) ControlVisible(Page1[i], Cur == 1);
    for(i = 0; i < sizeof(Page2) / sizeof(HWND); i++) ControlVisible(Page2[i], Cur == 2);
    switch(Cur)
    {
        case 0:
            ControlBringToTop(FRMPreferencesTbBackup);
            ControlBringToTop(FRMPreferencesTbFileExt);
            ControlBringToTop(FRMPreferencesPageEditor);
            break;
        case 1:
            BuildPreview(FRMPreferencesCodeMax);
            ControlBringToTop(FRMPreferencesTbColors);
            break;
        case 2:
            ControlBringToTop(FRMPreferencesTbLanguages);
            break;
    }
}
*/

// Set the current tab to view
void FRMPreferencesChangeCurrentTab(void)
{
    switch(SysTabGetCurrentItem(FRMPreferencesSysTab))
    {
        case 0:
            SetFontView();
            ControlVisible(FRMPreferencesPageColors, 0);
            ControlVisible(FRMPreferencesTbColors, 0);
            ControlVisible(FRMPreferencesPageAPIHelp, 0);
            ControlVisible(FRMPreferencesCmdWindowsAPI, 0);
            ControlVisible(FRMPreferencesPageSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdMSDN, 0);
            ControlVisible(FRMPreferencesPageCodeMax, 0);
            ControlVisible(FRMPreferencesPageDDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDDK, 0);
            ControlVisible(FRMPreferencesPageDirectXSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDirectXSDK, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts, 0);
            ControlVisible(FRMPreferencesCmdRegs, 0);
            ControlVisible(FRMPreferencesPageFolders, 0);
            ControlVisible(FRMPreferencesTbROOTDIR, 0);
            ControlVisible(FRMPreferencesTbBINDIR, 0);
            ControlVisible(FRMPreferencesTbINCLUDEDIR, 0);
            ControlVisible(FRMPreferencesTbLIBDIR, 0);
            ControlVisible(FRMPreferencesTbHELPDIR, 0);
            ControlVisible(FRMPreferencesTbPROJECTSDIR, 0);
            ControlVisible(FRMPreferencesPageProjects, 0);
            ControlVisible(FRMPreferencesCmdDebugger, 0);
            ControlVisible(FRMPreferencesTbValidDebugger, 0);
            ControlVisible(FRMPreferencesPageProtoGen, 0);
            ControlVisible(FRMPreferencesCmdGenProg, 0);
            ControlVisible(FRMPreferencesPageFTPManage, 0);
            ControlVisible(FRMPreferencesTbAccounts, 0);
            ControlVisible(FRMPreferencesPageAccountInfos, 0);
            ControlVisible(FRMPreferencesPageTransfersTypes, 0);
            ControlVisible(FRMPreferencesPageCodingHelp, 0);
            ControlVisible(FRMPreferencesPageLanguages, 0);
            ControlVisible(FRMPreferencesTbLanguages, 0);
            ControlVisible(FRMPreferencesLbLanguages, 0);
            ControlVisible(FRMPreferencesTxtLanguageFile, 0);
            ControlVisible(FRMPreferencesTxtLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageFile, 0);
            ControlVisible(FRMPreferencesLbLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageDescName, 0);
            ControlVisible(FRMPreferencesLbLanguageDescCopyright, 0);
            ControlVisible(FRMPreferencesLbLanguageDescComment, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts2, 0);
            ControlVisible(FRMPreferencesPageEditor, 1);
            ControlVisible(FRMPreferencesPageFileExtensions, 1);
            ControlVisible(FRMPreferencesTbFileExt, 1);
            ControlVisible(FRMPreferencesPageOther, 1);
            ControlVisible(FRMPreferencesPageFont, 1);
            ControlVisible(FRMPreferencesCmdFontChoose, 1);
            ControlVisible(FRMPreferencesPageAutoSave, 1);
            ControlVisible(FRMPreferencesPageEditor2, 1);
            ControlVisible(FRMPreferencesPageLineNumbering, 1);
            ControlVisible(FRMPreferencesPageBackup, 1);
            ControlVisible(FRMPreferencesTbBackup, 1);
            ControlBringToTop(FRMPreferencesTbBackup);
            ControlBringToTop(FRMPreferencesTbFileExt);
            ControlBringToTop(FRMPreferencesPageEditor);
            break;
        case 1:
            ControlVisible(FRMPreferencesPageEditor, 0);
            ControlVisible(FRMPreferencesPageFileExtensions, 0);
            ControlVisible(FRMPreferencesTbFileExt, 0);
            ControlVisible(FRMPreferencesPageOther, 0);
            ControlVisible(FRMPreferencesPageFont, 0);
            ControlVisible(FRMPreferencesCmdFontChoose, 0);
            ControlVisible(FRMPreferencesPageAutoSave, 0);
            ControlVisible(FRMPreferencesPageEditor2, 0);
            ControlVisible(FRMPreferencesPageLineNumbering, 0);
            ControlVisible(FRMPreferencesPageBackup, 0);
            ControlVisible(FRMPreferencesTbBackup, 0);
            ControlVisible(FRMPreferencesPageFolders, 0);
            ControlVisible(FRMPreferencesTbROOTDIR, 0);
            ControlVisible(FRMPreferencesTbBINDIR, 0);
            ControlVisible(FRMPreferencesTbINCLUDEDIR, 0);
            ControlVisible(FRMPreferencesTbLIBDIR, 0);
            ControlVisible(FRMPreferencesTbHELPDIR, 0);
            ControlVisible(FRMPreferencesTbPROJECTSDIR, 0);
            ControlVisible(FRMPreferencesPageProjects, 0);
            ControlVisible(FRMPreferencesCmdDebugger, 0);
            ControlVisible(FRMPreferencesTbValidDebugger, 0);
            ControlVisible(FRMPreferencesPageProtoGen, 0);
            ControlVisible(FRMPreferencesCmdGenProg, 0);
            ControlVisible(FRMPreferencesPageFTPManage, 0);
            ControlVisible(FRMPreferencesTbAccounts, 0);
            ControlVisible(FRMPreferencesPageAccountInfos, 0);
            ControlVisible(FRMPreferencesPageTransfersTypes, 0);
            ControlVisible(FRMPreferencesPageCodingHelp, 0);
            ControlVisible(FRMPreferencesPageLanguages, 0);
            ControlVisible(FRMPreferencesTbLanguages, 0);
            ControlVisible(FRMPreferencesLbLanguages, 0);
            ControlVisible(FRMPreferencesTxtLanguageFile, 0);
            ControlVisible(FRMPreferencesTxtLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageFile, 0);
            ControlVisible(FRMPreferencesLbLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageDescName, 0);
            ControlVisible(FRMPreferencesLbLanguageDescCopyright, 0);
            ControlVisible(FRMPreferencesLbLanguageDescComment, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts2, 0);
            BuildPreview(FRMPreferencesCodeMax);
            ControlVisible(FRMPreferencesPageColors, 1);
            ControlVisible(FRMPreferencesTbColors, 1);
            ControlVisible(FRMPreferencesPageAPIHelp, 1);
            ControlVisible(FRMPreferencesCmdWindowsAPI, 1);
            ControlVisible(FRMPreferencesPageSDKHelp, 1);
            ControlVisible(FRMPreferencesCmdMSDN, 1);
            ControlVisible(FRMPreferencesPageCodeMax, 1);
            ControlVisible(FRMPreferencesPageDDKHelp, 1);
            ControlVisible(FRMPreferencesCmdDDK, 1);
            ControlVisible(FRMPreferencesPageDirectXSDKHelp, 1);
            ControlVisible(FRMPreferencesCmdDirectXSDK, 1);
            ControlVisible(FRMPreferencesPageExtrasLayouts, 1);
            ControlVisible(FRMPreferencesCmdRegs, 1);
            ControlBringToTop(FRMPreferencesTbColors);
            break;
        case 2:
            ControlVisible(FRMPreferencesPageEditor, 0);
            ControlVisible(FRMPreferencesPageFileExtensions, 0);
            ControlVisible(FRMPreferencesTbFileExt, 0);
            ControlVisible(FRMPreferencesPageOther, 0);
            ControlVisible(FRMPreferencesPageFont, 0);
            ControlVisible(FRMPreferencesCmdFontChoose, 0);
            ControlVisible(FRMPreferencesPageAutoSave, 0);
            ControlVisible(FRMPreferencesPageEditor2, 0);
            ControlVisible(FRMPreferencesPageLineNumbering, 0);
            ControlVisible(FRMPreferencesPageBackup, 0);
            ControlVisible(FRMPreferencesTbBackup, 0);
            ControlVisible(FRMPreferencesPageColors, 0);
            ControlVisible(FRMPreferencesTbColors, 0);
            ControlVisible(FRMPreferencesPageAPIHelp, 0);
            ControlVisible(FRMPreferencesCmdWindowsAPI, 0);
            ControlVisible(FRMPreferencesPageSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdMSDN, 0);
            ControlVisible(FRMPreferencesPageCodeMax, 0);
            ControlVisible(FRMPreferencesPageDDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDDK, 0);
            ControlVisible(FRMPreferencesPageDirectXSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDirectXSDK, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts, 0);
            ControlVisible(FRMPreferencesCmdRegs, 0);
            ControlVisible(FRMPreferencesPageFTPManage, 0);
            ControlVisible(FRMPreferencesTbAccounts, 0);
            ControlVisible(FRMPreferencesPageAccountInfos, 0);
            ControlVisible(FRMPreferencesPageTransfersTypes, 0);
            ControlVisible(FRMPreferencesPageCodingHelp, 0);
            ControlVisible(FRMPreferencesPageLanguages, 0);
            ControlVisible(FRMPreferencesTbLanguages, 0);
            ControlVisible(FRMPreferencesLbLanguages, 0);
            ControlVisible(FRMPreferencesTxtLanguageFile, 0);
            ControlVisible(FRMPreferencesTxtLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageFile, 0);
            ControlVisible(FRMPreferencesLbLanguageExtensions, 0);
            ControlVisible(FRMPreferencesLbLanguageDescName, 0);
            ControlVisible(FRMPreferencesLbLanguageDescCopyright, 0);
            ControlVisible(FRMPreferencesLbLanguageDescComment, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts2, 0);
            ControlVisible(FRMPreferencesPageFolders, 1);
            ControlVisible(FRMPreferencesTbROOTDIR, 1);
            ControlVisible(FRMPreferencesTbBINDIR, 1);
            ControlVisible(FRMPreferencesTbINCLUDEDIR, 1);
            ControlVisible(FRMPreferencesTbLIBDIR, 1);
            ControlVisible(FRMPreferencesTbHELPDIR, 1);
            ControlVisible(FRMPreferencesTbPROJECTSDIR, 1);
            ControlVisible(FRMPreferencesPageProjects, 1);
            ControlVisible(FRMPreferencesCmdDebugger, 1);
            ControlVisible(FRMPreferencesTbValidDebugger, 1);
            ControlVisible(FRMPreferencesPageProtoGen, 1);
            ControlVisible(FRMPreferencesCmdGenProg, 1);
            ControlBringToTop(FRMPreferencesTbROOTDIR);
            ControlBringToTop(FRMPreferencesTbBINDIR);
            ControlBringToTop(FRMPreferencesTbINCLUDEDIR);
            ControlBringToTop(FRMPreferencesTbLIBDIR);
            ControlBringToTop(FRMPreferencesTbHELPDIR);
            ControlBringToTop(FRMPreferencesTbPROJECTSDIR);
            ControlBringToTop(FRMPreferencesTbValidDebugger);
            break;
        case 3:
            ControlVisible(FRMPreferencesPageEditor, 0);
            ControlVisible(FRMPreferencesPageFileExtensions, 0);
            ControlVisible(FRMPreferencesTbFileExt, 0);
            ControlVisible(FRMPreferencesPageOther, 0);
            ControlVisible(FRMPreferencesPageFont, 0);
            ControlVisible(FRMPreferencesCmdFontChoose, 0);
            ControlVisible(FRMPreferencesPageAutoSave, 0);
            ControlVisible(FRMPreferencesPageEditor2, 0);
            ControlVisible(FRMPreferencesPageLineNumbering, 0);
            ControlVisible(FRMPreferencesPageBackup, 0);
            ControlVisible(FRMPreferencesTbBackup, 0);
            ControlVisible(FRMPreferencesPageColors, 0);
            ControlVisible(FRMPreferencesTbColors, 0);
            ControlVisible(FRMPreferencesPageAPIHelp, 0);
            ControlVisible(FRMPreferencesCmdWindowsAPI, 0);
            ControlVisible(FRMPreferencesPageSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdMSDN, 0);
            ControlVisible(FRMPreferencesPageCodeMax, 0);
            ControlVisible(FRMPreferencesPageDDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDDK, 0);
            ControlVisible(FRMPreferencesPageDirectXSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDirectXSDK, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts, 0);
            ControlVisible(FRMPreferencesCmdRegs, 0);
            ControlVisible(FRMPreferencesPageFolders, 0);
            ControlVisible(FRMPreferencesTbROOTDIR, 0);
            ControlVisible(FRMPreferencesTbBINDIR, 0);
            ControlVisible(FRMPreferencesTbINCLUDEDIR, 0);
            ControlVisible(FRMPreferencesTbLIBDIR, 0);
            ControlVisible(FRMPreferencesTbHELPDIR, 0);
            ControlVisible(FRMPreferencesTbPROJECTSDIR, 0);
            ControlVisible(FRMPreferencesPageProjects, 0);
            ControlVisible(FRMPreferencesCmdDebugger, 0);
            ControlVisible(FRMPreferencesTbValidDebugger, 0);
            ControlVisible(FRMPreferencesPageProtoGen, 0);
            ControlVisible(FRMPreferencesCmdGenProg, 0);
            ControlVisible(FRMPreferencesPageCodingHelp, 0);
            ControlVisible(FRMPreferencesPageLanguages, 0);
            ControlVisible(FRMPreferencesTbLanguages, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts2, 0);
            ControlVisible(FRMPreferencesPageFTPManage, 1);
            ControlVisible(FRMPreferencesTbAccounts, 1);
            ControlVisible(FRMPreferencesPageAccountInfos, 1);
            ControlVisible(FRMPreferencesPageTransfersTypes, 1);
            ControlBringToTop(FRMPreferencesTbAccounts);
            break;
        case 4:
            ControlVisible(FRMPreferencesPageEditor, 0);
            ControlVisible(FRMPreferencesPageFileExtensions, 0);
            ControlVisible(FRMPreferencesTbFileExt, 0);
            ControlVisible(FRMPreferencesPageOther, 0);
            ControlVisible(FRMPreferencesPageFont, 0);
            ControlVisible(FRMPreferencesCmdFontChoose, 0);
            ControlVisible(FRMPreferencesPageAutoSave, 0);
            ControlVisible(FRMPreferencesPageEditor2, 0);
            ControlVisible(FRMPreferencesPageLineNumbering, 0);
            ControlVisible(FRMPreferencesPageBackup, 0);
            ControlVisible(FRMPreferencesTbBackup, 0);
            ControlVisible(FRMPreferencesPageColors, 0);
            ControlVisible(FRMPreferencesTbColors, 0);
            ControlVisible(FRMPreferencesPageAPIHelp, 0);
            ControlVisible(FRMPreferencesCmdWindowsAPI, 0);
            ControlVisible(FRMPreferencesPageSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdMSDN, 0);
            ControlVisible(FRMPreferencesPageCodeMax, 0);
            ControlVisible(FRMPreferencesPageDDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDDK, 0);
            ControlVisible(FRMPreferencesPageDirectXSDKHelp, 0);
            ControlVisible(FRMPreferencesCmdDirectXSDK, 0);
            ControlVisible(FRMPreferencesPageExtrasLayouts, 0);
            ControlVisible(FRMPreferencesCmdRegs, 0);
            ControlVisible(FRMPreferencesPageFolders, 0);
            ControlVisible(FRMPreferencesTbROOTDIR, 0);
            ControlVisible(FRMPreferencesTbBINDIR, 0);
            ControlVisible(FRMPreferencesTbINCLUDEDIR, 0);
            ControlVisible(FRMPreferencesTbLIBDIR, 0);
            ControlVisible(FRMPreferencesTbHELPDIR, 0);
            ControlVisible(FRMPreferencesTbPROJECTSDIR, 0);
            ControlVisible(FRMPreferencesPageProjects, 0);
            ControlVisible(FRMPreferencesCmdDebugger, 0);
            ControlVisible(FRMPreferencesTbValidDebugger, 0);
            ControlVisible(FRMPreferencesPageProtoGen, 0);
            ControlVisible(FRMPreferencesCmdGenProg, 0);
            ControlVisible(FRMPreferencesPageFTPManage, 0);
            ControlVisible(FRMPreferencesTbAccounts, 0);
            ControlVisible(FRMPreferencesPageAccountInfos, 0);
            ControlVisible(FRMPreferencesPageTransfersTypes, 0);
            ControlVisible(FRMPreferencesPageCodingHelp, 1);
            ControlVisible(FRMPreferencesPageLanguages, 1);
            ControlVisible(FRMPreferencesTbLanguages, 1);
            ControlVisible(FRMPreferencesLbLanguages, 1);
            ControlVisible(FRMPreferencesTxtLanguageFile, 1);
            ControlVisible(FRMPreferencesTxtLanguageExtensions, 1);
            ControlVisible(FRMPreferencesLbLanguageFile, 1);
            ControlVisible(FRMPreferencesLbLanguageExtensions, 1);
            ControlVisible(FRMPreferencesLbLanguageDescName, 1);
            ControlVisible(FRMPreferencesLbLanguageDescCopyright, 1);
            ControlVisible(FRMPreferencesLbLanguageDescComment, 1);
            ControlVisible(FRMPreferencesPageExtrasLayouts2, 1);
            ControlBringToTop(FRMPreferencesTbLanguages);
    }
}

// -----------------------------------------------------------------------
// Delete an account in ftpaccounts ini file
void DeleteAccountFromIni(CStr AccountToDelete)
{
    int i = 0;

    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("FTPAccounts", "FTPAccount" + (CStr) StringNumberComplement(i, 3).Get_String(), FtpAccountsIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        if(_strcmpi(AccountToDelete.Get_String(), FRMPreferencesRetVal.Get_String()) == 0)
        {
            IniDeleteKey("FTPAccounts", "FTPAccount" + (CStr) StringNumberComplement(i, 3).Get_String(), FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPIP", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPAnon", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPUserName", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPUserPass", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPSavePass ", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPPath", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPPort", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPUseProxy", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPTransfersType", FtpAccountsIniFile);
            IniDeleteKey(AccountToDelete, "FTPPassive", FtpAccountsIniFile);
            break;
        }
    }
}

// -----------------------------------------------------------------------
// Read skins definitions
void Fillskins(void)
{
    int i = 0;
    CStr SkinToAdd;
    int SelectedIdx = 0;
    
    PrgSkinArray.Erase();
    PrfCurrentSkin = IniReadKey("BuildSkins", "CurrentSkin", SkinsIniFile);
    PrfCurrentSkin = ChangeRelativePaths(PrfCurrentSkin);
    for(i = 0; i <= 999; i++)
    {
        SkinToAdd = IniReadKey("BuildSkins", "Skin" + (CStr) StringNumberComplement(i, 3).Get_String(), SkinsIniFile);
        if(SkinToAdd.Len() == 0) break;
        SkinToAdd = ChangeRelativePaths(SkinToAdd);
        if(_strcmpi(SkinToAdd.Get_String(), PrfCurrentSkin.Get_String()) == 0) SelectedIdx = i;
        PrgSkinArray.Add(SkinToAdd.Get_String());
        SkinToAdd = IniReadKey("SKINFOS", "Title", SkinToAdd);
        ComboBoxAddItem(FRMPreferencesCbSkin, SkinToAdd, -1);
    }
    ComboBoxSetIndex(FRMPreferencesCbSkin, SelectedIdx);
}

// -----------------------------------------------------------------------
// Read skins datas
void FillCurrentSkin(void)
{
    int i = 0;
    int j = 0;
    int k = 0;
    int ctId = 0;
    int CurrentRadio = 0;
    int FirstRadio = 0;
    int *ElementArray = 0;
    HWND ElementLabel = 0;
    CStr Skinelement;
    HWND ElementhWnd = 0;
    HWND ElementFrame = 0;
    CStr ElementName;
    CStr ElementCoords;
    CStr ElementSelected;
    CStr BufString;

    PrgSkinControls.Erase();
    PrgSkinControlsDest.Erase();
    PrgSkinLabels.Erase();
    SkinListViews.Erase();
    ctId = 22;               // Minimum ID
    for(i = 0; i <= 999; i++)
    {
        Skinelement = IniReadKey("TEMPHEADER", "Opt" + (CStr) StringNumberComplement(i, 3).Get_String(), PrfCurrentSkin);
        if(Skinelement.Len() == 0) break;
        BufString = Skinelement.Left(5).Upper_Case();
        if(BufString == "COMBO")
        {
            ElementName = IniReadKey(Skinelement, "Name", PrfCurrentSkin);
            ElementCoords = IniReadKey(Skinelement, "NameDat", PrfCurrentSkin);
            if(ElementCoords.Len() != 0)
            {
                ElementArray = StringSplit(ElementCoords, "|");
                ElementLabel = CreateLabel(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ElementName, ctId, 0, 0, 0);
                StringReleaseSplit(ElementArray);
                PrgSkinLabels.Add(ElementLabel);
                ctId++;
                ElementCoords = IniReadKey(Skinelement, "ComboDat", PrfCurrentSkin);
                if(ElementCoords.Len() != 0)
                {
                    ElementArray = StringSplit(ElementCoords, "|");
                    ElementhWnd = CreateComboBox(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, "", ctId, 0, CBS_DROPDOWNLIST | WS_TABSTOP);
                    StringReleaseSplit(ElementArray);
                    ctId++;
                    PrgSkinControlsDest.Add(Skinelement.Get_String());
                    PrgSkinControls.Add(ElementhWnd);
                    for(j = 0; j <= 999; j++)
                    {
                        ElementName = IniReadKey(Skinelement, "Resp" + (CStr) StringNumberComplement(j, 3).Get_String(), PrfCurrentSkin);
                        if(ElementName.Len() == 0) break;
                        ComboBoxAddItem(ElementhWnd, ElementName, -1);
                    }
                    ElementSelected = IniReadKey("CURRENT", Skinelement, PrfCurrentSkin);
                    if(ElementSelected.Len() == 0) ElementSelected = "0";
                    ComboBoxSetIndex(ElementhWnd, ElementSelected.Get_Int());
                }
            }
        }
        else if(BufString == "RADIO")
        {
            ElementName = IniReadKey(Skinelement, "Name", PrfCurrentSkin);
            ElementCoords = IniReadKey(Skinelement, "NameDat", PrfCurrentSkin);
            if(ElementCoords.Len() != 0)
            {
                ElementArray = StringSplit(ElementCoords, "|");
                ElementFrame = CreateFrame(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ElementName, 0, 0, 0);
                StringReleaseSplit(ElementArray);
                PrgSkinLabels.Add(ElementFrame);
                ctId++;
                FirstRadio = WS_GROUP;
                for(j = 0; j <= 999; j++)
                {
                    ElementName = IniReadKey(Skinelement, "Resp" + (CStr) StringNumberComplement(j, 3).Get_String(), PrfCurrentSkin);
                    if(ElementName.Len() == 0) break;
                    ElementCoords = IniReadKey(Skinelement, "Resp" + (CStr) StringNumberComplement(j, 3).Get_String() + (CStr) "Dat", PrfCurrentSkin);
                    if(ElementCoords.Len() != 0)
                    {
                        ElementArray = StringSplit(ElementCoords, "|");
                        ElementhWnd = CreateRadioButton(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), ElementFrame, ElementName, ctId, 0, WS_TABSTOP | FirstRadio);
                        StringReleaseSplit(ElementArray);
                        BufString = Skinelement + (CStr) j;
                        PrgSkinControlsDest.Add(BufString.Get_String());
                        PrgSkinControls.Add(ElementhWnd);
                        ctId++;
                        ElementSelected = IniReadKey("CURRENT", Skinelement, PrfCurrentSkin);
                        if(ElementSelected.Len() == 0) ElementSelected = "0";
                        CurrentRadio = ElementSelected.Get_Int();
                        if((int) CurrentRadio == j) RadioButtonSetState(ElementhWnd, 1);
                        FirstRadio = 0;
                    }
                }
            }
        }
        else if(BufString == "CHECK")
        {
            ElementName = IniReadKey(Skinelement, "Name", PrfCurrentSkin);
            ElementCoords = IniReadKey(Skinelement, "NameDat", PrfCurrentSkin);
            if(ElementCoords.Len() != 0)
            {
                ElementArray = StringSplit(ElementCoords, "|");
                ElementhWnd = CreateCheckBox(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ElementName, ctId, 0, WS_TABSTOP, 0);
                StringReleaseSplit(ElementArray);
                ctId++;
                PrgSkinControlsDest.Add(Skinelement.Get_String());
                PrgSkinControls.Add(ElementhWnd);
                ElementSelected = IniReadKey("CURRENT", Skinelement, PrfCurrentSkin);
                if(ElementSelected.Len() == 0) ElementSelected = "0";
                CheckBoxSetState(ElementhWnd, ElementSelected.Get_Int());
            }
        }
        else if(BufString == "TEXTB")
        {
            ElementName = IniReadKey(Skinelement, "Name", PrfCurrentSkin);
            ElementCoords = IniReadKey(Skinelement, "NameDat", PrfCurrentSkin);
            if(ElementCoords.Len() != 0)
            {
                ElementArray = StringSplit(ElementCoords, "|");
                ElementLabel = CreateLabel(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ElementName, ctId, 0, 0, 0);
                StringReleaseSplit(ElementArray);
                PrgSkinLabels.Add(ElementLabel);
                ctId++;
                ElementCoords = IniReadKey(Skinelement, "TextDat", PrfCurrentSkin);
                if(ElementCoords.Len() != 0)
                {
                    ElementArray = StringSplit(ElementCoords, "|");
                    ElementhWnd = CreateTextBox(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, "", ctId, 0, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_STATICEDGE);
                    StringReleaseSplit(ElementArray);
                    ctId++;
                    PrgSkinControlsDest.Add(Skinelement.Get_String());
                    PrgSkinControls.Add(ElementhWnd);
                    ControlSetText(ElementhWnd, IniReadKey("CURRENT", Skinelement, PrfCurrentSkin));
                }
            }
        }
        else if(BufString == "LISTC")
        {
            ElementName = IniReadKey(Skinelement, "Name", PrfCurrentSkin);
            ElementCoords = IniReadKey(Skinelement, "NameDat", PrfCurrentSkin);
            if(ElementCoords.Len() != 0)
            {
                ElementArray = StringSplit(ElementCoords, "|");
                ElementLabel = CreateLabel(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ElementName, ctId, 0, 0, 0);
                StringReleaseSplit(ElementArray);
                PrgSkinLabels.Add(ElementLabel);
                ctId++;
                ElementCoords = IniReadKey(Skinelement, "ListDat", PrfCurrentSkin);
                if(ElementCoords.Len() != 0)
                {
                    ElementArray = StringSplit(ElementCoords, "|");
                    ElementhWnd = CreateListView(StringGetSplitElement(ElementCoords, ElementArray, 0).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 1).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int(), StringGetSplitElement(ElementCoords, ElementArray, 3).Get_Int(), FRMPreferencesPageProjects, ctId, 0, PropStepListViewProc, LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES | LVS_EX_LABELTIP, LVS_REPORT | LVS_SINGLESEL | LVS_NOCOLUMNHEADER | WS_TABSTOP, WS_EX_STATICEDGE);
                    ListViewAddCol(ElementhWnd, "", StringGetSplitElement(ElementCoords, ElementArray, 2).Get_Int() - 23, 0);
                    StringReleaseSplit(ElementArray);
                    ctId++;
                    SkinListViews.Add(ElementhWnd);
                    PrgSkinControlsDest.Add(Skinelement.Get_String());
                    PrgSkinControls.Add(ElementhWnd);
                    for(k = 0; k <= 999; k++)
                    {
                        ElementName = IniReadKey(Skinelement, "Resp" + (CStr) StringNumberComplement(k, 3).Get_String(), PrfCurrentSkin);
                        if(ElementName.Len() == 0) break;
                        ListViewAddItem(ElementhWnd, ElementName, k, -1);
                        ElementSelected = IniReadKey("CURRENT", Skinelement + (CStr) StringNumberComplement(k, 3).Get_String(), PrfCurrentSkin);
                        if(ElementSelected.Len() == 0) ElementSelected = "0";
                        ListViewSetItemCheckbox(ElementhWnd, k, ElementSelected.Get_Int());
                    }
                }
            }
        }
    }
}

// -----------------------------------------------------------------------
// Project building Frame hook proc
LRESULT CALLBACK FRMPreferencesFrameBuilding(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CStr TempCurrentSkin;
    int i = 0;

    switch(uMsg)
    {
        case WM_COMMAND:
            if((HWND) lParam == FRMPreferencesCbSkin)
            {
                if(ControlGetNotifiedCommand(wParam) == CBN_SELCHANGE)
                {
                    TempCurrentSkin = PrgSkinArray.Get(ComboBoxGetIndex(FRMPreferencesCbSkin))->Content;
                    if(_strcmpi(TempCurrentSkin.Get_String(), PrfCurrentSkin.Get_String()) != 0)
                    {
                        ClearSkincontrols();
                        ControlRefresh(FRMPreferencesPageProjects);
                        PrfCurrentSkin = TempCurrentSkin;
                        FillCurrentSkin();
                    }
                    return(0);
                }
            }
            break;
        case WM_NOTIFY:
            if(ControlGetNotifiedhWnd(lParam) == FRMPreferencesStepListView)
            {
                switch(ControlGetNotifiedMsg(lParam))
                {
                    case NM_DBLCLK:
                        ListViewCheckBoxItemDoubleClick(FRMPreferencesStepListView);
                        return(0);
                }
            }
            else
            {
                switch(ControlGetNotifiedMsg(lParam))
                {
                    case NM_DBLCLK:
                        for(i = 0; i < SkinListViews.Amount(); i++)
                        {
                            if(SkinListViews.Get(i)->Content != 0)
                            {
                                if(SkinListViews.Get(i)->Content == ControlGetNotifiedhWnd(lParam))
                                {
                                    ListViewCheckBoxItemDoubleClick(SkinListViews.Get(i)->Content);
                                    return(0);
                                }
                            }
                        }
                }
            }
            break;
        case WM_ERASEBKGND:
            GDIDrawHorzSep(hWnd, 2, 129, 238);
            return(0);
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Clear skin screen
void ClearSkincontrols(void)
{
    int i = 0;

    for(i = 0; i < PrgSkinLabels.Amount(); i++)
    {
        DestroyWindow(PrgSkinLabels.Get(i)->Content);
    }
    for(i = 0; i < PrgSkinControls.Amount(); i++)
    {
        DestroyWindow(PrgSkinControls.Get(i)->Content);
    }
}

// -----------------------------------------------------------------------
// Fill the default language combo
void FillDefLanguage(void)
{
    int AsmPos = 0;
    CStr OldDefault;
    int i = 0;

    OldDefault = IniReadKey("RefLanguages", "DefLang", LanguagesIniFile);
    ComboBoxReset(FRMPreferencesCbDefLang);
    ComboBoxAddItem(FRMPreferencesCbDefLang, "(None)", -1);
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("RefLanguages", "Lang" + (CStr) StringNumberComplement(i, 3).Get_String(), LanguagesIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        FRMPreferencesRetVal = ChangeRelativePaths(FRMPreferencesRetVal);
        FRMPreferencesRetVal = IniReadKey("LangSpec", "LangName", FRMPreferencesRetVal);
        if(FRMPreferencesRetVal.Len() != 0)
        {
            if(OldDefault.Len() != 0)
            {
                // Retrieve index of selected language
                if(_strcmpi(FRMPreferencesRetVal.Get_String(), OldDefault.Get_String()) == 0) AsmPos = i + 1;
            }
            ComboBoxAddItem(FRMPreferencesCbDefLang, FRMPreferencesRetVal, -1);
        }
    }
    ComboBoxSetIndex(FRMPreferencesCbDefLang, AsmPos);
}

// -----------------------------------------------------------------------
// Fill the languages list
void FillLanguagesList(void)
{
    int AsmPos = 0;
    CStr OldDefault;
    int i = 0;

    ListBoxReset(FRMPreferencesLbLanguages);
    for(i = 0; i <= 999; i++)
    {
        FRMPreferencesRetVal = IniReadKey("RefLanguages", "Lang" + (CStr) StringNumberComplement(i, 3).Get_String(), LanguagesIniFile);
        if(FRMPreferencesRetVal.Len() == 0) break;
        /* Just retrieve the name */
        FRMPreferencesRetVal = ChangeRelativePaths(FRMPreferencesRetVal);
        FRMPreferencesRetVal = RemoveRelativePaths(FRMPreferencesRetVal);
        FRMPreferencesRetVal = FileRemoveExtension(FRMPreferencesRetVal);
        FRMPreferencesRetVal = FRMPreferencesRetVal + (CStr) " (" + IniReadKey("RefLanguages", "Ext" + (CStr) StringNumberComplement(i, 3).Get_String(), LanguagesIniFile) + (CStr) ")";
        ListBoxAddItem(FRMPreferencesLbLanguages, FRMPreferencesRetVal, -1);
    }
    ListBoxSetIndex(FRMPreferencesLbLanguages, 0);
    Dispatch_LanguageName(0);
}

// -----------------------------------------------------------------------
// Select debugger
void GetDebugger(HWND hWnd)
{
    CStr LdFile;
    CStr OpFilters;

    OpFilters = "Exe files (*.exe;*.com)|*.exe;*.com";
    LdFile = ComDlgGetOpenFileName(FRMPreferenceshwnd, OpFilters, "", 0, CurrentDir);
    if(LdFile.Len() == 0) return;
    LdFile = ChangeAbsolutePaths(LdFile);
    // Save the old entry into the combo
    //ComboBoxSaveInIniFile(hWnd, LdFile, "ExtDebuggers", MainIniFile);
    //AddNewDebugger(hWnd, LdFile);
    ControlSetText(hWnd, LdFile);
}

// -----------------------------------------------------------------------
// Hack here coz listview control sucks badly
LRESULT CALLBACK PropStepListViewProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_SETFOCUS:
            ControlBringToTop(hWnd);
            ListViewSetItemFocus(hWnd, ListViewGetFirstFocusItem(hWnd));
            return(1);
    }
    return(CallWindowProc((WNDPROC) GetWindowLong(hWnd, GWL_USERDATA), hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Add the new external debugger entry
void AddNewDebugger(HWND hCombo, CStr Debugger)
{
    int i;
    int Found = FALSE;

    for(i = 0; i < ComboBoxCount(hCombo); i++)
    {
        if(_strcmpi(ComboBoxGetItem(hCombo, i).Get_String(), Debugger.Get_String()) == 0)
        {
            Found = TRUE;
            break;
        }
    }
    if(!Found) ComboBoxAddItem(hCombo, Debugger, -1);
}

// -----------------------------------------------------------------------
// Construct a languages's filename from the textbox
CStr Get_Store_LanguageName(void)
{
    CStr Name;

    if(ControlGetText(FRMPreferencesTxtLanguageFile).Len() != 0)
    {
        Name = ControlGetText(FRMPreferencesTxtLanguageFile);
        if(StringIsLabel(Name, TRUE))
        {
            return(Name);
        }
    }
    return "";
}

// -----------------------------------------------------------------------
// Construct a languages's extensions from the textbox
CStr Get_Store_LanguageExtensions(void)
{
    CStr Extensions;

    if(ControlGetText(FRMPreferencesTxtLanguageExtensions).Len() != 0)
    {
        Extensions = ControlGetText(FRMPreferencesTxtLanguageExtensions);
        if(StringIsLabel(Extensions, TRUE))
        {
            return(Extensions);
        }
    }
    return "";
}

// -----------------------------------------------------------------------
// Search a language name inside the listbox
int Is_LanguagePresent(CStr Name)
{
    CStr Entry;
    CStr Lang_Name;
    int Start_Name;
    int i;

    for(i = 0; i < ListBoxCount(FRMPreferencesLbLanguages); i++)
    {
        Entry = ListBoxGetItem(FRMPreferencesLbLanguages, i);
        Start_Name = Entry.In_Str(1, "(");
        Lang_Name = Entry.Left(Start_Name - 2);
        if(Name == Lang_Name)
        {
            return 1;
        }
    }
    return 0;
}

// -----------------------------------------------------------------------
// Construct a language's filename from the list
CStr Get_LanguageFileName(int Idx)
{
    CStr Entry;
    CStr Lang_Name;
    int Start_Name;

    Entry = ListBoxGetItem(FRMPreferencesLbLanguages, Idx);
    Start_Name = Entry.In_Str(1, "(");
    if(Start_Name > 2)
    {
        Lang_Name = Entry.Left(Start_Name - 2);
        if(StringIsLabel(Lang_Name, TRUE))
        {
            Lang_Name = "[LANGUAGESDIR]\\" + Lang_Name + (CStr) ".mln";
        }
        else
        {
            Lang_Name = "";
        }
    }
    return Lang_Name;
}

// -----------------------------------------------------------------------
// Construct a language's extensions from the list
CStr Get_LanguageExtensions(int Idx)
{
    CStr Entry;
    CStr Lang_Name;
    int Start_Name;

    Entry = ListBoxGetItem(FRMPreferencesLbLanguages, Idx);
    Start_Name = Entry.In_Str(1, "(");
    if(Start_Name > 2)
    {
        Lang_Name = Entry.Left(Start_Name - 2);
        Lang_Name = Entry.Mid(Start_Name + 1, Entry.Len() - 1 - Start_Name);
        if(!StringIsLabel(Lang_Name, TRUE))
        {
            Lang_Name = "";
        }
    }
    return Lang_Name;
}

// -----------------------------------------------------------------------
// Display the selected language in the 2 text boxes
void Dispatch_LanguageName(int Idx)
{
    CStr Entry;
    CStr Lang_Name;
    int Start_Name;

    Entry = ListBoxGetItem(FRMPreferencesLbLanguages, Idx);
    Start_Name = Entry.In_Str(1, "(");
    if(Start_Name > 2)
    {
        // Display the content in the textboxes
        Lang_Name = Entry.Left(Start_Name - 2);
        ControlSetText(FRMPreferencesTxtLanguageFile, Lang_Name);
        ControlSetText(FRMPreferencesTxtLanguageExtensions, Entry.Mid(Start_Name + 1, Entry.Len() - 1 - Start_Name));

        Lang_Name = "[LANGUAGESDIR]\\" + Lang_Name + (CStr) ".mln";
        Lang_Name = ChangeRelativePaths(Lang_Name);
        if(FileExist(Lang_Name))
        {
            ControlSetText(FRMPreferencesLbLanguageDescName, "Name: " + IniReadKey("LangSpec", "LangName", Lang_Name));
            ControlSetText(FRMPreferencesLbLanguageDescCopyright, "Author: " + IniReadKey("LangSpec", "LangCopyright", Lang_Name));
            ControlSetText(FRMPreferencesLbLanguageDescComment, "Comment:\r\n" + IniReadKey("LangSpec", "LangComment", Lang_Name));
        }
        else
        {
            ControlSetText(FRMPreferencesLbLanguageDescName, "Name: <unknown>");
            ControlSetText(FRMPreferencesLbLanguageDescCopyright, "Author: <unknown>");
            ControlSetText(FRMPreferencesLbLanguageDescComment, "Comment:\r\n<unknown>");
        }
    }
    else
    {
        ControlSetText(FRMPreferencesTxtLanguageFile, "");
        ControlSetText(FRMPreferencesTxtLanguageExtensions, "");
        ControlSetText(FRMPreferencesLbLanguageDescName, "Name: <unknown>");
        ControlSetText(FRMPreferencesLbLanguageDescCopyright, "Author: <unknown>");
        ControlSetText(FRMPreferencesLbLanguageDescComment, "Comment:\r\n<unknown>");
    }
}

// -----------------------------------------------------------------------
// Save the language index file
int Save_Language_Idx(HWND hwnd)
{
    int i;
    CStr Name;
    CStr Extensions;

    /* Check the validity of the entries first */
    for(i = 0; i < ListBoxCount(FRMPreferencesLbLanguages); i++)
    {
        Name = Get_LanguageFileName(i);
        if(!Name.Len())
        {
            MiscMsgBox(hwnd, "Invalid language name.", MB_ERROR, Requesters);
            SysTabSetCurrentItem(FRMPreferencesSysTab, MAX_TABS);
            return 0;
        }
        Extensions = Get_LanguageExtensions(i);
        if(!Extensions.Len())
        {
            MiscMsgBox(hwnd, "Invalid language extensions.", MB_ERROR, Requesters);
            SysTabSetCurrentItem(FRMPreferencesSysTab, MAX_TABS);
            return 0;
        }
    }

    IniWriteSection("RefLanguages", "", LanguagesIniFile);
    for(i = 0; i < ListBoxCount(FRMPreferencesLbLanguages); i++)
    {
        Name = Get_LanguageFileName(i);
        Extensions = Get_LanguageExtensions(i);
        IniWriteKey("RefLanguages", "Lang" + (CStr) StringNumberComplement(i, 3).Get_String(), Name, LanguagesIniFile);
        IniWriteKey("RefLanguages", "Ext" + (CStr) StringNumberComplement(i, 3).Get_String(), Extensions, LanguagesIniFile);
    }
    Update_All_Languages();
    RefreshNewMenu();
    return 1;
}
