#include <string.h>
#include "D2gfx.h"
#include "Storm.h"
#include "CmnSubtile.h"

D2GFXENVINFO *gptCmnEnvInfo = 0;
D2GFXCMNINFO gtCmnInfo = {0};
static D2GFXENVINFO sgtEnvInfo = {0};
BYTE gaabCmnLightTables[49][256] = {0};
static int sgnLastPitch = 0;

static DWORD sgdwLastBlitParam = 0xFFFFFFFF;

void __fastcall CmnSubtileInit(void)
{
	CmnSubtileBuildGouraud();
	gtCmnInfo.pbBuffer = NULL;
}

void __fastcall CmnSubtileNothing(void)
{
}

void __fastcall CmnSubtileSetBuffer(BYTE *pbBuffer, int nPitch, DWORD dwHeight, DWORD dwArg2)
{
	gtCmnInfo.pbBuffer = pbBuffer;
	gtCmnInfo.nPitch = nPitch;
	gtCmnInfo.dwHeight = dwHeight;
	gtCmnInfo.field_0c = dwArg2;
	if (nPitch != sgnLastPitch)
	{
		gtCmnInfo.nPitch = nPitch;
		sgnLastPitch = nPitch;
		CmnSubtileBuildRowOffsets();
	}
	if (gdwBlitParam != sgdwLastBlitParam)
		CmnSubtileSetClip(nPitch, dwHeight);
}

void __fastcall CmnSubtileSetEnv(D2GFXENVINFO *ptEnvInfo)
{
	int i;

	sgtEnvInfo = *ptEnvInfo;
	gptCmnEnvInfo = &sgtEnvInfo;
	for (i = 0; i < 49; i++)
		memcpy(gaabCmnLightTables[i], sgtEnvInfo.apbColorMaps[i], sizeof(gaabCmnLightTables[i]));
}

void __fastcall D2GfxLoadGammaContrast(void)
{
	DWORD dwContrast;
	DWORD dwGamma;

	dwContrast = gtGfxSystem.eDispType == DISPLAYTYPE_GLIDE ? 0 : 100;
	SRegLoadValue("Diablo II", "Contrast", 0, &dwContrast);
	D2GfxQueryRenderer(11, dwContrast);
	dwGamma = 155;
	SRegLoadValue("Diablo II", "Gamma", 0, &dwGamma);
	gtGfxOptions.dwGamma = dwGamma;
	D2GfxSetGamma(dwGamma);
}

void __fastcall CmnSubtileResetEnv(void)
{
	D2GfxScaleSetEnvInfo(&sgtEnvInfo);
}

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void *__cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}
