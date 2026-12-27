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
// AddIns.cpp: AddIns core handling
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
// Includes
#include "Classes/WALib.h"
#include "Classes/WALib_WinSock.h"
#include "AddIns.h"
#include "Globals.h"
#include "MiscFunctions.h"
#include "Menus.h"
#include "MDI_Childs.h"
#include "MDI_Form.h"
#include "Languages.h"
#include "CmdMenus.h"
#include "ProjectsBuilder.h"
#include "ConstCodeMax.h"
#include "ConstRes.h"
#include "Main.h"
#include "Toolbars.h"
#include "Splitters.h"
#include "Statusbar.h"
#include "ImageLists.h"
#include "Dlg_Args.h"
#include "Dlg_Addins.h"
#include "Dlg_EnterValue.h"

// -----------------------------------------------------------------------
// Variables
CList <HMODULE> AddInsDLL;
CList <HMODULE> OldAddInsDLL;
CList <char *> AddInsFiles;
CList <int> LoadedAddIns;
CList <int> RunningAddIns;
CList <int> OldRunningAddIns;
CList <char *> OldAddInsFiles;
CList <char *> AddInsDescriptions;
CList <FARPROC> AddInsLoad;
CList <FARPROC> AddInsUnLoad;
CList <FARPROC> AddInsMenu;
CHROMATICLIB AddInLib;

CList <int> MDICreateHooks;
CList <DLGPROC> MDIHooks;
CList <DLGPROC> MDIClientHooks;
CList <int> ChildCreateHooks;
CList <DLGPROC> ChildHooks;
CList <DLGPROC> CodeMaxHooks;
CList <int> MDICreateHooksNbr;
CList <int> MDIHooksNbr;
CList <int> MDIClientHooksNbr;
CList <int> ChildCreateHooksNbr;
CList <int> ChildHooksNbr;
CList <int> CodeMaxHooksNbr;

//CList String_Garbage;

int HookNbr;

void (CALLBACK *CurCustChildInit)(HWND hwnd);
WNDPROC CurCustChildProc;
CStr CurCustChildTitle;

// -----------------------------------------------------------------------
// Functions declarations
void CALLBACK CustChildWinInitProc(HWND hWnd);
LRESULT CALLBACK CustChildWinProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// -----------------------------------------------------------------------
// Fill the AddIns arrays with dll names and attributes
void FillAddInsArrays(void)
{
    int i = 0;
    int NbrAddin = 0;
    CStr AddInFileName;
    CStr AddInLoaded;
    CStr AddInRunning;
    HMODULE AddInLibMod = 0;
    FARPROC AddInDesc = 0;
    FARPROC AddInAuth = 0;
    FARPROC AddInVers = 0;
    FARPROC AddInLoad = 0;
    FARPROC AddInUnload = 0;
    FARPROC AddInMenu = 0;
    CStr Auth;
    CStr Description;
    CStr BufString;

    AddInsFiles.Erase();
    AddInsDescriptions.Erase();
    LoadedAddIns.Erase();
    AddInsLoad.Erase();
    AddInsUnLoad.Erase();
    AddInsMenu.Erase();
    RunningAddIns.Erase();
    AddInsDLL.Erase();
    
    NbrAddin = 0;
    for(i = 0; i <= 999; i++)
    {
        AddInFileName = &IniReadKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInLoaded = &IniReadKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInRunning = &IniReadKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        if(AddInFileName.Len() == 0) break;
        BufString = Dirs[DIR_ADDINS] + (CStr) "\\" + (CStr) AddInFileName;
        AddInLibMod = LoadLibrary(BufString.Get_String());
        if(AddInLibMod != 0)
        {
            AddInDesc = GetProcAddress(AddInLibMod, "AddInDescription");
            AddInAuth = GetProcAddress(AddInLibMod, "AddInAuthor");
            AddInVers = GetProcAddress(AddInLibMod, "AddInVersion");
            AddInLoad = GetProcAddress(AddInLibMod, "AddInLoad");
            AddInUnload = GetProcAddress(AddInLibMod, "AddInUnLoad");
            AddInMenu = GetProcAddress(AddInLibMod, "AddInMenu");
            // We need all procedures to run it correctly
            if(AddInAuth != 0 && AddInVers != 0 && AddInDesc != 0 && AddInLoad != 0 && AddInUnload != 0 && AddInMenu != 0)
            {
                // Register dll name
                AddInsDLL.Add(AddInLibMod);
                AddInsFiles.Add(AddInFileName.Get_String());
                AddInsDescriptions.Add(GetDLLDescription(AddInFileName, AddInDesc).Get_String());
                // Register loaded state
                if(_strcmpi(AddInLoaded.Get_String(), "1") == 0) LoadedAddIns.Add(1L);
                else LoadedAddIns.Add(0L);
                if(_strcmpi(AddInRunning.Get_String(), "1") == 0) RunningAddIns.Add(1L);
                else RunningAddIns.Add(0L);
                AddInsLoad.Add(AddInLoad);
                AddInsUnLoad.Add(AddInUnload);
                AddInsMenu.Add(AddInMenu);
                IniDeleteKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
                IniDeleteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
                IniDeleteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
                IniWriteKey("AddIns", "File" + (CStr) StringNumberComplement(NbrAddin, 3).Get_String(), AddInFileName, MainIniFile);
                IniWriteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(NbrAddin, 3).Get_String(), AddInLoaded, MainIniFile);
                IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(NbrAddin, 3).Get_String(), AddInRunning, MainIniFile);
                NbrAddin++;
            }
            else
            {
                IniDeleteKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
                IniDeleteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
                IniDeleteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            }
        }
        else
        {
            IniDeleteKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        }
    }
}

// -----------------------------------------------------------------------
// Refresh the AddIns arrays with dll names and attributes
void ReFillAddInsArrays(void)
{
    int i = 0;
    int k = 0;
    int Revk = 0;
    int DllNewHandle = 0;
    CStr AddInFileName;
    CStr AddInLoaded;
    CStr AddInRunning;
    HMODULE AddInLibMod = 0;
    FARPROC AddInDesc = 0;
    FARPROC AddInAuth = 0;
    FARPROC AddInVers = 0;
    FARPROC AddInLoad = 0;
    FARPROC AddInUnload = 0;
    FARPROC AddInMenu = 0;
    CStr Auth;
    CStr Description;
    int NbrAddins = 0;
    int HandlePos = 0;
    CStr BufString;

    AddInsFiles.Erase();
    AddInsDescriptions.Erase();
    LoadedAddIns.Erase();
    AddInsLoad.Erase();
    AddInsUnLoad.Erase();
    AddInsMenu.Erase();
    RunningAddIns.Erase();
    
    for(i = 0; i<= 999; i++)
    {
        AddInFileName = &IniReadKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInLoaded = &IniReadKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInRunning = &IniReadKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        if(AddInFileName.Len() == 0) break;
        // Search if an addin had been added in the directory
        // before displaying the manager.
        DllNewHandle = i;
        HandlePos = SearchOldAddInName(AddInFileName);
        if(HandlePos == -1)
        {
            // Move entries down
            Revk = AddInsDLL.Amount();
            // Handle to be filled with library handle
            // We need to create a new empty entry in the handles table
            AddInsDLL.Add((HMODULE) 0L);
            // Now we can move down the entries (if required)
            // (From top to bottom)
            for(k = DllNewHandle; k < (AddInsDLL.Amount() - 1); k++)
            {
                AddInsDLL.Set(Revk, AddInsDLL.Get(Revk - 1)->Content);
                Revk--;
            }
            // Clear the cache entry (to force load of the dll)
            AddInsDLL.Set(DllNewHandle, 0);
        }
        else
        {
            // Restore old handle
            AddInsDLL.Set(DllNewHandle, OldAddInsDLL.Get(HandlePos)->Content);
        }
        AddInLibMod = AddInsDLL.Get(DllNewHandle)->Content;
        if(AddInLibMod == 0)
        {
            // Reload it
            BufString = Dirs[DIR_ADDINS] + (CStr) "\\" + (CStr) AddInFileName;
            AddInLibMod = LoadLibrary(BufString.Get_String());
            AddInsDLL.Set(DllNewHandle, AddInLibMod);
        }
        AddInDesc = GetProcAddress(AddInLibMod, "AddInDescription");
        AddInAuth = GetProcAddress(AddInLibMod, "AddInAuthor");
        AddInVers = GetProcAddress(AddInLibMod, "AddInVersion");
        AddInLoad = GetProcAddress(AddInLibMod, "AddInLoad");
        AddInUnload = GetProcAddress(AddInLibMod, "AddInUnLoad");
        AddInMenu = GetProcAddress(AddInLibMod, "AddInMenu");
        // We need all procedures to run it correctly
        if(AddInAuth != 0 && AddInVers != 0 && AddInDesc != 0 && AddInLoad != 0 && AddInUnload != 0 && AddInMenu != 0)
        {
            // Register dll name
            AddInsFiles.Add(AddInFileName.Get_String());
            AddInsDescriptions.Add(GetDLLDescription(AddInFileName, AddInDesc).Get_String());
            // Register loaded state
            if(_strcmpi(AddInLoaded.Get_String(), "1") == 0) LoadedAddIns.Add(1L);
            else LoadedAddIns.Add(0L);
            if(_strcmpi(AddInRunning.Get_String(), "1") == 0) RunningAddIns.Add(1L);
            else RunningAddIns.Add(0L);
            AddInsLoad.Add(AddInLoad);
            AddInsUnLoad.Add(AddInUnload);
            AddInsMenu.Add(AddInMenu);
            IniDeleteKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniWriteKey("AddIns", "File" + (CStr) StringNumberComplement(NbrAddins, 3).Get_String(), AddInFileName, MainIniFile);
            IniWriteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(NbrAddins, 3).Get_String(), AddInLoaded, MainIniFile);
            IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(NbrAddins, 3).Get_String(), AddInRunning, MainIniFile);
            NbrAddins++;
        }
        else
        {
            IniDeleteKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
            IniDeleteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        }
    }
    LoadedAddIns.Erase();
    RunningAddIns.Erase();
    for(i = 0; i<= 999; i++)
    {
        AddInFileName = &IniReadKey("AddIns", "File" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInLoaded = &IniReadKey("AddIns", "Loaded" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        AddInRunning = &IniReadKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), MainIniFile);
        if(AddInFileName.Len() == 0) break;
        if(_strcmpi(AddInLoaded.Get_String(), "1") == 0) LoadedAddIns.Add(1L);
        else LoadedAddIns.Add(0L);
        if(_strcmpi(AddInRunning.Get_String(), "1") == 0) RunningAddIns.Add(1L);
        else RunningAddIns.Add(0L);
    }
}

// -----------------------------------------------------------------------
// Start AddIns at startup if necessary
void SetAddInsRunningState(void)
{
    int i = 0;

    for(i = 0; i < AddInsFiles.Amount(); i++)
    {
        // Must run now ?
        if(RunningAddIns.Get(i)->Content == 1)
        {
            if(AddInsLoad.Get(i)->Content != 0)
            {
                if(JumpToAddrArg(AddInsLoad.Get(i)->Content, (int) &AddInLib) == ADDIN_FINISHED)
                {
                    RunningAddIns.Set(i, 0);
                    // Unload it now
                    if(AddInsUnLoad.Get(i)->Content != 0)
                    {
                        JumpToAddr(AddInsUnLoad.Get(i)->Content);
                    }
                    // Stop it for good
                    IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), "0", MainIniFile);
                }
            }
        }
    }
}

// -----------------------------------------------------------------------
// Stop all the running AddIns
void StopAddIns(void)
{
    int i = 0;

    for(i = 0; i < AddInsFiles.Amount(); i++)
    {
        // Must run now ?
        if(RunningAddIns.Get(i)->Content == 1)
        {
            if(AddInsUnLoad.Get(i)->Content != 0)
            {
                JumpToAddr(AddInsUnLoad.Get(i)->Content);
            }
        }
        if(AddInsDLL.Get(i)->Content != 0)
        {
            FreeLibrary(AddInsDLL.Get(i)->Content);
            AddInsDLL.Set(i, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Shutdown an AddIn (Return old running state)
int ShutDownAddIn(int AddInNumber)
{
    int ReturnValue = 0;
    
    // Store old state
    ReturnValue = RunningAddIns.Get(AddInNumber)->Content;
    if(RunningAddIns.Get(AddInNumber)->Content == 1)
    {
        if(AddInsUnLoad.Get(AddInNumber)->Content != 0)
        {
            JumpToAddr(AddInsUnLoad.Get(AddInNumber)->Content);
        }
    }
    if(AddInsDLL.Get(AddInNumber)->Content != 0)
    {
        FreeLibrary(AddInsDLL.Get(AddInNumber)->Content);
        // Dlg_Filters.cpp for more infos
        #ifndef _DEBUG
            CloseHandle((HANDLE) AddInsDLL.Get(AddInNumber)->Content);
        #endif
        AddInsDLL.Set(AddInNumber, 0);
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Restart an AddIn (Must use ShutDownAddIn before)
int RestartAddIn(int AddInNumber)
{
    FARPROC AddInDesc = 0;
    FARPROC AddInAuth = 0;
    FARPROC AddInVers = 0;
    FARPROC AddInLoad = 0;
    FARPROC AddInUnload = 0;
    FARPROC AddInMenu = 0;
    int ReturnValue = 0;
    CStr BufString;

    BufString = Dirs[DIR_ADDINS] + (CStr) "\\" + (CStr) AddInsFiles.Get(AddInNumber)->Content;
    AddInsDLL.Set(AddInNumber, LoadLibrary(BufString.Get_String()));
    if(AddInsDLL.Get(AddInNumber)->Content != 0)
    {
        AddInDesc = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInDescription");
        AddInAuth = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInAuthor");
        AddInVers = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInVersion");
        AddInLoad = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInLoad");
        AddInUnload = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInUnLoad");
        AddInMenu = GetProcAddress(AddInsDLL.Get(AddInNumber)->Content, "AddInMenu");
        
        AddInsDescriptions.Set(AddInNumber, GetDLLDescription(AddInsFiles.Get(AddInNumber)->Content, AddInDesc).Get_String());
        AddInsLoad.Set(AddInNumber, AddInLoad);
        AddInsUnLoad.Set(AddInNumber, AddInUnload);
        AddInsMenu.Set(AddInNumber, AddInMenu);
        if(RunningAddIns.Get(AddInNumber)->Content == 1) RunAddIn(AddInNumber);
        ReturnValue = 1;
        IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(AddInNumber, 3).Get_String(), RunningAddIns.Get(AddInNumber)->Content, MainIniFile);
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Fill the AddIns menu with dll names and attributes
void FillAddInsMenu(void)
{
    int AddInSep = 0;
    int i = 0;

    // Remove them all
    while(DeleteMenu(hEditAddInsMenu, 1, MF_BYPOSITION) != 0)
    {
    }
    for(i = 0; i < AddInsFiles.Amount(); i++)
    {
        // Is it loaded by user ?
        if(LoadedAddIns.Get(i)->Content != 0)
        {
            if(AddInSep == 0)
            {
                MenuAddSeparator(hEditAddInsMenu);
                AddInSep = 1;
            }
            AppendMenu(hEditAddInsMenu, MF_STRING, MENU_ADDINS_IDBASE + MENU_ADDINS_FIRSTADDIN_ID + i, AddInsDescriptions.Get(i)->Content);
        }
    }
}

// -----------------------------------------------------------------------
// Retrieve the index of an AddIn name or -1
int SearchAddInName(CStr AddInName)
{
    int ReturnValue = -1;
    int i = 0;

    for(i = 0; i < AddInsFiles.Amount(); i++)
    {
        if(_strcmpi(AddInsFiles.Get(i)->Content, AddInName.Get_String()) == 0)
        {
            ReturnValue = i;
            break;
        }
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Retrieve the index of an old AddIn name or -1
int SearchOldAddInName(CStr AddInName)
{
    int ReturnValue = -1;
    int i = 0;

    for(i = 0; i < OldAddInsFiles.Amount(); i++)
    {
        if(_strcmpi(OldAddInsFiles.Get(i)->Content, AddInName.Get_String()) == 0)
        {
            ReturnValue = i;
            break;
        }
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Retrieve description of an DLL (AddIn of Filter)
CStr GetDLLDescription(CStr AddInName, FARPROC DescriptionRoutine)
{
    int DescriptionLng = 0;
    int DescriptionLen = 0;
    CStr ReturnValue;
    CStr BufString;

    if(DescriptionRoutine == 0) goto CantGuessDescription;
    DescriptionLng = DescriptionRoutine();
    if(DescriptionLng == 0)
    {
CantGuessDescription:
        // Get filename if no description found
        DescriptionLen = AddInName.Len();
        BufString = &BufString.String(DescriptionLen, 1);
        RtlCopyMemory(BufString.Get_String(), AddInName.Get_String(), DescriptionLen);
    }
    else
    {
        DescriptionLen = strlen((char *) DescriptionLng);
        BufString = &BufString.String(DescriptionLen, 1);
        RtlCopyMemory(BufString.Get_String(), (void *) DescriptionLng, DescriptionLen);
    }
    ReturnValue = BufString;
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Retrieve author name of a DLL (AddIn of Filter)
CStr GetDLLAuthor(FARPROC AuthorRoutine)
{
    int AuthLng = 0;
    int AuthLen = 0;
    CStr ReturnValue;
    CStr BufString;

    if(AuthorRoutine == 0) goto CantGuessAuthor;
    // Should return an author name string or 0
    AuthLng = AuthorRoutine();
    if(AuthLng == 0)
    {
CantGuessAuthor:
        // Get filename if no description found
        AuthLen = strlen("(The unknown coder)");
        BufString = &BufString.String(AuthLen, 1);
        RtlCopyMemory(BufString.Get_String(), (void *) "(The unknown coder)", AuthLen);
    }
    else
    {
        AuthLen = strlen((char *) AuthLng);
        BufString = &BufString.String(AuthLen, 1);
        RtlCopyMemory(BufString.Get_String(), (void *) AuthLng, AuthLen);
    }
    ReturnValue = BufString;
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Retrieve the version of a DLL (AddIn of Filter)
CStr GetDLLVersion(FARPROC VersionRoutine)
{
    int VersLng = 0;
    int VersLen = 0;
    CStr ReturnValue;
    CStr BufString;

    if(VersionRoutine == 0) goto CantGuessVersion;
    // Should return an author name string or 0
    VersLng = VersionRoutine();
    if(VersLng == 0)
    {
CantGuessVersion:
        // Get filename if no description found
        VersLen = strlen("N/A");
        BufString = &BufString.String(VersLen, 1);
        RtlCopyMemory(BufString.Get_String(), (void *) "N/A", VersLen);
    }
    else
    {
        VersLen = strlen((char *) VersLng);
        BufString = &BufString.String(VersLen, 1);
        RtlCopyMemory(BufString.Get_String(), (void *) VersLng, VersLen);
    }
    ReturnValue = BufString;
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Check if a file is a suitable addin
int IsAddIn(CStr AddInName)
{
    HMODULE AddInLibMod = 0;
    FARPROC AddInDesc = 0;
    FARPROC AddInAuth = 0;
    FARPROC AddInVers = 0;
    FARPROC AddInLoad = 0;
    FARPROC AddInUnload = 0;
    FARPROC AddInMenu = 0;
    int ReturnValue = 0;

    AddInLibMod = LoadLibrary(AddInName.Get_String());
    if(AddInLibMod != 0)
    {
        AddInDesc = GetProcAddress(AddInLibMod, "AddInDescription");
        AddInAuth = GetProcAddress(AddInLibMod, "AddInAuthor");
        AddInVers = GetProcAddress(AddInLibMod, "AddInVersion");
        AddInLoad = GetProcAddress(AddInLibMod, "AddInLoad");
        AddInUnload = GetProcAddress(AddInLibMod, "AddInUnLoad");
        AddInMenu = GetProcAddress(AddInLibMod, "AddInMenu");
        // Must export all procedures
        if(AddInDesc != 0 && AddInAuth != 0 && AddInVers != 0 && AddInLoad != 0 && AddInUnload != 0 && AddInMenu != 0)
        {
            // It is an AddIn
            ReturnValue = 1;
        }
        FreeLibrary(AddInLibMod);
        #ifndef _DEBUG
            CloseHandle((HANDLE) AddInLibMod);
        #endif
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Check if a file is a suitable support addin
int IsSpAddIn(CStr SpAddInName)
{
    HMODULE SpAddInLib = 0;
    FARPROC SpAddInDesc = 0;
    FARPROC SpAddInAuth = 0;
    FARPROC SpAddInVers = 0;
    FARPROC SpAddInLoad = 0;
    FARPROC SpAddInUnload = 0;
    FARPROC SpAddInMenu = 0;
    int ReturnValue = 0;
    
    SpAddInLib = LoadLibrary(SpAddInName.Get_String());
    if(SpAddInLib != 0)
    {
        SpAddInDesc = GetProcAddress(SpAddInLib, "SpAddInDescription");
        SpAddInAuth = GetProcAddress(SpAddInLib, "SpAddInAuthor");
        SpAddInVers = GetProcAddress(SpAddInLib, "SpAddInVersion");
        SpAddInLoad = GetProcAddress(SpAddInLib, "SpAddInLoad");
        SpAddInUnload = GetProcAddress(SpAddInLib, "SpAddInUnLoad");
        SpAddInMenu = GetProcAddress(SpAddInLib, "SpAddInAskResource");
        // Must export all procedures
        if(SpAddInDesc != 0 &&
           SpAddInAuth != 0 &&
           SpAddInVers != 0 &&
           SpAddInLoad != 0 &&
           SpAddInUnload != 0 &&
           SpAddInMenu != 0)
        {
            // It is an AddIn
            ReturnValue = 1;
        }
        FreeLibrary(SpAddInLib);
        CloseHandle((HANDLE) SpAddInLib);
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Running asked
int RunAddIn(int AddInToRun)
{
    int ReturnValue = 0;

    RunningAddIns.Set(AddInToRun, 0);
    // if addin is already running then will need to notify a possible menu
    // to perform the related command.
    // (auto update of an addin shouldn't run the menu command in case of a
    // persistant addin (which might be used for somekind of prefs).
    ReturnValue = ADDIN_PERSISTANT;
    if(AddInsLoad.Get(AddInToRun)->Content != 0)
    {
        switch(JumpToAddrArg(AddInsLoad.Get(AddInToRun)->Content, (int) &AddInLib))
        {
            case ADDIN_FINISHED:
                RunningAddIns.Set(AddInToRun, 0);
                // Now trigger the menu routine
                if(AddInsMenu.Get(AddInToRun)->Content != 0)
                {
                    RunningAddIns.Set(AddInToRun, 1);
                    switch(JumpToAddrArg(AddInsMenu.Get(AddInToRun)->Content, (int) &AddInLib))
                    {
                        case ADDIN_DIE:
                            if(AddInsUnLoad.Get(AddInToRun)->Content != 0)
                            {
                                JumpToAddr(AddInsUnLoad.Get(AddInToRun)->Content);
                            }
                            RunningAddIns.Set(AddInToRun, 0);
                            break;
                    }
                }
                ReturnValue = ADDIN_FINISHED;
                break;
            case ADDIN_PERSISTANT:
                RunningAddIns.Set(AddInToRun, 1);
                ReturnValue = ADDIN_PERSISTANT;
                break;
        }
    }
    // Store running state
    IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(AddInToRun, 3).Get_String(),
                  RunningAddIns.Get(AddInToRun)->Content, MainIniFile);
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Fill the ChromaticLib datas
void FillChromaticLib(void)
{
    AddInLib.ButtonGetImage = (int) &ButtonGetImage;
    AddInLib.ButtonGetState = (int) &ButtonGetState;
    AddInLib.ButtonSetIcon = (int) &ButtonSetIcon;
    AddInLib.CheckBoxGetState = (int) &CheckBoxGetState;
    AddInLib.CheckBoxSetState = (int) &CheckBoxSetState;
    AddInLib.ClientGetActiveChild = (int) &ClientGetActiveChild;
    AddInLib.ClientSetNextChild = (int) &ClientSetNextChild;
    AddInLib.ClientSetPreviousChild = (int) &ClientSetPreviousChild;
    AddInLib.ClientResize = (int) &ClientResize;
    AddInLib.ClientTileArrangeIconic = (int) &ClientTileArrangeIconic;
    AddInLib.ClientTileCascade = (int) &ClientTileCascade;
    AddInLib.ClientTileHorizontal = (int) &ClientTileHorizontal;
    AddInLib.ClientTileVertical = (int) &ClientTileVertical;
    AddInLib.ColorBoxGetColor = (int) &ColorBoxGetColor;
    AddInLib.ColorBoxSetColor = (int) &ColorBoxSetColor;
    AddInLib.GripBoxGetColor = (int) &GripBoxGetColor;
    AddInLib.GripBoxSetColor = (int) &GripBoxSetColor;
    AddInLib.GripBoxClose = (int) &GripBoxClose;
    AddInLib.GripBoxVisible = (int) &GripBoxVisible;
    AddInLib.GripBoxResize = (int) &GripBoxResize;
    AddInLib.ComboBoxAddItem = (int) &Wrapper_ComboBoxAddItem;
    AddInLib.ComboBoxCount = (int) &ComboBoxCount;
    AddInLib.ComboBoxDeleteItem = (int) &ComboBoxDeleteItem;
    AddInLib.ComboBoxGetCurrentItem = (int) &Wrapper_ComboBoxGetCurrentItem;
    AddInLib.ComboBoxGetIndex = (int) &ComboBoxGetIndex;
    AddInLib.ComboBoxGetItem = (int) &Wrapper_ComboBoxGetItem;
    AddInLib.ComboBoxGetItemData = (int) &ComboBoxGetItemData;
    AddInLib.ComboBoxItemExist = (int) &Wrapper_ComboBoxItemExist;
    AddInLib.ComboBoxReset = (int) &ComboBoxReset;
    AddInLib.ComboBoxSetIndex = (int) &ComboBoxSetIndex;
    AddInLib.ComboBoxSetMaxLen = (int) &ComboBoxSetMaxLen;
    AddInLib.ComboBoxSaveInIniFile = (int) &Wrapper_ComboBoxSaveInIniFile;
    AddInLib.ComboBoxFillFromIniFile = (int) &Wrapper_ComboBoxFillFromIniFile;
    AddInLib.ControlNextHook = (int) &ControlNextHook;
    AddInLib.ControlBound = (int) &ControlBound;
    AddInLib.ControlBringToBottom = (int) &ControlBringToBottom;
    AddInLib.ControlBringToTop = (int) &ControlBringToTop;
    AddInLib.ControlClientHeight = (int) &ControlClientHeight;
    AddInLib.ControlClientLeft = (int) &ControlClientLeft;
    AddInLib.ControlClientTop = (int) &ControlClientTop;
    AddInLib.ControlClientWidth = (int) &ControlClientWidth;
    AddInLib.ControlClose = (int) &ControlClose;
    AddInLib.ControlEnable = (int) &ControlEnable;
    AddInLib.ControlFreeze = (int) &ControlFreeze;
    AddInLib.ControlGetClassName = (int) &Wrapper_ControlGetClassName;
    AddInLib.ControlGetFont = (int) &ControlGetFont;
    AddInLib.ControlGetHotKey = (int) &ControlGetHotKey;
    AddInLib.ControlGetHwndFromPoint = (int) &ControlGetHwndFromPoint;
    AddInLib.ControlGetIcon = (int) &ControlGetIcon;
    AddInLib.ControlGetNotifiedCommand = (int) &ControlGetNotifiedCommand;
    AddInLib.ControlGetNotifiedhWnd = (int) &ControlGetNotifiedhWnd;
    AddInLib.ControlGetNotifiedID = (int) &ControlGetNotifiedID;
    AddInLib.ControlGetNotifiedMsg = (int) &ControlGetNotifiedMsg;
    AddInLib.ControlGetText = (int) &Wrapper_ControlGetText;
    AddInLib.ControlGetTextLen = (int) &ControlGetTextLen;
    AddInLib.ControlGetWindowState = (int) &ControlGetWindowState;
    AddInLib.ControlGetXMousePos = (int) &ControlGetXMousePos;
    AddInLib.ControlGetYMousePos = (int) &ControlGetYMousePos;
    AddInLib.ControlHeight = (int) &ControlHeight;
    AddInLib.ControlIsEnabled = (int) &ControlIsEnabled;
    AddInLib.ControlIsVisible = (int) &ControlIsVisible;
    AddInLib.ControlIsWindowChild = (int) &ControlIsWindowChild;
    AddInLib.ControlLeft = (int) &ControlLeft;
    AddInLib.ControlRefresh = (int) &ControlRefresh;
    AddInLib.ControlRefreshLocal = (int) &ControlRefreshLocal;
    AddInLib.ControlRemTopMost = (int) &ControlRemTopMost;
    AddInLib.ControlRepaint = (int) &ControlRepaint;
    AddInLib.ControlResize = (int) &ControlResize;
    AddInLib.ControlSendMessage = (int) &ControlSendMessage;
    AddInLib.ControlSetClassCursor = (int) &ControlSetClassCursor;
    AddInLib.ControlSetFont = (int) &ControlSetFont;
    AddInLib.ControlSetFontNoRedraw = (int) &ControlSetFontNoRedraw;
    AddInLib.ControlSetText = (int) &Wrapper_ControlSetText;
    AddInLib.ControlSetTopMost = (int) &ControlSetTopMost;
    AddInLib.ControlTop = (int) &ControlTop;
    AddInLib.ControlVisible = (int) &ControlVisible;
    AddInLib.ControlWidth = (int) &ControlWidth;
    AddInLib.CreateButton = (int) &Wrapper_CreateButton;
    AddInLib.CreateCheckBox = (int) &Wrapper_CreateCheckBox;
    AddInLib.CreateClient = (int) &CreateClient;
    AddInLib.CreateColorBox = (int) &CreateColorBox;
    AddInLib.CreateGripBox = (int) &CreateGripBox;
    AddInLib.CreateComboBox = (int) &Wrapper_CreateComboBox;
    AddInLib.CreateNonModalDialog = (int) &Wrapper_CreateNonModalDialog;
    AddInLib.CreateFrame = (int) &Wrapper_CreateFrame;
    AddInLib.CreateHexBox = (int) &Wrapper_CreateHexBox;
    AddInLib.CreateImageList = (int) &CreateImageList;
    AddInLib.CreateIPBox = (int) &CreateIPBox;
    AddInLib.CreateLabel = (int) &Wrapper_CreateLabel;
    AddInLib.CreateListBox = (int) &CreateListBox;
    AddInLib.CreateListView = (int) &CreateListView;
    AddInLib.CreateMDIChildDialog = (int) &Wrapper_CreateMDIChildDialog;
    AddInLib.CreateMDIDialog = (int) &Wrapper_CreateMDIDialog;
    AddInLib.CreateModalDialog = (int) &Wrapper_CreateModalDialog;
    AddInLib.CreatePager = (int) &CreatePager;
    AddInLib.CreatePictureBox = (int) &CreatePictureBox;
    AddInLib.CreateProgressBar = (int) &CreateProgressBar;
    AddInLib.CreateRadioButton = (int) &Wrapper_CreateRadioButton;
    AddInLib.CreateRebar = (int) &CreateRebar;
    AddInLib.CreateRichTextBox = (int) &Wrapper_CreateRichTextBox;
    AddInLib.CreateScrollBar = (int) &CreateScrollBar;
    AddInLib.CreateDumpBox = (int) &CreateDumpBox;
    AddInLib.CreateStockModalDialog = (int) &Wrapper_CreateStockModalDialog;
    AddInLib.DumpBoxScrollDown = (int) &DumpBoxScrollDown;
    AddInLib.DumpBoxScrollUp = (int) &DumpBoxScrollUp;
    AddInLib.DumpBoxGetVisibleLines = (int) &DumpBoxGetVisibleLines;
    AddInLib.DumpBoxGetVisibleColumns = (int) &DumpBoxGetVisibleColumns;
    AddInLib.DumpBoxResize = (int) &DumpBoxResize;
    AddInLib.CreateSplashDialog = (int) &Wrapper_CreateSplashDialog;
    AddInLib.CreateSplitter = (int) &CreateSplitter;
    AddInLib.CreateStatusBar = (int) &Wrapper_CreateStatusBar;
    AddInLib.CreateSysTab = (int) &CreateSysTab;
    AddInLib.CreateTextBox = (int) &Wrapper_CreateTextBox;
    AddInLib.CreateToolBar = (int) &CreateToolBar;
    AddInLib.CreateTrackBar = (int) &CreateTrackBar;
    AddInLib.CreateTreeView = (int) &CreateTreeView;
    AddInLib.CreateUpDown = (int) &CreateUpDown;
    AddInLib.CursorDisable = (int) &CursorDisable;
    AddInLib.CursorEnable = (int) &CursorEnable;
    AddInLib.CursorSetCross = (int) &CursorSetCross;
    AddInLib.CursorSetNo = (int) &CursorSetNo;
    AddInLib.CursorSetNormal = (int) &CursorSetNormal;
    AddInLib.CursorSetWait = (int) &CursorSetWait;
    AddInLib.DateGetDay = (int) &Wrapper_DateGetDay;
    AddInLib.DateGetFormat = (int) &Wrapper_DateGetFormat;
    AddInLib.DateGetHour = (int) &Wrapper_DateGetHour;
    AddInLib.DateGetMinutes = (int) &Wrapper_DateGetMinutes;
    AddInLib.DateGetMonth = (int) &Wrapper_DateGetMonth;
    AddInLib.DateGetNow = (int) &Wrapper_DateGetNow;
    AddInLib.DateGetSeconds = (int) &Wrapper_DateGetSeconds;
    AddInLib.DateGetTimeFormat = (int) &Wrapper_DateGetTimeFormat;
    AddInLib.DateGetYear = (int) &Wrapper_DateGetYear;
    AddInLib.DialogGetXUnit = (int) &DialogGetXUnit;
    AddInLib.DialogGetYUnit = (int) &DialogGetYUnit;
    AddInLib.DialogSetIcon = (int) &DialogSetIcon;
    AddInLib.DialogXPixelToUnit = (int) &DialogXPixelToUnit;
    AddInLib.DialogXUnitToPixel = (int) &DialogXUnitToPixel;
    AddInLib.DialogYPixelToUnit = (int) &DialogYPixelToUnit;
    AddInLib.DialogYUnitToPixel = (int) &DialogYUnitToPixel;
    AddInLib.FileClose = (int) &FileClose;
    AddInLib.FileCreateEmpty = (int) &Wrapper_FileCreateEmpty;
    AddInLib.FileExist = (int) &Wrapper_FileExist;
    AddInLib.FileGetAccessedTime = (int) &Wrapper_FileGetAccessedTime;
    AddInLib.FileGetCreationTime = (int) &Wrapper_FileGetCreationTime;
    AddInLib.FileGetDirectory = (int) &Wrapper_FileGetDirectory;
    AddInLib.FileGetExtension = (int) &Wrapper_FileGetExtension;
    AddInLib.FileGetFileName = (int) &Wrapper_FileGetFileName;
    AddInLib.FileGetSize = (int) &Wrapper_FileGetSize;
    AddInLib.FileGetWriteTime = (int) &Wrapper_FileGetWriteTime;
    AddInLib.FileIsDirectory = (int) &Wrapper_FileIsDirectory;
    AddInLib.FileOpenR = (int) &Wrapper_FileOpenR;
    AddInLib.FileOpenW = (int) &Wrapper_FileOpenW;
    AddInLib.FileOpenWAppend = (int) &Wrapper_FileOpenWAppend;
    AddInLib.FileRemoveExtension = (int) &Wrapper_FileRemoveExtension;
    AddInLib.FileReplaceExtension = (int) &Wrapper_FileReplaceExtension;
    AddInLib.FileIsReadOnly = (int) &Wrapper_FileIsReadOnly;
    AddInLib.FileIsUnix = (int) &Wrapper_FileIsUnix;
    AddInLib.FileWriteBuffer = (int) &FileWriteBuffer;
    AddInLib.FileWriteLine = (int) &Wrapper_FileWriteLine;
    AddInLib.FileLoadIntoMem = (int) &Wrapper_FileLoadIntoMem;
    AddInLib.FileSaveFromMem = (int) &Wrapper_FileSaveFromMem;
    AddInLib.FileDir = (int) &Wrapper_FileDir;
    AddInLib.FrameRefreshToolbar = (int) &FrameRefreshToolbar;
    AddInLib.FTPGetEntryDate = (int) &Wrapper_FTPGetEntryDate;
    AddInLib.FTPGetEntryFileAttributes = (int) &Wrapper_FTPGetEntryFileAttributes;
    AddInLib.FTPGetEntryFileName = (int) &Wrapper_FTPGetEntryFileName;
    AddInLib.FTPGetEntryFileSize = (int) &Wrapper_FTPGetEntryFileSize;
    AddInLib.FTPInitiatePort = (int) &FTPInitiatePort;
    AddInLib.FTPIsEntryDir = (int) &Wrapper_FTPIsEntryDir;
    AddInLib.GDIDrawHorzSep = (int) &GDIDrawHorzSep;
    AddInLib.GDIDrawLine = (int) &GDIDrawLine;
    AddInLib.GDIDrawLineXOR = (int) &GDIDrawLineXOR;
    AddInLib.GDIDrawPixel = (int) &GDIDrawPixel;
    AddInLib.GDIDrawVertSep = (int) &GDIDrawVertSep;
    AddInLib.GDIFillWindow = (int) &GDIFillWindow;
    AddInLib.GDIFillWindowFromBrush = (int) &GDIFillWindowFromBrush;
    AddInLib.GDIFillWindowFromBrushAndhDC = (int) &GDIFillWindowFromBrushAndhDC;
    AddInLib.GDICreateColorBrush = (int) &GDICreateColorBrush;
    AddInLib.GDIGetTextHeight = (int) &Wrapper_GDIGetTextHeight;
    AddInLib.GDIGetTextWidth = (int) &Wrapper_GDIGetTextWidth;
    AddInLib.GDIObtainFont = (int) &Wrapper_GDIObtainFont;
    AddInLib.GDIWriteClippedText = (int) &Wrapper_GDIWriteClippedText;
    AddInLib.GDIWriteText = (int) &Wrapper_GDIWriteText;
    AddInLib.GDIGetFontWidth = (int) &GDIGetFontWidth;
    AddInLib.GDIGetFontHeight = (int) &GDIGetFontHeight;
    AddInLib.GDICreateBackDC = (int) &GDICreateBackDC;
    AddInLib.GDIDestroyBackDC = (int) &GDIDestroyBackDC;
    AddInLib.GDIBlitBackDC = (int) &GDIBlitBackDC;
    AddInLib.GDIColorCalcLuminosity = (int) &GDIColorCalcLuminosity;
    AddInLib.GDIGetSerif = (int) &GDIGetSerif;
    AddInLib.GDIGetSerif10 = (int) &GDIGetSerif10;
    AddInLib.GDIGetCourierNew9 = (int) &GDIGetCourierNew9;
    AddInLib.ImageListAddIcon = (int) &ImageListAddIcon;
    AddInLib.ImageListDestroy = (int) &ImageListDestroy;
    AddInLib.ImageListGetIcon = (int) &ImageListGetIcon;
    AddInLib.ImageListGetIconsCount = (int) &ImageListGetIconsCount;
    AddInLib.IniDeleteKey = (int) &Wrapper_IniDeleteKey;
    AddInLib.IniReadKey = (int) &Wrapper_IniReadKey;
    AddInLib.IniReadBoolKey = (int) &Wrapper_IniReadBoolKey;
    AddInLib.IniWriteKey = (int) &Wrapper_IniWriteKey;
    AddInLib.IniWriteSection = (int) &Wrapper_IniWriteSection;
    AddInLib.IPBoxClearIP = (int) &IPBoxClearIP;
    AddInLib.IPBoxGetIP = (int) &IPBoxGetIP;
    AddInLib.IPBoxIsBlank = (int) &IPBoxIsBlank;
    AddInLib.IPBoxSetFocus = (int) &IPBoxSetFocus;
    AddInLib.IPBoxSetIP = (int) &IPBoxSetIP;
    AddInLib.IPBoxSetRange = (int) &IPBoxSetRange;
    AddInLib.LabelGetImage = (int) &LabelGetImage;
    AddInLib.ListBoxAddItem = (int) &Wrapper_ListBoxAddItem;
    AddInLib.ListBoxCount = (int) &ListBoxCount;
    AddInLib.ListBoxDeleteItem = (int) &ListBoxDeleteItem;
    AddInLib.ListBoxGetCurrentItem = (int) &Wrapper_ListBoxGetCurrentItem;
    AddInLib.ListBoxGetItem = (int) &Wrapper_ListBoxGetItem;
    AddInLib.ListBoxGetItemData = (int) &ListBoxGetItemData;
    AddInLib.ListBoxGetSelItemIndex = (int) &ListBoxGetSelItemIndex;
    AddInLib.ListBoxGetTopIndex = (int) &ListBoxGetTopIndex;
    AddInLib.ListBoxIsItemSelected = (int) &ListBoxIsItemSelected;
    AddInLib.ListBoxItemExist = (int) &Wrapper_ListBoxItemExist;
    AddInLib.ListBoxProcessDrag = (int) &ListBoxProcessDrag;
    AddInLib.ListBoxReplaceItem = (int) &Wrapper_ListBoxReplaceItem;
    AddInLib.ListBoxReplaceSelItem = (int) &Wrapper_ListBoxReplaceSelItem;
    AddInLib.ListBoxReset = (int) &ListBoxReset;
    AddInLib.ListBoxSelItemDown = (int) &ListBoxSelItemDown;
    AddInLib.ListBoxSelItemRemove = (int) &ListBoxSelItemRemove;
    AddInLib.ListBoxSelItemUp = (int) &ListBoxSelItemUp;
    AddInLib.ListBoxSetColumnsWidth = (int) &ListBoxSetColumnsWidth;
    AddInLib.ListBoxSetHorzScrollWidth = (int) &ListBoxSetHorzScrollWidth;
    AddInLib.ListBoxSetIndex = (int) &ListBoxSetIndex;
    AddInLib.ListBoxSetItemData = (int) &ListBoxSetItemData;
    AddInLib.ListBoxSetTopIndex = (int) &ListBoxSetTopIndex;
    AddInLib.ListBoxItemUnderCursor = (int) &ListBoxItemUnderCursor;
    AddInLib.ListViewAddCol = (int) &Wrapper_ListViewAddCol;
    AddInLib.ListViewAddItem = (int) &Wrapper_ListViewAddItem;
    AddInLib.ListViewBeginDrag = (int) &ListViewBeginDrag;
    AddInLib.ListViewCheckBoxItemDoubleClick = (int) &ListViewCheckBoxItemDoubleClick;
    AddInLib.ListViewClear = (int) &ListViewClear;
    AddInLib.ListViewDeleteItem = (int) &ListViewDeleteItem;
    AddInLib.ListViewDetachImageList = (int) &ListViewDetachImageList;
    AddInLib.ListViewEditValidated = (int) &ListViewEditValidated;
    AddInLib.ListViewEndDrag = (int) &ListViewEndDrag;
    AddInLib.ListViewFindItem = (int) &Wrapper_ListViewFindItem;
    AddInLib.ListViewFindSubItem = (int) &Wrapper_ListViewFindSubItem;
    AddInLib.ListViewGetBackColor = (int) &ListViewGetBackColor;
    AddInLib.ListViewGetColWidth = (int) &ListViewGetColWidth;
    AddInLib.ListViewGetCountPerPage = (int) &ListViewGetCountPerPage;
    AddInLib.ListViewGetEditControl = (int) &ListViewGetEditControl;
    AddInLib.ListViewGetEditResult = (int) &Wrapper_ListViewGetEditResult;
    AddInLib.ListViewGetExStyle = (int) &ListViewGetExStyle;
    AddInLib.ListViewGetFirstFocusItem = (int) &ListViewGetFirstFocusItem;
    AddInLib.ListViewGetHeaderLabel = (int) &Wrapper_ListViewGetHeaderLabel;
    AddInLib.ListViewGetHeaderPosition = (int) &ListViewGetHeaderPosition;
    AddInLib.ListViewGetHotCursor = (int) &ListViewGetHotCursor;
    AddInLib.ListViewGetImageList = (int) &ListViewGetImageList;
    AddInLib.ListViewGetItemCheckbox = (int) &ListViewGetItemCheckbox;
    AddInLib.ListViewGetItemIcon = (int) &ListViewGetItemIcon;
    AddInLib.ListViewGetItemSelState = (int) &ListViewGetItemSelState;
    AddInLib.ListViewGetItemText = (int) &Wrapper_ListViewGetItemText;
    AddInLib.ListViewGetItemUnderCursor = (int) &ListViewGetItemUnderCursor;
    AddInLib.ListViewGetNotifiedColumnIndex = (int) &ListViewGetNotifiedColumnIndex;
    AddInLib.ListViewGetSelItem = (int) &ListViewGetSelItem;
    AddInLib.ListViewGetSelItemText = (int) &Wrapper_ListViewGetSelItemText;
    AddInLib.ListViewGetSubItemImage = (int) &ListViewGetSubItemImage;
    AddInLib.ListViewGetSysHeader = (int) &ListViewGetSysHeader;
    AddInLib.ListViewGetTextBackColor = (int) &ListViewGetTextBackColor;
    AddInLib.ListViewGetTextColor = (int) &ListViewGetTextColor;
    AddInLib.ListViewGetToolTips = (int) &ListViewGetToolTips;
    AddInLib.ListViewGetTopIndex = (int) &ListViewGetTopIndex;
    AddInLib.ListViewIsCheckboxNotify = (int) &ListViewIsCheckboxNotify;
    AddInLib.ListViewItemCount = (int) &ListViewItemCount;
    AddInLib.ListViewMoveDrag = (int) &ListViewMoveDrag;
    AddInLib.ListViewMultiSelFirstItem = (int) &ListViewMultiSelFirstItem;
    AddInLib.ListViewPasteAutoEdit = (int) &ListViewPasteAutoEdit;
    AddInLib.ListViewReOrder = (int) &ListViewReOrder;
    AddInLib.ListViewSelItemCount = (int) &ListViewSelItemCount;
    AddInLib.ListViewSetBackColor = (int) &ListViewSetBackColor;
    AddInLib.ListViewSetColWidth = (int) &ListViewSetColWidth;
    AddInLib.ListViewSetEditModeOn = (int) &ListViewSetEditModeOn;
    AddInLib.ListViewSetHeaderPosition = (int) &ListViewSetHeaderPosition;
    AddInLib.ListViewSetItemCheckbox = (int) &ListViewSetItemCheckbox;
    AddInLib.ListViewSetItemFocus = (int) &ListViewSetItemFocus;
    AddInLib.ListViewSetItemSel = (int) &ListViewSetItemSel;
    AddInLib.ListViewSetItemHighlight = (int) &ListViewSetItemHighlight;
    AddInLib.ListViewSetScroll = (int) &ListViewSetScroll;
    AddInLib.ListViewSetSelItemText = (int) &Wrapper_ListViewSetSelItemText;
    AddInLib.ListViewSetSubItem = (int) &Wrapper_ListViewSetSubItem;
    AddInLib.ListViewSetSubItemImage = (int) &ListViewSetSubItemImage;
    AddInLib.ListViewSort = (int) &ListViewSort;
    AddInLib.MenuEnable = (int) &MenuEnable;
    AddInLib.MenuGetString = (int) &Wrapper_MenuGetString;
    AddInLib.MenuSetDefaultItem = (int) &MenuSetDefaultItem;
    AddInLib.MenuSetItemState = (int) &MenuSetItemState;
    AddInLib.MenuSetItemType = (int) &MenuSetItemType;
    AddInLib.MenuSetItemText = (int) &Wrapper_MenuSetItemText;
    AddInLib.MenuAddSeparator = (int) &MenuAddSeparator;
    AddInLib.MenuAddString = (int) &Wrapper_MenuAddString;
    AddInLib.PagerDisplaySetSize = (int) &PagerDisplaySetSize;
    AddInLib.PagerGetBackColor = (int) &PagerGetBackColor;
    AddInLib.PagerGetBorderSize = (int) &PagerGetBorderSize;
    AddInLib.PagerGetButtonSize = (int) &PagerGetButtonSize;
    AddInLib.PagerGetNotifiedChild = (int) &PagerGetNotifiedChild;
    AddInLib.PagerGetScrollPos = (int) &PagerGetScrollPos;
    AddInLib.PagerGetOrientation = (int) &PagerGetOrientation;
    AddInLib.PagerSetOrientation = (int) &PagerSetOrientation;
    AddInLib.PagerChangeOrientation = (int) &PagerChangeOrientation;
    AddInLib.PagerMaximizeX = (int) &PagerMaximizeX;
    AddInLib.PagerMaximizeY = (int) &PagerMaximizeY;
    AddInLib.PagerSetBackColor = (int) &PagerSetBackColor;
    AddInLib.PictureBoxChangeIcon = (int) &PictureBoxChangeIcon;
    AddInLib.PictureBoxChangeImage = (int) &PictureBoxChangeImage;
    AddInLib.ProgressBarSetRelPos = (int) &ProgressBarSetRelPos;
    AddInLib.ProgressBarSetRange = (int) &ProgressBarSetRange;
    AddInLib.RadioButtonGetState = (int) &RadioButtonGetState;
    AddInLib.RadioButtonSetState = (int) &RadioButtonSetState;
    AddInLib.RebarAddBand = (int) &Wrapper_RebarAddBand;
    AddInLib.RebarBandVisible = (int) &RebarBandVisible;
    AddInLib.RebarGetBackGroundColor = (int) &RebarGetBackGroundColor;
    AddInLib.RebarGetBandsCount = (int) &RebarGetBandsCount;
    AddInLib.RebarGetHeight = (int) &RebarGetHeight;
    AddInLib.RebarGetImageList = (int) &RebarGetImageList;
    AddInLib.RebarGetPalette = (int) &RebarGetPalette;
    AddInLib.RebarGetRowsCount = (int) &RebarGetRowsCount;
    AddInLib.RebarGetTextColor = (int) &RebarGetTextColor;
    AddInLib.RebarGetToolTips = (int) &RebarGetToolTips;
    AddInLib.RebarGetXSize = (int) &RebarGetXSize;
    AddInLib.RebarGetYSize = (int) &RebarGetYSize;
    AddInLib.RebarRemoveBand = (int) &RebarRemoveBand;
    AddInLib.RebarResize = (int) &RebarResize;
    AddInLib.RebarSetBackColor = (int) &RebarSetBackColor;
    AddInLib.RebarSetTextColor = (int) &RebarSetTextColor;
    AddInLib.RegistryDeleteKey = (int) &Wrapper_RegistryDeleteKey;
    AddInLib.RegistryGetKeyValue = (int) &Wrapper_RegistryGetKeyValue;
    AddInLib.RegistryUpdateKey = (int) &Wrapper_RegistryUpdateKey;
    AddInLib.ScreenHeight = (int) &ScreenHeight;
    AddInLib.ScreenWidth = (int) &ScreenWidth;
    AddInLib.ScreenRectToClient = (int) &ScreenRectToClient;
    AddInLib.ScrollBarGetMaxRange = (int) &ScrollBarGetMaxRange;
    AddInLib.ScrollBarGetMinRange = (int) &ScrollBarGetMinRange;
    AddInLib.ScrollBarGetPageRange = (int) &ScrollBarGetPageRange;
    AddInLib.ScrollBarSetPageRange = (int) &ScrollBarSetPageRange;
    AddInLib.ScrollBarShowHide = (int) &ScrollBarShowHide;
    AddInLib.ScrollBarSetMinMaxRange = (int) &ScrollBarSetMinMaxRange;
    AddInLib.MathGenerateRandomNumber = (int) &MathGenerateRandomNumber;
    AddInLib.SocketAcceptConnection = (int) &SocketAcceptConnection;
    AddInLib.SocketConnect = (int) &Wrapper_SocketConnect;
    AddInLib.SocketCreate = (int) &SocketCreate;
    AddInLib.SocketDestroy = (int) &SocketDestroy;
    AddInLib.SocketGetPort = (int) &SocketGetPort;
    AddInLib.SocketGetRevcLen = (int) &SocketGetRevcLen;
    AddInLib.SocketListen = (int) &SocketListen;
    AddInLib.SocketReceiveASCIIDatas = (int) &Wrapper_SocketReceiveASCIIDatas;
    AddInLib.SocketReceiveUnknownDatas = (int) &SocketReceiveUnknownDatas;
    AddInLib.SocketSendASCIIDatasCR = (int) &Wrapper_SocketSendASCIIDatasCR;
    AddInLib.SocketSendUnknownDatas = (int) &SocketSendUnknownDatas;
    AddInLib.StatusBarGetYSize = (int) &StatusBarGetYSize;
    AddInLib.StatusBarSetParts = (int) &StatusBarSetParts;
    AddInLib.StatusBarSetText = (int) &Wrapper_StatusBarSetText;
    AddInLib.StringCount = (int) &Wrapper_StringCount;
    AddInLib.StringReplace = (int) &Wrapper_StringReplace;
    AddInLib.StringGetSplitElement = (int) &Wrapper_StringGetSplitElement;
    AddInLib.StringGetSplitUBound = (int) &StringGetSplitUBound;
    AddInLib.StringHex16 = (int) &Wrapper_StringHex16;
    AddInLib.StringHex32 = (int) &Wrapper_StringHex32;
    AddInLib.StringHex8 = (int) &Wrapper_StringHex8;
    AddInLib.StringIsAlphaChar = (int) &Wrapper_StringIsAlphaChar;
    AddInLib.StringIsArobasChar = (int) &Wrapper_StringIsArobasChar;
    AddInLib.StringIsSpaceChar = (int) &Wrapper_StringIsSpaceChar;
    AddInLib.StringIsBlankChar = (int) &Wrapper_StringIsBlankChar;
    AddInLib.StringIsDecimal = (int) &Wrapper_StringIsDecimal;
    AddInLib.StringIsDigitChar = (int) &Wrapper_StringIsDigitChar;
    AddInLib.StringIsDotChar = (int) &Wrapper_StringIsDotChar;
    AddInLib.StringIsCommaChar = (int) &Wrapper_StringIsCommaChar;
    AddInLib.StringIsQuoteChar = (int) &Wrapper_StringIsQuoteChar;
    AddInLib.StringIsEOL = (int) &Wrapper_StringIsEOL;
    AddInLib.StringIsHexaChar = (int) &Wrapper_StringIsHexaChar;
    AddInLib.StringIsHexaDecimal = (int) &Wrapper_StringIsHexaDecimal;
    AddInLib.StringIsLabel = (int) &Wrapper_StringIsLabel;
    AddInLib.StringIsLabelChar = (int) &Wrapper_StringIsLabelChar;
    AddInLib.StringIsOpenBracketChar = (int) &Wrapper_StringIsOpenBracketChar;
    AddInLib.StringIsUnderLineChar = (int) &Wrapper_StringIsUnderLineChar;
    AddInLib.StringJoin = (int) &Wrapper_StringJoin;
    AddInLib.StringNumberComplement = (int) &Wrapper_StringNumberComplement;
    AddInLib.StringHexNumberComplement = (int) &Wrapper_StringHexNumberComplement;
    AddInLib.StringOctNumberComplement = (int) &Wrapper_StringOctNumberComplement;
    AddInLib.StringBinNumberComplement = (int) &Wrapper_StringBinNumberComplement;
    AddInLib.StringReleaseSplit = (int) &StringReleaseSplit;
    AddInLib.StringSplit = (int) &Wrapper_StringSplit;
    AddInLib.StringFree = (int) &StringFree;
    AddInLib.StringLen = (int) &StringLen;
    AddInLib.StringCat = (int) &Wrapper_StringCat;
    AddInLib.StringDecToString = (int) &Wrapper_StringDecToString;
    AddInLib.StringStringToDec = (int) &Wrapper_StringStringToDec;
    AddInLib.StringStringToHex = (int) &Wrapper_StringStringToHex;
    AddInLib.StringCountLines = (int) &StringCountLines;
    AddInLib.StringGetLinesOffsets = (int) &StringGetLinesOffsets;
    AddInLib.StringFilterNonPrintableChars = (int) &StringFilterNonPrintableChars;
    AddInLib.StringLeft = (int) &StringLeft;
    AddInLib.StringRight = (int) &StringRight;
    AddInLib.StringTrim = (int) &StringTrim;
    AddInLib.StringLTrim = (int) &StringLTrim;
    AddInLib.StringRTrim = (int) &StringRTrim;
    AddInLib.StringInStr = (int) &StringInStr;
    AddInLib.StringMid = (int) &StringMid;
    AddInLib.StringUpperCase = (int) &StringUpperCase;
    AddInLib.StringLowerCase = (int) &StringLowerCase;
    AddInLib.StringReverse = (int) &StringReverse;
    AddInLib.StringSpace = (int) &StringSpace;
    AddInLib.StringString = (int) &StringString;
    AddInLib.StringIsNumeric = (int) &StringIsNumeric;
    AddInLib.StringFillHexBytes = (int) &StringFillHexBytes;
    AddInLib.StringFillHexWords = (int) &StringFillHexWords;
    AddInLib.StringFillHexDWords = (int) &StringFillHexDWords;
    AddInLib.StringFileNameToLabel = (int) &StringFileNameToLabel;
    AddInLib.SysTabAddItem = (int) &Wrapper_SysTabAddItem;
    AddInLib.SysTabGetCurrentItem = (int) &SysTabGetCurrentItem;
    AddInLib.SysTabGetImagelist = (int) &SysTabGetImagelist;
    AddInLib.SysTabGetRowsCount = (int) &SysTabGetRowsCount;
    AddInLib.SysTabHighLightItem = (int) &SysTabHighLightItem;
    AddInLib.SysTabItemsCount = (int) &SysTabItemsCount;
    AddInLib.SysTabSetCurrentItem = (int) &SysTabSetCurrentItem;
    AddInLib.SysTabSetFocusItem = (int) &SysTabSetFocusItem;
    AddInLib.SysTabSetSeparators = (int) &SysTabSetSeparators;
    AddInLib.SysTabSetItemsSize = (int) &SysTabSetItemsSize;
    AddInLib.SysTabRemoveItem = (int) &SysTabRemoveItem;
    AddInLib.SysTabSetMinWidth = (int) &SysTabSetMinWidth;
    AddInLib.SysTabSetPadding = (int) &SysTabSetPadding;
    AddInLib.TextBoxGetLen = (int) &TextBoxGetLen;
    AddInLib.TextBoxAddText = (int) &Wrapper_TextBoxAddText;
    AddInLib.TextBoxCanPaste = (int) &TextBoxCanPaste;
    AddInLib.TextBoxCanUndo = (int) &TextBoxCanUndo;
    AddInLib.TextBoxGetBreakProcAddress = (int) &TextBoxGetBreakProcAddress;
    AddInLib.TextBoxGetCurrentOptions = (int) &TextBoxGetCurrentOptions;
    AddInLib.TextBoxGetFirstVisibleLine = (int) &TextBoxGetFirstVisibleLine;
    AddInLib.TextBoxGetMarginWidth = (int) &TextBoxGetMarginWidth;
    AddInLib.TextBoxGetMaxLen = (int) &TextBoxGetMaxLen;
    AddInLib.TextBoxGetPasswordChar = (int) &Wrapper_TextBoxGetPasswordChar;
    AddInLib.TextBoxSetPasswordChar = (int) &Wrapper_TextBoxSetPasswordChar;
    AddInLib.TextBoxGetScrollPos = (int) &TextBoxGetScrollPos;
    AddInLib.TextBoxGetSelection = (int) &TextBoxGetSelection;
    AddInLib.TextBoxGetTextHandle = (int) &TextBoxGetTextHandle;
    AddInLib.TextBoxIsModified = (int) &TextBoxIsModified;
    AddInLib.TextBoxLinesCount = (int) &TextBoxLinesCount;
    AddInLib.TextBoxRemoveSel = (int) &TextBoxRemoveSel;
    AddInLib.TextBoxSelText = (int) &TextBoxSelText;
    AddInLib.TextBoxSetCaretPos = (int) &TextBoxSetCaretPos;
    AddInLib.TextBoxSetMaxLen = (int) &TextBoxSetMaxLen;
    AddInLib.ToolBarAddButton = (int) &Wrapper_ToolBarAddButton;
    AddInLib.ToolBarAddSeparator = (int) &ToolBarAddSeparator;
    AddInLib.ToolBarDisplayPopupMenu = (int) &ToolBarDisplayPopupMenu;
    AddInLib.ToolBarDisplayToolTip = (int) &Wrapper_ToolBarDisplayToolTip;
    AddInLib.ToolBarGetButton = (int) &ToolBarGetButton;
    AddInLib.ToolBarGetXPadding = (int) &ToolBarGetXPadding;
    AddInLib.ToolBarGetYPadding = (int) &ToolBarGetYPadding;
    AddInLib.ToolBarGetButtonIndexXSize = (int) &ToolBarGetButtonIndexXSize;
    AddInLib.ToolBarGetButtonsCount = (int) &ToolBarGetButtonsCount;
    AddInLib.ToolBarGetButtonXPosition = (int) &ToolBarGetButtonXPosition;
    AddInLib.ToolBarGetButtonXSize = (int) &ToolBarGetButtonXSize;
    AddInLib.ToolBarGetButtonXYPos = (int) &ToolBarGetButtonXYPos;
    AddInLib.ToolBarGetButtonYSize = (int) &ToolBarGetButtonYSize;
    AddInLib.ToolBarGetImagelist = (int) &ToolBarGetImagelist;
    AddInLib.ToolBarGetNotifiedDropDownItem = (int) &ToolBarGetNotifiedDropDownItem;
    AddInLib.ToolBarGetNotifiedHotItem = (int) &ToolBarGetNotifiedHotItem;
    AddInLib.ToolBarGetNotifiedToolTip = (int) &ToolBarGetNotifiedToolTip;
    AddInLib.ToolBarGetRealPos = (int) &ToolBarGetRealPos;
    AddInLib.ToolBarGetRowsCount = (int) &ToolBarGetRowsCount;
    AddInLib.ToolBarGetXSize = (int) &ToolBarGetXSize;
    AddInLib.ToolBarGetXYSize = (int) &ToolBarGetXYSize;
    AddInLib.ToolBarGetYSize = (int) &ToolBarGetYSize;
    AddInLib.ToolBarIsButtonChecked = (int) &ToolBarIsButtonChecked;
    AddInLib.ToolBarIsButtonPressed = (int) &ToolBarIsButtonPressed;
    AddInLib.ToolBarResize = (int) &ToolBarResize;
    AddInLib.ToolBarSetButtonChecked = (int) &ToolBarSetButtonChecked;
    AddInLib.ToolBarSetButtonEnabled = (int) &ToolBarSetButtonEnabled;
    AddInLib.ToolBarSetButtonPressed = (int) &ToolBarSetButtonPressed;
    AddInLib.ToolBarRemoveButton = (int) &ToolBarRemoveButton;
    AddInLib.ToolBarSetButtonBitmap = (int) &ToolBarSetButtonBitmap;
    AddInLib.TrackBarGetPos = (int) &TrackBarGetPos;
    AddInLib.TrackBarSetPos = (int) &TrackBarSetPos;
    AddInLib.TrackBarSetRange = (int) &TrackBarSetRange;
    AddInLib.TrackBarSetTicks = (int) &TrackBarSetTicks;
    AddInLib.TrackBarGetToolTips = (int) &TrackBarGetToolTips;
    AddInLib.TreeViewAddItem = (int) &Wrapper_TreeViewAddItem;
    AddInLib.TreeViewGetBackColor = (int) &TreeViewGetBackColor;
    AddInLib.TreeViewGetChildItemsCount = (int) &TreeViewGetChildItemsCount;
    AddInLib.TreeViewGetDeletedItem = (int) &TreeViewGetDeletedItem;
    AddInLib.TreeViewGetEditControl = (int) &TreeViewGetEditControl;
    AddInLib.TreeViewGetExpandingItem = (int) &TreeViewGetExpandingItem;
    AddInLib.TreeViewGetExpandingState = (int) &TreeViewGetExpandingState;
    AddInLib.TreeViewGetFirstItemChild = (int) &TreeViewGetFirstItemChild;
    AddInLib.TreeViewGetImageList = (int) &TreeViewGetImageList;
    AddInLib.TreeViewGetIndent = (int) &TreeViewGetIndent;
    AddInLib.TreeViewGetInsertMarkColor = (int) &TreeViewGetInsertMarkColor;
    AddInLib.TreeViewGetItemCount = (int) &TreeViewGetItemCount;
    AddInLib.TreeViewGetItemFromPos = (int) &TreeViewGetItemFromPos;
    AddInLib.TreeViewGetItemHeight = (int) &TreeViewGetItemHeight;
    AddInLib.TreeViewGetItemLevel = (int) &TreeViewGetItemLevel;
    AddInLib.TreeViewGetItemParent = (int) &TreeViewGetItemParent;
    AddInLib.TreeViewGetItemText = (int) &Wrapper_TreeViewGetItemText;
    AddInLib.TreeViewGetLineColor = (int) &TreeViewGetLineColor;
    AddInLib.TreeViewGetNextItem = (int) &TreeViewGetNextItem;
    AddInLib.TreeViewGetPreviousItem = (int) &TreeViewGetPreviousItem;
    AddInLib.TreeViewGetRoot = (int) &TreeViewGetRoot;
    AddInLib.TreeViewGetScrollTime = (int) &TreeViewGetScrollTime;
    AddInLib.TreeViewGetSelChildItemPos = (int) &TreeViewGetSelChildItemPos;
    AddInLib.TreeViewGetSelectedItem = (int) &TreeViewGetSelectedItem;
    AddInLib.TreeViewGetTextColor = (int) &TreeViewGetTextColor;
    AddInLib.TreeViewGetToolTips = (int) &TreeViewGetToolTips;
    AddInLib.TreeViewGetVisibleCount = (int) &TreeViewGetVisibleCount;
    AddInLib.TreeViewRemoveItem = (int) &TreeViewRemoveItem;
    AddInLib.TreeViewSearchChildPartialText = (int) &Wrapper_TreeViewSearchChildPartialText;
    AddInLib.TreeViewSearchItemText = (int) &Wrapper_TreeViewSearchItemText;
    AddInLib.TreeViewSetBackColor = (int) &TreeViewSetBackColor;
    AddInLib.TreeViewSetIndent = (int) &TreeViewSetIndent;
    AddInLib.TreeViewSetItemExpandedState = (int) &TreeViewSetItemExpandedState;
    AddInLib.TreeViewGetItemExpandedState = (int) &TreeViewGetItemExpandedState;
    AddInLib.TreeViewSetSingleExpandState = (int) &TreeViewSetSingleExpandState;
    AddInLib.TreeViewSetItemIcon = (int) &TreeViewSetItemIcon;
    AddInLib.TreeViewSetItemText = (int) &Wrapper_TreeViewSetItemText;
    AddInLib.TreeViewSetSelectedItem = (int) &TreeViewSetSelectedItem;
    AddInLib.TreeViewSetToolTips = (int) &TreeViewSetToolTips;
    AddInLib.TreeViewGetItemTextRect = (int) &TreeViewGetItemTextRect;
    AddInLib.TreeViewGetItemRect = (int) &TreeViewGetItemRect;
    AddInLib.CreateDockingBox = (int) &Wrapper_CreateDockingBox;
    AddInLib.DockingBoxGetState = (int) &DockingBoxGetState;
    AddInLib.DockingBoxRemove = (int) &DockingBoxRemove;
    AddInLib.DockingBoxShow = (int) &Wrapper_DockingBoxShow;
    AddInLib.DockingBoxWasVisible = (int) &Wrapper_DockingBoxWasVisible;
    AddInLib.WinsockInit = (int) &WinsockInit;
    AddInLib.WinsockUnInit = (int) &WinsockUnInit;
    AddInLib.MiscClipBoardCopyText = (int) &Wrapper_MiscClipBoardCopyText;
    AddInLib.MiscClipBoardPasteText = (int) &Wrapper_MiscClipBoardPasteText;
    AddInLib.MiscClipBoardIsEmpty = (int) &MiscClipBoardIsEmpty;
    AddInLib.MiscDoEvents = (int) &MiscDoEvents;
    AddInLib.MiscMsgBox = (int) &Wrapper_MiscMsgBox;
    AddInLib.MiscSendBroadCastMsg = (int) &MiscSendBroadCastMsg;
    AddInLib.MiscWaitEvents = (int) &MiscWaitEvents;
    AddInLib.MiscObtainGUID = (int) &MiscObtainGUID;
    AddInLib.MiscAllocMem = (int) &MiscAllocMem;
    AddInLib.MiscFreeMem = (int) &MiscFreeMem;
    AddInLib.MiscCopyMemLoop = (int) &MiscCopyMemLoop;
    AddInLib.MiscCopyMemWithOffsets = (int) &MiscCopyMemWithOffsets;
    AddInLib.MiscShellAddFileToRecents = (int) &Wrapper_MiscShellAddFileToRecents;
    AddInLib.MiscGetOSClass = (int) &MiscGetOSClass;
    AddInLib.MiscObtainExtendedFunctions = (int) &MiscObtainExtendedFunctions;
    AddInLib.WAMMGetWindowLangGUID = (int) &WAMMGetWindowLangGUID;
    AddInLib.WAMMGetWindowLangInclude = (int) &WAMMGetWindowLangInclude;
    AddInLib.WAMMGetWindowLangDoubleSlash = (int) &WAMMGetWindowLangDoubleSlash;
    AddInLib.WAMMGetWindowLangComment = (int) &WAMMGetWindowLangComment;
    AddInLib.WAMMGetWindowLangMultiComment = (int) &WAMMGetWindowLangMultiComment;
    AddInLib.WAMMGetWindowLangMultiCommentEnd = (int) &WAMMGetWindowLangMultiCommentEnd;
    AddInLib.WAMMGetWindowLangProc = (int) &WAMMGetWindowLangProc;
    AddInLib.WAMMGetWindowLangEndp = (int) &WAMMGetWindowLangEndp;
    AddInLib.WAMMGetWindowLangProcInterlace = (int) &WAMMGetWindowLangProcInterlace;
    AddInLib.WAMMGetWindowLangProcOrphan = (int) &WAMMGetWindowLangProcOrphan;
    AddInLib.WAMMGetWindowLangProcOpenBlock = (int) &WAMMGetWindowLangProcOpenBlock;
    AddInLib.WAMMGetWindowLangProcCloseBlock = (int) &WAMMGetWindowLangProcCloseBlock;
    AddInLib.WAMMGetWindowLangFileName = (int) &WAMMGetWindowLangFileName;
    AddInLib.WAMMGetWindowLangIncludeName = (int) &WAMMGetWindowLangIncludeName;
    AddInLib.WAMMGetWindowLangIncludeNameFoot = (int) &WAMMGetWindowLangIncludeNameFoot;
    AddInLib.WAMMDecodeRelativePaths = (int) &WAMMDecodeRelativePaths;
    AddInLib.WAMMRemoveRelativePaths = (int) &WAMMRemoveRelativePaths;
    AddInLib.WAMMEncodeRelativePaths = (int) &WAMMEncodeRelativePaths;
    AddInLib.WAMMRunUserCommand = (int) &WAMMRunUserCommand;
    AddInLib.WAMMRunCommandScript = (int) &WAMMRunCommandScript;

    AddInLib.ComDlgChooseColor = (int) &Wrapper_ComDlgChooseColor;
    AddInLib.ComDlgGetOpenFileName = (int) &Wrapper_ComDlgGetOpenFileName;
    AddInLib.ComDlgGetSaveFileName = (int) &Wrapper_ComDlgGetSaveFileName;
    AddInLib.ComDlgChooseFont = (int) &Wrapper_ComDlgChooseFont;
    AddInLib.ComDlgBrowseForFolder = (int) &Wrapper_ComDlgBrowseForFolder;
    AddInLib.ComDlgParseMultiFilesSelection = (int) &Wrapper_ComDlgParseMultiFilesSelection;

    AddInLib.WAMMDisplayHelpFile = (int) &WAMMDisplayHelpFile;
    AddInLib.WAMMRunDOSCmd = (int) &WAMMRunDOSCmd;
    AddInLib.WAMMRunDOSCmdCapture = (int) &WAMMRunDOSCmdCapture;
    AddInLib.WAMMGetWindowPath = (int) &WAMMGetWindowPath;
    AddInLib.WAMMIsFileWorkSpace = (int) &WAMMIsFileWorkSpace;
    AddInLib.WAMMIsFileProject = (int) &WAMMIsFileProject;
    AddInLib.WAMMGetCurrentChildState = (int) &WAMMGetCurrentChildState;
    AddInLib.GotoFileLine = (int) &GotoFileLine;
    AddInLib.WAMMFocusOnFile = (int) &WAMMFocusOnFile;
    AddInLib.WAMMGetFileNameFromTreeViewItem = (int) &WAMMGetFileNameFromTreeViewItem;
    AddInLib.WAMMGetLabelFromTreeViewItem = (int) &WAMMGetLabelFromTreeViewItem;
    AddInLib.WAMMOpenUnknownFile = (int) &WAMMOpenUnknownFile;
    AddInLib.WAMMHexToDec = (int) &WAMMHexToDec;
    AddInLib.WAMMDecToHex = (int) &WAMMDecToHex;
    AddInLib.WAMMDecToBin = (int) &WAMMDecToBin;
    AddInLib.WAMMHexToBin = (int) &WAMMHexToBin;
    AddInLib.WAMMBinToDec = (int) &WAMMBinToDec;
    AddInLib.WAMMBinToHex = (int) &WAMMBinToHex;
    AddInLib.WAMMHexToFlt = (int) &WAMMHexToFlt;
    AddInLib.WAMMFltToHex = (int) &WAMMFltToHex;
    AddInLib.WAMMGetProceduresList = (int) &WAMMGetProceduresList;
    AddInLib.WAMMGetLineFromFile = (int) &WAMMGetLineFromFile;
    AddInLib.WAMMCreateNewWindow = (int) &WAMMCreateNewWindow;
    AddInLib.WAMMClearWindow = (int) &WAMMClearWindow;
    AddInLib.WAMMReloadWindow = (int) &WAMMReloadWindow;
    AddInLib.WAMMCloseWindow = (int) &WAMMCloseWindow;
    AddInLib.WAMMCloseAllWindows = (int) &WAMMCloseAllWindows;
    AddInLib.WAMMSaveAllWindows = (int) &WAMMSaveAllWindows;
    AddInLib.WAMMPrintWindow = (int) &WAMMPrintWindow;
    AddInLib.WAMMSaveWindow = (int) &WAMMSaveWindow;
    AddInLib.WAMMUndo = (int) &WAMMUndo;
    AddInLib.WAMMRedo = (int) &WAMMRedo;
    AddInLib.WAMMCut = (int) &WAMMCut;
    AddInLib.WAMMCopy = (int) &WAMMCopy;
    AddInLib.WAMMCopyFilePathName = (int) &WAMMCopyFilePathName;
    AddInLib.WAMMCopyEntireText = (int) &WAMMCopyEntireText;
    AddInLib.WAMMPaste = (int) &WAMMPaste;
    AddInLib.WAMMDeleteSel = (int) &WAMMDeleteSel;
    AddInLib.WAMMDeleteLine = (int) &WAMMDeleteLine;
    AddInLib.WAMMDeleteToStart = (int) &WAMMDeleteToStart;
    AddInLib.WAMMDeleteToEnd = (int) &WAMMDeleteToEnd;
    AddInLib.WAMMSelectLine = (int) &WAMMSelectLine;
    AddInLib.WAMMSelectAll = (int) &WAMMSelectAll;
    AddInLib.WAMMSelectProc = (int) &WAMMSelectProc;
    AddInLib.WAMMFindNext = (int) &WAMMFindNext;
    AddInLib.WAMMFindPrevious = (int) &WAMMFindPrevious;
    AddInLib.WAMMFindSelection = (int) &WAMMFindSelection;
    AddInLib.GotoTop = (int) &GotoTop;
    AddInLib.GotoBottom = (int) &GotoBottom;
    AddInLib.GotoLine = (int) &GotoLine;
    AddInLib.GotoMatchingBracket = (int) &GotoMatchingBracket;
    AddInLib.GotoPrevWord = (int) &GotoPrevWord;
    AddInLib.GotoNextWord = (int) &GotoNextWord;
    AddInLib.GotoPrevLetter = (int) &GotoPrevLetter;
    AddInLib.GotoNextLetter = (int) &GotoNextLetter;
    AddInLib.GotoPrevLine = (int) &GotoPrevLine;
    AddInLib.GotoNextLine = (int) &GotoNextLine;
    AddInLib.GotoPrevPage = (int) &GotoPrevPage;
    AddInLib.GotoNextPage = (int) &GotoNextPage;
    AddInLib.WAMMGetMiniChildStruct = (int) &WAMMGetMiniChildStruct;
    AddInLib.WAMMGetIniFilePathName = (int) &WAMMGetIniFilePathName;
    AddInLib.WAMMGetQuickDirectory = (int) &WAMMGetQuickDirectory;
    AddInLib.WAMMGetContext = (int) &WAMMGetContext;
    AddInLib.WAMMGetcurrentLine = (int) &WAMMGetcurrentLine;
    AddInLib.WAMMSelectCurrentWord = (int) &WAMMSelectCurrentWord;
    AddInLib.WAMMGetCurrentWord = (int) &WAMMGetCurrentWord;
    AddInLib.InsertText = (int) &InsertText;
    AddInLib.WAMMInsertLine = (int) &WAMMInsertLine;
    AddInLib.WAMMInsertLines = (int) &WAMMInsertLines;
    AddInLib.WAMMSetText = (int) &WAMMSetText;
    AddInLib.WAMMGetCaretRealXCoordinate = (int) &WAMMGetCaretRealXCoordinate;
    AddInLib.WAMMGetCaretRealYCoordinate = (int) &WAMMGetCaretRealYCoordinate;
    AddInLib.WAMMSetFocusInsideWindow = (int) &WAMMSetFocusInsideWindow;
    AddInLib.WAMMRestoreMDIFromSysTray = (int) &WAMMRestoreMDIFromSysTray;
    AddInLib.WAMMInstallHookProc = (int) &WAMMInstallHookProc;
    AddInLib.WAMMUnInstallHookProc = (int) &WAMMUnInstallHookProc;
    AddInLib.WAMMGetCurrentLineNumber = (int) &WAMMGetCurrentLineNumber;
    AddInLib.WAMMGetCurrentColNumber = (int) &WAMMGetCurrentColNumber;
    AddInLib.WAMMGetCurrentLineText = (int) &WAMMGetCurrentLineText;
    AddInLib.WAMMGetLineText = (int) &WAMMGetLineText;
    AddInLib.WAMMWriteToOutputBox = (int) &WAMMWriteToOutputBox;
    AddInLib.WAMMEnumSourceWindows = (int) &WAMMEnumSourceWindows;
    AddInLib.WAMMAddInKillZombie = (int) &WAMMAddInKillZombie;
    AddInLib.WAMMSpAddInIsAvailable = (int) &WAMMSpAddInIsAvailable;
    AddInLib.WAMMMiscInputBox = (int) &WAMMMiscInputBox;
    AddInLib.WAMMIsChildReadOnly = (int) &IsChildReadOnly;
    AddInLib.WAMMSetChildReadOnly = (int) &SetChildReadOnly;
    AddInLib.WAMMCreateCustomChildDialog = (int) &Wrapper_WAMMCreateCustomChildDialog;
    AddInLib.WAMMCreateCodeMax = (int) &WAMMCreateCodeMax;
}

// -----------------------------------------------------------------------
// Create a stock dialog
int CALLBACK Wrapper_CreateStockModalDialog(int TemplateNumber, int DLeft, int DTop, int DWidth, int DHeight,
                                               HWND hParent, char *DTitle, DLGPROC WinProc, int Centered)
{
    int RetValue = 0;

    // We need to freeze our internal timer
    FreezeTimer = 1;
    switch(TemplateNumber)
    {
        case MODALDLG_STOCK_WIZARD:
            RetValue = CreateStockModalDialog(TemplateNumber, DLeft, DTop, DWidth, DHeight, hParent, DTitle, WinProc, Centered, (int) MAKEINTRESOURCE(MBMP_BASE + MBMP_WIZARD));
            break;
        default:
            RetValue = CreateStockModalDialog(TemplateNumber, DLeft, DTop, DWidth, DHeight, hParent, DTitle, WinProc, Centered, 0);
            break;
    }
    // And restart it
    FreezeTimer = 0;
    return(RetValue);
}

// -----------------------------------------------------------------------
// Chromatic AddIns Extra Services
// -----------------------------------------------------------------------

// -----------------------------------------------------------------------
// Get GUID from window
char * CALLBACK WAMMGetWindowLangGUID(HWND hForm)
{
    CStr ReturnValue;

    if(hForm != 0) ReturnValue = &GetCMLangGUID(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get Include from window
char * CALLBACK WAMMGetWindowLangInclude(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangInclude(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get Double slash from window
char * CALLBACK WAMMGetWindowLangDoubleSlash(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangDoubleSlash(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get comment from window 
char * CALLBACK WAMMGetWindowLangComment(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangComment(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get multi-comment from window
char * CALLBACK WAMMGetWindowLangMultiComment(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangMultiComment(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get multi-comment end from window
char * CALLBACK WAMMGetWindowLangMultiCommentEnd(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangMultiCommentEnd(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get proc from window
char * CALLBACK WAMMGetWindowLangProc(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangProc(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get endp from window
char * CALLBACK WAMMGetWindowLangEndp(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangEndp(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get interlace from window
int CALLBACK WAMMGetWindowLangProcInterlace(HWND hForm)
{
    if(hForm != 0) return(GetCMLangProcInterlace(hForm));
    else return(0);
}

// -----------------------------------------------------------------------
// Get orphan from window
int CALLBACK WAMMGetWindowLangProcOrphan(HWND hForm)
{
    if(hForm != 0) return(GetCMLangProcOrphan(hForm));
    else return(0);
}

// -----------------------------------------------------------------------
// Get openblock from window
char * CALLBACK WAMMGetWindowLangProcOpenBlock(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) ReturnValue = &GetCMLangProcOpenBlock(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get closeblock from window
char * CALLBACK WAMMGetWindowLangProcCloseBlock(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) return(StringCStrConvertToString(&GetCMLangProcCloseBlock(hForm)));
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get closeblock from window
char * CALLBACK WAMMGetWindowLangFileName(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) return(StringCStrConvertToString(&GetCMLangFileName(hForm)));
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get include name from window
char * CALLBACK WAMMGetWindowLangIncludeName(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) return(StringCStrConvertToString(&GetCMLangIncludeNameByhWnd(hForm)));
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Get include name from window
char * CALLBACK WAMMGetWindowLangIncludeNameFoot(HWND hForm)
{
    CStr ReturnValue;
    
    if(hForm != 0) return(StringCStrConvertToString(&GetCMLangIncludeNameFootByhWnd(hForm)));
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Decode relative paths
char * CALLBACK WAMMDecodeRelativePaths(char *PathName)
{
    CStr ReturnValue;
    
    ReturnValue = &StringConvertToCStr(PathName);
    if(strlen(PathName) != 0) ReturnValue = &ChangeRelativePaths(ReturnValue);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Remove relative paths
char * CALLBACK WAMMRemoveRelativePaths(char *PathName)
{
    CStr ReturnValue;
    
    ReturnValue = &StringConvertToCStr(PathName);
    if(strlen(PathName) != 0) ReturnValue = &RemoveRelativePaths(ReturnValue);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Encode relative paths
char * CALLBACK WAMMEncodeRelativePaths(char *PathName)
{
    CStr ReturnValue;

    ReturnValue = &StringConvertToCStr(PathName);
    if(strlen(PathName) != 0) ReturnValue = &ChangeAbsolutePaths(ReturnValue);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Run an user command
void CALLBACK WAMMRunUserCommand(int CmdNumber)
{
    RunUserCommand(CmdNumber);
}

// -----------------------------------------------------------------------
// Run a script command
void CALLBACK WAMMRunCommandScript(char *CommandScript, int SaveFiles)
{
    CStr TmpCom;
    
    FRMArgsEntered = 0;
    if(SaveFiles == 1) MCMD_SaveAll();
    TmpCom = &TranslateUserCmd(&StringConvertToCStr(CommandScript));
    if(FRMArgsEntered == 1)
    {
        FRMArgsEntered = 0;
        return;
    }
    TmpCom = &StringReplace(TmpCom, "\t", " ", 1, -1, Binary_Compare);
    Exec(&TmpCom, &StringReplace(TmpCom, "$", " ", 1, -1, Binary_Compare), 0);
}

// -----------------------------------------------------------------------
// Display a color selector
int CALLBACK Wrapper_ComDlgChooseColor(HWND hWnd, int *ColorToGet)
{
    int ReturnValue = 0;

    if(ComDlgChooseColor(hWnd, ColorToGet[0]) != 0)
    {
        ColorToGet[0] = MyColor.rgbResult;
        ReturnValue = 1;
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Display an open file selector
char * CALLBACK Wrapper_ComDlgGetOpenFileName(HWND hWnd, char *FilesFilter, char *PrimaryDir, int MultiSelect)
{
    CStr LdFile;
    CStr ReturnValue;

    LdFile = &ComDlgGetOpenFileName(hWnd, &StringConvertToCStr(FilesFilter), &StringConvertToCStr(PrimaryDir), MultiSelect, CurrentDir);
    if(LdFile.Len() != 0) ReturnValue.Set_String(LdFile.Get_String());
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Display a multi files selector
char * CALLBACK Wrapper_ComDlgParseMultiFilesSelection(char *SelectedFiles, int (CALLBACK *EnumProc)(char *, int),
                                                         int SearchDirection, int UserValue)
{
    return(StringCStrConvertToString(&ComDlgParseMultiFilesSelection(&StringConvertToCStr(SelectedFiles), EnumProc, SearchDirection, UserValue)));
}

// -----------------------------------------------------------------------
// Display a save file selector
char * CALLBACK Wrapper_ComDlgGetSaveFileName(HWND hWnd, char *FilesFilter, char *PrimaryDir)
{
    CStr LdFile;
    CStr ReturnValue;

    LdFile = &ComDlgGetSaveFileName(hWnd, &StringConvertToCStr(FilesFilter), &StringConvertToCStr(PrimaryDir), CurrentDir);
    if(LdFile.Len() != 0) ReturnValue = LdFile;
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Choose a font
int CALLBACK Wrapper_ComDlgChooseFont(HWND hWnd, char *FntName, int FntSize,
                                         int FixedOnly, LPLOGFONT WALogFont,
                                         LPCHOOSEFONT WAMyFont)
{
    int i = 0;
    HDC FhDC = 0;
    CStr LocFntName;
    int ReturnValue = 0;

    LocFntName = &StringConvertToCStr(FntName);
    FhDC = GetDC(hWnd);
    WALogFont->lfHeight = -((int) (FntSize * GetDeviceCaps(FhDC, LOGPIXELSY)) / 72);
    WALogFont->lfWidth = 0;
    WALogFont->lfEscapement = 0;
    WALogFont->lfOrientation = 0;
    WALogFont->lfWeight = FW_NORMAL;
    WALogFont->lfItalic = 0;
    WALogFont->lfUnderline = 0;
    WALogFont->lfStrikeOut = 0;
    WALogFont->lfCharSet = DEFAULT_CHARSET;
    WALogFont->lfOutPrecision = OUT_DEFAULT_PRECIS;
    WALogFont->lfClipPrecision = CLIP_DEFAULT_PRECIS;
    WALogFont->lfQuality = DEFAULT_QUALITY;
    WALogFont->lfPitchAndFamily = DEFAULT_PITCH;
    for(i = 0; i <= LF_FACESIZE - 1; i++)
    {
        if(i == LocFntName.Len()) break;
        WALogFont->lfFaceName[i] = LocFntName.Mid(i + 1, 1).Asc();
    }
    WALogFont->lfFaceName[i] = 0;
    
    hMemFont = calloc(sizeof(MyLogFont), 1);
    if(hMemFont)
    {
        RtlCopyMemory(hMemFont, WALogFont, sizeof(MyLogFont));
        WAMyFont->lStructSize = sizeof(MyFont);
        WAMyFont->hwndOwner = hWnd;
        WAMyFont->lpLogFont = (LPLOGFONT) hMemFont;
        WAMyFont->iPointSize = FntSize * 10;
        if(FixedOnly == 1) WAMyFont->Flags = CF_FIXEDPITCHONLY | CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_LIMITSIZE;
        else WAMyFont->Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_LIMITSIZE;
        WAMyFont->rgbColors = 0;
        WAMyFont->lCustData = 0;
        WAMyFont->lpfnHook = 0;
        WAMyFont->lpTemplateName = "";
        WAMyFont->hInstance = 0;
        WAMyFont->lpszStyle = "";
        WAMyFont->nFontType = REGULAR_FONTTYPE;
        WAMyFont->nSizeMin = 8;
        WAMyFont->nSizeMax = 72;
        ReturnValue = ChooseFont(WAMyFont);
        RtlCopyMemory(WALogFont, (void *) hMemFont, sizeof(MyLogFont));
        free(hMemFont);
    }
    ReleaseDC(hWnd, FhDC);
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Browse directories
char * CALLBACK Wrapper_ComDlgBrowseForFolder(HWND hParent, char *BrowseTitle)
{
    CStr ReturnValue;

    ReturnValue = &ComDlgBrowseForFolder(hParent, &StringConvertToCStr(BrowseTitle));
    if(ReturnValue.Len() == 0)
    {
        return(0);
    }
    else
    {
        return(StringCStrConvertToString(ReturnValue));
    }
}

// -----------------------------------------------------------------------
// Load a .hlp/.chm/.col file
int CALLBACK WAMMDisplayHelpFile(char *HelpFile, char *HelpWord)
{
    return(OpenContextHelpFile(&StringConvertToCStr(HelpFile), &StringConvertToCStr(HelpWord)));
}

// -----------------------------------------------------------------------
// Run a DOS command
int CALLBACK WAMMRunDOSCmd(char *CmdName, char *CmdArgs, char *CmdDir, char *CmdOutputFile)
{
    return(RunDOSCmd(&StringConvertToCStr(CmdName), &StringConvertToCStr(CmdArgs), &StringConvertToCStr(CmdDir),
                     &StringConvertToCStr(CmdOutputFile)));
}

// -----------------------------------------------------------------------
// Run a DOS command and capture output
void CALLBACK WAMMRunDOSCmdCapture(char *CmdName, char *CmdArgs, char *CmdDir)
{
    CaptureDOSOutput(&StringConvertToCStr(CmdName), &StringConvertToCStr(CmdArgs), &StringConvertToCStr(CmdDir));
}

// -----------------------------------------------------------------------
// Focus on a CodeMax control
void CALLBACK WAMMSetFocusInsideWindow(HWND hWnd)
{
    ChildStruct = LoadStructure(hWnd);
    SetFocus(ChildStruct->hChildCodeMax);
}

// -----------------------------------------------------------------------
// Retrieve the path of the current child window
char * CALLBACK WAMMGetWindowPath(void)
{
    return(StringCStrConvertToString(&GetCurrentFileDir()));
}

// -----------------------------------------------------------------------
// Check if a given filename is a workspace
int CALLBACK WAMMIsFileWorkSpace(char *FileName)
{
    return(CheckWorkSpaceFile(&StringConvertToCStr(FileName)));
}

// -----------------------------------------------------------------------
// Check if a given filename is a project
int CALLBACK WAMMIsFileProject(char *FileName)
{
    return(CheckProjectFile(&StringConvertToCStr(FileName)));
}

// -----------------------------------------------------------------------
// Retrieve the current state of the current child window
int CALLBACK WAMMGetCurrentChildState(void)
{
    return(GetChildState());
}

// -----------------------------------------------------------------------
// Goto a line number of a given filename
HWND CALLBACK GotoFileLine(char *FileName, int LineNbr, int AddInRecents)
{
    return(GoToLine(&StringConvertToCStr(FileName), LineNbr, AddInRecents));
}

// -----------------------------------------------------------------------
// Focus on a given file
void CALLBACK WAMMFocusOnFile(char *FileName, int AddInRecents)
{
    FocusFile(&StringConvertToCStr(FileName), AddInRecents);
}

// -----------------------------------------------------------------------
// Retrieve a filename from a treeview item
char * CALLBACK WAMMGetFileNameFromTreeViewItem(HTREEITEM hItem)
{
    return(StringCStrConvertToString(&GetFileNameFromTreeView(hItem)));
}

// -----------------------------------------------------------------------
// Retrieve a label from a treeview item
char * CALLBACK WAMMGetLabelFromTreeViewItem(HTREEITEM hItem)
{
    return(StringCStrConvertToString(&GetLabelFromTreeView(hItem)));
}

// -----------------------------------------------------------------------
// Open an alien file
int CALLBACK WAMMOpenUnknownFile(char *FileName, int AddInRecent)
{
    return(OpenUnknownFile(&StringConvertToCStr(FileName), AddInRecent));
}

// -----------------------------------------------------------------------
// Convert a hexadecimal number into decimal
char * CALLBACK WAMMHexToDec(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&HexToDec(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a decimal number into hexadecimal
char * CALLBACK WAMMDecToHex(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&DecToHex(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a decimal number into binary
char * CALLBACK WAMMDecToBin(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&DecToBin(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a hexadecimal number into binary
char * CALLBACK WAMMHexToBin(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&HexToBin(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a binary number into decimal
char * CALLBACK WAMMBinToDec(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&BinToDec(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a binary number into hexadecimal
char * CALLBACK WAMMBinToHex(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&BinToHex(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a hexadecimal number into a floating point
char * CALLBACK WAMMHexToFlt(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&HexToFlt(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Convert a floating point number into hexadecimal
char * CALLBACK WAMMFltToHex(char *Number)
{
    LPCHILDDAT ChildStruct = LoadStructure(CurrentForm);
    return(StringCStrConvertToString(&FltToHex(ChildStruct->hChildCodeMax,
                                               &StringConvertToCStr(Number))));
}

// -----------------------------------------------------------------------
// Retrieve the procedure list contained in a file
char * CALLBACK WAMMGetProceduresList(char *FileName)
{
    return(StringCStrConvertToString(&GetProcedureList(&StringConvertToCStr(FileName))));
}

// -----------------------------------------------------------------------
// Retrieve a text line from a file
char * CALLBACK WAMMGetLineFromFile(HANDLE hFile, int LineNumber)
{
    CStr ReturnValue;
    int FlSize = 0;

    if(hFile != 0)
    {
        FlSize = GetFileSize(hFile, NULL);
        ReturnValue = &GetTxtLineFromFile((int) hFile, FlSize, LineNumber);
    }
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Create a new window
HWND CALLBACK WAMMCreateNewWindow(void)
{
    return(MCMD_New());
}

// -----------------------------------------------------------------------
// Clear a window
void CALLBACK WAMMClearWindow(HWND hForm)
{
    if(hForm != 0) ClearFile(hForm);
}

// -----------------------------------------------------------------------
// Reload a window
void CALLBACK WAMMReloadWindow(HWND hForm)
{
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(ChildStruct->FileLoaded == 1)
        {
            ClearFile(hForm);
            LoadFile(hForm);
        }
    }
}

// -----------------------------------------------------------------------
// Close a window
void CALLBACK WAMMCloseWindow(HWND hForm)
{
    if(NbForms != 0) if(hForm != 0) ControlClose(hForm);
    if(NbForms != 0) ClientSetPreviousChild(hMDIform.hClient);
}

// -----------------------------------------------------------------------
// Close all windows
void CALLBACK WAMMCloseAllWindows(void)
{
    MCMD_CloseAll();
}

// -----------------------------------------------------------------------
// Save all windows
void CALLBACK WAMMSaveAllWindows(void)
{
    MCMD_SaveAll();
}
    
// -----------------------------------------------------------------------
// Print a window
void CALLBACK WAMMPrintWindow(HWND hForm, int PrintSelection)
{
    if(NbForms != 0) if(hForm != 0) PrintFile(hForm, PrintSelection);
}

// -----------------------------------------------------------------------
// Save a window
char * CALLBACK WAMMSaveWindow(HWND hForm)
{
    CStr ReturnValue;

    if(NbForms != 0) if(hForm != 0) ReturnValue = &SaveIt(hForm);
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Undo typing
void CALLBACK WAMMUndo(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_Undo(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Redo typing
void CALLBACK WAMMRedo(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_Redo(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Cut command
void CALLBACK WAMMCut(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_Cut(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Copy command
void CALLBACK WAMMCopy(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_Copy(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Copy filepathname command
int CALLBACK WAMMCopyFilePathName(HWND hForm)
{
    int ReturnValue = 0;

    if(NbForms == 0) return(0);
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(ChildStruct->FileLoaded == 0) return(ReturnValue);
        ReturnValue = MiscClipBoardCopyText(&CMGetRealFile(ChildStruct->RFile));
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Copy entire text command
int CALLBACK WAMMCopyEntireText(HWND hForm)
{
    CStr EntText;
    int ReturnValue = 0;

    if(NbForms == 0) return(0);
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        EntText = &EntText.String(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1), 1);
        CM_GetTextAll(ChildStruct->hChildCodeMax, EntText.Get_String());
        ReturnValue = MiscClipBoardCopyText(EntText);
    }
    return(ReturnValue);
}

// -----------------------------------------------------------------------
// Paste command
void CALLBACK WAMMPaste(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_Paste(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Delete selection command
void CALLBACK WAMMDeleteSel(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_DeleteSel(ChildStruct->hChildCodeMax);
    }
}

// -----------------------------------------------------------------------
// Delete line command
void CALLBACK WAMMDeleteLine(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        LoadCurrentSel(ChildStruct->hChildCodeMax);
        CM_DeleteLine(ChildStruct->hChildCodeMax, CodeMaxCurRange.posStart.nLine);
    }
}

// -----------------------------------------------------------------------
// Delete to start of line command
void CALLBACK WAMMDeleteToStart(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEDELETETOSTART, -1);
    }
}

// -----------------------------------------------------------------------
// Delete to end of line command
void CALLBACK WAMMDeleteToEnd(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEDELETETOEND, 0);
    }
}

// -----------------------------------------------------------------------
// Select line command
void CALLBACK WAMMSelectLine(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_SELECTLINE, 0);
    }
}

// -----------------------------------------------------------------------
// Select all command
void CALLBACK WAMMSelectAll(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_SELECTALL, 0);
    }
}

// -----------------------------------------------------------------------
// Select a procedure in current window
int CALLBACK WAMMSelectProc(HWND hForm)
{
    if(NbForms == 0) if(hForm != 0) return(SelectProcedure(hForm));
    return(0);
}

// -----------------------------------------------------------------------
// Find next
void CALLBACK WAMMFindNext(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_FINDNEXT, 0);
    }
}

// -----------------------------------------------------------------------
// find previous
void CALLBACK WAMMFindPrevious(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_FINDPREV, 0);
    }
}

// -----------------------------------------------------------------------
// Find selection
void CALLBACK WAMMFindSelection(HWND hForm)
{
    CStr TxtToFind;

    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(GetCurrentLogicalSelLen(ChildStruct->hChildCodeMax) == 0)
        {
            TxtToFind = &GetCurrentWord(ChildStruct->hChildCodeMax);
        }
        else
        {
            TxtToFind = &GetCurrentLogicalSelText(ChildStruct->hChildCodeMax);
        }
        CM_SetFindText(ChildStruct->hChildCodeMax, TxtToFind.Get_String());
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_FINDNEXT, 0);
    }
}

// -----------------------------------------------------------------------
// Goto top
void CALLBACK GotoTop(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_GOTOLINE, 0);
    }
}

// -----------------------------------------------------------------------
// Goto bottom
void CALLBACK GotoBottom(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_GOTOLINE, CM_GetLineCount(ChildStruct->hChildCodeMax) - 1);
    }
}

// -----------------------------------------------------------------------
// Goto line
void CALLBACK GotoLine(HWND hForm, int LineNumber)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_GOTOLINE, LineNumber);
    }
}

// -----------------------------------------------------------------------
// Goto matching bracket
void CALLBACK GotoMatchingBracket(HWND hForm)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_GOTOMATCHBRACE, 0);
    }
}

// -----------------------------------------------------------------------
// Goto previous word
void CALLBACK GotoPrevWord(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_WORDLEFT, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_WORDLEFTEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto next word
void CALLBACK GotoNextWord(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_WORDRIGHT, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_WORDRIGHTEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto previous letter
void CALLBACK GotoPrevLetter(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_CHARLEFT, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_CHARLEFTEXTEND, 0);
        }
    }
} 

// -----------------------------------------------------------------------
// Goto next letter
void CALLBACK GotoNextLetter(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_CHARRIGHT, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_CHARRIGHTEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto previous line
void CALLBACK GotoPrevLine(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEUP, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEUPEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto next line
void CALLBACK GotoNextLine(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEDOWN, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_LINEDOWNEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto previous page
void CALLBACK GotoPrevPage(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_PAGEUP, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_PAGEUPEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Goto next page
void CALLBACK GotoNextPage(HWND hForm, int Selection)
{
    if(NbForms == 0) return;
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        if(CM_GetTextLengthAll(ChildStruct->hChildCodeMax, 1) == 0) return;
        if(Selection == 0)
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_PAGEDOWN, 0);
        }
        else
        {
            CM_ExecuteCmd(ChildStruct->hChildCodeMax, CMD_PAGEDOWNEXTEND, 0);
        }
    }
}

// -----------------------------------------------------------------------
// Get Mini child structure
void CALLBACK WAMMGetMiniChildStruct(HWND hForm, LPMINICHILDDAT MiniChildStruct)
{
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        MiniChildStruct->hChildCodeMax = ChildStruct->hChildCodeMax;
        MiniChildStruct->FileLoaded = ChildStruct->FileLoaded;
        if(ChildStruct->Language->Len() == 0)
        {
            MiniChildStruct->Language = "";
        }
        else
        {
            MiniChildStruct->Language = StringCStrConvertToString(ChildStruct->Language);
        }
        MiniChildStruct->ModifFlag = ChildStruct->ModifFlag;
        if(ChildStruct->ReadOnly == 1)
        {
            MiniChildStruct->ReadOnly = 1;
        }
        else
        {
            MiniChildStruct->ReadOnly = 0;
        }
        if(ChildStruct->Language->Len() == 0)
        {
            MiniChildStruct->FileName = "";
        }
        else
        {
            MiniChildStruct->FileName = StringCStrConvertToString(ChildStruct->RFile);
        }
    }
}

// -----------------------------------------------------------------------
// Retrieve the filename of an ini file
char * CALLBACK WAMMGetIniFilePathName(int FileNumber)
{
    CStr BufString;
    CStr ReturnValue;

    switch(FileNumber)
    {
        case INIFILE_MAIN:
            BufString = MainIniFile;
            break;
        case INIFILE_CURRENTUSERMENUS:
            BufString = UserMenusIniFile;
            break;
        case INIFILE_TOOLBARS:
            BufString = ToolbarsIniFile;
            break;
        case INIFILE_COLORS:
            BufString = ColorsIniFile;
            break;
        case INIFILE_FTPACCOUNTS:
            BufString = FtpAccountsIniFile;
            break;
        case INIFILE_SKINS:
            BufString = SkinsIniFile;
            break;
        case INIFILE_PROJECTSTYPES:
            BufString = ProjectsIniFile;
            break;
        case INIFILE_LANGUAGES:
            BufString = LanguagesIniFile;
            break;
        case INIFILE_DATES:
            BufString = DatesIniFile;
            break;
        case INIFILE_CGREP:
            BufString = cGrepIniFile;
            break;
        case INIFILE_FILTERS:
            BufString = FiltersIniFile;
            break;
        default:
            BufString = "";
            break;
    }
    ReturnValue = BufString;
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Retrieve a stock directory
char * CALLBACK WAMMGetQuickDirectory(int DirNumber)
{
    switch(DirNumber)
    {
        case DIR_ROOT:
            return(Dirs[DirNumber]);
        case DIR_BIN:
            return(Dirs[DirNumber]);
        case DIR_INCLUDE:
            return(Dirs[DirNumber]);
        case DIR_LIB:
            return(Dirs[DirNumber]);
        case DIR_HELP:
            return(Dirs[DirNumber]);
        case DIR_MAIN:
            return(Dirs[DirNumber]);
        case DIR_WIN:
            return(Dirs[DirNumber]);
        case DIR_WINSYS:
            return(Dirs[DirNumber]);
        case DIR_TEMP:
            return(Dirs[DirNumber]);
        case DIR_TEMPLATES:
            return(Dirs[DirNumber]);
        case DIR_PROJECTS:
            return(Dirs[DirNumber]);
        case DIR_MAINHELP:
            return(Dirs[DirNumber]);
        case DIR_SNIPPETS:
            return(Dirs[DirNumber]);
        case DIR_DATABASES:
            return(Dirs[DirNumber]);
        case DIR_SKINS:
            return(Dirs[DirNumber]);
        case DIR_LANGUAGES:
            return(Dirs[DirNumber]);
        case DIR_DOWNLOADS:
            return(Dirs[DirNumber]);
        case DIR_ADDINS:
            return(Dirs[DirNumber]);
        case DIR_CONFIG:
            return(Dirs[DirNumber]);
        case DIR_MENUS:
            return(Dirs[DirNumber]);
        case DIR_WIZARDS:
            return(Dirs[DirNumber]);
        case DIR_FILTERS:
            return(Dirs[DirNumber]);
        case DIR_EXTRACODE:
            return(Dirs[DirNumber]);
        case DIR_LANGSCRIPTS:
            return(Dirs[DirNumber]);
        case DIR_TOOLS:
            return(Dirs[DirNumber]);
        case DIR_SCRIPTS:
            return(Dirs[DirNumber]);
        case DIR_MACROS:
            return(Dirs[DirNumber]);
        default:
            return("");
    }
}

// -----------------------------------------------------------------------
// Fill main context
void CALLBACK WAMMGetContext(LPADDINCONTEXT VarsStruct)
{
    VarsStruct->Version = AppRevMin | (AppRevMaj << 8) | (AppVersion << 12);
    VarsStruct->NbrChilds = NbForms;
    VarsStruct->hInstance = ApphInstance;
    VarsStruct->ActiveProject = ProjectOn;

    VarsStruct->OSType = OSTYPE_WINDOWS_9X;
    if(WindowsNT) VarsStruct->OSType = OSTYPE_WINDOWS_NT;
    if(Windows2K) VarsStruct->OSType = OSTYPE_WINDOWS_2K;
    if(WindowsXP) VarsStruct->OSType = OSTYPE_WINDOWS_XP;
    if(Windows7) VarsStruct->OSType = OSTYPE_WINDOWS_7;

    if(FullScreenMode == 1) VarsStruct->FullScreenMode = 1;
    else VarsStruct->FullScreenMode = 0;

    if(SysTrayMode == 1) VarsStruct->SysTrayMode = 1;
    else VarsStruct->SysTrayMode = 0;

    VarsStruct->hMDI = hMDIform.hWnd;
    VarsStruct->hClient = hMDIform.hClient;
    VarsStruct->hAccelerators = hGlobAccelerators;
    
    if(NbForms == 0)
    {
        VarsStruct->hCurrentChild = 0;
        VarsStruct->hCurrentCodeMax = 0;
    }
    else
    {
        VarsStruct->hCurrentChild = CurrentForm;
        ChildStruct = LoadStructure(CurrentForm);
        VarsStruct->hCurrentCodeMax = ChildStruct->hChildCodeMax;
    }
    VarsStruct->hRebar = hRebar;
    VarsStruct->hTreeView = hTreeView;
    VarsStruct->hWindowsList = hWindowsListView;
    VarsStruct->hStatusBar = hStatusBar;
    VarsStruct->hOutputBox = hStatusBox;
    VarsStruct->hDebugBox = hDebugBox;
    VarsStruct->hOutputSysTab = hOutputSysTab;
    VarsStruct->hEmptyImageList = GlobalImageList3;
    VarsStruct->hMainImageList = GlobalImageList1;
    VarsStruct->hLittleImageList = GlobalImageList2;
    VarsStruct->hControlsImageList = GlobalImageList4;
    VarsStruct->hDialogEdImageList = GlobalImageList5;
    VarsStruct->MDIhWndProc = CurrentMDIProc;
    VarsStruct->ChildCreateProc = CurrentMDIChildInitProc;
    VarsStruct->ChildhWndProc = CurrentMDIChildProc;
    VarsStruct->CodeMaxhWndProc = CurrentCodeMaxProc;
    VarsStruct->hProjectToolbar = hProjectToolbar;
    VarsStruct->hProjectPager = hProjectPager;
    VarsStruct->hWindowsToolbar = hWindowsToolbar;
    VarsStruct->hWindowsPager = hWindowsPager;
    VarsStruct->hOutputBoxToolbar = hStatusToolBar;
    VarsStruct->hOutputBoxPager = hStatusPager;
    VarsStruct->ColdStart = FirstStart;
}

// -----------------------------------------------------------------------
// Fill main context
int CALLBACK WAMMGetContextElement(int Idx)
{
    switch(Idx)
    {
        case 0:
            return(0);

        case 1:
            return(AppRevMin | (AppRevMaj << 8) | (AppVersion << 12));

        case 2:
            return(NbForms);

        case 3:
            return(ProjectOn);

        case 4:
            return((int) ApphInstance);

        case 5:
            if(WindowsNT) return(OSTYPE_WINDOWS_NT);
            if(Windows2K) return(OSTYPE_WINDOWS_2K);
            if(WindowsXP) return(OSTYPE_WINDOWS_XP);
            if(Windows7) return(OSTYPE_WINDOWS_7);
            else return(OSTYPE_WINDOWS_9X);

        case 6:
            if(FullScreenMode == 1) return(1);
            else return(0);

        case 7:
            if(SysTrayMode == 1) return(1);
            else return(0);

        case 8:
            return((int) hMDIform.hWnd);

        case 9:
            return((int) hMDIform.hClient);

        case 10:
            return((int) hGlobAccelerators);
    
        case 11:
            return((int) hTreeView);

        case 12:
            return((int) hWindowsListView);

        case 13:
            return((int) hStatusBar);

        case 14:
            return((int) hStatusBox);

        case 15:
            return((int) hDebugBox);

        case 16:
            return((int) hOutputSysTab);

        case 17:
            if(NbForms == 0) {
                return(0);
            } else {
                return((int) CurrentForm);
            }
            break;

        case 18:
            if(NbForms == 0)
            {
                return(0);
            }
            else
            {
                ChildStruct = LoadStructure(CurrentForm);
                return((int) ChildStruct->hChildCodeMax);
            }
            break;

        case 19:
            return((int) hRebar);

        case 20:
            return((int) GlobalImageList3);

        case 21:
            return((int) GlobalImageList1);

        case 22:
            return((int) GlobalImageList2);

        case 23:
            return((int) GlobalImageList4);

        case 24:
            return((int) GlobalImageList5);

        case 25:
            return((int) CurrentMDIProc);

        case 26:
            return((int) CurrentMDIChildInitProc);

        case 27:
            return((int) CurrentMDIChildProc);

        case 28:
            return((int) CurrentCodeMaxProc);

        case 29:
            return((int) hProjectToolbar);

        case 30:
            return((int) hProjectPager);

        case 31:
            return((int) hWindowsToolbar);

        case 32:
            return((int) hWindowsPager);

        case 33:
            return((int) hStatusToolBar);

        case 34:
            return((int) hStatusPager);

        case 35:
            return(FirstStart);

        default:
            return(0);
    }
}

// -----------------------------------------------------------------------
// Get current line
char * CALLBACK WAMMGetcurrentLine(HWND hForm)
{
    CStr ReturnValue;
    
    if(NbForms == 0) return(StringCStrConvertToString(ReturnValue));
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        ReturnValue = &RetrieveCurrentLine(ChildStruct->hChildCodeMax);
    }
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Select current word
char * CALLBACK WAMMSelectCurrentWord(HWND hForm)
{
    CStr ReturnValue;

    if(NbForms == 0) return(StringCStrConvertToString(ReturnValue));
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        ReturnValue = &SelectCurrentWord(ChildStruct->hChildCodeMax);
    }
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Retrieve current word
char * CALLBACK WAMMGetCurrentWord(HWND hForm)
{
    CStr ReturnValue;
    
    if(NbForms == 0) return(StringCStrConvertToString(ReturnValue));
    if(hForm != 0)
    {
        ChildStruct = LoadStructure(hForm);
        ReturnValue = &GetCurrentWord(ChildStruct->hChildCodeMax);
    }
    return(StringCStrConvertToString(ReturnValue));
}

// -----------------------------------------------------------------------
// Insert a text at current position
void CALLBACK InsertText(HWND hForm, char *Txt)
{
    if(NbForms == 0) return;
    if(hForm != 0) SmartInsert(hForm, &StringConvertToCStr(Txt));
}

// -----------------------------------------------------------------------
// Insert a text at current position and jump to next line
void CALLBACK WAMMInsertLine(HWND hForm, char *Txt)
{
    if(NbForms == 0) return;
    if(hForm != 0) SmartInsertLine(hForm, &StringConvertToCStr(Txt));
}

// -----------------------------------------------------------------------
// Insert a file at current position
void CALLBACK WAMMInsertLines(HWND hForm, int Txt)
{
    if(NbForms == 0) return;
    if(hForm != 0) SmartInsertFile(hForm, Txt);
}

// -----------------------------------------------------------------------
// Set the text in a window
void CALLBACK WAMMSetText(HWND hForm, char *Txt)
{
    if(NbForms == 0) return;
    if(hForm != 0) SendTextToChild(hForm, &StringConvertToCStr(Txt));
}

// -----------------------------------------------------------------------
// Restore the MDI form
void CALLBACK WAMMRestoreMDIFromSysTray(void) {
    SysTrayMode = 0;
    RestoreMDI(hMDIform.hWnd);
}

// -----------------------------------------------------------------------
// Hook chaining
int CALLBACK WAMMInstallHookProc(int HookAddress, int HookType)
{
    int i = 0;
    int FoundHook = 0;

    switch(HookType)
    {
        case HOOK_MDICREATE:
            for(i = 0; i < MDICreateHooks.Amount(); i++)
            {
                if(MDICreateHooks.Get(i)->Content == 0)
                {
                    if((MDICreateHooks.Amount() - 1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                MDICreateHooks.Set(i, HookAddress);
                MDICreateHooksNbr.Set(i, HookNbr);
            }
            else
            {
                // Obtain a new hooking slot
                MDICreateHooks.Add(0L);
                MDICreateHooksNbr.Add(0L);
            }
            break;
        case HOOK_MDI:
            for(i = 0; i < MDIHooks.Amount(); i++)
            {
                if(MDIHooks.Get(i)->Content == 0)
                {
                    if((MDIHooks.Amount() - 1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                MDIHooks.Set(i, (DLGPROC) HookAddress);
                MDIHooksNbr.Set(i, HookNbr);
            }
            else
            {
                // Obtain a new hooking slot
                MDIHooks.Add((DLGPROC) 0L);
                MDIHooksNbr.Add(0L);
            }
            break;
        case HOOK_MDICLIENT:
            for(i = 0; i < MDIClientHooks.Amount(); i++)
            {
                if(MDIClientHooks.Get(i)->Content == 0)
                {
                    if((MDIClientHooks.Amount() - 1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                MDIClientHooks.Set(i, (DLGPROC) HookAddress);
                MDIClientHooksNbr.Set(i, HookNbr);
            }
            else
            {
                // Obtain a new hooking slot
                MDIClientHooks.Add((DLGPROC) 0L);
                MDIClientHooksNbr.Add(0L);
            }
            break;
        case HOOK_CHILDCREATE:
            for(i = 0; i < ChildCreateHooks.Amount(); i++)
            {
                if(ChildCreateHooks.Get(i)->Content == 0)
                {
                    if((ChildCreateHooks.Amount() - 1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                ChildCreateHooks.Set(i, HookAddress);
                ChildCreateHooksNbr.Set(i, HookNbr);
            }
            else
            {
                ChildCreateHooks.Add(0L);
                ChildCreateHooksNbr.Add(0L);
            }
            break;
        case HOOK_CHILD:
            for(i = 0; i < ChildHooks.Amount(); i++)
            {
                if(ChildHooks.Get(i)->Content == 0)
                {
                    if((ChildHooks.Amount() - 1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                ChildHooks.Set(i, (DLGPROC) HookAddress);
                ChildHooksNbr.Set(i, HookNbr);
            }
            else
            {
                ChildHooks.Add((DLGPROC) 0L);
                ChildHooksNbr.Add(0L);
            }
            break;
        case HOOK_CMAXXX:
            for(i = 0; i < CodeMaxHooks.Amount(); i++)
            {
                if(CodeMaxHooks.Get(i)->Content == 0)
                {
                    if((CodeMaxHooks.Amount() -1) == i) FoundHook = 1;
                    break;
                }
            }
            HookNbr++;
            if(FoundHook == 1)
            {
                CodeMaxHooks.Set(i, (DLGPROC) HookAddress);
                CodeMaxHooksNbr.Set(i, HookNbr);
            }
            else
            {
                CodeMaxHooks.Add((DLGPROC) 0L);
                CodeMaxHooksNbr.Add(0L);
            }
            break;
    }
    return(HookNbr);
}

void CALLBACK WAMMUnInstallHookProc(int HookAddress, int HookType, int HookNumber)
{
    int i = 0;
    int FoundHook = 0;

    switch(HookType)
    {
        case HOOK_MDICREATE:
            for(i = 0; i < MDICreateHooks.Amount(); i++)
            {
                if(MDICreateHooks.Get(i)->Content == HookAddress)
                {
                    // Good hook number ?
                    if(MDICreateHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) MDICreateHooks.Set(i, 0L);
            break;
        case HOOK_MDI:
            for(i = 0; i < MDIHooks.Amount(); i++)
            {
                if(MDIHooks.Get(i)->Content == (DLGPROC) HookAddress)
                {
                    // Good hook number ?
                    if(MDIHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) MDIHooks.Set(i, 0L);
            break;
        case HOOK_MDICLIENT:
            for(i = 0; i < MDIClientHooks.Amount(); i++)
            {
                if(MDIClientHooks.Get(i)->Content == (DLGPROC) HookAddress)
                {
                    // Good hook number ?
                    if(MDIClientHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) MDIClientHooks.Set(i, 0L);
            break;
        case HOOK_CHILDCREATE:
            for(i = 0; i < ChildCreateHooks.Amount(); i++)
            {
                if(ChildCreateHooks.Get(i)->Content == HookAddress)
                {
                    if(ChildCreateHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) ChildCreateHooks.Set(i, 0L);
            break;
        case HOOK_CHILD:
            for(i = 0; i < ChildHooks.Amount(); i++)
            {
                if(ChildHooks.Get(i)->Content == (DLGPROC) HookAddress)
                {
                    if(ChildHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) ChildHooks.Set(i, 0L);
            break;
        case HOOK_CMAXXX:
            for(i = 0; i < CodeMaxHooks.Amount(); i++)
            {
                if(CodeMaxHooks.Get(i)->Content == (DLGPROC) HookAddress)
                {
                    if(CodeMaxHooksNbr.Get(i)->Content == HookNumber)
                    {
                        FoundHook = 1;
                        break;
                    }
                }
            }
            if(FoundHook == 1) CodeMaxHooks.Set(i, 0L);
            break;
    }
}

// -----------------------------------------------------------------------
// Retrieve the current line of a window
int CALLBACK WAMMGetCurrentLineNumber(HWND hWnd)
{
    ChildStruct = LoadStructure(hWnd);
    LoadCurrentSel(ChildStruct->hChildCodeMax);
    return(CodeMaxCurRange.posStart.nLine);
}

// -----------------------------------------------------------------------
// Retrieve the current col of a window
int CALLBACK WAMMGetCurrentColNumber(HWND hWnd)
{
    ChildStruct = LoadStructure(hWnd);
    LoadCurrentSel(ChildStruct->hChildCodeMax);
    return(CodeMaxCurRange.posStart.nCol);
}

// -----------------------------------------------------------------------
// Retrieve the current line text of a window
char * CALLBACK WAMMGetCurrentLineText(HWND hWnd)
{
    ChildStruct = LoadStructure(hWnd);
    LoadCurrentSel(ChildStruct->hChildCodeMax);
    return(StringCStrConvertToString(&CMGetCurrentLine(ChildStruct->hChildCodeMax, CodeMaxCurRange.posStart.nLine)));
}

// -----------------------------------------------------------------------
// Retrieve the current line text of a window
char * CALLBACK WAMMGetLineText(HWND hWnd, int Line)
{
    ChildStruct = LoadStructure(hWnd);
    return(StringCStrConvertToString(&CMGetCurrentLine(ChildStruct->hChildCodeMax, Line)));
}

// -----------------------------------------------------------------------
// Write a text into output box
void CALLBACK WAMMWriteToOutputBox(char *WAText)
{
    WriteToStatus(&StringConvertToCStr(WAText));
}

// -----------------------------------------------------------------------
// Enumerate the childs windows
void CALLBACK WAMMEnumSourceWindows(int CallBack)
{
    if(CallBack != 0)
    {
        if(NbForms != 0) EnumChildWindows(hMDIform.hWnd, &EnumChilds, CallBack);
    }
}
                    
BOOL CALLBACK EnumChilds(HWND hWnd, LPARAM lParam)
{
    if(NbForms == 0)
    {
        return(FALSE);
    }
    else
    {
        if(ControlIsWindowChild(hWnd) == 0) goto NoEnumChildsProc;
        if(GetWindowLong(hWnd, GWL_USERDATA) == 0) goto NoEnumChildsProc;
        if(lParam != 0) return(JumpToAddrArg((FARPROC) lParam, (int) hWnd));
NoEnumChildsProc:
        return(TRUE);
    }
}

// -----------------------------------------------------------------------
// An AddIn requested a kill
void CALLBACK WAMMAddInKillZombie(int CallBack)
{
    int i = 0;
    int FoundAddInProc = 0;

    if(CallBack == 0) return;
    // Search Unload routine address
    for(i = 0; i < AddInsFiles.Amount(); i++)
    {
        if(AddInsUnLoad.Get(i)->Content == (FARPROC) CallBack)
        {
            FoundAddInProc = 1;
            break;
        }
    }
    if(FoundAddInProc == 0) return;
    if(AddInsUnLoad.Get(i)->Content != 0)
    {
        JumpToAddr(AddInsUnLoad.Get(i)->Content);
    }
    RunningAddIns.Set(i, 0L);
    IniWriteKey("AddIns", "Running" + (CStr) StringNumberComplement(i, 3).Get_String(), RunningAddIns.Get(i)->Content, MainIniFile);
    // Change icon
    if(FRMAddInsListView != 0) ListViewSetSubItemImage(FRMAddInsListView, ICON_ADDINR, i, 0);
}
                    
// -----------------------------------------------------------------------
// Check if a DLL is a support AddIn
int CALLBACK WAMMSpAddInIsAvailable(char *AlienDllName)
{
    CStr BufString;

    BufString = Dirs[DIR_ADDINS];
    BufString += "\\";
    BufString += &StringConvertToCStr(AlienDllName);
    return(IsSpAddIn(BufString));
}

// -----------------------------------------------------------------------
// Chromatic standard inputbox
char * CALLBACK WAMMMiscInputBox(HWND hParent, char *NameTitle, int Icon, char *ValueToPass,
                                 int PromptLen, int PromptType, char *PromptIniKey)
{
    return(StringCStrConvertToString(&MiscInputBox(hParent,
                                                   &StringConvertToCStr(NameTitle),
                                                   Icon,
                                                   &StringConvertToCStr(ValueToPass),
                                                   PromptLen,
                                                   PromptType,
                                                   &StringConvertToCStr(PromptIniKey))));
}

// -----------------------------------------------------------------------
// WA Library wrappers for wide strings conversions
// -----------------------------------------------------------------------
    
int CALLBACK Wrapper_MenuSetItemText(HMENU hMenu, char *Wrapper_ItemText, int ItemID)
{
    return(MenuSetItemText(hMenu, &StringConvertToCStr(Wrapper_ItemText), ItemID));
}

int CALLBACK Wrapper_MenuAddString(HMENU hMenu, char *Wrapper_ItemText, int ItemID, int Enabled)
{
    return(MenuAddString(hMenu, &StringConvertToCStr(Wrapper_ItemText), ItemID, Enabled));
}

int CALLBACK Wrapper_MiscClipBoardCopyText(char *Wrapper_WATxt)
{
    return(MiscClipBoardCopyText(&StringConvertToCStr(Wrapper_WATxt)));
}

char * CALLBACK Wrapper_MiscClipBoardPasteText(void)
{
    return(StringCStrConvertToString(&MiscClipBoardPasteText()));
}

int CALLBACK Wrapper_ComboBoxAddItem(HWND Wrapper_WAhCB, char *Wrapper_WACBItemText, int Wrapper_WACBItemIndex)
{
    return(ComboBoxAddItem(Wrapper_WAhCB, &StringConvertToCStr(Wrapper_WACBItemText), Wrapper_WACBItemIndex));
}

char * CALLBACK Wrapper_ComboBoxGetCurrentItem(HWND Wrapper_WAhCB)
{
    return(StringCStrConvertToString(&ComboBoxGetCurrentItem(Wrapper_WAhCB)));
}

char * CALLBACK Wrapper_ComboBoxGetItem(HWND Wrapper_WAhCB, int Wrapper_WACBIndex)
{
    return(StringCStrConvertToString(&ComboBoxGetItem(Wrapper_WAhCB, Wrapper_WACBIndex)));
}

int CALLBACK Wrapper_ComboBoxItemExist(HWND Wrapper_WAhCB, char *Wrapper_WACBItem)
{
    return(ComboBoxItemExist(Wrapper_WAhCB, &StringConvertToCStr(Wrapper_WACBItem)));
}

void CALLBACK Wrapper_ComboBoxSaveInIniFile(HWND Wrapper_WAhCB, char *EntryToAdd, char *IniKey, char *IniFile)
{
    ComboBoxSaveInIniFile(Wrapper_WAhCB, &StringConvertToCStr(EntryToAdd),
                                         &StringConvertToCStr(IniKey),
                                         &StringConvertToCStr(IniFile));
    return;
}

void CALLBACK Wrapper_ComboBoxFillFromIniFile(HWND Wrapper_WAhCB, char *IniKey, char *IniFile)
{
    ComboBoxFillFromIniFile(Wrapper_WAhCB, &StringConvertToCStr(IniKey), &StringConvertToCStr(IniFile));
    return;
}

char * CALLBACK Wrapper_ControlGetClassName(HWND Wrapper_WAhWnd)
{
    return(StringCStrConvertToString(&ControlGetClassName(Wrapper_WAhWnd)));
}

char * CALLBACK Wrapper_ControlGetText(HWND Wrapper_WAhWnd)
{
    return(StringCStrConvertToString(&ControlGetText(Wrapper_WAhWnd)));
}

int CALLBACK Wrapper_ControlSetText(HWND Wrapper_WAhWnd, char *WAATextToSet)
{
    return(ControlSetText(Wrapper_WAhWnd, &StringConvertToCStr(WAATextToSet)));
}

HWND CALLBACK Wrapper_CreateButton(int Wrapper_WABLeft, int Wrapper_WABTop, int Wrapper_WABWidth, int Wrapper_WABHeight,
                                     HWND Wrapper_WAhParent, char *Wrapper_WABText, int Wrapper_WACtrlID, int Wrapper_WAImgType,
                                     HICON Wrapper_WAhImage, WNDPROC Wrapper_WAWinProc, int Wrapper_WAExtraStyle, int Wrapper_WAExtraExStyle)
{
    return(CreateButton(Wrapper_WABLeft,
                        Wrapper_WABTop,
                        Wrapper_WABWidth,
                        Wrapper_WABHeight,
                        Wrapper_WAhParent,
                        &StringConvertToCStr(Wrapper_WABText),
                        Wrapper_WACtrlID,
                        Wrapper_WAImgType,
                        Wrapper_WAhImage,
                        Wrapper_WAWinProc,
                        Wrapper_WAExtraStyle,
                        Wrapper_WAExtraExStyle | Buttons_StaticEdge));
}

int CALLBACK Wrapper_MiscMsgBox(HWND WAHParent, char *WAMBText, int WAMBType)
{
    return(MiscMsgBox(WAHParent, &StringConvertToCStr(WAMBText), WAMBType, Requesters));
}

HWND CALLBACK Wrapper_CreateCheckBox(int WABLeft, int WABTop, int WABWidth, int WABHeight, HWND WAHParent, char *WABText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle, int WAUnderState)
{
    return(CreateCheckBox(WABLeft,
                          WABTop,
                          WABWidth,
                          WABHeight,
                          WAHParent,
                          &StringConvertToCStr(WABText),
                          WACtrlID,
                          WAWinProc,
                          WAExtraStyle,
                          WAUnderState));
}

HWND CALLBACK Wrapper_CreateComboBox(int WABLeft, int WABTop, int WABWidth, int WABHeight, HWND WAHParent, char *WABText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle)
{
    return(CreateComboBox(WABLeft, WABTop, WABWidth, WABHeight, WAHParent,
                          &StringConvertToCStr(WABText), WACtrlID, WAWinProc, WAExtraStyle));
}

HWND CALLBACK Wrapper_CreateNonModalDialog(int WADLeft, int WADTop, int WADWidth, int WADHeight, HWND WAHParent, HMENU WAhMenu, HICON WAhIcon, char *WADTitle, void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WAWinProc, int WAWExStyle, int WAWStyle, int WAShowType)
{
    return(CreateNonModalDialog(WADLeft, WADTop, WADWidth, WADHeight, WAHParent, WAhMenu, WAhIcon,
                                &StringConvertToCStr(WADTitle), InitProc, WAWinProc, WAWExStyle, WAWStyle, WAShowType));
}

HWND CALLBACK Wrapper_CreateFrame(int WABLeft, int WABTop, int WABWidth, int WABHeight, HWND WAHParent, char *WABText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle)
{
    return(CreateFrame(WABLeft, WABTop, WABWidth, WABHeight, WAHParent,
                       &StringConvertToCStr(WABText), WACtrlID, WAWinProc, WAExtraStyle));
}

HWND CALLBACK Wrapper_CreateHexBox(int WAEDLeft, int WAEDTop, int WAEDWidth, int WAEDHeight, HWND WAHParent, char *WAEDText, int WACtrlID, int WAMaxDigits, int WAExtraStyle, int WAExtraExStyle)
{
    return(CreateHexBox(WAEDLeft, WAEDTop, WAEDWidth, WAEDHeight, WAHParent,
                        &StringConvertToCStr(WAEDText), WACtrlID, WAMaxDigits, WAExtraStyle, WAExtraExStyle));
}

HWND CALLBACK Wrapper_CreateLabel(int WALLeft, int WALTop, int WALWidth, int WALHeight, HWND WAHParent, char *WALText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle, HFONT WAhFont)
{
    return(CreateLabel(WALLeft, WALTop, WALWidth, WALHeight, WAHParent,
                       &StringConvertToCStr(WALText), WACtrlID, WAWinProc, WAExtraStyle, WAhFont));
}

HWND CALLBACK Wrapper_CreateMDIChildDialog(HWND WAHParent, char *WACTitle, HICON WAhIcon, void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WAWinProc, int WAExtraStyle, int WAZeroPos, char *WACustomClass)
{
    return(CreateMDIChildDialog(WAHParent,
                                &StringConvertToCStr(WACTitle), WAhIcon, InitProc, WAWinProc, WAExtraStyle, WAZeroPos,
                                &StringConvertToCStr(WACustomClass)));
}

HWND CALLBACK Wrapper_CreateMDIDialog(int WAMDILeft, int WAMDITop, int WAMDIWidth, int WAMDIHeight, HWND WAHParent, HMENU WAhMenu, HICON WAhIcon, char *WAMDITitle, void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WAWinProc, int WAExtraStyle, int WAShowType)
{
    return(CreateMDIDialog(WAMDILeft, WAMDITop, WAMDIWidth, WAMDIHeight, WAHParent, WAhMenu, WAhIcon,
                           &StringConvertToCStr(WAMDITitle), InitProc, WAWinProc, WAExtraStyle, WAShowType));
}

int CALLBACK Wrapper_CreateModalDialog(int WADLeft, int WADTop, int WADWidth, int WADHeight, HWND WAHParent, DLGPROC WAWinProc, int WAExtraStyle, int WACentered)
{
    return(CreateModalDialog(WADLeft, WADTop, WADWidth, WADHeight, WAHParent, WAWinProc, WAExtraStyle, WACentered));
}

HWND CALLBACK Wrapper_CreateRadioButton(int WABLeft, int WABTop, int WABWidth, int WABHeight, HWND WAHParent, char *WABText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle)
{
    return(CreateRadioButton(WABLeft, WABTop, WABWidth, WABHeight, WAHParent,
                             &StringConvertToCStr(WABText), WACtrlID, WAWinProc, WAExtraStyle));
}

HWND CALLBACK Wrapper_CreateRichTextBox(int WAEDLeft, int WAEDTop, int WAEDWidth, int WAEDHeight, HWND WAHParent, char *WAEDText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle, int WASetborder)
{
    return(CreateRichTextBox(WAEDLeft, WAEDTop, WAEDWidth, WAEDHeight, WAHParent,
                             &StringConvertToCStr(WAEDText), WACtrlID, WAWinProc, WAExtraStyle, WASetborder));
}

HWND CALLBACK Wrapper_CreateSplashDialog(int WADLeft, int WADTop, int WADWidth, int WADHeight, char *WADTitle, HWND WAHParent, HMENU WAhMenu, HICON WAhIcon, void (CALLBACK *InitProc)(HWND hwnd), WNDPROC WAWinProc, int WAWExStyle, int WAWStyle, int WAShowType)
{
    return(CreateSplashDialog(WADLeft, WADTop, WADWidth, WADHeight,
                              &StringConvertToCStr(WADTitle), WAHParent, WAhMenu, WAhIcon,
                              InitProc, WAWinProc, WAWExStyle, WAWStyle, WAShowType));
}

HWND CALLBACK Wrapper_CreateStatusBar(char *WASBText, int WARaiseType, HWND WAHParent, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle)
{
    return(CreateStatusBar(&StringConvertToCStr(WASBText), WARaiseType, WAHParent, WACtrlID, WAWinProc, WAExtraStyle));
}

HWND CALLBACK Wrapper_CreateTextBox(int WAEDLeft, int WAEDTop, int WAEDWidth, int WAEDHeight, HWND WAHParent, char *WAEDText, int WACtrlID, WNDPROC WAWinProc, int WAExtraStyle, int WAExtraExStyle)
{
    return(CreateTextBox(WAEDLeft, WAEDTop, WAEDWidth, WAEDHeight, WAHParent,
                         &StringConvertToCStr(WAEDText), WACtrlID, WAWinProc, WAExtraStyle, WAExtraExStyle));
}

char * CALLBACK Wrapper_DateGetDay(void)
{
    return(StringCStrConvertToString(&DateGetDay()));
}

char * CALLBACK Wrapper_DateGetFormat(char *Dateformat)
{
    return(StringCStrConvertToString(&DateGetFormat(&StringConvertToCStr(Dateformat))));
}

char * CALLBACK Wrapper_DateGetHour(void)
{
    return(StringCStrConvertToString(&DateGetHour()));
}

char * CALLBACK Wrapper_DateGetMinutes(void)
{
    return(StringCStrConvertToString(&DateGetMinutes()));
}

char * CALLBACK Wrapper_DateGetMonth(void)
{
    return(StringCStrConvertToString(&DateGetMonth()));
}

char * CALLBACK Wrapper_DateGetNow(int WAReportSeconds)
{
    return(StringCStrConvertToString(&DateGetNow(WAReportSeconds)));
}

char * CALLBACK Wrapper_DateGetSeconds(void)
{
    return(StringCStrConvertToString(&DateGetSeconds()));
}

char * CALLBACK Wrapper_DateGetTimeFormat(char *Dateformat)
{
    return(StringCStrConvertToString(&DateGetTimeFormat(&StringConvertToCStr(Dateformat))));
}

char * CALLBACK Wrapper_DateGetYear(void)
{
    return(StringCStrConvertToString(&DateGetYear()));
}

HANDLE CALLBACK Wrapper_FileCreateEmpty(char *FileName, int WASecurity)
{
    return(FileCreateEmpty(&StringConvertToCStr(FileName), WASecurity));
}

int CALLBACK Wrapper_FileExist(char *FileToSearch)
{
    return(FileExist(&StringConvertToCStr(FileToSearch)));
}

int CALLBACK Wrapper_FileGetAccessedTime(char *FileName, LPFILETIME FileAccessedTime)
{
    return(FileGetAccessedTime(&StringConvertToCStr(FileName), FileAccessedTime));
}

int CALLBACK Wrapper_FileGetCreationTime(char *FileName, LPFILETIME FileCreationTime)
{
    return(FileGetCreationTime(&StringConvertToCStr(FileName), FileCreationTime));
}

char * CALLBACK Wrapper_FileGetDirectory(char *FileName)
{
    return(StringCStrConvertToString(&FileGetDirectory(&StringConvertToCStr(FileName))));
}

char * CALLBACK Wrapper_FileGetExtension(char *FileName)
{
    return(StringCStrConvertToString(&FileGetExtension(&StringConvertToCStr(FileName))));
}

char * CALLBACK Wrapper_FileGetFileName(char *FileName)
{
    return(StringCStrConvertToString(&FileGetFileName(&StringConvertToCStr(FileName))));
}

int CALLBACK Wrapper_FileGetSize(char *FileName)
{
    return(FileGetSize(&StringConvertToCStr(FileName)));
}

int CALLBACK Wrapper_FileGetWriteTime(char *FileName, LPFILETIME FileWriteTime)
{
    return(FileGetWriteTime(&StringConvertToCStr(FileName), FileWriteTime));
}

int CALLBACK Wrapper_FileIsDirectory(char *FileToSearch)
{
    return(FileIsDirectory(&StringConvertToCStr(FileToSearch)));
}

HANDLE CALLBACK Wrapper_FileOpenR(char *FileName) {
    return(FileOpenR(&StringConvertToCStr(FileName)));
}

HANDLE CALLBACK Wrapper_FileOpenW(char *FileName, int FilePos)
{
    return(FileOpenW(&StringConvertToCStr(FileName), FilePos));
}

HANDLE CALLBACK Wrapper_FileOpenWAppend(char *FileName)
{
    return(FileOpenWAppend(&StringConvertToCStr(FileName)));
}

char * CALLBACK Wrapper_FileRemoveExtension(char *FileName)
{
    return(StringCStrConvertToString(&FileRemoveExtension(&StringConvertToCStr(FileName))));
}

char * CALLBACK Wrapper_FileReplaceExtension(char *FileName, char *WANewExtension)
{
    return(StringCStrConvertToString(&FileReplaceExtension(&StringConvertToCStr(FileName),& StringConvertToCStr(WANewExtension))));
}

int CALLBACK Wrapper_FileIsReadOnly(char *FileToCheck)
{
    return(FileIsReadOnly(&StringConvertToCStr(FileToCheck)));
}

int CALLBACK Wrapper_FileIsUnix(char *FileToCheck)
{
    return(FileIsUnix(&StringConvertToCStr(FileToCheck)));
}

HGLOBAL CALLBACK Wrapper_FileLoadIntoMem(char *FileToLoad, int *BytesRd)
{
    return(FileLoadIntoMem(&StringConvertToCStr(FileToLoad), BytesRd));
}

int CALLBACK Wrapper_FileSaveFromMem(char *FileToSave, int MemToSave, int LenToSave)
{
    return(FileSaveFromMem(&StringConvertToCStr(FileToSave), MemToSave, LenToSave));
}

char * CALLBACK Wrapper_FileDir(char *WAWildCard, int FileType)
{
    return(StringCStrConvertToString(&FileDir(&StringConvertToCStr(WAWildCard), FileType)));
}

int CALLBACK Wrapper_FileWriteLine(HANDLE FileHandle, char *WALineToWrite)
{
    return(FileWriteLine(FileHandle, &StringConvertToCStr(WALineToWrite)));
}

char * CALLBACK Wrapper_FTPGetEntryDate(char *WADirEntry)
{
    return(StringCStrConvertToString(&FTPGetEntryDate(&StringConvertToCStr(WADirEntry))));
}

char * CALLBACK Wrapper_FTPGetEntryFileAttributes(char *WADirEntry)
{
    return(StringCStrConvertToString(&FTPGetEntryFileAttributes(&StringConvertToCStr(WADirEntry))));
}

char * CALLBACK Wrapper_FTPGetEntryFileName(char *WADirEntry)
{
    return(StringCStrConvertToString(&FTPGetEntryFileName(&StringConvertToCStr(WADirEntry))));
}

char * CALLBACK Wrapper_FTPGetEntryFileSize(char *WADirEntry)
{
    return(StringCStrConvertToString(&FTPGetEntryFileSize(&StringConvertToCStr(WADirEntry))));
}

int CALLBACK Wrapper_FTPIsEntryDir(char *WADirEntry)
{
    return(FTPIsEntryDir(&StringConvertToCStr(WADirEntry)));
}

int CALLBACK Wrapper_GDIGetTextHeight(HWND WAhWnd, HFONT WAhFont, char *WATxt)
{
    return(GDIGetTextHeight(WAhWnd, WAhFont, &StringConvertToCStr(WATxt)));
}

int CALLBACK Wrapper_GDIGetTextWidth(HWND WAhWnd, HFONT WAhFont, char *WATxt)
{
    return(GDIGetTextWidth(WAhWnd, WAhFont, &StringConvertToCStr(WATxt)));
}

HFONT CALLBACK Wrapper_GDIObtainFont(char *WAFontNameToObtain, int WAFontSizeToObtain, HWND WAhWnd, int WABold, int WAItalic)
{
    return(GDIObtainFont(&StringConvertToCStr(WAFontNameToObtain), WAFontSizeToObtain, WAhWnd, WABold, WAItalic));
}

void CALLBACK Wrapper_GDIWriteClippedText(HDC WAhDC, int WAx, int WAy, int WAWidth, int WAHeight, char *WAText, int WATextColor, HFONT WAhTextFont, int WATextTransparent, int WABackGroundColor)
{
    GDIWriteClippedText(WAhDC, WAx, WAy, WAWidth, WAHeight,
                        &StringConvertToCStr(WAText), WATextColor, WAhTextFont, WATextTransparent, WABackGroundColor);
}

void CALLBACK Wrapper_GDIWriteText(HDC WAhDC, int WAx, int WAy, char *WAText, int WATextColor, HFONT WAhTextFont, int WATextTransparent, int WABackGroundColor)
{
    GDIWriteText(WAhDC, WAx, WAy,
                 &StringConvertToCStr(WAText), WATextColor, WAhTextFont, WATextTransparent, WABackGroundColor);
}

int CALLBACK Wrapper_IniDeleteKey(char *WASection, char *WAKey, char *File)
{
    return(IniDeleteKey(&StringConvertToCStr(WASection),
                        &StringConvertToCStr(WAKey),
                        &StringConvertToCStr(File)));
}

char * CALLBACK Wrapper_IniReadKey(char *WASection, char *WAKey, char *File)
{
    return(StringCStrConvertToString(&IniReadKey(&StringConvertToCStr(WASection),
                                                 &StringConvertToCStr(WAKey),
                                                 &StringConvertToCStr(File))));
}

int CALLBACK Wrapper_IniReadBoolKey(char *WASection, char *WAKey, char *File)
{
    return(IniReadBoolKey(&StringConvertToCStr(WASection),
                          &StringConvertToCStr(WAKey),
                          &StringConvertToCStr(File)));
}

int CALLBACK Wrapper_IniWriteKey(char *WASection, char *WAKey, char *WAValue, char *File)
{
    return(IniWriteKey(&StringConvertToCStr(WASection),
                       &StringConvertToCStr(WAKey),
                       &StringConvertToCStr(WAValue),
                       &StringConvertToCStr(File)));
}

int CALLBACK Wrapper_IniWriteSection(char *WASection, char *WAKey, char *File)
{
    return(IniWriteSection(&StringConvertToCStr(WASection),
                           &StringConvertToCStr(WAKey),
                           &StringConvertToCStr(File)));
}

int CALLBACK Wrapper_ListBoxAddItem(HWND WAhLB, char *WALBItemText, int WALBItemIndex)
{
    return(ListBoxAddItem(WAhLB, &StringConvertToCStr(WALBItemText), WALBItemIndex));
}

char * CALLBACK Wrapper_ListBoxGetCurrentItem(HWND WAhLB)
{
    return(StringCStrConvertToString(&ListBoxGetCurrentItem(WAhLB)));
}

char * CALLBACK Wrapper_ListBoxGetItem(HWND WAhLB, int WALBIndex)
{
    return(StringCStrConvertToString(&ListBoxGetItem(WAhLB, WALBIndex)));
}

int CALLBACK Wrapper_ListBoxItemExist(HWND WAhListBox, char *WACBItem)
{
    return(ListBoxItemExist(WAhListBox, &StringConvertToCStr(WACBItem)));
}

int CALLBACK Wrapper_ListBoxReplaceItem(HWND WAhLB, int WALBIndex, char *WALBNewItem)
{
    return(ListBoxReplaceItem(WAhLB, WALBIndex, &StringConvertToCStr(WALBNewItem)));
}

int CALLBACK Wrapper_ListBoxReplaceSelItem(HWND WAhLB, char *WBLBNewItemText)
{
    return(ListBoxReplaceSelItem(WAhLB, &StringConvertToCStr(WBLBNewItemText)));
}

int CALLBACK Wrapper_ListViewAddCol(HWND WAhListView, char *WALVColText, int WALVWidth, int WAColPosition)
{
    return(ListViewAddCol(WAhListView, &StringConvertToCStr(WALVColText), WALVWidth, WAColPosition));
}

int CALLBACK Wrapper_ListViewAddItem(HWND WAhListView, char *WALVItemText, int WALVItemPos, int WALVImage)
{
    return(ListViewAddItem(WAhListView, &StringConvertToCStr(WALVItemText), WALVItemPos, WALVImage));
}

int CALLBACK Wrapper_ListViewFindItem(HWND WAhListView, char *WALVItemText)
{
    return(ListViewFindItem(WAhListView, &StringConvertToCStr(WALVItemText)));
}

int CALLBACK Wrapper_ListViewFindSubItem(HWND WAhListView, char *WATextToFind, int WASubItemNbr, int WASearchCase)
{
    return(ListViewFindSubItem(WAhListView, &StringConvertToCStr(WATextToFind), WASubItemNbr, WASearchCase));
}

char * CALLBACK Wrapper_ListViewGetEditResult(int WAlParam)
{
    return(StringCStrConvertToString(&ListViewGetEditResult(WAlParam)));
}

char * CALLBACK Wrapper_ListViewGetHeaderLabel(HWND WAhListView, int WALVColNumber)
{
    return(StringCStrConvertToString(&ListViewGetHeaderLabel(WAhListView, WALVColNumber)));
}

char * CALLBACK Wrapper_ListViewGetItemText(HWND WAhListView, int WALVItemIndex, int WALVSubItemNumber)
{
    return(StringCStrConvertToString(&ListViewGetItemText(WAhListView, WALVItemIndex, WALVSubItemNumber)));
}

char * CALLBACK Wrapper_ListViewGetSelItemText(HWND WAhListView, int WALVSubItemNumber)
{
    return(StringCStrConvertToString(&ListViewGetSelItemText(WAhListView, WALVSubItemNumber)));
}

int CALLBACK Wrapper_ListViewSetSelItemText(HWND WAhListView, char *WALVItemText, int WALVSubItemNumber)
{
    return(ListViewSetSelItemText(WAhListView, &StringConvertToCStr(WALVItemText), WALVSubItemNumber));
}

int CALLBACK Wrapper_ListViewSetSubItem(HWND WAhListView, char *WALVItemText, int WALVItemPos, int WALVSubItemPos)
{
    return(ListViewSetSubItem(WAhListView, &StringConvertToCStr(WALVItemText), WALVItemPos, WALVSubItemPos));
}

char * CALLBACK Wrapper_MenuGetString(HMENU WAhMenu, int WAItemID)
{
    return(StringCStrConvertToString(&MenuGetString(WAhMenu, WAItemID)));
}

int CALLBACK Wrapper_RebarAddBand(HWND WAhRebar, HWND WAhChild, char *WARBText, int WARBYSize, int WAExtraStyle, int WAMinSize)
{
    return(RebarAddBand(WAhRebar, WAhChild, &StringConvertToCStr(WARBText), WARBYSize, WAExtraStyle, WAMinSize));
}

int CALLBACK Wrapper_RegistryDeleteKey(HKEY WAKeyRoot, char *WAKeyName, char *WASubKeyName, int WAKeyType)
{
    return(RegistryDeleteKey(WAKeyRoot, &StringConvertToCStr(WAKeyName), &StringConvertToCStr(WASubKeyName), WAKeyType));
}

char * CALLBACK Wrapper_RegistryGetKeyValue(HKEY WAKeyRoot, char *WAKeyName, char *WASubKeyRef)
{
    return(StringCStrConvertToString(&RegistryGetKeyValue(WAKeyRoot,
                                                          &StringConvertToCStr(WAKeyName),
                                                          &StringConvertToCStr(WASubKeyRef))));
}

int CALLBACK Wrapper_RegistryUpdateKey(HKEY WAKeyRoot, char *WAKeyName, char *WASubKeyName, char *WASubKeyValue, int WAKeyType)
{
    return(RegistryUpdateKey(WAKeyRoot,
                             &StringConvertToCStr(WAKeyName),
                             &StringConvertToCStr(WASubKeyName),
                             &StringConvertToCStr(WASubKeyValue), WAKeyType));
}

void CALLBACK Wrapper_MiscShellAddFileToRecents(char *FileName)
{
    MiscShellAddFileToRecents(&StringConvertToCStr(FileName));
}

int CALLBACK Wrapper_SocketConnect(SOCKET WAhSock, LPSOCKADDR_IN WASockStruct, int WAMessage, HWND WAhWnd, char *WAIP, int WAPort, int WATimeOut)
{
    return(SocketConnect(WAhSock, WASockStruct, WAMessage, WAhWnd,
                         &StringConvertToCStr(WAIP), WAPort, WATimeOut));
}

char * CALLBACK Wrapper_SocketReceiveASCIIDatas(SOCKET WAhSock)
{
    return(StringCStrConvertToString(&SocketReceiveASCIIDatas(WAhSock)));
}

int CALLBACK Wrapper_SocketSendASCIIDatasCR(SOCKET WAhSock, char *WABuffer)
{
    return(SocketSendASCIIDatasCR(WAhSock, &StringConvertToCStr(WABuffer)));
}

int CALLBACK Wrapper_StatusBarSetText(HWND WAhStatusBar, int WASBPart, int WARaiseType, char *WASBText, int WAOwnerDatas)
{
    return(StatusBarSetText(WAhStatusBar, WASBPart, WARaiseType, &StringConvertToCStr(WASBText), WAOwnerDatas));
}

int CALLBACK Wrapper_StringCount(char *WAMaIn_String, char *StringToCount, int WACountStart, int WACompareType)
{
    return(StringCount(&StringConvertToCStr(WAMaIn_String),
                       &StringConvertToCStr(StringToCount), WACountStart, WACompareType));
}

char * CALLBACK Wrapper_StringReplace(char *WAMaIn_String, char *StringToFind, char *StringToReplace, int WAReplaceStart, int WARepCount, int WACompareType)
{
    return(StringCStrConvertToString(&StringReplace(&StringConvertToCStr(WAMaIn_String),
                                                    &StringConvertToCStr(StringToFind),
                                                    &StringConvertToCStr(StringToReplace),
                                                    WAReplaceStart, WARepCount, WACompareType)));
}

char * CALLBACK Wrapper_StringGetSplitElement(char *WAStrFromSplit, int *WASplitMem, int WAElement)
{
    return(StringCStrConvertToString(&StringGetSplitElement(&StringConvertToCStr(WAStrFromSplit), WASplitMem, WAElement)));
}

char * CALLBACK Wrapper_StringHex16(int WANumber)
{
    return(StringCStrConvertToString(&StringHex16(WANumber)));
}

char * CALLBACK Wrapper_StringHex32(int WANumber)
{
    return(StringCStrConvertToString(&StringHex32(WANumber)));
}

char * CALLBACK Wrapper_StringHex8(int WANumber)
{
    return(StringCStrConvertToString(&StringHex8(WANumber)));
}

int CALLBACK Wrapper_StringIsAlphaChar(char *WAALetter)
{
    return(StringIsAlphaChar(&StringConvertToCStr(WAALetter)));
}

int CALLBACK Wrapper_StringIsArobasChar(char *WAPLetter)
{
    return(StringIsArobasChar(&StringConvertToCStr(WAPLetter)));
}

int CALLBACK Wrapper_StringIsSpaceChar(char *WAPLetter)
{
    return(StringIsSpaceChar(&StringConvertToCStr(WAPLetter)));
}

int CALLBACK Wrapper_StringIsBlankChar(char *WABLetter)
{
    return(StringIsBlankChar(&StringConvertToCStr(WABLetter)));
}

int CALLBACK Wrapper_StringIsDecimal(char *WADecText, int WAMaxLen)
{
    return(StringIsDecimal(&StringConvertToCStr(WADecText), WAMaxLen));
}

int CALLBACK Wrapper_StringIsDigitChar(char *WADLetter)
{
    return(StringIsDigitChar(&StringConvertToCStr(WADLetter)));
}

int CALLBACK Wrapper_StringIsDotChar(char *WAPLetter)
{
    return(StringIsDotChar(&StringConvertToCStr(WAPLetter)));
}

int CALLBACK Wrapper_StringIsCommaChar(char *WAPLetter)
{
    return(StringIsCommaChar(&StringConvertToCStr(WAPLetter)));
}

int CALLBACK Wrapper_StringIsQuoteChar(char *WAPLetter)
{
    return(StringIsQuoteChar(&StringConvertToCStr(WAPLetter)));
}

int CALLBACK Wrapper_StringIsEOL(char *WAEOLetter)
{
    return(StringIsEOL(&StringConvertToCStr(WAEOLetter)));
}

int CALLBACK Wrapper_StringIsHexaChar(char *WAALetter)
{
    return(StringIsHexaChar(&StringConvertToCStr(WAALetter)));
}

int CALLBACK Wrapper_StringIsHexaDecimal(char *WAHexaText)
{
    return(StringIsHexaDecimal(&StringConvertToCStr(WAHexaText)));
}

int CALLBACK Wrapper_StringIsLabel(char *WAAsmText, int Allow_Space)
{
    return(StringIsLabel(&StringConvertToCStr(WAAsmText), Allow_Space));
}

int CALLBACK Wrapper_StringIsLabelChar(char *WAVCLetter)
{
    return(StringIsLabelChar(&StringConvertToCStr(WAVCLetter)));
}

int CALLBACK Wrapper_StringIsOpenBracketChar(char *WAOLetter)
{
    return(StringIsOpenBracketChar(&StringConvertToCStr(WAOLetter)));
}

int CALLBACK Wrapper_StringIsUnderLineChar(char *WAULetter)
{
    return(StringIsUnderLineChar(&StringConvertToCStr(WAULetter)));
}

char * CALLBACK Wrapper_StringJoin(char *WAStrFromSplit, int *WASplitMem, char *WAJoIn_String, int WAFirstElement, int WAElementLimit)
{
    return(StringCStrConvertToString(&StringJoin(&StringConvertToCStr(WAStrFromSplit), WASplitMem,
                                                 &StringConvertToCStr(WAJoIn_String), WAFirstElement, WAElementLimit)));
}

char * CALLBACK Wrapper_StringNumberComplement(int WANbr, int WAComplement)
{
    return(StringCStrConvertToString(&StringNumberComplement(WANbr, WAComplement)));
}

char * CALLBACK Wrapper_StringHexNumberComplement(int WANbr, int WAComplement)
{
    return(StringCStrConvertToString(&StringHexNumberComplement(WANbr, WAComplement)));
}

char * CALLBACK Wrapper_StringOctNumberComplement(int WANbr, int WAComplement)
{
    return(StringCStrConvertToString(&StringOctNumberComplement(WANbr, WAComplement)));
}

char * CALLBACK Wrapper_StringBinNumberComplement(int WANbr, int WAComplement)
{
    return(StringCStrConvertToString(&StringBinNumberComplement(WANbr, WAComplement)));
}

int * CALLBACK Wrapper_StringSplit(char *WAStrToSplit, char *WAStrSplitter)
{
    return(StringSplit(&StringConvertToCStr(WAStrToSplit),
                       &StringConvertToCStr(WAStrSplitter)));
}

char * CALLBACK Wrapper_StringCat(char *String1, char *String2)
{
    return(StringCStrConvertToString(&StringCat(&StringConvertToCStr(String1),
                                                &StringConvertToCStr(String2))));
}

char * CALLBACK Wrapper_StringDecToString(int WADecimalNbr)
{
    return(StringCStrConvertToString(&StringDecToString(WADecimalNbr)));
}

int CALLBACK Wrapper_StringStringToDec(char *WADecString)
{
    return(StringStringToDec(&StringConvertToCStr(WADecString)));
}

int CALLBACK Wrapper_StringStringToHex(char *WAHexString)
{
    return(StringStringToHex(&StringConvertToCStr(WAHexString)));
}

int CALLBACK Wrapper_SysTabAddItem(HWND WAhTab, char *WATabText, int WATabIndex, int WAImgIndex)
{
    return(SysTabAddItem(WAhTab, &StringConvertToCStr(WATabText), WATabIndex, WAImgIndex));
}

void CALLBACK Wrapper_TextBoxAddText(HWND WAhTextBox, char *WATbText)
{
    TextBoxAddText(WAhTextBox, &StringConvertToCStr(WATbText));
}

char * CALLBACK Wrapper_TextBoxGetPasswordChar(HWND WAhTextBox)
{
    return(StringCStrConvertToString(&TextBoxGetPasswordChar(WAhTextBox)));
}

int CALLBACK Wrapper_TextBoxSetPasswordChar(HWND WAhTextBox, char *PassChar)
{
    return(TextBoxSetPasswordChar(WAhTextBox, &StringConvertToCStr(PassChar)));
}

int CALLBACK Wrapper_ToolBarAddButton(HWND WAhToolbar, char *ButtonText, int WATBButtonID, int WAImgIndex, int ButtonStyle, int ButtonState, int WANoImage)
{
    return(ToolBarAddButton(WAhToolbar, &StringConvertToCStr(ButtonText),
                            WATBButtonID, WAImgIndex, ButtonStyle, ButtonState, WANoImage));
}

void CALLBACK Wrapper_ToolBarDisplayToolTip(char *WATextToShow, int WAlParam)
{
    ToolBarDisplayToolTip(&StringConvertToCStr(WATextToShow), WAlParam);
}

HTREEITEM CALLBACK Wrapper_TreeViewAddItem(HWND WAhTreeView, char *WATVItemText, HTREEITEM WATVParent, HTREEITEM WATVChildPos, int WATVImage, int WATVSelImage, int WAExtraStyle, int WARefreshParentAfterAdd)
{
    return(TreeViewAddItem(WAhTreeView, &StringConvertToCStr(WATVItemText),
                           WATVParent, WATVChildPos, WATVImage, WATVSelImage, WAExtraStyle, WARefreshParentAfterAdd));
}

char * CALLBACK Wrapper_TreeViewGetItemText(HWND WAhTreeView, HTREEITEM WAhItem)
{
    return(StringCStrConvertToString(&TreeViewGetItemText(WAhTreeView, WAhItem)));
}

int CALLBACK Wrapper_TreeViewSearchChildPartialText(HWND WAhTreeView, HTREEITEM WAhNode, char *WAItemText)
{
    return(TreeViewSearchChildPartialText(WAhTreeView, WAhNode, &StringConvertToCStr(WAItemText)));
}

int CALLBACK Wrapper_TreeViewSearchItemText(HWND WAhTreeView, HTREEITEM WAhNode, char *WAItemText)
{
    return(TreeViewSearchItemText(WAhTreeView, WAhNode, &StringConvertToCStr(WAItemText)));
}

int CALLBACK Wrapper_TreeViewSetItemText(HWND WAhTreeView, HTREEITEM WAhItem, char *WAItemText)
{
    return(TreeViewSetItemText(WAhTreeView, WAhItem, &StringConvertToCStr(WAItemText)));
}

char * CALLBACK StringLeft(char *String, int Dat)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Left(Dat)));
}

char * CALLBACK StringRight(char *String, int Dat)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Right(Dat)));
}

char * CALLBACK StringTrim(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Trim()));
}

char * CALLBACK StringLTrim(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).L_Trim()));
}

char * CALLBACK StringRTrim(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).R_Trim()));
}

int CALLBACK StringInStr(char *String, int Start, char *WASearchString, int CompType)
{
    return(StringConvertToCStr(String).In_Str(Start, WASearchString, CompType));
}

char * CALLBACK StringMid(char *String, int Start, int Len)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Mid(Start, Len)));
}

char * CALLBACK StringUpperCase(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Upper_Case()));
}

char * CALLBACK StringLowerCase(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Lower_Case()));
}

char * CALLBACK StringReverse(char *String)
{
    return(StringCStrConvertToString(&StringConvertToCStr(String).Str_Reverse()));
}

char * CALLBACK StringSpace(int Len)
{
    CStr BufString;
    return(StringCStrConvertToString(&BufString.Space(Len)));
}

char * CALLBACK StringString(int Len, int Dat)
{
    CStr BufString;
    return(StringCStrConvertToString(&BufString.String(Len, Dat)));
}

int CALLBACK StringIsNumeric(char *String)
{
    return(StringConvertToCStr(String).Is_Numeric());
}

// Future extensions
int CALLBACK MiscObtainExtendedFunctions(void)
{
    return(0);
}

HWND CALLBACK Wrapper_CreateDockingBox(char *Title, WNDPROC WindowProc)
{
    return(CreateDockingBox(&StringConvertToCStr(Title), WindowProc, hMDIform.hDock, MainIniFile.Get_String()));
}

int CALLBACK Wrapper_DockingBoxWasVisible(char *DockName)
{
    return(DockingBoxWasVisible(&StringConvertToCStr(DockName), MainIniFile));
}

void CALLBACK Wrapper_DockingBoxShow(HWND hDock, int DefaultXSize, int DefaultYSize, int DefaultState)
{
    DockingBoxShow(hDock, GetMDIWidth(), GetMDIHeight(), DefaultXSize, DefaultYSize, DefaultState);
}

// -----------------------------------------------------------------------
// Create a custom child Window
HWND CALLBACK Wrapper_WAMMCreateCustomChildDialog(char *Title, void (CALLBACK *CallBackInit)(HWND hwnd), WNDPROC CallBackProc)
{
    return(WAMMCreateCustomChildDialog(&StringConvertToCStr(Title), CallBackInit, CallBackProc));
}

HWND WAMMCreateCustomChildDialog(CStr Title, void (CALLBACK *CallBackInit)(HWND hwnd), WNDPROC CallBackProc)
{
    HWND hWnd;

    CurCustChildInit = CallBackInit;
    CurCustChildProc = CallBackProc;
    CurCustChildTitle = Title;
    // Create a new child window
    if(NbForms != 0) if(ControlGetWindowState(CurrentForm) == SW_SHOWMAXIMIZED) goto ForceMaximize;
    // Save arguments
    switch(AutoMaximizeChilds)
    {
        case 0:
            hWnd = CreateMDIChildDialog(hMDIform.hClient, "",
                                        LoadIcon(ApphInstance, MAKEINTRESOURCE(ICON_BASE + ICON_SNAP)), 
                                        CustChildWinInitProc, CustChildWinProc, 0, 1, "");
            break;
        case 1:
ForceMaximize:
            hWnd = CreateMDIChildDialog(hMDIform.hClient, "",
                                        LoadIcon(ApphInstance, MAKEINTRESOURCE(ICON_BASE + ICON_SNAP)),
                                        CustChildWinInitProc, CustChildWinProc, WS_MAXIMIZE, 1, "");
            break;
    }
    DrawMenuBar(hMDIform.hWnd);
    return(hWnd);
}

// -----------------------------------------------------------------------
// Custom child window initialization
void CALLBACK CustChildWinInitProc(HWND hWnd)
{
    LPCHILDDAT NewChildMem;

    NewChildMem = (LPCHILDDAT) AllocMem(sizeof(CHILDDAT));
    NewChildMem->RFile = new CStr;
    NewChildMem->Language = new CStr;
    NewChildMem->oldAPIFnc = new CStr;
    NewChildMem->oldAPILineFnc = new CStr;
    NewChildMem->FileDateOpen = (LPFILETIME) AllocMem(sizeof(FILETIME));
    NewChildMem->hChildCodeMax = 0;
    NewChildMem->FileLoaded = 0;
    // (Necessary)
    NewChildMem->ReadOnly = 1;
    // Save user callback in child space
    NewChildMem->CurCallBackProc = CurCustChildProc;
    // Set title
    NewChildMem->RFile->Set_String(CurCustChildTitle.Get_String());
    // Set the child text
    ControlSetText(hWnd, CurCustChildTitle);
    CurrentForm = hWnd;
    // Now we can set the pointer to the structure
    SetWindowLong(hWnd, GWL_USERDATA, (int) NewChildMem);
    NbForms++;
    SendMessage(hMDIform.hClient, CHILD_MSG_CREATED, ICON_WINDOWLOCK, (LPARAM) hWnd);
    // Run user init now
    if(CurCustChildInit != NULL) CurCustChildInit(hWnd);
}

// -----------------------------------------------------------------------
// Child Winproc
LRESULT CALLBACK CustChildWinProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch(uMsg)
    {
        case WM_CHILDACTIVATE:
            CurrentForm = hWnd;
            break;
        case WM_SIZE:
            CurrentForm = hWnd;
            break;
        case WM_MOUSEACTIVATE:
            if(ClientGetActiveChild(hMDIform.hClient) != hWnd)
            {
                CurrentForm = hWnd;
                SetFocus(CurrentForm);
                // Notify user in all cases
                ChildStruct = LoadStructure(hWnd);
                if(ChildStruct->CurCallBackProc != NULL)
                {
                    // If callback returns 1 then abort the process
                    if(ChildStruct->CurCallBackProc(hWnd, uMsg, wParam, lParam) == 1) return(0);
                }
                return(MA_ACTIVATE);
            }
            break;
        case WM_PAINT:
            CurrentForm = ClientGetActiveChild(hMDIform.hClient);
            break;
        case WM_CLOSE:
            ChildStruct = LoadStructure(hWnd);
            if(ChildStruct->CurCallBackProc != NULL)
            {
                // If callback returns 1 then abort the process
                if(ChildStruct->CurCallBackProc(hWnd, uMsg, wParam, lParam) == 1) return(0);
            }
            // Delete them manually
            delete ChildStruct->RFile;
            delete ChildStruct->Language;
            delete ChildStruct->oldAPIFnc;
            delete ChildStruct->oldAPILineFnc;
            FreeMem((int) ChildStruct->FileDateOpen);
            // Free the child structure
            FreeMem(GetWindowLong(hWnd, GWL_USERDATA));
            // Put a fictive structure for following messages
            // (Re-use global one since it never changes)
            SetWindowLong(hWnd, GWL_USERDATA, (int) &ChildStructBack);
            // (User callback called above)
            return(DefMDIChildProc(hWnd, uMsg, wParam, lParam));
        case WM_DESTROY:
            NbForms--;
            if(NbForms == 0) ClearStatusBarParts();
            // Notify the parent
            SendMessage(hMDIform.hClient, CHILD_MSG_DESTROYED, 0, (int) hWnd);
            return(0);
    }
    ChildStruct = LoadStructure(hWnd);
    if(ChildStruct->CurCallBackProc != NULL)
    {
        ChildStruct->CurCallBackProc(hWnd, uMsg, wParam, lParam);
    }
    return(DefMDIChildProc(hWnd, uMsg, wParam, lParam));
}

// -----------------------------------------------------------------------
// Attach a codemax control to a child window
HWND CALLBACK WAMMCreateCodeMax(int Left, int Top, int Width, int Height, HWND hWnd, void (CALLBACK *CodeMaxPropertiesHook)(HWND))
{
    HWND hCodeMax;
    
    hCodeMax = CreateCodeMax(Left, Top, Width, Height, hWnd, ApphInstance, 1);
    if(hCodeMax == NULL) return(NULL);
    ChildStruct = LoadStructure(hWnd);
    ChildStruct->hChildCodeMax = hCodeMax;
    ChildStruct->CodeMaxPropertiesHook = CodeMaxPropertiesHook;
    // Init basic behaviours / styles
    InitMinimumCodeMax(hCodeMax);
    SetCodeMaxColors(hCodeMax);
    SetCodeMaxFont(hCodeMax);
    CM_SetLanguage(hCodeMax, "X86 Assembler");
    DragAcceptFiles(hCodeMax, 0);
    // Run user props now
    CodeMaxPropertiesHook(hCodeMax);
    return(hCodeMax);
}
