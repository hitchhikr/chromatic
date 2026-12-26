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
// ProjectsBuilder.h: declaration of used variables / structures for ProjectsBuilder.cpp
// -----------------------------------------------------------------------

#ifndef _PROJECTSBUILDER_H_
#define _PROJECTSBUILDER_H_

// -----------------------------------------------------------------------
// Constants
#define BUILD_ASSEMBLE 0
#define BUILD_RUN 1
#define BUILD_DEBUG 2

#define RESPROPS_DEFAULT 15

// -----------------------------------------------------------------------
// Variables
extern CStr ProjectsRetVal;
extern CStr ProjectTitle;
extern CStr ProjectType;
extern CStr ProjectTypeName;
extern CStr ProjectTypeExt;
extern CStr ProjectTypeImg;
extern CStr ProjectTypeScheduledImg;
extern CStr ProjectPostRename;
extern CStr ProjectTypeExtInternalImg;
extern CStr ProjectWizard;
extern int ProjectCreate;
extern int ProjectGather;
extern int ProjectOn;
extern int ProjectModified;
extern CStr ProjectFName;
extern FILETIME ProjectFDate;
extern CStr ProjectDir;
extern CStr PrjBuildIniFile;
extern CStr PrjDebugLink;

extern int Prj_Major;
extern int Prj_Minor;
extern int Prj_Revision;
extern int Prj_Release;
extern int Prj_IncludeVersion;
extern int Prj_IncludeManifest;
extern int Prj_FileType;
extern int Prj_OS;
extern CStr Prj_Comments;
extern CStr Prj_FileDescription;
extern CStr Prj_CompanyName;
extern CStr Prj_LegalCopyRight;
extern CStr Prj_LegalTrademarks;
extern CStr Prj_ProductName;

extern CStr ProjectRetVal;
extern int PrjErrFileRead;

extern HTREEITEM hTreeViewRoot;
extern HTREEITEM hTreeViewIncludes;
extern HTREEITEM hTreeViewLibs;
extern HTREEITEM hTreeViewModules;
extern HTREEITEM hTreeViewObjects;
extern HTREEITEM hTreeViewResources;

// --- New resources
extern HTREEITEM hTreeViewIcons;
extern HTREEITEM hTreeViewCursors;
extern HTREEITEM hTreeViewBitmaps;
extern HTREEITEM hTreeViewStrings;
extern HTREEITEM hTreeViewAccelerators;
extern HTREEITEM hTreeViewMenus;
extern HTREEITEM hTreeViewDialogs;
extern HTREEITEM hTreeViewRawdatas;

extern HTREEITEM hTreeViewDefs;
extern HTREEITEM hTreeViewTexts;
extern CList <char *> SkinArrayVar;
extern CList <char *> SkinArrayDat;
extern CStr HeadExt;
extern CStr PrjIncludeType;
extern CStr PrjIncludeLibType;
extern CStr PutExtendedRes;
extern HANDLE BatchFile;
extern HANDLE HeaderFile;
extern HANDLE ObjectsFile;
extern CList <char *> LinkDOSCom;
extern CList <char *> CompDOSCom;
extern CStr DefinedEntryPoint;

// --- Resources properties arrays
extern CList <int *> PrjIconsArray;
extern CList <int *> PrjCursorsArray;
extern CList <int *> PrjBitmapsArray;
extern CList <int *> PrjStringsArray;
extern CList <int *> PrjAcceleratorsArray;
extern CList <int *> PrjMenusArray;
extern CList <int *> PrjDialogsArray;
extern CList <int *> PrjRawDatasArray;
extern CList <char *> PossibleMissingFiles;
extern CList <HTREEITEM> PossibleMissingFilesTree;
extern CList <char *> PossibleMissingFilesResName;
extern CList <int> PossibleMissingFilesResProp;
extern CList <int> PossibleMissingFilesResLang;
extern CStr ObjectsList;
extern CStr Manifest;

// -----------------------------------------------------------------------
// Functions declarations
void CreateProject(int GatherFiles);
void OpenProjectAuto(CStr PrjName);
void SaveProject(void);
int CheckProjectFile(CStr FileName);
int RealOpenPrj(CStr PrjName);
void SwitchProjectOn(void);
int IsInProject(CStr FileToSearch, int IncludeTexts);
int GetModulesNumber(void);
void BuildProject(int BuildType);
void CleanBuildFiles(void);
void FillCompDOSCommand(void);
CStr GetCompDOSCommand(CStr DOSCom);
void FillLinkDOSCommand(void);
CStr GetLinkDOSCommand(CStr DOSCom);
void RunProject(void);
void DebugProject(void);
CStr SkinCommand(CStr Comd);
void GenProto(CStr LibFile);
void CreateProjectStruct(void);
CStr ResIncludeFile(CStr ResFileName);
CStr ResIncludeString(CStr ResString);
void EraseResArrays(void);
void AddIconInArray(int Data, int Langu);
void AddCursorInArray(int Data, int Langu);
void AddBitmapInArray(int Data, int Langu);
void AddStringInArray(int Data, int Langu);
void AddAcceleratorInArray(int Data, int Langu);
void AddMenuInArray(int Data, int Langu);
void AddDialogInArray(int Data, int Langu);
void AddRawDatasInArray(int Data, int Langu);
int GetIconProps(int Index);
int GetIconLang(int Index);
int GetCursorProps(int Index);
int GetCursorLang(int Index);
int GetBitmapProps(int Index);
int GetBitmapLang(int Index);
int Get_StringProps(int Index);
int Get_StringLang(int Index);
int GetAcceleratorProps(int Index);
int GetAcceleratorLang(int Index);
int GetMenuProps(int Index);
int GetMenuLang(int Index);
int GetDialogProps(int Index);
int GetDialogLang(int Index);
int GetRawdataProps(int Index);
int GetRawdataLang(int Index);
void SetIconProps(int Index, int Dat);
void SetIconLang(int Index, int Dat);
void SetCursorProps(int Index, int Dat);
void SetCursorLang(int Index, int Dat);
void SetBitmapProps(int Index, int Dat);
void SetBitmapLang(int Index, int Dat);
void Set_StringProps(int Index, int Dat);
void Set_StringLang(int Index, int Dat);
void SetAcceleratorProps(int Index, int Dat);
void SetAcceleratorLang(int Index, int Dat);
void SetMenuProps(int Index, int Dat);
void SetMenuLang(int Index, int Dat);
void SetDialogProps(int Index, int Dat);
void SetDialogLang(int Index, int Dat);
void SetRawDataProps(int Index, int Dat);
void SetRawDataLang(int Index, int Dat);
void RemIconFromArray(int Idx);
void RemCursorFromArray(int Idx);
void RemBitmapFromArray(int Idx);
void RemStringFromArray(int Idx);
void RemAcceleratorFromArray(int Idx);
void RemMenuFromArray(int Idx);
void RemDialogFromArray(int Idx);
void RemRawDataFromArray(int Idx);
CStr CalcResourceHeader(int ResourceID);
CStr CalcResourceLanguage(int ResourceID);
CStr WriteLanguageEquate(int ResourceID);
void WriteAcceleratorEquates(HANDLE ResFile);
int Convert_Menus(CStr FileName, CStr IndexID, int ResIndex);
CStr ConvertMenusRes(CStr FileName, CStr IndexID, int ResIndex);
CStr AddResNest(int NestLevel);
int Convert_Raw(CStr FileName, int IndexID, int ResIndex, int UseComma, CStr StrRawDat, int ByFile, int IncludeLang);
void Convert_Icon(CStr FileName, CStr IndexID, int ResIndex);
void Convert_Cursor(CStr FileName, CStr IndexID, int ResIndex);
void Convert_Bitmap(CStr FileName, CStr IndexID, int ResIndex);
void Convert_Strings(CStr FileName, CStr IndexID, int ResIndex);
HWND CreateNewResourceFileWin(CStr ResFile);
void Convert_Accelerators(CStr FileName, CStr IndexID, int ResIndex);
void CaptureDOSError(CStr DOSCmdName, CStr DOSCmdArgs, CStr DOSCmdDir);
CStr IsErrorReported(CStr LineToCheck);

#endif
