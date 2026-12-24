#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\CREATE\\Create.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static HWND sghCreateList;

BOOL __stdcall CreateDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

DWORD __fastcall CreateInit(void)
{
	return SMsgPushRegisterState(D2GfxWindowGetHandle());
}

DWORD __fastcall CreateFree(void)
{
	return SMsgPopRegisterState(D2GfxWindowGetHandle());
}

BOOL __stdcall CreateDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	char szText[84];
	LRESULT nSel;

	switch (uMsg)
	{
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK:
			EndDialog(hDlg, 1);
			return TRUE;
		case 1006:
			if (HIWORD(wParam) == LBN_SELCHANGE)
			{
				nSel = SendMessageA(sghCreateList, LB_GETCURSEL, 0, 0);
				SendMessageA(sghCreateList, LB_GETTEXT, (WPARAM)nSel, (LPARAM)szText);
			}
			break;
		}
		return TRUE;
	case WM_INITDIALOG:
		sghCreateList = GetDlgItem(hDlg, 1006);
		DataTblsGetCharStats(0);
#line 99
		D2ASSERT(0);
		return TRUE;
	}
	return FALSE;
}

DWORD __stdcall CreateReturnZero(DWORD dwArg)
{
	return 0;
}
