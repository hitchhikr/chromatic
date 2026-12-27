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
// MsgCodeMax.h: declaration of used variables / structures for MsgCodeMax.cpp
// -----------------------------------------------------------------------

#ifndef _MSGCODEMAX_H_
#define _MSGCODEMAX_H_

// -----------------------------------------------------------------------
// Structures
typedef struct _CM_LANGUAGE
{
    int dwStyle;
    BOOL bIsCaseSensitive;
    LPCTSTR pszKeywords;
    LPCTSTR pszOperators;
    LPCTSTR pszSingleLineComments;
    LPCTSTR pszMultiLineComments1;
    LPCTSTR pszMultiLineComments2;
    LPCTSTR pszScopeKeywords1;
    LPCTSTR pszScopeKeywords2;
    LPCTSTR pszStringDelims;
    TCHAR chEscape;
    TCHAR chTerminator;
    LPCTSTR pszTagElementNames;
    LPCTSTR pszTagAttributeNames;
    LPCTSTR pszTagEntities;
    LPCTSTR pszExtra1;
    LPCTSTR pszExtra2;
    LPCTSTR pszExtra3;
    int dwHighLightNbrs;

    // *** Added this to primary struct
    LPCTSTR pszLanguageName;
    LPCTSTR pszHelpFileA;
    LPCTSTR pszHelpFileB;
    LPCTSTR pszHelpFileC;
    LPCTSTR pszHelpFileD;
    LPCTSTR pszHelpFileE;
    LPCTSTR pszExtensions;
    LPCTSTR pszProcEntry;
    LPCTSTR pszEndpEntry;
    LPCTSTR pszGUIDEntry;
    LPCTSTR pszIncludeEntry;
    int pszDoubleSlash;
    int pszInterlaceProc;
    LPCTSTR pszOpenBlockProc;
    LPCTSTR pszCloseBlockProc;
    int pszOrphanBlock;
    LPCTSTR pszFileName;
    LPCTSTR pszHelpFileF;
    LPCTSTR pszHelpFileG;
    LPCTSTR pszHelpFileH;
    LPCTSTR pszIncludeName;
    LPCTSTR pszIncludeNameFoot;
    LPCTSTR pszHexType;
    LPCTSTR pszBinType;
} CM_LANGUAGE;

typedef struct _CM_MACRO
{
	char sMacroName[21];
	LPBYTE Buffer;
} CM_MACRO;

// Color settings for CMM_GETCOLORS and CMM_SETCOLORS
// Note:  Use CLR_INVALID on background colors to specify transparent
//        (text) or appropriate control panel setting
typedef struct _CM_COLORS
{
    // window background color
    COLORREF crWindow;
    // left margin background color
    COLORREF crLeftMargin;
    // bookmark foreground color
    COLORREF crBookmark;
    // bookmark background color
    COLORREF crBookmarkBk;
    // breakpoint foreground color
    COLORREF crBreakpoint;
    // breakpoint background color
    COLORREF crBreakpointBk;
    // plain text foreground color
    COLORREF crText;
    // plain text background color
    COLORREF crTextBk;
    // numeric literal foreground color
    COLORREF crNumber;
    // numeric literal background color
    COLORREF crNumberBk;
    // keyword foreground color
    COLORREF crKeyword;
    // keyword background color
    COLORREF crKeywordBk;
    // operator foreground color
    COLORREF crOperator;
    // operator background color
    COLORREF crOperatorBk;
    // scope keyword foreground color
    COLORREF crScopeKeyword;
    // scope keyword background color
    COLORREF crScopeKeywordBk;
    // comment foreground color
    COLORREF crComment;
    //comment background color
    COLORREF crCommentBk;
    // string foreground color
    COLORREF crString;
    // string background color
    COLORREF crStringBk;
    // plain tag text foreground color
    COLORREF crTagText;
    // plain tag text background color
    COLORREF crTagTextBk;
    // tag entity foreground color
    COLORREF crTagEntity;
    // tag entity background color
    COLORREF crTagEntityBk;
    // tag element name foreground color
    COLORREF crTagElementName;
    // tag element name background color
    COLORREF crTagElementNameBk;
    // tag attribute name foreground color
    COLORREF crTagAttributeName;
    // tag attribute name background color
    COLORREF crTagAttributeNameBk;
    // line number foreground color
    COLORREF crLineNumber;
    // line number background color
    COLORREF crLineNumberBk;
    // line number separate line color
    COLORREF crHDividerLines;
    // left margin separate line color
    COLORREF crVDividerLines;
    // highlighted line color
    COLORREF crHighlightedLine;
    COLORREF crExtra1;
    COLORREF crExtra1Bk;
    COLORREF crExtra2;
    COLORREF crExtra2Bk;
    COLORREF crExtra3;
    COLORREF crExtra3Bk;
} CM_COLORS;

// Font style settings for CMM_GETFONTSTYLES and CMM_SETFONTSTYLES
// each byte value is one of the CM_FONT_XXX values listed below
// this declaration
typedef struct _CM_FONTSTYLES
{
    // plain text font style
    BYTE byText;
    // numeric literal font style
    BYTE byNumber;
    // keyword font style
    BYTE byKeyword;
    // operator font style
    BYTE byOperator;
    // scope keyword font style
    BYTE byScopeKeyword;
    // comment font style
    BYTE byComment;
    // string font style
    BYTE byString;
    // plain tag text font style
    BYTE byTagText;
    // tag entity font style
    BYTE byTagEntity;
    // tag element name font style
    BYTE byTagElementName;
    // tag attribute name font style
    BYTE byTagAttributeName;
    BYTE byExtra1;
    BYTE byExtra2;
    BYTE byExtra3;
    // line number font style
    BYTE byLineNumber;
} CM_FONTSTYLES;

// Text position indicators
typedef struct _CM_POSITION
{
    // zero-based line number
    int nLine;
    // zero-based *buffer* column number
    int nCol;
} CM_POSITION;

typedef struct _CM_RANGE
{
    // the anchor
    CM_POSITION posStart;
    // the extension (if same as anchor, selection is empty)
    CM_POSITION posEnd;
    // TRUE if is a column selection, FALSE if paragragh selection
    BOOL bColumnSel;
} CM_RANGE;

// Hot key descriptor
typedef struct _CM_HOTKEY
{
    // 1st keystroke's modifiers (combination of HOTKEYF_ALT, HOTKEYF_SHIFT, HOTKEYF_CONTROL)
    BYTE byModifiers1;
    // 1st keystroke's virtkey (e.g. Ctrl + 'A')
    UINT nVirtKey1;
    // 2nd keystroke's modifiers (combination of HOTKEYF_ALT, HOTKEYF_SHIFT, HOTKEYF_CONTROL)
    BYTE byModifiers2;
    // 2nd keystroke's virtkey (e.g. Ctrl + 'A')
    UINT nVirtKey2;
} CM_HOTKEY;

// CMN_DRAWLINE notification data passed to parent window
typedef struct _CM_DRAWLINEDATA
{
    // standard notification data
    NMHDR hdr;
    // device context to draw with, clipped to current paint area
    HDC hDC;
    // bounds of line, excluding left margin region.
    RECT rcLine;
    // line number to draw
    int nLine;
    // leftmost visible col
    int nLeftCol;
    // rightmost visible col
    int nRightCol;
    // itemdata associated with the line (CMM_SETITEMDATA)
    LPARAM lParam;
    // line style bits (CML_XXX)
    int dwStyle;
} CM_DRAWLINEDATA;

// CMN_DELETELINE notification data passed to parent window
typedef struct _CM_DELETELINEDATA
{
    // standard notification data
    NMHDR hdr;
    // line that is about to be deleted
    int nLine;
    // itemdata associated with the line (CMM_SETITEMDATA)
    LPARAM lParam;
} CM_DELETELINEDATA;

// CMN_CMDFAILURE notification data passed to parent window
typedef struct _CM_CMDFAILUREDATA
{
    // standard notification data
    NMHDR hdr;
    // CMD_XXX command that failed
    WORD wCmd;
    // CMDERR_XXX failure code
    int dwErr;
} CM_CMDFAILUREDATA;

// CMN_REGISTEREDCMD notification data passed to parent window
typedef struct _CM_REGISTEREDCMDDATA
{
    // standard notification data
    NMHDR hdr;
    // registered command to be executed
    WORD wCmd;
} CM_REGISTEREDCMDDATA;

typedef struct _CM_KEYDATA
{
    // standard notification data
    NMHDR hdr;
    // virtkey if CMN_KEYUP or CMN_KEYDOWN.  Ascii code if CMN_KEYPRESS
    int nKeyCode;
    // bitfield of: CM_KEY_SHIFT, CM_KEY_CTRL, and/or CM_KEY_ALT
    int nKeyModifier;
} CM_KEYDATA;

typedef struct _CM_MOUSEDATA
{
    // standard notification data
    NMHDR hdr;
    // position of mouse (client coordinates)
    POINT pt;
    // bitfield of: CM_BTN_LEFT, CM_BTN_RIGHT, and/or CM_BTN_MIDDLE
    int nButton;
    // bitfield of: CM_KEY_SHIFT, CM_KEY_CTRL, and/or CM_KEY_ALT
    int nKeyModifier;
} CM_MOUSEDATA;

// CMN_FINDWRAPPED notification data passed to parent window
typedef struct _CM_FINDWRAPPEDDATA
{
    // standard notification data
    NMHDR hdr;
    // the command being executed
    WORD wCmd;
    // TRUE if wrapped while searching forward, FALSE if searching backward
    BOOL bForward;
} CM_FINDWRAPPEDDATA;

typedef struct _CM_LINENUMBERING
{
    // TRUE to enable, FALSE to disable
    BOOL bEnabled;
    // # of line at top of buffer (line 0)
    UINT nStartAt;
    // CM_DECIMAL, CM_HEXADECIMAL, CM_OCTAL, or CM_BINARY
    int dwStyle;
    // Complement Hexadecmal numbers of not
    BOOL bComplementHexa;
} CM_LINENUMBERING;

// -----------------------------------------------------------------------
// Variables
extern HMODULE hCodeMax;
extern void (* hCodeMaxCMRegisterControl) (int, int);
extern void (* hCodeMaxCMUnregisterControl) (void);
extern void (* hCodeMaxCMRegisterLanguage) (char *, CM_LANGUAGE *);
extern void (* hCodeMaxCMUnRegisterLanguage) (char *);
extern void (* hCodeMaxCMRegisterCommand) (int, char *, char *);
extern void (* hCodeMaxCMRegisterHotKey) (int, int);
extern int (* hCodeMaxCMGetMacro) (int, CM_MACRO *);
extern int (* hCodeMaxCMSetMacro) (int, CM_MACRO *);

// -----------------------------------------------------------------------
// Functions declarations
void InitCodeMax(HINSTANCE hInst);
void UnInitCodeMax(void);
HWND CreateCodeMax(int CMLeft, int CMTop, int CMWidth, int CMHeight, HWND hParent, HINSTANCE hInst, int Maximize);
int CM_SetLanguage(HWND hWnd, char *pszName);
int CM_GetLanguage(HWND hWnd, char *pszName);
int CM_EnableColorSyntax(HWND hWnd, int bEnable);
int CM_IsColorSyntaxEnabled(HWND hWnd);
int CM_OpenFile(HWND hWnd, char *pszFileName);
int CM_InsertFile(HWND hWnd, char *pszFileName, CM_RANGE *pPos);
int CM_InsertText(HWND hWnd, char *pszText, CM_RANGE *pPos);
int CM_InsertTextLng(HWND hWnd, int pszText, CM_RANGE *pPos);
int CM_SetText(HWND hWnd, char *pszText);
int CM_SetTextLng(HWND hWnd, int pszText);
int CM_SetColors(HWND hWnd, CM_COLORS *pColors);
int CM_GetColors(HWND hWnd, CM_COLORS *pColors);
int CM_EnableWhitespaceDisplay(HWND hWnd, int bEnable);
int CM_IsWhitespaceDisplayEnabled(HWND hWnd);
int CM_EnableTabExpand(HWND hWnd, int bEnable);
int CM_IsTabExpandEnabled(HWND hWnd);
int CM_EnableSmoothScrolling(HWND hWnd, int bEnable);
int CM_IsSmoothScrollingEnabled(HWND hWnd);
int CM_SetTabSize(HWND hWnd, int nTabSize);
int CM_GetTabSize(HWND hWnd);
int CM_SetReadOnly(HWND hWnd, int bReadOnly);
int CM_IsReadOnly(HWND hWnd);
int CM_EnableLineToolTips(HWND hWnd, int bEnable);
int CM_IsLineToolTipsEnabled(HWND hWnd);
int CM_EnableLeftMargin(HWND hWnd, int bEnable);
int CM_IsLeftMarginEnabled(HWND hWnd);
int CM_SaveFile(HWND hWnd, char *pszFileName, int bClearUndo);
int CM_ReplaceText(HWND hWnd, char *pszText, CM_RANGE *pRange);
int CM_ReplaceLine(HWND hWnd, char *pszText, int nLine);
int CM_ReplaceTextAll(HWND hWnd, char *pszText);
int CM_GetTextLengthAll(HWND hWnd, int bLogical);
int CM_GetTextLength(HWND hWnd, CM_RANGE *pRange, int bLogical);
int CM_GetText(HWND hWnd, char *pszBuff, CM_RANGE *pRange);
int CM_GetTextLng(HWND hWnd, int pszBuff, CM_RANGE *pRange);
int CM_GetTextAll(HWND hWnd, char *pszBuff);
int CM_GetTextAllLng(HWND hWnd, int pszBuff);
int CM_GetLineCount(HWND hWnd);
int CM_GetLine(HWND hWnd, int nLine, char *pszBuff);
int CM_GetLineLength(HWND hWnd, int nLine, int bLogical);
int CM_GetWord(HWND hWnd, char *pszBuff, CM_POSITION *pPos);
int CM_GetWordLength(HWND hWnd, CM_POSITION *pPos, int bLogical);
int CM_AddText(HWND hWnd, char *pszText);
int CM_DeleteLine(HWND hWnd, int nLine);
int CM_InsertLine(HWND hWnd, int nLine, char *pszText);
int CM_GetSel(HWND hWnd, CM_RANGE *pRange, int bNormalized);
int CM_SetSel(HWND hWnd, CM_RANGE *pRange, int bMakeVisible);
int CM_DeleteSel(HWND hWnd);
int CM_ReplaceSel(HWND hWnd, char *pszText);
int CM_ReplaceSelLng(HWND hWnd, int pszText);
int CM_ExecuteCmd(HWND hWnd, int wCmd, int dwCmdData);
int CM_SetSplitterPos(HWND hWnd, int bHorz, int nPos);
int CM_GetSplitterPos(HWND hWnd, int bHorz);
int CM_SetAutoIndentMode(HWND hWnd, int nMode);
int CM_GetAutoIndentMode(HWND hWnd);
int CM_CanUndo(HWND hWnd);
int CM_CanRedo(HWND hWnd);
int CM_Redo(HWND hWnd);
int CM_Undo(HWND hWnd);
int CM_ClearUndoBuffer(HWND hWnd);
int CM_CanCut(HWND hWnd);
int CM_CanCopy(HWND hWnd);
int CM_CanPaste(HWND hWnd);
int CM_Cut(HWND hWnd);
int CM_Copy(HWND hWnd);
int CM_Paste(HWND hWnd);
int CM_RecordMacro(HWND hWnd, int bEnable);
int CM_PlayMacro(HWND hWnd, int nMacro);
int CM_IsRecordingMacro(HWND hWnd);
int CM_IsPlayingMacro(HWND hWnd);
int CM_SetUndoLimit(HWND hWnd, int nLimit);
int CM_GetUndoLimit(HWND hWnd);
int CM_IsModified(HWND hWnd);
int CM_SetModified(HWND hWnd, int bModified);
int CM_EnableOvertype(HWND hWnd, int bEnable);
int CM_IsOvertypeEnabled(HWND hWnd);
int CM_EnableCaseSensitive(HWND hWnd, int bEnable);
int CM_IsCaseSensitiveEnabled(HWND hWnd);
int CM_EnablePreserveCase(HWND hWnd, int bEnable);
int CM_IsPreserveCaseEnabled(HWND hWnd);
int CM_EnableWholeWord(HWND hWnd, int bEnable);
int CM_IsWholeWordEnabled(HWND hWnd);
int CM_EnableRegExp(HWND hWnd, int bEnable);
int CM_IsRegExpEnabled(HWND hWnd);
int CM_SetTopIndex(HWND hWnd, int nView, int nLine);
int CM_GetTopIndex(HWND hWnd, int nView);
int CM_GetVisibleLineCount(HWND hWnd, int nView, int bFullyVisible);
int CM_EnableCRLF(HWND hWnd, int bEnable);
int CM_IsCRLFEnabled(HWND hWnd);
int CM_SetFontOwnership(HWND hWnd, int bEnable);
int CM_GetFontOwnership(HWND hWnd);
int CM_GetCurrentView(HWND hWnd);
int CM_SetCurrentView(HWND hWnd, int nLine);
int CM_GetViewCount(HWND hWnd);
int CM_ShowScrollBar(HWND hWnd, int bHorz, int bShow);
int CM_HasScrollBar(HWND hWnd, int bHorz);
int CM_GetSelFromPoint(HWND hWnd, int yClient, int xClient, CM_POSITION *pPos);
int CM_SelectLine(HWND hWnd, int nLine, int bMakeVisible);
int CM_HitTest(HWND hWnd, int xClient, int yClient);
int CM_EnableDragDrop(HWND hWnd, int bEnable);
int CM_IsDragDropEnabled(HWND hWnd);
int CM_EnableSplitter(HWND hWnd, int bHorz, int bEnable);
int CM_IsSplitterEnabled(HWND hWnd, int bHorz);
int CM_EnableColumnSel(HWND hWnd, int bEnable);
int CM_IsColumnSelEnabled(HWND hWnd);
int CM_EnableGlobalProps(HWND hWnd, int bEnable);
int CM_IsGlobalPropsEnabled(HWND hWnd);
int CM_SetDlgParent(HWND hWnd, HWND hwndParent);
int CM_EnableSelBounds(HWND hWnd, int bEnable);
int CM_IsSelBoundsEnabled(HWND hWnd);
int CM_SetFontStyles(HWND hWnd, CM_FONTSTYLES *pFontStyles);
int CM_GetFontStyles(HWND hWnd, CM_FONTSTYLES *pFontStyles);
int CM_SetItemData(HWND hWnd, int nLine, int lParam);
int CM_GetItemData(HWND hWnd, int nLine);
int CM_SetLineStyle(HWND hWnd, int nLine, int dwStyle);
int CM_GetLineStyle(HWND hWnd, int nLine);
int CM_SetBookmark(HWND hWnd, int nLine, int bEnable);
int CM_GetBookmark(HWND hWnd, int nLine);
int CM_SetAllBookmarks(HWND hWnd, int nCount, int pdwLines);
int CM_GetAllBookmarks(HWND hWnd, int pdwLines);
int CM_SetBreakpoint(HWND hWnd, int nLine, int bEnable);
int CM_GetBreakpoint(HWND hWnd, int nLine);
int CM_SetAllBreakpoints(HWND hWnd, int nCount, int pdwLines);
int CM_GetAllBreakpoints(HWND hWnd, int pdwLines);
int CM_SetLineNumbering(HWND hWnd, CM_LINENUMBERING *pNumbering);
int CM_GetLineNumbering(HWND hWnd, CM_LINENUMBERING *pNumbering);
int CM_PosFromChar(HWND hWnd, CM_POSITION *pPos, RECT *pRect);
int CM_EnableHideSel(HWND hWnd, int bEnable);
int CM_IsHideSelEnabled(HWND hWnd);
int CM_SetHighlightedLine(HWND hWnd, int nLine);
int CM_GetHighlightedLine(HWND hWnd);
int CM_EnableNormalizeCase(HWND hWnd, int bEnable);
int CM_IsNormalizeCaseEnabled(HWND hWnd);
int CM_SetDivider(HWND hWnd, int nLine, int bEnable);
int CM_GetDivider(HWND hWnd, int nLine);
int CM_EnableOvertypeCaret(HWND hWnd, int bEnable);
int CM_IsOvertypeCaretEnabled(HWND hWnd);
int CM_SetFindText(HWND hWnd, char *pszText);
int CM_GetFindText(HWND hWnd, char *pszText);
int CM_SetReplaceText(HWND hWnd, char *pszText);
int CM_GetReplaceText(HWND hWnd, char *pszText);
int CM_SetImageList(HWND hWnd, HIMAGELIST hImageList);
HIMAGELIST CM_GetImageList(HWND hWnd);
int CM_SetMarginImages(HWND hWnd, int nLine, int byImages);
int CM_GetMarginImages(HWND hWnd, int nLine);
int CM_Print(HWND hWnd, HDC hDC, int dwFlags);
int CM_SetCaretPos(HWND hWnd, int nLine, int nCol);
int CM_ViewColToBufferCol(HWND hWnd, int nLine, int nViewCol);
int CM_BufferColToViewCol(HWND hWnd, int nLine, int nBufferCol);
int CM_SetBorderStyle(HWND hWnd, int dwStyle);
int CM_GetBorderStyle(HWND hWnd);
int CM_SetTokenCallBack(HWND hWnd,int CallBackRoutine);

#endif
