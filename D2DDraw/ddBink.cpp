#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2DDraw\\Src\\ddBink.cpp"
#include "ddCore.h"
#include "Storm.h"
#include "D2DDrawImports.h"
#include "Macros.h"

struct BINK
{
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD field_08;
	DWORD field_0c;
};

static DWORD sgnBinkX = 0;
static DWORD sgnBinkY = 0;
static BINK *sgptBink = NULL;
static void *PLACEHOLDER_UnreferencedData_10018a74 = NULL;
static DWORD sgdwBinkSurfaceType = 0;
static BOOL sgfBinkStop = FALSE;
static BOOL sgfBinkQuit = FALSE;
static DWORD sgdwBinkSkipTick = 0;

void __fastcall DDrawPlayBinkFile(const char *pszFileName, int nMode, void(__stdcall *pfnTick)(void))
{
	HANDLE hFile;
	BOOL fSkip;
	DWORD dwEndTick;
	DWORD dwQuality;
	DWORD dwFlags;
	MSG tMsg;
	DDSURFACEDESC tDesc;

	fSkip = FALSE;
	sgfBinkStop = FALSE;
	if (sgptBink || gfSuspended)
		return;
	sgdwBinkSurfaceType = BinkDDSurfaceType((DWORD)glpddsPrimary);
	BinkSetSoundSystem((DWORD)BinkOpenDirectSound, 0);
	dwQuality = 4;
	if (SafesockGetFileOption())
		dwQuality = 5;
	SFileOpenFileEx(0, pszFileName, dwQuality, &hFile);
	if (!hFile)
		ErrorManagerLog("DDrawPlayBinkFile: *** Couldn't load Bink movie '%s'.", pszFileName);
	else
	{
		dwFlags = 8388608;
		switch (nMode)
		{
		case 1:
			dwFlags = 813694976;
			break;

		case 2:
			dwFlags = 276824064;
			break;

		case 3:
			dwFlags = 1082130432;
			break;
		}
		sgptBink = (BINK *)BinkOpen((DWORD)hFile, dwFlags);
		if (!sgptBink)
		{
			ErrorManagerLog("BinkOpen failed on '%'.", pszFileName);
			CloseHandle(hFile);
		}
		else
		{
			sgnBinkX = (gnBufferWidth - sgptBink->dwWidth) >> 1;
			if (sgnBinkX & 3)
				sgnBinkX = (sgnBinkX | 3) + 1;
			sgnBinkY = (gnBufferHeight - sgptBink->dwHeight) >> 1;
			dwEndTick = GetTickCount() + 500;
			for (;;)
			{
				if (sgfBinkStop && GetTickCount() >= dwEndTick)
					break;
				if (gfSuspended)
					break;
				if (pfnTick)
					pfnTick();
				if (fSkip)
					break;
				if (PeekMessageA(&tMsg, NULL, 0, 0, PM_REMOVE))
				{
					switch (tMsg.message)
					{
					case WM_QUIT:
						sgfBinkStop = TRUE;
						sgfBinkQuit = TRUE;
						break;

					case WM_CHAR:
					case WM_LBUTTONDOWN:
					case WM_RBUTTONDOWN:
					case WM_MBUTTONDOWN:
						fSkip = TRUE;
						sgdwBinkSkipTick = GetTickCount();
						break;
					}
					TranslateMessage(&tMsg);
					DispatchMessageA(&tMsg);
					continue;
				}
				if (!BinkWait((DWORD)sgptBink))
				{
					if (!ghWnd)
						continue;
					BinkDoFrame((DWORD)sgptBink);
#line 66
					D2ASSERT(pcsPause);
					EnterCriticalSection(pcsPause);
					tDesc.dwSize = sizeof(tDesc);
					memset(&tDesc.dwFlags, 0, sizeof(tDesc) - sizeof(DWORD));
					if (!glpddsPrimary->Lock(NULL, &tDesc, 33, NULL))
					{
						BinkCopyToBuffer((DWORD)sgptBink, (DWORD)tDesc.lpSurface, tDesc.lPitch, sgptBink->dwHeight, sgnBinkX, sgnBinkY, sgdwBinkSurfaceType);
						glpddsPrimary->Unlock(NULL);
					}
					LeaveCriticalSection(pcsPause);
					if (sgptBink->field_0c == sgptBink->field_08)
						sgfBinkStop = TRUE;
					else
						BinkNextFrame((DWORD)sgptBink);
				}
				else
					Sleep(1);
			}
			if (sgptBink)
			{
				D2SoundSmpSetMasterVolume(0);
				BinkClose((DWORD)sgptBink);
				CloseHandle(hFile);
				D2SoundSmpSetMasterVolume(255);
				sgptBink = NULL;
			}
			if (sgfBinkQuit)
				exit(-1);
			return;
		}
	}
	if (sgptBink)
	{
		BinkClose((DWORD)sgptBink);
		sgptBink = NULL;
	}
}
