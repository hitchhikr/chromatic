// -----------------------------------------------------------------------
#ifndef _TEXT_H_
#define _TEXT_H_

int TextShiftJis(void);
HFONT TextEditorFont(CStr Name, long Size);
int TextLoadUtf8(HWND hCodeMax, const char *Path);
void TextAfterSave(const char *Path);
void TextReFont(void);

#endif
