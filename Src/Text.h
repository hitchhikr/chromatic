// -----------------------------------------------------------------------
#ifndef _TEXT_H_
#define _TEXT_H_

int Text_ShiftJis(void);
void Text_Refont(void);
HFONT Text_EditorFont(CStr Name, long Size);
int Text_LoadUtf8(HWND hCodeMax, const char *Path);
void Text_AfterSave(const char *Path);

#endif
