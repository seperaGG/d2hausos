#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Glide\\Src\\glPerspective.cpp"
#include "glCore.h"
#include "Storm.h"
#include "D2GlideImports.h"
#include "Macros.h"
#include "glMinMax.h"

#define PERSP_TABLE_SIZE	8192
#define PERSP_DISTANCE		3000

static int sgnPerspOriginX = 0;
static int sgnPerspOriginY = 0;
int gnPerspDepth = 0;
static int *sgpnPerspScale = 0;

void __fastcall GlidePerspectiveOpen(void)
{
#line 55
	sgpnPerspScale = (int *)D2ALLOC2(PERSP_TABLE_SIZE * sizeof(int));
}

void __fastcall GlidePerspectiveClose(void)
{
	if (sgpnPerspScale)
	{
#line 62
		D2FREE2(sgpnPerspScale);
		sgpnPerspScale = NULL;
	}
}

void __fastcall GlidePerspectiveInit(void)
{
	int i;
	int nDepth;

	for (i = 0; i < PERSP_TABLE_SIZE; i++)
	{
		nDepth = GlideMin(PERSP_DISTANCE - 1, GlideMax(1 - PERSP_DISTANCE, i - PERSP_TABLE_SIZE / 2));
		sgpnPerspScale[i] = (PERSP_DISTANCE << 10) / (nDepth - PERSP_DISTANCE);
	}
	gnPerspDepth = 256;
}

DWORD __fastcall GlideGetPerspective(void)
{
	if (gptDrawCtx->dwPerspectiveAllowed)
		return gptDrawCtx->dwPerspective;
	return 0;
}

void __fastcall GlideSetPerspectiveOrigin(int nX, int nY)
{
	sgnPerspOriginX = nX;
	sgnPerspOriginY = nY;
}

void __fastcall GlidePerspectiveProject(int nX, int nY, int nZ, int *pnX, int *pnY)
{
	int nGridX;
	int nGridY;
	int nAcross;
	int nDown;
	int nHeight;
	int nScale;

	nGridX = (nX - sgnPerspOriginX) * 24 >> 16;
	nGridY = (nY - sgnPerspOriginY) * 24 >> 16;
	nAcross = (nGridY - nGridX) * 724;
	nDown = (nGridX + nGridY) * 724;
	nHeight = nZ * 1228;
	nScale = sgpnPerspScale[(((nDown * 886 + nHeight * 512) >> 20) - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)];
	*pnX = (nAcross * nScale >> 20) + gnScreenWidth / 2;
	*pnY = (((nHeight * 886 - nDown * 512) >> 10) * nScale >> 20) + gnScreenHeight / 2 - 32;
}

void __fastcall GlidePerspectiveProjectDepth(int nX, int nY, int nZ, int *pnX, int *pnY, BOOL fFar)
{
	int nGridX;
	int nGridY;
	int nAcross;
	int nDown;
	int nHeight;
	int nDepth;
	int nScale;
	int nOffset;

	nGridX = (nX - sgnPerspOriginX) * 24 >> 16;
	nGridY = (nY - sgnPerspOriginY) * 24 >> 16;
	nAcross = (nGridY - nGridX) * 724;
	nDown = (nGridX + nGridY) * 724;
	nHeight = -nDown * 512 >> 10;
	nDepth = nDown * 886 >> 20;
	nScale = sgpnPerspScale[(nDepth - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)];
	nOffset = nScale * nHeight >> 20;
	*pnX = (nAcross * nScale >> 20) + gnScreenWidth / 2;
	*pnY = gnScreenHeight / 2 + nOffset - 16;
	nOffset -= sgpnPerspScale[(nDepth + 128 - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)] * (nHeight + (221 << 10)) >> 20;
	if (fFar)
		gnPerspDepth = nOffset * 1228 >> 10;
	else
		gnPerspDepth = nOffset * 1126 >> 10;
}

void __cdecl GlideResetPerspectiveDepth(void)
{
	gnPerspDepth = 256;
}
