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
// MiscFunctions.h: declaration of used variables / structures for MiscFunctions.cpp
// -----------------------------------------------------------------------

#ifndef _MISCFUNCTIONS_H_
#define _MISCFUNCTIONS_H_

// -----------------------------------------------------------------------
// Variables
extern CStr GlobalRetVal;
extern int CursorDisabled;

// -----------------------------------------------------------------------
// Functions declarations
CStr ChangeRelativePaths(CStr Path, CStr SubsidDir = "");
CStr RemoveRelativePaths(CStr Path);
CStr ChangeAbsolutePaths(CStr Path, int AvoidSource = 0);
void SetCurDir(HWND hWnd);
void RunUserCommandRec(CStr CommandRec);
void Exec(CStr CmdName, CStr CmdFakeName, int IsInHelp);
void RunUserCommand(int CommandNumber);
CStr TranslateUserCmd(CStr cmd);
CStr TranslateCommands(CStr Comd, CStr Cm);
CStr GetCommandArg(CStr *ComLine, int InitPos);
int ChDrive(CStr DriveStr);
int ChDir(CStr DirStr);
CStr CurDir(CStr Drive = 0);
CStr AffSelFile(CStr *SpecifiedDir = 0, CStr *SpecifiedFilters = 0);
CStr AffSelFileSave(CStr *SpecifiedDir = 0, CStr *SpecifiedFilters = 0);
CStr AffSelColor(void);
CStr AffSelColorHex(void);
CStr AffNewChild(void);
CStr Argument(void);
void DisplayChmVB(CStr ChmFile, CStr ChmWord);
int RunDOSCmd(CStr DOSCmdName, CStr DOSCmdArgs, CStr DOSCmdDir, CStr OutputFile);
void CaptureDOSOutput(CStr DOSCmdName, CStr DOSCmdArgs, CStr DOSCmdDir);
CStr GetCurrentFileDir(void);
void PrepareHexTab(void);
void PrepareRcTab(void);
void PrepareRcLanguages(void);
void PrepareAccelerators(void);
CStr PutStatusDatePrefix(void);
int CheckWorkSpaceFile(CStr FileName);
int GetChildState(void);
CStr RemoveQuotesVB(CStr Str);
void PrepareHexConvTab(void);

CStr FindProcedure(CStr FileName, int hFile, CStr hFileCase, int FileLen, int StartPos, LPPOINT ProcPos, CStr CurLangProc, CStr CurLangEndProc);
int CheckProcKeywordValidity(char *FileToCheck, int PosInFile, CStr KeyWord);
CStr GetProcedureName(CStr ProcBlock, int Pos, CStr ProcKeyWord, LPPOINT PointPos);
// Procedures of all modules
CStr GetModulesProc(void);
// Procedures of a file
CStr GetProcedureList(CStr FileName);

int SelectProcedure(HWND hForm);
CStr GetProcName(CStr ProcBlock, CStr ProcKeyWord);

int OpenFileUnderCursor(int FileToInclude, int ExecFile);
int TestUnderFile(CStr FileName);
CStr RemoveComments(CStr Str);
HWND GoToLine(CStr FileName, int LineNumber, int FNoAddRecent);
HWND FocusFile(CStr FileName, int FNoAddRecent);
CStr GetFileNameFromTreeView(HTREEITEM hItem);
CStr GetLabelFromTreeView(HTREEITEM hItem);
void RemFile(CStr FileKey);
void AddFile(CStr FileKey, int j, CStr Info, CStr Comment);
void SearchOpenFile(CStr FileToSearch);
void SearchOpenFileCM(HWND hWnd);
int SearchInText(int Txt, int TxtLen, CStr KeyW, int SearchType, int StartPo);
CStr SearchGetTextLine(int Txt, int TxtLen, int LineNumber);
CStr SearchGetTextLineStr(CStr Txt, int TxtLen, int LineNumber);
CStr SearchGetLines(int LineNumber);
int SearchInFileCM(HWND hWnd, CStr KeyW, int SearchType, int StartPo, CStr CommentC, int RawMode);
int ContinueSearchInFileCM(HWND hWnd, CStr KeyW, int SearchType, int StartPo, CStr CommentC);
int SearchInFile(CStr FileName, CStr KeyW, int SearchType, int StartPo, int RawMode);
int ContinueSearchInFile(CStr FileName, CStr KeyW, int SearchType, int StartPo);
void SearchCloseFile(void);
void FillVarCheckTable(void);
void FillVarEntry(CStr KeyWord, int Position, CStr Comment);
void FillFuncCheckTable(void);
void FillFuncEntry(CStr KeyWord, int Position, CStr Comment);
int SearchVarEntry(HWND hWnd, CStr KeyWord);
int CALLBACK EnumSearchVarEntry(HWND hWnd, int lParam);
int SearchVarNextUse(HWND hWnd, CStr KeyWord, int FirstLine);
int CALLBACK EnumSearchVarNextUse(HWND hWnd, int lParam);
int SearchProcProto(HWND hWnd, CStr KeyWord);
int CALLBACK EnumSearchProcProto(HWND hWnd, int lParam);
int SearchProcDeclare(HWND hWnd, CStr KeyWord);
int CALLBACK EnumSearchProcDeclare(HWND hWnd, int lParam);
int SearchProcNextUse(HWND hWnd, CStr KeyWord, int FirstLine);
int CALLBACK EnumSearchProcNextUse(HWND hWnd, int lParam);
CStr RemoveChr2(CStr Txt);
int ProcSearch(CStr Ln, CStr KeyWord, CStr BoundedKeyWord, int Position);
int OpenUnknownFile(CStr FileName, int AddInRecent);
int CALLBACK EnumUnknownFiles(char *FileToAdd, int UserValue);
void FillFTPCombo(HWND hGlobComboBox);
CStr HexToDec(HWND hWnd, CStr Number);
CStr DecToHex(HWND hWnd, CStr Number);
CStr DecToBin(HWND hWnd, CStr Number);
CStr HexToBin(HWND hWnd, CStr Number);
CStr BinToDec(HWND hWnd, CStr Number);
CStr BinToHex(HWND hWnd, CStr Number);
CStr HexToFlt(HWND hWnd, CStr Number);
CStr FltToHex(HWND hWnd, CStr Number);
int OpenContextHelpFile(CStr HelpFileName, CStr HelpKeyWord);
CStr GetTxtLineFromFile(int hFile, int FileLength, int LineNumber);
int IsFileInProject(char *FileName);
void GetAllFiles(void);
void SearchAllFiles(HWND hWnd);
int CALLBACK EnumFillFilesProc(HWND hWnd, int lParam);
int SearchNextTreeViewEntry(HWND hTree, HTREEITEM hChild, CStr Prefix);
int GetUseFileDir(void);
void SaveState(CStr WorkSpaceName);
void RestoreState(CStr WorkSpaceName);
void ControlSetSysToTray(HINSTANCE hInstance, HWND hWnd, int IDTray, int IconID, CStr ToolTipText);
void RemoveCommentBlocksFromFileByFile(int hFile, int FileLen, CStr FileName);
void RemoveCommentBlocksFromFile(int hFile, int FileLen, HWND hWnd);
void RemoveCommentBlocksFromFileByChild(int hFile, int FileLen, HWND hWnd);
void RemoveCommentBlocksFromFileByChildStr(CStr FileString, int FileLen, HWND hWnd);
void RunExtProg(CStr ProgToRun);
CStr CorrectFileName(CStr FileName);
int JumpToAddr(FARPROC Address);
int JumpToAddrArg(FARPROC Address,int Arg);
int GetMDIWidth(void);
int GetMDIHeight(void);
void DisplayCursor(void);
void HideCursor(void);
extern "C" void CALLBACK UpCase(char *string);
extern "C" void CALLBACK LoCase(char *string);
extern "C" void CALLBACK FillMemDat(BYTE *Mem, int Length, int Data);
extern "C" int CALLBACK CountFileLines(char *string, int MaxSize);
extern "C" char * CALLBACK GetFileLineAddress(char *String, int MaxSize, int LineNumber);
extern "C" int CALLBACK GetFileLineOffset(char *String, int MaxSize, int LineNumber);
extern "C" void CALLBACK ReplaceTabs(char *String, int MaxSize);
void CALLBACK SpaceToNewLine(char *String, int MaxSize);
extern "C" int CALLBACK RemCRLF(char *String, int MaxSize);
void CALLBACK CopyMem2(char *Source,
                       char *Dest,
                       int Len,
                       int Src_Offset,
                       int Dest_Offset);
void CALLBACK CopyMem(char *Source,
                      char *Dest,
                      int Len,
                      int Dest_Offset,
                      int RepeatCount);
void CALLBACK SpaceToTab(char *String, int MaxSize);
void CALLBACK ToggleCase(char *String, int Len);
void TabToSpace(char *String, int MaxSize);
int CALLBACK AsciiToDw(char *String);
HWND CALLBACK DisplayChm(char *FileName, char *KeyWord);
BYTE * CALLBACK MLoadFile(char *FileName, int *Bytes);

#endif
