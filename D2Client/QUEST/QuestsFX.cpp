#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\QUEST\\QuestsFX.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

#define NUM_QUEST_TRIGGERS 15

typedef void(__fastcall *PFNQUESTTRIGGER)(void);

struct QUESTFXLIGHT
{
	DWORD dwActive;
	int nIntensity;
	BYTE bRed;
	BYTE bGreen;
	BYTE bBlue;
	BYTE unobserved_0b[1];
	int nRiseFrames;
	int nFallFrames;
	int nHoldFrames;
	int nTotalFrames;
	int nFrame;
	int nAngle;
	int nLevelId;
};

typedef long double QUESTSFXX87;

typedef float(__stdcall *PFNQUESTSFXANGLE)(int nAngle);
#define QuestsFXCosine ((PFNQUESTSFXANGLE)D2QSSocketCosineRaw)

int sgnDenOfEvilLightFrame = -1;
int sgnDiabloLightFrame = -1;
DWORD sgdwDiabloId = 0xFFFFFFFF;
QUESTFXLIGHT sgtQuestLight = {0};
DWORD sgdw10139458 = 0;
BOOL sgfDenOfEvilLightDone = 0;
BOOL sgfDiabloLight = 0;
DWORD sgdwGameEndsTime = 0;

static void __fastcall QuestsFXAddDenOfEvilMissiles(GAMEROOM *hRoom);
static void __fastcall QuestsFXOnCairnStones(void);
static void __fastcall QuestsFXOnDenOfEvilLight(void);
static void __fastcall QuestsFXOnHoradricStaff(void);
static void __fastcall QuestsFXOnTaintedSun(void);
static void __fastcall QuestsFXOnDiabloAppears(void);
static void __fastcall QuestsFXOnHellforge(void);
static void __fastcall QuestsFXOnDiabloDeathLight(void);

PFNQUESTTRIGGER sgapfnQuestTriggers[NUM_QUEST_TRIGGERS] =
	{
		QuestsFXOnDenOfEvilLight,
		QuestsFXOnCairnStones,
		NULL,
		QuestsFXOnHoradricStaff,
		NULL,
		NULL,
		QuestsFXOnTaintedSun,
		NULL,
		NULL,
		NULL,
		NULL,
		NULL,
		QuestsFXOnDiabloAppears,
		QuestsFXOnDiabloDeathLight,
		QuestsFXOnHellforge,
};

void __fastcall QuestsFXStartLight(int nRise, int nHold, int nFall, int nLevel)
{
	int i;

	for (i = 0; i < (int)(sizeof(QUESTFXLIGHT) / sizeof(DWORD)); i++)
		((DWORD *)&sgtQuestLight)[i] = 0;
	sgtQuestLight.nRiseFrames = nRise;
	sgtQuestLight.nFallFrames = nFall;
	sgtQuestLight.nTotalFrames = nRise + nHold + nFall;
	sgtQuestLight.dwActive = 1;
	sgtQuestLight.nHoldFrames = nHold;
	sgtQuestLight.nLevelId = nLevel;
}

static void __fastcall QuestsFXOnCairnStones(void)
{
	UNIT *ptPlayer, *ptObject;
	DWORD hRoom;
	int nX, nY, nHold;
	const MISSILESTXT *ptMissile;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(hRoom, 2, 17);
	if (!ptObject)
		return;
	nX = D2CommonUnitGetX(ptObject);
	nY = D2CommonUnitGetY(ptObject);
	MissileSpawnAtPosition(ptPlayer, MISSILE_CAIRNSTONES, nX, nY, 1);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_CAIRNSTONES);
	nHold = ptMissile->Range - 2 * ptMissile->Param1;
	QuestsFXStartLight(ptMissile->Param1, nHold, ptMissile->Param1, LEVEL_ACT_1_WILDERNESS_3);
}
static void __fastcall QuestsFXOnDenOfEvilLight(void)
{
	sgnDenOfEvilLightFrame = 0;
}

static void __fastcall QuestsFXOnHoradricStaff(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	DWORD hRoom;
	int nX, nY;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(hRoom, 2, 152);
	if (!ptObject)
		return;
	SoundSongScheduleQuest(3582, 0, 725, 1, 0, 0, 0);
	nX = D2CommonUnitGetX(ptObject);
	nY = D2CommonUnitGetY(ptObject);
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_HORADRICSTAFF, nX, nY, 1);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 0, 0, 40);
		ParticleSetSpeed(ptMissile, 0, 0, 512, 0);
		ParticleSetEnd(ptMissile, 0, 0, 70);
		ParticleSetEndFromBelow(ptMissile, 1);
	}
	GfxUnitAddOverlay(ptObject, 181, 2, 0, 0, 0, 0, 0);
	GfxLoadMonsterClassSets(211, 1);
}

static void __fastcall QuestsFXOnTaintedSun(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	DWORD hRoom;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(hRoom, 2, 149);
	if (!ptObject)
		return;
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_TAINTEDSUNCONTROL, D2CommonUnitGetX(ptObject), D2CommonUnitGetY(ptObject), 1);
	if (ptMissile)
		MissileSetScratchSecond(ptMissile, ptObject->dwId);
}

static void __fastcall QuestsFXOnDiabloAppears(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	int nX, nY;

	sgfDiabloLight = 1;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	if (D2CommonDungeonRoomGetLevelId(hRoom) != 108)
		return;
	nX = D2CommonUnitGetX(ptPlayer);
	nY = D2CommonUnitGetY(ptPlayer);
	MissileSpawnAtPosition(ptPlayer, MISSILE_DIABLO_APPEARS, nX, nY, 1);
	GfxLoadMonsterClassSets(243, 1);
}

static void __fastcall QuestsFXOnHellforge(void)
{
	UNIT *ptPlayer, *ptObject, *ptMissile;
	DWORD hRoom;
	int nX, nY;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	hRoom = UnitGetPathRoom(ptPlayer);
	if (!hRoom)
		return;
	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(hRoom, 2, 376);
	if (!ptObject)
		return;
	SoundSongScheduleQuest(3581, 0, 350, 0, 0, 0, 0);
	SoundInstCreateOrReuse(29, ptObject, 0, 0, 0);
	nX = D2CommonUnitGetX(ptObject);
	nY = D2CommonUnitGetY(ptObject);
	ptMissile = MissileSpawnAtPosition(ptPlayer, MISSILE_HFCONTROL, nX, nY, 1);
	if (!ptMissile)
		return;
	MissileSetScratchFirst(ptMissile, ptObject->dwId);
	MissileSetScratchSecond(ptMissile, 0);
}

static void __fastcall QuestsFXOnDiabloDeathLight(void)
{
	DWORD dwTime;

	dwTime = AsyncDataGetTime();
	sgnDiabloLightFrame = 0;
	sgdwGameEndsTime = dwTime + 90;
}

void __fastcall QuestsFX10022e20(int eTrigger)
{
	PFNQUESTTRIGGER pfnTrigger;

#line 322
	D2ASSERT(eTrigger < 32);
#line 323
	D2ASSERT(eTrigger < NUM_QUEST_TRIGGERS);
	sgdw10139458 |= 1 << eTrigger;
	pfnTrigger = sgapfnQuestTriggers[eTrigger];
	if (pfnTrigger)
		pfnTrigger();
}

void __fastcall QuestsFXOnBloodravenDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 284;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
		MissileSetScratchFirst(ptMissile, 50);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 296;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
	tArgs.dwMissile = 293;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnCountessDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptObject, *ptMissile;
	int nX, nY;

	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), 2, 371);
	if (ptObject)
	{
		nX = D2CommonUnitGetX(ptObject);
		nY = D2CommonUnitGetY(ptObject);
	}
	else
	{
		nX = D2CommonUnitGetX(ptUnit) - 15;
		nY = D2CommonUnitGetY(ptUnit) - 15;
	}
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1056;
	tArgs.dwMissile = 291;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
	ptMissile = MissileSpawnAtPosition(ptUnit, MISSILE_TOWERCHESTSPAWNER, nX, nY, 1);
	if (ptMissile)
		MissileSetScratchSecond(ptMissile, 0);
}

void __fastcall QuestsFXOnCompellingOrbDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptObject, *ptMissile;
	int nX, nY;

	ptObject = (UNIT *)UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptUnit), 2, 386);
	if (ptObject)
	{
		SoundSongScheduleQuest(3579, 0, 350, 0, 0, 0, 0);
		nX = D2CommonUnitGetX(ptObject);
		nY = D2CommonUnitGetY(ptObject);
	}
	else
	{
		nX = D2CommonUnitGetX(ptUnit) - 15;
		nY = D2CommonUnitGetY(ptUnit) - 15;
	}
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1056;
	tArgs.dwMissile = 368;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nDX = nX;
	tArgs.nDY = nY;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile && ptObject)
		MissileSetScratchFirst(ptMissile, ptObject->dwId);
}

void __fastcall QuestsFXOnMephistoDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 299;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		MissileSetScratchFirst(ptMissile, 75);
		MissileSetScratchSecond(ptMissile, 75);
	}
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = ptUnit;
	tArgs.nLevel = 1;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.dwMissile = 358;
	MissileSpawnFromArgs(&tArgs);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 306;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnAndarielDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 307;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnRadamentDeath(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_RADAMENTDEATH, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
}

void __fastcall QuestsFXOnMaggotQueenSequence(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_QUEENDEATHCENTER, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
}

void __fastcall QuestsFXOnDurielDeath(UNIT *ptUnit)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetControlUnit();
	MissileSpawnAtPosition(ptPlayer, MISSILE_DURIELDEATHCONTROL, D2CommonUnitGetX(ptUnit), D2CommonUnitGetY(ptUnit), 1);
}

void __fastcall QuestsFXOnIzualDeath(UNIT *ptUnit)
{
	CMISSILEARGS tArgs;

	SoundSongScheduleQuest(3583, 0, 250, 0, 0, 0, 0);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwMissile = 379;
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
}

void __fastcall QuestsFXOnDiabloDeath(UNIT *ptUnit)
{
	sgdwDiabloId = ptUnit->dwId;
}

int __fastcall QuestsFXGetRoomLight(DWORD hRoom, BYTE *pbRed, BYTE *pbGreen, BYTE *pbBlue)
{
	int nLevel;

	nLevel = (int)D2CommonDungeonRoomGetLevelId(hRoom);
	if (nLevel != 8)
	{
		if (nLevel > 106 && nLevel <= 108)
		{
			if (sgfDiabloLight && sgnDiabloLightFrame == -1)
			{
				*pbRed = 255;
				*pbGreen = 64;
				*pbBlue = 48;
				return 160;
			}
			return 0;
		}
		*pbRed = sgtQuestLight.bRed;
		*pbGreen = sgtQuestLight.bGreen;
		*pbBlue = sgtQuestLight.bBlue;
		return sgtQuestLight.nIntensity;
	}
	if (!sgfDenOfEvilLightDone && QuestsGetState(0, 1))
	{
		*pbRed = 255;
		*pbGreen = 64;
		*pbBlue = 48;
		if (sgnDenOfEvilLightFrame == -1)
			return 80;
		return (int)(__int64)(QuestsFXCosine((sgnDenOfEvilLightFrame << 7) / 30) * 80.0f);
	}
	return 0;
}

void __fastcall QuestsFXUpdateNewRoom(GAMEROOM *hRoom)
{
#line 638
	D2ASSERT(hRoom);
	if (D2CommonDungeonRoomGetLevelId(hRoom) == 8 && sgfDenOfEvilLightDone)
		QuestsFXAddDenOfEvilMissiles(hRoom);
}

static void __fastcall QuestsFXAddDenOfEvilMissiles(GAMEROOM *hRoom)
{
	UNIT *ptPlayer;
	CMISSILEARGS tArgs;
	GAMERECT atCoords[2];
	int nMade, nTry;
	int nX, nY;
	DWORD *pSeed;

	ptPlayer = UnitGetControlUnit();
	if (!ptPlayer)
		return;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 8195;
	tArgs.hSource = ptPlayer;
	tArgs.nLevel = 1;
	tArgs.dwMissile = 287;
	D2CommonDungeonRoomCopyRects(hRoom, atCoords);
	nMade = 0;
	pSeed = &ptPlayer->tSeed;
	for (nTry = 0; nMade < 3; nTry++)
	{
		if (nTry >= 25)
			break;
		nX = atCoords[0].nX + (atCoords[0].nWidth ? (int)SeedRand(pSeed, atCoords[0].nWidth) : 0);
		nY = atCoords[0].nY + (atCoords[0].nHeight ? (int)SeedRand(pSeed, atCoords[0].nHeight) : 0);
		tArgs.nX = nX;
		tArgs.nY = nY;
		if (!CollisnTestPoint(hRoom, nX, nY, 5))
			MissileSpawnFromArgs(&tArgs);
		else
			nMade--;
		nMade++;
	}
}

void __fastcall QuestsFXUpdate(void)
{
	int nIntensity;
	int nStep;
	DWORD hRoom;
	int nLevel;
	GAMEROOM *ptRoom;

	if (sgtQuestLight.dwActive)
	{
		EnvGetColor(ghAct, &sgtQuestLight.bRed, &sgtQuestLight.bGreen, &sgtQuestLight.bBlue);
		nIntensity = EnvGetIntensity(ghAct);
		if (sgtQuestLight.nFrame < sgtQuestLight.nRiseFrames)
		{
			sgtQuestLight.nIntensity = (int)(__int64)((QUESTSFXX87)QuestsFXCosine(sgtQuestLight.nAngle) * nIntensity);
			nStep = 128;
			sgtQuestLight.nAngle += nStep / sgtQuestLight.nRiseFrames;
		}
		else if (sgtQuestLight.nFrame >= sgtQuestLight.nTotalFrames - sgtQuestLight.nFallFrames)
		{
			sgtQuestLight.nIntensity = (int)(__int64)((QUESTSFXX87)QuestsFXCosine(sgtQuestLight.nAngle) * nIntensity);
			nStep = -128;
			sgtQuestLight.nAngle += nStep / sgtQuestLight.nRiseFrames;
		}
		sgtQuestLight.nFrame++;
		hRoom = UnitGetControlRoom();
		nLevel = 0;
		if (hRoom)
			nLevel = (int)D2CommonDungeonRoomGetLevelId(hRoom);
		if (sgtQuestLight.nFrame > sgtQuestLight.nTotalFrames || nLevel != sgtQuestLight.nLevelId)
		{
			memset(&sgtQuestLight, 0, sizeof(sgtQuestLight));
		}
	}
	if (!sgfDenOfEvilLightDone && sgnDenOfEvilLightFrame != -1)
	{
		sgnDenOfEvilLightFrame++;
		if (sgnDenOfEvilLightFrame >= 30)
		{
			sgfDenOfEvilLightDone = 1;
			for (ptRoom = (GAMEROOM *)DungeonActGetFirstRoom(ghAct); ptRoom; ptRoom = ptRoom->ptActNext)
			{
				if (D2CommonDungeonRoomGetLevelId(ptRoom) == 8)
					QuestsFXAddDenOfEvilMissiles(ptRoom);
			}
		}
	}
	if (sgfDiabloLight && sgnDiabloLightFrame != -1)
	{
		sgnDiabloLightFrame++;
		if (sgnDiabloLightFrame >= 30)
		{
			sgfDiabloLight = 0;
			sgnDiabloLightFrame = -1;
		}
	}
}

void __fastcall QuestsFXDrawGameEndsText(void)
{
	int nNow;
	UNIT *ptUnit;
	DWORD dwFont;
	int nX;
	int nLeft;

	nNow = (int)AsyncDataGetTime();
	if (!sgdwGameEndsTime || (int)sgdwGameEndsTime <= nNow)
		return;
	ptUnit = UnitGetFromId(sgdwDiabloId, UNIT_MONSTER);
	if (ptUnit && ptUnit->dwMode != 12 && (int)sgdwGameEndsTime - 70 > nNow)
		return;
	Unicode wszText[256];
	nLeft = sgdwGameEndsTime - nNow;
	D2LangUnicodesprintf(256, (DWORD)wszText, (DWORD)D2LangStrGetStringByIndex(5097), nLeft);
	dwFont = D2WinFontSet(13);
	nX = 320 - D2WinFontGetTextWidth(wszText) / 2;
	D2WinFontDrawText(wszText, nX, 375, 9, 1);
	D2WinFontSet(dwFont);
}

void __fastcall QuestsFXInit(void)
{

	sgnDenOfEvilLightFrame = -1;
	sgfDenOfEvilLightDone = 0;
	sgfDiabloLight = 0;
	sgdwGameEndsTime = 0;
	sgdwDiabloId = 0xFFFFFFFF;
	memset(&sgtQuestLight, 0, sizeof(sgtQuestLight));
}

void __fastcall QuestsFXSetGameEndsTime(int nSeconds)
{
	if (nSeconds && nSeconds > 0 && !sgdwGameEndsTime)
		sgdwGameEndsTime = AsyncDataGetTime() + nSeconds;
}
