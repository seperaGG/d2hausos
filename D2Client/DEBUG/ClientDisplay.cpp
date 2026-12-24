#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\DEBUG\\ClientDisplay.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

char sgszRegistrationTable[128] = "REGISTRATION_TABLE";
static char sgszRegistrationBlock[128] = "REGISTRATION_BLOCK";
int sgnDisplayType = 3;
DWORD sgdw1011edc4 = 0;
DWORD sgdw1011edc8 = 0;
DWORD sgdwFramesPerSecond = 0;
DWORD sgdwSecondStartTick = 0;
DWORD sgdwFramesThisSecond = 0;
DWORD sgdw1011edd8 = 0;
DWORD sgdwStatsShownTick = 0;
BOOL sgfStatsShown = 0;
BOOL sgf1011ede4 = 0;
BOOL sgfStatsBrief = 0;

void __fastcall ClientStatsToggle(void);
DWORD __fastcall ClientGetUnwrittenDword(void);

void __fastcall ClientDisplayToggleBlendShadow(void)
{
	D2GfxToggleBlendShadow();
}

void __fastcall ClientDisplayTogglePerspective(void)
{
	D2GfxTogglePerspective();
}

void __fastcall ClientDisplayToggleFlatLighting(void)
{
	D2GfxToggleFlatLighting();
}

void __fastcall ClientDisplaySetGamma(DWORD dwGamma)
{
	D2GfxSetGamma(dwGamma);
}

void __fastcall ClientDisplaySetTypeAndExtra(int nDisplayType, DWORD dwArg2)
{
	sgnDisplayType = nDisplayType;
	sgdw1011edc8 = dwArg2;
}

DWORD __fastcall ClientDisplaySetGdi(void)
{
	sgnDisplayType = 1;
	sgdw1011edc8 = 1;
	return 1;
}

void __fastcall ClientDisplaySetGlide(void)
{
	sgnDisplayType = 4;
}

void __fastcall ClientDisplaySetOpenGL(void)
{
	sgnDisplayType = 5;
}

void __fastcall ClientDisplaySetDirect3D(void)
{
	sgnDisplayType = 6;
}

void __fastcall ClientDisplaySetRave(void)
{
	sgnDisplayType = 7;
}

int __fastcall ClientDisplayGetType(void)
{
	return sgnDisplayType;
}

DWORD __fastcall ClientDisplayGetExtra(void)
{
	return sgdw1011edc8;
}

BOOL __fastcall ClientDisplayIs3D(void)
{
	return sgnDisplayType >= 4;
}

void __fastcall ClientNothing(void)
{
}

void __fastcall ClientStatsUpdateAndDraw(void)
{
	char szVideo[32];
	MEMORYSTATUS tMemory;
	char szText[1024];
	GFXCOUNTERS *ptCounters;
	DWORD dwSize;
	int nAllocs;
	int nUses;
	DWORD dwPercent;
	DWORD dwTick;
	DWORD dwElapsed;
	DWORD dwSecond;
	BOOL fShow;

	dwTick = GetTickCount();
	dwElapsed = dwTick - sgdwSecondStartTick;
	fShow = sgfStatsShown;
	if (fShow && !sgdwStatsShownTick)
	{
		sgdwStatsShownTick = dwTick;
		sgdw1011edd8 = 0;
	}
	if (dwElapsed <= 1000)
	{
		sgdwFramesThisSecond++;
		sgdw1011edd8++;
	}
	else
	{
		sgdwSecondStartTick = dwTick;
		sgdwFramesPerSecond = sgdwFramesThisSecond;
		sgdwFramesThisSecond = 0;
	}
	if (!fShow)
	{
		sgdwStatsShownTick = 0;
		return;
	}

	dwSecond = (DWORD)GameGetSkippedFps();
	D2GfxScaleDrawText(10, 2, "%d FPS  %d Skip", sgdwFramesPerSecond, dwSecond);
	D2GfxScaleDrawText(160, 2, "Ping: %d", GameGetPing());
	tMemory.dwLength = sizeof(MEMORYSTATUS);
	GlobalMemoryStatus(&tMemory);
	D2GfxScaleDrawText(10, 16, "Phys:%d/%dm", ((tMemory.dwTotalPhys - tMemory.dwAvailPhys) >> 20) + 1, (tMemory.dwTotalPhys >> 20) + 1);
	D2GfxScaleDrawText(160, 16, "Page:%d/%dm", ((tMemory.dwTotalPageFile - tMemory.dwAvailPageFile) >> 20) + 1, (tMemory.dwTotalPageFile >> 20) + 1);
	switch ((DWORD)D2GfxGetDisplayType())
	{
	case 1:
		sprintf(szVideo, "Software");
		break;
	case 3:
		sprintf(szVideo, "DirectDraw");
		break;
	case 4:
		sprintf(szVideo, "Glide");
		break;
	case 5:
		sprintf(szVideo, "OpenGL");
		break;
	case 6:
		sprintf(szVideo, "Direct3D");
		break;
	case 2:
		sprintf(szVideo, "Software");
		break;
	case 7:
		sprintf(szVideo, "RAVE");
		break;
	default:
		sprintf(szVideo, "Unknown");
		break;
	}
	D2GfxScaleDrawText(500, 2, "Video: %s", szVideo);
	if (sgfStatsBrief)
		return;

	D2GfxScaleDrawText(10, 90, "GFX Memory->%i", GfxGetMemory());
	D2GfxScaleDrawText(10, 100, "COF Memory->%i of %i", GfxGetCofMemory(), GfxGetCofMemoryMax());
	D2GfxScaleDrawText(10, 110, "Sprite Cache Memory->%i of %i", D2CMPSpriteCacheGetAllocated(), D2CMPSpriteCacheGetMax());
	D2GfxScaleDrawText(10, 135, "Async Files->%i", AsyncDataNothing());
	D2GfxScaleDrawText(10, 150, "CelData Cache Memory->%i of %i", D2CMPSpriteCacheGetCelDataAllocated(), D2CMPSpriteCacheGetCelDataMax());
	SoundHdrNothing();
	D2CMPTileCacheGetStats(&dwSize, &nAllocs, &nUses, &dwPercent);
	if (nUses > 0)
	{
		sprintf(szText, "Tile Cache: (%.2fK) %3.2f%%, Misses: %d, %d percent utilized\n", (double)(dwSize * 0.0009765625f), (double)(nAllocs * 100.0f / nUses), nAllocs, dwPercent);
		D2GfxScaleDrawText(10, 30, szText);
	}
	ptCounters = (GFXCOUNTERS *)D2GfxGetMemoryBudget();
	if (!ptCounters)
		return;
	if (ptCounters->dwFloorBytes)
	{
		sprintf(szText, "Floor Cache: (%.2fK) Misses: %d\n", (double)((DWORD)ptCounters->dwFloorBytes * 0.0009765625f), ptCounters->dwFloorMisses);
		D2GfxScaleDrawText(10, 40, szText);
	}
	if (ptCounters->dwSubtileBytes)
	{
		sprintf(szText, "Subtile Cache: (%.2fK) Misses: %d\n", (double)((DWORD)ptCounters->dwSubtileBytes * 0.0009765625f), ptCounters->dwSubtileMisses);
		D2GfxScaleDrawText(10, 50, szText);
	}
	if (ptCounters->adwSpriteBytes[0])
	{
		sprintf(szText, "Sprite Cache 1: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (double)((DWORD)ptCounters->adwSpriteBytes[0] * 0.0009765625f), ptCounters->adwSpriteMisses[0], ptCounters->adwSpriteAccesses[0]);
		D2GfxScaleDrawText(10, 60, szText);
	}
	if (ptCounters->adwSpriteBytes[1])
	{
		sprintf(szText, "Sprite Cache 2: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (double)((DWORD)ptCounters->adwSpriteBytes[1] * 0.0009765625f), ptCounters->adwSpriteMisses[1], ptCounters->adwSpriteAccesses[1]);
		D2GfxScaleDrawText(10, 70, szText);
	}
	if (ptCounters->adwSpriteBytes[2])
	{
		sprintf(szText, "Sprite Cache 3: (%.2fK) Misses: %d, Accesses Per Frame: %d\n", (double)((DWORD)ptCounters->adwSpriteBytes[2] * 0.0009765625f), ptCounters->adwSpriteMisses[2], ptCounters->adwSpriteAccesses[2]);
		D2GfxScaleDrawText(10, 80, szText);
	}
}

void __fastcall ClientLagDebugToggle(void)
{
	sgf1011ede4 = !sgf1011ede4;
}

void __fastcall ClientStatsToggle(void)
{
	GFXCOUNTERS *ptCounters;

	sgfStatsBrief = FALSE;
	sgfStatsShown = !sgfStatsShown;
	if (sgfStatsShown)
	{
		ptCounters = (GFXCOUNTERS *)D2GfxGetMemoryBudget();
		if (ptCounters)
		{
			ptCounters->field_04 = 0;
			ptCounters->dwFloorMisses = 0;
			ptCounters->field_10 = 0;
			ptCounters->dwSubtileMisses = 0;
			memset(ptCounters->field_24, 0, sizeof(ptCounters->field_24));
			memset(ptCounters->adwSpriteMisses, 0, sizeof(ptCounters->adwSpriteMisses));
			memset(ptCounters->adwSpriteAccesses, 0, sizeof(ptCounters->adwSpriteAccesses));
			memset(ptCounters->field_60, 0, sizeof(ptCounters->field_60));
		}
		D2CMPTileCacheResetStats();
	}
}

void __fastcall ClientStatsToggleBrief(void)
{
	if (sgfStatsBrief || !sgfStatsShown)
		ClientStatsToggle();
	sgfStatsBrief = TRUE;
}

DWORD __fastcall ClientGetUnwrittenDword(void)
{
	return sgdw1011edc4;
}
