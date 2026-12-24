#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\DEBUG\\ClientSpotTiming.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

BOOL __stdcall CreateDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

int __fastcall CreateRunDialog(void)
{
	CreateInit();
	ShowCursor(TRUE);
	DialogBoxParamA(sghDllInst, MAKEINTRESOURCEA(104), D2GfxWindowGetHandle(), (DLGPROC)CreateDlgProc, 0);
	ShowCursor(FALSE);
	CreateFree();
	return 2;
}
