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
// Splitters.h: declaration of used variables / structures for Splitters.cpp
// -----------------------------------------------------------------------

#ifndef _SPLITTERS_H_
#define _SPLITTERS_H_

// -----------------------------------------------------------------------
// Variables
extern HWND hProjectContainer;
extern HWND hWindowsContainer;
extern HWND hOutputContainer;
extern HWND hProjectToolbar;
extern HWND hWindowsToolbar;
extern HWND hStatusToolBar;
extern HWND hProjectPager;
extern HWND hWindowsPager;
extern HWND hStatusPager;
extern HWND hTreeView;
extern HWND hWindowsListView;
extern SPLITTERDAT MyVSplitterDAT;
extern SPLITTERDAT MyHSplitterDAT;
extern HWND hOutputSysTab;
extern HWND hStatusBox;
extern HWND hDebugBox;
extern CStr DOSReportStr;
extern int LastSelectTreePop;
extern int OldTreeViewToolTips;
extern NM_TREEVIEWEXPAND DragTreeView;
extern int TreeDragging;
extern HIMAGELIST hTreeImageList;
extern HTREEITEM hDragParent;
extern HTREEITEM CurrentTreeItemDrag;
extern int FirstDropped;
extern int LastDropped;
extern HTREEITEM DragNewhItem;
extern int DraggingCursor;
extern TV_HITTESTINFO TreeViewhit;
extern TV_HITTESTINFO TreeViewhitNew;
extern int TVLeftCoord;
extern int TVTopCoord;
extern int InContextMenu;
extern int PreviouslySelectedWindow;

// -----------------------------------------------------------------------
// Functions declarations
void CreateDockingProject(HWND hParent);
void CreateDockingWindows(HWND hParent);
void CreateDockingOutput(HWND hParent);
void SetProjectDockState(int bShow);
void SetWindowsDockState(int bShow);
void SetOutputDockState(int bShow);
void SetProjectDockMenuState(int bShow);
void SetWindowsDockMenuState(int bShow);
void SetOutputDockMenuState(int bShow);
void SaveProjectDockState(int Visible);
void SaveWindowsDockState(int Visible);
void SaveOutputDockState(int Visible);
void WriteToStatus(CStr Txt);
void WriteToDebug(CStr Txt);
void ClearStatus(void);
void ClearDebug(void);
void SaveBuildReport(HWND hWnd);
void CreateBuildReport(HWND hWnd);
void SetTreeviewTT(void);
void SetTreeviewExpand(void);
int GetTreeviewExpand(void);
void JumpToErrorFromOutBox(void);
void ReadDockState(CStr DockName, int &State, RECT &Rect, int &Size, int DefaultState, int DefaultSize);
void SaveDockState(HWND DockhWnd, CStr DockName, int visible);
HWND GetPreviousChildInList(HWND hWnd);
HWND GetNextChildInList(HWND hWnd);

#endif
