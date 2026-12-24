#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\GAME\\View.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

int sganViewStarY[256] = {0};
int sganViewStarX[256] = {0};
static DWORD sgdwShakeEnd = 0;
static DWORD sgdwShakeRise = 0;
int sgnShakeOffsetY = 0;
DWORD sgdwShakeSound = 0;
DWORD sgdw10135100 = 0;
BYTE sgaabViewLight[49][256] = {0};
DWORD sgdwShakeStartTick = 0;
DWORD sgdwStarMoveTick = 0;
BYTE sgb391cUnused[4] = {0};
D2SEED sgtViewSeed = {0};
BYTE sgabViewStarGrey[256] = {0};
static DWORD sgdwShakeLast = 0;
int sganViewStarSpeed[256] = {0};
BYTE sgabViewGrey[8] = {0};
DWORD sgdwLastDrawFrame = 0;
int sgnShakeAmplitude = 0;
int sgnShakeOffsetX = 0;
BYTE **sgpGouraudTblX = 0;
BYTE *sgpGouraudTblY = 0;
BYTE *sgpGouraudTblXVal = 0;
BYTE sgb3e4cUnused[4] = {0};
BYTE **gpSubtileGouraudTbl = 0;
BYTE *gpTileGouraudTbl = 0;
BOOL sgfStarsMade = 0;
BOOL sgfDrawLightMap = 0;
D2SEED *sgptViewSeed = &sgtViewSeed;

void __fastcall ViewToggleDrawSwitch(void);
static void __fastcall ViewUpdateShakeSound(int nShake);
void __fastcall ViewEndShake(void);

#define WALL2_DRAW(ptSeed, nBound) \
	((nBound) ? (int)SeedRand(ptSeed, nBound) : 0)

void __fastcall ViewInitGouraudTables(void)
{
	BYTE **ppbTblX, **ppbSubtile;
	BYTE *pbTblY, *pbTblXVal, *pbTile;
	BYTE **ppbEntry;
	BYTE *pbEntry;
	DWORD nFrom, nTo;
	int nValue, nStep;
	int i;
	BYTE bLight;

#line 199
	D2ASSERT(!sgpGouraudTblX);
#line 200
	D2ASSERT(!sgpGouraudTblY);
#line 201
	D2ASSERT(!sgpGouraudTblXVal);
#line 202
	D2ASSERT(!gpSubtileGouraudTbl);
#line 203
	D2ASSERT(!gpTileGouraudTbl);
	D2WinPaletteCopyPL2Tables(sgaabViewLight);
	ppbTblX = (BYTE **)MemAllocPages(36864);
	ppbEntry = ppbTblX;
	for (nFrom = 0; nFrom < 2097152; nFrom += 65536)
	{
		for (nTo = 0; nTo < 2097152; nTo += 65536)
		{
			nValue = (int)nFrom;
			nStep = (int)(nTo - nFrom) / 8;
			for (i = 8; i; i--)
			{
				bLight = (BYTE)(nValue / 65536);
				*ppbEntry++ = sgaabViewLight[bLight];
				nValue += nStep;
			}
			*ppbEntry++ = sgaabViewLight[bLight];
		}
	}
	sgpGouraudTblX = ppbTblX;
	pbTblY = (BYTE *)MemAllocPages(16387);
	pbEntry = pbTblY;
	for (nFrom = 0; nFrom < 2097152; nFrom += 65536)
	{
		for (nTo = 0; nTo < 2097152; nTo += 65536)
		{
			nValue = (int)nFrom;
			nStep = (int)(nTo - nFrom) / 16;
			for (i = 16; i; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	sgpGouraudTblY = pbTblY;
	pbTblXVal = (BYTE *)MemAllocPages(32771);
	pbEntry = pbTblXVal;
	for (nFrom = 0; nFrom < 2097152; nFrom += 65536)
	{
		for (nTo = 0; nTo < 2097152; nTo += 65536)
		{
			nValue = (int)nFrom;
			nStep = (int)(nTo - nFrom) / 32;
			for (i = 32; i; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	sgpGouraudTblXVal = pbTblXVal;
	ppbSubtile = (BYTE **)MemAllocPages(131072);
	ppbEntry = ppbSubtile;
	for (nFrom = 0; nFrom < 2097152; nFrom += 65536)
	{
		for (nTo = 0; nTo < 2097152; nTo += 65536)
		{
			nValue = (int)nFrom;
			nStep = (int)(nTo - nFrom) / 32;
			for (i = 32; i; i--)
			{
				bLight = (BYTE)(nValue / 65536);
				*ppbEntry++ = sgaabViewLight[bLight];
				nValue += nStep;
			}
		}
	}
	gpSubtileGouraudTbl = ppbSubtile;
	pbTile = (BYTE *)MemAllocPages(40963);
	pbEntry = pbTile;
	for (nFrom = 0; nFrom < 2097152; nFrom += 65536)
	{
		for (nTo = 0; nTo < 2097152; nTo += 65536)
		{
			nStep = (int)(nTo - nFrom) / 40;
			nValue = (int)nFrom;
			for (i = 40; i; i--)
			{
				*pbEntry++ = (BYTE)(nValue / 65536);
				nValue += nStep;
			}
		}
	}
	gpTileGouraudTbl = pbTile;
}

void __fastcall ViewFreeGouraudTables(void)
{
	if (!sgpGouraudTblX)
		return;
#line 229
	D2ASSERT(sgpGouraudTblY);
#line 230
	D2ASSERT(sgpGouraudTblXVal);
#line 231
	D2ASSERT(gpSubtileGouraudTbl);
#line 232
	D2ASSERT(gpTileGouraudTbl);
	MemFreePages(sgpGouraudTblX);
	if (sgpGouraudTblY)
		MemFreePages(sgpGouraudTblY);
	if (sgpGouraudTblXVal)
		MemFreePages(sgpGouraudTblXVal);
	if (gpSubtileGouraudTbl)
		MemFreePages(gpSubtileGouraudTbl);
	if (gpTileGouraudTbl)
		MemFreePages(gpTileGouraudTbl);
	sgpGouraudTblX = NULL;
	sgpGouraudTblY = NULL;
	sgpGouraudTblXVal = NULL;
	gpSubtileGouraudTbl = NULL;
	gpTileGouraudTbl = NULL;
	sgdwShakeSound = 0;
}

DWORD __fastcall ViewCreate(void)
{
	CLIENTVIEW *hView;

#line 258
	D2ASSERT(sgpGouraudTblX);
#line 259
	D2ASSERT(sgpGouraudTblY);
#line 260
	D2ASSERT(sgpGouraudTblXVal);
#line 262
	hView = (CLIENTVIEW *)D2ALLOC2(sizeof(CLIENTVIEW));
	SetRect(&hView->tRect, 0, 0, 0, 0);
	hView->dwFlags = 0;
	hView->pGouraudTblX = sgpGouraudTblX;
	hView->pGouraudTblY = sgpGouraudTblY;
	hView->pGouraudTblXVal = sgpGouraudTblXVal;
	DFloorResetEnvFrames();
	Wall2InitCells(hView);
	hView->dwFlags |= 1;
	sgdwLastDrawFrame = 0;
	return (DWORD)hView;
}

void __fastcall ViewDestroy(DWORD hView)
{
	Wall2FreeCells((CLIENTVIEW *)hView);
#line 298
	D2FREE2(hView);
}

void __fastcall ViewSetChanged(DWORD hView)
{
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewSetRect(DWORD hView, int nLeft, int nTop, int nRight, int nBottom)
{
	BOOL fPerspective;
	int nSplit;

	SetRect(&((CLIENTVIEW *)hView)->tRect, nLeft, nTop, nRight, nBottom);
	fPerspective = D2GfxGetPerspective();
	SetRect(&((CLIENTVIEW *)hView)->tRect2New, -80, -80, 720, 433);
	if (fPerspective)
	{
		((CLIENTVIEW *)hView)->tRect2New.left -= 15;
		((CLIENTVIEW *)hView)->tRect2New.right += 15;
	}
	nSplit = ScrollGetSplit();
	if (nSplit == -160 || nSplit == 160)
	{
		((CLIENTVIEW *)hView)->tRect2New.right -= 160;
		((CLIENTVIEW *)hView)->tRect2New.left += 160;
	}
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewGetRect(DWORD hView, int *pnLeft, int *pnTop, int *pnRight, int *pnBottom)
{
	*pnLeft = ((CLIENTVIEW *)hView)->tRect.left;
	*pnTop = ((CLIENTVIEW *)hView)->tRect.top;
	*pnRight = ((CLIENTVIEW *)hView)->tRect.right;
	*pnBottom = ((CLIENTVIEW *)hView)->tRect.bottom;
}

void __fastcall ViewSetPosition(DWORD hView, int nX, int nY)
{
	if (((CLIENTVIEW *)hView)->nX == nX && ((CLIENTVIEW *)hView)->nY == nY)
		return;
	((CLIENTVIEW *)hView)->nY = nY;
	((CLIENTVIEW *)hView)->nX = nX;
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewGetPosition(DWORD hView, int *pnX, int *pnY)
{
	*pnX = ((CLIENTVIEW *)hView)->nX;
	*pnY = ((CLIENTVIEW *)hView)->nY;
}

void __fastcall ViewCalcGamePosition(DWORD hView, int nX, int nY, int *plGameX, int *plGameY)
{
#line 443
	D2ASSERT(hView);
#line 444
	D2ASSERT(plGameX);
#line 445
	D2ASSERT(plGameY);
	EnvComputeTileBoundsPair(((CLIENTVIEW *)hView)->nX + nX, ((CLIENTVIEW *)hView)->nY + nY, plGameX, plGameY);
}

void __fastcall ViewUpdate(DWORD hView, DWORD dwArg)
{
#line 459
	D2ASSERT(hView);
	if (!((CLIENTVIEW *)hView)->tRect.right && !((CLIENTVIEW *)hView)->tRect.bottom)
		return;
	if (ScrollGetSplit() != 1)
		Wall2BuildCells((CLIENTVIEW *)hView, dwArg);
	((CLIENTVIEW *)hView)->dwFlags &= ~1u;
}

void __fastcall ViewDrawWorld(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	UNIT *ptPlayer;
	DWORD dwFrame;
	DWORD dwTick;
	int nRed, nGreen, nBlue;
	int nGrey;
	int nX, nY;
	int i; BOOL fLightMapUnused = sgfDrawLightMap;

	if (!hView->tRect.right && !hView->tRect.bottom)
		return;
	D2GfxScaleApply();
	sgdw10135100 = D2GfxScaleGet();
	if (D2GfxGetPerspective())
	{
		ptPlayer = UnitGetPlayer();
		nX = (int)UnitGetXFixed(ptPlayer);
		nY = (int)UnitGetYFixed(ptPlayer);
		int nShakeX = 0;
		int nShakeY = 0;
		if (sgnShakeAmplitude)
		{
			nShakeX = sgnShakeOffsetX << 16;
			nShakeY = sgnShakeOffsetY << 16;
			EnvScreenToTilePair(&nShakeX, &nShakeY);
			nX += nShakeX;
			nY += nShakeY;
		}
		D2GfxScaleSetPerspectiveCenter(nX, nY);
	}
	dwFrame = GameGetFrameNumber();
	if (dwFrame > sgdwLastDrawFrame)
	{
		sgdwLastDrawFrame = dwFrame;
		DLightMapUpdate();
	}
	DWallUpdateFrameLight();
	if (D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer())) == 74)
	{
		if (!sgfStarsMade)
		{
			SeedInit(sgptViewSeed);
			SeedSet(sgptViewSeed, SeedInvent(sgdwShakeStartTick));
			for (i = 0; i < 8; i++)
			{
				nGrey = i * 128 / 7 + 128;
				nRed = (int)(SeedNext(sgptViewSeed) & 63) + nGrey - 32;
				if (nRed > 255)
					nRed = 255;
				nGreen = (int)(SeedNext(sgptViewSeed) & 63) + nGrey - 32;
				if (nGreen > 255)
					nGreen = 255;
				nBlue = (int)(SeedNext(sgptViewSeed) & 63) + nGrey - 32;
				if (nBlue > 255)
					nBlue = 255;
				sgabViewGrey[i] = (BYTE)D2WinPaletteGetColor(nRed, nGreen, nBlue);
			}
			for (i = 0; i < 256; i++)
			{
				sganViewStarX[i] = (int)SeedRand(sgptViewSeed, 640);
				sganViewStarY[i] = (int)SeedRand(sgptViewSeed, 480);
				sganViewStarSpeed[i] = -1 - (int)SeedRand(sgptViewSeed, 5);
				sgabViewStarGrey[i] = sgabViewGrey[SeedRand(sgptViewSeed, 8) & 255];
			}
			sgfStarsMade = TRUE;
		}
		for (i = 0; i < 256; i++)
			D2GfxScaleDrawLine(sganViewStarX[i], sganViewStarY[i], sganViewStarX[i], sganViewStarY[i], sgabViewStarGrey[i], 255);
		dwTick = GetTickCount();
		if (dwTick - sgdwStarMoveTick > 40)
		{
			for (i = 0; i < 256; i++)
			{
				sganViewStarX[i] += sganViewStarSpeed[i];
				if (sganViewStarX[i] < 0)
				{
					sganViewStarX[i] = (int)(SeedNext(sgptViewSeed) & 7) + 639;
					sganViewStarY[i] = (int)SeedRand(sgptViewSeed, 480);
					sganViewStarSpeed[i] = -1 - (int)SeedRand(sgptViewSeed, 5);
					sgabViewStarGrey[i] = sgabViewGrey[SeedRand(sgptViewSeed, 8) & 255];
				}
			}
			sgdwStarMoveTick = dwTick;
		}
	}
	if (hView->tFrame.dwFlags & gdwBitMasks[0])
		DWallDrawBeforeFloor(dwView);
	DFloorDrawRooms(dwView);
	EnvDrawSplashesAndBubbles();
	if (hView->tFrame.dwFlags & gdwBitMasks[3])
		DWallDrawUnitsAndShadows(dwView);
	DWallDrawWallsAndUnits(dwView);
	if (hView->tFrame.dwFlags & gdwBitMasks[1])
		DFloorDrawTilesAbove(dwView);
	if (sgfDrawLightMap)
		DLightMapHandToRenderer();
	D2GfxScaleReset();
	EnvDrawWeather();
	DWallDrawCover();
}

void __fastcall ViewToggleDrawSwitch(void)
{
	sgfDrawLightMap = !sgfDrawLightMap;
}

void __fastcall ViewApplyShake(int *pnX, int *pnY)
{
	DWORD dwSince, dwNow, dwStart;
	DWORD dwEnd, dwLast, dwRise;
	int nShake;
	D2SEED *ptSeed;

	dwNow = GetTickCount();
	dwStart = sgdwShakeStartTick;
	dwRise = sgdwShakeRise;
	dwLast = sgdwShakeLast;
	dwEnd = sgdwShakeEnd;
	dwSince = dwNow - dwStart;
	nShake = 0;
	if (dwSince > dwEnd + dwLast + dwRise)
	{
		ViewUpdateShakeSound(0);
		sgnShakeAmplitude = 0;
		sgnShakeOffsetX = 0;
		sgnShakeOffsetY = 0;
		return;
	}
	if (dwSince < dwRise)
	{
		if (dwRise)
			nShake = (int)((DWORD)(sgnShakeAmplitude * (int)dwSince) / dwRise);
	}
	else if (dwSince < dwLast + dwRise)
		nShake = sgnShakeAmplitude;
	else if (dwEnd)
		nShake = (int)((DWORD)((int)(dwEnd - dwSince + dwLast + dwRise) * sgnShakeAmplitude) / dwEnd);
	if (nShake)
	{
		ptSeed = (D2SEED *)&UnitGetPlayer()->tSeed;
		sgnShakeOffsetX = WALL2_DRAW(ptSeed, nShake + nShake) - nShake;
		sgnShakeOffsetY = WALL2_DRAW(ptSeed, nShake + nShake) - nShake;
		*pnX += sgnShakeOffsetX;
		*pnY += sgnShakeOffsetY;
	}
	ViewUpdateShakeSound(nShake);
}

static void __fastcall ViewUpdateShakeSound(int nShake)
{
	int nLoud;
	int nNow;
	int nNext;
	int nAbove;

	int nCalc = nShake * 255 / 20;
	if (nCalc > 0)
		nAbove = nCalc;
	else
		nAbove = 0;
	nLoud = nAbove >= 255 ? 255 : nAbove;
	if (nLoud && !sgdwShakeSound)
	{
		sgdwShakeSound = SoundInstCreateOrReuse(439, NULL, 0, 0, 0);
		if (!sgdwShakeSound)
			return;
		SoundInstSetVolume(sgdwShakeSound, 0);
	}
	if (!sgdwShakeSound)
		return;
	nNow = SoundInstGetVolume(sgdwShakeSound);
	if (nLoud == nNow)
		return;
	if (nLoud > nNow)
	{
		nNext = nNow + 6;
		if (nLoud < nNext)
			nNext = nLoud;
	}
	else
	{
		nNext = nNow - 6;
		if (nLoud > nNext)
			nNext = nLoud;
	}
	if (nNext)
	{
		SoundInstSetVolume(sgdwShakeSound, (DWORD)nNext);
		return;
	}
	SoundInstStopByHandle(sgdwShakeSound);
	sgdwShakeSound = 0;
}

void __fastcall ViewStartShake(int nShake, DWORD dwRise, DWORD dwLast, DWORD dwEnd)
{
	if (!dwLast)
		return;
	sgdwShakeStartTick = GetTickCount();
	sgdwShakeRise = dwRise;
	sgdwShakeLast = dwLast;
	sgdwShakeEnd = dwEnd;
	sgnShakeAmplitude = nShake;
}

BOOL __fastcall ViewGetShake(int *pnX, int *pnY)
{
	if (!sgnShakeAmplitude)
		return FALSE;
	*pnX = sgnShakeOffsetX;
	*pnY = sgnShakeOffsetY;
	return TRUE;
}

void __fastcall ViewEndShake(void)
{
	sgnShakeAmplitude = 0;
	sgnShakeOffsetX = 0;
	sgnShakeOffsetY = 0;
}
