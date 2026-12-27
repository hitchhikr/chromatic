#include "precomp.h"
#include "cedit.h"
#include "resource.h"
#include "hkeyctrl.h"

extern HINSTANCE hInstance;
CM_MACRO CEdit::g_Macros[ CM_MAX_MACROS ];

void CEdit::PlayMacro( int nMacro )
{
	if ( IsRecordingMacro() )
	{
		NotifyParentOfCmdFailure( CMDERR_FAILURE );
	}
	else if ( IsPlayingMacro() )
	{
		m_bAbortMacro = TRUE;
	}
	else
	{
		SetMode( eMacroPlayback );
		m_bAbortMacro = FALSE;

		m_pActiveMacro = g_Macros[ nMacro ].Buffer;
		if ( m_pActiveMacro )
		{
			CDelayRepaint delay( this );
			#ifdef _DEBUG
			int nVersion = ( int ) *( m_pActiveMacro++ );
			BOOL bUnicode = ( BOOL ) *( m_pActiveMacro++ );
			#else
			m_pActiveMacro += 2;
			#endif

			int nSize = ( int ) ( *( DWORD * ) m_pActiveMacro );
			m_pActiveMacro += sizeof( DWORD );

			LPBYTE pMacroEnd = m_pActiveMacro + nSize;

			while ( m_pActiveMacro < pMacroEnd )
			{
				WORD wCmd = *( WORD * )m_pActiveMacro;
				m_pActiveMacro += sizeof( WORD );
				ExecuteCommand( wCmd, 0, FALSE );
				if ( m_bAbortMacro )
				{
					MessageBox( IDS_PLAYBACK_CANCELED, IDS_MACRO_ERROR, MB_ICONHAND | MB_OK );
					break;
				}
			}

			m_pActiveMacro = NULL;
			SafeUpdateWindow();
		}
		else
		{
			NotifyParentOfCmdFailure( CMDERR_FAILURE );
		}
		SetMode( eIdle );
	}
}

void CEdit::RecordMacro( BOOL bAbortRecording )
{
	if ( IsPlayingMacro() )
	{
		NotifyParentOfCmdFailure( CMDERR_FAILURE );
	}
	else
	{
		if ( IsRecordingMacro() )
		{
			BOOL bNotifyPropsChange = FALSE;
			if ( bAbortRecording )
			{
				m_bAbortMacro = TRUE;
			}
			
			DisplayRecordMacroDialog( FALSE );
			int cbMacro = m_pActiveMacro - m_pMacroRecordBuffer; 
			int cbCmds = cbMacro - 2 - sizeof( DWORD );
			LPBYTE pMacro = NULL;
			if ( cbCmds && !m_bAbortMacro )
			{
				SaveMacroInfo info;
				//CM_HOTKEY cmHotKey;
				if ( PromptUserToSaveMacro( info, NULL ) )
				{
					// embed the macro version number and unicode state
					//
					// macro version history
					// ------------------------------------
					// 0: initial version
					// 1: CMD_BEGINEDIT and CMD_ENDEDIT no longer serialized into macro
					//
					#define CM_MACRO_VER 1
					*m_pMacroRecordBuffer = CM_MACRO_VER;
					#ifdef UNICODE
					*( m_pMacroRecordBuffer + 1 ) = TRUE;
					#else
					*( m_pMacroRecordBuffer + 1 ) = FALSE;
					#endif
					*( DWORD * )( m_pMacroRecordBuffer + 2 ) = cbCmds;
					pMacro = ( LPBYTE ) malloc( cbMacro );
					memcpy( pMacro, m_pMacroRecordBuffer, cbMacro );
					if ( g_Macros[ info.nMacro ].Buffer )
					{
						free( g_Macros[ info.nMacro ].Buffer );
					}
					g_Macros[ info.nMacro ].Buffer = pMacro;
					memcpy(g_Macros[ info.nMacro ].sMacroName, info.sMacroName, sizeof(info.sMacroName));

					//RegisterHotKey( cmHotKey, ( WORD ) ( CMD_PLAYMACRO1 + info.nMacro ) );

					bNotifyPropsChange = TRUE;
                    NotifyParent( CMN_NEWMACRO );
				}
			}
			free( m_pMacroRecordBuffer );
			m_pMacroRecordBuffer = NULL;
			m_pActiveMacro = NULL;
			SetMode( eIdle );
			
			if ( bNotifyPropsChange )
			{
				// since the hotkey assignments changed, tell the parent that props changed
				NotifyParent( CMN_PROPSCHANGE );
			}
		}
		else
		{
			DisplayRecordMacroDialog( TRUE );
			m_pMacroRecordBuffer = ( LPBYTE ) malloc( MACRO_GROWBY );
			m_cbMacroRecordBuffer = MACRO_GROWBY;
			m_pActiveMacro = m_pMacroRecordBuffer + 2 + sizeof( DWORD );
			SetMode( eMacroRecord );
		}
		m_bAbortMacro = FALSE;
	}
}

BOOL CEdit::IsRecordingMacro() const
{
	return ( m_eMode == eMacroRecord );
}

BOOL CEdit::IsPlayingMacro() const
{
	return ( m_eMode == eMacroPlayback );
}

void CEdit::AddMacroData( LPBYTE pData, int cbData )
{
	int cbCurr = m_pActiveMacro - m_pMacroRecordBuffer;
	int cbNew = cbCurr + cbData;

	if ( cbNew > m_cbMacroRecordBuffer )
	{
		// need to realloc
		m_pMacroRecordBuffer = ( LPBYTE ) realloc( m_pMacroRecordBuffer, m_cbMacroRecordBuffer + MACRO_GROWBY );
		m_cbMacroRecordBuffer += MACRO_GROWBY;
		m_pActiveMacro = m_pMacroRecordBuffer + cbCurr;
 	}

	memcpy( m_pActiveMacro, pData, cbData );
	m_pActiveMacro += cbData;
}

void CEdit::GetMacroData( LPBYTE pData, int cbData )
{
	memcpy( pData, m_pActiveMacro, cbData );
	m_pActiveMacro += cbData;
}

BOOL CALLBACK RecordMacroDlgProc( HWND hWndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	CEdit *pCtrl = ( CEdit * )GetWindowLong( hWndDlg, GWL_USERDATA );

	BOOL bProcessed = FALSE;

	switch ( uMsg )
	{
		case WM_INITDIALOG:
		{
			SetWindowLong( hWndDlg, GWL_USERDATA, lParam );
			CEdit *pCtrl = ( CEdit * ) lParam;
			pCtrl->m_hIcEndRecord = LoadIcon( hInstance, MAKEINTRESOURCE( IDI_END_MACRO_RECORD ) );
			HWND hWndOK;

			hWndOK = GetDlgItem( hWndDlg, IDOK );
			// setup the tool tip control
			HWND hwndToolTip = CreateWindow( TOOLTIPS_CLASS, 
			                                 NULL, 
											 WS_POPUP,
			                                 CW_USEDEFAULT, 
											 CW_USEDEFAULT, 
											 CW_USEDEFAULT, 
											 CW_USEDEFAULT,
			                                 hWndDlg,
											 NULL, 
											 hInstance,
											 NULL );

			TOOLINFO info = { sizeof( TOOLINFO ), TTF_SUBCLASS | TTF_IDISHWND, hWndDlg, ( UINT ) hWndOK, { 0, 0, 0, 0 }, hInstance, ( LPTSTR ) LoadStringPtr( IDS_END_RECORDING ) };
			SendMessage( hwndToolTip, TTM_ADDTOOL, 0, ( LPARAM ) &info );

			RECT rcDlg;
			GetWindowRect( hWndDlg, &rcDlg );
			RECT rcEdit;
			GetWindowRect( pCtrl->m_hWnd, &rcEdit );
			SetWindowPos( hWndDlg,
			              NULL,
						  rcEdit.right - ( rcDlg.right - rcDlg.left ) - GetSystemMetrics(SM_CXVSCROLL), 
						  rcEdit.top,
						  -1, 
						  -1, 
						  SWP_SHOWWINDOW | SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE );
			SetFocus( pCtrl->m_hWnd );
			return FALSE;
		}

        case WM_CLOSE:
            pCtrl->m_bAbortMacro = TRUE;
			bProcessed = FALSE;
            pCtrl->RecordMacro();
			break;

		case WM_DESTROY:
		{
			DeleteObject( pCtrl->m_hIcEndRecord );
			pCtrl->m_hIcEndRecord = NULL;
			bProcessed = TRUE;
			break;
		}

		case WM_COMMAND:
		{
			WORD wID = LOWORD(wParam);  

			switch ( HIWORD( wParam ) )
			{
				case BN_CLICKED:
				{
					if ( wID == IDOK )
					{
						// end the recording process
						pCtrl->RecordMacro();
						bProcessed = TRUE;
					}
					break;
				}
			}
			break;
		}
	}

	return bProcessed;
}

void CEdit::DisplayRecordMacroDialog( BOOL bShow )
{
	if ( bShow )
	{
		m_hDlgRecord = CreateDialogParam( hInstance,
		                                  MAKEINTRESOURCE( IDD_RECORD_MACRO ),
		                                  m_hWnd,
		                                  ( DLGPROC ) RecordMacroDlgProc,
		                                  ( LPARAM )this );
	}
	else
	{
		DestroyWindow( m_hDlgRecord );
		m_hDlgRecord = NULL;		
	}
}

BOOL CALLBACK SaveMacroDlgProc( HWND hWndDlg, UINT uMsg, WPARAM wParam, LPARAM lParam )
{
	int NameLen;
	SaveMacroInfo *pInfo = ( SaveMacroInfo * )GetWindowLong( hWndDlg, GWL_USERDATA );

	BOOL bProcessed = FALSE;

	switch ( uMsg )
	{
		case WM_INITDIALOG:
		{
			( ( SaveMacroInfo * ) lParam )->pCtrl->RestoreDlgPos( hWndDlg, IDD_SAVE_MACRO );
			SetWindowLong( hWndDlg, GWL_USERDATA, lParam );
			HWND hWndCombo = GetDlgItem( hWndDlg, IDC_MACROS );
			HWND hWndMacroName = GetDlgItem( hWndDlg, IDC_MACRO_NAME );

			TCHAR szMacro[ 150 ];
			TCHAR szNum[ 5 ];
			int nSel = -1;
			for ( int i = 0; i < CM_MAX_MACROS; i++ )
			{
				_itot( 1 + i, szNum, 10 );
				_tcscpy( szMacro, szNum );
				_tcscat( szMacro, _T(" : ") );
				if ( pInfo->pCtrl->g_Macros[ i ].Buffer )
				{
					_tcscat( szMacro, pInfo->pCtrl->g_Macros[ i ].sMacroName );
				}
				else
				{
					_tcscat( szMacro, LoadStringPtr( IDS_UNASSIGNED ) );
					if ( nSel == -1 )
					{
						nSel = i;
					}
				}
				SendMessage( hWndCombo, CB_ADDSTRING, 0, ( LPARAM ) szMacro );
			}
			nSel = ( ( nSel == -1 ) ? 0 : nSel );
			SendMessage( hWndCombo, CB_SETCURSEL, nSel, 0 );
			SendMessage(hWndMacroName, EM_LIMITTEXT, 20, (LPARAM) 0);
			SendMessage( hWndDlg, WM_COMMAND, MAKEWPARAM( IDC_MACRO_NAME, EN_CHANGE ), 0 );
			return TRUE;
		}

		case WM_COMMAND:
		{
			WORD wID = LOWORD(wParam);  

			switch ( HIWORD( wParam ) )
			{
				case BN_CLICKED:
				{
					if ( !SendMessage( GetDlgItem( hWndDlg, IDC_MACRO_NAME ), HOTM_QUERYEATCOMMAND, 0, 0 ) )
					{
						switch ( wID )
						{
							case IDOK:
							{
								NameLen = SendMessage(GetDlgItem( hWndDlg, IDC_MACRO_NAME ), WM_GETTEXTLENGTH, (WPARAM) 0, (LPARAM) 0);
								if(NameLen > 0 && NameLen <= 20)
								{
									memset(pInfo->sMacroName, 0, sizeof(pInfo->sMacroName));
									SendMessage(GetDlgItem( hWndDlg, IDC_MACRO_NAME ), WM_GETTEXT, NameLen + 1, (LPARAM) pInfo->sMacroName);
									pInfo->nMacro = SendMessage( GetDlgItem( hWndDlg, IDC_MACROS ), CB_GETCURSEL, 0, 0 );
									pInfo->pCtrl->SetMacro( pInfo->nMacro, NULL );
									pInfo->pCtrl->SaveDlgPos( hWndDlg, IDD_SAVE_MACRO );
									EndDialog( hWndDlg, IDOK );
							    }
								else
								{
									SetFocus(GetDlgItem( hWndDlg, IDC_MACRO_NAME ));
								}
								bProcessed = TRUE;
								break;
							}
							
							case IDCANCEL:
							{
								pInfo->pCtrl->SaveDlgPos( hWndDlg, IDD_SAVE_MACRO );
								EndDialog( hWndDlg, IDCANCEL );
								bProcessed = TRUE;
								break;
							}
						}
					}
					break;
				}
			}
			break;
		}
	}

	return bProcessed;
}

BOOL CEdit::PromptUserToSaveMacro( SaveMacroInfo &info, HWND hMenu)
{
	CNoHideSel disable( this );  // don't honor hidesel behavior here
	info.pCtrl = this;
	BOOL bOK = IDOK == DialogBoxParam( hInstance, 
                                       IDD_SAVE_MACRO, 
	                                   GetDlgParent(),
	                                   ( DLGPROC ) SaveMacroDlgProc,
	                                   ( LPARAM )&info );

	FlashCaret();

	return bOK;
}

int CEdit::GetMacro( int nMacro, CM_MACRO *pDestMacro )
{
	int cbMacro = 0;
	{
		LPBYTE pMacro = g_Macros[ nMacro ].Buffer;

		if ( pMacro )
		{
			cbMacro = MACRO_SIZE( pMacro );
			if ( pDestMacro )
			{
				if(pDestMacro->Buffer)
				{
					free(pDestMacro->Buffer);
				}
				pDestMacro->Buffer = ( LPBYTE ) malloc( cbMacro );
				memcpy( ( LPBYTE ) pDestMacro->Buffer, pMacro, cbMacro );
				memcpy( ( LPBYTE ) pDestMacro->sMacroName, g_Macros[ nMacro ].sMacroName, sizeof(g_Macros[ nMacro ].sMacroName) );
			}
		}
	}

	return cbMacro;
}

int CEdit::SetMacro( int nMacro, CM_MACRO *pSourceMacro )
{
	int cbMacro = 0;
    LPBYTE pMacroBuff;
	TCHAR szMacro[ 150 ];

	if ( nMacro < CM_MAX_MACROS )
	{
		LPBYTE pMacro = g_Macros[ nMacro ].Buffer;
		if ( pMacro )
		{
			free( pMacro );
			pMacro = NULL;
			g_Macros[ nMacro ].Buffer = NULL;
		}
		_tcscat( szMacro, LoadStringPtr( IDS_UNASSIGNED ) );
		memcpy( g_Macros[ nMacro ].sMacroName, szMacro, sizeof(g_Macros[ nMacro ].sMacroName) );

		if ( pSourceMacro )
		{
            pMacroBuff = pSourceMacro->Buffer;
			if(!pMacroBuff)
			{
				// empty
			}
			else
			{
				// only accept macros that have the same unicode setting as this control
				#ifdef UNICODE
				if ( pMacroBuff[ 1 ] == 1 )	// macro is unicode-encoded
				#else
				if ( pMacroBuff[ 1 ] == 0 )	// macro is ansi-encoded
				#endif
				{
					cbMacro = MACRO_SIZE( pMacroBuff );
					LPBYTE pMacroCopy = ( LPBYTE ) malloc( cbMacro );
					memcpy( pMacroCopy, pMacroBuff, cbMacro );
					g_Macros[ nMacro ].Buffer = pMacroCopy;
					memcpy( g_Macros[ nMacro ].sMacroName, pSourceMacro->sMacroName, sizeof(g_Macros[ nMacro ].sMacroName) );
				}
			}
		}
	}

	return cbMacro;
}
