#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\MONSTER\\MonsterAI.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../GAME/Targets.h"
#include "Monster.h"
#include "MonsterMode.h"
#include "MonsterUnique.h"
#include "MonsterAI.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlayerPets.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a1q5.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUNITNPC.h"
#include "../UNIT/sunitproxy.h"
#include "../AI/AiGeneral.h"
#include "../AI/AiThink.h"
#include "../AI/AiTatics.h"
#include "../SKILLS/Skills.h"

#define UNIT_MONSTER 1
#define NUM_MONSTERTARGETS 5
#define PETTYPE_HIRELING 7
#define NUM_SKILLS 319
#define NUM_MONSTERMODES 16

struct HIREOFFER
{
	int nId;
	int nLevel;
	int nLife;
	int nStrength;
	int nDexterity;
	int nCost;
	int nExperience;
	int nDefense;
	int nDamageMin;
	int nDamageMax;
	int nShare;
	int nResist;
	int nDescription;
	BOOL fValid;
	WORD wFlags;
};
typedef struct HIREOFFER HIREOFFER;

struct HIRELINGTXT
{
	int id;
	int Class;
	int act;
	int difficulty;
	int seller;
	int gold;
	int level;
	int exp_lvl;
	int hp;
	int hp_lvl;
	int defense;
	int def_lvl;
	int str;
	int str_lvl;
	int dex;
	int dex_lvl;
	int ar;
	int ar_lvl;
	int share;
	int dmg_min;
	int dmg_max;
	int dmg_lvl;
	int resist;
	int resist_lvl;
	int defaultchance;
	int head;
	int torso;
	int weapon;
	int shield;
	int nSkill[6];
	int chance[6];
	int chanceperlvl[6];
	BYTE bSkillMode[6];
	BYTE skilllevel[6];
	BYTE lvlperlvl[6];
};
typedef struct HIRELINGTXT HIRELINGTXT;

void __fastcall SCmdSendHirelingHeld(CLIENT *ptClient, WORD wHireId, DWORD dwCost);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);

#pragma pack(push, 1)
struct MONTHREATMSG
{
	BYTE bCmd;
	BYTE bUnitType;
	DWORD dwUnitId;
	BYTE abText[34];
};
#pragma pack(pop)
typedef struct MONTHREATMSG MONTHREATMSG;

static inline MONSTERDATA *MonsterAIAlloc(GAME *ptGame)
{
	MONSTERDATA *ptMonster;
	int i;

#line 54
	ptMonster = (MONSTERDATA *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(MONSTERDATA));
	for (i = 0; i < (int)(sizeof(MONSTERDATA) / sizeof(DWORD)); i++)
		((DWORD *)ptMonster)[i] = 0;
	return ptMonster;
}

extern void MonsterAIFree(GAME *ptGame, MONSTERDATA *ptMonster); __inline void MonsterAIFree(GAME *ptGame, MONSTERDATA *ptMonster)
{
#line 78
	D2FREEPOOL(ptGame->pMemPool, ptMonster);
}

extern THREATNODE **MonsterAIThreatListNew(GAME *ptGame); __inline THREATNODE **MonsterAIThreatListNew(GAME *ptGame)
{
	THREATNODE **pptThreats;

#line 594
	pptThreats = (THREATNODE **)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE *));
	*pptThreats = NULL;
	return pptThreats;
}

extern void MonsterAIThreatListFree(GAME *ptGame, THREATNODE **pptThreats); __inline void MonsterAIThreatListFree(GAME *ptGame, THREATNODE **pptThreats)
{
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
#line 607
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
#line 610
	D2FREEPOOL(ptGame->pMemPool, pptThreats);
}

static inline THREATNODE *MonsterAIThreatNodeNew(GAME *ptGame, UNIT *hUnit)
{
	THREATNODE *ptNode;

#line 671
	ptNode = (THREATNODE *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(THREATNODE));
	ptNode->hUnit = hUnit;
	return ptNode;
}

MONSTERDATA *__fastcall MonsterAICreate(GAME *ptGame)
{
	MONSTERDATA *ptMonster;

	ptMonster = MonsterAIAlloc(ptGame);
	ptMonster->ptAi = AiGeneralNew(ptGame);
	ptMonster->ptModeData = MonsterModeCreate(ptGame);
	ptMonster->ptUnique = MonsterUniqueAlloc(ptGame);
	ptMonster->pRegionRef = MonsterAllocRegionRef(ptGame);
	ptMonster->pptThreats = MonsterAIThreatListNew(ptGame);
	return (MONSTERDATA *)ptMonster;
}

void __fastcall MonsterAIDestroy(GAME *ptGame, MONSTERDATA *ptMonsterData)
{
	MONSTERDATA *ptMonster = ptMonsterData;

	AiGeneralFree(ptGame, ptMonster->ptAi);
	MonsterModeFree(ptGame, ptMonster->ptModeData);
	MonsterUniqueFree(ptGame, ptMonster->ptUnique);
	MonsterFreeRegionRef(ptGame, (MONSTERREGIONREF *)ptMonster->pRegionRef);
	MonsterAIThreatListFree(ptGame, ptMonster->pptThreats);
	MonsterAIFree(ptGame, ptMonster);
}

HPTRACK *__fastcall MonsterGetHpTrack(MONSTERDATA *ptMonsterData)
{
	if (ptMonsterData)
		return &ptMonsterData->tHpTrack;
	return NULL;
}

void __fastcall MonsterAIPetInit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet, MONPETDESC *ptDesc, BOOL bKeepTargets)
{
	UNIT *hOld;
	PETDATA tData;
	HIREOFFER tOffer;
	int nAct;
	int nDifficulty;
	int nLevel;

	if (!hPlayer || !hPet || !ptDesc || UnitGetType(hPlayer) != UNIT_PLAYER)
		return;
	hPet->dwFlags0 |= 67240448;
	SUnitSetAlignment(hPet, 0, FALSE);
	if (!bKeepTargets)
		TargetsAddToList(ptGame, hPet, 0, hPlayer->nTargetListNo);
	hOld = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 1);
	if (hOld)
	{
		SCmdSendHirelingHeld(SUnitGetClient(hPlayer), 65535, 0);
		AiSetOwner(ptGame, hOld, (DWORD)-1, 1, 0, 0);
		PlayerPetsRemove(ptGame, hPlayer, hOld->dwId, 0);
		DungeonRoomAddNode(UnitGetPathRoom(hOld), 1, hOld->dwId);
		SUnitFree(ptGame, hOld);
	}
	tData.dwSeed = ptDesc->dwSeed;
	tData.dwHireId = ptDesc->wHireId;
	nAct = MonsterKillsLogClassify(0, ptDesc->wHireId);
	nDifficulty = ptGame->bDifficultyLevel;
	if (!MonsterKillsLogRollHireling(ptDesc->dwSeed, nAct, nDifficulty, &tOffer))
		return;
	tData.dwField08New = tOffer.nId;
	PlayerPetsAddData(ptGame, hPlayer, hPet, PETTYPE_HIRELING, &tData);
	hPet->dwFlags0 |= 0x80000000;
	AiSetOwner(ptGame, hPet, hPlayer->dwId, hPlayer->eType, 0, 0);
	nLevel = tOffer.nLevel;
	nAct = tOffer.nId;
	if (!MonsterTblsGetHireling(nAct, nLevel))
		return;
	MonsterUniqueAddMod(ptGame, hPet, 19, 0);
	StatsUnitSetValue(hPet, 13, tOffer.nExperience);
	MonsterAIHirelingLevelUp(ptGame, hPlayer, hPet, nLevel);
	MonsterAIHirelingSendStats(ptGame, hPlayer, 1);
	hPet->abComponentVariations[0] = 0;
	hPet->abComponentVariations[5] = 0;
	hPet->abComponentVariations[6] = 0;
	hPet->abComponentVariations[7] = 0;
	hPet->abComponentVariations[1] = 0;
}

void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused)
{
	UNIT *hPet;

	hPet = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
	if (!hPet)
		return;
	SUnitMsgUnitStat(hPet, 12, StatsUnitGetValue(hPet, 12));
	SUnitMsgUnitStat(hPet, 0, StatsUnitGetBaseValue(hPet, 0));
	SUnitMsgUnitStat(hPet, 2, StatsUnitGetBaseValue(hPet, 2));
	SUnitMsgUnitStat(hPet, 7, StatsUnitGetBaseValue(hPet, 7));
	SUnitMsgUnitStat(hPet, 6, StatsUnitGetValue(hPet, 6));
	SUnitMsgUnitStat(hPet, 31, StatsUnitGetBaseValue(hPet, 31));
	SUnitMsgUnitStat(hPet, 13, StatsUnitGetValue(hPet, 13));
	SUnitMsgUnitStat(hPet, 30, StatsUnitGetValue(hPet, 30));
	SUnitMsgUnitStat(hPet, 21, StatsUnitGetBaseValue(hPet, 21) + StatsUnitGetBaseValue(hPet, 23));
	SUnitMsgUnitStat(hPet, 22, StatsUnitGetBaseValue(hPet, 22) + StatsUnitGetBaseValue(hPet, 24));
	SUnitMsgUnitStat(hPet, 39, StatsUnitGetBaseValue(hPet, 39));
	SUnitMsgUnitStat(hPet, 41, StatsUnitGetBaseValue(hPet, 41));
	SUnitMsgUnitStat(hPet, 43, StatsUnitGetBaseValue(hPet, 43));
	SUnitMsgUnitStat(hPet, 45, StatsUnitGetBaseValue(hPet, 45));
}

void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel)
{
	PETDATA *ptData;
	HIRELINGTXT *ptMercStats;
	int nPlayerLevel;
	int nPetLevel;
	int nLevels;
	int nLife;
	int nResist;
	int nSkillLevel;
	int i;

#line 454
	D2ASSERT(ptGame);
#line 455
	D2ASSERT(hPlayer);
#line 456
	D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
	if (!hHireling)
	{
		hHireling = PlayerPetsFind(ptGame, hPlayer, PETTYPE_HIRELING, 0);
		if (!hHireling)
			return;
	}
	nPlayerLevel = StatsUnitGetValue(hPlayer, 12);
	nPetLevel = StatsUnitGetValue(hHireling, 12);
	if (!nLevel)
		nLevel = nPetLevel + 1;
	AiThinkSay(ptGame, hHireling, hPlayer, 3452, TRUE);
	StatsUnitSetValue(hHireling, 12, nLevel);
	ptData = PlayerPetsGetData(hPlayer, hHireling->dwId);
	ptMercStats = (HIRELINGTXT *)MonsterTblsGetHireling(ptData->dwField08New, nLevel);
	if (!ptMercStats)
		return;
	nLevels = nLevel - ptMercStats->level;
	if (nLevels < 0)
		return;
	StatsUnitSetValue(hHireling, 30, nLevel >= DataTblsGetMaxLevel(0) - 1 ? 0 : MonsterKillsLogCalcExperience(nLevel + 1, ptMercStats->exp_lvl));
	StatsUnitSetValue(hHireling, 0, ptMercStats->str + ptMercStats->str_lvl * nLevels / 8);
	StatsUnitSetValue(hHireling, 2, ptMercStats->dex + ptMercStats->dex_lvl * nLevels / 8);
	nLife = (ptMercStats->hp << 8) + (ptMercStats->hp_lvl << 8) * nLevels;
	StatsUnitSetValue(hHireling, 7, nLife);
	StatsUnitSetValue(hHireling, 6, nLife);
	StatsUnitSetValue(hHireling, 31, ptMercStats->defense + ptMercStats->def_lvl * nLevels);
	StatsUnitSetValue(hHireling, 23, ptMercStats->dmg_min + ptMercStats->dmg_lvl * nLevels / 8);
	StatsUnitSetValue(hHireling, 24, ptMercStats->dmg_max + ptMercStats->dmg_lvl * nLevels / 8);
	StatsUnitSetValue(hHireling, 19, ptMercStats->ar + ptMercStats->ar_lvl * nLevels);
	nResist = ptMercStats->resist + ptMercStats->resist_lvl * nLevels / 4;
	StatsUnitSetValue(hHireling, 39, nResist);
	StatsUnitSetValue(hHireling, 41, nResist);
	StatsUnitSetValue(hHireling, 43, nResist);
	StatsUnitSetValue(hHireling, 45, nResist);
	for (i = 0; i < 6; i++)
	{
		if (ptMercStats->nSkill[i] <= 0)
			break;
#line 548
		D2ASSERT(ptMercStats->nSkill[i] < NUM_SKILLS);
#line 549
		D2ASSERT(ptMercStats->bSkillMode[i] < NUM_MONSTERMODES);
		nSkillLevel = ptMercStats->skilllevel[i] + (ptMercStats->lvlperlvl[i] * nLevels >> 5);
		SkillsSetLevel(hHireling, ptMercStats->nSkill[i], nSkillLevel < 32 ? nSkillLevel : 32, 0);
	}
}

int __fastcall MonsterAICountThreats(THREATNODE **pptThreats)
{
	THREATNODE *ptNode;
	int nCount;

	nCount = 0;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit)
			nCount++;
	}
	return nCount;
}

BOOL __fastcall MonsterAIHasThreats(THREATNODE **pptThreats)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall MonsterAIIsThreat(THREATNODE **pptThreats, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return TRUE;
	}
	return FALSE;
}

void __fastcall MonsterAIRemoveThreat(GAME *ptGame, UNIT *hUnit, THREATNODE **pptThreats)
{
	THREATNODE *ptPrev;
	THREATNODE *ptNode;

	if (!pptThreats)
		return;
	ptPrev = NULL;
	for (ptNode = *pptThreats; ptNode; ptPrev = ptNode, ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (ptNode == *pptThreats)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
#line 769
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			return;
		}
	}
}

void __fastcall MonsterAITellThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats)
{
	THREATNODE *ptNode;

	for (ptNode = *pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (!ptNode->nState)
			{
				ptNode->nState = 1;
				SUnitNpcTellThreat(ptGame, hUnit, hMonster);
			}
			return;
		}
	}
}

void __fastcall MonsterAIAckThreat(UNIT *hMonster, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *((MONSTERDATA *)(hMonster->uTypeData))->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
		{
			if (ptNode->nState == 1)
				ptNode->nState = 2;
			return;
		}
	}
}

BOOL __fastcall MonsterAIThreatAcked(UNIT *hMonster, UNIT *hUnit)
{
	THREATNODE *ptNode;

	for (ptNode = *((MONSTERDATA *)(hMonster->uTypeData))->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return ptNode->nState == 2;
	}
	return FALSE;
}

static __inline void MonsterAIResetMonsterInteract(UNIT *hUnit)
{
	DWORD dwType, dwUnitId;

	if (SUnitGetInteract(hUnit, &dwType, &dwUnitId) && dwType == UNIT_MONSTER)
		SUnitResetInteract(hUnit);
}

void __fastcall MonsterAIDropThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats)
{
	THREATNODE *ptPrev;
	THREATNODE *ptNode;

	QuestsNpcActivate(ptGame, hUnit, hMonster);
	ptPrev = NULL;
	for (ptNode = *pptThreats; ptNode; ptPrev = ptNode, ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit != hUnit)
			continue;
		if (ptNode->nState >= 1)
		{
			if (!ptPrev)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 867
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			if (!*pptThreats)
				SUnitProxyRemovePlayerInv(ptGame, hMonster, hUnit);
			return;
		}
		if (ptNode->nState == 0)
		{
			if (!ptPrev)
				*pptThreats = ptNode->ptNext;
			else
				ptPrev->ptNext = ptNode->ptNext;
			MonsterAIResetMonsterInteract(hUnit);
#line 902
			D2FREEPOOL(ptGame->pMemPool, ptNode);
			return;
		}
	}
}

void __fastcall MonsterAIAddThreat(GAME *ptGame, UNIT *hUnit, UNIT *hMonster, THREATNODE **pptThreats, DWORD dwArg)
{
	THREATNODE *ptNode;
	THREATNODE *ptHead;
	CLIENT *ptClient;
	BOOL bFirst;
	DWORD dwText;
	QUESTBITARRAY *pRecord;
	MONTHREATMSG tMsg;

	ptNode = *pptThreats;
	if (SUnitGetInteractUnit(ptGame, hUnit))
		return;
	if (!hMonster->dwMode || hMonster->dwMode == 12)
		return;
	if (PlayerIsBusy(hUnit) == 1)
		return;
	if (!((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hMonster->dwClassId)))->bInteract)
		return;
	if (hMonster->dwClassId == 146 && A1Q4TestCainActivated(ptGame))
		return;
	for (; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return;
	}
	ptClient = SUnitGetClient(hUnit);
	ptNode = MonsterAIThreatNodeNew(ptGame, hUnit);
	ptHead = *pptThreats;
	if (ptHead == NULL)
	{
		bFirst = TRUE;
		ptNode->ptNext = ptHead;
	}
	else
	{
		bFirst = FALSE;
		ptNode->ptNext = ptHead;
	}
	*pptThreats = ptNode;
	SUnitNpcSendHires(ClientGetGame(ptClient), ptClient, hMonster, bFirst);
	SUnitSetInteract(hUnit, 1, hMonster->dwId);
	ptNode->nState = 0;
	dwText = (DWORD)(TEXTNODE *)TextListNew(ptGame->pMemPool);
	QuestsNpcMessage(ptClient, hUnit, hMonster, dwText);
	tMsg.bCmd = 39;
	tMsg.dwUnitId = hMonster->dwId;
	tMsg.bUnitType = (BYTE)hMonster->eType;
	TextListPack((TEXTNODE *)dwText, (TEXTLISTMSG *)tMsg.abText);
	SCmdSendUnitMessage(ptClient, (const SCMDSYSTEMMSG *)&tMsg);
	TextListFree((TEXTNODE *)dwText);
	QuestsSendRecord(ptGame, ptClient);
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	SCmdSendQuests(ptClient, S2C_NPC_DIALOG, 1, hMonster->dwId, pRecord, (BYTE)dwArg);
}

BOOL __fastcall MonsterAISetTargetCmd(UNIT *hMonster, int eTargetCmd, DWORD dwArg)
{
	MONSTERDATA *ptMonster;

#line 934
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	if (!((MONSTATSTXT *)((MONSTATS *)MonsterTblsGetStats(hMonster->dwClassId)))->bSwitch)
		return FALSE;
#line 942
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 944
	D2ASSERT(ptMonster);
#line 945
	D2ASSERT(eTargetCmd < NUM_MONSTERTARGETS);
	ptMonster->eTargetCmd = eTargetCmd;
	ptMonster->dwTargetCmdArg = dwArg;
	return TRUE;
}

int __fastcall MonsterAIGetTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 962
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 964
	D2ASSERT(ptMonster);
	return ptMonster->eTargetCmd;
}

DWORD __fastcall MonsterAIGetTargetCmdArg(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 977
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 979
	D2ASSERT(ptMonster);
	return ptMonster->dwTargetCmdArg;
}

void __fastcall MonsterAIClearTargetCmd(UNIT *hMonster)
{
	MONSTERDATA *ptMonster;

#line 988
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
#line 994
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 996
	D2ASSERT(ptMonster);
	ptMonster->eTargetCmd = 0;
	ptMonster->dwTargetCmdArg = 0;
}

BOOL __fastcall MonsterAIThreatTold(UNIT *hMonster, UNIT *hUnit)
{
	MONSTERDATA *ptMonster;
	THREATNODE *ptNode;

#line 1013
	D2ASSERT(hMonster);
	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 1015
	D2ASSERT(ptMonster);
	for (ptNode = *ptMonster->pptThreats; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->hUnit == hUnit)
			return ptNode->nState >= 1;
	}
#line 1036
	D2WARN("something really weird happened in MonsterRecivedClientAck");
	return TRUE;
}

void __fastcall MonsterAIClearThreats(GAME *ptGame, UNIT *hMonster, PFNTHREATCALLBACK pfnCallback)
{
	MONSTERDATA *ptMonster;
	THREATNODE **pptThreats;
	THREATNODE *ptNode;
	THREATNODE *ptNext;

	ptMonster = ((MONSTERDATA *)(hMonster->uTypeData));
#line 1045
	D2ASSERT(ptMonster);
	pptThreats = ptMonster->pptThreats;
	for (ptNode = *pptThreats; ptNode; ptNode = ptNext)
	{
		ptNext = ptNode->ptNext;
		SCmdSendInteractionStop(SUnitGetClient(ptNode->hUnit), 98, 1, hMonster->dwId, 0);
		SUnitResetInteract(ptNode->hUnit);
		if (pfnCallback)
			pfnCallback(ptNode->hUnit);
#line 1060
		D2FREEPOOL(ptGame->pMemPool, ptNode);
	}
	*pptThreats = NULL;
}

int __fastcall MonsterRegionPickClass(MONREGION *ptRegion, GAMEROOM *hRoom, MONSTATSTXT **pptStats, DWORD nPercent, BOOL bUnique)
{
	D2SEED *ptSeed;
	MISSLEVELDATA *ptLevel;
	MONPOPSLOT *ptSlot;
	int nIndex;
	int nClass;
	int nRoll;
	int i;
	DWORD nRarity;
	DWORD nTotal;

	if (hRoom)
		ptSeed = &ROOM5(hRoom)->tSeed;
	else
		ptSeed = NULL;
	if (bUnique)
	{
		ptLevel = (MISSLEVELDATA *)LvlTblsGetLevelData(ptRegion->nLevelId);
		if (ptLevel->Utot)
		{
			nTotal = ptLevel->Utot;
			if (nTotal)
				nIndex = (int)SeedRand(ptSeed, nTotal);
			else
				nIndex = 0;
			nClass = ptLevel->U[nIndex];
			*pptStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
			return nClass;
		}
		*pptStats = NULL;
		return 0;
	}
	if (!ptRegion->bNumLevelSlots)
	{
		*pptStats = NULL;
		return 0;
	}
	nRarity = ptRegion->bRarity;
	nRoll = (nRarity ? (int)SeedRand(ptSeed, nRarity) : 0) + 1;
	ptSlot = ptRegion->atSlots;
	for (i = 0; i < ptRegion->bNumLevelSlots; i++)
	{
		nRoll -= ptSlot->bRarity;
		if (nRoll <= 0)
			break;
		ptSlot++;
	}
	if (ptSlot->dwWeight && SeedRand(ptSeed, 100) <= (BYTE)nPercent)
		nClass = ptSlot->dwWeight;
	else
		nClass = ptSlot->nClass;
	*pptStats = (MONSTATSTXT *)MonsterTblsGetStats(nClass);
	return nClass;
}
