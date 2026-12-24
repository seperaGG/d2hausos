#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Draw\\dLightMap.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static char sgszRegistrationBlock[128] = "REGISTRATION_BLOCK";
BOOL sgfLightMapColors = 1;
int sgnLightStepY = 0;
int sgaanLightWays[64][64] = { 0 };
DWORD sgdwLightMap1012358c = 0;
int sgnLightMapX = 0;
int sgnLightMapY = 0;
int sgnLightMapEndX = 0;
int sgnLightMapEndY = 0;
int sgnLightStepX = 0;
int sgaanLightShades[64][64] = { 0 };
int sganReciprocals[256] = { 0 };
int sgnLightSlope = 0;
LIGHTCELL sgaatLightMap[48][48] = { 0 };
DWORD sgdwLightDirection = 0;
LIGHT *sgptLights = NULL;
DWORD sgdw1012c1b8 = 0;
DWORD sgdw1012c1bc = 0;
DWORD sgdw1012c1c0 = 0;
void __fastcall DLightMapToggleColors(void);
int __fastcall DLightMapGetTableCenter(void);
static void __fastcall DLightMapFillRoomLight(BOOL fClear);
static void __fastcall DLightMapSpreadOpen(LIGHT *ptLight);
static void __fastcall DLightMapAddToCell(int nX, int nY, int nLight, BYTE bRed, BYTE bGreen, BYTE bBlue);
static void __fastcall DLightMapSpreadShadowed(LIGHT *ptLight);
static void __fastcall DLightMapSetDirection(int nX, int nY, LIGHT *ptLight);
static void __fastcall DLightMapSpreadShade(int nCol, int nRow);
static void __fastcall DLightMapFillStaticMap(LIGHT *ptLight);
static void __fastcall DLightMapSpreadStatic(LIGHT *ptLight);
void __fastcall DLightMapInvalidateForRoom(DWORD hRoom);

#define LIGHT_TYPE_STATIC	2

#define LIGHT_MAX_RADIUS	18

#define LIGHT_WAYS		((int *)sgaanLightWays)
#define LIGHT_SHADES	((int *)sgaanLightShades)

static inline UNIT *DLightMapUnit(LIGHT *ptLight)
{
	if (ptLight->eUnitType == 6)
		return NULL;
	if (ptLight->fClientId)
		return UnitGetFromClientId(ptLight->dwUnitId, ptLight->eUnitType);
	return UnitGetFromId(ptLight->dwUnitId, ptLight->eUnitType);
}

void __fastcall DLightMapToggleColors(void)
{
	sgfLightMapColors = !sgfLightMapColors;
}

LIGHT * __fastcall DLightMapCreateLight(UNIT *ptUnit, int nType, int nRadius, BYTE bIntensity, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
	LIGHT *ptLight;

	if (!(nRadius <= 0))
	{
		if (nRadius >= LIGHT_MAX_RADIUS)
			nRadius = LIGHT_MAX_RADIUS;
		sgdw1012c1b8++;
#line 158
		ptLight = (LIGHT *)D2ALLOC2(sizeof(LIGHT));
		ptLight->eUnitType = ptUnit->eType;
		ptLight->dwUnitId = ptUnit->dwId;
		if (ptUnit->dwFlags0 & CUNITFLAG_CLIENTID)
			ptLight->fClientId = 1;
		else
			ptLight->fClientId = 0;
		ptLight->nX = (int)((UnitGetXFixed(ptUnit) >> 13) + 4);
		ptLight->nY = (int)((UnitGetYFixed(ptUnit) >> 13) + 4);
		ptLight->nRadius = nRadius * 8;
		ptLight->nTargetRadius = nRadius * 8;
		ptLight->nType = nType;
		ptLight->dwEnded = 0;
		ptLight->bIntensity = bIntensity;
		ptLight->bRed = bRed;
		ptLight->bGreen = bGreen;
		ptLight->bBlue = bBlue;
		ptLight->ptNext = sgptLights;
		ptLight->fStaticValid = 0;
#line 181
		ptLight->pnStaticMap = nType == LIGHT_TYPE_STATIC ? (int *)D2ALLOC2(((2 * nRadius + 1) * (2 * nRadius + 1)) << 2) : NULL;
		sgptLights = ptLight;
		return ptLight; }
	return NULL;
}

void __fastcall DLightMapSetRadius(LIGHT *ptLight, int nRadius)
{
#line 201
	D2ASSERTMSG(nRadius > 0, "Tried to set a light's radius to less than zero");
	if (nRadius >= LIGHT_MAX_RADIUS)
		nRadius = LIGHT_MAX_RADIUS;
#line 205
	D2ASSERT(ptLight);
	ptLight->nTargetRadius = nRadius * 8;
}

void __fastcall DLightMapSetRadiusNow(LIGHT *ptLight, int nRadius)
{
#line 214
	D2ASSERTMSG(nRadius >= 0, "Tried to set a light's radius to less than zero");
	if (nRadius >= LIGHT_MAX_RADIUS)
		nRadius = LIGHT_MAX_RADIUS;
#line 218
	D2ASSERT(ptLight);
	if (nRadius >= LIGHT_MAX_RADIUS)
		nRadius = LIGHT_MAX_RADIUS;
	ptLight->nRadius = nRadius * 8;
	ptLight->nTargetRadius = nRadius * 8;
	if (ptLight->nType == LIGHT_TYPE_STATIC)
	{
		ptLight->fStaticValid = 0;
		if (ptLight->pnStaticMap)
		{
#line 227
			D2FREE2(ptLight->pnStaticMap);
		}
		ptLight->pnStaticMap = NULL;
	}
}

int __fastcall DLightMapGetRadius(LIGHT *ptLight)
{
#line 238
	D2ASSERT(ptLight);
	return ptLight->nRadius >> 3;
}

int __fastcall DLightMapGetTableCenter(void)
{
	return 32;
}

void __fastcall DLightMapSetColor(LIGHT *ptLight, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
#line 256
	D2ASSERT(ptLight);
	ptLight->bRed = bRed;
	ptLight->bGreen = bGreen;
	ptLight->bBlue = bBlue;
}

void __fastcall DLightMapDestroyLight(LIGHT *ptLight)
{
	LIGHT *ptCurr;
	LIGHT *ptPrev;

	if (!ptLight)
		return;
	ptPrev = NULL;
	for (ptCurr = sgptLights; ptCurr; ptCurr = ptCurr->ptNext)
	{
		if (ptCurr == ptLight)
			break;
		ptPrev = ptCurr;
	}
#line 275
	D2ASSERT(ptCurr);
	if (ptPrev)
		ptPrev->ptNext = ptCurr->ptNext;
	else
		sgptLights = ptCurr->ptNext;
	if (ptLight->pnStaticMap)
	{
#line 282
		D2FREE2(ptLight->pnStaticMap);
	}
#line 284
	D2FREE2(ptLight);
	sgdw1012c1bc++;
}

void __fastcall DLightMapEndLight(LIGHT *ptLight)
{
#line 294
	D2ASSERT(ptLight);
	ptLight->dwEnded = 1;
	ptLight->nTargetRadius = 0;
#line 297
	D2ASSERT(ptLight->nType != LIGHT_TYPE_STATIC);
}

void __fastcall DLightMapGetRoomColor(DWORD hRoom, DWORD *pdwLight, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue, BOOL fQuestFx)
{
	BYTE bRed, bGreen, bBlue;
	BYTE bLight;
	DWORD dwLight;

	bRed = 0;
	bGreen = 0;
	bBlue = 0;
	if (fQuestFx)
		dwLight = (DWORD)QuestsFXGetRoomLight(hRoom, &bRed, &bGreen, &bBlue);
	if (!bRed && !bGreen && !bBlue)
	{
		DungeonRoomGetLight(hRoom, &bLight, &bRed, &bGreen, &bBlue);
		dwLight = bLight;
		if (!bRed && !bGreen && !bBlue)
		{
			EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
			dwLight = EnvGetIntensity(ghAct);
		}
	}
	*pdwLight = dwLight;
	*pbRed = bRed;
	*pbGreen = bGreen;
	*pbBlue = bBlue;
}

void __fastcall DLightMapClear(void)
{
	DLightMapFillRoomLight(TRUE);
}

DWORD DLightMapRoom(DWORD hRoom)
{
	BYTE bRed, bGreen, bBlue;
	BYTE bLight;
	DWORD dwLight;

	bRed = 0;
	bGreen = 0;
	bBlue = 0;
	dwLight = (DWORD)QuestsFXGetRoomLight(hRoom, &bRed, &bGreen, &bBlue);
	if (!bRed && !bGreen && !bBlue)
	{
		DungeonRoomGetLight(hRoom, &bLight, &bRed, &bGreen, &bBlue);
		dwLight = bLight;
		if (!bRed && !bGreen && !bBlue)
		{
			EnvGetColor(ghAct, &bRed, &bGreen, &bBlue);
			dwLight = EnvGetIntensity(ghAct);
		}
	}
	return ((((DWORD)bBlue << 8 | bGreen) << 8 | bRed) << 8) | dwLight;
}

static inline void DLightMapFillRect(int nLeft, int nTop, int nRight, DWORD dwLight, int nBottom)
{
	LIGHTCELL *ptCell;
	int nX, nY;

	for (nY = nTop; nY <= nBottom; nY++)
	{
		ptCell = &sgaatLightMap[nY][nLeft];
		for (nX = nLeft; nX <= nRight; nX++)
		{
			ptCell->dwBlocked = 0;
			ptCell->bLight = (BYTE)dwLight;
			ptCell->bRed = (BYTE)(dwLight >> 8);
			ptCell->bGreen = (BYTE)(dwLight >> 16);
			ptCell->bBlue = (BYTE)(dwLight >> 24);
			ptCell++;
		}
	}
}

static void __fastcall DLightMapFillRoomLight(BOOL fClear)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	DWORD *phNear;
	int nNear;
	DWORD dwLight;
	GAMERECT atCoords[2];
	int nLeft, nRight, nTop, nBottom;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || !(hRoom = UnitGetPathRoom(ptPlayer)) || fClear)
	{
		DLightMapFillRect(0, 0, 47, 0, 47);
		return;
	}
	D2CommonDungeonRoomGetNear(hRoom, &phNear, &nNear);
	DLightMapFillRect(0, 0, 47, DLightMapRoom(hRoom), 47);
	for (i = 0; i < nNear; i++)
	{
		if (phNear[i] == hRoom)
			continue;
		dwLight = DLightMapRoom(phNear[i]);
		D2CommonDungeonRoomCopyRects(phNear[i], atCoords);
		nLeft = atCoords[0].nX - sgnLightMapX;
		nRight = atCoords[0].nWidth + nLeft;
		if (nLeft > 48 || nRight < 0)
			continue;
		nTop = atCoords[0].nY - sgnLightMapY;
		nBottom = atCoords[0].nHeight + nTop;
		if (nTop > 48 || nBottom < 0)
			continue;
		if (nLeft < 0)
			nLeft = 0;
		if (nRight >= 48)
			nRight = 47;
		if (nTop < 0)
			nTop = 0;
		if (nBottom >= 48)
			nBottom = 47;
		DLightMapFillRect(nLeft, nTop, nRight, dwLight, nBottom);
	}
}

void __fastcall DLightMapInit(void)
{
	int i;

	DungeonActSetRoomMadeCallback(ghAct, DLightMapInvalidateForRoom);
	sganReciprocals[0] = 0;
	for (i = 1; i < 256; i++)
		sganReciprocals[i] = 65536 / i;
}

static inline void DLightMapUpdateLight(LIGHT *ptLight);
static inline void DLightMapSetWindow(void);

void __fastcall DLightMapUpdate(void)
{
	LIGHT *ptLight;
	LIGHT *ptNext;

	DLightMapSetWindow();
	sgdw1012c1c0 = 0;
	for (ptLight = sgptLights; ptLight; ptLight = ptNext)
	{
		sgdw1012c1c0++;
		ptNext = ptLight->ptNext;
		DLightMapUpdateLight(ptLight);
	}
}

#define LIGHT_AT(ptLight, nX, nDY, nScale) \
	((((ptLight)->nRadius - DLightMapCalcLength((ptLight)->nX - (nX), (nDY))) * (nScale)) \
	>> 16)

#define LIGHT_ABS(n)	((n) < 0 ? -(n) : (n))

static void __fastcall DLightMapSpreadOpen(LIGHT *ptLight)
{
	int nR07;
	int nLeft, nTop;
	int nCount;
	int nScale;
	int nLight;
	int nLen;
	int nDX, nDY;
	int i, j, nX, nY;

	if (ptLight->nRadius <= 0 || ptLight->nRadius >= 256)
		return;
	nLeft = ptLight->nX - (ptLight->nX & 7) - ptLight->nRadius;
	nTop = ptLight->nY - (ptLight->nY & 7) - ptLight->nRadius;
	nCount = (ptLight->nRadius + ptLight->nRadius) >> 3;
	if ((nLeft >> 3) > sgnLightMapEndX || (nLeft >> 3) + nCount + 1 < sgnLightMapX)
		return;
	if ((nTop >> 3) > sgnLightMapEndY || (nTop >> 3) + nCount + 1 < sgnLightMapY)
		return;
	nScale = ((int)ptLight->bIntensity << 16) / ptLight->nRadius;
	if (nCount >= 0)
	{
		nY = nTop;
		j = nCount + 1;
		do
		{
			nR07 = ptLight->nY - nY; nDY = LIGHT_ABS(nR07);
			nX = nLeft;
			i = nCount + 1;
			do
			{
				nR07 = ptLight->nX - nX; nDX = LIGHT_ABS(nR07);
				nLen = DLightMapCalcLength(nDX, nDY);
				nLight = (ptLight->nRadius - nLen) * nScale >> 16;
				if (nLight > 0)
					DLightMapAddToCell(nX, nY, nLight, ptLight->bRed, ptLight->bGreen, ptLight->bBlue);
				nX += 8;
			} while (--i);
			nY += 8;
		} while (--j);
	}
}

static void __fastcall DLightMapAddToCell(int nX, int nY, int nLight, BYTE bRed, BYTE bGreen, BYTE bBlue)
{
	LIGHTCELL *ptCell;
	int nWas;
	int nSum;
	int nOver;
	DWORD dwRed, dwGreen, dwBlue;

	nX = (nX >> 3) - sgnLightMapX;
	if (nX < 0 || nX >= 48)
		return;
	nY = (nY >> 3) - sgnLightMapY;
	if (nY < 0 || nY >= 48)
		return;
	ptCell = &sgaatLightMap[nY][nX];
	nWas = ptCell->bLight;
	nSum = nWas + nLight < 255 ? nWas + nLight : 255;

	if (sgfLightMapColors)
	{
		nOver = sganReciprocals[nSum];
		dwRed = (DWORD)((ptCell->bRed * nWas + bRed * nLight) * nOver) >> 16;
		if ((int)dwRed > 255)
			dwRed = 255;
		dwGreen = (DWORD)((ptCell->bGreen * nWas + bGreen * nLight) * nOver) >> 16;
		if ((int)dwGreen > 255)
			dwGreen = 255;
		dwBlue = (DWORD)((ptCell->bBlue * nWas + bBlue * nLight) * nOver) >> 16;
		if ((int)dwBlue > 255)
			dwBlue = 255;
		ptCell->bLight = (BYTE)nSum;
		ptCell->bRed = (BYTE)dwRed;
		ptCell->bGreen = (BYTE)dwGreen;
		ptCell->bBlue = (BYTE)dwBlue;
		return;
	}
	ptCell->bLight = (BYTE)nSum;
	ptCell->bRed = 0;
	ptCell->bGreen = 0;
	ptCell->bBlue = 0;
}

static inline void DLightMapRings(LIGHT *ptLight, int nCX, int nCY, int nRadius)
{
	int nRing;
	int nHi;
	int nTopX, nTopY, nBotX, nBotY;
	int i;

	for (nRing = 2; nRing <= nRadius; nRing++)
	{
		nHi = 32 + nRing;
		nTopX = nCX * 8 + 4 + nRing * 8;
		nTopY = nCY * 8 + 4 + nRing * 8;
		nBotX = nCX * 8 + 4 - nRing * 8;
		nBotY = nCY * 8 + 4 - nRing * 8;
		for (i = 0; i <= nRing; i++)
		{
			DLightMapSetDirection(nCX * 8 + 4 - i * 8, nBotY, ptLight);
			DLightMapSpreadShade(32 - i, 32 - nRing);
			DLightMapSetDirection(nCX * 8 + 4 + i * 8, nBotY, ptLight);
			DLightMapSpreadShade(32 + i, 32 - nRing);
			DLightMapSetDirection(nCX * 8 + 4 - i * 8, nTopY, ptLight);
			DLightMapSpreadShade(32 - i, nHi);
			DLightMapSetDirection(nCX * 8 + 4 + i * 8, nTopY, ptLight);
			DLightMapSpreadShade(32 + i, nHi);
			DLightMapSetDirection(nTopX, nCY * 8 + 4 - i * 8, ptLight);
			DLightMapSpreadShade(nHi, 32 - i);
			DLightMapSetDirection(nTopX, nCY * 8 + 4 + i * 8, ptLight);
			DLightMapSpreadShade(nHi, 32 + i);
			DLightMapSetDirection(nBotX, nCY * 8 + 4 - i * 8, ptLight);
			DLightMapSpreadShade(32 - nRing, 32 - i);
			DLightMapSetDirection(nBotX, nCY * 8 + 4 + i * 8, ptLight);
			DLightMapSpreadShade(32 - nRing, 32 + i);
		}
	}
}

static inline BYTE DLightMapIsBlocked(int nX, int nY)
{
	nX = (nX >> 3) - sgnLightMapX;
	if (nX < 0)
		return 1;
	if (nX >= 48)
		return 1;
	nY = (nY >> 3) - sgnLightMapY;
	if (nY < 0)
		return 1;
	if (nY >= 48)
		return 1;
	return (BYTE)sgaatLightMap[nY][nX].dwBlocked;
}

static inline void DLightMapFillWays(LIGHT *ptLight)
{
	int nLeft, nTop;
	int nFirst;
	int nCount;
	int i, j, nX, nY;

	nLeft = ptLight->nX - (ptLight->nX & 7) - ptLight->nRadius;
	nTop = ptLight->nY - (ptLight->nY & 7) - ptLight->nRadius;
	nFirst = 32 - (ptLight->nRadius >> 3);
	nCount = (ptLight->nRadius + ptLight->nRadius) >> 3;
	for (j = 0; j <= nCount; j++)
	{
		nY = nTop + j * 8;
		nX = nLeft;
		for (i = 0; i <= nCount; i++, nX += 8)
			sgaanLightWays[nFirst + j][nFirst + i] = DLightMapIsBlocked(nX, nY) << 4;
	}
}

static inline DWORD DLightMapApproxLength(int nX, int nY)
{
	int nAbsX, nAbsY;

	nAbsX = abs(nX);
	nAbsY = abs(nY);
	if (nAbsX >= nAbsY)
		return (DWORD)(nAbsX * 983 + nAbsY * 407) >> 10;
	return (DWORD)(nAbsY * 983 + nAbsX * 407) >> 10;
}

static void __fastcall DLightMapSpreadShadowed(LIGHT *ptLight)
{
	int nLeft, nTop;
	int nCount;
	int nRadius;
	int nFirst;
	int nScale;
	int nShade;
	int nLight;
	int nDiff;
	int nDX, nDY;
	int nCX, nCY;
	int nRow;
	int i, j, nX, nY;

	if (ptLight->nRadius <= 0 || ptLight->nRadius >= 256)
		return;
	nLeft = ptLight->nX - (ptLight->nX & 7) - ptLight->nRadius;
	nTop = ptLight->nY - (ptLight->nY & 7) - ptLight->nRadius;
	nCount = (ptLight->nRadius + ptLight->nRadius) >> 3;
	if ((nLeft >> 3) > sgnLightMapEndX || (nLeft >> 3) + nCount + 1 < sgnLightMapX)
		return;
	nRow = nTop >> 3;
	if (nRow > sgnLightMapEndY || nRow + nCount + 1 < sgnLightMapY)
		return;
	memset(LIGHT_SHADES, 0, (1024) * sizeof(LIGHT_SHADES[0]));
	nRadius = ptLight->nRadius >> 3;
	nCX = ptLight->nX >> 3;
	nCY = ptLight->nY >> 3;
	DLightMapFillWays(ptLight);
	DLightMapRings(ptLight, nCX, nCY, nRadius);
	nScale = ((int)ptLight->bIntensity << 16) / ptLight->nRadius;
	nFirst = 32 - (ptLight->nRadius >> 3);
	if (nCount >= 0)
	{
		for (j = 0; j <= nCount; j++)
		{
			nY = nTop + j * 8;
			nDiff = ptLight->nY - nY;
			nDY = LIGHT_ABS(nDiff);
			for (i = 0; i <= nCount; i++)
			{
				nX = nLeft + i * 8;
				nShade = sgaanLightShades[nFirst + j][nFirst + i];
				if (nShade < 16)
				{
					nDiff = ptLight->nX - nX;
					nDX = LIGHT_ABS(nDiff);
					nLight = (int)(ptLight->nRadius - DLightMapApproxLength(nDX, nDY)) * nScale >> 16;
					nLight = nLight * (8 - (nShade >> 1)) >> 3;
					if (nLight > 0)
						DLightMapAddToCell(nX, nY, nLight, ptLight->bRed, ptLight->bGreen, ptLight->bBlue);
				}
			}
		}
	}
}

static void __fastcall DLightMapSetDirection(int nX, int nY, LIGHT *ptLight)
{
	int nDX, nDY;

	nDX = ptLight->nX - nX;
	nDY = ptLight->nY - nY;
	if (!nDX && !nDY)
	{
		sgdwLightDirection = 0;
		return;
	}
	if (nDX < 0)
	{
		sgnLightStepX = -1;
		nDX = -nDX;
	}
	else
		sgnLightStepX = 1;
	if (nDY < 0)
	{
		sgnLightStepY = -1;
		nDY = -nDY;
	}
	else
		sgnLightStepY = 1;
	if (!nDX)
	{
		sgdwLightDirection = 4;
		return;
	}
	if (!nDY)
	{
		sgdwLightDirection = 1;
		return;
	}
	if (nDX >= nDY)
	{
		sgdwLightDirection = 2;
		sgnLightSlope = (nDY << 8) / nDX;
	}
	else
	{
		sgdwLightDirection = 3;
		sgnLightSlope = (nDX << 8) / nDY;
	}
}

static void __fastcall DLightMapSpreadShade(int nCol, int nRow)
{
	int nNear, nFar;

	switch (sgdwLightDirection)
	{
	case 0:
		return;
	case 2:
		nNear = LIGHT_WAYS[(nRow << 6) + sgnLightStepX + nCol];
		if (!nNear)
			nNear = LIGHT_SHADES[(nRow << 6) + sgnLightStepX + nCol];
		nFar = LIGHT_WAYS[((sgnLightStepY + nRow) << 6) + sgnLightStepX + nCol];
		if (!nFar)
			nFar = LIGHT_SHADES[((sgnLightStepY + nRow) << 6) + sgnLightStepX + nCol];
		LIGHT_SHADES[(nRow << 6) + nCol] = ((256 - sgnLightSlope) * nNear + sgnLightSlope * nFar) >> 8;
		break;
	case 3:
		nNear = LIGHT_WAYS[((sgnLightStepY + nRow) << 6) + nCol];
		if (!nNear)
			nNear = LIGHT_SHADES[((sgnLightStepY + nRow) << 6) + nCol];
		nFar = LIGHT_WAYS[((sgnLightStepY + nRow) << 6) + sgnLightStepX + nCol];
		if (!nFar)
			nFar = LIGHT_SHADES[((sgnLightStepY + nRow) << 6) + sgnLightStepX + nCol];
		LIGHT_SHADES[(nRow << 6) + nCol] = ((256 - sgnLightSlope) * nNear + sgnLightSlope * nFar) >> 8;
		break;
	case 1:
		nNear = LIGHT_WAYS[(nRow << 6) + sgnLightStepX + nCol];
		if (!nNear)
			nNear = LIGHT_SHADES[(nRow << 6) + sgnLightStepX + nCol];
		LIGHT_SHADES[(nRow << 6) + nCol] = nNear;
		break;
	case 4:
		nNear = LIGHT_WAYS[((sgnLightStepY + nRow) << 6) + nCol];
		if (!nNear)
			nNear = LIGHT_SHADES[((sgnLightStepY + nRow) << 6) + nCol];
		LIGHT_SHADES[(nRow << 6) + nCol] = nNear;
		break;
	}
}

static void __fastcall DLightMapFillStaticMap(LIGHT *ptLight)
{
	UNIT *hSrcUnit;
	DWORD hRoom;
	int nCount;
	int nRadius;
	int nCX, nCY;
	int nUnitX, nUnitY;
	int nFirst;
	int *pnMap;
	int i, j;

	if (ptLight->nRadius <= 0 || ptLight->nRadius >= 256)
		return;
	nCount = (ptLight->nRadius + ptLight->nRadius) >> 3;
	memset(LIGHT_SHADES, 0, (1024) * sizeof(LIGHT_SHADES[0]));
	nRadius = ptLight->nRadius >> 3;
	nCX = ptLight->nX >> 3;
	nCY = ptLight->nY >> 3;
	hSrcUnit = DLightMapUnit(ptLight);
	if (!hSrcUnit)
		return;
	hRoom = UnitGetPathRoom(hSrcUnit);
#line 892
	D2ASSERT(hRoom);
	nUnitX = (int)D2CommonUnitGetX(hSrcUnit) - 32;
	nUnitY = (int)D2CommonUnitGetY(hSrcUnit) - 32;
	for (j = 0; j < 64; j++)
		for (i = 0; i < 64; i++)
		{
			if (CollisnTestPoint(hRoom, i + nUnitX, j + nUnitY, 34))
				sgaanLightWays[j][i] = 16;
			else
				sgaanLightWays[j][i] = 0;
		}
	DLightMapRings(ptLight, nCX, nCY, nRadius);
#line 956
	D2ASSERT(!ptLight->fStaticValid);
#line 957
	D2ASSERT(ptLight->pnStaticMap);
	nFirst = 32 - (ptLight->nRadius >> 3);
	pnMap = ptLight->pnStaticMap;
	if (nCount >= 0)
	{
		for (j = 0; j <= nCount; j++)
			for (i = 0; i <= nCount; i++)
				*pnMap++ = sgaanLightShades[nFirst + j][nFirst + i];
	}
	ptLight->fStaticValid = TRUE;
}

static void __fastcall DLightMapSpreadStatic(LIGHT *ptLight)
{
	int nR07;
	int nLeft, nTop;
	int nCount;
	int nScale;
	int nShade;
	int nLight;
	int nDX, nDY;
	int *pnMap;
	int i, j, nX, nY;

	if (ptLight->nRadius <= 0 || ptLight->nRadius >= 256)
		return;
	nLeft = ptLight->nX - (ptLight->nX & 7) - ptLight->nRadius;
	nTop = ptLight->nY - (ptLight->nY & 7) - ptLight->nRadius;
	nCount = (ptLight->nRadius + ptLight->nRadius) >> 3;
	if ((nLeft >> 3) > sgnLightMapEndX || (nLeft >> 3) + nCount + 1 < sgnLightMapX)
		return;
	if ((nTop >> 3) > sgnLightMapEndY || (nTop >> 3) + nCount + 1 < sgnLightMapY)
		return;
#line 998
	D2ASSERT(ptLight->pnStaticMap);
#line 999
	D2ASSERT(ptLight->fStaticValid);
	nScale = ((int)ptLight->bIntensity << 16) / ptLight->nRadius;
	pnMap = ptLight->pnStaticMap;
	for (j = 0; j <= nCount; j++)
	{
		nY = nTop + j * 8;
		nR07 = ptLight->nY - nY; nDY = LIGHT_ABS(nR07);
		nX = nLeft;
		for (i = 0; i <= nCount; i++)
		{
			nShade = *pnMap;
			if (nShade < 16)
			{
				nR07 = ptLight->nX - nX; nDX = LIGHT_ABS(nR07);
				nLight = ((8 - (nShade >> 1)) * ((int)(ptLight->nRadius - DLightMapApproxLength(nDX, nDY)) * nScale >> 16)) >> 3;
				if (nLight > 0)
					DLightMapAddToCell(nX, nY, nLight, ptLight->bRed, ptLight->bGreen, ptLight->bBlue);
			}
			pnMap++;
			nX += 8;
		}
	}
}

static inline void DLightMapSetWindow(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	int nX, nY;

	ptPlayer = UnitGetPlayer();
	nX = (int)D2CommonUnitGetX(ptPlayer);
	nY = (int)D2CommonUnitGetY(ptPlayer);
	sgnLightMapX = nX - 24;
	sgnLightMapY = nY - 24;
	sgnLightMapEndX = sgnLightMapX + 48;
	sgnLightMapEndY = sgnLightMapY + 48;
	DLightMapFillRoomLight(FALSE);
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (hRoom = UnitGetPathRoom(ptPlayer)) != 0)
	{
		for (nY = 0; nY < 48; nY++)
			for (nX = 0; nX < 48; nX++)
				if (CollisnTestPoint(hRoom, sgnLightMapX + nX, sgnLightMapY + nY, 34))
					sgaatLightMap[nY][nX].dwBlocked = 1;
	}
}

static inline void DLightMapUpdateLight(LIGHT *ptLight)
{
	UNIT *hSrcUnit;
	int nX, nY;
	int nSize;

	if (!ptLight->dwEnded && (hSrcUnit = DLightMapUnit(ptLight)) != NULL)
	{
		nX = (int)UnitGetXFixed(hSrcUnit);
		nY = (int)UnitGetYFixed(hSrcUnit);
		ptLight->nX = (nX >> 13) + 4;
		ptLight->nY = (nY >> 13) + 4;
	}
	if (ptLight->nTargetRadius != ptLight->nRadius)
	{
		if (ptLight->nType == LIGHT_TYPE_STATIC)
		{
			ptLight->fStaticValid = FALSE;
			if (ptLight->pnStaticMap)
			{
#line 1072
				D2FREE2(ptLight->pnStaticMap);
			}
			ptLight->pnStaticMap = NULL;
		}
		if (ptLight->nTargetRadius > ptLight->nRadius)
			ptLight->nRadius += 8;
		else
			ptLight->nRadius -= 8;
	}
	if (ptLight->nRadius >= 256)
		ptLight->nRadius = 248;
	if (ptLight->dwEnded && ptLight->nRadius <= 0)
		DLightMapDestroyLight(ptLight);
	else if (ptLight->nType == 0)
		DLightMapSpreadShadowed(ptLight);
	else if (ptLight->nType == LIGHT_TYPE_STATIC)
	{
		if (!ptLight->fStaticValid)
		{
			if (!ptLight->pnStaticMap)
			{
				nSize = ((ptLight->nRadius >> 2) & ~1) + 1;
#line 1097
				ptLight->pnStaticMap = (int *)D2ALLOC2(nSize * nSize * sizeof(int));
			}
			DLightMapFillStaticMap(ptLight);
		}
		DLightMapSpreadStatic(ptLight);
	}
	else
		DLightMapSpreadOpen(ptLight);
}

void __fastcall DLightMapFreeLights(void)
{
	LIGHT *ptLight;
	LIGHT *ptNext;

	for (ptLight = sgptLights; ptLight; ptLight = ptNext)
	{
		ptNext = ptLight->ptNext;
		if (ptLight->pnStaticMap)
		{
#line 1162
			D2FREE2(ptLight->pnStaticMap);
		}
#line 1164
		D2FREE2(ptLight);
	}
	sgptLights = NULL;
}

void __fastcall DLightMapInvalidateForRoom(DWORD hRoom)
{
	LIGHT *ptLight;
	UNIT *hSrcUnit;
	DWORD hUnitRoom;
	int nX, nY;
	int nRadius;

	for (ptLight = sgptLights; ptLight; ptLight = ptLight->ptNext)
	{
		if (ptLight->nType != LIGHT_TYPE_STATIC)
			continue;
		hSrcUnit = DLightMapUnit(ptLight);
#line 1182
		D2ASSERT(hSrcUnit);
		hUnitRoom = UnitGetPathRoom(hSrcUnit);
		if (hUnitRoom == hRoom)
			continue;
		nX = (int)D2CommonUnitGetX(hSrcUnit);
		nY = (int)D2CommonUnitGetY(hSrcUnit);
		nRadius = ptLight->nRadius >> 3;
		if ((DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX + nRadius, nY) == hRoom)
			ptLight->fStaticValid = 0;
		else if ((DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX - nRadius, nY) == hRoom)
			ptLight->fStaticValid = 0;
		else if ((DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX, nY + nRadius) == hRoom)
			ptLight->fStaticValid = 0;
		else if ((DWORD)D2CommonDungeonFindRoomGame(hUnitRoom, nX, nY - nRadius) == hRoom)
			ptLight->fStaticValid = 0;
	}
}

void __fastcall DLightMapGetLightAt(int nX, int nY, BYTE *pbLight, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	LIGHTCELL *ptCell;

	nX = (nX >> 3) - sgnLightMapX;
	nY = (nY >> 3) - sgnLightMapY;
	if (nX < 0)
		nX = 0;
	else if (nX > 47)
		nX = 47;
	if (nY < 0)
		nY = 0;
	else if (nY > 47)
		nY = 47;
	ptCell = &sgaatLightMap[nY][nX];
	*pbLight = ptCell->bLight;
	if (sgfLightMapColors)
	{
		*pbRed = ptCell->bRed;
		*pbGreen = ptCell->bGreen;
		*pbBlue = ptCell->bBlue;
	}
}

void __fastcall DLightMapHandToRenderer(void)
{
	D2GfxScaleSetDebugLightGrid(sgaanLightShades, sgaatLightMap, sgptLights->nX, sgptLights->nY);
}

int __fastcall DLightMapCalcLength(int nX, int nY)
{
	nX = abs(nX);
	nY = abs(nY);
	if (nX >= nY)
		return (int)((DWORD)(nX * 983 + nY * 407) >> 10);
	return (int)((DWORD)(nY * 983 + nX * 407) >> 10);
}
