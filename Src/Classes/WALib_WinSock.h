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
// ChromaticLib_WinSock.h: declaration of used variables / structures for ChromaticLib_WinSock.cpp
// -----------------------------------------------------------------------

#ifndef _CHROMATICLIB_WINSOCK_H_
#define _CHROMATICLIB_WINSOCK_H_

#include "WALib.h"

// -----------------------------------------------------------------------
// Functions declarations
int CALLBACK WinsockInit(LPWSADATA WSADats, int Version);
int CALLBACK WinsockUnInit(void);
SOCKET CALLBACK SocketCreate(void);
int CALLBACK SocketDestroy(SOCKET hSock, HWND hWnd);
int CALLBACK SocketConnect(SOCKET hSock, LPSOCKADDR_IN SockStruct, int Message, HWND hWnd, CStr IP, int Port, int TimeOut);
int CALLBACK SocketGetPort(SOCKET hSock, LPSOCKADDR_IN SockStruct);
int CALLBACK SocketListen(SOCKET hSock, HWND hWnd, int Message, int MaxConnections);
SOCKET CALLBACK SocketAcceptConnection(SOCKET hSock, LPSOCKADDR_IN SockStruct);
int CALLBACK SocketSendASCIIDatasCR(SOCKET hSock, CStr Buffer);
int CALLBACK SocketSendUnknownDatas(SOCKET hSock, int Buffer, int BufLen);
int CALLBACK SocketGetRevcLen(SOCKET hSock);
CStr CALLBACK SocketReceiveASCIIDatas(SOCKET hSock);
int CALLBACK SocketReceiveUnknownDatas(SOCKET hSock, int *RecvBuffer, int LenBuffer);
SOCKET CALLBACK FTPInitiatePort(SOCKET hSock, LPSOCKADDR_IN SockStruct, HWND hWnd, int Message);
CStr CALLBACK FTPGetEntryDate(CStr DirEntry);
CStr CALLBACK FTPGetEntryFileName(CStr DirEntry);
CStr CALLBACK FTPGetEntryFileAttributes(CStr DirEntry);
CStr CALLBACK FTPGetEntryFileSize(CStr DirEntry);
int CALLBACK FTPIsEntryDir(CStr DirEntry);
CStr CALLBACK FTPCutEntry(CStr FTPEntry);

#endif
