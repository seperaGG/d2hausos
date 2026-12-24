#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Gdi\\Src\\gdiSmack.cpp"
#include "gdiCore.h"
#include "D2GdiImports.h"
#include "Storm.h"
#include "Macros.h"

struct SMACK
{
	DWORD unobserved_000;
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwNumFrames;
	BYTE unobserved_010[104 - 16];
	DWORD dwNewPalette;
	BYTE abPalette[768];
	BYTE unobserved_36c[884 - 876];
	DWORD dwFrameNum;
};

struct GDISMACKVIDEO
{
	SMACK *ptSmack;
	BYTE bType;
	int nX;
	int nY;
};

#define GDI_PICTURE_WIDTH 468
#define GDI_PICTURE_HEIGHT 60

static BYTE sgabSmackColorMap[256] = {0};
static BYTE *sgpbSmackFrame = NULL;
static DWORD sgfSmackColorMap = FALSE;

void WINAPI GdiSmackNoop(void)
{
}

DWORD __fastcall GdiDrawTile(D2TILE *ptTile, DWORD dwVertices, int nX, DWORD dwY, DWORD dwTileX, DWORD dwTileY, DWORD dwAlpha, int nBoundaryMode, DWORD dwFilter)
{
	DWORD dwResult;

	dwResult = D2CMPTileCacheLoadTile(ptTile, 1, 0);
	if (dwResult)
	{
		nX -= 80;
		if (nBoundaryMode == -160)
			nX -= 160;
		else if (nBoundaryMode == 160)
			nX += nBoundaryMode;
		dwResult = gptBlitTable->pfnDrawTile(ptTile, nX, dwY, dwVertices);
	}
	return dwResult;
}

void __fastcall GdiSmackClose(GDISMACKVIDEO *ptVideo);

void __fastcall GdiSmackOpen(const char *pszFileName, GDISMACKVIDEO *ptVideo, BYTE bType)
{
	SMACK *ptSmack;
	BYTE *pbData;
	DWORD dwSize;
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	PALETTEENTRY atPalette[256];
	BOOL fDecoded;
	int i;

	ptVideo->bType = bType;
	switch (bType)
	{
	case 's':
		if (ptVideo->ptSmack)
			return;
		ptSmack = (SMACK *)SmackOpen((DWORD)pszFileName, 1040384, (DWORD)-1);
		ptVideo->ptSmack = ptSmack;
		if (ptSmack)
		{
#line 67
			sgpbSmackFrame = (BYTE *)D2ALLOC2(ptSmack->dwWidth * ptSmack->dwHeight);
			memset(sgpbSmackFrame, 0, ptSmack->dwWidth * ptSmack->dwHeight);
			SmackToBuffer((DWORD)ptVideo->ptSmack, 0, 0, ptSmack->dwWidth, ptSmack->dwHeight, (DWORD)sgpbSmackFrame, 0);
			sgfSmackColorMap = FALSE;
			return;
		}
		break;
	case 'p':
#line 81
		sgpbSmackFrame = (BYTE *)D2ALLOC2(GDI_PICTURE_WIDTH * GDI_PICTURE_HEIGHT);
		memset(sgpbSmackFrame, 0, GDI_PICTURE_WIDTH * GDI_PICTURE_HEIGHT);
		pbData = NULL;
		dwSize = 0;
		if (SFileLoadFileFrom(NULL, pszFileName, (void **)&pbData, &dwSize, 0, 3, NULL) && pbData)
		{
			fDecoded = SBmpDecodeImage(2, pbData, dwSize, atPalette, sgpbSmackFrame, GDI_PICTURE_WIDTH * GDI_PICTURE_HEIGHT, &dwWidth, &dwHeight, &dwBitDepth);
#line 120
			SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
			if (fDecoded && dwWidth == GDI_PICTURE_WIDTH && dwHeight == GDI_PICTURE_HEIGHT && dwBitDepth == 8)
			{
				for (i = 0; i < 256; i++)
					sgabSmackColorMap[i] = D2CMPPaletteFindNearest((const BYTE *)gatPaletteEntries, 256, atPalette[i].peRed, atPalette[i].peGreen, atPalette[i].peBlue);
				return;
			}
		}
		break;
	default:
		return;
	}
	GdiSmackClose(ptVideo);
}

static inline void GdiSmackBlit(GDISMACKVIDEO *ptVideo, DWORD dwWidth, DWORD dwHeight)
{
	BYTE *pbSrc;
	BYTE *pbDest;
	BYTE *pbS;
	BYTE *pbD;
	DWORD x;
	DWORD dwRows;

	if (!sgpbSmackFrame)
		return;
	pbSrc = sgpbSmackFrame;
	pbDest = gpbOffscreenBuffer + gnBufferWidth * (ptVideo->nY - (int)dwHeight) + ptVideo->nX;
	dwRows = dwHeight;
	while (dwRows--)
	{
		pbS = pbSrc;
		pbD = pbDest;
		x = dwWidth;
		while (x--)
			*pbD++ = sgabSmackColorMap[*pbS++];
		pbDest += gnBufferWidth;
		pbSrc += dwWidth;
	}
}

void __fastcall GdiSmackUpdate(GDISMACKVIDEO *ptVideo)
{
	SMACK *ptSmack;
	int i;

	switch (ptVideo->bType)
	{
	case 's':
		ptSmack = ptVideo->ptSmack;
		if (!ptSmack)
			return;
		if (!SmackWait((DWORD)ptSmack))
		{
			if (!ghWnd)
				return;
			if (ptSmack->dwNewPalette)
			{
				for (i = 0; i < 256; i++)
					sgabSmackColorMap[i] = D2CMPPaletteFindNearest((const BYTE *)gatPaletteEntries, 256, ptSmack->abPalette[i * 3], ptSmack->abPalette[i * 3 + 1], ptSmack->abPalette[i * 3 + 2]);
				sgfSmackColorMap = TRUE;
			}
			SmackDoFrame((DWORD)ptSmack);
			if (ptSmack->dwFrameNum == ptSmack->dwNumFrames)
				GdiSmackClose(ptVideo);
			else
				SmackNextFrame((DWORD)ptSmack);
		}
		if (gfSuspended)
			return;
		if (!sgfSmackColorMap)
			return;
		GdiSmackBlit(ptVideo, ptSmack->dwWidth, ptSmack->dwHeight);
		break;
	case 'p':
		if (gfSuspended)
			return;
		GdiSmackBlit(ptVideo, GDI_PICTURE_WIDTH, GDI_PICTURE_HEIGHT);
		break;
	}
}

void __fastcall GdiSmackClose(GDISMACKVIDEO *ptVideo)
{
	if (sgpbSmackFrame)
	{
#line 240
		D2FREE2(sgpbSmackFrame);
		sgpbSmackFrame = NULL;
	}
	if (ptVideo->bType == 's' && ptVideo->ptSmack)
	{
		SmackClose((DWORD)ptVideo->ptSmack);
		ptVideo->ptSmack = NULL;
	}
	ptVideo->bType = 0;
}
