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
// Globals.cpp: declarations of global variables
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
// Includes
#include "Classes/WALib.h"
#include "Globals.h"

// -----------------------------------------------------------------------
// Variables
HWND CurrentForm;
CStr CurrentLanguage;
int NbForms;
CList <char *> RegisteredExts;
CStr CurrentDir;
CStr NotifiedCurrentdir;
int DirChangedNotify;
CStr LanguageToOpen;
CStr FileToOpen;
CStr FileUnderCursor;
int LoadResultGlob;
CStr PassValueSnippet;
CStr PassValueTemplate;

CStr MSDNDir;
CStr MSDNWord;

CStr WorkSpaceFileName;
int WorkSpaceNumber;

CStr LastLoadDir;
CStr LastLoadAsDBDir;
CStr LastIncludeDir;
CStr LastIncludeDBDir;
CStr LastWorkSpaceDir;
CStr LastSaveDir;
CStr LastConvertBlockDir;
CStr LastSaveBlockDir;
CStr LastExeDir;
CStr LastUserLoadDir;
CStr LastUserSaveDir;
CStr LastAddInDir;

// -----------------------------------------------------------------------
// Last resources dirs
CStr LastIconsDir;
CStr LastCursorsDir;
CStr LastBitmapsDir;
CStr LastStringsDir;
CStr LastAcceleratorsDir;
CStr LastMenusDir;
CStr LastDialogsDir;
CStr LastRawsDir;

CList <char *> Recents;
CList <char *> RecentsPrj;

CStr TextToOp;
CStr TextToOpEnd;

int FoundOpened;
HWND FoundOpenedhWnd;
CStr SearchFileName;
//char *TabHex[16 + 1];
char *TabRc[16 + 1];
char *TabRcComma[16 + 1];
char *TabRcCommaEnd[16 + 1];
int TabConvHexCoher[23 + 1];
CStr TabLangRc[87 + 1];
char *TabAccelerators[84 + 1];

// -----------------------------------------------------------------------
// Startup variables
int AppVersion;
int AppRevMaj;
int AppRevMin;
CStr AppPath;
CStr VersionString;
CStr AppTitle;
CStr Requesters;
HINSTANCE ApphInstance;
CStr AppCredits;
CStr PassedFile;
HANDLE BroadCastMutex;
UINT BroadCastMessage;
int AddOnMessage;

CList <char *> SnipArray;
CList <char *> TemplatesArray;
CList <char *> LUAArray;
CList <char *> RunProgArray;
CList <char *> FavoritesArray;
CList <LPFILTER_ENTRY> FiltersArray;
CList <LPFILTER_ENTRY> FiltersArrayInclude;
int OldCursor;

// -----------------------------------------------------------------------
// Public directories
// 0=ROOTDIR
// 1=BINDIR
// 2=INCLUDEDIR
// 3=LIBDIR
// 4=HELPDIR
// 5=MAINDIR
// 6=WINDIR
// 7=WINSYSDIR
// 8=TEMPDIR
// 9=TEMPLATESDIR
// 10=PROJECTSDIR
// 11=MAINHELPDIR
// 12=SNIPPETSDIR
// 13=DATABASESDIR
// 14=SKINSDIR
// 15=LANGUAGESDIR
// 16=DOWNLOADSDIR
// 17=ADDINSDIR
// 18=CONFIGDIR
// 19=MENUSDIR
// 20=WIZARDSDIR
// 21=FILTERSDIR
// 22=EXTRACODEDIR
// 23=LANGSCRIPTSDIR
// 24=TOOLSDIR
// 25=SCRIPTSDIR
// 26=MACROSDIR
char *Dirs[DIR_MAX + 1];
char *DirsRepl[DIR_MAX + 1];

// -----------------------------------------------------------------------
// CodeMax preferences
int ShowStatusbar;
int ShowProjetDockWin;
int ShowWindowsDockWin;
int ShowOutputDockWin;
int ShowDebugDockWin;
int ShowRegistersDockWin;
int LeftM;
int White;
int ShowH;
int SyntaxH;
int OutputDates;
int IndentScope;
int EnDragDrop;
int Remember;
int LineTTip;
int APITTip;
int Smooth;
int CursorFollow;
int AcceptFiles;
int ItalicFont;
int Wrap;
int AutoSaveDelay;
int VerboseSave;
int AutoSave;
int AutoExpand;
int CreateBak;
int DecorateBak;
int HorizSplit;
int DetectChange;
int AutoCorrectKey;
int MaxRecent;
int MaxRecentPrj;
int LnStyle;
int LnStart;
int Tabulations;
CStr CurFontName;
int CurFontSize;
int CurFontBold;
HFONT CurFontHandle;
int AutoMaximizeChilds;
int AutoClearOut;
COLORREF CurBackColor;
COLORREF CurNormTextColor;
COLORREF CurHighTextColor;
COLORREF CurMarginColor;
COLORREF CurLineColor;
int UseTVToolTips;
int UseWinRecent;
int FirstStart;

// -----------------------------------------------------------------------
// PSApi imports
HMODULE PSApiDll;
BOOL (__stdcall *Ptr_GetWsChanges)(HANDLE, PPSAPI_WS_WATCH_INFORMATION, DWORD);
BOOL (__stdcall *Ptr_InitializeProcessForWsWatch)(HANDLE);

// -----------------------------------------------------------------------
// User commands variables
int UserArgs;
CStr CommandToEx;
int ArgRequired;
CStr EnteredArg;

COLORREF LangNumbersColor;
COLORREF LangStringsColor;
COLORREF LangCommentsColor;
COLORREF LangKeyWordsColor;
COLORREF LangColorAColor;
COLORREF LangColorBColor;
COLORREF LangColorCColor;
COLORREF LangColorDColor;
COLORREF LangColorEColor;
COLORREF LangColorFColor;
COLORREF LangColorGColor;
COLORREF LangColorHColor;
COLORREF APIColor;

int NbrCmds;
CList <HWND> MainMenuH;
CList <char *> MenusCmds;
CList <char *> MenusCmdsLbl;
CList <char *> MenusCmdsComments;
CList <int> MenusCmdsHelp;

// -----------------------------------------------------------------------
// Richtextbox emulation variables
CStr EmulTxtToRep;

// -----------------------------------------------------------------------
// Search variables
// Search processed or not ?
int OkSearch;
CStr LastSearch;
CStr LastWild;
int LastSearchFiles;
int LastSearchLines;
int ProcLines;
CStr ProcType;

CStr CurrentFileOpen;
CStr CurrentFileOpenBis;
int CurrentFilePointer;
int CurrentFileSize;
int CurrentFilePointerBis;
int CurrentFileSizeBis;
int CurrentFilePointerBisL;
int CurrentFileSizeBisL;
int CurrentFileLines;
char *CurrentFileCLine;
int CurrentFileLineLen;
CStr CurrentFileDat;
CStr CurrentFileSearchKey;
int CurrentRetriPosition;

CList <char *> TabCheckVars;
CList <int> TabCheckVarsPos;
CList <char *> TabCheckVarsComment;

CList <char *> TabCheckFunc;
CList <int> TabCheckFuncPos;
CList <char *> TabCheckFuncComment;

CStr LoadingState;

// -----------------------------------------------------------------------
// Procedures / Variables searchs
CStr VarProcToSearch;
CStr VarProcToSearchReal;
CStr VarProcText;
CStr VarProcTextStrip;
int VarProcFound;
int VarProcFoundPos;
int VarProcFoundLine;
int VarProcFoundLineAddr;
CStr VarProcFoundLineTxt;
HWND VarProcFoundhwnd;

// -----------------------------------------------------------------------
// Projects variables
int ForcePrj;

// -----------------------------------------------------------------------
// Dos output datas
STARTUPINFO MyProcStartup;
PROCESS_INFORMATION MyProcInfos;

int RefreshPreferences;
CStr RetVal;

HANDLE PipeIn;
HANDLE PipeOut;

int ExternModified;
CList <HWND> ModifiedArrayhWnd;
int QuitNotif;
int InQuitProc;

CList <char *> LastOpened;
CList <int> LastOpenedLine;
CList <int> LastOpenedCol;
CList <int> LastOpenedFirst;

// -----------------------------------------------------------------------
// Ini filenames
CStr MainIniFile;
CStr UserMenusIniFile;
CStr ToolbarsIniFile;
CStr ToolbarsTMPIniFile;
CStr LanguagesIniFile;
CStr ColorsIniFile;
CStr FtpAccountsIniFile;
CStr SkinsIniFile;
CStr cGrepIniFile;
CStr DatesIniFile;
CStr ProjectsIniFile;
CStr FiltersIniFile;
CStr PrivateWorkSpaceFile;

CStr MsgBoxStr;

CList <char *> FilesList;
CList <HWND> FilesListhWnd;

int RefreshSBStat;

int SBFlags[7 + 1];
int SBPosX[7 + 1];
int SBPosY[7 + 1];

// -----------------------------------------------------------------------
// OS infos
int WindowsNT = 0;
int Windows2K = 0;
int WindowsXP = 0;
int Windows7 = 0;

int FullScreenMode;
int SysTrayMode;
int XPosToRestore;
int YPosToRestore;
int XToRestore;
int YToRestore;

int NotifGrepError;
int NotifDirStructureError;

int Buttons_StaticEdge;

CStr ConversionStringHead;
CStr ConversionStringBody;
CStr ConversionStringBodyEnd;

CStr ResMenusString;

NOTIFYICONDATA SysTrayStruct;
CStr LastProcTypeKeyword;

void (__stdcall *CurrentMDIChildInitProc)(struct HWND__ *);
WNDPROC CurrentMDIChildProc;
WNDPROC CurrentCodeMaxProc;
WNDPROC CurrentMDIProc;

int PrimaryMDIChildInitProc;
WNDPROC PrimaryMDIChildProc;
WNDPROC PrimaryCodeMaxProc;
WNDPROC PrimaryMDIProc;

CList <HWND> ChildshWnd;
CList <int> ChildsLVPos;

CStr EnteredCustComment;

int FncBase;
int ConstBase;

CStr TipFileName;
