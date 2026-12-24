#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Direct3D\\Src\\d3dSprite.cpp"
#include "d3dCaches.h"
#include "Storm.h"
#include "D2Direct3DImports.h"
#include "Macros.h"
#include "d3dMinMax.h"

#define SPRITE_VERTICES 48
#define DECOMPRESSION_BUFFER_SIZE	65536
#define DDSD_PITCH			8

struct D2CELCONTEXT
{
 	D2CEL		*hCel;
};

struct D3DSPRITEINFO
{
 	D2CELCONTEXT *ptCelContext;
 	int			nWidth;
 	int			nHeight;
 	int			nXOffset;
 	int			nYOffset;
 	int			nTexWidth;
 	int			nTexHeight;
 	int			nTexSize;
 	float		flLeftU;
 	float		flRightU;
 	float		flTopV;
 	float		flBottomV;
};

D3DCACHE gatTextureCache[3] = { 0 };
static D3DSURFACE *sgalpddsSpriteMemory[3] = { 0 };
static D3DTEXTURE *sgalptexSpriteMemory[3] = { 0 };
static DWORD PLACEHOLDER_UnreferencedData_1003ae0c[64] = { 0 };
struct D2CLIPRECT
{
	int left;
	int right;
	int top;
	int bottom;
};

static BYTE *sgpbDecompressionBuffer = 0;
static BYTE *sgpbHighlightBuffer = 0;

static D3DVERTEXBUFFER *sglpSpriteVertices = 0;
static int sgnSpriteVertex = 0;

static inline void D3DSpriteDrawVertices(void)
{
	sglpSpriteVertices->lpVtbl->field_10(sglpSpriteVertices);
	glpDevice->lpVtbl->field_88(glpDevice, 6, sglpSpriteVertices, sgnSpriteVertex, 4, 28);
	sgnSpriteVertex += 4;
	if (sgnSpriteVertex > SPRITE_VERTICES - 5)
		sgnSpriteVertex = 0;
}

static void __fastcall D3DSpriteCelFreed(D3DTEXLOCATION *ptLocations);

static inline BOOL D3DSpriteCreateVertices(void)
{
	D3DVBDESC tDesc = {0};
	HRESULT hResult;

	tDesc.dwSize = sizeof(tDesc);
	tDesc.field_04 = 67584;
	tDesc.field_08 = 452;
	tDesc.dwNumVertices = SPRITE_VERTICES;
	hResult = glpD3D->lpVtbl->field_24(glpD3D, &tDesc, &sglpSpriteVertices, 4, NULL);
	if (hResult)
	{
		D3DLogError("CreateVertexBuffer failed!", hResult);
		return FALSE;
	}
	sgnSpriteVertex = 0;
	return TRUE;
}

void __fastcall D3DSpriteOpen(void)
{
	BOOL success;

#line 81
	D2ASSERT(!sgpbDecompressionBuffer);
#line 82
	D2ASSERT(!sgpbHighlightBuffer);
#line 83
	sgpbDecompressionBuffer = (BYTE *)D2ALLOC2(DECOMPRESSION_BUFFER_SIZE);
#line 84
	sgpbHighlightBuffer = (BYTE *)D2ALLOC2(DECOMPRESSION_BUFFER_SIZE);
	success = D3DCreateMemoryTexture(&sgalpddsSpriteMemory[0], &sgalptexSpriteMemory[0], 256, 256);
#line 90
	D2ASSERT(success);
	success = D3DCreateMemoryTexture(&sgalpddsSpriteMemory[1], &sgalptexSpriteMemory[1], 128, 128);
#line 93
	D2ASSERT(success);
	success = D3DCreateMemoryTexture(&sgalpddsSpriteMemory[2], &sgalptexSpriteMemory[2], 32, 32);
#line 96
	D2ASSERT(success);
	if (!D3DSpriteCreateVertices())
		return;
	D2CMPCelSetHardwareFree((PFNFREEHARDWARE)D3DSpriteCelFreed);
}

void WINAPI D3DSpriteClose(void)
{
	int i;

	if (sglpSpriteVertices)
	{
		sglpSpriteVertices->lpVtbl->field_08(sglpSpriteVertices);
		sglpSpriteVertices = NULL;
	}
	if (sgpbDecompressionBuffer)
	{
#line 132
		D2FREE2(sgpbDecompressionBuffer);
		sgpbDecompressionBuffer = NULL;
	}
	if (sgpbHighlightBuffer)
	{
#line 138
		D2FREE2(sgpbHighlightBuffer);
		sgpbHighlightBuffer = NULL;
	}
	for (i = 0; i < 3; i++)
	{
		if (sgalptexSpriteMemory[i])
		{
			sgalptexSpriteMemory[i]->lpVtbl->field_08(sgalptexSpriteMemory[i]);
			sgalptexSpriteMemory[i] = NULL;
		}
		if (sgalpddsSpriteMemory[i])
		{
			sgalpddsSpriteMemory[i]->lpVtbl->field_08(sgalpddsSpriteMemory[i]);
			sgalpddsSpriteMemory[i] = NULL;
		}
	}
}

static void __fastcall D3DSpriteCelFreed(D3DTEXLOCATION *ptLocations)
{
	int nCache;
	int nItem;
	int i;

	for (i = 0; i < 5; i++)
	{
		nCache = ptLocations[i].nWhichCache - 1;
		if (nCache < 0)
			continue;
		nItem = ptLocations[i].nIndex - 1;
		if (nItem < 0)
			continue;
		((D3DTEXCACHEITEM *)gatTextureCache[nCache].tItems)[nItem].ptLocations = NULL;
	}
}

static inline void D3DSpriteGetInfo(D3DSPRITEINFO *ptInfo, D2CELCONTEXT *ptCelContext)
{
#line 208
	D2ASSERT(ptCelContext->hCel);
	ptInfo->ptCelContext = ptCelContext;
	ptInfo->nWidth = D2CMPCelGetWidth(ptCelContext->hCel);
	ptInfo->nXOffset = D2CMPCelGetOffsetX(ptCelContext->hCel);
	ptInfo->nHeight = D2CMPCelGetHeight(ptCelContext->hCel);
	ptInfo->nYOffset = D2CMPCelGetOffsetY(ptCelContext->hCel);
}

static inline BOOL D3DSpriteLoadInfo(D3DSPRITEINFO *ptInfo, D2CELCONTEXT *ptCelContext)
{
	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return FALSE;
	D3DSpriteGetInfo(ptInfo, ptCelContext);
	return TRUE;
}

static inline BYTE D3DSpriteSetAlpha(int nMode)
{
	BYTE bAlpha;

	bAlpha = 255;
	switch (nMode)
	{
	case 5:
	case 7:
		D3DSetAlphaMode(1);
		break;
	case 3:
		D3DSetAlphaMode(2);
		break;
	case 4:
		D3DSetAlphaMode(3);
		break;
	default:
		D3DSetAlphaMode(4);
		if (nMode == 0)
			bAlpha = 64;
		else if (nMode == 1)
			bAlpha = 128;
		else if (nMode == 2)
			bAlpha = 192;
		break;
	}
	return bAlpha;
}

static inline BOOL D3DSpriteOnScreen(const D3DTLVERTEX *ptVertex, int nRight, int nBottom)
{
	return ptVertex->flX >= 0.0f && ptVertex->flX < (float)nRight && ptVertex->flY >= 0.0f && ptVertex->flY < (float)nBottom;
}

static inline void D3DSpriteDrawFan(const D3DTLVERTEX *atVertex)
{
	D3DTLVERTEX *ptVertices;

	if (sglpSpriteVertices->lpVtbl->field_0c(sglpSpriteVertices, 33, &ptVertices, NULL))
		return;
	ptVertices += sgnSpriteVertex;
	memcpy(ptVertices, atVertex, 4 * sizeof(D3DTLVERTEX));
	D3DSpriteDrawVertices();
}

static void __fastcall D3DSpriteSetTexSize(D3DSPRITEINFO *ptInfo);
static BOOL __fastcall D3DSpriteLoadTexture(D3DSPRITEINFO *ptInfo, const BYTE *pbPreMap, BYTE bColor, int nSlot);

BOOL __fastcall D3DDrawCelPerspective(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nBoundary, const BYTE *pbPreMap)
{
	D3DSPRITEINFO tInfo;
	D3DTLVERTEX atVertex[4];
	int nRightBound;
	int nBottomBound;
	int i;
	int nScreenX;
	int nScreenY;
	int nRight;
	int nUp;
	int nDown;
	int nAcross;
	float fX;
	float fY;
	float flLeft;
	float flRight;
	float flTop;
	float flBottom;
	BYTE bAlpha;

	if (!D3DSpriteLoadInfo(&tInfo, ptCelContext))
		return FALSE;
	D3DSpriteSetTexSize(&tInfo);
	flLeft = tInfo.flLeftU;
	flRight = tInfo.flRightU;
	flTop = tInfo.flTopV;
	flBottom = tInfo.flBottomV;
	nAcross = tInfo.nTexWidth << 11;
	nDown = tInfo.nTexHeight << 12;
	nRight = tInfo.nXOffset << 11;
	nUp = tInfo.nYOffset << 12;
	nX += nUp + nRight;
	nY += nUp - nRight;
	D3DPerspectiveProject(nX - nDown, nY - nDown, 0, &nScreenX, &nScreenY);
	fX = (float)nScreenX;
	fY = (float)nScreenY;
	atVertex[0].flX = fX;
	atVertex[0].flY = fY;
	atVertex[0].field_08 = 0.5f;
	atVertex[0].field_0c = 1.0f;
	atVertex[0].flU = flLeft;
	atVertex[0].flV = flTop;
	D3DPerspectiveProject(nX, nY, 0, &nScreenX, &nScreenY);
	fX = (float)nScreenX;
	fY = (float)nScreenY;
	atVertex[1].flX = fX;
	atVertex[1].flY = fY;
	atVertex[1].field_08 = 0.5f;
	atVertex[1].field_0c = 1.0f;
	atVertex[1].flU = flLeft;
	atVertex[1].flV = flBottom;
	D3DPerspectiveProject(nX + nAcross, nY - nAcross, 0, &nScreenX, &nScreenY);
	fX = (float)nScreenX;
	fY = (float)nScreenY;
	atVertex[2].flX = fX;
	atVertex[2].flY = fY;
	atVertex[2].field_08 = 0.5f;
	atVertex[2].field_0c = 1.0f;
	atVertex[2].flU = flRight;
	atVertex[2].flV = flBottom;
	D3DPerspectiveProject(nX + nAcross - nDown, nY - nDown - nAcross, 0, &nScreenX, &nScreenY);
	fX = (float)nScreenX;
	fY = (float)nScreenY;
	atVertex[3].flX = fX;
	atVertex[3].flY = fY;
	atVertex[3].field_08 = 0.5f;
	atVertex[3].field_0c = 1.0f;
	atVertex[3].flU = flRight;
	atVertex[3].flV = flTop;
	switch (nBoundary)
	{
	case 1:
		for (i = 0; i < 4; i++)
			atVertex[i].flX -= (float)(gnScreenWidth / 4);
		break;
	case 2:
		for (i = 0; i < 4; i++)
			atVertex[i].flX += (float)(gnScreenWidth / 4);
		break;
	}
	nRightBound = gnScreenWidth;
	nBottomBound = gnScreenHeight - 47;
	if (!D3DSpriteOnScreen(&atVertex[0], nRightBound, nBottomBound) && !D3DSpriteOnScreen(&atVertex[1], nRightBound, nBottomBound) && !D3DSpriteOnScreen(&atVertex[2], nRightBound, nBottomBound) && !D3DSpriteOnScreen(&atVertex[3], nRightBound, nBottomBound))
		return TRUE;
	bAlpha = D3DSpriteSetAlpha(nMode);
	if (!D3DSpriteLoadTexture(&tInfo, pbPreMap, 0, 1))
		return TRUE;
	D3DSetBlendMode(1);
	D3DSetFilterMode(1);
	D3DSetVertexLight(&atVertex[0], dwColor, bAlpha);
	atVertex[1].dwColor = atVertex[0].dwColor;
	atVertex[2].dwColor = atVertex[0].dwColor;
	atVertex[3].dwColor = atVertex[0].dwColor;
	D3DSpriteDrawFan(atVertex);
	return TRUE;
}

static void __fastcall D3DSpriteSetTexSize(D3DSPRITEINFO *ptInfo)
{
	if (ptInfo->nWidth <= 32 && ptInfo->nHeight <= 32)
	{
		ptInfo->nTexWidth = 32;
		ptInfo->nTexHeight = 32;
	}
	else if (ptInfo->nWidth <= 128 && ptInfo->nHeight <= 128)
	{
		ptInfo->nTexWidth = 128;
		ptInfo->nTexHeight = 128;
	}
	else if (ptInfo->nWidth <= 256 && ptInfo->nHeight <= 256)
	{
		ptInfo->nTexWidth = 256;
		ptInfo->nTexHeight = 256;
	}
	ptInfo->flLeftU = 0.0f;
	ptInfo->flRightU = 1.0f;
	ptInfo->flTopV = 0.0f;
	ptInfo->flBottomV = 1.0f;
	ptInfo->nTexSize = ptInfo->nTexHeight * ptInfo->nTexWidth;
}

static BOOL __fastcall D3DSpriteLoadTexture(D3DSPRITEINFO *ptInfo, const BYTE *pbPreMap, BYTE bColor, int nSlot)
{
	D3DTEXLOCATION *ptLocations;
	D3DTEXLOCATION *tLocation;
	D3DCACHE *ptWhichCache;
	D3DTEXCACHEITEM *tCacheItem;
	D3DSURFACE *lpddsMemory;
	D3DTEXTURE *lptexMemory;
	HRESULT hResult;
	const BYTE *pbSource;
	const BYTE *pbMap;
	const BYTE *pbFrom;
	BYTE *pbTo;
	int nAsked;
	int n;

#line 274
	D2ASSERT(ptInfo->ptCelContext->hCel);
	ptLocations = (D3DTEXLOCATION *)D2CMPCelGetSlot(ptInfo->ptCelContext->hCel);
	nAsked = nSlot;
	if (nSlot == 4)
		nSlot = 1;
	tLocation = &ptLocations[nSlot];
	if (!tLocation->nWhichCache)
	{
		if (ptInfo->nWidth <= 32 && ptInfo->nHeight <= 32)
			tLocation->nWhichCache = 3;
		else if (ptInfo->nWidth <= 128 && ptInfo->nHeight <= 128)
			tLocation->nWhichCache = 2;
		else if (ptInfo->nWidth <= 256 && ptInfo->nHeight <= 256)
			tLocation->nWhichCache = 1;
		else
			return FALSE;
	}
	ptWhichCache = &gatTextureCache[tLocation->nWhichCache - 1];
	if (tLocation->nIndex)
	{
		tCacheItem = (D3DTEXCACHEITEM *)ptWhichCache->tItems + (tLocation->nIndex - 1);
		if (tCacheItem->pbPreMap == pbPreMap || nAsked == 4)
		{
			D3DTextureCacheTouch(ptWhichCache, tLocation->nIndex);
			tCacheItem = (D3DTEXCACHEITEM *)ptWhichCache->tItems + (tLocation->nIndex - 1);
			hResult = glpDevice->lpVtbl->field_98(glpDevice, 0, tCacheItem->lptexDevice);
			if (hResult)
				D3DLogError("Failed to set texture", hResult);
			return TRUE;
		}
	}
	lpddsMemory = sgalpddsSpriteMemory[tLocation->nWhichCache - 1];
	lptexMemory = sgalptexSpriteMemory[tLocation->nWhichCache - 1];
	if (!tLocation->nIndex)
		tLocation->nIndex = D3DTextureCacheAlloc(ptWhichCache);
#line 344
	D2ASSERT(tLocation->nIndex-1 >= 0);
#line 345
	D2ASSERT(tLocation->nIndex-1 < ptWhichCache->nMaxNumItems);
	pbSource = sgpbDecompressionBuffer;
	tCacheItem = (D3DTEXCACHEITEM *)ptWhichCache->tItems + (tLocation->nIndex - 1);
	tCacheItem->ptLocations = ptLocations;
	tCacheItem->nSlot = nSlot;
	tCacheItem->pbPreMap = pbPreMap;
#line 353
	D2ASSERT(tCacheItem->lpddsDeviceSurface);
#line 354
	D2ASSERT(tCacheItem->lptexDevice);
#line 357
	D2ASSERT(sgpbDecompressionBuffer);
#line 358
	D2ASSERT(ptInfo->nTexSize <= DECOMPRESSION_BUFFER_SIZE);
	memset(sgpbDecompressionBuffer, 0, ptInfo->nTexSize);
	switch (nSlot)
	{
	case 1:
	case 4:
		D2CMPCelContextDraw(ptInfo->ptCelContext, -ptInfo->nXOffset, ptInfo->nTexHeight - ptInfo->nYOffset - 1, 0, 0, sgpbDecompressionBuffer, ptInfo->nTexHeight, ptInfo->nTexWidth, 0, 0, pbPreMap);
		break;
	case 2:
		D2CMPCelContextDraw(ptInfo->ptCelContext, -ptInfo->nXOffset, ptInfo->nTexHeight - ptInfo->nYOffset - 1, 0, 0, sgpbDecompressionBuffer, ptInfo->nTexHeight, ptInfo->nTexWidth, 0, 0, pbPreMap);
		pbTo = sgpbDecompressionBuffer;
		pbMap = gptEnvInfo->pbColorMap;
		for (n = 0; n < ptInfo->nTexSize; pbTo++, n++)
		{
			if (*pbTo)
				*pbTo = pbMap[*pbTo];
		}
		break;
	case 3:
		D2CMPCelContextDraw(ptInfo->ptCelContext, 1 - ptInfo->nXOffset, ptInfo->nTexHeight - ptInfo->nYOffset - 2, 0, 0, sgpbDecompressionBuffer, ptInfo->nTexHeight, ptInfo->nTexWidth, 0, 0, 0);
#line 398
		D2ASSERT(sgpbHighlightBuffer);
#line 399
		D2ASSERT(ptInfo->nTexSize <= DECOMPRESSION_BUFFER_SIZE);
		memset(sgpbHighlightBuffer, 0, ptInfo->nTexSize);
		pbFrom = sgpbDecompressionBuffer + ptInfo->nTexWidth;
		pbTo = sgpbHighlightBuffer + ptInfo->nTexWidth;
		for (n = ptInfo->nTexSize - (ptInfo->nTexWidth << 1); n > 0; n--, pbTo++)
		{
			if (*pbFrom++)
			{
				pbTo[-ptInfo->nTexWidth] = bColor;
				pbTo[-1] = bColor;
				pbTo[1] = bColor;
				pbTo[ptInfo->nTexWidth] = bColor;
			}
		}
		pbSource = sgpbHighlightBuffer;
		break;
	}
#line 424
	D2ASSERT(lpddsMemory);
#line 425
	D2ASSERT(lptexMemory);
	D3DSURFDESC ddsd = { sizeof(ddsd) };

	hResult = lpddsMemory->lpVtbl->pfnLock(lpddsMemory, NULL, &ddsd, 33, NULL);
	if (hResult)
		D3DLogDDError("Failed to lock memory surface", hResult);
#line 436
	D2ASSERT(ddsd.dwFlags & DDSD_PITCH);
	D3DExpandToWords(pbSource, (WORD *)ddsd.pbSurface, ptInfo->nTexWidth, ptInfo->nTexHeight, ddsd.nPitch >> 1, ptInfo->nTexHeight);
	hResult = lpddsMemory->lpVtbl->pfnUnlock(lpddsMemory, NULL);
	if (hResult)
		D3DLogDDError("Failed to unlock memory surface", hResult);
	if (gtVideoConfig.dwFlags & gdwBitMasks[10])
		D3DCopySurface(tCacheItem->lpddsDeviceSurface, lpddsMemory, ptInfo->nTexHeight);
	else
		tCacheItem->lptexDevice->lpVtbl->field_14(tCacheItem->lptexDevice, lptexMemory);
	hResult = glpDevice->lpVtbl->field_98(glpDevice, 0, tCacheItem->lptexDevice);
	if (hResult)
		D3DLogError("Failed to set texture", hResult);
	return TRUE;
}

static void __fastcall D3DSpriteDrawQuad(D3DSPRITEINFO *ptInfo, int nX, int nY, DWORD dwColor, int nPalette, BYTE bAlpha, BOOL fPalette, DWORD dwUnused);

BOOL D3DSpriteOffScreen(const D3DSPRITEINFO *ptInfo, int nX, int nY)
{
	int nLeft;
	int nBottom;

	nLeft = ptInfo->nXOffset + nX;
	if (nLeft > gnScreenWidth)
		return TRUE;
	if (ptInfo->nWidth + nLeft < 0)
		return TRUE;
	nBottom = ptInfo->nYOffset + nY;
	if (nBottom < 0)
		return TRUE;
	if (nBottom - ptInfo->nHeight >= gnScreenHeight)
		return TRUE;
	return FALSE;
}

BOOL __fastcall D3DDrawCel(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, const BYTE *pbPreMap)
{
	D3DSPRITEINFO tInfo;
	BYTE bAlpha;

	if (!D3DSpriteLoadInfo(&tInfo, ptCelContext))
		return FALSE;
	if (D3DSpriteOffScreen(&tInfo, nX, nY))
		return FALSE;
	D3DSpriteSetTexSize(&tInfo);
	bAlpha = D3DSpriteSetAlpha(nMode);
	if (nMode == 7)
	{
		if (D3DSpriteLoadTexture(&tInfo, pbPreMap, 0, 2))
			D3DSpriteDrawQuad(&tInfo, nX, nY, dwColor, 0, bAlpha, FALSE, 0);
	}
	else if (D3DSpriteLoadTexture(&tInfo, pbPreMap, 0, 1))
		D3DSpriteDrawQuad(&tInfo, nX, nY, dwColor, 0, bAlpha, FALSE, 0);
	return TRUE;
}

static void __fastcall D3DSpriteDrawQuad(D3DSPRITEINFO *ptInfo, int nX, int nY, DWORD dwColor, int nPalette, BYTE bAlpha, BOOL fPalette, DWORD dwUnused)
{
	D3DTLVERTEX *ptVertices;
	int nLeft;
	int nTop;
	int nWidth;
	int nHeight;
	int nScreenX;
	int nScreenY;
	float flLeft;
	float flRight;
	float flTop;
	float flBottom;
	BOOL fPerspective;
	float fLeft;
	float fRight;
	float fTop;
	float fBottom;

	D3DSetBlendMode(1);
	D3DSetFilterMode(1);
	flLeft = ptInfo->flLeftU;
	flRight = ptInfo->flRightU;
	flTop = ptInfo->flTopV;
	flBottom = ptInfo->flBottomV;
	nLeft = ptInfo->nXOffset;
	fPerspective = D3DGetPerspective();
	nWidth = ptInfo->nTexWidth;
	nHeight = ptInfo->nTexHeight;
	nTop = ptInfo->nYOffset - nHeight;
	if (fPerspective && gnPerspDepth != 256)
	{
		nLeft = gnPerspDepth * nLeft / 256;
		nTop = gnPerspDepth * nTop / 256;
		nWidth = gnPerspDepth * nWidth / 256;
		nHeight = gnPerspDepth * nHeight / 256;
	}
	nScreenX = nLeft + nX;
	fLeft = (float)nScreenX;
	fRight = (float)(nScreenX + nWidth);
	nScreenY = nTop + nY;
	fTop = (float)nScreenY;
	fBottom = (float)(nScreenY + nHeight);
	if (sglpSpriteVertices->lpVtbl->field_0c(sglpSpriteVertices, 33, &ptVertices, NULL))
		return;
	ptVertices += sgnSpriteVertex;
	if (!nPalette && !fPalette)
		D3DSetVertexLight(ptVertices, dwColor, bAlpha);
	else
	{
		ptVertices[0].dwColor = (((((DWORD)bAlpha << 8) | gptEnvInfo->pbPalette[nPalette * 3]) << 8) | gptEnvInfo->pbPalette[nPalette * 3 + 1]) << 8 | gptEnvInfo->pbPalette[nPalette * 3 + 2];
	}
	ptVertices[1].dwColor = ptVertices[0].dwColor;
	ptVertices[2].dwColor = ptVertices[1].dwColor;
	ptVertices[3].dwColor = ptVertices[2].dwColor;
	ptVertices[0].flX = fLeft;
	ptVertices[0].flY = fTop;
	ptVertices[0].field_08 = 0.5f;
	ptVertices[0].field_0c = 1.0f;
	ptVertices[0].flU = flLeft;
	ptVertices[0].flV = flTop;
	ptVertices[1].flX = fLeft;
	ptVertices[1].flY = fBottom;
	ptVertices[1].field_08 = 0.5f;
	ptVertices[1].field_0c = 1.0f;
	ptVertices[1].flU = flLeft;
	ptVertices[1].flV = flBottom;
	ptVertices[2].flX = fRight;
	ptVertices[2].flY = fBottom;
	ptVertices[2].field_08 = 0.5f;
	ptVertices[2].field_0c = 1.0f;
	ptVertices[2].flU = flRight;
	ptVertices[2].flV = flBottom;
	ptVertices[3].flX = fRight;
	ptVertices[3].flY = fTop;
	ptVertices[3].field_08 = 0.5f;
	ptVertices[3].field_0c = 1.0f;
	ptVertices[3].flU = flRight;
	ptVertices[3].flV = flTop;
	D3DSpriteDrawVertices();
}

BOOL __fastcall D3DDrawCelPalette(D2CELCONTEXT *ptCelContext, int nX, int nY, DWORD dwColor, int nMode, int nPalette)
{
	D3DSPRITEINFO tInfo;
	BYTE bAlpha;

	if (!D3DSpriteLoadInfo(&tInfo, ptCelContext))
		return FALSE;
	if (D3DSpriteOffScreen(&tInfo, nX, nY))
		return FALSE;
	D3DSpriteSetTexSize(&tInfo);
	if (!D3DSpriteLoadTexture(&tInfo, NULL, 0, 1))
		return TRUE;
	bAlpha = D3DSpriteSetAlpha(nMode);
	D3DSpriteDrawQuad(&tInfo, nX, nY, dwColor, nPalette, bAlpha, FALSE, 0);
	return TRUE;
}

void __fastcall D3DSpriteDrawRows(D2CELCONTEXT *ptCelContext, int nX, int nY, int nFromBottom, int nRows, int nMode)
{
	D3DSPRITEINFO tInfo;
	float fPerTexel;
	BYTE bAlpha;

	bAlpha = D3DSpriteSetAlpha(nMode);
	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	D3DSpriteGetInfo(&tInfo, ptCelContext);
	D3DSpriteSetTexSize(&tInfo);
	if (!D3DSpriteLoadTexture(&tInfo, NULL, 0, 1))
		return;
	fPerTexel = 1.0f / tInfo.nTexHeight;
	if (nFromBottom)
	{
		nY -= nFromBottom;
		tInfo.flTopV = (float)(DWORD)(tInfo.nTexHeight - nFromBottom - nRows) * fPerTexel;
		tInfo.flBottomV = (float)(DWORD)(tInfo.nTexHeight - nFromBottom) * fPerTexel;
	}
	else
		tInfo.flTopV = (float)(DWORD)(tInfo.nTexHeight - nRows) * fPerTexel;
	tInfo.nTexHeight = nRows;
	D3DSpriteDrawQuad(&tInfo, nX, nY, 0xFFFFFFFF, 0, bAlpha, FALSE, 0);
}

static BOOL __fastcall D3DSpriteClip(const D3DSPRITEINFO *ptInfo, int nX, int nY, const D2CLIPRECT *ptSourceRect, D2CLIPRECT *ptClipRect)
{
	int nLeft;
	int nRight;
	int nTop;
	int nBottom;

	nX += ptInfo->nXOffset;
	nY += ptInfo->nYOffset;
	nLeft = D3DIntMax(0, ptSourceRect->left);
	nRight = D3DIntMin(gnScreenWidth, ptSourceRect->right);
	if (nLeft > nRight)
		return FALSE;
	if (nX >= nRight)
		return FALSE;
	if (nX + ptInfo->nWidth < nLeft)
		return FALSE;
	nTop = D3DIntMax(0, ptSourceRect->top + 2);
	nBottom = D3DIntMin(gnScreenHeight, ptSourceRect->bottom);
	if (nTop > nBottom)
		return FALSE;
	if (nY < nTop)
		return FALSE;
	if (nY - ptInfo->nHeight > nBottom)
		return FALSE;
	if (nX >= nLeft)
		ptClipRect->left = 0;
	else
		ptClipRect->left = nLeft - nX;
	if (nX + ptInfo->nWidth < nRight)
		ptClipRect->right = ptInfo->nWidth - ptClipRect->left;
	else
		ptClipRect->right = nRight - nX - ptClipRect->left;
	if (nY <= nBottom)
		ptClipRect->top = 0;
	else
		ptClipRect->top = nY - nBottom - 1;
	if (nY - ptInfo->nHeight >= nTop)
		ptClipRect->bottom = ptInfo->nHeight - ptClipRect->top;
	else
		ptClipRect->bottom = nY - nTop - ptClipRect->top + 1;
#line 1102
	D2ASSERT(ptClipRect->bottom > 0);
	return TRUE;
}

void __fastcall D3DSpriteDrawClipped(D2CELCONTEXT *ptCelContext, int nX, int nY, const D2CLIPRECT *ptSourceRect, int nMode)
{
	D3DSPRITEINFO tInfo;
	D2CLIPRECT tClip;
	float fPerTexelU;
	float fPerTexelV;
	BYTE bAlpha;

	bAlpha = D3DSpriteSetAlpha(nMode);
	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	D3DSpriteGetInfo(&tInfo, ptCelContext);
	D3DSpriteSetTexSize(&tInfo);
	if (!D3DSpriteLoadTexture(&tInfo, NULL, 0, 1))
		return;
	if (!D3DSpriteClip(&tInfo, nX, nY, ptSourceRect, &tClip))
		return;
	fPerTexelV = 1.0f / tInfo.nTexHeight;
	fPerTexelU = 1.0f / tInfo.nTexWidth;
	if (tClip.top)
	{
		nY -= tClip.top;
		tInfo.flTopV = (float)(tInfo.nTexHeight - tClip.bottom - tClip.top) * fPerTexelV;
		tInfo.flBottomV = (float)(tInfo.nTexHeight - tClip.top) * fPerTexelV;
	}
	else
		tInfo.flTopV = (float)(tInfo.nTexHeight - tClip.bottom) * fPerTexelV;
	tInfo.nTexHeight = tClip.bottom;
	if (tClip.left)
	{
		nX += tClip.left;
		tInfo.flLeftU = (float)tClip.left * fPerTexelU;
		tInfo.flRightU = (float)(tClip.left + tClip.right) * fPerTexelU;
	}
	else
		tInfo.flRightU = (float)tClip.right * fPerTexelU;
	tInfo.nTexWidth = tClip.right;
	D3DSpriteDrawQuad(&tInfo, nX, nY, 0xFFFFFFFF, 0, bAlpha, FALSE, 0);
}

void __fastcall D3DSpriteDrawShadow(D2CELCONTEXT *ptCelContext, int nX, int nY)
{
	D3DTLVERTEX *ptVertices;
	D3DSPRITEINFO tInfo;
	D3DSPRITEINFO *ptInfo;
	int nLeft;
	int nTop;
	int nScreenX;
	int nScreenY;
	int nWidth;
	int nHalfHeight;
	BOOL fPerspective;
	float flLeft;
	float flRight;
	float flTop;
	float flBottom;
	BYTE bAlpha;
	float fTop;
	float fX;
	float fBottom;

	bAlpha = 255;
	ptInfo = &tInfo;
	if (!D3DSpriteLoadInfo(ptInfo, ptCelContext))
		return;
	D3DSpriteSetTexSize(ptInfo);
	if (!D3DSpriteLoadTexture(ptInfo, NULL, 0, 4))
		return;
	D3DSetBlendMode(1);
	if (D3DGetDrawCtxFlag())
	{
		D3DSetAlphaMode(4);
		bAlpha = 192;
	}
	else
		D3DSetAlphaMode(1);
	D3DSetFilterMode(1);
	flLeft = ptInfo->flLeftU;
	flRight = ptInfo->flRightU;
	flTop = ptInfo->flTopV;
	flBottom = ptInfo->flBottomV;
	fPerspective = D3DGetPerspective();
	ptInfo->nYOffset >>= 1;
	nHalfHeight = ptInfo->nTexHeight >> 1;
	nLeft = ptInfo->nXOffset;
	nTop = ptInfo->nYOffset;
	nWidth = ptInfo->nTexWidth;
	nLeft += nTop;
	nTop -= nHalfHeight;
	if (fPerspective && gnPerspDepth != 256)
	{
		nLeft = gnPerspDepth * nLeft / 256;
		nTop = gnPerspDepth * nTop / 256;
		nWidth = gnPerspDepth * nWidth / 256;
		nHalfHeight = gnPerspDepth * nHalfHeight / 256;
	}
	nScreenX = nLeft + nX;
	nScreenY = nTop + nY;
	fTop = (float)nScreenY;
	fBottom = (float)(nScreenY + nHalfHeight);
	if (sglpSpriteVertices->lpVtbl->field_0c(sglpSpriteVertices, 33, &ptVertices, NULL))
		return;
	ptVertices += sgnSpriteVertex;
	fX = (float)(nScreenX - nHalfHeight);
	ptVertices[0].flX = fX;
	ptVertices[0].flY = fTop;
	ptVertices[0].field_08 = 0.5f;
	ptVertices[0].field_0c = 1.0f;
	ptVertices[0].flU = flLeft;
	ptVertices[0].flV = flTop;
	fX = (float)nScreenX;
	ptVertices[1].flX = fX;
	ptVertices[1].flY = fBottom;
	ptVertices[1].field_08 = 0.5f;
	ptVertices[1].field_0c = 1.0f;
	ptVertices[1].flU = flLeft;
	ptVertices[1].flV = flBottom;
	fX = (float)(nScreenX + nWidth);
	ptVertices[2].flX = fX;
	ptVertices[2].flY = fBottom;
	ptVertices[2].field_08 = 0.5f;
	ptVertices[2].field_0c = 1.0f;
	ptVertices[2].flU = flRight;
	ptVertices[2].flV = flBottom;
	fX = (float)(nScreenX - nHalfHeight + nWidth);
	ptVertices[3].flX = fX;
	ptVertices[3].flY = fTop;
	ptVertices[3].field_08 = 0.5f;
	ptVertices[3].field_0c = 1.0f;
	ptVertices[3].flU = flRight;
	ptVertices[3].flV = flTop;
	ptVertices[0].dwColor = (DWORD)bAlpha << 24;
	ptVertices[1].dwColor = ptVertices[0].dwColor;
	ptVertices[2].dwColor = ptVertices[1].dwColor;
	ptVertices[3].dwColor = ptVertices[2].dwColor;
	D3DSpriteDrawVertices();
}

void __fastcall D3DSpriteDrawHighlight(D2CELCONTEXT *ptCelContext, int nX, int nY, BYTE bColor)
{
	D3DSPRITEINFO tInfo;

	D3DSetAlphaMode(4);
	if (!D2CMPSpriteCacheGetContextCel(ptCelContext, 0, 1))
		return;
	D3DSpriteGetInfo(&tInfo, ptCelContext);
	tInfo.nWidth += 2;
	tInfo.nHeight += 2;
	D3DSpriteSetTexSize(&tInfo);
	if (!D3DSpriteLoadTexture(&tInfo, NULL, bColor, 3))
		return;
	D3DSpriteDrawQuad(&tInfo, nX - 1, nY + 1, 0xFFFFFFFF, 0, 64, TRUE, 0);
}

void __fastcall D3DSpriteWarp(int nX, int nY)
{
}
