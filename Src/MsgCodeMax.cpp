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
// MsgCodeMax.cpp: CodeMax handling
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
// Includes
#include "Classes/WALib.h"
#include "ConstCodeMax.h"
#include "MsgCodeMax.h"
#include "Globals.h"

// -----------------------------------------------------------------------
// Variables
HMODULE hCodeMax;
void (* hCodeMaxCMRegisterControl) (int, int);
void (* hCodeMaxCMUnregisterControl) (void);
void (* hCodeMaxCMRegisterLanguage) (char *, CM_LANGUAGE *);
void (* hCodeMaxCMUnRegisterLanguage) (char *);
void (* hCodeMaxCMRegisterCommand) (int, char *, char *);
void (* hCodeMaxCMRegisterHotKey) (int, int);
int (* hCodeMaxCMGetMacro) (int, CM_MACRO *);
int (* hCodeMaxCMSetMacro) (int, CM_MACRO *);

// -----------------------------------------------------------------------
// Init codeMax control
void InitCodeMax(HINSTANCE hInst)
{
    int Cm_Flags = 0;

    hCodeMax = LoadLibrary("Codemax.dll");
    if(hCodeMax == 0) return;
    hCodeMaxCMRegisterControl = (void (*) (int, int)) GetProcAddress(hCodeMax, "CMRegisterControl");
    hCodeMaxCMUnregisterControl = (void (*) (void)) GetProcAddress(hCodeMax, "CMUnregisterControl");
    hCodeMaxCMRegisterLanguage = (void (*) (char *, CM_LANGUAGE *)) GetProcAddress(hCodeMax, "CMRegisterLanguage");
    hCodeMaxCMUnRegisterLanguage = (void (*) (char *)) GetProcAddress(hCodeMax, "CMUnregisterLanguage");
    hCodeMaxCMRegisterCommand = (void (*) (int, char *, char *)) GetProcAddress(hCodeMax, "CMRegisterCommand");
    hCodeMaxCMRegisterHotKey = (void (*) (int, int)) GetProcAddress(hCodeMax, "CMRegisterHotKey");
    hCodeMaxCMGetMacro = (int (*) (int, CM_MACRO *)) GetProcAddress(hCodeMax, "CMGetMacro");
    hCodeMaxCMSetMacro = (int (*) (int, CM_MACRO *)) GetProcAddress(hCodeMax, "CMSetMacro");

    if(WindowsXP) Cm_Flags |= CM_FLAG_WINDOWSXP;
    hCodeMaxCMRegisterControl(0x2100, Cm_Flags);
}

// -----------------------------------------------------------------------
// Free CodeMax control from memory
void UnInitCodeMax(void)
{
    if(hCodeMaxCMUnregisterControl != 0) hCodeMaxCMUnregisterControl();
    if(hCodeMax != 0) FreeLibrary(hCodeMax);
}

// -----------------------------------------------------------------------
// Create a CodeMax control
HWND CreateCodeMax(int CMLeft, int CMTop, int CMWidth, int CMHeight, HWND hParent, HINSTANCE hInst, int Maximize)
{
    int CodeMaxProps = 0;

    ControlBound(hParent, CMLeft, CMTop, CMWidth, CMHeight);
    CodeMaxProps = WS_TABSTOP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_VISIBLE | WS_CHILD;
    if(Maximize == 1) CodeMaxProps = CodeMaxProps | WS_MAXIMIZE;
    return(CreateWindowEx(WS_EX_STATICEDGE, "CodeMaxXX", "", CodeMaxProps, CMLeft, CMTop, CMWidth, CMHeight, hParent, NULL, hInst, NULL));
}

// -----------------------------------------------------------------------
// Message crackers for all CM_xxxx messages
int CM_SetLanguage(HWND hWnd, char *pszName)
{
    return(SendMessage(hWnd, CMM_SETLANGUAGE, 0, (LPARAM) pszName));
}

int CM_GetLanguage(HWND hWnd, char *pszName)
{
    return(SendMessage(hWnd, CMM_GETLANGUAGE, 0, (LPARAM) pszName));
}

int CM_EnableColorSyntax(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLECOLORSYNTAX, (WPARAM) bEnable, 0));
}

int CM_IsColorSyntaxEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISCOLORSYNTAXENABLED, 0, 0));
}

int CM_OpenFile(HWND hWnd, char *pszFileName)
{
    return(SendMessage(hWnd, CMM_OPENFILE, 0, (LPARAM) pszFileName));
}

int CM_InsertFile(HWND hWnd, char *pszFileName, CM_RANGE *pPos)
{
    return(SendMessage(hWnd, CMM_INSERTFILE, (WPARAM) pPos, (LPARAM) pszFileName));
}

int CM_InsertText(HWND hWnd, char *pszText, CM_RANGE *pPos)
{
    if(strlen(pszText) != 0) return(SendMessage(hWnd, CMM_INSERTTEXT, (WPARAM) pPos, (LPARAM) pszText));
    return(0);
}

int CM_InsertTextLng(HWND hWnd, int pszText, CM_RANGE *pPos)
{
    return(SendMessage(hWnd, CMM_INSERTTEXT, (WPARAM) pPos, (LPARAM) pszText));
}

int CM_SetText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_SETTEXT, 0, (LPARAM) pszText));
}

int CM_SetTextLng(HWND hWnd, int pszText)
{
    return(SendMessage(hWnd, CMM_SETTEXT, 0, (LPARAM) pszText));
}

int CM_SetColors(HWND hWnd, CM_COLORS *pColors)
{
    return(SendMessage(hWnd, CMM_SETCOLORS, 0, (LPARAM) pColors));
}

int CM_GetColors(HWND hWnd, CM_COLORS *pColors)
{
    return(SendMessage(hWnd, CMM_GETCOLORS, 0, (LPARAM) pColors));
}

int CM_EnableWhitespaceDisplay(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEWHITESPACEDISPLAY, (WPARAM) bEnable, 0));
}

int CM_IsWhitespaceDisplayEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISWHITESPACEDISPLAYENABLED, 0, 0));
}

int CM_EnableTabExpand(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLETABEXPAND, (WPARAM) bEnable, 0));
}

int CM_IsTabExpandEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISTABEXPANDENABLED, 0, 0));
}

int CM_EnableSmoothScrolling(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLESMOOTHSCROLLING, (WPARAM) bEnable, 0));
}

int CM_IsSmoothScrollingEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISSMOOTHSCROLLINGENABLED, 0, 0));
}

int CM_SetTabSize(HWND hWnd, int nTabSize)
{
    return(SendMessage(hWnd, CMM_SETTABSIZE, (WPARAM) nTabSize, 0));
}

int CM_GetTabSize(HWND hWnd) {
    return(SendMessage(hWnd, CMM_GETTABSIZE, 0, 0));
}

int CM_SetReadOnly(HWND hWnd, int bReadOnly)
{
    return(SendMessage(hWnd, CMM_SETREADONLY, (WPARAM) bReadOnly, 0));
}

int CM_IsReadOnly(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISREADONLY, 0, 0));
}

int CM_EnableLineToolTips(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLELINETOOLTIPS, (WPARAM) bEnable, 0));
}

int CM_IsLineToolTipsEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISLINETOOLTIPSENABLED, 0, 0));
}

int CM_EnableLeftMargin(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLELEFTMARGIN, (WPARAM) bEnable, 0));
}

int CM_IsLeftMarginEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISLEFTMARGINENABLED, 0, 0));
}

int CM_SaveFile(HWND hWnd, char *pszFileName, int bClearUndo)
{
    return(SendMessage(hWnd, CMM_SAVEFILE, (WPARAM) bClearUndo, (LPARAM) pszFileName));
}

int CM_ReplaceText(HWND hWnd, char *pszText, CM_RANGE *pRange)
{
    return(SendMessage(hWnd, CMM_REPLACETEXT, (WPARAM) pRange, (LPARAM) pszText));
}

int CM_ReplaceLine(HWND hWnd, char *pszText, int nLine)
{
    return(SendMessage(hWnd, CMM_REPLACELINE, (WPARAM) nLine, (LPARAM) pszText));
}

int CM_ReplaceTextAll(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_REPLACETEXT, 0, (LPARAM) pszText));
}

int CM_GetTextLengthAll(HWND hWnd, int bLogical)
{
    return(SendMessage(hWnd, CMM_GETTEXTLENGTH, 0, (LPARAM) bLogical));
}

int CM_GetTextLength(HWND hWnd, CM_RANGE *pRange, int bLogical)
{
    return(SendMessage(hWnd, CMM_GETTEXTLENGTH, (WPARAM) pRange, (LPARAM) bLogical));
}

int CM_GetText(HWND hWnd, char *pszBuff, CM_RANGE *pRange)
{
    return(SendMessage(hWnd, CMM_GETTEXT, (WPARAM) pRange, (LPARAM) pszBuff));
}

int CM_GetTextLng(HWND hWnd, int pszBuff, CM_RANGE *pRange)
{
    return(SendMessage(hWnd, CMM_GETTEXT, (WPARAM) pRange, (LPARAM) pszBuff));
}

int CM_GetTextAll(HWND hWnd, char *pszBuff)
{
    return(SendMessage(hWnd, CMM_GETTEXT, 0, (LPARAM) pszBuff));
}

int CM_GetTextAllLng(HWND hWnd, int pszBuff)
{
    return(SendMessage(hWnd, CMM_GETTEXT, 0, (LPARAM) pszBuff));
}

int CM_GetLineCount(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETLINECOUNT, 0, 0));
}

int CM_GetLine(HWND hWnd, int nLine, char *pszBuff)
{
    return(SendMessage(hWnd, CMM_GETLINE, (WPARAM) nLine, (LPARAM) pszBuff));
}

int CM_GetLineLength(HWND hWnd, int nLine, int bLogical)
{
    return(SendMessage(hWnd, CMM_GETLINELENGTH, (WPARAM) nLine, (LPARAM) bLogical));
}

int CM_GetWord(HWND hWnd, char *pszBuff, CM_POSITION *pPos)
{
    return(SendMessage(hWnd, CMM_GETWORD, (WPARAM) pPos, (LPARAM) pszBuff));
}

int CM_GetWordLength(HWND hWnd, CM_POSITION *pPos, int bLogical)
{
    return(SendMessage(hWnd, CMM_GETWORDLENGTH, (WPARAM) pPos, (LPARAM) bLogical));
}

int CM_AddText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_ADDTEXT, 0, (LPARAM) pszText));
}

int CM_DeleteLine(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_DELETELINE, (WPARAM) nLine, 0));
}

int CM_InsertLine(HWND hWnd, int nLine, char *pszText)
{
    return(SendMessage(hWnd, CMM_INSERTLINE, (WPARAM) nLine, (LPARAM) pszText));
}

int CM_GetSel(HWND hWnd, CM_RANGE *pRange, int bNormalized)
{
    return(SendMessage(hWnd, CMM_GETSEL, (WPARAM) bNormalized, (LPARAM) pRange));
}

int CM_SetSel(HWND hWnd, CM_RANGE *pRange, int bMakeVisible)
{
    return(SendMessage(hWnd, CMM_SETSEL, (WPARAM) bMakeVisible, (LPARAM) pRange));
}

int CM_DeleteSel(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_DELETESEL, 0, 0));
}

int CM_ReplaceSel(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_REPLACESEL, 0, (LPARAM) pszText));
}

int CM_ReplaceSelLng(HWND hWnd, int pszText)
{
    return(SendMessage(hWnd, CMM_REPLACESEL, 0, (LPARAM) pszText));
}

int CM_ExecuteCmd(HWND hWnd, int wCmd, int dwCmdData)
{
    return(SendMessage(hWnd, CMM_EXECUTECMD, (WPARAM) wCmd, (LPARAM) dwCmdData));
}

int CM_SetSplitterPos(HWND hWnd, int bHorz, int nPos)
{
    return(SendMessage(hWnd, CMM_SETSPLITTERPOS, (WPARAM) bHorz, (LPARAM) nPos));
}

int CM_GetSplitterPos(HWND hWnd, int bHorz)
{
    return(SendMessage(hWnd, CMM_GETSPLITTERPOS, (WPARAM) bHorz, 0));
}

int CM_SetAutoIndentMode(HWND hWnd, int nMode)
{
    return(SendMessage(hWnd, CMM_SETAUTOINDENTMODE, (int) nMode, 0));
}

int CM_GetAutoIndentMode(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETAUTOINDENTMODE, 0, 0));
}

int CM_CanUndo(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CANUNDO, 0, 0));
}

int CM_CanRedo(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CANREDO, 0, 0));
}

int CM_Redo(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_REDO, 0, 0));
}

int CM_Undo(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_UNDO, 0, 0));
}

int CM_ClearUndoBuffer(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CLEARUNDOBUFFER, 0, 0));
}

int CM_CanCut(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CANCUT, 0, 0));
}

int CM_CanCopy(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CANCOPY, 0, 0));
}

int CM_CanPaste(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CANPASTE, 0, 0));
}

int CM_Cut(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_CUT, 0, 0));
}

int CM_Copy(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_COPY, 0, 0));
}

int CM_Paste(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_PASTE, 0, 0));
}

int CM_RecordMacro(HWND hWnd, int bEnable)
{
	return(SendMessage(hWnd, CMM_RECORDMACRO, (WPARAM) bEnable, 0));
}

int CM_PlayMacro(HWND hWnd, int nMacro)
{
	return(SendMessage(hWnd, CMM_PLAYMACRO, (WPARAM) nMacro, 0));
}

int CM_IsRecordingMacro(HWND hWnd)
{
	return(SendMessage(hWnd, CMM_ISRECORDINGMACRO, 0, 0));
}

int CM_IsPlayingMacro(HWND hWnd)
{
	return(SendMessage(hWnd, CMM_ISPLAYINGMACRO, 0, 0));
}

int CM_SetUndoLimit(HWND hWnd, int nLimit)
{
    return(SendMessage(hWnd, CMM_SETUNDOLIMIT, (WPARAM) nLimit, 0));
}

int CM_GetUndoLimit(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETUNDOLIMIT, 0, 0));
}

int CM_IsModified(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISMODIFIED, 0, 0));
}

int CM_SetModified(HWND hWnd, int bModified)
{
    return(SendMessage(hWnd, CMM_SETMODIFIED, (WPARAM) bModified, 0));
}

int CM_EnableOvertype(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEOVERTYPE, (WPARAM) bEnable, 0));
}

int CM_IsOvertypeEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISOVERTYPEENABLED, 0, 0));
}

int CM_EnableCaseSensitive(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLECASESENSITIVE, (WPARAM) bEnable, 0));
}

int CM_IsCaseSensitiveEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISCASESENSITIVEENABLED, 0, 0));
}

int CM_EnablePreserveCase(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEPRESERVECASE, (WPARAM) bEnable, 0));
}

int CM_IsPreserveCaseEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISPRESERVECASEENABLED, 0, 0));
}

int CM_EnableWholeWord(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEWHOLEWORD, (WPARAM) bEnable, 0));
}

int CM_IsWholeWordEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISWHOLEWORDENABLED, 0, 0));
}

int CM_EnableRegExp(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEREGEXP, (WPARAM) bEnable, 0));
}

int CM_IsRegExpEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISREGEXPENABLED, 0, 0));
}

int CM_SetTopIndex(HWND hWnd, int nView, int nLine)
{
    return(SendMessage(hWnd, CMM_SETTOPINDEX, (WPARAM) nView, (LPARAM) nLine));
}

int CM_GetTopIndex(HWND hWnd, int nView)
{
    return(SendMessage(hWnd, CMM_GETTOPINDEX, (WPARAM) nView, 0));
}

int CM_GetVisibleLineCount(HWND hWnd, int nView, int bFullyVisible)
{
    return(SendMessage(hWnd, CMM_GETVISIBLELINECOUNT, (WPARAM) nView, (LPARAM) bFullyVisible));
}

int CM_EnableCRLF(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLECRLF, (WPARAM) bEnable, 0));
}

int CM_IsCRLFEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISCRLFENABLED, 0, 0));
}

int CM_SetFontOwnership(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_SETFONTOWNERSHIP, (WPARAM) bEnable, 0));
}

int CM_GetFontOwnership(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETFONTOWNERSHIP, 0, 0));
}

int CM_GetCurrentView(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETCURRENTVIEW, 0, 0));
}

int CM_SetCurrentView(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_SETCURRENTVIEW, (WPARAM) nLine, 0));
}

int CM_GetViewCount(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETVIEWCOUNT, 0, 0));
}

int CM_ShowScrollBar(HWND hWnd, int bHorz, int bShow)
{
    return(SendMessage(hWnd, CMM_SHOWSCROLLBAR, (WPARAM) bHorz, (LPARAM) bShow));
}

int CM_HasScrollBar(HWND hWnd, int bHorz)
{
    return(SendMessage(hWnd, CMM_HASSCROLLBAR, (WPARAM) bHorz, 0));
}

int CM_GetSelFromPoint(HWND hWnd, int yClient, int xClient, CM_POSITION *pPos)
{
    return(SendMessage(hWnd, CMM_GETSELFROMPOINT, (WPARAM) (yClient << 16) + xClient, (LPARAM) pPos));
}

int CM_SelectLine(HWND hWnd, int nLine, int bMakeVisible)
{
    return(SendMessage(hWnd, CMM_SELECTLINE, (WPARAM) nLine, (LPARAM) bMakeVisible));
}

int CM_HitTest(HWND hWnd, int xClient, int yClient)
{
    return(SendMessage(hWnd, CMM_HITTEST, (WPARAM) (xClient << 16) + yClient, 0));
}

int CM_EnableDragDrop(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEDRAGDROP, (WPARAM) bEnable, 0));
}

int CM_IsDragDropEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISDRAGDROPENABLED, 0, 0));
}

int CM_EnableSplitter(HWND hWnd, int bHorz, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLESPLITTER, (WPARAM) bHorz, (LPARAM) bEnable));
}

int CM_IsSplitterEnabled(HWND hWnd, int bHorz)
{
    return(SendMessage(hWnd, CMM_ISSPLITTERENABLED, (WPARAM) bHorz, 0));
}

int CM_EnableColumnSel(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLECOLUMNSEL, (WPARAM) bEnable, 0));
}

int CM_IsColumnSelEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISCOLUMNSELENABLED, 0, 0));
}

int CM_EnableGlobalProps(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEGLOBALPROPS, (WPARAM) bEnable, 0));
}

int CM_IsGlobalPropsEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISGLOBALPROPSENABLED, 0, 0));
}

int CM_SetDlgParent(HWND hWnd, HWND hwndParent)
{
    return(SendMessage(hWnd, CMM_SETDLGPARENT, (WPARAM) hwndParent, 0));
}

int CM_EnableSelBounds(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLESELBOUNDS, (WPARAM) bEnable, 0));
}

int CM_IsSelBoundsEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISSELBOUNDSENABLED, 0, 0));
}

int CM_SetFontStyles(HWND hWnd, CM_FONTSTYLES *pFontStyles)
{
    return(SendMessage(hWnd, CMM_SETFONTSTYLES, 0, (LPARAM) pFontStyles));
}

int CM_GetFontStyles(HWND hWnd, CM_FONTSTYLES *pFontStyles)
{
    return(SendMessage(hWnd, CMM_GETFONTSTYLES, 0, (LPARAM) pFontStyles));
}

int CM_SetItemData(HWND hWnd, int nLine, int lParam)
{
    return(SendMessage(hWnd, CMM_SETITEMDATA, (WPARAM) nLine, (LPARAM) lParam));
}

int CM_GetItemData(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETITEMDATA, (WPARAM) nLine, 0));
}

int CM_SetLineStyle(HWND hWnd, int nLine, int dwStyle)
{
    return(SendMessage(hWnd, CMM_SETLINESTYLE, (WPARAM) nLine, (LPARAM) dwStyle));
}

int CM_GetLineStyle(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETLINESTYLE, (WPARAM) nLine, 0));
}

int CM_SetBookmark(HWND hWnd, int nLine, int bEnable)
{
    return(SendMessage(hWnd, CMM_SETBOOKMARK, (WPARAM) nLine, (LPARAM) bEnable));
}

int CM_GetBookmark(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETBOOKMARK, (WPARAM) nLine, 0));
}

int CM_SetAllBookmarks(HWND hWnd, int nCount, int pdwLines)
{
    return(SendMessage(hWnd, CMM_SETALLBOOKMARKS, (WPARAM) nCount, (LPARAM) pdwLines));
}

int CM_GetAllBookmarks(HWND hWnd, int pdwLines)
{
    return(SendMessage(hWnd, CMM_GETALLBOOKMARKS, 0, (LPARAM) pdwLines));
}

int CM_SetBreakpoint(HWND hWnd, int nLine, int bEnable)
{
    return(SendMessage(hWnd, CMM_SETBREAKPOINT, (WPARAM) nLine, (LPARAM) bEnable));
}

int CM_GetBreakpoint(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETBREAKPOINT, (WPARAM) nLine, 0));
}

int CM_SetAllBreakpoints(HWND hWnd, int nCount, int pdwLines)
{
    return(SendMessage(hWnd, CMM_SETALLBREAKPOINTS, (WPARAM) nCount, (LPARAM) pdwLines));
}

int CM_GetAllBreakpoints(HWND hWnd, int pdwLines)
{
    return(SendMessage(hWnd, CMM_GETALLBREAKPOINTS, 0, (LPARAM) pdwLines));
}

int CM_SetLineNumbering(HWND hWnd, CM_LINENUMBERING *pNumbering)
{
    return(SendMessage(hWnd, CMM_SETLINENUMBERING, 0, (LPARAM) pNumbering));
}

int CM_GetLineNumbering(HWND hWnd, CM_LINENUMBERING *pNumbering)
{
    return(SendMessage(hWnd, CMM_GETLINENUMBERING, 0, (LPARAM) pNumbering));
}

int CM_PosFromChar(HWND hWnd, CM_POSITION *pPos, RECT *pRect)
{
    return(SendMessage(hWnd, CMM_POSFROMCHAR, (WPARAM) pPos, (LPARAM) pRect));
}

int CM_EnableHideSel(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEHIDESEL, (WPARAM) bEnable, 0));
}

int CM_IsHideSelEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISHIDESELENABLED, 0, 0));
}

int CM_SetHighlightedLine(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_SETHIGHLIGHTEDLINE, (WPARAM) nLine, 0));
}

int CM_GetHighlightedLine(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETHIGHLIGHTEDLINE, 0, 0));
}

int CM_EnableNormalizeCase(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLENORMALIZECASE, (WPARAM) bEnable, 0));
}

int CM_IsNormalizeCaseEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISNORMALIZECASEENABLED, 0, 0));
}

int CM_SetDivider(HWND hWnd, int nLine, int bEnable)
{
    return(SendMessage(hWnd, CMM_SETDIVIDER, (WPARAM) nLine, (LPARAM) bEnable));
}

int CM_GetDivider(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETDIVIDER, nLine, 0));
}

int CM_EnableOvertypeCaret(HWND hWnd, int bEnable)
{
    return(SendMessage(hWnd, CMM_ENABLEOVERTYPECARET, (WPARAM) bEnable, 0));
}

int CM_IsOvertypeCaretEnabled(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_ISOVERTYPECARETENABLED, 0, 0));
}

int CM_SetFindText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_SETFINDTEXT, 0, (LPARAM) pszText));
}

int CM_GetFindText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_GETFINDTEXT, 0, (LPARAM) pszText));
}

int CM_SetReplaceText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_SETREPLACETEXT, 0, (LPARAM) pszText));
}

int CM_GetReplaceText(HWND hWnd, char *pszText)
{
    return(SendMessage(hWnd, CMM_GETREPLACETEXT, 0, (LPARAM) pszText));
}
                
int CM_SetImageList(HWND hWnd, HIMAGELIST hImageList)
{
    return(SendMessage(hWnd, CMM_SETIMAGELIST, 0, (LPARAM) hImageList));
}
                
HIMAGELIST CM_GetImageList(HWND hWnd)
{
    return((HIMAGELIST) SendMessage(hWnd, CMM_GETIMAGELIST, 0, 0));
}
                
int CM_SetMarginImages(HWND hWnd, int nLine, int byImages)
{
    return(SendMessage(hWnd, CMM_SETMARGINIMAGES, (WPARAM) nLine, (LPARAM) byImages));
}
                
int CM_GetMarginImages(HWND hWnd, int nLine)
{
    return(SendMessage(hWnd, CMM_GETMARGINIMAGES, (WPARAM) nLine, 0));
}
                
int CM_Print(HWND hWnd, HDC hDC, int dwFlags)
{
    return(SendMessage(hWnd, CMM_PRINT, (WPARAM) hDC, (LPARAM) dwFlags));
}
                
int CM_SetCaretPos(HWND hWnd, int nLine, int nCol)
{
    return(SendMessage(hWnd, CMM_SETCARETPOS, (WPARAM) nLine, (LPARAM) nCol));
}
                
int CM_ViewColToBufferCol(HWND hWnd, int nLine, int nViewCol)
{
    return(SendMessage(hWnd, CMM_VIEWCOLTOBUFFERCOL, (WPARAM) nLine, (LPARAM) nViewCol));
}

int CM_BufferColToViewCol(HWND hWnd, int nLine, int nBufferCol)
{
    return(SendMessage(hWnd, CMM_BUFFERCOLTOVIEWCOL, (WPARAM) nLine, (LPARAM) nBufferCol));
}

int CM_SetBorderStyle(HWND hWnd, int dwStyle)
{
    return(SendMessage(hWnd, CMM_SETBORDERSTYLE, (WPARAM) dwStyle, 0));
}

int CM_GetBorderStyle(HWND hWnd)
{
    return(SendMessage(hWnd, CMM_GETBORDERSTYLE, 0, 0));
}

int CM_SetTokenCallBack(HWND hWnd,int CallBackRoutine)
{
    return(SendMessage(hWnd, CMM_SETTOKENCALLBACK, 0, (LPARAM) CallBackRoutine));
}
