// -----------------------------------------------------------------------
// Text.cpp: Japanese text in the editor of X68IDE
//
// Some sources are Shift-JIS (code page 932). The CodeMax editor keeps
// the bytes of the file as they are; GDI shows them with the code page of
// the font's character set, so with a Shift-JIS font (SHIFTJIS_CHARSET:
// MS Gothic, or another Japanese fixed font) the Japanese comments are
// readable while the bytes stay Shift-JIS. A full-width character is two
// bytes and two columns wide in these fonts, so the columns still match.
// UTF-8 files are shown converted to Shift-JIS and written back as UTF-8
// (with the BOM if they had one) when they are saved.
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
#include "Classes/WALib.h"
#include "Globals.h"
#include "MDI_Form.h"
#include "MsgCodeMax.h"
#include "MDI_Childs.h"
#include "Splitters.h"
#include <string>
#include <set>
#include <vector>

static std::set<std::string> Utf8Files;     // lower case path -> had a BOM: in Bom
static std::set<std::string> Utf8Bom;
static int SjisMode = 1;

static std::string Lower(const std::string &s)
{
    std::string r = s;
    for(size_t i = 0; i < r.size(); i++)
	{
		r[i] = (char) tolower((unsigned char) r[i]);
	}
    return(r);
}

int TextShiftJis(void)
{
    return(SjisMode);
}

static int CALLBACK HasFace(const LOGFONT *Lf, const TEXTMETRIC *Tm, DWORD Type, LPARAM lParam)
{
    *(int *) lParam = 1;
    return(0);
}

// -----------------------------------------------------------------------
// Check if a given font exists
static int FontExists(const char *Face)
{
    LOGFONT Lf;
    HDC hDC = GetDC(NULL);
    int Found = 0;

    memset(&Lf, 0, sizeof(Lf));
    Lf.lfCharSet = SHIFTJIS_CHARSET;
    lstrcpyn(Lf.lfFaceName, Face, LF_FACESIZE);
    EnumFontFamiliesEx(hDC, &Lf, (FONTENUMPROC) HasFace, (LPARAM) &Found, 0);
    ReleaseDC(NULL, hDC);
    return(Found);
}

// -----------------------------------------------------------------------
// The font of the editors
HFONT TextEditorFont(CStr Name, int Size)
{
    LOGFONT Lf;
    HDC hDC;
    static const char *Faces[] =
	{
		"MS Gothic", "IPAGothic", "VL Gothic", "Noto Sans Mono CJK JP", NULL
	};
    int i;

	// No Japanese ?
    if(!FontExists(Name.Get_String()))
	{
		return(GDIObtainFont(Name, Size, hMDIform.hWnd, 0, 0));
	}
    hDC = GetDC(hMDIform.hWnd);
    memset(&Lf, 0, sizeof(Lf));
    Lf.lfHeight = -(int) ((Size * GetDeviceCaps(hDC, LOGPIXELSY)) / 72);
    ReleaseDC(hMDIform.hWnd, hDC);
    Lf.lfWeight = FW_NORMAL;
    Lf.lfCharSet = SHIFTJIS_CHARSET;
    Lf.lfOutPrecision = OUT_OUTLINE_PRECIS;
    Lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    Lf.lfQuality = ANTIALIASED_QUALITY;
    Lf.lfPitchAndFamily = FIXED_PITCH | FF_MODERN;
    // The chosen font when it has Japanese, else a known Japanese fixed font
    if(FontExists(Name.Get_String()))
	{
		lstrcpyn(Lf.lfFaceName, Name.Get_String(), LF_FACESIZE);
	}
    else
    {
        for(i = 0; Faces[i]; i++)
		{
			if(FontExists(Faces[i]))
			{
				lstrcpyn(Lf.lfFaceName, Faces[i], LF_FACESIZE);
				break;
			}
		}
    }
    HFONT h = CreateFontIndirect(&Lf);
    char Msg[200];
    sprintf(Msg, "Editor font: %s, Shift-JIS character set", Lf.lfFaceName[0] ? Lf.lfFaceName : "(any Japanese fixed font)");
	WriteToStatus(Msg);
    return(h);
}

// -----------------------------------------------------------------------
// UTF-8 with at least one multi-byte character (and nothing invalid)
static int IsUtf8(const std::string &s, size_t From)
{
    size_t i = From;
    int Multi = 0;

    while(i < s.size())
    {
        unsigned char c = (unsigned char) s[i];
        int n;
        if(c < 0x80)
		{
			i++;
			continue;
		}
        if((c & 0xE0) == 0xC0 && c >= 0xC2)
		{
			n = 1;
		}
        else if((c & 0xF0) == 0xE0)
		{
			n = 2;
		}
        else if((c & 0xF8) == 0xF0 && c <= 0xF4)
		{
			n = 3;
		}
        else
		{
			return(0);
		}
        for(int k = 1; k <= n; k++)
        {
            if(i + k >= s.size() || ((unsigned char) s[i + k] & 0xC0) != 0x80)
			{
				return(0);
			}
        }
        i += n + 1;
        Multi = 1;
    }
    return(Multi);
}

// -----------------------------------------------------------------------
static std::string Convert(const std::string &s, UINT From, UINT To)
{
    int n;
    std::wstring w;
    std::string r;

    if(s.empty())
	{
		return(s);
	}
    n = MultiByteToWideChar(From, 0, s.c_str(), (int) s.size(), NULL, 0);
    w.resize(n);
    MultiByteToWideChar(From, 0, s.c_str(), (int) s.size(), &w[0], n);
    n = WideCharToMultiByte(To, 0, w.c_str(), (int) w.size(), NULL, 0, NULL, NULL);
    r.resize(n);
    WideCharToMultiByte(To, 0, w.c_str(), (int) w.size(), &r[0], n, NULL, NULL);
    return(r);
}

// -----------------------------------------------------------------------
static std::string ReadAll(const char *Path)
{
    FILE *f = fopen(Path, "rb");
    std::string d;
    char Buf[8192];
    size_t n;

    if(!f)
	{
		return(d);
	}
    while((n = fread(Buf, 1, sizeof(Buf), f)) > 0)
	{
		d.append(Buf, n);
	}
    fclose(f);
    return(d);
}

// -----------------------------------------------------------------------
// load a UTF-8 file converted to the editor's code page; 0 if it is not UTF-8
// (then the editor loads it as it is)
int TextLoadUtf8(HWND hCodeMax, const char *Path)
{
    std::string d = ReadAll(Path), Key = Lower(Path);
    size_t From = 0;
    int Bom = 0;

    Utf8Files.erase(Key);
    Utf8Bom.erase(Key);
    if(d.size() >= 3 && (unsigned char) d[0] == 0xEF && (unsigned char) d[1] == 0xBB && (unsigned char) d[2] == 0xBF)
	{
		From = 3;
		Bom = 1;
	}
    if(!Bom && !IsUtf8(d, 0))
	{
		return(0);
	}
    if(Bom && !IsUtf8(d, 3))
	{
		/* only ASCII after the BOM: still UTF-8 */
	}
	std::string t = Convert(d.substr(From), CP_UTF8, TextShiftJis() ? 932 : CP_ACP), c;
	// the editor wants CR LF line ends (a lone LF hangs CodeMax)
	for(size_t i = 0; i < t.size(); i++)
	{
		if(t[i] == '\n' && (i == 0 || t[i - 1] != '\r')) c += '\r';
		c += t[i];
	}
	t = c;
	CM_SetText(hCodeMax, (char *) t.c_str());
	CM_SetModified(hCodeMax, 0);
	Utf8Files.insert(Key);
	if(Bom)
	{
		Utf8Bom.insert(Key);
	}
	WriteToStatus((CStr) (char *) (std::string("UTF-8 file: shown as ") + (TextShiftJis() ? "Shift-JIS" : "ANSI") + ", saved as UTF-8 again: " + Path).c_str());
	return(1);
}

// -----------------------------------------------------------------------
// after the editor saved a file: back to UTF-8 when it was UTF-8
void TextAfterSave(const char *Path)
{
    std::string Key = Lower(Path);
    std::string d, u;
    FILE *f;

    if(!Utf8Files.count(Key)) return;
    d = ReadAll(Path);
    u = Convert(d, TextShiftJis() ? 932 : CP_ACP, CP_UTF8);
    if(Utf8Bom.count(Key)) u = "\xEF\xBB\xBF" + u;
    f = fopen(Path, "wb");
    if(!f)
	{
		return;
	}
    fwrite(u.data(), 1, u.size(), f);
    fclose(f);
}

// -----------------------------------------------------------------------
// Refresh the font for all childs or a given CodeMax hWnd
void TextReFont(HWND hWnd)
{
	if(CurFontHandle != 0) DeleteObject(CurFontHandle);
    CurFontHandle = TextEditorFont(CurFontName, CurFontSize);
    if(hWnd)
    {
        SetCodeMaxFontRedraw(hWnd);
        CM_ExecuteCmd(hWnd, CMD_UPDATECARETPOSITION, 0);
    }
    else
    {
        // All opened documents
        if(NbForms != 0) ChReFontAllChilds(hMDIform.hClient);
    }
}
