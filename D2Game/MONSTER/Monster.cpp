#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\Monster.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../AI/AiThink.h"
#include "Monster.h"
#include "MonsterAI.h"
#include "MonsterMode.h"
#include "../PLAYER/Player.h"
#include "../QUESTS/QUESTS.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../UNIT/sunitproxy.h"
#include "../SKILLS/Skills.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"

#define UNIT_MONSTER		1
#define EVENT_RUN_AI		2
#define NUM_DIFFICULTY_LEVELS	3

MONSTERREGIONREF *__fastcall MonsterAllocRegionRef(GAME *ptGame)
{
	MONSTERREGIONREF *ptRef;
	int i;

#line 33
	ptRef = (MONSTERREGIONREF *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONSTERREGIONREF));
	for (i = 0; i < 3; i++)
		((DWORD *)ptRef)[i] = 0;
	return ptRef;
}

void __fastcall MonsterFreeRegionRef(GAME *ptGame, MONSTERREGIONREF *ptRef)
{
#line 41
	D2FREEPOOL(ptGame->pMemPool, ptRef);
}

void __fastcall MonsterRegionRefSetPrevMode(MONSTERREGIONREF *ptRef, DWORD dwValue)
{
	ptRef->dwPrevMode = dwValue;
}

int __fastcall MonsterRegionRefGetPrevMode(AIRECORDHEAD *ptRecord)
{
	return ptRecord->field_00;
}

void __fastcall MonsterRegionRefSetLevel(MONSTERREGIONREF *ptRef, DWORD dwLevelId)
{
	ptRef->dwLevelId = dwLevelId;
}

DWORD __fastcall MonsterRegionRefGetLevel(void *ptRef)
{
	return ((MONSTERREGIONREF *)ptRef)->dwLevelId;
}

BOOL __fastcall AiRecordTestFlags(AIRECORDHEAD *ptRecord, WORD wMask)
{
	if ((WORD)(ptRecord->wFlags & wMask))
		return TRUE;
	return FALSE;
}

static void MonsterSetupStats(GAME *ptGame, GAMEROOM *hRoom, MONPOPSLOT *ptSlot, UNIT *hUnit)
{
	int eClass;
	BYTE bComponent;
	MONSTERSCALE tScale;
	int nDifficulty;
	MONSTATSTXT *ptStats;
	int nExp;
	int nMin;
	int nRange;
	int nRoll;
	int nLife;
	int nRegen;
	void *hList;
	int i;

	eClass = hUnit->dwClassId;
	MonsterInitComponents(ptSlot, hUnit);
	if (eClass == 312)
	{
		bComponent = (BYTE)SeedRand(&hUnit->tSeed, 4);
		hUnit->abComponentVariations[10] = bComponent;
		hUnit->abComponentVariations[11] = bComponent;
	}
	else if (eClass == 311)
		hUnit->abComponentVariations[10] = (BYTE)SeedRand(&hUnit->tSeed, 4);
	MonsterGetScale(&tScale, ptGame, (GAMEROOM *)hRoom, (UNIT *)hUnit);
	ptStats = ((MONSTERDATA *)hUnit->uTypeData)->ptMonStats;
	nDifficulty = ptGame->bDifficultyLevel;
#line 142
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	StatsUnitAllocStats(hUnit, 0);
	StatsUnitSetValue(hUnit, 12, ptStats->Level[nDifficulty]);
	StatsUnitSetValue(hUnit, 31, ptStats->AC[nDifficulty]);
	StatsUnitSetValue(hUnit, 36, ptStats->DamageResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 37, ptStats->MagicResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 39, ptStats->FireResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 41, ptStats->LightResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 43, ptStats->ColdResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 45, ptStats->PoisonResist[nDifficulty]);
	StatsUnitSetValue(hUnit, 20, ptStats->bToBlock);
	StatsUnitSetValue(hUnit, 68, 100);
	StatsUnitSetValue(hUnit, 67, 75);
	StatsUnitSetValue(hUnit, 69, 100);
	nExp = ptStats->Exp[nDifficulty];
	StatsUnitSetValue(hUnit, 13, nExp + tScale.nExpPlayers * nExp / 100);
	nMin = ptStats->anMinHP[nDifficulty] << 8;
	nRange = (ptStats->MaxHP[nDifficulty] << 8) - nMin + 1;
	if (nRange)
		nRoll = (int)SeedRand(&hUnit->tSeed, nRange);
	else
		nRoll = 0;
	nLife = nMin + nRoll;
	nLife += tScale.nLifePlayers * nLife / 100;
	StatsUnitSetValue(hUnit, 7, nLife);
	StatsUnitSetValue(hUnit, 6, nLife);
	nRegen = ptStats->nDamageRegen * nLife >> 12;
	if (!nRegen)
		nRegen = 1;
	StatsUnitSetValue(hUnit, 74, nRegen);
	hList = (void *)StatsAllocList(ptGame->pMemPool, 1, 0, 1, hUnit->dwId);
	StatsUnitLinkList(hUnit, hList);
	if (ptStats->bInteract)
		hUnit->ptInventory = (INVENTORY *)SUnitProxyGetInventory(ptGame, eClass);
	switch (eClass) { case 291: case 357: case 417: case 418:
		hUnit->ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, hUnit->dwId, 1, eClass, 0); break; }
	UNIT8(hUnit)->ptSkills = (void *)SkillsAllocNode(ptGame->pMemPool);
	for (i = 0; i < 5; i++)
	{
		if (ptStats->Skill1[i])
			SkillsSetLevel(hUnit, ptStats->Skill1[i], tScale.nSkillBonus + ptStats->Skill1Lvl[i], 0);
	}
	MonsterUnitApplyChartEffects(hUnit, tScale.nSkillBonus);
	if (ptStats->bIsAtt)
		hUnit->dwFlags0 |= 4;
	if (ptStats->bPetIgnore)
		hUnit->dwFlags0 |= 1073741824;
}

void __fastcall MonsterInitUnit(GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit, DWORD dwUnitId)
{
	MONSTERDATA *ptData;
	MONPOPSLOT *ptSlot;

	hUnit->dwId = dwUnitId;
	hUnit->dwFlags0 |= 10;
	ptData = MonsterAICreate(ptGame);
	hUnit->uTypeData = ptData;
	ptData->ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	ptSlot = (MONPOPSLOT *)MonsterRegionFindOrAddSlot((MONPOPRECORD **)&ptGame->pMonRegions, hRoom, (BYTE *)hUnit);
	MonsterSetupStats(ptGame, hRoom, ptSlot, hUnit);
	EventUnitInit(ptGame, hUnit);
	AiThinkSet(ptGame, hUnit, ((MONSTERDATA *)hUnit->uTypeData)->ptAi, 0);
	((MONSTERREGIONREF *)ptData->pRegionRef)->dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (hUnit->dwMode && hUnit->dwMode != 12)
		QuestsAttachLevelQuest(ptGame, hUnit, hRoom, 1);
	else
		SUnitSetMode(ptGame, hUnit, hUnit->dwMode);
	SUnitResetAnim(hUnit);
}

void __fastcall MonsterStartMode(GAME *ptGame, UNIT *hUnit, DWORD dwX, DWORD dwY, DWORD dwUnused)
{
	int eMode;
	MONMODECHANGE tChange;

	eMode = hUnit->dwMode;
	PathSetVelocity(hUnit->ptPath, ((MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId))->nVelocity << 8);
	UnitUpdateAnimRate(hUnit);
	MonsterModeInit(hUnit, eMode, &tChange);
	tChange.nX = dwX;
	tChange.nY = dwY;
	MonsterModeSet(ptGame, &tChange, 1);
}

void __fastcall GameFreeMonsterUnits(GAME *ptGame)
{
	UNIT **phBucket;
	UNIT *hUnit;
	UNIT *hNext;
	int i;

	phBucket = ptGame->pUnitList[UNIT_MONSTER];
	for (i = 128; i; i--)
	{
		for (hUnit = *phBucket; hUnit; hUnit = hNext)
		{
			hNext = SUnitGetNextInList(hUnit);
			*phBucket = hNext;
			SUnitFree(ptGame, hUnit);
		}
		phBucket++;
	}
}

void __fastcall MonsterUnitFree(GAME *ptGame, UNIT *hUnit)
{
	MONSTATSTXT *ptMonStats;

	SUnitDmgFreeHeld(ptGame, hUnit);
	ptMonStats = (MONSTATSTXT *)MonsterTblsGetStats(hUnit->dwClassId);
	if (!ptMonStats->bInteract)
	{
		SUnitFreeInventory(ptGame, hUnit);
		INVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL;
	}
	switch (hUnit->dwClassId)
	{ case 291: case 357: case 417: case 418:
		SUnitFreeInventory(ptGame, hUnit);
		INVENTORYDestroy(hUnit->ptInventory);
		hUnit->ptInventory = NULL; break;
	}
	if (UNIT5(hUnit)->ptChatNode)
		ChatNodeFree(ptGame->pMemPool, UNIT5(hUnit)->ptChatNode);
	StatsUnitFreeStats(hUnit);
	SkillsFreeList(hUnit);
	if (hUnit->uTypeData)
		MonsterAIDestroy(ptGame, (MONSTERDATA *)hUnit->uTypeData);
	EventUnitFree(ptGame, hUnit);
}

extern void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget);
__inline void __fastcall MonsterClearTarget(GAME *ptGame, UNIT *hUnit, UNIT *hTarget)
{
	if (hTarget == SUnitGetTarget(ptGame, hUnit))
	{
		UnitSetTarget(hUnit, 0);
		PathSetTarget(hUnit->ptPath, 0);
	}
}

void __fastcall MonsterRestartAi(GAME *ptGame, UNIT *hUnit)
{
	DWORD dwClass;

	EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
	if (hUnit->dwMode == 1)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2);
	}
	else if (hUnit->dwMode == 12 || hUnit->dwMode == 0)
		return;
	dwClass = MonsterUnitGetTypeLocalIndex(hUnit);
	if (dwClass == 110 || dwClass == 136 || dwClass == 118 || dwClass == 247)
	{
		EventRemoveByType(ptGame, hUnit, EVENT_RUN_AI);
		EventAdd(ptGame, hUnit, EVENT_RUN_AI, ptGame->nFrame + 2);
	}
}

void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit)
{
	EventRemoveByType(ptGame, hUnit, 2);
	EventRemoveByType(ptGame, hUnit, 3);
}

struct MONSTERTWEAK
{
	int			nLife;
	int			nExp;
};
static const struct MONSTERTWEAK sgatMonsterTweaks[8] =
{
	{ 0, 0 }, { 100, 75 }, { 200, 150 }, { 275, 225 }, { 350, 275 }, { 425, 300 }, { 475, 325 }, { 525, 350 },
};
extern const int snDifficultyTweaks = sizeof(sgatMonsterTweaks) / sizeof(sgatMonsterTweaks[0]);

void __fastcall MonsterGetScale(MONSTERSCALE *ptScale, GAME *ptGame, GAMEROOM *hRoom, UNIT *hUnit)
{
	int nPlayersInGame;

	if (!ptScale)
		return;
	nPlayersInGame = PlayerCountAlive(ptGame);
	if (!nPlayersInGame)
		nPlayersInGame = 1;
#line 440
	D2ASSERT(nPlayersInGame > 0 && nPlayersInGame <= snDifficultyTweaks);
	ptScale->nLifePlayers = sgatMonsterTweaks[nPlayersInGame - 1].nLife;
	ptScale->nExpPlayers = sgatMonsterTweaks[nPlayersInGame - 1].nExp;
	ptScale->nSkillBonus =
		((MONDIFFICULTYTXT *)DataTblsGetDifficultyLevel(ptGame->bDifficultyLevel))->MonsterSkillBonus;
#line 447
	D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
	ptScale->nDifficulty = ptGame->bDifficultyLevel;
}

void __fastcall MonsterInitComponents(MONPOPSLOT *ptSlot, UNIT *hUnit)
{
	D2SEED *ptSeed;
	BYTE *pbVariation;
	BYTE *pb;
	BYTE bComponent;
	int nCount;
	int nRoll;
	DWORD dwCount;
	int k;
	DWORD dwK;
	int i;

#line 463
	D2ASSERT(hUnit);
#line 464
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	pbVariation = ptSlot->abVariations;
	ptSeed = &hUnit->tSeed;
	if (ptSlot)
	{
		for (bComponent = 0; bComponent < 16; bComponent++)
		{
			pb = pbVariation;
			nCount = 0;
			for (k = 3; k; k--, pb += 2)
				if (bComponent == *pb)
					nCount++;
			if (nCount)
				nRoll = (int)SeedRand(ptSeed, nCount);
			else
				nRoll = 0;
			for (pb = pbVariation, dwK = 0; dwK < 3; pb += 2, dwK++)
			{
				if (!nRoll && bComponent == *pb)
				{
					hUnit->abComponentVariations[bComponent] = pb[1];
					break;
				}
				if (bComponent == *pb)
					nRoll--;
			}
		}
		return;
	}
	for (k = 16, i = 0, pb = hUnit->abComponentVariations; k; k--, i++, pb++)
	{
		dwCount = MonsterRandGetComponentTableByte(hUnit, i);
		*pb = dwCount ? SeedRand(ptSeed, dwCount) : 0;
	}
}

BOOL __fastcall MonsterHasComponents(UNIT *hUnit)
{
	int i;

	for (i = 0; i < 16; i++)
	{
		if (hUnit->abComponentVariations[(BYTE)i])
			break;
	}
	if (i >= 16)
		return FALSE;
	return TRUE;
}

void __fastcall MonsterChangeClass(GAME *ptGame, UNIT *hUnit, DWORD dwClassId, DWORD dwMode)
{
	GAMEROOM *hRoom;
	DWORD dwUnitId;

#line 531
	D2ASSERT(hUnit);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	dwUnitId = hUnit->dwId;
	MonsterUnitFree(ptGame, hUnit);
	hUnit->dwClassId = dwClassId;
	MonsterInitUnit(ptGame, hRoom, hUnit, dwUnitId);
	UnitSetMode(hUnit, dwMode);
}

void __fastcall MonsterAddInitItem(GAME *ptGame, UNIT *hMonster, const void *ptInitItem, int nLevel, int nQuality)
{
	UNIT *hItem;
	int nItemId;
	BOOL fRet;

	if (!hMonster->ptInventory)
		hMonster->ptInventory = (INVENTORY *)INVENTORYCreate(ptGame->pMemPool, hMonster->dwId, 1, hMonster->dwClassId, 0);
	if (!ItemTblsFindItemByCode(((const INITITEM *)ptInitItem)->dwCode, &nItemId))
		return;
	hItem = ITEMSCreate(hMonster, nItemId, ptGame, 4, nQuality, 1, 1, nLevel, FALSE, 0, 0);
	ITEMSDataSetFlags(hItem, 4096, TRUE);
	ITEMSSetCategory(hItem, ((const INITITEM *)ptInitItem)->bLoc);
	if (((const INITITEM *)ptInitItem)->bLoc)
	{
		int nResult;

		fRet = ITEMSModeEquipCursorItem(ptGame, hMonster, hItem->dwId, ITEMSGetCategory(hItem), TRUE, &nResult);
#line 599
		D2ASSERT(fRet);
		StatsUnitSetValue(hItem, 72, StatsUnitCalcMaxDurability(hItem));
	}
}
