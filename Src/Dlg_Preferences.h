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
// Dlg_Preferences.h: declaration of used variables / structures for Dlg_Properties.cpp
// -----------------------------------------------------------------------

#ifndef _DLG_PREFERENCES_H_
#define _DLG_PREFERENCES_H_

// -----------------------------------------------------------------------
// Variables
extern HWND FRMPreferencesSysTab;
extern HWND FRMPreferencesCmdOk;
extern HWND FRMPreferencesCmdCancel;
extern HWND FRMPreferenceshwnd;

// Other variables
extern CStr FRMPreferencesRetVal;
extern HFONT LblFont;

// Profiles variables
extern COLORREF Prof_BackColor;
extern COLORREF Prof_NormText;
extern COLORREF Prof_HighText;
extern COLORREF Prof_MarginColor;
extern COLORREF Prof_LinesColor;
extern COLORREF Prof_NumbersColorValue;
extern COLORREF Prof_StringsColorValue;
extern COLORREF Prof_CommentsColorValue;
// Scope keywords
extern COLORREF Prof_KeyWordsColorValue;
extern COLORREF Prof_APIHighColor;
// FRMPreferencesColKeywords
extern COLORREF Prof_ColorAValue;
// FRMPreferencesColSeparators
extern COLORREF Prof_ColorBValue;
// FRMPreferencesColDirectives
extern COLORREF Prof_ColorCValue;
// FRMPreferencesColRegisters
extern COLORREF Prof_ColorDValue;
// FRMPreferencesColExtraFunctions
extern COLORREF Prof_ColorEValue;
// FRMPreferencesColExtraHighLight1
extern COLORREF Prof_ColorFValue;
// FRMPreferencesColExtraHighLight2
extern COLORREF Prof_ColorGValue;
// FRMPreferencesColExtraHighLight3
extern COLORREF Prof_ColorHValue;

extern int Prof_ItalicComment;

extern int FRMPreferencesFirstTab;

extern CM_RANGE LineRange;
extern CStr NewAccountName;
extern int FRMPreferencesInFtpCreation;

extern CStr PrefsGenProg;
extern CStr PrefsGenCmd;
extern CStr PrefsGenDest;

extern CStr PrfCurrentSkin;
extern CList <char *> PrgSkinArray;
extern CList <HWND> PrgSkinLabels;
extern CList <HWND> PrgSkinControls;
extern CList <char *> PrgSkinControlsDest;
extern CList <HWND> SkinListViews;

// -----------------------------------------------------------------------
// Functions declarations
void DisplayPreferences(int Tab);
int CALLBACK FRMPreferencesProc(HWND hWndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
void CreatePreferencesPage1(HWND hParent);
void CreatePreferencesPage2(HWND hParent);
void CreatePreferencesPage3(HWND hParent);
void CreatePreferencesPage4(HWND hParent);
void CreatePreferencesPage5(HWND hParent);
void FillProfil(void);
void FillPreferences(void);
void SaveFont(void);
void SavePrefs(void);
void SetBackupEn(void);
void SetFontView(void);
void FRMPreferencesSetColor(HWND hwnd);
void FRMPreferencesInitCodeMax(HWND hwnd);
void BuildPreview(HWND hwnd);
void GetHelpFile(HWND hwnd);
void GetGenProtoProg(void);
void FRMPreferencesSelectFont(void);
void FRMPreferencesChooseROOTDIR(HWND hwnd);
void LoadColorsProfile(CStr ProfileName);
int SaveColorsProfile(CStr ProfileName);
void SetLines(HWND hWnd);
int FRMPreferencesGetCurrentLineNumber(HWND hwnd);
void FRMPreferencesSetItalicComments(HWND hwnd, int Italic);
void FRMPreferencesSetCodeMaxColors(HWND hwnd);
void FRMPreferencesSelectBakDir(void);
void FRMPreferencesConfineCaret(void);
void RefreshChilds(void);
int CALLBACK EnumRefreshChilds(HWND hWnd, int lParam);
void BuildFTP(HWND hComboBox);
void FillFTPProps(void);
void ResetFTPProps(void);
void SetAnonymousState(int DontFocus);
void SaveFTPProps(void);
void FRMPreferencesChangeCurrentTab(void);
void DeleteAccountFromIni(CStr AccountToDelete);
void Fillskins(void);
void FillCurrentSkin(void);
void ClearSkincontrols(void);
void FillDefLanguage(void);
void FillLanguagesList(void);
void GetDebugger(HWND hwnd);

#endif
