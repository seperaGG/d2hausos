#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\Env.cpp"
#include "D2Client.h"
#include "DataArrays.h"
#include "D2Macros.h"
static DWORD sgdwEnvUnused6fbe8f1c = 0;
BOOL sgfEnvThunder = 1; static DWORD sgdwEnvUnused1012c1cc = 0;
BYTE sgabEnvColor1[12] = {0};
int sgnEnvAngleTo = 0;
float sgflEnvRain = 0;
int sgnEnvFlash = 0;
static int sgnEnvAngle = 0;
HCELFILE sgahEnvBubble[4] = {0};
int sgnEnvWanted = 0;
int sgnEnvTurn = 0;
DWORD sgadwEnvPhaseRand[4] = {0};
BYTE sgabEnvColor0[12] = {0};
BYTE sgabEnvColorGrey[12] = {0};
int sgnEnvLightning = 0;
BYTE sgabEnvColor2[12] = {0};
int sganEnvRainFrames[4] = {0};
int sgnEnvPeak = 0;
BOOL sgfEnvSecondFlash = 0;
BYTE sgb84Unused[4] = {0};
int sgnEnvSnowWind = 0;
int sgnEnvSnowWindCopy = 0;
HCELFILE sgahEnvRain[4] = {0};
BYTE sgabEnvColorLight[12] = {0};
int sganEnvBubbleFrames[4] = {0}; static DWORD sgdwEnvUnused1012c2c4 = 0;
DWORD sgadwEnvPhaseLen[4] = {0};
int sgnEnvSnowRange = 0;
int sgnEnvSnowRangeCopy = 0;
DATAARRAY *sgptEnvSplashes = 0;
DATAARRAY *sgptEnvBubbles = 0;
DATAARRAY *sgptEnvParticles = 0;
BOOL sgfEnvStorm = 0;
DWORD sgdwEnvTick = 0;
DWORD sgdw1012eb78 = 0;
BOOL sgfEnvSnow = 0;
BOOL sgfEnvHeavySnow = 0;
BOOL sgfEnvBlizzard = 0;
BOOL sgfEnvNoRain = 0;
int sgnEnvPhase = 0;
BOOL sgfEnvDrawn = 0;
DWORD sgdwEnvSteps = 0;
DWORD sgdwEnvPhaseLeft = 0;
DWORD sgdwEnvPhaseFrames = 0;
static BOOL sgfEnvRained = 0;
static BOOL sgfEnvBubbled = 0;
static int sgnEnvCycleTextFrames = 0;

struct ENVSPLASH
{
	WORD wSerial;
	BYTE unobserved_02[2];
	int nX;
	int nY;
	int nWhichRain;
	int nFrame;
	int nDelay;
};

struct ENVPARTICLE
{
	WORD wSerial;
	BYTE unobserved_02[2];
	int nX;
	int nY;
	int nYEnd;
	int nSize;
	int nSpeed;
	int nPhase;
	BOOL fLanded;
	int nLinger;
	BYTE bColor;
	BYTE bAlpha;
	BYTE unobserved_26[2];
};

typedef long double ENVX87;

typedef float(__stdcall *PFNENVANGLE)(int nAngle);
#define FogCosine ((PFNENVANGLE)D2QSSocketCosine)
#define FogSine ((PFNENVANGLE)D2QSSocketSine)

#define D2ASSERTEXPR(e) ((e) ? (void)0 : (ErrorManagerAssert(#e, D2_THIS_FILE, __LINE__), exit(-1)))
#define NUMBER_OF_RAIN_STATES 4
#define NUM_SNOW_SHAPES 8
#define NUM_ENVIRONMENTS 4

static const BYTE sgaabEnvSnowAlpha[4][2] =
{
	{ 80, 200 },
	{ 64, 160 },
	{ 32, 80 },
	{ 64, 160 },
};

static const RECT sgatEnvSnowLine[9] =
{
	{ 0, 0, 0, 1 },
	{ -1, -1, 0, 0 },
	{ 0, -1, 0, 1 },
	{ 1, 0, -1, 1 },
	{ 1, 0, 0, 1 },
	{ 2, -1, -1, 1 },
	{ 1, 1, -2, -1 },
	{ 2, 1, -2, -1 },
	{ 2, -1, -2, 2 },
};

static __inline int EnvRand(D2SEED *ptSeed, DWORD dwMax)
{
	return dwMax ? SeedRand(ptSeed, dwMax) : 0;
}

static __inline int EnvRandRange(D2SEED *ptSeed, int nBase, DWORD dwRange)
{
	return nBase + (dwRange ? SeedRand(ptSeed, dwRange) : 0);
}

int __fastcall EnvStartActWeather(BOOL fForce);
static void __fastcall EnvAddDrop(D2SEED *ptSeed);
void __fastcall EnvUpdateWind(D2SEED *ptSeed);
void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles);

void __fastcall EnvInit(void)
{
	sgptEnvParticles = DataArraysCreate("Environment Particles", 256, sizeof(ENVPARTICLE));
	FogDataArraysInit(sgptEnvParticles);
	sgnEnvWanted = 0;
	sgptEnvSplashes = DataArraysCreate("Environment Splashes", 512, sizeof(ENVSPLASH));
	FogDataArraysInit(sgptEnvSplashes);
	sgptEnvBubbles = DataArraysCreate("Environment Bubbles", 128, sizeof(ENVSPLASH));
	FogDataArraysInit(sgptEnvBubbles);
	sgfEnvSecondFlash = 0;
	sgfEnvStorm = 0;
	sgdwEnvTick = 0;
	sgnEnvSnowWind = sgnEnvSnowWindCopy = 42;
	sgnEnvSnowRange = sgnEnvSnowRangeCopy = 170;
}

void __fastcall EnvShutdown(void)
{
	DataArraysFree(sgptEnvParticles);
	DataArraysFree(sgptEnvSplashes);
	DataArraysFree(sgptEnvBubbles);
}

static __inline void EnvSetLevelSnow(DWORD dwLevel)
{
	D2SEED *ptSeed;

	ptSeed = (D2SEED *)&UnitGetPlayer()->tSeed;
	switch (dwLevel)
	{
	case 109:
	case 110:
	case 111:
	case 112:
		sgnEnvSnowWind = sgnEnvSnowWindCopy = 42;
		sgnEnvSnowRange = sgnEnvSnowRangeCopy = 170;
		sgnEnvPeak = SeedRand(ptSeed, 56) + 32;
		sgnEnvWanted = sgnEnvPeak;
		break;
	case 117:
		sgnEnvSnowWind = 170;
		sgnEnvSnowRange = 56;
		sgnEnvSnowWindCopy = 28;
		sgnEnvSnowRangeCopy = 56;
		sgnEnvPeak = SeedRand(ptSeed, 112) + 32;
		sgnEnvWanted = sgnEnvPeak;
		break;
	case 120:
	case 121:
		sgnEnvSnowWind = 28;
		sgnEnvSnowRange = 28;
		sgnEnvSnowWindCopy = 28;
		sgnEnvSnowRangeCopy = 28;
		sgnEnvAngleTo = 28;
		sgnEnvAngle = 28;
		sgnEnvPeak = 256;
		sgnEnvWanted = sgnEnvPeak;
		break;
	default:
		sgnEnvWanted = sgnEnvPeak;
		if (sgfEnvSnow)
			sgfEnvStorm = FALSE;
		else
			sgfEnvStorm = SeedRand(ptSeed, 1) != 0;
		return;
	}
}

void __fastcall EnvResetParticles(void)
{
	FogDataArraysReset(sgptEnvParticles);
#line 347
	D2ASSERTMSG(sgptEnvParticles->nNumUsed == 0, "spParticleData->nTotalCount == 0");
}

void __fastcall EnvSetRainState(int eState)
{
	UNIT *hCtrlUnit;

#line 298
	D2ASSERTEXPR(eState >= 0 && eState < NUMBER_OF_RAIN_STATES);
	if (sgfEnvNoRain && eState != 0)
		return;
	if (sgfEnvBlizzard && eState != 2)
		return;
	sgnEnvPhase = eState;
	hCtrlUnit = UnitGetPlayer();
#line 311
	D2ASSERT(hCtrlUnit);
	switch (eState)
	{
	case 0:
		sgnEnvWanted = 0;
		break;
	case 1:
		EnvStartActWeather(FALSE);
		sgnEnvPeak = SeedRand((D2SEED *)&hCtrlUnit->tSeed, 224) + 32;
		break;
	case 2:
		EnvSetLevelSnow(D2CommonDungeonRoomGetLevelId(UnitGetControlRoom()));
		break;
	case 3:
		sgfEnvStorm = FALSE;
		break;
	}
}

void EnvStopSnow(void)
{
	if (sgfEnvBlizzard)
		sgfEnvBlizzard = FALSE;
	if (sgfEnvSnow)
		EnvResetParticles();
	sgfEnvSnow = FALSE;
}

void EnvInitWind(void);
int __fastcall EnvStartActWeather(BOOL fForce)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	DWORD hRoom;
	DWORD dwLevel;
	BOOL fBlizzard;
	int nDry;

	hCtrlUnit = UnitGetPlayer();
	if (!hCtrlUnit)
		return 0;
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	hRoom = UnitGetControlRoom();
	if (!hRoom)
		return 0;
	dwLevel = D2CommonDungeonRoomGetLevelId(hRoom);
	if (DrlgGetActNum(0, dwLevel) != 4)
	{
		EnvStopSnow();
		EnvInitWind();
		return 0;
	}
	EnvInitWind();
	fBlizzard = FALSE;
	nDry = 0;
	switch (dwLevel)
	{
	case 109:
	case 110:
	case 111:
	case 112:
		sgfEnvHeavySnow = FALSE;
		nDry = 25;
		break;
	case 120:
	case 121:
		fBlizzard = TRUE;
	case 117:
		sgfEnvHeavySnow = TRUE;
		nDry = 0;
		break;
	}
	if ((int)SeedRand(ptSeed, 100) < nDry && !fForce)
	{
		EnvStopSnow();
		return 0;
	}
	sgfEnvBlizzard = fBlizzard;
	if (fBlizzard)
		EnvSetRainState(2);
	if (sgfEnvStorm)
		sgfEnvStorm = FALSE;
	if (sgfEnvSnow != TRUE || fForce)
		EnvResetParticles();
	sgfEnvSnow = TRUE;
	return 0;
}

void __fastcall EnvLoadLevel(DWORD dwLevel)
{
	char szPath[MAX_PATH];
	DWORD dwSize;
	int i;
	BYTE b;

	EnvStartActWeather(TRUE);
	if (!sgfEnvDrawn)
	{
		EnvInitWind();
		sgfEnvDrawn = 1;
	}
	sgadwEnvPhaseLen[0] = 7500;
	sgadwEnvPhaseLen[1] = 250;
	sgadwEnvPhaseLen[2] = 3000;
	sgadwEnvPhaseLen[3] = 125;
	if (DrlgGetActNum(0, dwLevel) == 2)
		sgadwEnvPhaseLen[2] = sgadwEnvPhaseLen[2] * 3;
	if (DrlgGetActNum(0, dwLevel) == 4)
		sgadwEnvPhaseLen[2] = sgadwEnvPhaseLen[2] * 3;
	sgadwEnvPhaseRand[1] = 250;
	sgadwEnvPhaseRand[2] = 3000;
	sgadwEnvPhaseRand[0] = 7500;
	sgadwEnvPhaseRand[3] = 50;
	for (i = 0; i < 12; i++)
	{
		b = (BYTE)(98 - i * 80 / 12);
		sgabEnvColor0[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 25), b);
		b = (BYTE)(45 - i * 40 / 12);
		sgabEnvColor1[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 10), b);
		b = (BYTE)(25 - i * 24 / 12);
		sgabEnvColor2[i] = (BYTE)D2WinPaletteGetColor(b, (BYTE)(b + 5), b);
		b = (BYTE)(120 + i * 80 / 12);
		sgabEnvColorGrey[i] = (BYTE)D2WinPaletteGetColor(b, b, b);
		b = (BYTE)(170 + i * 80 / 12);
		sgabEnvColorLight[i] = (BYTE)D2WinPaletteGetColor(b, b, b);
	}
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain1", "DATA\\GLOBAL");
	sgahEnvRain[0] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain2", "DATA\\GLOBAL");
	sgahEnvRain[1] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain3", "DATA\\GLOBAL");
	sgahEnvRain[2] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\Rain4", "DATA\\GLOBAL");
	sgahEnvRain[3] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	for (i = 0; i < 4; i++)
		sganEnvRainFrames[i] = D2CMPCelFileGetNumFrames(sgahEnvRain[i]);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble1", "DATA\\GLOBAL");
	sgahEnvBubble[0] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble2", "DATA\\GLOBAL");
	sgahEnvBubble[1] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble3", "DATA\\GLOBAL");
	sgahEnvBubble[2] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	wsprintfA(szPath, "%s\\UncompOverlays\\bubble4", "DATA\\GLOBAL");
	sgahEnvBubble[3] = ArchiveLoadCelWithSize(szPath, &dwSize, 0);
	for (i = 0; i < 4; i++)
		sganEnvBubbleFrames[i] = D2CMPCelFileGetNumFrames(sgahEnvBubble[i]);
	sgflEnvRain = 0;
}

void __fastcall EnvUnload(void)
{
	int i;

	for (i = 0; i < 4; i++)
	{
		if (sgahEnvRain[i])
		{
			ArchiveFreeCel(sgahEnvRain[i]);
			sgahEnvRain[i] = 0;
		}
	}
	for (i = 0; i < 4; i++)
	{
		if (sgahEnvBubble[i])
		{
			ArchiveFreeCel(sgahEnvBubble[i]);
			sgahEnvBubble[i] = 0;
		}
	}
}

void __fastcall EnvResetSplashesAndBubbles(BOOL fWeather)
{
	FogDataArraysReset(sgptEnvSplashes);
	FogDataArraysReset(sgptEnvBubbles);
	if (fWeather)
		EnvStartActWeather(fWeather);
}

void __fastcall EnvStartLightning(BOOL fThunder)
{
	if (!sgfEnvStorm)
	{
		sgfEnvSecondFlash = 0;
		sgfEnvStorm = 1;
		sgnEnvLightning = 1;
		sgfEnvThunder = fThunder;
	}
}

void EnvUpdateSplashes(void)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements;
	for (i = 0; i <= sgptEnvSplashes->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (!fPerspective)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		if (--tSplash->nDelay > 0)
			continue;
		tSplash->nDelay = 2;
		if (++tSplash->nFrame >= sganEnvRainFrames[tSplash->nWhichRain])
			FogDataArraysFreeElement(sgptEnvSplashes, (DWORD)i << 16);
	}
}

void __fastcall EnvUpdateBubbles(D2SEED *ptSeed)
{
	BOOL fPerspective;
	ENVSPLASH *tSplash;
	int i;

	fPerspective = D2GfxGetPerspective();
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements;
	for (i = 0; i <= sgptEnvBubbles->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (!fPerspective)
		{
			tSplash->nX -= sgnViewDX;
			tSplash->nY -= sgnViewDY;
		}
		if (--tSplash->nDelay > 0)
			continue;
		tSplash->nDelay = 2;
		if (++tSplash->nFrame >= sganEnvBubbleFrames[tSplash->nWhichRain])
			FogDataArraysFreeElement(sgptEnvBubbles, (DWORD)i << 16);
	}
}

void __fastcall EnvAddSplash(int nX, int nY, int nGameX, int nGameY)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	ENVSPLASH *tSplash;
	DWORD dwHandle;
	int nRow, nHalf, nDraw;

	hCtrlUnit = UnitGetPlayer();
#line 720
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = DataArraysAlloc(sgptEnvSplashes);
	if (dwHandle == (DWORD)-1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvSplashes->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective())
	{
		tSplash->nX = (SeedRand(ptSeed, 5) << 16) + nGameX;
		tSplash->nY = (SeedRand(ptSeed, 5) << 16) + nGameY;
	}
	else
	{
		nRow = SeedRand(ptSeed, 80);
		nHalf = nRow - 40;
		if (nHalf < 0)
			nHalf = -nHalf;
		nHalf = 80 - (int)((DWORD)nHalf << 1);
		nDraw = nHalf * 2 != 0 ? SeedRand(ptSeed, nHalf * 2) : 0;
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nRow + nY;
	}
	tSplash->nWhichRain = (D2CommonSeedNext(ptSeed) & 1) + 2;
#line 744
	D2ASSERT(tSplash->nWhichRain >= 0 && tSplash->nWhichRain < 4);
	tSplash->nFrame = 0;
	tSplash->nDelay = 2;
}

void __fastcall EnvAddBubble(int nX, int nY, int nGameX, int nGameY)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	int nRow, nDist, nHalf, nDraw;
	ENVSPLASH *tSplash;
	DWORD dwHandle;

	hCtrlUnit = UnitGetPlayer();
#line 762
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	dwHandle = DataArraysAlloc(sgptEnvBubbles);
	if (dwHandle == (DWORD)-1)
		return;
	tSplash = (ENVSPLASH *)sgptEnvBubbles->pbElements + (short)((int)dwHandle >> 16);
	if (D2GfxGetPerspective())
	{
		tSplash->nX = ((SeedRand(ptSeed, 5) - 2) << 16) + nGameX;
		tSplash->nY = ((SeedRand(ptSeed, 5) - 2) << 16) + nGameY;
	}
	else
	{
		nRow = SeedRand(ptSeed, 80);
		nDist = nRow - 40;
		nHalf = nDist < 0 ? -nDist : nDist;
		nHalf = 80 - (int)((DWORD)nHalf << 1);
		nDraw = nHalf * 2 != 0 ? SeedRand(ptSeed, nHalf * 2) : 0;
		tSplash->nX = nDraw - nHalf + nX;
		tSplash->nY = nY + nRow - 30;
	}
	tSplash->nFrame = 0;
	tSplash->nWhichRain = 2;
	tSplash->nDelay = 2;
}

static __inline void EnvGetLevelWeather(BOOL *pfRain, BOOL *pfBubbles)
{
	UNIT *ptUnit;
	DWORD hLevel;

	ptUnit = UnitGetControlUnit();
	*pfRain = FALSE;
	*pfBubbles = FALSE;
	if (ptUnit)
	{
		hLevel = D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(ptUnit));
		*pfRain = LvlTblsGetRain(hLevel) != 0;
		*pfBubbles = LvlTblsGetMud(hLevel) != 0;
	}
}

BOOL __fastcall EnvTestLevelHasBubbles(void)
{
	BOOL fRain, fBubbles;

	EnvGetLevelWeather(&fRain, &fBubbles);
	return fBubbles;
}

static __inline void EnvUpdateDrops(D2SEED *ptSeed)
{
	ENVPARTICLE *ptParticle;
	float flWind;
	float flSpeed;
	int i, nDX, nDY;

	if (sgfEnvSnow)
	{
		flWind = (float)fabs(FogCosine(sgnEnvAngle));
		if (flWind < 0.25f)
			flWind = 0.25f;
	}
	else
		flWind = sgflEnvRain * 0.15f + 0.85f;
	ptParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements;
	for (i = 0; i <= sgptEnvParticles->nLastUsed; i++, ptParticle++)
	{
		if (!ptParticle->wSerial)
			continue;
		flSpeed = (float)(int)(__int64)(ptParticle->nSpeed * flWind);
		nDX = (int)(__int64)((ENVX87)FogCosine(sgnEnvAngle) * flSpeed);
		nDY = (int)(__int64)((ENVX87)FogSine(sgnEnvAngle) * flSpeed);
		ptParticle->nY += nDY - sgnViewDY;
		if (ptParticle->nY > ptParticle->nYEnd)
			ptParticle->fLanded = 1;
		if (ptParticle->fLanded)
		{
			if (!ptParticle->nLinger)
			{
				FogDataArraysFreeElement(sgptEnvParticles, (DWORD)i << 16);
				if (sgptEnvParticles->nNumUsed < sgnEnvWanted)
					EnvAddDrop(ptSeed);
			}
			else
			{
				ptParticle->nSpeed = 0;
				nDX = 0;
				ptParticle->nLinger--;
			}
		}
		if (!ptParticle->wSerial)
			continue;
		if (sgfEnvSnow && !ptParticle->fLanded)
			nDX += (int)(__int64)((ENVX87)FogSine((sgdwEnvSteps * 512 / 25 + ptParticle->nPhase) & 511) * 2);
		ptParticle->nX = ptParticle->nX - sgnViewDX + nDX;
		if (ptParticle->nX >= gnScreenWidth)
			ptParticle->nX -= gnScreenWidth;
		if (ptParticle->nX < 0)
			ptParticle->nX += gnScreenWidth;
	}
	sgdwEnvSteps++;
}

static __inline void EnvUpdatePhase(D2SEED *ptSeed)
{
	int nPhase;

	nPhase = sgnEnvPhase;
	if (sgfEnvBlizzard && nPhase != 2)
	{
		EnvSetRainState(2);
	}
	else
	{
		if (!sgdwEnvPhaseLeft)
		{
			nPhase++;
			if (nPhase == 4)
			{
				nPhase = 0;
			}
			sgdwEnvPhaseFrames = EnvRandRange(ptSeed, sgadwEnvPhaseLen[nPhase], sgadwEnvPhaseRand[nPhase]);
			sgdwEnvPhaseLeft = sgdwEnvPhaseFrames;
			EnvSetRainState(nPhase);
		}
		sgdwEnvPhaseLeft--;
		if (nPhase == 1)
		{
			sgnEnvWanted = (sgdwEnvPhaseFrames - sgdwEnvPhaseLeft) * sgnEnvPeak / sgdwEnvPhaseFrames;
		}
		else if (nPhase == 3)
		{
			sgnEnvWanted = sgnEnvPeak * sgdwEnvPhaseLeft / sgdwEnvPhaseFrames;
		}
		sgflEnvRain = (float)((float)sgnEnvWanted * 0.00390625f);
	}
	EnvUpdateWind(ptSeed);
}

void __fastcall EnvUpdateWeather(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	BOOL fRain, fBubbles;
	DWORD dwTick;

	EnvGetLevelWeather(&fRain, &fBubbles);
	if (!fRain && sgfEnvRained)
	{
		if (sgptEnvParticles->nNumUsed)
			FogDataArraysReset(sgptEnvParticles);
		if (sgptEnvSplashes->nNumUsed)
			FogDataArraysReset(sgptEnvSplashes);
	}
	if (!fBubbles && sgfEnvBubbled && sgptEnvBubbles->nNumUsed)
		FogDataArraysReset(sgptEnvBubbles);
	sgfEnvRained = fRain;
	sgfEnvBubbled = fBubbles;
	dwTick = GameGetFrameNumber();
	hCtrlUnit = UnitGetPlayer();
#line 1349
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (dwTick <= sgdwEnvTick)
		return;
	sgdwEnvTick = dwTick;
	if (fRain)
	{
		if (sgptEnvParticles->nNumUsed)
			EnvUpdateDrops(ptSeed);
		EnvUpdateSplashes();
		EnvUpdatePhase(ptSeed);
	}
	else
		sgflEnvRain = 0;
	if (fBubbles)
		EnvUpdateBubbles(ptSeed);
}

static __inline BOOL EnvTestLightSnow(void)
{
	switch (D2GfxGetDisplayType())
	{
	case 1:
	case 2:
	case 3:
	case 6:
		return FALSE;
	default:
		return TRUE;
	}
}

static __inline void EnvGetSnowColorOf(DWORD dwLevelUnused, BOOL fLight, int nSize, BYTE *pbColor, BYTE *pbAlpha)
{
	int nPeriodOfDay;
	int nShade;

	nPeriodOfDay = EnvGetCycleValue(ghAct);
#line 852
	D2ASSERTEXPR(nPeriodOfDay >= 0 && nPeriodOfDay < NUM_ENVIRONMENTS);
	if (pbAlpha)
		*pbAlpha = sgaabEnvSnowAlpha[nPeriodOfDay][1];
	if (pbColor)
	{
		nShade = nSize * 12 / NUM_SNOW_SHAPES;
		if (fLight)
		{
			*pbColor = sgabEnvColorLight[nShade];
			return;
		}
		switch (nPeriodOfDay)
		{
		case 2:
			nShade /= 4;
			break;
		case 1:
		case 3:
			nShade /= 2;
			break;
		}
		*pbColor = sgabEnvColorGrey[nShade];
	}
}

static __inline void EnvGetSnowColor(int nSize, BYTE *pbColor, BYTE *pbAlpha)
{
	EnvGetSnowColorOf(D2CommonDungeonRoomGetLevelId(UnitGetControlRoom()), EnvTestLightSnow(), nSize, pbColor, pbAlpha);
}

static void __fastcall EnvAddDrop(D2SEED *ptSeed)
{
	ENVPARTICLE *tParticle;
	DWORD dwHandle;
	DWORD dwColor;
	float flDepth;

	dwHandle = DataArraysAlloc(sgptEnvParticles);
	if (dwHandle == (DWORD)-1)
		return;
	tParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements + (short)((int)dwHandle >> 16);
	tParticle->fLanded = 0;
	tParticle->nX = EnvRand(ptSeed, gnScreenWidth);
	tParticle->nYEnd = EnvRand(ptSeed, gnScreenHeight - 87) + 40;
	tParticle->nY = EnvRand(ptSeed, tParticle->nYEnd + 20) - 20;
	tParticle->nPhase = SeedRand(ptSeed, 512);
	flDepth = (float)(tParticle->nYEnd - 40) / (gnScreenHeight - 87);
	if (sgfEnvSnow)
	{
		tParticle->bAlpha = 255;
		if ((int)SeedRand(ptSeed, 100) < 15)
			tParticle->nLinger = 1;
		else
			tParticle->nLinger = 1;
		tParticle->nSpeed = 8 - (int)(__int64)(flDepth * -28.0f);
		tParticle->nSize = (tParticle->nYEnd - 40) * 7 / (gnScreenHeight - 87);
		if (sgfEnvHeavySnow)
			tParticle->nSize++;
		D2ASSERTEXPR(tParticle->nSize < NUM_SNOW_SHAPES && tParticle->nSize >= 0);
		EnvGetSnowColor(tParticle->nSize, &tParticle->bColor, &tParticle->bAlpha);
	}
	else
	{
		dwColor = SeedRand(ptSeed, 12);
		switch ((DWORD)EnvGetCycleValue(ghAct))
		{
		case 2:
			tParticle->bColor = sgabEnvColor2[dwColor];
			tParticle->bAlpha = 255;
			break;
		case 1:
		case 3:
			tParticle->bColor = sgabEnvColor1[dwColor];
			tParticle->bAlpha = 255;
			break;
		case 0:
			tParticle->bColor = sgabEnvColor0[dwColor];
			tParticle->bAlpha = 127;
			break;
		}
		tParticle->nSize = 4 - (int)(__int64)(flDepth * -8.0f);
		tParticle->nSpeed = 15 - (int)(__int64)(flDepth * -15.0f);
		tParticle->nLinger = 3;
	}
}

void __fastcall EnvUpdateWind(D2SEED *ptSeed)
{
	int nStep;
	int nTo, nAngle;

	while (sgptEnvParticles->nNumUsed < sgnEnvWanted)
		EnvAddDrop(ptSeed);
	nStep = sgfEnvSnow ? 1 : 2;
	nTo = sgnEnvAngleTo;
	nAngle = sgnEnvAngle;
	if (nTo < nAngle)
	{
		nAngle -= nStep;
		sgnEnvAngle = nTo > nAngle ? nTo : nAngle;
	}
	else if (nTo > nAngle)
	{
		nAngle += nStep;
		sgnEnvAngle = nTo < nAngle ? nTo : nAngle;
	}
	if (!--sgnEnvTurn)
	{
		if (sgfEnvSnow)
		{
			sgnEnvTurn = SeedRand(ptSeed, 875) + 250;
			sgnEnvAngleTo = EnvRandRange(ptSeed, sgnEnvSnowWind, sgnEnvSnowRange);
		}
		else
		{
			sgnEnvTurn = SeedRand(ptSeed, 375) + 125;
			sgnEnvAngleTo = SeedRand(ptSeed, 71) + 92;
		}
	}
	if (sgfEnvStorm)
	{
		if (!--sgnEnvFlash)
			sgnEnvLightning = 1;
	}
}

void __fastcall EnvDrawWeather(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	ENVPARTICLE *ptParticle;
	const RECT *ptLine;
	DWORD dwInst;
	BOOL fRain, fBubbles;
	int nShift, nQuarter, nLeft, nRight, nBottom;
	int i, nX, nY, nX2, nY2, nRows, nDX, nDY;

	EnvGetLevelWeather(&fRain, &fBubbles);
	hCtrlUnit = UnitGetPlayer();
#line 1393
	D2ASSERT(hCtrlUnit);
	ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
	if (sgfEnvStorm && sgnEnvLightning)
	{
		if (--sgnEnvLightning == 0)
		{
			if (!sgfEnvSecondFlash)
			{
				sgnEnvFlash = 3;
				sgfEnvSecondFlash = 1;
			}
			else
			{
				nX = SeedRand(ptSeed, 1500) + 500;
				sgfEnvSecondFlash = 0;
				sgnEnvFlash = nX;
				if (sgfEnvThunder)
				{
					dwInst = SoundInstCreateOrReuse(202, NULL, SeedRand(ptSeed, 50) + 25, 0, 0);
					if (dwInst)
					{
						nY = SeedRand(ptSeed, 400);
						SoundInstSetHandlePlace(dwInst, SeedRand(ptSeed, 400) - 200, nY - 200, 0);
					}
				}
				else
					sgfEnvThunder = 1;
			}
		}
		if (sgdwFramesPerSecond >= 10)
		{
			nLeft = 0;
			nRight = gnScreenWidth;
			nBottom = gnScreenHeight - 47;
			nShift = 0;
			switch (ScrollGetSplit())
			{
			case 1:
				nQuarter = gnScreenWidth / 4;
				nShift = -nQuarter;
				nRight -= nQuarter * 2;
				break;
			case 2:
				nQuarter = gnScreenWidth / 4;
				nShift = nQuarter;
				nLeft = nQuarter * 2;
				break;
			}
			D2GfxScaleFillSpan(nLeft, 0, nRight, nBottom, 255, 5);
			return;
		}
	}
	if (!fRain || !sgptEnvParticles->nNumUsed || D2GfxGetFlatLighting())
		return;
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	nShift = 0;
	switch (ScrollGetSplit())
	{
	case 1:
		nQuarter = gnScreenWidth / 4;
		nShift = -nQuarter;
		nRight -= nQuarter * 2;
		break;
	case 2:
		nQuarter = gnScreenWidth / 4;
		nShift = nQuarter;
		nLeft = nQuarter * 2;
		break;
	}
	ptParticle = (ENVPARTICLE *)sgptEnvParticles->pbElements;
	for (i = 0; i <= sgptEnvParticles->nLastUsed; i++, ptParticle++)
	{
		if (!ptParticle->wSerial)
			continue;
		if (sgfEnvSnow)
		{
			if (ptParticle->nX < nLeft || ptParticle->nX >= nRight || ptParticle->nY < 0 || ptParticle->nY >= nBottom)
				continue;
			if (ptParticle->nSize >= NUM_SNOW_SHAPES || ptParticle->nSize < 0)
				continue;
			ptLine = &sgatEnvSnowLine[ptParticle->nSize];
			D2GfxScaleDrawLine(ptParticle->nX + ptLine->left, ptParticle->nY + ptLine->top, ptParticle->nX + ptLine->right, ptParticle->nY + ptLine->bottom, ptParticle->bColor, ptParticle->bAlpha);
			ptLine = &sgatEnvSnowLine[ptParticle->nSize + 1];
			D2GfxScaleDrawLine(ptParticle->nX + ptLine->left, ptParticle->nY + ptLine->top, ptParticle->nX + ptLine->right, ptParticle->nY + ptLine->bottom, ptParticle->bColor, ptParticle->bAlpha);
		}
		else if (ptParticle->fLanded)
		{
			nX = ptParticle->nX;
			if (nX < nLeft || nX >= nRight)
				continue;
			nY = ptParticle->nY;
			if (nY < 0 || nY >= nBottom)
				continue;
			D2GfxScaleDrawLine(nX, nY, nX, nY, ptParticle->bColor, ptParticle->bAlpha);
		}
		else
		{
			nDX = (int)(__int64)((ENVX87)FogCosine(sgnEnvAngle) * ptParticle->nSize);
			nDY = (int)(__int64)((ENVX87)FogSine(sgnEnvAngle) * ptParticle->nSize);
			nY = ptParticle->nY;
			nRows = ptParticle->nYEnd - nY;
			if (nDY > nRows)
			{
				nDX = nRows * nDX / nDY;
				nDY = nRows;
			}
			nX = ptParticle->nX;
			nX2 = nX + nDX;
			nY2 = nY + nDY;
			if (nX < nLeft || nX >= nRight || nY < 0 || nY >= nBottom)
			{
				if (nX2 < nLeft || nX2 >= nRight || nY2 < 0 || nY2 >= nBottom)
					continue;
			}
			D2GfxScaleDrawLine(nX, nY, nX2, nY2, ptParticle->bColor, ptParticle->bAlpha);
		}
	}
}

void __fastcall EnvDrawCelArray(DATAARRAY *ptArray, HCELFILE *phCelFiles)
{
	D2CELCONTEXT tContext;
	ENVSPLASH *tSplash;
	BOOL fPerspective;
	int nShift, nQuarter, nLeft, nRight, nBottom;
	int i, nDrawX, nDrawY;

	fPerspective = D2GfxGetPerspective();
	nLeft = 0;
	nRight = gnScreenWidth;
	nBottom = gnScreenHeight - 47;
	nShift = 0;
	switch (ScrollGetSplit())
	{
	case 1:
		nQuarter = gnScreenWidth / 4;
		nShift = -nQuarter;
		nRight -= nQuarter * 2;
		break;
	case 2:
		nQuarter = gnScreenWidth / 4;
		nLeft = nQuarter * 2;
		nShift = nQuarter;
		break;
	}
	memset(&tContext, 0, sizeof(tContext));
	tSplash = (ENVSPLASH *)ptArray->pbElements;
	for (i = 0; i <= ptArray->nLastUsed; i++, tSplash++)
	{
		if (!tSplash->wSerial)
			continue;
		if (fPerspective)
		{
			int nX, nY;

			if (D2GfxScaleTestPerspectiveRange(tSplash->nX, tSplash->nY))
			{
				D2GfxScaleProjectPoint(tSplash->nX, tSplash->nY, 0, &nX, &nY);
				nX += nShift;
				if (nX >= nLeft && nX < nRight && nY >= 0 && nY < nBottom)
				{
					tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
					tContext.dwFrame = tSplash->nFrame;
					if (D2GfxScaleDrawCel(&tContext, nX, nY, -1, 3, 0))
						continue;
				}
			}
			FogDataArraysFreeElement(ptArray, (DWORD)i << 16);
		}
		else
		{
			nDrawX = tSplash->nX + nShift;
			nDrawY = tSplash->nY;
			if (nDrawX < nLeft || nDrawX >= nRight || nDrawY < 0 || nDrawY >= nBottom)
				continue;
			tContext.hCelFile = phCelFiles[tSplash->nWhichRain];
			tContext.dwFrame = tSplash->nFrame;
			D2GfxScaleDrawCel(&tContext, nDrawX, nDrawY, -1, 3, 0);
		}
	}
}

void __fastcall EnvDrawSplashesAndBubbles(void)
{
	if (sgptEnvSplashes->nNumUsed)
		EnvDrawCelArray(sgptEnvSplashes, sgahEnvRain);
	if (sgptEnvBubbles->nNumUsed)
		EnvDrawCelArray(sgptEnvBubbles, sgahEnvBubble);
}

BOOL __fastcall EnvTestLevelHasRain(void)
{
	BOOL fRain, fBubbles;

	if (sgfEnvSnow)
		return FALSE;
	EnvGetLevelWeather(&fRain, &fBubbles);
	return fRain;
}

float __fastcall EnvGetRainStrength(void)
{
	return sgflEnvRain;
}

void __fastcall EnvSetUnreadValue(DWORD dwValue)
{
	sgdw1012eb78 = dwValue;
}

void __fastcall EnvOnCommandIgnored(BYTE *pbCmd)
{
}

void __fastcall EnvStubFirst(void)
{
}

void __fastcall EnvStubSecond(void)
{
}

void EnvInitWind(void)
{
	UNIT *hCtrlUnit;
	D2SEED *ptSeed;
	int nA;

	hCtrlUnit = UnitGetPlayer();
	if (hCtrlUnit)
	{
		ptSeed = (D2SEED *)&hCtrlUnit->tSeed;
		sgnEnvTurn = SeedRand(ptSeed, 375) + 125;
		sgnEnvFlash = SeedRand(ptSeed, 1500) + 500;
		nA = SeedRand(ptSeed, 71) + 92;
		sgnEnvAngle = nA;
		sgnEnvAngleTo = nA;
	}
	else
	{
#line 399
		ErrorManagerLog("Env problem with latency at line %d of file %s", __LINE__, D2_THIS_FILE);
		sgnEnvTurn = 312;
		sgnEnvFlash = 1250;
		sgnEnvAngle = 127;
		sgnEnvAngleTo = 127;
	}
}

void __fastcall EnvDrawCycleText(void)
{
}

void __fastcall EnvInitStub(void)
{
}

void __fastcall EnvShutdownStub(void)
{
}
