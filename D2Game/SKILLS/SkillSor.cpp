#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillSor.cpp"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../GAME/Event.h"
#include "../ITEMS/ItemMode.h"
#include "../MISSILES/MissMode.h"
#include "../MISSILES/Missiles.h"
#include "../OBJECTS/ObjMode.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "SkillAma.h"
#include "Skills.h"
#include "SkillSor.h"

#define SKILL_SORCERESS_START	36
#define NUM_SORCERESS_SKILLS	30
#define MONSTER_HYDRA2			352
#define MONSTER_HYDRA3			353
#define STATE_FROZENARMOR		10
#define STATE_INFERNO			12
#define STATE_BLAZE				13
#define STATE_ENCHANT			16
#define STATE_CHILLINGARMOR		20
#define STATE_ENERGYSHIELD		30
#define STATE_THUNDERSTORM		38
#define STATE_THUNDERSTRUCK		39
#define STATE_FIREMASTERY		71
#define STATE_LIGHTNINGMASTERY	72
#define STATE_SHIVERARMOR		88
#define NUM_ARMOR_STATES		3
#define EVENT_PERIODIC			8
#define EVENT_STATEEND			12
#define MISSFLAG_POSITION		1
#define MISSFLAG_TARGETABS		32
#define MISSFLAG_RANGE			32768
#define UNIT_PLAYER				0
#define UNIT_MONSTER			1
#define UNIT_OBJECT				2
#define UNIT_MISSILE			3
#define UNIT_ITEM				4
#define PLAYERCLASS_SORCERESS	1

static const DWORD sganArmorStates[NUM_ARMOR_STATES] =
{
	STATE_FROZENARMOR, STATE_SHIVERARMOR, STATE_CHILLINGARMOR,
};

static inline void SkillsSorRemoveArmors(UNIT *hUnit)
{
	STATLIST *hList;
	int i;

	for (i = 0; i < NUM_ARMOR_STATES; i++)
	{
		hList = (STATLIST *)StatsFindListByState(hUnit, sganArmorStates[i]);
		if (hList)
		{
			StatsUnitUnlinkList(hUnit, hList);
			StatsListFree(hList);
		}
	}
}

BOOL __fastcall SkillsInferno(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile)
{
	MISSILECREATE tCreate;
	int nX;
	int nY;
	int nRange;
	int nDelay;
	int i;

	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	nRange = SkillsCalcParamOneByLevel(nSkillId, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_RANGE | MISSFLAG_TARGETABS;
	tCreate.eMissile = nMissile;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.nRange = nRange >> 1;
	MissilesCreate(ptGame, &tCreate);
	if (hUnit->eType != UNIT_MONSTER)
	{
		UnitSetAnimSequencePos(hUnit, 8);
		hUnit->nAnimLength = 1280;
	}
	else
	{
		UnitGetX(hUnit);
		UnitGetY(hUnit);
		hUnit->nAnimPos = 2816;
		if (ptGame->nFrame < (int)SkillsGetNodeScratchC((SKILL *)UnitGetSkillThirdCached(hUnit)) && StatsGetState(hUnit, STATE_INFERNO))
		{
			EventRemoveByType(ptGame, hUnit, 1);
			EventAdd(ptGame, hUnit, 0, ptGame->nFrame + 2);
		}
		else
		{
			switch (MonsterUnitGetTypeLocalIndex(hUnit))
			{
			default:
				nDelay = 1;
				break;
			case MONSTER_IRON_WOLF:
				nDelay = 7;
				break;
			case MONSTER_RATMANSHAMAN:
				nDelay = 14;
				break;
			case MONSTER_DIABLO:
				nDelay = 6;
				break;
			}
			StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 0);
			EventRemoveByType(ptGame, hUnit, 0);
			EventAdd(ptGame, hUnit, 1, ptGame->nFrame + nDelay);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsInfernoUse(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsInferno(ptGame, hUnit, SKILL_INFERNO, nLevel, MISSILE_INFERNOFLAME1);
}

BOOL __fastcall SkillsSorInfernoStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel, int nMissile)
{
	STATLIST *hState;
	int nEnd;

	if (hUnit->eType == UNIT_MONSTER)
		SkillsSetNodeScratchC((SKILL *)UnitGetSkillThirdCached(hUnit), ptGame->nFrame + 20);
	hState = (STATLIST *)StatsFindListByState(hUnit, STATE_INFERNO);
	if (!hState)
	{
		nEnd = ptGame->nFrame + 20;
		hState = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hUnit->eType, hUnit->dwId);
		if (!hState)
			return FALSE;
		EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd);
		StatsUnitLinkList(hUnit, hState);
		StatsSetListRemoveCallback(hState, SkillsInfernoEnd);
		StatsSetListState(hState, STATE_INFERNO);
		StatsUnitSetActiveStateBit(hUnit, STATE_INFERNO, 1);
		return TRUE;
	}
	UnitSetAnimSequencePos(hUnit, 8);
	hUnit->nAnimLength = 1280;
	nEnd = ptGame->nFrame + 6;
	StatsSetListEndFrame(hState, nEnd);
	EventAdd(ptGame, hUnit, EVENT_STATEEND, nEnd);
	SkillsInferno(ptGame, hUnit, nSkillId, nLevel, nMissile);
	return TRUE;
}

void __fastcall SkillsInfernoEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	hUnit->dwFlags0 |= 64;
}

BOOL __fastcall SkillsInfernoStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!StatsGetState(hUnit, STATE_INFERNO) && !SkillsSpendMana(hUnit, (int)SkillsGetTypeParamThree(SKILL_INFERNO) << 8))
		return FALSE;
	return SkillsSorInfernoStart(ptGame, hUnit, SKILL_INFERNO, nLevel, MISSILE_INFERNOFLAME1);
}

BOOL __fastcall SkillsFrozenArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	int i;

	SkillsSorRemoveArmors(hUnit);
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_FROZEN_ARMOR;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamThreeByLevel(SKILL_FROZEN_ARMOR, nLevel);
	tData.dwStatId = 171;
	tData.nStatValue = SkillsCalcParamOneByLevel(SKILL_FROZEN_ARMOR, nLevel);
	tData.dwState = STATE_FROZENARMOR;
	return (BOOL)SkillsSetState(&tData);
}

void __fastcall SkillsFrozenArmorHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	DAMAGE tDamage;
	int nSkill;
	int nLevel;
	int i;

	if (hTarget->eType != UNIT_PLAYER && hTarget->eType != UNIT_MONSTER)
		return;
	if (hUnit->eType)
		nSkill = SKILL_MONFROZENARMOR;
	else
		nSkill = SKILL_FROZEN_ARMOR;
	nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, nSkill), 1);
	if (!nLevel)
		return;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFreezeLength = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	UnitAddAnimOverlay(hUnit, 42, 0);
}

BOOL __fastcall SkillsShiverArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	int i;

	SkillsSorRemoveArmors(hUnit);
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_SHIVER_ARMOR;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamThreeByLevel(SKILL_SHIVER_ARMOR, nLevel);
	tData.dwStatId = 171;
	tData.nStatValue = SkillsCalcParamOneByLevel(SKILL_SHIVER_ARMOR, nLevel);
	tData.dwState = STATE_SHIVERARMOR;
	return (BOOL)SkillsSetState(&tData);
}

WORD __fastcall SkillsShiverArmorHit(GAME *ptGame, UNIT *hUnit, UNIT *hTarget  )
{
	DAMAGE tDamage;
	SKILL *ptSkill;
	int nLevel;
	int i;

	ptSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_SHIVER_ARMOR);
	if (!ptSkill)
		return 0;
	nLevel = (int)SkillsCalcNodeLevel(hUnit, ptSkill, 1);
#line 319
	D2ASSERT(hTarget);
	memset(&tDamage, 0, sizeof(tDamage));
	SkillsElemDamage(hUnit, &tDamage, SKILL_SHIVER_ARMOR, nLevel);
	tDamage.dwHitClass = 61;
	tDamage.dwFixedHitClass = 1;
	tDamage.wFlags = 16385;
	SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
	SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
	UnitAddAnimOverlay(hUnit, 43, 0);
	return tDamage.wFlags;
}

BOOL __fastcall SkillsTeleport(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;

	SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomGetLevelId(hRoom) == 73 && UnitTestLineBlockedToPoint(hUnit, nX, nY, 2052))
		return FALSE;
	return SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
}

BOOL __fastcall SkillsMeteor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!SkillsTargetSpotIsFree(ptGame, hUnit, MISSILE_METEORCENTER))
		return FALSE;
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, MISSILE_METEORCENTER, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsThunderStormStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *ptSkill;

	ptSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_THUNDER_STORM);
	if (!ptSkill)
		return FALSE;
	SkillsSetNodeScratchC(ptSkill, 0xFFFFFFFF);
	SkillsSetNodeScratchD(ptSkill, 1);
	EventRemoveByType(ptGame, hUnit, EVENT_PERIODIC);
	return TRUE;
}

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);

BOOL __fastcall SkillsThunderStorm(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData2;
	SKILLSTXT *ptSkillsTxt;
	SKILL *ptSkill;
	UNIT *hTarget;
	UNIT *hMissile;
	int nPercent;
	int i;

	ptSkill = (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_THUNDER_STORM);
	if (!ptSkill)
		return FALSE;
	if (StatsGetState(hUnit, STATE_THUNDERSTORM) && !SkillsGetNodeScratchD(ptSkill))
	{
		hTarget = SkillsFindNext(ptGame, hUnit, SkillsGetNodeScratchC(ptSkill), 15, 0);
		if (hTarget)
		{
			if (!hUnit || (!DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hUnit)) && !DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hTarget))))
			{
				hMissile = SkillsCreateMissileAt(ptGame, hUnit, nLevel, MISSILE_THUNDERSTORM1, (int)UnitGetX(hTarget), (int)UnitGetY(hTarget));
				if (hMissile)
				{
					MissModeCollide(ptGame, hMissile, hTarget, TRUE);
					SUnitMsgSkillEvent(hUnit, hTarget, SKILL_THUNDER_STORM, nLevel, 0, 0, 0);
				}
			}
			SkillsSetNodeScratchC(ptSkill, hTarget->dwId);
		}
		else
			SkillsSetNodeScratchC(ptSkill, 0xFFFFFFFF);
	}
	else
	{
		memset(&tData2, 0, sizeof(tData2));
		tData2.hSource = hUnit;
		tData2.hTarget = hUnit;
		tData2.nSkill = SKILL_THUNDER_STORM;
		tData2.nLevel = nLevel;
		tData2.nDuration = SkillsCalcParamOneByLevel(SKILL_THUNDER_STORM, nLevel);
		tData2.dwStatId = 31;
		tData2.nStatValue = 0;
		tData2.dwState = STATE_THUNDERSTORM;
		SkillsSetState(&tData2);
	}
	SkillsSetNodeScratchD(ptSkill, 0);
	ptSkillsTxt = (SKILLSTXT *)DataTblsGetSkill(SKILL_THUNDER_STORM);
	nPercent = 100 - SkillsCalcCurveValue(nLevel, ptSkillsTxt->Param[4], ptSkillsTxt->Param[5]);
	EventAdd(ptGame, hUnit, EVENT_PERIODIC, ptSkillsTxt->Param[3] * nPercent / 100 + ptSkillsTxt->Param[2] + ptGame->nFrame);
	return TRUE;
}

BOOL __fastcall SkillsEnergyShield(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	int i;

	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_ENERGY_SHIELD;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamOneByLevel(SKILL_ENERGY_SHIELD, nLevel);
	tData.dwStatId = 31;
	tData.nStatValue = 0;
	tData.dwState = STATE_ENERGYSHIELD;
	SkillsSetState(&tData);
	return TRUE;
}

BOOL __fastcall SkillsBlizzard(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!SkillsTargetSpotIsFree(ptGame, hUnit, MISSILE_BLIZZARDCENTER))
		return FALSE;
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, MISSILE_BLIZZARDCENTER, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsChillingArmor(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	STATLIST *hList;
	int i;

	SkillsSorRemoveArmors(hUnit);
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_CHILLING_ARMOR;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamThreeByLevel(SKILL_CHILLING_ARMOR, nLevel);
	tData.dwStatId = 171;
	tData.nStatValue = SkillsCalcParamOneByLevel(SKILL_CHILLING_ARMOR, nLevel);
	tData.dwState = STATE_CHILLINGARMOR;
	hList = (STATLIST *)SkillsSetState(&tData);
	if (hList)
		StatsListSetValueB(hList, 168, nLevel);
	return (BOOL)hList;
}

BOOL __fastcall SkillsHydraStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *hRoom;
	int nX;
	int nY;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomIsTown((DUNGEONROOM *)hRoom))
		return FALSE;
	else
		return TRUE;
}

BOOL __fastcall SkillsHydra(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSUMMON tSummon;
	int anClass[3];
	int anOffsetX[3];
	int anOffsetY[3];
	UNIT *hPet;
	void *hRoom;
	SKILL *hSkill;
	int nMastery;
	BOOL bResult;
	int nX;
	int nY;
	int nEnd;
	int i;

	anClass[0] = MONSTER_HYDRA;
	anClass[1] = MONSTER_HYDRA2;
	anClass[2] = MONSTER_HYDRA3;
	anOffsetX[0] = -1;
	anOffsetX[1] = 0;
	anOffsetX[2] = 1;
	anOffsetY[0] = -1;
	anOffsetY[1] = 0;
	anOffsetY[2] = -1;
	hRoom = UnitGetPathRoom(hUnit);
	if (!hRoom)
		return FALSE;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return FALSE;
	hRoom = (void *)(GAMEROOM *)DungeonFindRoomGame(hRoom, nX, nY);
	if (!hRoom)
		return FALSE;
	if (DungeonRoomIsTown(hRoom))
		return FALSE;
	nEnd = SkillsCalcParamOneByLevel(SKILL_HYDRA, nLevel) + ptGame->nFrame;
	memset(&tSummon, 0, sizeof(tSummon));
	tSummon.dwFlags |= 1;
	tSummon.hOwner = hUnit;
	tSummon.dwAiKind = 0;
	tSummon.dwMode = 9;
	tSummon.dwPetType = 0;
	bResult = FALSE;
	for (i = 0; i < 3; i++)
	{
		tSummon.dwClassId = anClass[i];
		tSummon.nX = anOffsetX[i] + nX;
		tSummon.nY = anOffsetY[i] + nY;
		hPet = SkillsSummon(ptGame, &tSummon);
		if (hPet)
		{
			if (StatsGetState(hUnit, STATE_FIREMASTERY))
			{
				hSkill = (SKILL *)SkillsFindByKey(hUnit, SKILL_FIRE_MASTERY, -1);
				if (hSkill)
				{
					nMastery = (int)SkillsCalcNodeLevel(hUnit, (void *)hSkill, 1);
					SkillsSetLevel(hPet, SKILL_FIRE_MASTERY, nMastery, 1);
				}
			}
			bResult = TRUE;
			if (((MONSTERDATA *)hPet->uTypeData)->ptAi)
				AiSetParams(((MONSTERDATA *)hPet->uTypeData)->ptAi, nEnd, -666, -666);
			if (hUnit->eType == UNIT_MONSTER)
				SUnitSetAlignment(hPet, 2, TRUE);
		}
	}
	return bResult;
}

BOOL __fastcall SkillsFrozenOrb(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hMissile;

	hMissile = SkillsCreateMissile(ptGame, MISSILE_FROZENORB, hUnit, nLevel, 0, 0, 0, 0, 0);
	if (hMissile)
		MissileSetScratchFirst(hMissile, 0);
	return TRUE;
}

BOOL __fastcall SkillsSorNova(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_NOVA, nLevel, MissileTblsGetVel(MISSILE_NOVA));
	return TRUE;
}

void __fastcall SkillsChargedBoltModify(UNIT *hMissile, DWORD dwArg)
{
	PATH *ptPath;
	int nRange;

	if (!hMissile)
		return;
	nRange = (int)MissileGetRange(hMissile);
	if (nRange >= 78)
	{
		nRange = 77;
		MissileSetRange(hMissile, nRange);
		MissileSetRangeLeft(hMissile, nRange);
	}
	ptPath = hMissile->ptPath;
	SeedSet(&hMissile->tSeed, PathGetTargetX(ptPath) + dwArg);
	PathSetType(ptPath, 10);
	PathSetDistMax(ptPath, nRange);
	PathCompute(ptPath, hMissile, 0);
}

BOOL __fastcall SkillsChargedBolt(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	int nCount;
	int i;
	int j;

	hUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamOneByLevel(SKILL_CHARGED_BOLT, nLevel);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = (int)UnitGetX(hUnit);
	tCreateMissile.nY = (int)UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = MISSILE_CHARGEDBOLT;
	tCreateMissile.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = (DWORD)i;
		if (SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
		{
#line 770
			D2ASSERT(tCreateMissile.nDX && tCreateMissile.nDY);
			MissilesCreate(ptGame, &tCreateMissile);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsBlaze(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	int i;

	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hUnit;
	tData.nSkill = SKILL_BLAZE;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcCurveParamOne(nLevel, SKILL_BLAZE);
	tData.dwStatId = 0xFFFFFFFF;
	tData.nStatValue = nLevel;
	tData.dwState = STATE_BLAZE;
	SkillsSetState(&tData);
	return TRUE;
}

void __fastcall SkillsBlazeStep(GAME *ptGame, UNIT *hUnit)
{
	MISSILECREATE tCreate;
	DUNGEONROOM *hRoom;
	int nLevel;
	int nX;
	int nY;
	int i;
	PATH *ptPath;

	ptPath = hUnit->ptPath;
	if (!StepTestSquareCrossed(ptPath))
		return;
	if (hUnit->eType == UNIT_MONSTER)
		nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_PRIMEBLAZE), 1);
	else
		nLevel = (int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_BLAZE), 1);
	hRoom = (DUNGEONROOM *)UnitGetPathRoom(hUnit);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	if (DungeonRoomIsTown(hRoom))
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = MISSILE_BLAZE;
	MissilesCreate(ptGame, &tCreate);
}

BOOL __fastcall SkillsFireWall(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	GAMEROOM *hRoom;
	int nCentreX;
	int nCentreY;
	int nDX;
	int nDY;
	int i;

	if (!SkillsTargetSpotIsFree(ptGame, hUnit, MISSILE_FIREWALLMAKER))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nCentreX = (int)UnitGetX(hTarget);
		nCentreY = (int)UnitGetY(hTarget);
	}
	else
	{
		nCentreX = (int)PathGetTargetX(hUnit->ptPath);
		nCentreY = (int)PathGetTargetY(hUnit->ptPath);
	}
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!DungeonRoomIsTown((DUNGEONROOM *)DungeonFindRoomGame(hRoom, nCentreX, nCentreY)))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = MISSFLAG_POSITION | MISSFLAG_TARGETABS;
		tCreate.hSource = hUnit;
		tCreate.nX = nCentreX;
		tCreate.nY = nCentreY;
		tCreate.nLevel = nLevel;
		tCreate.eMissile = MISSILE_FIREWALLMAKER;
		nDX = (int)UnitGetX(hUnit) - nCentreX;
		nDY = (int)UnitGetY(hUnit) - nCentreY;
		tCreate.nDX = nCentreX - nDY;
		tCreate.nDY = nDX + nCentreY;
		MissilesCreate(ptGame, &tCreate);
		tCreate.nDY = nCentreY - nDX;
		tCreate.nDX = nDY + nCentreX;
		MissilesCreate(ptGame, &tCreate);
		tCreate.eMissile = MISSILE_FIREWALL;
		tCreate.dwFlags = MISSFLAG_POSITION;
		tCreate.nDX = 0;
		tCreate.nDY = 0;
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

BOOL __fastcall SkillsEnchant(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tData;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget && !SUnitIsAlly(ptGame, hUnit, hTarget))
		hTarget = hUnit;
	if (!hTarget)
		hTarget = hUnit;
	memset(&tData, 0, sizeof(tData));
	tData.hSource = hUnit;
	tData.hTarget = hTarget;
	tData.nSkill = SKILL_ENCHANT;
	tData.nLevel = nLevel;
	tData.nDuration = SkillsCalcParamOneByLevel(SKILL_ENCHANT, nLevel);
	tData.dwStatId = 165;
	tData.nStatValue = nLevel;
	tData.dwState = STATE_ENCHANT;
	SkillsSetState(&tData);
	StatsUnitSetActiveStateValue(hTarget, STATE_ENCHANT, 1);
	return TRUE;
}

BOOL __fastcall SkillsChainLightning(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hMissile;
	DWORD dwCount;

	dwCount = SkillsCalcParamThreeByLevel(SKILL_CHAIN_LIGHTNING, nLevel) / 5;
	hUnit->dwFlags0 |= 64;
	hMissile = SkillsCreateMissile(ptGame, MISSILE_CHAINLIGHTNING, hUnit, nLevel, 0, 0, 0, 0, 0);
	if (hMissile)
		MissileSetScratchFirst(hMissile, dwCount);
	return TRUE;
}

BOOL __fastcall SkillsStaticField(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	GAMEROOM *pRoom;
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	DAMAGE tDamage;
	SKILLSTXT *ptSkill;
	int nX;
	int nY;
	int nRange;
	int nMin;
	int nPercent;
	int nDamage;
	int nStaticMin;
	int nLife;
	int nResist;
	int i;
	int j;

	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(SKILL_STATIC_FIELD);
#line 1010
	D2ASSERT(ptSkill);
	nRange = SkillsCalcParamOneByLevel(SKILL_STATIC_FIELD, nLevel);
	nPercent = ptSkill->Param[3];
	nMin = ptSkill->Param[2];
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1923;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	pRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	UnitFindsInit(ptGame->pMemPool, &tFind, pRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	nStaticMin = ((MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel))->StaticFieldMin;
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		if (!SUnitIsHostile(ptGame, hUnit, tFind.phUnitsArray[i]))
			continue;
		nLife = StatsUnitGetValue(tFind.phUnitsArray[i], 6);
		if (ptGame->fExpansion && nLife <= StatsUnitCalcMaxHp(tFind.phUnitsArray[i]) * nStaticMin / 100)
			continue;
		nDamage = ((nLife >> 8) * nPercent / 100) << 8;
		if (nDamage < nMin)
			nDamage = nMin;
		nResist = StatsUnitGetValue(tFind.phUnitsArray[i], 41);
		if (nResist < 0)
			nDamage = nDamage * 100 / (100 - nResist);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nLightningDamage = nDamage;
		tDamage.dwHitClass = 77;
		tDamage.dwFixedHitClass = 1;
		tDamage.wFlags = 16385;
		SUnitDmgApply(ptGame, hUnit, tFind.phUnitsArray[i], TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, tFind.phUnitsArray[i], &tDamage);
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return TRUE;
}

BOOL __fastcall SkillsTelekinesisStart(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	int nDistance;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	nDistance = (int)UnitGetProximityMetric(hUnit, hTarget);
	return nDistance <= (int)SkillsGetTypeParamOne(SKILL_TELEKINESIS);
}

BOOL __fastcall SkillsTelekinesis(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	BOOL bKnockBack;
	int nResult;
	int nPercent;
	int nRoll;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	nResult = 0;
	bKnockBack = FALSE;
	if (!hTarget)
		return FALSE;
	if (PlayerIsBusy(hUnit))
		return FALSE;
	hUnit->dwFlags0 |= 64;
	switch (hTarget->eType)
	{
	case UNIT_PLAYER:
	case UNIT_MONSTER:
		if (!SUnitIsHostile(ptGame, hUnit, hTarget))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hTarget)))
			return FALSE;
		if (DungeonRoomIsTown(UnitGetPathRoom(hUnit)))
			return FALSE;
		nRoll = (int)SeedRand(&hUnit->tSeed, 100);
		if (nRoll < (int)SkillsGetTypeParamTwo(SKILL_TELEKINESIS))
			bKnockBack = TRUE;
		memset(&tDamage, 0, sizeof(tDamage));
		SkillsElemDamage(hUnit, &tDamage, SKILL_TELEKINESIS, nLevel);
		if (tDamage.nLightningDamage && hUnit->eType == UNIT_PLAYER && hUnit->dwClassId == PLAYERCLASS_SORCERESS && StatsGetState(hUnit, STATE_LIGHTNINGMASTERY))
		{
			nPercent = SkillsCalcParamOneByLevel(SKILL_LIGHTNING_MASTERY, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LIGHTNING_MASTERY), 1));
			tDamage.nLightningDamage += tDamage.nLightningDamage * nPercent / 100;
		}
		if (bKnockBack)
			tDamage.wFlags = 9;
		SUnitDmgApply(ptGame, hUnit, hTarget, TRUE, &tDamage);
		SUnitDmgReact(ptGame, hUnit, hTarget, &tDamage);
		if (bKnockBack)
		{
			UnitAddAnimOverlay(hTarget, 148, 0);
			return TRUE;
		}
		break;
	case UNIT_ITEM:
		ITEMSModePickupToInventory(ptGame, hUnit, hTarget->dwId, &nResult);
		return TRUE;
	case UNIT_OBJECT:
		ObjectModeOperate(ptGame, hUnit, (WORD)hTarget->eType, hTarget->dwId);
		break;
	case UNIT_MISSILE:
	default:
		break;
	}
	return TRUE;
}

BOOL __fastcall SkillsFrostNova(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, MISSILE_FROSTNOVA, nLevel, MissileTblsGetVel(MISSILE_FROSTNOVA));
	return TRUE;
}

void __fastcall SkillsEnergyShieldAbsorb(UNIT *hAttacker, UNIT *hUnit, DAMAGE *ptDamage  )
{
	STATLIST *hList;
	int nPercent;
	int nDamage;
	int nMana;
	int nFactor;
	int nOverlay;

	nPercent = SkillsCalcCurveParamThree((int)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_ENERGY_SHIELD), 1), SKILL_ENERGY_SHIELD);
	nDamage = nPercent * ptDamage->nTotalDamage / 100;
	nMana = StatsUnitGetValue(hUnit, 8);
	nFactor = (int)SkillsGetTypeParamFive(SKILL_ENERGY_SHIELD);
	if (!nFactor)
		nFactor = 4;
	nDamage = min(nDamage, nMana * 4 / nFactor);
	ptDamage->nTotalDamage -= nDamage;
	nMana += nFactor * nDamage / -4;
#line 1240
	D2ASSERT(nMana >= 0);
	StatsUnitSetValue(hUnit, 8, nMana);
	if (hAttacker && hUnit && nDamage)
	{
		nOverlay = UnitSetPositionExtra(hUnit, (int)UnitGetX(hAttacker), (int)UnitGetY(hAttacker));
		nOverlay = (MonsterRegionLookupTableB(nOverlay & 255) & 255) + 87;
		UnitAddAnimOverlay(hUnit, nOverlay, 0);
	}
	if (nMana)
		return;
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_ENERGYSHIELD);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
		return;
	}
	StatsUnitSetActiveStateBit(hUnit, STATE_ENERGYSHIELD, 0);
}

void __fastcall SkillsFireMasteryDamage(UNIT *hUnit, DAMAGE *ptDamage)
{
	int nPercent;

	if (!ptDamage->nFireDamage)
		return;
	if (!StatsGetState(hUnit, STATE_FIREMASTERY))
		return;
	nPercent = SkillsCalcParamOneByLevel(SKILL_FIRE_MASTERY, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_FIRE_MASTERY), 1));
	ptDamage->nFireDamage += ptDamage->nFireDamage * nPercent / 100;
}

void __fastcall SkillsLightningMasteryDamage(UNIT *hUnit, DAMAGE *ptDamage)
{
	int nPercent;

	if (!ptDamage->nLightningDamage)
		return;
	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit->dwClassId != PLAYERCLASS_SORCERESS)
		return;
	if (!StatsGetState(hUnit, STATE_LIGHTNINGMASTERY))
		return;
	nPercent = SkillsCalcParamOneByLevel(SKILL_LIGHTNING_MASTERY, SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKeyAnyItem(hUnit, SKILL_LIGHTNING_MASTERY), 1));
	ptDamage->nLightningDamage += ptDamage->nLightningDamage * nPercent / 100;
}

static SKILLCHART sgptSkillChart[NUM_SORCERESS_SKILLS] =
{
	{ NULL, NULL, MISSILE_FIREBOLT },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsChargedBolt, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_ICEBOLT },
	{ NULL, SkillsFrozenArmor, SKILLCHART_NOMISSILE },
	{ SkillsInfernoStart, SkillsInfernoUse, SKILLCHART_NOMISSILE },
	{ NULL, SkillsStaticField, SKILLCHART_NOMISSILE },
	{ SkillsTelekinesisStart, SkillsTelekinesis, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFrostNova, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_ICEBLAST },
	{ NULL, SkillsBlaze, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_FIREBALL },
	{ NULL, SkillsSorNova, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_LIGHTNINGBOLT },
	{ NULL, SkillsShiverArmor, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFireWall, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEnchant, SKILLCHART_NOMISSILE },
	{ NULL, SkillsChainLightning, SKILLCHART_NOMISSILE },
	{ NULL, SkillsTeleport, SKILLCHART_NOMISSILE },
	{ NULL, NULL, MISSILE_GLACIALSPIKE },
	{ NULL, SkillsMeteor, SKILLCHART_NOMISSILE },
	{ SkillsThunderStormStart, SkillsThunderStorm, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEnergyShield, SKILLCHART_NOMISSILE },
	{ NULL, SkillsBlizzard, SKILLCHART_NOMISSILE },
	{ NULL, SkillsChillingArmor, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ SkillsHydraStart, SkillsHydra, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsFrozenOrb, SKILLCHART_NOMISSILE },
	{ NULL, NULL, SKILLCHART_NOMISSILE },
};

BOOL __fastcall SkillsSorStart(GAME *ptGame, UNIT *hUnit, int nSkillId  , int nLevel)
{
#line 1397
	D2ASSERT(nSkillId >= SKILL_SORCERESS_START);
#line 1398
	D2ASSERT(nSkillId - SKILL_SORCERESS_START < NUM_SORCERESS_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_SORCERESS_START].pfnStart) {
#line 1405
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSkillId - SKILL_SORCERESS_START].pfnStart), "sgptSkillChart[ nSkillId - SKILL_SORCERESS_START ].pfnStart");
		if (sgptSkillChart[nSkillId - SKILL_SORCERESS_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;

}

BOOL __fastcall SkillsSorUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
	MISSILESTXT *ptMissilesTxt;
	int nSorSkillId;

	nSorSkillId = nSkillId - SKILL_SORCERESS_START;
#line 1425
	D2ASSERT(nSorSkillId >= 0);
#line 1426
	D2ASSERT(nSorSkillId < NUM_SORCERESS_SKILLS);
	if (sgptSkillChart[nSorSkillId].pfnUse)
	{
#line 1430
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptSkillChart[nSorSkillId].pfnUse), "sgptSkillChart[nSorSkillId].pfnUse");
		if (sgptSkillChart[nSorSkillId].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nSorSkillId].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nSorSkillId].nMissile != SKILLCHART_NOMISSILE)
	{
		ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(sgptSkillChart[nSorSkillId].nMissile);
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nSorSkillId].nMissile, hUnit, nLevel, 0, 0, 0, 0, ptMissilesTxt->Qty);
		if (!sgptSkillChart[nSorSkillId].pfnStart)
			SkillsUseMana(ptGame, hUnit);
	}
	return TRUE;
}

void __fastcall SkillsChillingArmorHit(GAME *ptGame, UNIT *hMissile, UNIT *hUnit)
{
	MISSILECREATE tCreate;
	UNIT *hOwner;
	STATLIST *hList;
	int i;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	hList = (STATLIST *)StatsFindListByState(hUnit, STATE_CHILLINGARMOR);
	if (!hOwner || !hList)
		return;
	if (!SUnitIsHostile(ptGame, hUnit, hOwner))
		return;
	if (!((MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId))->ReturnFire)
		return;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_TARGETABS;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = (int)StatsListGetValueA(hList, 168);
	tCreate.eMissile = MISSILE_CHILLINGARMORBOLT;
	tCreate.nDX = (int)UnitGetX(hOwner);
	tCreate.nDY = (int)UnitGetY(hOwner);
	MissilesCreate(ptGame, &tCreate);
}
