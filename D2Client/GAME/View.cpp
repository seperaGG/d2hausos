#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\View.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

int sganNightStarPosY[256];
int sganNightStarPosX[256];
static DWORD sgdwTremorEndTick;
static DWORD sgdwShakeRiseTime;
int sgnShakeOffsetY;
DWORD sgdwScreenShakeSound;
DWORD sgdwScaleMode;
int sganCloudX[10];
BYTE sgaabDrawLight[49][256];
DWORD sgdwScreenShakeStart;
D2SEED sgtViewCloudSeed = {0};
int sganViewCloudY[10] = {0};
DWORD sgdwStarMoveTick = 0;
D2SEED sgtViewSeed = {0};
BYTE sgabViewStarGrey[256] = {0};
static DWORD sgdwShakeLast = 0;
int sganViewStarSpeed[256] = {0};
int sganViewCloudSpeed[10] = {0};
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
HCELFILE sghViewSummit = 0;
HCELFILE sghViewCloud = 0;
BOOL sgfStarsMade = 0;
BYTE sgbCloudsMade = 0;
int sgnViewSummitScroll = 0;
BYTE sgbSummitStartSet = 0;
BOOL sgfDrawLightMap = 0;
D2SEED *sgptViewSeed = &sgtViewSeed;
D2SEED *sgptViewCloudSeed = &sgtViewCloudSeed;

void __fastcall ViewMakeStar(int nStar, BOOL fRight);
void __fastcall ViewDrawSummit(UNIT *ptPlayer);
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

#line 202
	D2ASSERT(!sgpGouraudTblX);
#line 203
	D2ASSERT(!sgpGouraudTblY);
#line 204
	D2ASSERT(!sgpGouraudTblXVal);
#line 205
	D2ASSERT(!gpSubtileGouraudTbl);
#line 206
	D2ASSERT(!gpTileGouraudTbl);
	D2WinPaletteCopyPL2Tables(sgaabDrawLight);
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
				*ppbEntry++ = sgaabDrawLight[bLight];
				nValue += nStep;
			}
			*ppbEntry++ = sgaabDrawLight[bLight];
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
				*ppbEntry++ = sgaabDrawLight[bLight];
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

static void ViewFreeSummit(void)
{
	if (sghViewSummit)
	{
		ArchiveFreeCel(sghViewSummit);
		sghViewSummit = NULL;
	}
	if (sghViewCloud)
	{
		ArchiveFreeCel(sghViewCloud);
		sghViewCloud = NULL;
	}
}

void __fastcall ViewFreeGouraudTables(void)
{
	if (!sgpGouraudTblX)
		return;
#line 251
	D2ASSERT(sgpGouraudTblY);
#line 252
	D2ASSERT(sgpGouraudTblXVal);
#line 253
	D2ASSERT(gpSubtileGouraudTbl);
#line 254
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
	sgdwScreenShakeSound = 0;
	ViewFreeSummit();
}

DWORD __fastcall ViewCreate(void)
{
	CLIENTVIEW *hView;

#line 281
	D2ASSERT(sgpGouraudTblX);
#line 282
	D2ASSERT(sgpGouraudTblY);
#line 283
	D2ASSERT(sgpGouraudTblXVal);
#line 285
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
#line 321
	D2FREE2(hView);
}

void __fastcall ViewSetChanged(DWORD hView)
{
	((CLIENTVIEW *)hView)->dwFlags |= 1;
}

void __fastcall ViewSetRect(DWORD hView, int nLeft, int nTop, int nRight, int nBottom)
{
	BOOL fPerspective;

#line 350
	D2ASSERT(hView);
	SetRect(&((CLIENTVIEW *)hView)->tRect, nLeft, nTop, nRight, nBottom);
	fPerspective = D2GfxGetPerspective();
	SetRect(&((CLIENTVIEW *)hView)->tRect2New, -80, -80, gnScreenWidth + 80, gnScreenHeight - 47);
	if (fPerspective)
	{
		((CLIENTVIEW *)hView)->tRect2New.top -= 30;
		((CLIENTVIEW *)hView)->tRect2New.left -= 45;
		((CLIENTVIEW *)hView)->tRect2New.right += 30;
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
#line 466
	D2ASSERT(hView);
#line 467
	D2ASSERT(plGameX);
#line 468
	D2ASSERT(plGameY);
	EnvComputeTileBoundsPair(((CLIENTVIEW *)hView)->nX + nX, ((CLIENTVIEW *)hView)->nY + nY, plGameX, plGameY);
}

void __fastcall ViewUpdate(DWORD hView, DWORD dwArg)
{
#line 473
	D2ASSERT(hView);
	if (!((CLIENTVIEW *)hView)->tRect.right && !((CLIENTVIEW *)hView)->tRect.bottom)
		return;
	if (ScrollGetSplit() != 3)
		Wall2BuildCells((CLIENTVIEW *)hView, dwArg);
	((CLIENTVIEW *)hView)->dwFlags &= ~1u;
}

static void ViewMoveStars(void)
{
	DWORD dwTick;
	int i;

	dwTick = GetTickCount();
	if (dwTick - sgdwStarMoveTick > 40)
	{
		for (i = 0; i < 256; i++)
		{
			sganNightStarPosX[i] += sganViewStarSpeed[i];
			if (sganNightStarPosX[i] < 0)
				ViewMakeStar(i, TRUE);
		}
		sgdwStarMoveTick = dwTick;
	}
}

static void ViewDrawStars(void)
{
	DWORD dwTick;
	int nRed, nGreen, nBlue;
	int nGrey;
	int i;

	if (!sgfStarsMade)
	{
		SeedInit(sgptViewSeed);
		SeedSet(sgptViewSeed, SeedInvent(sgdwScreenShakeStart));
		for (i = 0; i < 8; i++)
		{
			nGrey = i * 128 / 7 + 128;
			nRed = (int)(D2CommonSeedNext(sgptViewSeed) & 63) + nGrey - 32;
			if (nRed > 255)
				nRed = 255;
			nGreen = (int)(D2CommonSeedNext(sgptViewSeed) & 63) + nGrey - 32;
			if (nGreen > 255)
				nGreen = 255;
			nBlue = (int)(D2CommonSeedNext(sgptViewSeed) & 63) + nGrey - 32;
			if (nBlue > 255)
				nBlue = 255;
			sgabViewGrey[i] = (BYTE)D2WinPaletteGetColor(nRed, nGreen, nBlue);
		}
		for (i = 0; i < 256; i++)
			ViewMakeStar(i, FALSE);
		sgfStarsMade = TRUE;
	}
	for (i = 0; i < 256; i++)
		D2GfxScaleDrawLine(sganNightStarPosX[i], sganNightStarPosY[i], sganNightStarPosX[i], sganNightStarPosY[i], sgabViewStarGrey[i], 255);
	ViewMoveStars();
}

void __fastcall ViewDrawWorld(DWORD dwView)
{
	CLIENTVIEW *hView = (CLIENTVIEW *)dwView;
	UNIT *ptUnit;
	UNIT *ptPlayer;
	DWORD hRoom;
	DWORD dwFrame;
	DWORD dwTick;
	int nRed, nGreen, nBlue;
	int nGrey;
	int nX, nY;
	int i;

	if (!hView->tRect.right && !hView->tRect.bottom)
		return;
	D2GfxScaleApply();
	sgdwScaleMode = D2GfxScaleGet();
	if (D2GfxGetPerspective())
	{
		ptUnit = UnitGetPlayer();
		nX = (int)UnitGetXFixed(ptUnit);
		nY = (int)UnitGetYFixed(ptUnit);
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
	ptPlayer = UnitGetPlayer();
	hRoom = UnitGetPathRoom(ptPlayer);
	if (D2CommonDungeonRoomGetLevelId(hRoom) == 74)
		ViewDrawStars();
	if (D2CommonDungeonRoomGetLevelId(hRoom) == 120)
	{
		ViewDrawSummit(ptPlayer);
	}
	else
	{
		ViewFreeSummit();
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

void __fastcall ViewMakeStar(int nStar, BOOL fRight)
{
	if (fRight)
		sganNightStarPosX[nStar] = (int)(D2CommonSeedNext(sgptViewSeed) & 7) + gnViewWidth - 1;
	else
		sganNightStarPosX[nStar] = (int)SeedRand(sgptViewSeed, gnViewWidth);
	sganNightStarPosY[nStar] = (int)SeedRand(sgptViewSeed, gnVisibleHeight);
	sganViewStarSpeed[nStar] = -1 - (int)SeedRand(sgptViewSeed, 5);
	sgabViewStarGrey[nStar] = sgabViewGrey[SeedRand(sgptViewSeed, 8) & 255];
}

void __fastcall ViewDrawSummit(UNIT *ptPlayer)
{
	static int nStartX = (int)UnitGetScreenX(ptPlayer);
	D2CELCONTEXT tCel;
	char szFile[260];
	int nPixel, nTile, nX;
	int i;

	if (!sgbSummitStartSet)
	{
		sgbSummitStartSet = TRUE;
		nStartX = 10063;
	}
	sgnViewSummitScroll = (int)UnitGetScreenX(ptPlayer) - nStartX;
	nPixel = sgnViewSummitScroll / 8;
	nX = nPixel % 256;
	nTile = nPixel / 256 % 4;
	while (nTile < 0)
		nTile += 4;
	nTile %= 4;
	nX = -nX;
	if (!sghViewSummit)
	{
		strcpy(szFile, "data\\global\\ui\\summit01");
		sghViewSummit = ArchiveLoadCel(szFile, 0);
	}
	if (!sghViewCloud)
	{
		strcpy(szFile, "data\\global\\ui\\cloud01");
		sghViewCloud = ArchiveLoadCel(szFile, 0);
	}
	memset(&tCel, 0, sizeof(tCel));
	if (sghViewSummit)
	{
		tCel.hCelFile = sghViewSummit;
		tCel.dwFrame = nTile;
		D2GfxScaleDrawCel(&tCel, nX, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 1) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 256, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 2) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 512, 256, -1, 5, 0);
		tCel.dwFrame = (nTile + 3) % 4;
		D2GfxScaleDrawCel(&tCel, nX + 768, 256, -1, 5, 0);
		if (nX > 0)
		{
			tCel.dwFrame = (nTile + 3) % 4;
			D2GfxScaleDrawCel(&tCel, nX - 256, 256, -1, 5, 0);
		}
		tCel.dwFrame = nTile + 4;
		D2GfxScaleDrawCel(&tCel, nX, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 1) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 256, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 2) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 512, 512, -1, 5, 0);
		tCel.dwFrame = (nTile + 3) % 4 + 4;
		D2GfxScaleDrawCel(&tCel, nX + 768, 512, -1, 5, 0);
		if (nX > 0)
		{
			tCel.dwFrame = (nTile + 3) % 4 + 4;
			D2GfxScaleDrawCel(&tCel, nX - 256, 512, -1, 5, 0);
		}
		if (D2GfxGetResolution() == 2)
		{
			tCel.dwFrame = nTile + 8;
			D2GfxScaleDrawCel(&tCel, nX, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 1) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 256, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 2) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 512, 768, -1, 5, 0);
			tCel.dwFrame = (nTile + 3) % 4 + 8;
			D2GfxScaleDrawCel(&tCel, nX + 768, 768, -1, 5, 0);
			if (nX > 0)
			{
				tCel.dwFrame = (nTile + 3) % 4 + 8;
				D2GfxScaleDrawCel(&tCel, nX - 256, 768, -1, 5, 0);
			}
		}
	}
	if (sghViewCloud)
	{
		if (!sgbCloudsMade)
		{
			SeedInit(sgptViewCloudSeed);
			SeedSet(sgptViewCloudSeed, SeedInvent(GetTickCount()));
			for (i = 0; i < 10; i++)
			{
				sganCloudX[i] = (int)SeedRand(sgptViewCloudSeed, gnViewWidth * 16);
				sganViewCloudY[i] = (int)SeedRand(sgptViewCloudSeed, 250);
				sganViewCloudSpeed[i] = (int)SeedRand(sgptViewCloudSeed, 16) + 8;
			}
			sgbCloudsMade = TRUE;
		}
		for (i = 0; i < 10; i++)
		{
			sganCloudX[i] += sganViewCloudSpeed[i];
			if (sganCloudX[i] > (gnViewWidth + 368) * 16)
			{
				sganCloudX[i] = -5888;
				sganViewCloudY[i] = (int)SeedRand(sgptViewCloudSeed, 300);
			}
		}
		for (i = 0; i < 10; i++)
		{
			tCel.hCelFile = sghViewCloud;
			nX = sganCloudX[i] / 16;
			tCel.dwFrame = 0;
			D2GfxScaleDrawCel(&tCel, nX, sganViewCloudY[i], 3722304989, 3, 0);
			tCel.dwFrame = 1;
			D2GfxScaleDrawCel(&tCel, nX + 256, sganViewCloudY[i], 3722304989, 3, 0);
		}
	}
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
	dwStart = sgdwScreenShakeStart;
	dwRise = sgdwShakeRiseTime;
	dwLast = sgdwShakeLast;
	dwEnd = sgdwTremorEndTick;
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
	if (nLoud && !sgdwScreenShakeSound)
	{
		sgdwScreenShakeSound = SoundInstCreateOrReuse(452, NULL, 0, 0, 0);
		if (!sgdwScreenShakeSound)
			return;
		SoundInstSetVolume(sgdwScreenShakeSound, 0);
	}
	if (!sgdwScreenShakeSound)
		return;
	nNow = SoundInstGetVolume(sgdwScreenShakeSound);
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
		SoundInstSetVolume(sgdwScreenShakeSound, (DWORD)nNext);
		return;
	}
	SoundInstStopByHandle(sgdwScreenShakeSound);
	sgdwScreenShakeSound = 0;
}

void __fastcall ViewStartShake(int nShake, DWORD dwRise, DWORD dwLast, DWORD dwEnd)
{
	if (!dwLast)
		return;
	sgdwScreenShakeStart = GetTickCount();
	sgdwShakeRiseTime = dwRise;
	sgdwShakeLast = dwLast;
	sgdwTremorEndTick = dwEnd;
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
