#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2DDraw\\Src\\ddSmack.cpp"
#include "ddCore.h"
#include "D2DDrawImports.h"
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

struct DDSMACKVIDEO
{
	SMACK *ptSmack;
	BYTE bType;
	int nX;
	int nY;
};

#define DD_PICTURE_WIDTH 468
#define DD_PICTURE_HEIGHT 60

static BYTE sgabSmackColorMap[256] = {0};
static BYTE *sgpbSmackFrame = NULL;
static DWORD sgfSmackColorMap = FALSE;

DWORD __fastcall DdDrawTile(D2TILE *ptTile, DWORD dwVertices, int nX, DWORD dwY, DWORD dwTileX, DWORD dwTileY, DWORD dwAlpha, int nBoundaryMode, DWORD dwFilter)
{
	DWORD dwResult;

	dwResult = D2CMPTileCacheLoadTile(ptTile, 1, 0);
	if (dwResult)
	{
		nX -= 80;
		switch (nBoundaryMode)
		{
		case 1:
			nX -= gnBufferWidth / 4;
			break;
		case 2:
			nX += gnBufferWidth / 4;
			break;
		}
		dwResult = gptBlitTable->pfnDrawTile(ptTile, nX, dwY, dwVertices);
	}
	return dwResult;
}

void __fastcall DdSmackClose(DDSMACKVIDEO *ptVideo);

void __fastcall DdSmackOpen(const char *pszFileName, DDSMACKVIDEO *ptVideo, BYTE bType)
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
#line 66
			sgpbSmackFrame = (BYTE *)D2ALLOC2(ptSmack->dwWidth * ptSmack->dwHeight);
			memset(sgpbSmackFrame, 0, ptSmack->dwWidth * ptSmack->dwHeight);
			SmackToBuffer((DWORD)ptVideo->ptSmack, 0, 0, ptSmack->dwWidth, ptSmack->dwHeight, (DWORD)sgpbSmackFrame, 0);
			sgfSmackColorMap = FALSE;
			return;
		}
		break;
	case 'p':
#line 83
		sgpbSmackFrame = (BYTE *)D2ALLOC2(DD_PICTURE_WIDTH * DD_PICTURE_HEIGHT);
		memset(sgpbSmackFrame, 0, DD_PICTURE_WIDTH * DD_PICTURE_HEIGHT);
		pbData = NULL;
		dwSize = 0;
		if (SFileLoadFileFrom(NULL, pszFileName, (void **)&pbData, &dwSize, 0, 3, NULL) && pbData)
		{
			fDecoded = SBmpDecodeImage(2, pbData, dwSize, atPalette, sgpbSmackFrame, DD_PICTURE_WIDTH * DD_PICTURE_HEIGHT, &dwWidth, &dwHeight, &dwBitDepth);
#line 120
			SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
			if (fDecoded && dwWidth == DD_PICTURE_WIDTH && dwHeight == DD_PICTURE_HEIGHT && dwBitDepth == 8)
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
	DdSmackClose(ptVideo);
}

static inline void DdSmackBlit(DDSMACKVIDEO *ptVideo, DWORD dwWidth, DWORD dwHeight)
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
	pbDest = gpbSurface + gnBufferWidth * (ptVideo->nY - (int)dwHeight) + ptVideo->nX;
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

void __fastcall DdSmackUpdate(DDSMACKVIDEO *ptVideo)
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
				DdSmackClose(ptVideo);
			else
				SmackNextFrame((DWORD)ptSmack);
		}
		if (gfSuspended)
			return;
		if (!sgfSmackColorMap)
			return;
		DdSmackBlit(ptVideo, ptSmack->dwWidth, ptSmack->dwHeight);
		break;
	case 'p':
		if (gfSuspended)
			return;
		DdSmackBlit(ptVideo, DD_PICTURE_WIDTH, DD_PICTURE_HEIGHT);
		break;
	}
}

void __fastcall DdSmackClose(DDSMACKVIDEO *ptVideo)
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
}
