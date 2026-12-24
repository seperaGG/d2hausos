#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlayerPets.cpp"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MONSTER/MonsterMode.h"
#include "PlayerPets.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"

#define UNIT_PLAYER 0
#define UNIT_MONSTER 1
#define EPETTYPE_GOLEM 3
#define EPETTYPE_HIRELING 7
#define PETFLAG_NODEATH 256
#define PETFLAG0_KILLED 67108864
#define PETFLAG0_31 0x80000000
#define MONSTER_CLAYGOLEM 289
#define MONSTER_BLOODGOLEM 290
#define MONSTER_IRONGOLEM 291
#define MONSTER_FIREGOLEM 292
#define SKILL_VALKYRIE 32
#define SKILL_CLAY_GOLEM 75
#define SKILL_BLOODGOLEM 85
#define SKILL_IRONGOLEM 90
#define SKILL_FIREGOLEM 94
#define SKILL_DOPPLEZON 28
#define SKILL_SHADOW_WARRIOR 268
#define SKILL_SHADOW_MASTER 279
#define MONSTER_SHADOWWARRIOR 417
#define MONSTER_SHADOWMASTER 418
#define PETFLAG_TELEPORTED 65536
#define PETNODE_HELD 1

struct PETMSG
{
	DWORD dwPetId;
	DWORD dwOwnerId;
	WORD wClass;
	BYTE unobserved_0a[2];
	int eType;
	PETDATA tData;
};
typedef struct PETMSG PETMSG;

struct PETSKILL
{
	int nSkill;
	int eType;
	int nBonus;
};
typedef struct PETSKILL PETSKILL;

static PETSKILL sgatPetSkills[3] =
	{
		{70, 4, 0},
		{80, 5, 0},
		{95, 6, 0},
};
static int sgnPetSkills = 3;

void __fastcall PlayerPetsTestAnyPlayerEach(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall PlayerPetsSendRemoveEach(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall PlayerPetsSetClassMax(GAME *ptGame, UNIT *hPlayer);
void __fastcall PlayerPetsClearSet(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, BOOL bRemove, BOOL bKeep);
void __fastcall PlayerPetsKillUnit(GAME *ptGame, DWORD dwUnitId);
static void __fastcall PlayerPetsSetRemove(GAME *ptGame, PETSET *ptSet, DWORD dwUnitId, BOOL bKill);
static BOOL __fastcall PlayerPetsSetAdd(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, UNIT *hPet, PETDATA *ptData);
void __fastcall PlayerPetsSendAddEach(GAME *ptGame, UNIT *hUnit, void *pArg);

static inline PETSET *PlayerPetsGetSet(PLAYERPETS *ptPets, int eType)
{
#line 118
	D2ASSERT(eType >= EPETTYPE_NONE && eType < NUM_PET_TYPES);
	return &ptPets->atSets[eType];
}

#define PlayerPetsSkillLevel(hPlayer, nSkill) ((int)SkillsCalcNodeLevel(hPlayer, (SKILL *)SkillsFindByKey(hPlayer, nSkill, -1), 1))

static __inline BOOL PlayerPetsHasSkill(UNIT *hPlayer, int nSkill)
{
	SKILL *hSkill;

	hSkill = (SKILL *)SkillsFindByKey(hPlayer, nSkill, -1);
	return SkillsCalcNodeLevel(hPlayer, (void *)hSkill, 1) != 0;
}

static __inline int PlayerPetsTestSkillLevel(UNIT *hPlayer, int nSkill)
{
	SKILL *hSkill;
	int nLevel;

	hSkill = (SKILL *)SkillsFindByKey(hPlayer, nSkill, -1);
	nLevel = 0;
	if (hSkill)
		nLevel = SkillsCalcNodeLevel(hPlayer, (void *)hSkill, 1);
	return nLevel;
}

void __fastcall PlayerPetsNew(GAME *ptGame, UNIT *hPlayer)
{
	PLAYERPETS *ptPets;
	PLRINFO *ptInfo;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 273
	D2ASSERT(ptInfo);
	if (ptInfo->ptPets)
		PlayerPetsFree(ptGame, hPlayer);
#line 281
	ptPets = (PLAYERPETS *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PLAYERPETS));
	memset(ptPets, 0, sizeof(PLAYERPETS));
	ptInfo->ptPets = ptPets;
	PlayerPetsSetClassMax(ptGame, hPlayer);
}

void __fastcall PlayerPetsSetClassMax(GAME *ptGame, UNIT *hPlayer)
{
	int nLevel;
	int nMax;

	PlayerPetsSetMax(ptGame, hPlayer, 1, 1);
	PlayerPetsSetMax(ptGame, hPlayer, EPETTYPE_HIRELING, 1);
	switch (hPlayer->dwClassId)
	{
	case 0:
		PlayerPetsSetMax(ptGame, hPlayer, 2, PlayerPetsHasSkill(hPlayer, SKILL_VALKYRIE));
		PlayerPetsSetMax(ptGame, hPlayer, 8, PlayerPetsHasSkill(hPlayer, SKILL_DOPPLEZON));
		break;
	case 2:
		nLevel = PlayerPetsSkillLevel(hPlayer, SKILL_CLAY_GOLEM);
		nLevel += PlayerPetsSkillLevel(hPlayer, SKILL_BLOODGOLEM);
		nLevel += PlayerPetsSkillLevel(hPlayer, SKILL_IRONGOLEM);
		PlayerPetsSetMax(ptGame, hPlayer, EPETTYPE_GOLEM, (nLevel + PlayerPetsSkillLevel(hPlayer, SKILL_FIREGOLEM)) != 0);
		break;
	case 5:
		nLevel = PlayerPetsSkillLevel(hPlayer, 226);
		nLevel += PlayerPetsSkillLevel(hPlayer, 236);
		PlayerPetsSetMax(ptGame, hPlayer, 13, (nLevel + PlayerPetsSkillLevel(hPlayer, 246)) != 0);
		nLevel = PlayerPetsSkillLevel(hPlayer, 222);
		nLevel += PlayerPetsSkillLevel(hPlayer, 231);
		PlayerPetsSetMax(ptGame, hPlayer, 14, (nLevel + PlayerPetsSkillLevel(hPlayer, 241)) != 0);
		nLevel = PlayerPetsTestSkillLevel(hPlayer, 221);
		nMax = SkillsGetTypeParamTwo(221);
		PlayerPetsSetMax(ptGame, hPlayer, 10, nLevel < nMax ? nLevel : nMax);
		PlayerPetsSetMax(ptGame, hPlayer, 15, PlayerPetsHasSkill(hPlayer, 247));
		nLevel = PlayerPetsTestSkillLevel(hPlayer, 227);
		nMax = SkillsGetTypeParamThree(227);
		PlayerPetsSetMax(ptGame, hPlayer, 11, nLevel < nMax ? nLevel : nMax);
		nLevel = PlayerPetsTestSkillLevel(hPlayer, 237);
		nMax = SkillsGetTypeParamThree(237);
		PlayerPetsSetMax(ptGame, hPlayer, 12, nLevel < nMax ? nLevel : nMax);
		break;
	case 6:
		PlayerPetsSetMax(ptGame, hPlayer, 9, 3);
		nLevel = PlayerPetsSkillLevel(hPlayer, SKILL_SHADOW_WARRIOR);
		PlayerPetsSetMax(ptGame, hPlayer, 16, (nLevel + PlayerPetsSkillLevel(hPlayer, SKILL_SHADOW_MASTER)) != 0);
		PlayerPetsSetMax(ptGame, hPlayer, 17, SkillsGetTypeParamThree(257));
		PlayerPetsSetMax(ptGame, hPlayer, 18, SkillsGetTypeParamFour(257));
		break;
	}
}

void __fastcall PlayerPetsClearSet(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, BOOL bRemove, BOOL bKeep)
{
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;
	PETMSG tMsg;
	MONMODECHANGE tChange;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		if (bRemove)
		{
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
			{
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.dwPetId = ptNode->dwUnitId;
				SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
				DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hPet), 1, hPet->dwId);
				if (!bKeep)
					SUnitFree(ptGame, hPet);
				else if (!(ptNode->dwField00New & PETNODE_HELD))
				{
					ptNode->dwField00New |= PETNODE_HELD;
					ptSet->ptHead = ptNode;
					if (UnitGetPathRoom(hPet))
					{
						MonsterModeInit(hPet, 0, &tChange);
						tChange.hTarget = SUnitGetOwner(ptGame, hPet);
						MonsterModeSet(ptGame, &tChange, TRUE);
					}
					SCmdSendHirelingHeld(SUnitGetClient(hPlayer), (WORD)ptNode->tData.dwHireId, MonsterKillsLogCalcReviveCost(hPet));
				}
			}
		}
		else
			PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
		if (!bRemove || !bKeep)
		{
			ptSet->nCurrent--;
			ptSet->nMax--;
#line 349
			D2FREEPOOL(ptGame->pMemPool, ptNode);
		}
	}
	if (!ptSet->nCurrent)
		ptSet->ptHead = NULL;
}

void __fastcall PlayerPetsSendRemoveEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETMSG *ptMsg = (PETMSG *)pArg;

	SCmdSendPet(SUnitGetClient(hUnit), 0, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass);
}

void __fastcall PlayerPetsKillUnit(GAME *ptGame, DWORD dwUnitId)
{
	UNIT *hPet;
	PETMSG tMsg;
	MONMODECHANGE tChange;

	hPet = SUnitFind(ptGame, UNIT_MONSTER, dwUnitId);
	if (!hPet)
		return;
	if (hPet->dwFlags & PETFLAG_NODEATH)
	{
#line 91
		D2WARN(!hPet);
		SUnitFree(ptGame, hPet);
	}
	else
	{
		hPet->dwFlags0 |= PETFLAG0_KILLED;
		if (((MONSTATSTXT *)MonsterTblsGetStats(hPet->dwClassId))->bKillable)
			SUnitDmgKill(ptGame, hPet, NULL, 0);
		else
		{
			MonsterModeInit(hPet, 0, &tChange);
			tChange.hTarget = SUnitGetOwner(ptGame, hPet);
			MonsterModeSet(ptGame, &tChange, TRUE);
		}
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

void __fastcall PlayerPetsClearAll(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 371
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
		PlayerPetsClearSet(ptGame, hPlayer, PlayerPetsGetSet(ptPets, eType), eType == EPETTYPE_HIRELING, eType == EPETTYPE_HIRELING);
	PlayerPetsUpdateMax(hPlayer);
}

void __fastcall PlayerPetsFree(GAME *ptGame, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 403
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
		PlayerPetsClearSet(ptGame, hPlayer, PlayerPetsGetSet(ptPets, eType), eType == EPETTYPE_HIRELING, FALSE);
#line 421
	D2FREEPOOL(ptGame->pMemPool, ptPets);
	ptInfo->ptPets = NULL;
}

extern DWORD PlayerPetsGetFirstId(UNIT *hPlayer, int eType);
__inline DWORD PlayerPetsGetFirstId(UNIT *hPlayer, int eType)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 436
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return (DWORD)-1;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (!ptSet)
		return (DWORD)-1;
	if (!ptSet->ptHead)
		return (DWORD)-1;
	return ptSet->ptHead->dwUnitId;
}

static inline void PlayerPetsCheckSkill(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, int eType)
{
	UNIT *hPet;
	int nSkill;

	switch (eType)
	{
	case 8:
		if (!ptSet->ptHead)
			return;
		if (!SUnitFind(ptGame, UNIT_MONSTER, ptSet->ptHead->dwUnitId))
			return;
		if (!PlayerPetsSkillLevel(hPlayer, SKILL_DOPPLEZON))
			PlayerPetsRemove(ptGame, hPlayer, ptSet->ptHead->dwUnitId, TRUE);
		return;
	case 16:
		if (!ptSet->ptHead)
			return;
		hPet = SUnitFind(ptGame, UNIT_MONSTER, ptSet->ptHead->dwUnitId);
		if (!hPet)
			return;
		switch (hPet->dwClassId)
		{
		case MONSTER_SHADOWWARRIOR:
			nSkill = SKILL_SHADOW_WARRIOR;
			break;
		case MONSTER_SHADOWMASTER:
			nSkill = SKILL_SHADOW_MASTER;
			break;
		default:
			return;
		}
		if (!PlayerPetsSkillLevel(hPlayer, nSkill))
			PlayerPetsRemove(ptGame, hPlayer, ptSet->ptHead->dwUnitId, TRUE);
		return;
	case 2:
		if (!ptSet->ptHead)
			return;
		if (!SUnitFind(ptGame, UNIT_MONSTER, ptSet->ptHead->dwUnitId))
			return;
		if (!PlayerPetsSkillLevel(hPlayer, SKILL_VALKYRIE))
			PlayerPetsRemove(ptGame, hPlayer, ptSet->ptHead->dwUnitId, TRUE);
		return;
	case EPETTYPE_GOLEM:
		if (!ptSet->ptHead)
			return;
		hPet = SUnitFind(ptGame, UNIT_MONSTER, ptSet->ptHead->dwUnitId);
		if (!hPet)
			return;
		switch (hPet->dwClassId)
		{
		case MONSTER_CLAYGOLEM:
			nSkill = SKILL_CLAY_GOLEM;
			break;
		case MONSTER_BLOODGOLEM:
			nSkill = SKILL_BLOODGOLEM;
			break;
		case MONSTER_IRONGOLEM:
			nSkill = SKILL_IRONGOLEM;
			break;
		case MONSTER_FIREGOLEM:
			nSkill = SKILL_FIREGOLEM;
			break;
		default:
			return;
		}
		if (!PlayerPetsSkillLevel(hPlayer, nSkill))
			PlayerPetsRemove(ptGame, hPlayer, ptSet->ptHead->dwUnitId, TRUE);
		return;
	}
}

void __fastcall PlayerPetsSetMax(GAME *ptGame, UNIT *hPlayer, int eType, int nMax)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 570
	D2ASSERT(ptInfo);
	if (eType == 1 && nMax != 1)
		return;
	ptPets = ptInfo->ptPets;
	if (!ptPets || ptPets->fLocked)
		return;
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (!ptSet)
		return;
	ptSet->nMax = nMax;
	while (ptSet->nCurrent > nMax && ptSet->nCurrent > 0 && eType != EPETTYPE_HIRELING)
		PlayerPetsRemove(ptGame, hPlayer, (WORD)PlayerPetsGetFirstId(hPlayer, eType), TRUE);
	PlayerPetsCheckSkill(ptGame, hPlayer, ptSet, eType);
}

int __fastcall PlayerPetsGetMax(UNIT *hPlayer, int eType)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	int nMax = 0;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	if (ptInfo && ptInfo->ptPets)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (ptSet)
			nMax = ptSet->nMax;
	}
	return nMax;
}

static void __fastcall PlayerPetsSetRemove(GAME *ptGame, PETSET *ptSet, DWORD dwUnitId, BOOL bKill)
{
	PETNODE *ptNode;
	PETNODE *ptPrev = NULL;
	UNIT *hPet;
	PETMSG tMsg;

	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptNode->ptNext;
			else
				ptSet->ptHead = ptNode->ptNext;
			memset(&tMsg, 0, sizeof(tMsg));
			tMsg.dwPetId = dwUnitId;
			SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
			{
				if (bKill)
					PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
				else
					hPet->dwFlags0 &= ~PETFLAG0_31;
			}
#line 663
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			ptSet->nCurrent--;
#line 667
			D2ASSERTMSG(ptSet->nCurrent >= 0, "Too many pets removed from list!");
			return;
		}
		ptPrev = ptNode;
	}
}

void __fastcall PlayerPetsRemove(GAME *ptGame, UNIT *hPlayer, DWORD dwUnitId, BOOL bKill)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	int eType;
	PETMSG tMsg;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 689
	D2ASSERT(ptInfo);
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType == EPETTYPE_NONE && bKill)
		PlayerPetsKillUnit(ptGame, dwUnitId);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (!ptSet)
		return;
	PlayerPetsSetRemove(ptGame, ptSet, dwUnitId, bKill);
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	DWORD dwUnitId;
	int eType;
	PETMSG tMsg;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 731
	D2ASSERT(ptInfo);
	dwUnitId = hPet->dwId;
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType != EPETTYPE_HIRELING)
		PlayerPetsRemove(ptGame, hPlayer, dwUnitId, FALSE);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (!ptSet)
		return;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			ptNode->dwField00New |= PETNODE_HELD;
			SCmdSendHirelingHeld(SUnitGetClient(hPlayer), (WORD)ptNode->tData.dwHireId, MonsterKillsLogCalcReviveCost(hPet));
			break;
		}
	}
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = dwUnitId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendRemoveEach, &tMsg);
}

BOOL __fastcall PlayerPetsInactivate(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	DWORD dwUnitId;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 782
	D2ASSERT(ptInfo);
	dwUnitId = hPet->dwId;
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return FALSE;
	eType = PlayerPetsGetType(hPlayer, dwUnitId);
	if (eType != EPETTYPE_HIRELING)
		PlayerPetsRemove(ptGame, hPlayer, dwUnitId, FALSE);
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (!ptSet)
		return FALSE;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

#line 879
void __fastcall PlayerPetsSendAddEach(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	PETMSG *ptMsg = (PETMSG *)pArg;

	if (!ptMsg->tData.dwSeed && !ptMsg->tData.dwHireId)
		SCmdSendPet(SUnitGetClient(hUnit), 1, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass);
	else
		SCmdSendHireling(SUnitGetClient(hUnit), 1, ptMsg->eType, ptMsg->dwPetId, ptMsg->dwOwnerId, ptMsg->wClass, ptMsg->tData.dwSeed, ptMsg->tData.dwHireId);
}

static BOOL __fastcall PlayerPetsSetAdd(GAME *ptGame, UNIT *hPlayer, PETSET *ptSet, UNIT *hPet, PETDATA *ptData)
{
	PETNODE *ptPet;
	PETNODE *ptLast;
	PETNODE *ptNode;

	if (!ptSet->nMax)
	{
		PlayerPetsUpdateMax(hPlayer);
		if (!ptSet->nMax)
		{
			PlayerPetsKillUnit(ptGame, hPet->dwId);
			return FALSE;
		}
	}
	if (ptSet->nCurrent == ptSet->nMax)
	{
		ptPet = ptSet->ptHead;
#line 845
		D2ASSERT(ptPet);
		PlayerPetsSetRemove(ptGame, ptSet, ptPet->dwUnitId, TRUE);
#line 849
		D2ASSERT(ptSet->nCurrent != ptSet->nMax);
	}
	ptLast = ptSet->ptHead;
	if (ptLast)
		while (ptLast->ptNext)
			ptLast = ptLast->ptNext;
#line 861
	ptNode = (PETNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(PETNODE));
	memset(ptNode, 0, sizeof(PETNODE));
	ptNode->dwUnitId = hPet->dwId;
	ptNode->tData.dwSeed = ptData->dwSeed;
	ptNode->tData.dwHireId = ptData->dwHireId;
	ptNode->tData.dwField08New = ptData->dwField08New;
	if (ptLast)
		ptLast->ptNext = ptNode;
	else
		ptSet->ptHead = ptNode;
	ptSet->nCurrent++;
#line 875
	D2ASSERT(ptSet->nCurrent <= ptSet->nMax);
	return TRUE;
}

void __fastcall PlayerPetsAdd(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, int eType)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETDATA tData;
	PETMSG tMsg;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 918
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (!ptSet)
		return;
	tData.dwSeed = 0;
	tData.dwHireId = 0;
	tData.dwField08New = 0;
	if (!PlayerPetsSetAdd(ptGame, hPlayer, ptSet, hPet, &tData))
		return;
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = hPet->dwId;
	tMsg.eType = eType;
	tMsg.wClass = (WORD)hPet->dwClassId;
	tMsg.dwOwnerId = hPlayer->dwId;
	SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
}

void __fastcall PlayerPetsSetData(UNIT *hPlayer, int eType, DWORD dwUnitId, PETDATA *ptData)
{
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;

	ptPets = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptPets;
	if (!ptPets)
		return;
	ptSet = PlayerPetsGetSet(ptPets, eType);
	if (!ptSet)
		return;
	for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwUnitId == dwUnitId)
		{
			ptNode->tData.dwSeed = ptData->dwSeed;
			ptNode->tData.dwHireId = ptData->dwHireId;
			ptNode->tData.dwField08New = ptData->dwField08New;
		}
	}
}

void __fastcall PlayerPetsAddData(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, int eType, PETDATA *ptData)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETDATA tData;
	PETMSG tMsg;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 986
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return;
	ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
	if (!ptSet)
		return;
	tData.dwSeed = ptData->dwSeed;
	tData.dwHireId = ptData->dwHireId;
	tData.dwField08New = ptData->dwField08New;
	if (!PlayerPetsSetAdd(ptGame, hPlayer, ptSet, hPet, &tData))
		return;
	memset(&tMsg, 0, sizeof(tMsg));
	tMsg.dwPetId = hPet->dwId;
	tMsg.dwOwnerId = hPlayer->dwId;
	tMsg.wClass = (WORD)hPet->dwClassId;
	tMsg.tData.dwSeed = ptData->dwSeed;
	tMsg.tData.dwHireId = ptData->dwHireId;
	tMsg.eType = eType;
	SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
}

int __fastcall PlayerPetsGetType(UNIT *hPlayer, DWORD dwUnitId)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1025
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return EPETTYPE_NONE;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (!ptSet)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			if (ptNode->dwUnitId == dwUnitId)
				return eType;
	}
	return EPETTYPE_NONE;
}

BOOL __fastcall PlayerPetsReleaseHeld(GAME *ptGame, UNIT *hPlayer, UNIT *hPet)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1063
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return FALSE;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (!ptSet)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwUnitId == hPet->dwId)
			{
				PETMSG tMsg;

				ptNode->dwField00New &= ~PETNODE_HELD;
				memset(&tMsg, 0, sizeof(tMsg));
				tMsg.dwPetId = ptNode->dwUnitId;
				tMsg.wClass = (WORD)hPet->dwClassId;
				tMsg.dwOwnerId = hPlayer->dwId;
				tMsg.tData.dwSeed = ptNode->tData.dwSeed;
				tMsg.tData.dwHireId = ptNode->tData.dwHireId;
				tMsg.eType = eType;
				SUnitForEachPlayer(ptGame, PlayerPetsSendAddEach, &tMsg);
				return TRUE;
			}
		}
	}
	return FALSE;
}

PETDATA *__fastcall PlayerPetsGetData(UNIT *hPlayer, DWORD dwUnitId)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1114
	D2ASSERT(ptInfo);
	if (!ptInfo->ptPets)
		return NULL;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptInfo->ptPets, eType);
		if (!ptSet)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			if (ptNode->dwUnitId == dwUnitId)
				return &ptNode->tData;
	}
	return NULL;
}

void __fastcall PlayerPetsUpdateMax(UNIT *hPlayer)
{
	GAME *ptGame;
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int nLevel;
	int i;

	ptGame = SUnitGetGame(hPlayer);
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1163
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	ptPets = ptInfo->ptPets;
	if (!ptPets || ptPets->fLocked)
		return;
	for (i = 0; i < sgnPetSkills; i++)
	{
		nLevel = SkillsCalcNodeLevel(hPlayer, (SKILL *)SkillsFindByKeyAnyItem(hPlayer, sgatPetSkills[i].nSkill), 1);
		PlayerPetsSetMax(ptGame, hPlayer, sgatPetSkills[i].eType, nLevel + sgatPetSkills[i].nBonus);
	}
	PlayerPetsSetClassMax(ptGame, hPlayer);
}

void __fastcall PlayerPetsWarp(GAME *ptGame, UNIT *hPlayer, int nX, int nY)
{
	PLAYERPETS *ptPets;
	GAMEROOM *hRoom;
	GAMEROOM *hOldRoom;
	PETSET *ptSet;
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;
	BYTE bAct;
	int eType;

	ptPets = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptPets;
	if (!ptPets)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (!ptSet)
			continue;
		switch (eType)
		{
		case 1:
		case 2:
		case EPETTYPE_GOLEM:
		case 4:
		case 5:
		case 6:
		case EPETTYPE_HIRELING:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			{
				if (ptNode->dwField00New & PETNODE_HELD)
					continue;
				hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
				if (!hPet)
					continue;
				hOldRoom = (GAMEROOM *)UnitGetPathRoom(hPet);
				if (hRoom && hPet->bAct != DrlgGetActNum(DungeonRoomGetLevelId(hRoom)))
					StepTeleportUnit(hPet->ptPath, hPet, 0, 0, 0);
				StepTeleportUnit(hPet->ptPath, hPet, hRoom, nX, nY);
				if (hRoom != hOldRoom)
				{
					UnitSetRoomChanged(hPet, 1);
					SUnitUpdateClients(ptGame, hPet, hOldRoom);
				}
				bAct = DrlgGetActNum(DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPet)));
				hPet->bAct = bAct;
				hPet->ptAct = ptGame->ptAct[bAct];
				UnitRoomAddToChangedList(hPet);
				hPet->dwFlags |= PETFLAG_TELEPORTED;
				UnitRoomAddToChangedList(hPet);
				MonsterRestartAi(ptGame, hPet);
			}
			break;
		case 17:
		case 18:
			for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
			{
				ptNext = ptNode->ptNext;
				if (ptNode->dwField00New & PETNODE_HELD)
					continue;
				hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
				if (hPet && (int)UnitGetProximityMetric(hPlayer, hPet) > 15)
					PlayerPetsRemove(ptGame, hPlayer, ptNode->dwUnitId, TRUE);
			}
			break;
		default:
			for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
			{
				ptNext = ptNode->ptNext;
				PlayerPetsKillUnit(ptGame, ptNode->dwUnitId);
#line 1198
				D2FREEPOOL(ptGame->pMemPool, ptNode);
			}
			ptSet->ptHead = NULL;
			ptSet->nCurrent = 0;
			break;
		}
	}
}

static __inline void PlayerPetsRemoveDead(GAME *ptGame, UNIT *hPlayer, PLAYERPETS *ptPets)
{
	PETSET *ptSet;
	PETNODE *ptNode;
	PETNODE *ptNext;
	UNIT *hPet;
	int eType;

	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (!ptSet || eType == EPETTYPE_HIRELING)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNext)
		{
			ptNext = ptNode->ptNext;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (!hPet || SUnitIsDead(hPet))
				PlayerPetsRemove(ptGame, hPlayer, ptNode->dwUnitId, FALSE);
		}
	}
}

void __fastcall PlayerPetsSendLife(GAME *ptGame, UNIT *hPlayer)
{
	PLAYERPETS *ptPets;
	CLIENT *ptClient;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	int eType;

	ptPets = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptPets;
	if (!ptPets)
		return;
	PlayerPetsRemoveDead(ptGame, hPlayer, ptPets);
	ptClient = SUnitGetClient(hPlayer);
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (!ptSet)
			continue;
		switch (eType)
		{
		case 1:
		case 2:
		case EPETTYPE_GOLEM:
		case 4:
		case 5:
		case 6:
		case EPETTYPE_HIRELING:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
			{
				if (ptNode->dwField00New & PETNODE_HELD)
					continue;
				hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
				if (hPet)
					SCmdSendLife(ptClient, hPet);
			}
			break;
		}
	}
}

void __fastcall PlayerPetsForEach(GAME *ptGame, UNIT *hPlayer, PFNPETCALLBACK pfnCallBack, void *pArg)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1484
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)pfnCallBack), "pfnCallBack");
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	for (eType = 1; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = PlayerPetsGetSet(ptPets, eType);
		if (!ptSet)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwField00New & PETNODE_HELD)
				continue;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (hPet)
				pfnCallBack(ptGame, hPlayer, hPet, pArg);
		}
	}
}

void __fastcall PlayerPetsLock(UNIT *hPlayer)
{
	PLAYERPETS *ptPets;

	ptPets = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptPets;
	if (ptPets)
		ptPets->fLocked = TRUE;
}

void __fastcall PlayerPetsUnlock(UNIT *hPlayer)
{
	PLAYERPETS *ptPets;

	ptPets = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptPets;
	if (ptPets)
	{
		ptPets->fLocked = FALSE;
		PlayerPetsUpdateMax(hPlayer);
	}
}

UNIT *__fastcall PlayerPetsFind(GAME *ptGame, UNIT *hPlayer, int ePetType, BOOL bHeld)
{
	PLRINFO *ptInfo;
	PETSET *ptSet;
	PETNODE *ptNode;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	if (!ptInfo)
		return NULL;
#line 1568
	D2ASSERT(ePetType < NUM_PET_TYPES);
	if (!ptInfo->ptPets)
		return NULL;
	ptSet = &ptInfo->ptPets->atSets[ePetType];
	if (!ptSet)
		return NULL;
	ptNode = ptSet->ptHead;
	while (ptNode && !bHeld && (ptNode->dwField00New & PETNODE_HELD))
		ptNode = ptNode->ptNext;
	if (!ptNode)
		return NULL;
	return SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
}

int __fastcall PlayerPetsCount(UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	PLAYERPETS *ptPets;
	int nCount;
	int i;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	nCount = 0;
	if (!ptInfo)
		return nCount;
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return nCount;
	for (i = 0; i < NUM_PET_TYPES; i++)
		nCount += ptPets->atSets[i].nCurrent;
	return nCount;
}

void __fastcall PlayerPetsSendAll(CLIENT *ptClient, UNIT *hPlayer)
{
	PLRINFO *ptInfo;
	GAME *ptGame;
	PLAYERPETS *ptPets;
	PETSET *ptSet;
	PETNODE *ptNode;
	UNIT *hPet;
	DWORD dwOwnerId;
	int eType;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	ptGame = SUnitGetGame(hPlayer);
	dwOwnerId = hPlayer->dwId;
	if (!ptInfo || !ptGame)
		return;
	ptPets = ptInfo->ptPets;
	if (!ptPets)
		return;
	for (eType = 0; eType < NUM_PET_TYPES; eType++)
	{
		ptSet = &ptPets->atSets[eType];
		if (!ptSet)
			continue;
		for (ptNode = ptSet->ptHead; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->dwField00New & PETNODE_HELD)
				continue;
			hPet = SUnitFind(ptGame, UNIT_MONSTER, ptNode->dwUnitId);
			if (!hPet)
				continue;
			if (eType != EPETTYPE_HIRELING)
				SCmdSendPet(ptClient, 1, eType, ptNode->dwUnitId, dwOwnerId, (WORD)hPet->dwClassId);
			else
				SCmdSendHireling(ptClient, 1, EPETTYPE_HIRELING, ptNode->dwUnitId, dwOwnerId, (WORD)hPet->dwClassId, ptNode->tData.dwSeed, ptNode->tData.dwHireId);
		}
	}
}
