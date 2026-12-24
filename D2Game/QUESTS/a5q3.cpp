#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\Quests\\a5q3.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../AI/AiGeneral.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/Level.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterAI.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/Party.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitInactive.h"
#include "QUESTS.h"
#include "a5q1.h"
#include "a5q3.h"
#include "a5q4.h"

#define A5Q3_TOWNNPC 512
#define A5Q3_NPC 513
#define A5Q3_NPCB 514
#define A5Q3_FREEDNPC 527
#define A5Q3_CODE_ICE 543515497
#define A5Q3_CODE_SCROLL 540177012

struct A5Q3RECORD
{
	QUESTPLAYERS tPlayers;
	int nNpcState;
	int nNpcBState;
	int nThawStep;
	BYTE bFreedNpcSpawned;
	BYTE bTownNpcSpawned;
	BYTE bMonsterSpawned;
	BYTE bNpcBSpawned;
	DWORD dwTownNpcId;
	DWORD dwFreedNpcId;
	DWORD dwNpcBId;
	DWORD dwMonsterId;
	BYTE bEntranceMade;
	BYTE unobserved_a5[168 - 165];
	DWORD dwEntranceId;
	BYTE bNpcMessageDone;
	BYTE bPortalClosing;
	BYTE bTownPortalClosing;
	BYTE unobserved_af[177 - 175];
	BYTE bPortalMade;
	BYTE bTownPortalMade;
	BYTE unobserved_b3;
	DWORD dwTownPortalId;
	BYTE unobserved_b8[192 - 184];
	DWORD dwPortalId;
	GAMECOORD tPortalSpot;
	BYTE unobserved_cc[216 - 204];
	int nIceItems;
	int nTownPortalTicks;
	BYTE bPortalSpotSet;
	BYTE bTownSpotSet;
	BYTE bPartyHasItem;
	BYTE bFreedNpcFound;
	DWORD dwTownSpotId;
	int nTownSpotX;
	int nTownSpotY;
	int nThawX;
	int nThawY;
	DWORD dwEntranceSpotId;
	DWORD dwFrozenNpcId;
	BYTE bTimerPending;
	BYTE bItemMessageDone;
	BYTE bScrollReplaced;
	BYTE unobserved_103;
	A5QPATHINFO *pTownPathInfo;
	A5QPATHINFO *pNpcBPathInfo;
	BYTE bTownPathGiven;
	BYTE bNpcBPathGiven;
	BYTE unobserved_10e[2];
};
typedef struct A5Q3RECORD A5Q3RECORD;

struct A5Q3CMD
{
	BYTE bCmd;
	BYTE bQuest;
	BYTE bStatusFlags;
	BYTE unobserved_03;
	BYTE bSound;
	BYTE unobserved_05[8 - 5];
};
typedef struct A5Q3CMD A5Q3CMD;

struct A5Q3REWARDS
{
	DWORD *pdwCodes;
	int nCodes;
};
typedef struct A5Q3REWARDS A5Q3REWARDS;

static QUESTNPCTABLE sgtA5Q3Npcs[10] =
	{
		{{{513, 20116, {0, 0}, 0}}, 1},
		{{{511, 20119, {0, 0}, 2}, {520, 20118, {0, 0}, 2}, {513, 20117, {0, 0}, 2}, {514, 20120, {0, 0}, 2}, {515, 20121, {0, 0}, 2}}, 5},
		{{{511, 20124, {0, 0}, 2}, {520, 20123, {0, 0}, 2}, {513, 20122, {0, 0}, 2}, {514, 20125, {0, 0}, 2}, {515, 20126, {0, 0}, 2}}, 5},
		{{{511, 20129, {0, 0}, 2}, {520, 20128, {0, 0}, 2}, {527, 20131, {0, 0}, 0}, {513, 20127, {0, 0}, 0}, {515, 20130, {0, 0}, 2}}, 5},
		{{{511, 20129, {0, 0}, 2}, {520, 20128, {0, 0}, 2}, {515, 20130, {0, 0}, 2}}, 3},
		{{{511, 20134, {0, 0}, 2}, {520, 20133, {0, 0}, 2}, {512, 20136, {0, 0}, 0}, {513, 20132, {0, 0}, 0}, {515, 20135, {0, 0}, 2}}, 5},
		{{{511, 20134, {0, 0}, 2}, {520, 20133, {0, 0}, 2}, {512, 20136, {0, 0}, 2}, {513, 20132, {0, 0}, 2}, {515, 20135, {0, 0}, 2}}, 5},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
		{{{575, 0, {0, 0}, 2}}, 0},
};

static int sgnA5Q3NpcTable[7] = {-1, 0, 1, 2, 3, 4, 5};

static DWORD sgdwA5Q3Amazon[5] = {540306785, 540372321, 540437857, 540568929, 543255905};
static DWORD sgdwA5Q3AmazonNightmare[5] = {540437857, 540503393, 540568929, 540634465, 543255905};
static DWORD sgdwA5Q3AmazonHell[18] = {543318838, 543322934, 543320118, 543321142, 543318838, 540504886, 540503094, 544699190, 544697398, 544762934, 544763190, 544761910, 544764470, 543321441, 543386977, 543452513, 543518049, 543583585};
static DWORD sgdwA5Q3Barbarian[5] = {540107106, 540172642, 540238178, 540303714, 540369250};
static DWORD sgdwA5Q3BarbarianNightmare[5] = {540434786, 540500322, 540565858, 540631394, 543252834};
static DWORD sgdwA5Q3BarbarianHell[5] = {543318370, 543383906, 543449442, 543514978, 543580514};
static DWORD sgdwA5Q3Necromancer[5] = {540108142, 540173678, 540239214, 540304750, 540370286};
static DWORD sgdwA5Q3NecromancerNightmare[5] = {540435822, 540501358, 540566894, 540632430, 543253870};
static DWORD sgdwA5Q3NecromancerHell[5] = {543319406, 543384942, 543450478, 543516014, 543581550};
static DWORD sgdwA5Q3Paladin[5] = {540107120, 540172656, 540238192, 540303728, 540369264};
static DWORD sgdwA5Q3PaladinNightmare[5] = {540434800, 540500336, 540565872, 540631408, 543252848};
static DWORD sgdwA5Q3PaladinHell[5] = {543318384, 543383920, 543449456, 543514992, 543580528};
static DWORD sgdwA5Q3Sorceress[7] = {540107375, 540172911, 540238447, 540303983, 540369519, 540435055, 540500591};
static DWORD sgdwA5Q3SorceressNightmare[5] = {540435055, 540500591, 540566127, 540631663, 543253103};
static DWORD sgdwA5Q3SorceressHell[6] = {543253103, 543318639, 543384175, 543449711, 543515247, 543580783};
static DWORD sgdwA5Q3Druid[5] = {540111460, 540176996, 540242532, 540308068, 540373604};
static DWORD sgdwA5Q3DruidNightmare[5] = {540439140, 540504676, 540570212, 540635748, 543257188};
static DWORD sgdwA5Q3DruidHell[5] = {543322724, 543388260, 543453796, 543519332, 543584868};
static DWORD sgdwA5Q3Assassin[7] = {544371819, 543322743, 543586401, 544433507, 544697443, 543978594, 544369523};
static DWORD sgdwA5Q3AssassinNightmare[7] = {544366905, 543323961, 543586361, 544432953, 544697401, 544699449, 544371001};
static DWORD sgdwA5Q3AssassinHell[7] = {544366903, 543323959, 543586359, 544432951, 544697399, 544699447, 544370999};

static A5Q3REWARDS sgtA5Q3Rewards[7] =
	{
		{sgdwA5Q3Amazon, 5},
		{sgdwA5Q3Sorceress, 7},
		{sgdwA5Q3Necromancer, 5},
		{sgdwA5Q3Paladin, 5},
		{sgdwA5Q3Barbarian, 5},
		{sgdwA5Q3Druid, 5},
		{sgdwA5Q3Assassin, 7},
};

static A5Q3REWARDS sgtA5Q3RewardsNightmare[7] =
	{
		{sgdwA5Q3AmazonNightmare, 5},
		{sgdwA5Q3SorceressNightmare, 5},
		{sgdwA5Q3NecromancerNightmare, 5},
		{sgdwA5Q3PaladinNightmare, 5},
		{sgdwA5Q3BarbarianNightmare, 5},
		{sgdwA5Q3DruidNightmare, 5},
		{sgdwA5Q3AssassinNightmare, 7},
};

static A5Q3REWARDS sgtA5Q3RewardsHell[7] =
	{
		{sgdwA5Q3AmazonHell, 18},
		{sgdwA5Q3SorceressHell, 6},
		{sgdwA5Q3NecromancerHell, 5},
		{sgdwA5Q3PaladinHell, 5},
		{sgdwA5Q3BarbarianHell, 5},
		{sgdwA5Q3DruidHell, 5},
		{sgdwA5Q3AssassinHell, 7},
};

UNIT *__fastcall QuestsSpawnNear(GAME *ptGame, int nX, int nY, GAMEROOM *hRoom, BOOL fFlags, int nClass);

static void __fastcall A5Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg);
static BYTE __fastcall A5Q3Sequence(QUEST *pQuestInfo);
static void __fastcall A5Q3NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam);
static BOOL __fastcall A5Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg);
static BOOL __fastcall A5Q3ReleaseNpc(GAME *ptGame, UNIT *hUnit, void *pArg);
static void __fastcall A5Q3ThreatDropped(UNIT *hUnit);
static void __fastcall A5Q3SpawnTownNpc(QUEST *pQuest, A5Q3RECORD *pQuestRecord);
static void __fastcall A5Q3RemoveNpcs(QUEST *pQuest);
static void __fastcall A5Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q3PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam);
static void __fastcall A5Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam);
BOOL __fastcall A5Q3FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg);
void __fastcall A5Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam);
void __fastcall A5Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam);
BYTE __fastcall A5Q3StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
BOOL __fastcall A5Q3FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg);
BYTE __fastcall A5Q3Timer(GAME *ptGame, QUEST *pQuest);

static __inline void A5Q3GivePath(A5QPATHINFO **ppPathInfo, BYTE *pbGiven, void **ppCell)
{
	if (*ppPathInfo && (*ppPathInfo)->field_04 && !*pbGiven)
	{
		PresetInfoDetachFirstDword((PRESETINFO *)ppPathInfo, (DWORD *)ppCell);
		*pbGiven = 1;
	}
}

static __inline void A5Q4StartPortal(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 34);
	if (pQuest && ((A5Q4RECORD *)pQuest->pQuestRecord)->bPortalPending)
		EventAdd(ptGame, hObject, 7, ptGame->nFrame + 12);
}

void __fastcall A5Q3CreditPartyMember(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	GAMEROOM *hRoom;
	DWORD dwLevelId;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (!hRoom)
		return;
	dwLevelId = DungeonRoomGetLevelId(hRoom);
	if (!dwLevelId)
		return;
	if (DrlgGetActNum(dwLevelId) != 4)
		return;
	QuestRecordSetBit(pRecord, 37, 13);
	QuestRecordSetBit(pRecord, 37, 1);
}

BYTE __fastcall A5Q3Active(QUEST *pQuest, int nNpcClass, UNIT *hPlayer, void *pPlayerRecord, DWORD dwUnused)
{
	if (nNpcClass == A5Q3_NPC)
	{
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 8))
			return TRUE;
		if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 0) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1))
		{
			if (pQuest->bState == 1)
				return TRUE;
			if (pQuest->bState == 4 && !((A5Q3RECORD *)pQuest->pQuestRecord)->nIceItems)
				return TRUE;
		}
	}
	else if (nNpcClass == A5Q3_FREEDNPC)
	{
		if (pQuest->bActive && pQuest->bState < 5 && !ITEMSFindByType(hPlayer, A5Q3_CODE_ICE))
			return TRUE;
	}
	else if (nNpcClass == A5Q3_TOWNNPC)
	{
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 1) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 9))
			return TRUE;
	}
	return FALSE;
}

void __fastcall A5Q3AddResistBonus(GAME *ptGame, UNIT *hUnit)
{
	int nBonus;
	STATLIST *hList;

	nBonus = 0;
	if (StepTestGridBit(((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[0], 37, 7))
		nBonus = 10;
	if (StepTestGridBit(((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[1], 37, 7))
		nBonus += 10;
	if (StepTestGridBit(((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[2], 37, 7))
		nBonus += 10;
	if (nBonus)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 0, 0, hUnit->eType, hUnit->dwId);
		if (hList)
		{
			StatsUnitLinkList(hUnit, hList);
			StatsListSetValueB(hList, 39, nBonus);
			StatsListSetValueB(hList, 41, nBonus);
			StatsListSetValueB(hList, 43, nBonus);
			StatsListSetValueB(hList, 45, nBonus);
			PlrMsgStatChanged(hUnit, 39, nBonus, hUnit);
			PlrMsgStatChanged(hUnit, 41, nBonus, hUnit);
			PlrMsgStatChanged(hUnit, 43, nBonus, hUnit);
			PlrMsgStatChanged(hUnit, 45, nBonus, hUnit);
		}
	}
}

void __fastcall A5Q3PartyHasItem(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;

	if (!ITEMSFindByType(hUnit, A5Q3_CODE_ICE))
		return;
	pQuest = QuestsFind(ptGame, 3);
	if (!pQuest)
		return;
	((A5Q3RECORD *)pQuest->pQuestRecord)->bPartyHasItem = 1;
}

static void __fastcall A5Q3Activate(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if ((WORD)pqParam->hEventUnit->dwClassId != A5Q3_NPC)
		return;
	if (pQuestRecord->bNpcMessageDone)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
		pQuestRecord->bNpcMessageDone = 0;
	}
	if (pQuest->bActive && pQuestRecord->bItemMessageDone && pQuest->bStatus < 4)
	{
		pQuest->bStatusFlags = 0;
		QuestsSetStatus(pQuest, 4, NULL, A5Q3SendStatus, TRUE);
		pQuestRecord->bItemMessageDone = 0;
	}
}

static BOOL __fastcall A5Q3SendStatus(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if ((StepTestGridBit(pRecord, 37, 0) || StepTestGridBit(pRecord, 37, 15)) && !StepTestGridBit(pRecord, 37, 13) && !StepTestGridBit(pRecord, 37, 14))
		return FALSE;
	QuestsSendStatus(ptGame, hUnit, 33);
	return FALSE;
}

static BYTE __fastcall A5Q3Sequence(QUEST *pQuestInfo)
{
	QUEST *pNextQuest;

	if (pQuestInfo->bState < 5 && pQuestInfo->bActive)
	{
		if (!pQuestInfo->bState)
			pQuestInfo->bState = 1;
		return TRUE;
	}
	pNextQuest = QuestsFind(pQuestInfo->ptGame, (int)pQuestInfo->dwNextQuestId);
	if (pNextQuest)
	{
#line 328
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		return pNextQuest->pSequence(pNextQuest);
	}
	return FALSE;
}

static void __fastcall A5Q3NpcMessage(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	WORD wNpcClass;
	WORD wMessage;
	GAME *ptGame;
	UNIT *hPlayer;

	wNpcClass = (WORD)pqParam->field_14;
	wMessage = (WORD)pqParam->field_18;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	ptGame = pqParam->ptGame;
	hPlayer = pqParam->hPlayer;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (wNpcClass == A5Q3_NPC)
	{
		if (wMessage == 20116)
		{
			pQuestRecord->bNpcMessageDone = 1;
#line 478
			QuestsSetState(pQuest, 2, D2_THIS_FILE, __LINE__);
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q3FlagPlayer);
			QuestsTextMessage(pqParam->ptGame, pqParam->hPlayer, pqParam->hEventUnit);
			return;
		}
		if (wMessage == 20127)
		{
			if (!ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_ICE) && !pQuestRecord->nIceItems && QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_ICE, 0, 2, TRUE))
			{
				CLIENT *ptClient;
				A5Q3CMD tCmd;

				pQuestRecord->nIceItems++;
				ptClient = SUnitGetClient(pqParam->hPlayer);
				tCmd.bCmd = 93;
				tCmd.bQuest = 33;
				tCmd.bStatusFlags = 1;
				SCmdSendQuestStatus(ptClient, &tCmd);
				pQuestRecord->bItemMessageDone = 1;
			}
			return;
		}
		if (wMessage == 20132)
		{
			if (StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 0))
			{
				if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL, 0, 2, TRUE))
				{
					CLIENT *ptClient;
					A5Q3CMD tCmd;

					QuestRecordSetBit(pRecord, 37, 8);
					ptClient = SUnitGetClient(pqParam->hPlayer);
					tCmd.bCmd = 93;
					tCmd.bQuest = 33;
					tCmd.bStatusFlags = 2;
					SCmdSendQuestStatus(ptClient, &tCmd);
					if (StepTestGridBit(pRecord, 37, 9))
					{
						QuestRecordClearBit(pRecord, 37, 1);
						QuestRecordSetBit(pRecord, 37, 0);
					}
					else if (pQuest->bActive && pQuest->bStatus < 6)
					{
						pQuest->bStatusFlags = 0;
						QuestsSetStatus(pQuest, 6, NULL, A5Q3SendStatus, TRUE);
					}
					if (pQuestRecord->nNpcState == 1)
					{
						pQuestRecord->bFreedNpcFound = 0;
						SUnitIterate(pQuest->ptGame, 1, NULL, A5Q3ReleaseNpc);
						if (!pQuestRecord->bFreedNpcFound)
							SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_FREEDNPC, 4);
						pQuestRecord->bPortalClosing = 1;
						pQuestRecord->nNpcState = 2;
						A5Q3SpawnTownNpc(pQuest, pQuestRecord);
					}
					QuestsSendPlayerRecord(pqParam->ptGame, pqParam->hPlayer);
				}
				return;
			}
			if ((StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15)) && !pQuestRecord->bScrollReplaced && StepTestGridBit(pRecord, 37, 8) && !StepTestGridBit(pRecord, pQuest->eFilter, 7) && !ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_SCROLL))
			{
				if (QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, A5Q3_CODE_SCROLL, 0, 2, TRUE))
					pQuestRecord->bScrollReplaced = 1;
			}
			return;
		}
	}
	else if (wNpcClass == A5Q3_TOWNNPC && wMessage == 20136)
	{
		if (StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 0))
		{
			A5Q3REWARDS *ptRewards;
			DWORD dwLevel;
			DWORD dwCode;
			DWORD dwClass;
			UNIT *hItem;

			ptRewards = sgtA5Q3Rewards;
			dwLevel = StatsUnitGetBaseValue(pqParam->hPlayer, 12);
			switch (pqParam->ptGame->bDifficultyLevel)
			{
			case 1:
				if (pqParam->ptGame->bGameType == 3 || dwLevel > 45)
					ptRewards = sgtA5Q3RewardsNightmare;
				break;
			case 2:
				if (pqParam->ptGame->bGameType == 3 || dwLevel > 65)
					ptRewards = sgtA5Q3RewardsHell;
				break;
			}
			dwClass = pqParam->hPlayer->dwClassId;
			dwCode = ptRewards[dwClass].pdwCodes[SeedRand(QuestsGetSeed(pqParam->ptGame), ptRewards[dwClass].nCodes)];
			hItem = QuestsCreateItem(pqParam->ptGame, pqParam->hPlayer, dwCode, ITEMSGetUnitLevel(pqParam->hPlayer, LEVEL_ID_NONE), 6, TRUE);
			if (hItem)
			{
				A5Q3CMD tCmd;

				tCmd.bCmd = 93;
				tCmd.bStatusFlags = 16;
				tCmd.bQuest = 33;
				tCmd.bSound = ((ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->unobserved_028[0];
				SCmdSendQuestStatus(SUnitGetClient(pqParam->hPlayer), &tCmd);
				QuestRecordSetBit(pRecord, 37, 9);
				if (StepTestGridBit(pRecord, 37, 8))
				{
					QuestRecordClearBit(pRecord, 37, 1);
					QuestRecordSetBit(pRecord, 37, 0);
				}
			}
		}
		return;
	}
	if (wMessage == 20131 && pQuest->bActive)
	{
		if (pQuest->bState <= 3)
		{
#line 863
			QuestsSetState(pQuest, 4, D2_THIS_FILE, __LINE__);
			A5Q3RemoveNpcs(pQuest);
		}
		if (pQuest->bStatus < 3)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q3SendStatus, TRUE);
		}
	}
}

static BOOL __fastcall A5Q3FlagPlayer(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return FALSE;
	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return FALSE;
	if (pQuest->bState == 2)
	{
		QuestRecordSetBit(pRecord, 37, 2);
		return FALSE;
	}
	if (pQuest->bState == 3)
		QuestRecordSetBit(pRecord, 37, 3);
	return FALSE;
}

static BOOL __fastcall A5Q3ReleaseNpc(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUEST *pQuest;
	MONMODECHANGE tModeChange;

	if (hUnit->dwClassId == A5Q3_FREEDNPC)
	{
		if (MonsterAIHasThreats(((MONSTERDATA *)hUnit->uTypeData)->pptThreats))
		{
			MonsterAIClearThreats(ptGame, hUnit, A5Q3ThreatDropped);
			return TRUE;
		}
		MonsterModeInit(hUnit, 12, &tModeChange);
		MonsterModeSet(ptGame, &tModeChange, TRUE);
		pQuest = QuestsFind(ptGame, 33);
		if (pQuest)
			((A5Q3RECORD *)pQuest->pQuestRecord)->bFreedNpcFound = 1;
		return TRUE;
	}
	return FALSE;
}

static void __fastcall A5Q3ThreatDropped(UNIT *hUnit)
{
	A5Q3CMD tCmd;

	tCmd.bCmd = 93;
	tCmd.bStatusFlags = 32;
	tCmd.bQuest = 33;
	SCmdSendQuestStatus(SUnitGetClient(hUnit), &tCmd);
}

static void __fastcall A5Q3SpawnTownNpc(QUEST *pQuest, A5Q3RECORD *pQuestRecord)
{
	UNIT *hSpot;
	UNIT *hNpc;
	UNIT *hPortal;
	GAMEROOM *hRoom;
	GAMECOORD tCoord;
	void **ppCell;
	OBJINIT tInit;

	if (pQuestRecord->bTownSpotSet != 1)
		return;
	hSpot = SUnitFind(pQuest->ptGame, 2, pQuestRecord->dwTownSpotId);
	if (!hSpot)
		return;
	tInit.hRoom = (GAMEROOM *)UnitGetPathRoom(hSpot);
	tInit.nX = (int)UnitGetX(hSpot);
	tInit.nY = (int)UnitGetY(hSpot);
	if (pQuestRecord->bTownNpcSpawned)
		return;
	hNpc = QuestsSpawnNear(pQuest->ptGame, tInit.nX, tInit.nY, tInit.hRoom, TRUE, A5Q3_TOWNNPC);
	if (!hNpc)
		return;
	pQuestRecord->dwTownNpcId = hNpc->dwId;
	pQuestRecord->bTownNpcSpawned = 1;
	ppCell = AiGetCell(hNpc);
	if (pQuestRecord->pTownPathInfo && pQuestRecord->pTownPathInfo->field_04 && !pQuestRecord->bTownPathGiven)
	{
		pQuestRecord->bTownPathGiven = 1;
		PresetInfoDetachFirstDword((PRESETINFO *)&pQuestRecord->pTownPathInfo, (DWORD *)ppCell);
	}
	UnitGetPosition(hNpc, &tCoord);
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hNpc), tCoord.dwX, tCoord.dwY);
	if (hRoom)
	{
		hPortal = SUnitCreate(2, 189, (int)tCoord.dwX, (int)tCoord.dwY, pQuest->ptGame, hRoom, 1, 1, 0);
		if (hPortal)
		{
			pQuestRecord->bTownPortalMade = 1;
			pQuestRecord->dwTownPortalId = hPortal->dwId;
		}
	}
	A5Q3Sequence(pQuest);
}

static void __fastcall A5Q3RemoveNpcs(QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;
	MONMODECHANGE tModeChange;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bTownNpcSpawned && pQuestRecord->nNpcState != 2)
	{
		hNpc = SUnitFind(pQuest->ptGame, 1, pQuestRecord->dwTownNpcId);
		if (hNpc)
		{
			if (MonsterAIHasThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats))
				MonsterAIClearThreats(pQuest->ptGame, hNpc, NULL);
			MonsterModeInit(hNpc, 12, &tModeChange);
			MonsterModeSet(pQuest->ptGame, &tModeChange, TRUE);
			DungeonRoomAddNode(UnitGetPathRoom(hNpc), hNpc->eType, pQuestRecord->dwTownNpcId);
			UnitClearCollision(hNpc);
			UnitRoomRemoveUnit(hNpc);
		}
		else
			SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_TOWNNPC, 4);
		pQuestRecord->bTownNpcSpawned = 0;
	}
	if (pQuestRecord->bNpcBSpawned)
	{
		hNpc = SUnitFind(pQuest->ptGame, 1, pQuestRecord->dwNpcBId);
		if (hNpc)
		{
			if (MonsterAIHasThreats(((MONSTERDATA *)hNpc->uTypeData)->pptThreats))
				MonsterAIClearThreats(pQuest->ptGame, hNpc, NULL);
			PathClearSteps(hNpc->ptPath);
			EventRemoveByType(pQuest->ptGame, hNpc, 2);
			MonsterModeInit(hNpc, 12, &tModeChange);
			MonsterModeSet(pQuest->ptGame, &tModeChange, TRUE);
		}
		else
			SUnitInactiveRemoveClass(pQuest->ptGame, 1, A5Q3_NPCB, 4);
		pQuestRecord->bNpcBSpawned = 0;
	}
	if (!pQuestRecord->nNpcBState)
		pQuestRecord->nNpcBState = 1;
}

static void __fastcall A5Q3Talk(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	MONMODECHANGE tModeChange;
	QUESTBITARRAY *pRecord;
	DWORD dwBit0;
	DWORD dwBit13;
	int nNpcClass;
	int nTable;
	GAME *ptGame = pQuest->ptGame;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	dwBit0 = StepTestGridBit(pRecord, pQuest->eFilter, 0);
	dwBit13 = StepTestGridBit(pRecord, pQuest->eFilter, 13);
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	nNpcClass = (int)pqParam->hEventUnit->dwClassId;
	if (nNpcClass == A5Q3_FREEDNPC)
	{
		if (pQuest->bState == 6)
		{
			MonsterModeInit(pqParam->hEventUnit, 12, &tModeChange);
			MonsterModeSet(pqParam->ptGame, &tModeChange, TRUE);
		}
		return;
	}
	if (nNpcClass == A5Q3_NPC)
	{
		if (pQuest->bState == 4)
		{
			if (!ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_ICE) && !pQuestRecord->nIceItems)
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 3);
			return;
		}
		if ((StepTestGridBit(pRecord, pQuest->eFilter, 0) || StepTestGridBit(pRecord, pQuest->eFilter, 15)) && !pQuestRecord->bScrollReplaced && StepTestGridBit(pRecord, 37, 8) && !StepTestGridBit(pRecord, pQuest->eFilter, 7) && !ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_SCROLL))
			QuestsNpcTable(pQuest, (void *)pqParam->field_14, A5Q3_NPC, 5);
	}
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1))
	{
		if (nNpcClass == A5Q3_TOWNNPC)
		{
			if (!StepTestGridBit(pRecord, 37, 9))
				QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
			return;
		}
		if (nNpcClass == A5Q3_NPC && StepTestGridBit(pRecord, 37, 8))
			return;
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 5);
		return;
	}
	if (QuestsHasPlayer(pQuest, pqParam->hPlayer->dwId) == 1)
	{
		QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, 6);
		return;
	}
	if (dwBit0 == 1)
		return;
	if (pQuest->bState >= 5 && !dwBit13)
		return;
	if (!pQuest->bActive)
		return;
	nTable = sgnA5Q3NpcTable[pQuest->bState];
	if (nTable == -1)
		return;
	if ((DWORD)nTable >= 10)
		return;
	QuestsNpcTable(pQuest, (void *)pqParam->field_14, nNpcClass, nTable);
}

static void __fastcall A5Q3PlayerLeft(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;

	QuestsPlayersRemove(&pQuest->tPlayers, pqParam->hPlayer->dwId);
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	QuestsPlayersRemove(&pQuestRecord->tPlayers, pqParam->hPlayer->dwId);
	if (ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_ICE))
		pQuestRecord->nIceItems--;
}

static void __fastcall A5Q3ChangedLevel(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	UNIT *hPlayer;
	GAME *ptGame;
	int nLevelOld;
	int nLevelNew;
	BYTE fChanged;

	nLevelOld = (int)pqParam->field_14;
	nLevelNew = (int)pqParam->field_18;
	if (nLevelNew == 112)
	{
		if (pQuest->bActive && !pQuest->bState)
		{
			pQuest->bState = 1;
			A5Q3RemoveNpcs(pQuest);
		}
	}
	else if (nLevelNew == 113 || nLevelNew == 114)
	{
		if (pQuest->bActive)
		{
			fChanged = FALSE;
			if (pQuest->bState <= 2)
			{
#line 1063
				QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
				fChanged = TRUE;
			}
			if (!pQuest->bStatus)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
				fChanged = TRUE;
			}
			if (fChanged)
				SUnitIterate(pQuest->ptGame, 0, NULL, A5Q3FlagPlayer);
			A5Q3RemoveNpcs(pQuest);
		}
	}
	if (nLevelOld == 109)
	{
		QuestsPlayerLeft(pQuest, pqParam);
		if (pQuest->bState == 2)
		{
			hPlayer = pqParam->hPlayer;
			ptGame = pqParam->ptGame;
			pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
			if (StepTestGridBit(pRecord, pQuest->eFilter, 0) == 1)
				return;
			if (StepTestGridBit(pRecord, pQuest->eFilter, 1) == 1)
				return;
#line 1092
			QuestsSetState(pQuest, 3, D2_THIS_FILE, __LINE__);
			if (!pQuest->bStatus)
			{
				pQuest->bStatusFlags = 0;
				QuestsSetStatus(pQuest, 1, NULL, A5Q3SendStatus, TRUE);
			}
			SUnitIterate(pQuest->ptGame, 0, NULL, A5Q3FlagPlayer);
		}
	}
	if (nLevelNew >= 121 && nLevelNew <= 124 && pQuest->bActive && pQuest->bState < 5)
	{
		SUnitIterate(pqParam->ptGame, 0, pqParam->hEventUnit, A5Q3FlagSeen);
		pQuest->bState = 6;
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->nNpcState = 2;
		if (!pQuestRecord->nNpcBState)
			pQuestRecord->nNpcBState = 1;
	}
}

void __fastcall A5Q3Init(QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	int i;

	for (i = 0; i < NUM_QUESTCALLBACKS; i++)
		pQuest->pCallback[i] = NULL;
	pQuest->pCallback[10] = A5Q3PlayerLeft;
	pQuest->pCallback[QUESTCALLBACK_CHANGEDLEVEL] = A5Q3ChangedLevel;
	pQuest->pCallback[0] = A5Q3Talk;
	pQuest->pCallback[2] = A5Q3Activate;
	pQuest->pCallback[11] = A5Q3NpcMessage;
	pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME] = A5Q3PlayerStarted;
	pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME] = A5Q3PlayerJoined;
	pQuest->ptNpcTables = sgtA5Q3Npcs;
	pQuest->bCallbacksEnabled = 1;
	pQuest->bState = 0;
#line 1440
	pQuestRecord = (A5Q3RECORD *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(A5Q3RECORD));
	pQuest->pQuestRecord = (QUESTBITARRAY *)pQuestRecord;
	pQuest->eFilter = 37;
	pQuest->pStatusFilter = A5Q3StatusFilter;
	pQuest->bDoneStateMin = 5;
	pQuest->pActiveFilter = A5Q3Active;
	pQuest->pSequence = A5Q3Sequence;
	pQuest->dwNextQuestId = 34;
	for (i = 0; i < (int)(sizeof(A5Q3RECORD) / sizeof(DWORD)); i++)
		((DWORD *)pQuestRecord)[i] = 0;
	QuestsPlayersClear(&pQuestRecord->tPlayers);
	pQuestRecord->nNpcState = 0;
	pQuestRecord->nNpcBState = 0;
}

BOOL __fastcall A5Q3FlagSeen(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, 37, 0) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 1) == 1)
		return FALSE;
	if (StepTestGridBit(pRecord, 37, 13) == 1)
		return FALSE;
	QuestRecordSetBit(pRecord, 37, 14);
	QuestsSendFlagInAct(hUnit, 33, 0);
	return FALSE;
}

void __fastcall A5Q3PlayerStarted(QUEST *pQuest, QUESTPARAM *pqParam)
{
	A5Q3RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	GAME *ptGame;
	UNIT *hPlayer;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_ICE))
		pQuestRecord->nIceItems = 1;
	hPlayer = pqParam->hPlayer;
	ptGame = pqParam->ptGame;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 15))
	{
		if (!pQuest->bActive)
			return;
		if (StepTestGridBit(pRecord, pQuest->eFilter, 3))
		{
			pQuest->bState = 3;
			pQuest->bStatus = 1;
		}
		else if (StepTestGridBit(pRecord, pQuest->eFilter, 2))
		{
			pQuest->bState = 2;
			pQuest->bStatus = 1;
		}
		if (pQuestRecord->nIceItems)
		{
			pQuest->bState = 3;
			pQuest->bStatus = 4;
		}
		return;
	}
	pQuestRecord->nNpcState = 2;
	pQuestRecord->nNpcBState = 1;
}

void __fastcall A5Q3PlayerJoined(QUEST *pQuest, QUESTPARAM *pqParam)
{
	QUEST *pNextQuest;
	QUESTBITARRAY *pRecord;
	GAME *ptGame;

	if (ITEMSFindByType(pqParam->hPlayer, A5Q3_CODE_ICE))
		((A5Q3RECORD *)pQuest->pQuestRecord)->nIceItems++;
	if (!pQuest->bActive || pQuest->bState >= 5)
	{
		pNextQuest = QuestsFind(pQuest->ptGame, 34);
		if (pNextQuest && pNextQuest->bActive)
		{
			ptGame = pqParam->ptGame;
			pRecord = ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
			if (!StepTestGridBit(pRecord, 37, 1) && !StepTestGridBit(pRecord, 37, 6) && !StepTestGridBit(pRecord, 37, 0))
				QuestRecordSetBit(pRecord, 38, 14);
		}
	}
}

BYTE __fastcall A5Q3StatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus)
{
	A5Q3RECORD *pQuestRecord;
	WORD wParty;
	BOOL fCarried;

	*pbStatus = 0;
	if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 0))
		return TRUE;
	if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 1) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 13))
	{
		if (!pQuest->bActive)
			return TRUE;
		fCarried = FALSE;
		if (ITEMSFindByType(hPlayer, A5Q3_CODE_ICE))
			fCarried = TRUE;
		else
		{
			pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
			wParty = SUnitGetParty(hPlayer);
			if (wParty != 65535)
			{
				pQuestRecord->bPartyHasItem = 0;
				PartyForEach(pQuest->ptGame, wParty, A5Q3PartyHasItem, NULL);
				if (pQuestRecord->bPartyHasItem)
					fCarried = TRUE;
			}
		}
		if (fCarried)
		{
			*pbStatus = 4;
			return TRUE;
		}
		if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, 37, 14))
		{
			*pbStatus = 12;
			return TRUE;
		}
		if (pQuest->bState < 5)
			*pbStatus = pQuest->bStatus;
		return TRUE;
	}
	if (StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 8) && !StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 9))
	{
		*pbStatus = 6;
		return TRUE;
	}
	if (!StepTestGridBit((QUESTBITARRAY *)pPlayerRecord, pQuest->eFilter, 8))
	{
		*pbStatus = 5;
		return TRUE;
	}
	*pbStatus = 13;
	return TRUE;
}

void __fastcall A5Q3ObjInitTownSpot(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->dwTownSpotId = ptInit->hObject->dwId;
		pQuestRecord->bTownSpotSet = 1;
		pQuestRecord->nTownSpotX = ptInit->nX;
		pQuestRecord->nTownSpotY = ptInit->nY;
		switch (pQuestRecord->nNpcState)
		{
		case 2:
			A5Q3Sequence(pQuest);
			if (!pQuestRecord->bTownNpcSpawned)
			{
				hNpc = QuestsSpawnNear(ptInit->ptGame, ptInit->nX, ptInit->nY, ptInit->hRoom, TRUE, A5Q3_TOWNNPC);
				if (hNpc)
				{
					pQuestRecord->dwTownNpcId = hNpc->dwId;
					pQuestRecord->bTownNpcSpawned = 1;
					A5Q3GivePath(&pQuestRecord->pTownPathInfo, &pQuestRecord->bTownPathGiven, AiGetCell(hNpc));
				}
			}
			break;
		}
	}
	A5Q4StartPortal(ptInit->ptGame, ptInit->hObject);
}

void __fastcall A5Q3MakeEntrance(GAME *ptGame, UNIT *hObject)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hEntrance;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return;
	if (!pQuest->bActive)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->bEntranceMade)
		return;
	hEntrance = SUnitCreate(2, 558, (int)UnitGetX(hObject), (int)UnitGetY(hObject), ptGame, (GAMEROOM *)UnitGetPathRoom(hObject), 1, 0, 0);
	if (hEntrance)
	{
		hEntrance->dwFlags0 |= 50331648;
		pQuestRecord->bEntranceMade = 1;
		pQuestRecord->dwEntranceId = hEntrance->dwId;
		return;
	}
	EventAdd(pQuest->ptGame, hObject, 7, pQuest->ptGame->nFrame + 25);
}

void __fastcall A5Q3ObjInitEntrance(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (!pQuest)
		return;
	if (!pQuest->bActive)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->dwEntranceSpotId = ptInit->hObject->dwId;
	if (!pQuestRecord->bEntranceMade)
		EventAdd(pQuest->ptGame, ptInit->hObject, 7, pQuest->ptGame->nFrame + 25);
}

void __fastcall A5Q3ObjInitNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (!pQuest)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nNpcBState)
		return;
	if (pQuestRecord->bNpcBSpawned)
		return;
	hNpc = QuestsSpawnNear(ptInit->ptGame, ptInit->nX, ptInit->nY, ptInit->hRoom, TRUE, A5Q3_NPCB);
	if (hNpc)
	{
		pQuestRecord->dwNpcBId = hNpc->dwId;
		pQuestRecord->bNpcBSpawned = 1;
		A5Q3GivePath(&pQuestRecord->pNpcBPathInfo, &pQuestRecord->bNpcBPathGiven, AiGetCell(hNpc));
	}
}

void __fastcall A5Q3ObjInitMonster(OBJINIT *ptInit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hMonster;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (!pQuest)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (pQuestRecord->nNpcBState != 1)
		return;
	if (pQuestRecord->bMonsterSpawned)
		return;
	hMonster = MonsterSpawnClass(ptInit->ptGame, ptInit->hRoom, 672, ptInit->nX, ptInit->nY, 1);
	if (hMonster)
	{
		pQuestRecord->dwMonsterId = hMonster->dwId;
		pQuestRecord->bMonsterSpawned = 1;
	}
}

void __fastcall A5Q3PortalStep(QUEST *pQuest, UNIT *hPortal)
{
	A5Q3RECORD *pQuestRecord;

	switch (hPortal->dwMode)
	{
	case 1:
		UnitSetMode(hPortal, 2);
		break;
	case 2:
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		if (DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hPortal)) == 109)
		{
			if (++pQuestRecord->nTownPortalTicks > 5)
				pQuestRecord->bTownPortalClosing = 1;
			if (pQuestRecord->bTownPortalClosing)
				UnitSetMode(hPortal, 3);
		}
		else if (pQuestRecord->bPortalClosing)
			UnitSetMode(hPortal, 3);
		break;
	case 3:
		UnitSetMode(hPortal, 4);
		break;
	}
	EventAdd(pQuest->ptGame, hPortal, 7, pQuest->ptGame->nFrame + 25);
}

BOOL __fastcall A5Q3CreateObject(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	GAMEROOM *hRoom;
	UNIT *hPortal;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		if (pQuestRecord->bPortalMade)
			return TRUE;
		if (pQuestRecord->nNpcState)
		{
			hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), pQuestRecord->tPortalSpot.dwX, pQuestRecord->tPortalSpot.dwY);
			if (!hRoom)
			{
				pQuestRecord->tPortalSpot.dwX += 3;
				pQuestRecord->tPortalSpot.dwY += 3;
				return FALSE;
			}
			hPortal = SUnitCreate(2, 189, (int)pQuestRecord->tPortalSpot.dwX, (int)pQuestRecord->tPortalSpot.dwY, ptGame, hRoom, 1, 1, 0);
			if (hPortal)
			{
				pQuestRecord->bPortalMade = 1;
				pQuestRecord->dwPortalId = hPortal->dwId;
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q3GetObjectSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->nNpcState)
		return FALSE;
	if (!pQuestRecord->bPortalMade)
	{
		UnitGetPosition(hUnit, ptCoord);
		return TRUE;
	}
	*ptCoord = pQuestRecord->tPortalSpot;
	return TRUE;
}

BOOL __fastcall A5Q3SetSpot(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	UnitGetPosition(hUnit, &pQuestRecord->tPortalSpot);
	pQuestRecord->bPortalSpotSet = 1;
	return TRUE;
}

void __fastcall A5Q3UnitArrived(GAME *ptGame, UNIT *hUnit)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;

	pQuest = QuestsFind(ptGame, 33);
	if (pQuest)
	{
		pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
		pQuestRecord->bPortalClosing = 1;
		pQuestRecord->nNpcState = 2;
		A5Q3SpawnTownNpc(pQuest, pQuestRecord);
	}
}

BOOL __fastcall A5Q3TestWaiting(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return FALSE;
	return ((A5Q3RECORD *)pQuest->pQuestRecord)->nNpcState == 0;
}

void __fastcall A5Q3NpcSeen(GAME *ptGame)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q3SendStatus, TRUE);
}

void __fastcall A5Q3ObjInitFrozenNpc(OBJINIT *ptInit)
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 33);
	if (!pQuest)
		return;
	((A5Q3RECORD *)pQuest->pQuestRecord)->dwFrozenNpcId = ptInit->hObject->dwId;
	if (!pQuest->bActive)
		return;
	if (pQuest->bStatus >= 2)
		return;
	pQuest->bStatusFlags = 0;
	QuestsSetStatus(pQuest, 2, NULL, A5Q3SendStatus, TRUE);
}

BOOL __fastcall A5Q3OperateFrozenNpc(OBJOPERATE *pObjectParam)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	QUESTBITARRAY *pRecord;
	GAME *ptGame;

	pQuest = QuestsFind(pObjectParam->ptGame, 33);
	if (!pQuest)
		return FALSE;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!ITEMSFindByType(pObjectParam->hPlayer, A5Q3_CODE_ICE))
	{
		QuestsSendUnitMessage(pObjectParam->hPlayer, pObjectParam->hObject, 20131);
		if (pQuest->bStatus == 1)
		{
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 3, NULL, A5Q3SendStatus, TRUE);
		}
	}
	else
	{
		ptGame = pObjectParam->ptGame;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(pObjectParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!StepTestGridBit(pRecord, pQuest->eFilter, 0) && !StepTestGridBit(pRecord, pQuest->eFilter, 1) && ITEMSFindByType(pObjectParam->hPlayer, A5Q3_CODE_ICE))
		{
			pQuestRecord->nIceItems--;
			QuestsRemoveItem(pObjectParam->ptGame, pObjectParam->hPlayer, A5Q3_CODE_ICE);
#line 1955
			QuestsSetState(pQuest, 5, D2_THIS_FILE, __LINE__);
			pQuestRecord->nNpcState = 1;
			QuestRecordSetBit(pRecord, 37, 13);
			QuestRecordSetBit(pRecord, 37, 1);
			pQuest->bStatusFlags = 0;
			QuestsSetStatus(pQuest, 5, NULL, A5Q3SendStatus, TRUE);
			QuestsSetAll(pQuest->ptGame, 16);
			SUnitIterate(pObjectParam->ptGame, 0, pObjectParam->hPlayer, A5Q3FlagParty);
			SUnitIterate(pObjectParam->ptGame, 0, pObjectParam->hPlayer, A5Q3FlagSeen);
			if (!pQuestRecord->bTimerPending)
			{
				pQuestRecord->bTimerPending = 1;
				pQuestRecord->nThawX = (int)UnitGetX(pObjectParam->hObject);
				pQuestRecord->nThawY = (int)UnitGetY(pObjectParam->hObject);
				QuestsAddTimer(pQuest, A5Q3Timer, 1);
				DungeonRoomSetHold((GAMEROOM *)UnitGetPathRoom(pObjectParam->hObject), FALSE);
			}
		}
	}
	return FALSE;
}

BOOL __fastcall A5Q3FlagParty(GAME *ptGame, UNIT *hUnit, void *pArg)
{
	QUESTBITARRAY *pRecord;
	WORD wParty;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (!StepTestGridBit(pRecord, 37, 13))
		return FALSE;
	wParty = SUnitGetParty(hUnit);
	if (wParty != 65535)
		PartyForEach(ptGame, wParty, A5Q3CreditPartyMember, NULL);
	return FALSE;
}

BYTE __fastcall A5Q3Timer(GAME *ptGame, QUEST *pQuest)
{
	A5Q3RECORD *pQuestRecord;
	UNIT *hFrozen;
	UNIT *hNpc;

	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!pQuestRecord->bFreedNpcSpawned)
	{
		hFrozen = SUnitFind(ptGame, 2, pQuestRecord->dwFrozenNpcId);
		if (pQuestRecord->nThawStep == 0)
		{
			if (hFrozen)
			{
				UnitSetMode(hFrozen, 2);
				UnitClearCollision(hFrozen);
			}
			pQuestRecord->nThawStep = 1;
		}
		else if (pQuestRecord->nThawStep == 1)
		{
			pQuestRecord->nThawStep = 2;
			if (hFrozen)
			{
				hNpc = QuestsSpawnNear(ptGame, pQuestRecord->nThawX, pQuestRecord->nThawY, (GAMEROOM *)UnitGetPathRoom(hFrozen), TRUE, A5Q3_FREEDNPC);
				if (hNpc)
				{
					DungeonRoomAddNode((GAMEROOM *)UnitGetPathRoom(hFrozen), hFrozen->eType, hFrozen->dwId);
					UnitRoomRemoveUnit(hFrozen);
					A5Q3GivePath(&pQuestRecord->pTownPathInfo, &pQuestRecord->bTownPathGiven, AiGetCell(hNpc));
					pQuestRecord->dwFreedNpcId = hNpc->dwId;
					pQuestRecord->bFreedNpcSpawned = 1;
					A5Q3Sequence(pQuest);
					pQuestRecord->bTimerPending = 0;
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

void __fastcall A5Q3ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	if (!pSource)
		return;
	pQuestRecord->pTownPathInfo = (A5QPATHINFO *)PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bTownNpcSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, 1, pQuestRecord->dwTownNpcId);
	if (hNpc && pQuestRecord->pTownPathInfo && pQuestRecord->pTownPathInfo->field_04 && !pQuestRecord->bTownPathGiven)
	{
		PresetInfoDetachFirstDword((PRESETINFO *)&pQuestRecord->pTownPathInfo, (DWORD *)AiGetCell(hNpc));
		pQuestRecord->bTownPathGiven = 1;
	}
}

void __fastcall A5Q3ObjectPresetB(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource)
{
	QUEST *pQuest;
	A5Q3RECORD *pQuestRecord;
	UNIT *hNpc;

	pQuest = QuestsFind(ptGame, 33);
	if (!pQuest || !pSource)
		return;
	pQuestRecord = (A5Q3RECORD *)pQuest->pQuestRecord;
	pQuestRecord->pNpcBPathInfo = (A5QPATHINFO *)PresetFileListClone(pQuest->ptGame->pMemPool, pSource);
	if (!pQuestRecord->bNpcBSpawned)
		return;
	hNpc = SUnitFind(pQuest->ptGame, 1, pQuestRecord->dwNpcBId);
	if (hNpc && pQuestRecord->pNpcBPathInfo && pQuestRecord->pNpcBPathInfo->field_04 && !pQuestRecord->bNpcBPathGiven)
	{
		PresetInfoDetachFirstDword((PRESETINFO *)&pQuestRecord->pNpcBPathInfo, (DWORD *)AiGetCell(hNpc));
		pQuestRecord->bNpcBPathGiven = 1;
	}
}
