#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Direct3D\\Src\\d3dPerspective.cpp"
#include "d3dCaches.h"
#include "Storm.h"
#include "D2Direct3DImports.h"
#include "Macros.h"
#include "d3dMinMax.h"

#define PERSP_TABLE_SIZE	8192
#define PERSP_DISTANCE		3000

static int sgnPerspOriginX = 0;
static int sgnPerspOriginY = 0;
static int sganPerspScale[PERSP_TABLE_SIZE] = { 0 };
int gnPerspDepth = 0;

void WINAPI D3DPerspectiveInit(void)
{
	int i;
	int nDepth;

	for (i = 0; i < PERSP_TABLE_SIZE; i++)
	{
		nDepth = D3DIntMin(PERSP_DISTANCE - 1, D3DIntMax(1 - PERSP_DISTANCE, i - PERSP_TABLE_SIZE / 2));
		sganPerspScale[i] = (PERSP_DISTANCE << 10) / (nDepth - PERSP_DISTANCE);
	}
	gnPerspDepth = 256;
}

DWORD WINAPI D3DGetPerspective(void)
{
	if (gptDrawCtx->dwPerspectiveAllowed)
		return gptDrawCtx->dwPerspective;
	return 0;
}

void __fastcall D3DSetPerspectiveOrigin(int nX, int nY)
{
	sgnPerspOriginX = nX;
	sgnPerspOriginY = nY;
}

void __fastcall D3DPerspectiveProject(int nX, int nY, int nZ, int *pnX, int *pnY)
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
	nScale = sganPerspScale[(((nDown * 886 + nHeight * 512) >> 20) - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)];
	*pnX = (nAcross * nScale >> 20) + gnScreenWidth / 2;
	*pnY = (((nHeight * 886 - nDown * 512) >> 10) * nScale >> 20) + gnScreenHeight / 2 - 32;
}

void __fastcall D3DPerspectiveProjectDepth(int nX, int nY, int nZ, int *pnX, int *pnY, BOOL fFar)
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
	nScale = sganPerspScale[(nDepth - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)];
	nOffset = nScale * nHeight >> 20;
	*pnX = (nAcross * nScale >> 20) + gnScreenWidth / 2;
	*pnY = gnScreenHeight / 2 + nOffset - 16;
	nOffset -= sganPerspScale[(nDepth + 128 - PERSP_TABLE_SIZE / 2) & (PERSP_TABLE_SIZE - 1)] * (nHeight + (221 << 10)) >> 20;
	if (fFar)
		gnPerspDepth = nOffset * 1228 >> 10;
	else
		gnPerspDepth = nOffset * 1126 >> 10;
}

void WINAPI D3DResetPerspectiveDepth(void)
{
	gnPerspDepth = 256;
}
