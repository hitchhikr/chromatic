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
// Dlg_FTP.h: declaration of used variables / structures for Dlg_FTP.cpp
// -----------------------------------------------------------------------

#ifndef _DLG_FTP_H_
#define _DLG_FTP_H_

// -----------------------------------------------------------------------
// Constants
#define FTPCONNECT 1
#define FTPREFRESH 2
#define FTPDIRUP 3
#define FTPDIRVIEW 4
#define FTPNEWDIR 5
#define FTPDIRRENAME 6
#define FTPDEL 7
#define FTPDIRPERMS 8
#define FTPDOWNLOAD 9
#define FTPUPLOAD 10

#define FTPOP_NONE 0
#define FTPOP_DELETE 1
#define FTPOP_PERMS 2
#define FTPOP_DOWNLOAD 3
#define FTPOP_UPLOAD 4

#define FTP_IDBASE 4000
#define FTP_DOWNLOAD 0
#define FTP_DELETE 1

// -----------------------------------------------------------------------
// Variables
extern HWND FRMFTPhWnd;
extern CStr FRMFTPTitle;
extern HWND FRMFTPCbAccounts;
extern HWND FRMFTPListview;
extern HWND FRMFTPCmdClose;
extern HWND FRMFTPToolbar;
extern HWND FRMFTPStatLabel;

extern CStr FTPIP;
extern int FTPAnonymous;
extern int FTPGotPass;
extern CStr FTPUserName;
extern CStr FTPUserPass;
extern CStr FTPPath;
extern int FTPPort;
extern int FTPTimeOut;
extern int FTPTransType;
extern int FTPPassive;
    
extern SOCKET FRMFTPhSocketDir;
extern SOCKET FRMFTPhSocketDown;
extern SOCKET FRMFTPhSocketUp;
extern SOCKET FRMFTPhSocketDirIncoming;
extern SOCKET FRMFTPhSocketDownloading;
extern SOCKET FRMFTPhSocketUploading;
extern SOCKET FTMFTPhSocketMain;
extern sockaddr_in FRMFTPSocketInfos;
extern sockaddr_in FTMFTPSocketInfosAccept;
extern int FRMFTPDirEntries;
extern int FTMFTPConnectionState;
extern WSADATA FRMFTPMyWinsock;
extern CStr FTPCurrentIP;
extern int FTPCurrentPort;
extern int FTPNoAnonAllowed;
extern CStr FTPCurrentPath;

extern CStr NewDatToSend;
extern CStr FTPDirectories;
extern int *FTPDirectoriesArray;
extern int *FilesArray;
extern CStr OldRename;
extern CStr NewRename;
extern int CurrentSelected;
extern int CurrentOperation;
extern HANDLE CurrenthFile;
extern int OkUser;
extern int OkConnected;
extern int TriggerDir;
extern CStr UpLdFile;

extern CList <char *> PermFileName;
extern CList <char *> PermFilePerms;

extern int PermOwnerR;
extern int PermOwnerW;
extern int PermOwnerX;
extern int PermGroupR;
extern int PermGroupW;
extern int PermGroupX;
extern int PermOtherR;
extern int PermOtherW;
extern int PermOtherX;
extern int PermNbrFiles;
extern CStr CurrentDownloaded;
extern CStr CurrentUploaded;
extern CStr CurrentSize;
extern int CurrentSizeLng;
extern int CurrentResume;
extern int CurrentUp;
extern CStr CurrentUpReal;
extern int CurrentUphFile;
extern int CurrentUpLen;
extern int CurrentUpActual;
extern int CurrentUpFileNbr;
extern int CurrentUpBreak;
extern int WinSErrFlag;
extern HMENU hFTPMenu;

// -----------------------------------------------------------------------
// Functions declarations
int CALLBACK FRMFTPProc(HWND hwndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
void FillAccount(int AccNumber);
void WriteFTPStatus(CStr Txt);
void DispatchFTPMessages(CStr Message);
void ConnectToFTP(HWND hWnd);
void MainSocketEvents(int Message, HWND hWnd);
void UploadSocketEvents(int Message, HWND hWnd);
void DownloadSocketEvents(int Message, HWND hWnd);
void DirSocketEvents(int Message, HWND hWnd);
void BreakConnection(HWND hWnd);
void FilCListView(void);
int SelectFilesToUpload(HWND hWnd);
void FillPermissions(void);
LRESULT CALLBACK FRMFTPListviewHook(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
int CALLBACK FRMFTPListviewSort(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

#endif
