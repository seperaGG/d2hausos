#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\QUESTS\\QUESTS.CPP"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/Items.h"
#include "../ITEMS/ItemMode.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/PlrIntro.h"
#include "../PLAYER/PlrMsg.h"
#include "QUESTS.h"
#include "a1q1.h"
#include "a1q2.h"
#include "a1q3.h"
#include "a1q4.h"
#include "a1q5.h"
#include "a1q6.h"
#include "a2q0.h"
#include "a2q1.h"
#include "a2q2.h"
#include "a2q3.h"
#include "a2q4.h"
#include "a2q5.h"
#include "a2q6.h"
#include "a2q7.h"
#include "a2q8.h"
#include "a3q0.h"
#include "a3q1.h"
#include "a3q2.h"
#include "a3q3.h"
#include "a3q4.h"
#include "a3q5.h"
#include "a3q6.h"
#include "a3q7.h"
#include "a4q1.h"
#include "a4q2.h"
#include "QuestsFX.h"
#include "a4q3.h"
#include "../UNIT/SUnit.h"
#include "../AI/AiGeneral.h"
#include "a5q1.h"
#include "a5q2.h"
#include "a5q3.h"
#include "a5q4.h"
#include "a5q5.h"
#include "a5q6.h"
#include "../MONSTER/MonsterSpawn.h"

struct QUESTINITROW
{
 	PFNQUESTINIT	pQuestInit;
 	BYTE		bAct;
 	BYTE		unobserved_05[3];
 	DWORD		field_08;
 	BYTE		bNoReset;
 	BYTE		unobserved_0d[3];
 	int			nQuestId;
 	int			nRecordWord;
};
typedef struct QUESTINITROW QUESTINITROW;

struct QUESTINTROROW
{
 	PFNQUESTINIT	pQuestInit;
 	BYTE		bAct;
 	BYTE		unobserved_05[3];
};
typedef struct QUESTINTROROW QUESTINTROROW;

#pragma pack(push, 1)
struct QUESTSTATUSMSG
{
	BYTE		bCmd;
	BYTE		abStatus[MAX_QUEST_STATUS];
};
struct QUESTINFOMSG
{
	BYTE		bCmd;
	WORD		field_01;
	WORD		field_03;
	WORD		field_05;
	WORD		field_07;
	WORD		field_09;
	DWORD		field_0b;
};
struct QUESTSTATEMSG
{
	BYTE		bCmd;
	BYTE		bQuest;
	BYTE		field_02;
	BYTE		field_03;
	BYTE		field_04;
};
struct QUESTLISTMSG
{
	BYTE		bCmd;
	BYTE		abQuests[37];
};
struct QUESTRECORDMSG
{
	BYTE		bCmd;
	BYTE		abRecord[96];
};
struct QUESTFLAGMSG
{
	BYTE		bCmd;
	BYTE		bValue;
};
struct QUESTNPCMSG
{
	BYTE		bCmd;
	BYTE		field_01;
	DWORD		dwUnitId;
};
struct QUESTINTROMSG
{
	BYTE		bCmd;
	BYTE		bAct;
	WORD		awNpcs[12];
};
struct QUESTSYSMSG
{
	BYTE		bCmd;
	BYTE		field_01;
	DWORD		field_02;
	BYTE		field_06;
	BYTE		unobserved_07;
	BYTE		field_08;
	BYTE		unobserved_09;
	WORD		field_0a;
	BYTE		unobserved_0c[40 - 12];
};
#pragma pack(pop)
typedef struct QUESTSTATUSMSG QUESTSTATUSMSG;
typedef struct QUESTINFOMSG QUESTINFOMSG;
typedef struct QUESTSTATEMSG QUESTSTATEMSG;
typedef struct QUESTLISTMSG QUESTLISTMSG;
typedef struct QUESTRECORDMSG QUESTRECORDMSG;
typedef struct QUESTFLAGMSG QUESTFLAGMSG;
typedef struct QUESTNPCMSG QUESTNPCMSG;
typedef struct QUESTINTROMSG QUESTINTROMSG;
typedef struct QUESTSYSMSG QUESTSYSMSG;

#define QUEST_CODE_SHAFT		543585133
#define QUEST_CODE_AMULET		544237942
#define QUEST_CODE_BOX		544763746
#define QUEST_CODE_EYE		544826737
#define QUEST_CODE_HEART		544368753
#define QUEST_CODE_BRAIN		544367217
#define QUEST_CODE_FLAIL1		540108401
#define QUEST_CODE_FLAIL2		540173937
#define QUEST_CODE_RING			544106866
#define QUEST_CODE_BKD			543452002
#define QUEST_CODE_TRS			544436852

static BYTE sgbQuestGate = 1;

static QUESTINITROW sgQuestInit[36] =
{
	{ QuestsInitWarriv,      0, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 0, 0 },
	{ A1Q1Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 1, 1 },
	{ A1Q2Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 2, 2 },
	{ A1Q3Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 3, 3 },
	{ A1Q4Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 4, 4 },
	{ A1Q5Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 5, 5 },
	{ A1Q6Init,         0, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 6, 6 },
	{ A2Q0Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 7, 8 },
	{ A2Q1Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 8, 9 },
	{ A2Q2Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 9, 10 },
	{ A2Q3Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 10, 11 },
	{ A2Q4Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 11, 12 },
	{ A2Q5Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 12, 13 },
	{ A2Q6Init,         1, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 13, 14 },
	{ A2Q7Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 26, 30 },
	{ A2Q8Init,         1, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 27, 31 },
	{ A3Q0Init,         2, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 14, 16 },
	{ A3Q1Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 15, 17 },
	{ A3Q2Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 16, 18 },
	{ A3Q3Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 17, 19 },
	{ A3Q4Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 18, 20 },
	{ A3Q5Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 19, 21 },
	{ A3Q6Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 20, 22 },
	{ A3Q7Init,         2, { 0, 0, 0 }, 100, 0, { 0, 0, 0 }, 28, 32 },
	{ A4Q0Init,         3, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 21, 24 },
	{ A4Q1Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 22, 25 },
	{ A4Q2Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 23, 26 },
	{ A4Q3Init,         3, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 24, 27 },
	{ A1Q6NaviInit,   0, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 25, 29 },
	{ QuestsFXInit,     3, { 0, 0, 0 }, 100, 1, { 0, 0, 0 }, 29, 33 },
	{ A5Q1Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 31, 35 },
	{ A5Q2Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 32, 36 },
	{ A5Q3Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 33, 37 },
	{ A5Q4Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 34, 38 },
	{ A5Q5Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 35, 39 },
	{ A5Q6Init,         4, { 0, 0, 0 }, 0, 0, { 0, 0, 0 }, 36, 40 },
};
static int sgnQuestInit = 36;
static QUESTINTROROW sgQuestIntro[4] =
{
	{ QuestsIntroInit,  0, { 0, 0, 0 } },
	{ A1Q6IntroInit,    1, { 0, 0, 0 } },
	{ A2Q8IntroInit,    2, { 0, 0, 0 } },
	{ A5Q0Init,         4, { 0, 0, 0 } },
};
static int sgnQuestIntro = 4;
static int sgnQuestNpcsAct2[6] = { 148, 154, 150, 147, 155, 265 };
static int sgnQuestNpcsAct3[11] =
	{ 175, 176, 177, 178, 202, 200, 210, 201, 198, 199, 244 };
static int sgnQuestNpcsAct4[7] = { 245, 252, 253, 254, 255, 264, 297 };
static int sgnQuestNpcsAct5[7] = { 520, 521, 511, 512, 513, 514, 515 };
static DWORD sgdwQuestDebug;

#line 3048
void __fastcall QuestsDropItem(QUEST *pQuest  , QUESTPARAM *pqParam , int nTreasureClass)
{
}

void __fastcall QuestsFreeUnitLinks(GAME *ptGame  , QUESTLINK *pHead)
{
	QUESTLINK *pNext;

	while (pHead)
	{
		pNext = pHead->pNext;
#line 69
		D2FREEPOOL(ptGame->pMemPool, pHead);
		pHead = pNext;
	}
}

static __inline BOOL QuestsLinkUnit(GAME *ptGame, UNIT *hUnit  , QUEST *pQuest)
{
	QUESTLINK *pHead;

	pHead = hUnit->field_94;
#line 81
	D2ASSERT(hUnit);
	for (; pHead && pHead->pQuest; pHead = pHead->pNext)
	{
		if (pHead->pQuest == pQuest)
			return FALSE;
	}
#line 93
	pHead = (QUESTLINK *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUESTLINK));
	pHead->pQuest = pQuest;
	pHead->pNext = hUnit->field_94;
	hUnit->field_94 = pHead;
	return TRUE;
}

QUEST * __fastcall QuestsFind(GAME *ptGame  , int nId  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest; int nUnitsUnused = nId + nId + nId + nId + nId;

	pQuestHead = ptGame->pQuestHead;
#line 108
	D2ASSERT(nId >= 0);
	if (!pQuestHead)
		return NULL;
	for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
	{
		if (pQuest->Id == nId)
			return pQuest;
	}
	return NULL;
}

void __fastcall QuestsAttachLevelQuest(GAME *ptGame  , UNIT *hUnit , GAMEROOM *hRoom, BOOL fAttach)
{
	int nLevelId;
	MISSLEVELDATA *ptLevel;
	BYTE bQuest;

	nLevelId = (int)DungeonRoomGetLevelId(hRoom);
	if (!nLevelId)
		return;
	ptLevel = (MISSLEVELDATA *)LvlTblsGetLevelData(nLevelId);
	bQuest = ptLevel->Quest;
	if (!bQuest)
		return;
	if (fAttach)
	{
		if (!QuestsAttachUnit(ptGame, hUnit, ptLevel->Quest) && sgdwQuestDebug)
			PlrMsgSendChatAll(ptGame, "Error attaching to unit", 4);
	}
	else
	{
		if (QuestsAttachUnit(ptGame, hUnit, ptLevel->Quest) == TRUE && sgdwQuestDebug)
			PlrMsgSendChatAll(ptGame, "Error attaching to unit", 4);
	}
}

BOOL __fastcall QuestsAttachUnit(GAME *ptGame  , UNIT *hUnit , int nQuest  )
{
	QUEST *pQuest;
	DWORD dwType;

#line 212
	D2ASSERT(nQuest >= 0);
	pQuest = QuestsFind(ptGame, nQuest);
	if (pQuest)
	{
		dwType = hUnit->eType;
		if (nQuest == 4)
		{
			if (dwType == 2 && hUnit->dwClassId == 61)
				A1Q4UnitAttached(ptGame, pQuest, hUnit);
		}
		else if (nQuest == 8)
		{
			void __fastcall A2Q5UnitAttached(GAME *ptGame, QUEST *pQuest, UNIT *hUnit);   /* FIT: names A2Q5UnitAttached, the right function is A2Q1UnitAttached */

			if (dwType == UNIT_MONSTER && hUnit->dwClassId == 229)
				A2Q5UnitAttached(ptGame, pQuest, hUnit);   /* FIT: names A2Q5UnitAttached, the right function is A2Q1UnitAttached */
		}
		else if (nQuest == 12)
		{
			void __fastcall A2Q5UnitAttached(GAME *ptGame, QUEST *pQuest, UNIT *hUnit);

			if (dwType == UNIT_MONSTER && hUnit->dwClassId == 250)
				A2Q5UnitAttached(ptGame, pQuest, hUnit);
		}
		return QuestsLinkUnit(ptGame, hUnit, pQuest);
	}
	ErrorManagerLog("Invalid questinfo for item\n");
	return FALSE;
}

void __fastcall QuestsNpcTable(QUEST *pQuest  , void *pArg, int nNpcClass, int nIndex)
{
	const QUESTNPCTABLE *ptTable;
	const struct QUESTNPCENTRY *ptEntry;
	DWORD dwFlag;
	int i;

	ptTable = pQuest->ptNpcTables;
	for (i = 0; i < ptTable[nIndex].nCount; i++)
	{
		ptEntry = &ptTable[nIndex].tEntry[i];
		if (ptEntry->nNpcClass == nNpcClass)
		{
			dwFlag = ptEntry->dwFlag;
			if (dwFlag == 1)
				dwFlag = 0;
			TextListInsert((TEXTNODE *)pArg, ptEntry->wArg, dwFlag);
		}
	}
}

void __fastcall QuestsInit(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pList;
	DWORD dwSeed;
	int Index;
	DWORD i;
	int nId;
	BYTE bAct;

	pList = NULL;
	pQuest = NULL;
	for (Index = 0; Index < sgnQuestInit; Index++)
	{
#line 389
		pQuest = (QUEST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUEST));
		bAct = sgQuestInit[Index].bAct;
		nId = sgQuestInit[Index].nQuestId;
		for (i = 0; i < sizeof(QUEST) / sizeof(DWORD); i++)
			((DWORD *)pQuest)[i] = 0;
		pQuest->Id = nId;
		pQuest->ptGame = ptGame;
		pQuest->bCallbacksEnabled = 0;
		pQuest->bStatus = 0;
		pQuest->bActive = 1;
		pQuest->bAct = bAct;
		pQuest->tPlayers.wCount = 0;
		pQuest->pNext = pList;
		pList = pQuest;
		if (sgQuestInit[Index].pQuestInit)
		{
#line 395
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgQuestInit[Index].pQuestInit), "sgQuestInit[Index].pQuestInit");
			sgQuestInit[Index].pQuestInit(pQuest);
		}
	}
	for (Index = 0; Index < sgnQuestIntro; Index++)
	{
#line 401
		pQuest = (QUEST *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUEST));
		for (i = 0; i < sizeof(QUEST) / sizeof(DWORD); i++)
			((DWORD *)pQuest)[i] = 0;
		pQuest->Id = Index + 37;
		pQuest->ptGame = ptGame;
		pQuest->bCallbacksEnabled = 1;
		pQuest->bStatus = 0;
		pQuest->bActive = 0;
		pQuest->bAct = sgQuestIntro[Index].bAct;
		pQuest->pNext = pList;
		pList = pQuest;
		if (sgQuestIntro[Index].pQuestInit)
		{
#line 413
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgQuestIntro[Index].pQuestInit), "sgQuestIntro[Index].pQuestInit");
			sgQuestIntro[Index].pQuestInit(pQuest);
		}
	}
#line 418
	pQuestHead = (QUESTHEAD *)D2ALLOCPOOL(ptGame->pMemPool, sizeof(QUESTHEAD));
	pQuestHead->pQuestList = pQuest;
	pQuestHead->bPickedSet = FALSE;
	pQuestHead->pTimers = NULL;
	pQuestHead->dwTick = 0;
	SeedInit(&pQuestHead->tSeed);
	dwSeed = SeedInvent(0);
	SeedSet(&pQuestHead->tSeed, dwSeed);
	pQuestHead->bExecuting = FALSE;
	pQuestHead->pQuestRecord = (QUESTBITARRAY *)QuestRecordNew(ptGame->pMemPool);
	ptGame->pQuestHead = pQuestHead;
}

void __fastcall QuestsFree(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pNext;
	QUESTTIMER *pTimer;
	QUESTTIMER *pTimerNext;

	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead)
		return;
	pQuest = pQuestHead->pQuestList;
	while (pQuest)
	{
		pNext = pQuest->pNext;
		if (pQuest->pQuestRecord)
		{
#line 463
			D2FREEPOOL(ptGame->pMemPool, pQuest->pQuestRecord);
		}
#line 465
		D2FREEPOOL(ptGame->pMemPool, pQuest);
		pQuest = pNext;
	}
	pTimer = pQuestHead->pTimers;
	while (pTimer)
	{
		pTimerNext = pTimer->pNext;
#line 472
		D2FREEPOOL(ptGame->pMemPool, pTimer);
		pTimer = pTimerNext;
	}
	QuestRecordFree(ptGame->pMemPool, pQuestHead->pQuestRecord);
#line 476
	D2FREEPOOL(ptGame->pMemPool, pQuestHead);
}

D2SEED * __fastcall QuestsGetSeed(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
	if (pQuestHead)
		return &pQuestHead->tSeed;
#line 491
	D2ASSERT(pQuestHead != NULL);
	return &pQuestHead->tSeed;
}

void __fastcall QuestsUnitKilled(GAME *ptGame  , UNIT *hUnit , UNIT *hKiller)
{
	QUESTPARAM tParam;
	struct MONSTERUNIQUE *ptUnique;
	CLIENT *ptClient;
	DWORD dwOwnerId;
	DWORD dwOwnerType;
	BYTE fForce;

	if (!hUnit->field_94)
		return;
	if (ptGame->bGameType == 3 && !hKiller)
	{
		ptClient = ClientsGetFirst(ptGame);
		if (ptClient)
			hKiller = ClientGetPlayerUnit(ptClient, FALSE);
	}
	tParam.ptGame = ptGame;
	tParam.eCallback = 8;
	tParam.hEventUnit = hUnit;
	if (hKiller && hKiller->eType == UNIT_PLAYER)
		tParam.hPlayer = hKiller;
	else
	{
		tParam.hPlayer = NULL;
		if (hKiller && hKiller->eType == UNIT_MONSTER)
		{
			AiGetOwnerId(hKiller, &dwOwnerId, &dwOwnerType);
			if (dwOwnerType == UNIT_PLAYER)
				tParam.hPlayer = SUnitFind(ptGame, UNIT_PLAYER, dwOwnerId);
		}
	}
	fForce = FALSE;
	ptUnique = ((MONSTERDATA *)hUnit->uTypeData)->ptUnique;
	if (MonsterUniqueIsSuperUnique(ptUnique))
	{
		switch (MonsterUniqueGetId(ptUnique))
		{
		case 65495:
		case 65496:
		case 65498:
		case 65505:
		case 65506:
		case 65507:
		case 65508:
		case 65511:
		case 65512:
		case 65513:
		case 65514:
		case 65529:
			fForce = TRUE;
			break;
		}
	}
	switch (hUnit->dwClassId)
	{
	case 242:
	case 243:
	case 391:
	case 544:
		fForce = TRUE;
		break;
	}
	QuestsUnitCallback(&tParam, fForce);
}

void __fastcall QuestsUnitCallback(QUESTPARAM *pqParam  , BYTE fForce)
{
	UNIT *hUnit = pqParam->hEventUnit;

	for (QUESTLINK *pHead = hUnit->field_94; pHead; pHead = pHead->pNext)
	{
		if (pHead->pQuest->pCallback[pqParam->eCallback])
		{
			if (pHead->pQuest->bCallbacksEnabled == 1 || fForce)
			{
#line 558
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)pHead->pQuest->pCallback[pqParam->eCallback]), "pHead->pQuest->pCallback[pqParam->eCallback]");
				pHead->pQuest->pCallback[pqParam->eCallback](pHead->pQuest, pqParam);
			}
		}
	}
}

void __fastcall QuestsLevelChange(GAME *ptGame  , DWORD dwLevelOld, DWORD dwLevelNew, UNIT *hUnit  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.eCallback = 3;
	tParam.field_18 = dwLevelNew;
	tParam.field_14 = dwLevelOld;
	tParam.hPlayer = hUnit;
	QuestsCallback(&tParam, TRUE, FALSE);
}

void __fastcall QuestsCallback(QUESTPARAM *pqParam  , BYTE fForce, BYTE fSameAct)
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	BYTE bAct;

	if (!pqParam->ptGame->pQuestHead)
		return;
	pQuest = pqParam->ptGame->pQuestHead->pQuestList;
	bAct = 255;
	if (fSameAct == TRUE)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(pqParam->hPlayer);
		if (hRoom)
			bAct = DrlgGetActNum(DungeonRoomGetLevelId(hRoom));
	}
	for (; pQuest; pQuest = pQuest->pNext)
	{
		if (pQuest->pCallback[pqParam->eCallback] && (fForce || pQuest->bCallbacksEnabled == 1) && (bAct == 255 || bAct == pQuest->bAct))
		{
#line 534
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pCallback[pqParam->eCallback]), "pQuest->pCallback[pqParam->eCallback]");
			pQuest->pCallback[pqParam->eCallback](pQuest, pqParam);
		}
	}
}

void __fastcall QuestsPlayerDropped(GAME *ptGame  , UNIT *hUnit )
{
	INVENTORY *pInventory;
	QUESTPARAM tParam;
	QUEST *pQuestInfo;
	ITEMSTXT *ptItemStats;
	UNIT *hItem;
	INVLISTNODE *pNode;
	INVLISTNODE *pNext;

	tParam.hPlayer = hUnit;
	tParam.ptGame = ptGame;
	tParam.eCallback = QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM;
	pInventory = hUnit->ptInventory;
	pNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(pInventory);
	if (pNode)
	do
	{
		pNext = (INVLISTNODE *)INVENTORYNodeGetNext(pNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA(pNode);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats->quest)
		{
			pQuestInfo = QuestsFind(ptGame, ptItemStats->quest - 1);
			tParam.hEventUnit = hItem;
			if (pQuestInfo && pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM])
			{
#line 717
				D2ASSERTMSG( !IsBadCodePtr((FARPROC)pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM]), "pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM]");
				pQuestInfo->pCallback[QUESTCALLBACK_PLAYERDROPPEDWITHQUESTITEM](pQuestInfo, &tParam);
			}
		}
		pNode = pNext;
	} while (pNode);
	tParam.eCallback = 10;
	QuestsCallback(&tParam, TRUE, FALSE);
}

void __fastcall QuestsNpcMessage(CLIENT *ptClient  , UNIT *hUnit , UNIT *hNpc, DWORD dwMessage)
{
	QUESTPARAM tParam;

	tParam.ptGame = ClientGetGame(ptClient);
	tParam.eCallback = 0;
	tParam.hEventUnit = hNpc;
	tParam.field_14 = dwMessage;
	tParam.hPlayer = hUnit;
	QuestsCallback(&tParam, TRUE, TRUE);
}

void __fastcall QuestsNpcActivate(GAME *ptGame  , UNIT *hUnit , UNIT *hNpc)
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.hEventUnit = hNpc;
	tParam.eCallback = 2;
	QuestsCallback(&tParam, TRUE, TRUE);
}

void __fastcall QuestsItemAcquired(GAME *ptGame  , UNIT *hUnit , UNIT *hItem  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.eCallback = 4;
	tParam.hEventUnit = hItem;
	QuestsUnitCallback(&tParam, FALSE);
}

void __fastcall QuestsItemDropped(GAME *ptGame  , UNIT *hUnit , UNIT *hItem  )
{
	QUESTPARAM tParam;

	tParam.ptGame = ptGame;
	tParam.hPlayer = hUnit;
	tParam.eCallback = 5;
	tParam.hEventUnit = hItem;
	QuestsUnitCallback(&tParam, FALSE);
}

void __fastcall QuestsUpdateTimers(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;
	QUESTTIMER *pTimer;
	QUESTTIMER *pPrev;
	QUESTTIMER *pNext;

	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead)
		return;
	if (++pQuestHead->dwTick == 0xFFFFFFFF)
	{
		for (pTimer = pQuestHead->pTimers; pTimer; pTimer = pTimer->pNext)
			pTimer->dwDue = 0xFFFFFFFF - pTimer->dwDue;
	}
	pQuestHead->bExecuting = TRUE;
	pPrev = NULL;
	for (pTimer = pQuestHead->pTimers; pTimer; pTimer = pNext)
	{
		pNext = pTimer->pNext;
		if (pTimer->dwDue < pQuestHead->dwTick)
		{
#line 989
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pTimer->pCallback), "pTimer->pCallback");
			if (pTimer->pCallback(ptGame, pTimer->pQuest) == 1)
			{
				if (!pPrev)
				{
					pQuestHead->pTimers = pTimer->pNext;
#line 996
					D2FREEPOOL(ptGame->pMemPool, pTimer);
					pTimer = NULL;
				}
				else
				{
					pPrev->pNext = pTimer->pNext;
#line 1003
					D2FREEPOOL(ptGame->pMemPool, pTimer);
					pTimer = pPrev;
				}
			}
			else
				pTimer->dwDue = pTimer->dwInterval + pQuestHead->dwTick;
		}
		pPrev = pTimer;
	}
	pQuestHead->bExecuting = FALSE;
}

void __fastcall QuestsAddTimer(QUEST *pQuest  , PFNQUESTTIMER pfnTimer, DWORD dwInterval)
{
	QUESTHEAD *pQuestHead;
	QUESTTIMER *pTimer;
	QUESTTIMER *pNext;

	pQuestHead = pQuest->ptGame->pQuestHead;
	if (!pQuestHead)
		return;
#line 1028
	D2ASSERT(!pQuestHead->bExecuting);
	pNext = pQuestHead->pTimers;
#line 1031
	pTimer = (QUESTTIMER *)D2ALLOCPOOL(pQuest->ptGame->pMemPool, sizeof(QUESTTIMER));
	pTimer->pNext = pNext;
	pTimer->pQuest = pQuest;
	pTimer->pCallback = pfnTimer;
	pTimer->dwDue = pQuestHead->dwTick + dwInterval;
	pTimer->dwInterval = dwInterval;
	pQuestHead->pTimers = pTimer;
}

void __fastcall QuestsGetStatus(QUEST *pQuest, BYTE *pbStatus, QUESTBITARRAY *pRecord)
{
	DWORD dwBit14;

	dwBit14 = StepTestGridBit(pRecord, pQuest->eFilter, 14);
	if (pQuest->bState >= pQuest->bDoneStateMin)
	{
		if (StepTestGridBit((QUESTBITARRAY *)pRecord, pQuest->eFilter, 13) == 1)
		{
#line 1090
			D2ASSERT(pQuest->eFilter < MAX_QUEST_STATUS);
			*pbStatus = pQuest->bStatus;
			return;
		}
		if (pQuest->Id == 4 && dwBit14)
		{
			if (pQuest->bState == 6)
				*pbStatus = 12;
			else
				*pbStatus = pQuest->bStatus;
			return;
		}
		if (pQuest->Id == 10)
		{
			if (pQuest->bStatus == 4)
				*pbStatus = 4;
			else
				*pbStatus = 12;
			return;
		}
		goto set12;
	}
	if (dwBit14)
	{
set12:
		*pbStatus = 12;
		return;
	}
	if (pQuest->Id == 4 && pQuest->bStatus == 6 && !StepTestGridBit((QUESTBITARRAY *)pRecord, pQuest->eFilter, 13))
	{
		*pbStatus = 12;
		return;
	}
	*pbStatus = pQuest->bStatus;
}

void __fastcall QuestsSendAllStatus(GAME *ptGame  , UNIT *hPlayer )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;
	QUESTSTATUSMSG tStatus;
	QUESTINFOMSG tInfo;
	BYTE fSend;
	BYTE bStatus;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	SCmdSendQuests(SUnitGetClient(hPlayer), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
	ptClient = SUnitGetClient(hPlayer);
	tStatus.bCmd = 82;
	memset(tStatus.abStatus, 0, sizeof(tStatus.abStatus));
	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead)
		return;
	pQuest = pQuestHead->pQuestList;
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (pQuest)
	{
		while (1)
		{
#line 1184
			D2ASSERT(pQuest->Id < MAX_QUEST_STATUS);
			if (pQuest->bStatus)
			{
				if (!pQuest->pStatusFilter)
					QuestsGetStatus(pQuest, &tStatus.abStatus[pQuest->eFilter], pRecord);
				else
				{
#line 1208
					D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pStatusFilter), "pQuest->pStatusFilter");
					if (pQuest->pStatusFilter(pQuest, hPlayer, pQuestHead->pQuestRecord, pRecord, &bStatus) == 1)
						tStatus.abStatus[pQuest->eFilter] = bStatus;
				}
			}
			pQuest = pQuest->pNext;
			if (!pQuest)
				break;
		}
	}
	memset(&tInfo, 0, sizeof(tInfo));
	fSend = FALSE;
	if (tStatus.abStatus[1])
	{
		pQuest = QuestsFind(ptGame, 1);
		if (pQuest)
		{
			fSend = TRUE;
			tInfo.field_03 = (WORD)A1Q1GetRemaining(pQuest);
		}
	}
	if (tStatus.abStatus[36])
	{
		pQuest = QuestsFind(ptGame, 32);
		if (pQuest)
		{
			fSend = TRUE;
			tInfo.field_07 = (WORD)A5Q2GetPrisonersLeft(pQuest);
		}
	}
	if ((StepTestGridBit(pRecord, 12, 0) || StepTestGridBit(pRecord, 12, 13)) && ptGame->ptAct[1])
	{
		tInfo.field_05 = (WORD)((DWORD)DungeonActGetDrawnLevel(ptGame->ptAct[1]) - 66);
		fSend = TRUE;
	}
	if (fSend)
	{
		tInfo.bCmd = 80;
		tInfo.field_01 = 1;
		SCmdSendQuestCommand(ptClient, (const struct SCMDCOPY15 *)&tInfo);
	}
	SCmdSendQuestLog(ptClient, &tStatus);
}

void __fastcall QuestsDebugMessage(GAME *ptGame  , const char *szText, const char *szFile, int nLine)
{
	if (sgdwQuestDebug)
		PlrMsgSendChatAll(ptGame, szText, 4);
}

static __inline void __fastcall QuestsRemoveHeldItem(GAME *ptGame, UNIT *hUnit, INVENTORY *ptInventory, UNIT *hItem)
{
	CLIENT *ptClient;
	DWORD dwFlags;

	ptClient = SUnitGetClient(hUnit);
	dwFlags = 0;
	ITEMSSetOrClearFlags(&dwFlags, 32, 1);
	switch (hItem->dwMode)
	{
	case 0:
		ITEMSDataSetPreviousPage(hItem, ITEMSDataGetPage(hItem));
		SCmdSendItemFromGrid(ptClient, hUnit, hItem, dwFlags);
		ITEMSModeRemoveGridItem(ptGame, hUnit, hItem, FALSE);
		break;
	case 1:
	{
		int nResult;
		DWORD dwSlot;

		dwSlot = INVENTORYFindSlotIndex(ptInventory, hItem);
		ITEMSModeUnequipToCursor(ptGame, hUnit, dwSlot, TRUE, &nResult);
		break;
	}
	case 4:
		ITEMSModeFreeCursorItem(ptGame, hUnit, hItem);
		INVENTORYSetCursorItem(ptInventory, 0);
		break;
	}
}

void __fastcall QuestsRemoveItem(GAME *ptGame  , UNIT *hUnit , DWORD dwType)
{
	UNIT *hItem;
	INVENTORY *ptInventory;

	hItem = ITEMSFindByType(hUnit, dwType);
	if (hItem)
	{
		ptInventory = hUnit->ptInventory;
		QuestsRemoveHeldItem(ptGame, hUnit, ptInventory, hItem);
	}
	else
		return;
}

void __fastcall QuestsSendStatus(GAME *ptGame  , UNIT *hPlayer , BYTE bQuest)
{
	QUEST *pQuestInfo;
	CLIENT *ptClient;
	GAMEROOM *hRoom;
	QUESTBITARRAY *pRecord;
	int nLevelId;

	pQuestInfo = QuestsFind(ptGame, bQuest);
	if (!pQuestInfo)
		return;
	ptClient = SUnitGetClient(hPlayer);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hPlayer);
	if (!hRoom)
		return;
	nLevelId = (int)DungeonRoomGetLevelId(hRoom);
	if (!nLevelId)
		return;
	if (pQuestInfo->bAct != DrlgGetActNum(nLevelId))
		return;
	{ QUESTSTATEMSG tMsg;
		tMsg.bCmd = 93;
		tMsg.field_02 = pQuestInfo->bStatusFlags;
		tMsg.bQuest = bQuest;
		tMsg.field_03 = 0;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (!pQuestInfo->pStatusFilter)
			QuestsGetStatus(pQuestInfo, &tMsg.field_03, pRecord);
		else
		{ BYTE bStatus;
			bStatus = 0;
#line 1409
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pStatusFilter), "pQuestInfo->pStatusFilter");
			if (pQuestInfo->pStatusFilter(pQuestInfo, hPlayer, ptGame->pQuestHead->pQuestRecord, pRecord, &bStatus) == 1)
				tMsg.field_03 = bStatus;
		}
		if (pQuestInfo->eFilter == 1)
			tMsg.field_04 = (BYTE)A1Q1GetRemaining(pQuestInfo);
		else if (pQuestInfo->eFilter == 36)
			tMsg.field_04 = (BYTE)A5Q2GetPrisonersLeft(pQuestInfo);
		SCmdSendQuestStatus(ptClient, &tMsg);
	}
}

void __fastcall QuestsSetStatus(QUEST *pQuest  , DWORD bStatus, void *pArg, PFNSUNITITERATE pfnIterate  , BYTE fIterate)
{
	pQuest->bStatus = bStatus;
	if (fIterate == 1)
	{
		if (pfnIterate)
			SUnitIterate(pQuest->ptGame, UNIT_PLAYER, pArg, pfnIterate);
		else
		{
#line 1444
			D2ASSERT(pfnIterate != NULL);
		}
	}
}

void __fastcall QuestsSetState(QUEST *pQuest  , int nState, const char *szFile, int nLine)
{
	char szText[128];

	pQuest->bState = (BYTE)nState;
	wsprintfA(szText, "changing state to %d\n", nState);
	if (sgdwQuestDebug)
		PlrMsgSendChatAll(pQuest->ptGame, szText, 4);
}

void __fastcall QuestsMonsterMessage(GAME *ptGame  , UNIT *hUnit , DWORD dwMonsterId, WORD wMessage)
{
	QUESTPARAM tParam;
	UNIT *hMonster;

	tParam.ptGame = ptGame;
	tParam.eCallback = 11;
	tParam.hPlayer = hUnit;
	tParam.field_14 = 0;
	if (dwMonsterId == 0xFFFFFFFF)
		tParam.hEventUnit = NULL;
	else
	{
		hMonster = SUnitFind(ptGame, UNIT_MONSTER, dwMonsterId);
		tParam.hEventUnit = hMonster;
		if (hMonster)
			tParam.field_14 = hMonster->dwClassId;
	}
	tParam.field_18 = wMessage;
	QuestsCallback(&tParam, TRUE, TRUE);
}

static __inline void QuestsResetQuest(GAME *ptGame, int nId)
{
	QUEST *pQuestInfo;

	pQuestInfo = QuestsFind(ptGame, nId);
#line 1503
	D2ASSERT(pQuestInfo != NULL);
	pQuestInfo->bActive = 0;
	pQuestInfo->bCallbacksEnabled = 0;
	pQuestInfo->bStatus = 0;
}

void __fastcall QuestsPlayerStarted(GAME *ptGame  , UNIT *hUnit , BOOL fNoReset)
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	QUEST *pQuestInfo;
	QUESTLISTMSG tList;

	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;
	int anActs[NUM_ACTS];
	int Index;

	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead->bPickedSet)
	{
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
		memset(anActs, 0, sizeof(anActs));
		pQuestHead->bPickedSet = TRUE;
		if (!fNoReset)
		{
			if (sgbQuestGate)
			{
				for (Index = 0; Index < sgnQuestInit; Index++)
				{
					QUESTINITROW *pInit = &sgQuestInit[Index];
					if (pInit->bAct < NUM_ACTS)
					{
						if (pInit->bNoReset)
							continue;
						if (!StepTestGridBit(pRecord, pInit->nRecordWord, 0) && !StepTestGridBit(pRecord, pInit->nRecordWord, 15))
							continue;
						QuestsResetQuest(ptGame, pInit->nQuestId);
						anActs[pInit->bAct]++;
						QuestRecordSetBit(pQuestHead->pQuestRecord, pInit->nRecordWord, 15);
						continue;
					}
#line 1571
					D2ASSERT(sgQuestInit[Index].bAct < NUM_ACTS);
				}
			}
			for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
			{
				QUESTPARAM tParam;

				if (!pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME])
					continue;
#line 1580
				D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME]), "pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME]");
				tParam.ptGame = ptGame;
				tParam.hPlayer = hUnit;
				tParam.eCallback = QUESTCALLBACK_PLAYERSTARTEDGAME;
				pQuest->pCallback[QUESTCALLBACK_PLAYERSTARTEDGAME](pQuest, &tParam);
			}
		}
		pQuestInfo = QuestsFind(ptGame, 1);
#line 1593
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 8);
#line 1596
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 18);
#line 1599
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 22);
#line 1602
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
		pQuestInfo = QuestsFind(ptGame, 31);
#line 1606
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pSequence), "pQuestInfo->pSequence");
		pQuestInfo->pSequence(pQuestInfo);
	}
	else
	{
		for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
		{
			QUESTPARAM tParam;

			if (!pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME])
				continue;
#line 1618
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME]), "pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME]");
			tParam.hPlayer = hUnit;
			tParam.ptGame = ptGame;
			tParam.eCallback = QUESTCALLBACK_PLAYERJOINEDGAME;
			pQuest->pCallback[QUESTCALLBACK_PLAYERJOINEDGAME](pQuest, &tParam);
		}
	}
	tList.bCmd = S2C_QUEST_BLOCK;
	for (Index = 0; Index < sgnQuestInit; Index++)
	{
		pQuestInfo = QuestsFind(ptGame, sgQuestInit[Index].nQuestId);
#line 1640
		D2ASSERT(pQuestInfo != NULL);
		tList.abQuests[Index] = pQuestInfo->bActive;
	}
	ptClient = SUnitGetClient(hUnit);
	SCmdSendQuestList(ptClient, &tList);
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	SCmdSendQuests(SUnitGetClient(hUnit), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
	QuestsSendRecord(ptGame, ptClient);
	pQuestInfo = QuestsFind(ptGame, 1);
	if (!pQuestInfo)
		return;
	if (A1Q1IsDone(pQuestInfo))
	{ QUESTFLAGMSG tFlag;
		tFlag.bCmd = 137;
		tFlag.bValue = 0;
		SCmdSendQuestTrigger(ptClient, &tFlag);
	}
}

DWORD __stdcall QuestsGetPickedSet(GAME *ptGame  )
{
	QUESTHEAD *pQuestHead;

#line 1944
	D2ASSERT(ptGame != NULL);
	pQuestHead = ptGame->pQuestHead;
	if (!pQuestHead)
		return 0;
	return pQuestHead->bPickedSet;
}

BOOL __stdcall QuestsTestQuest(GAME *ptGame  , int nQuest  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;

#line 1960
	D2ASSERT(ptGame != NULL);
	pQuestHead = ptGame->pQuestHead;
#line 1962
	D2ASSERT(pQuestHead->bPickedSet);
	for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
	{
		if (pQuest->Id == nQuest)
			return pQuest->bActive == 1;
	}
	return TRUE;
}

void __fastcall QuestsSendRecord(GAME *ptGame  , CLIENT *ptClient )
{
	QUESTHEAD *pQuestHead;
	QUESTRECORDMSG tMsg;

	pQuestHead = ptGame->pQuestHead;
#line 1986
	D2ASSERT(pQuestHead->bPickedSet);
	tMsg.bCmd = S2C_NPCMENU_BLOB;
	QuestRecordCopyOut(pQuestHead->pQuestRecord, tMsg.abRecord, 96, 0);
	SCmdSendQuestRecord(ptClient, &tMsg);
}

BOOL __fastcall QuestsNpcActive(GAME *ptGame  , UNIT *hPlayer , UNIT *hNPC  )
{
	QUESTHEAD *pQuestHead;
	QUEST *pQuest;
	MONSTATSTXT *ptMonsterStats;
	QUESTBITARRAY *pRecord;
	int nNpcClass;
	BYTE bAct;

#line 2001
	D2ASSERT(UnitGetType(hPlayer) == (WORD)UNIT_PLAYER);
#line 2002
	D2ASSERT(UnitGetType(hNPC) == (WORD)UNIT_MONSTER);
	nNpcClass = hNPC->dwClassId;
	ptMonsterStats = (MONSTATSTXT *)MonsterTblsGetStats(nNpcClass);
#line 2007
	D2ASSERT(ptMonsterStats->bInteract != FALSE);
	pQuestHead = ptGame->pQuestHead;
#line 2011
	D2ASSERT(pQuestHead->bPickedSet);
	bAct = ClientGetAct(SUnitGetClient(hPlayer));
	for (pQuest = pQuestHead->pQuestList; pQuest; pQuest = pQuest->pNext)
	{
		if (bAct != pQuest->bAct)
			continue;
		if (pQuest->pActiveFilter)
		{
#line 2025
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuest->pActiveFilter), "pQuest->pActiveFilter");
			pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
			if (pQuest->pActiveFilter(pQuest, nNpcClass, hPlayer, pRecord, (DWORD)hNPC) == 1)
			{
				QUESTNPCMSG tMsg;

				tMsg.bCmd = S2C_UNIT_PING;
				tMsg.field_01 = 1;
				tMsg.dwUnitId = hNPC->dwId;
				SCmdSendNpcActive(SUnitGetClient(hPlayer), (const struct SCMDCOPY6 *)&tMsg);
				return TRUE;
			}
		}
		else
		{
#line 2039
			D2ASSERT(pQuest->pActiveFilter != NULL);
		}
	}
	return FALSE;
}

void __fastcall QuestsSetRecordBit(GAME *ptGame  , int nQuest, int nBit)
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
#line 2052
	D2ASSERT(pQuestHead->bPickedSet);
	QuestRecordSetBit(pQuestHead->pQuestRecord, nQuest, nBit);
}

DWORD __fastcall QuestsGetRecordBit(GAME *ptGame  , int nQuest, int nBit)
{
	QUESTHEAD *pQuestHead;

	pQuestHead = ptGame->pQuestHead;
#line 2064
	D2ASSERT(pQuestHead->bPickedSet);
	return StepTestGridBit(pQuestHead->pQuestRecord, nQuest, nBit);
}

void __fastcall QuestsObjectSpawned(GAME *ptGame  , GAMEROOM *hRoom, int nX, int nY, int nClass)
{
	if (nClass == 331)
	{
		void __fastcall A2Q4ObjectSpawned(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY);

		A2Q4ObjectSpawned(ptGame, hRoom, nX, nY);
		return;
	}
	if (nClass == 201)
	{
		void __fastcall A2Q4ObjectSpawned(GAME *ptGame, GAMEROOM *hRoom, int nX, int nY);

		A2Q4ObjectSpawned(ptGame, hRoom, nX, nY);
	}
}

void __fastcall QuestsUseItem(GAME *ptGame  , UNIT *hUnit  , DWORD dwItemId)
{
	UNIT *hItem;
	ITEMSTXT *ptItemStats;

	hItem = SUnitFind(ptGame, 4, dwItemId);
	if (!hItem)
		return;
	if (!ITEMSIsInInventory(hUnit, hItem, NULL))
		return;
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptItemStats)
		return;
	if (ptItemStats->code == QUEST_CODE_BKD)
		A1Q4SendOrder(ptGame, hUnit);
	else if (ptItemStats->code == QUEST_CODE_TRS)
		A2Q6SendLevel(ptGame, hUnit);
}

void __fastcall QuestsInitJerhynMonster(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest)
		A2Q4ObjInitMonster(pQuest, ptInit);
}

void __fastcall QuestsInitJerhynNpc(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 11);
	if (pQuest)
		A2Q4ObjInitNpc(pQuest, ptInit);
}

void __fastcall QuestsInitTaintedSunAltar(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 10);
	if (pQuest)
	{
		A2Q3ObjInit(pQuest, ptInit);
		return;
	}
	if (ptInit->hObject->dwMode != 2)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall QuestsInitMalus(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 3);
	if (pQuest)
	{
		A1Q3ObjInit(pQuest, ptInit);
		return;
	}
	if (ptInit->hObject->dwMode != 2)
		UnitSetMode(ptInit->hObject, 2);
}

void __fastcall QuestsInitGibbet(OBJINIT *ptInit  )
{
	QUEST *pQuest;

	pQuest = QuestsFind(ptInit->ptGame, 4);
	if (pQuest)
	{
		A1Q4CairnObjInit(pQuest, ptInit);
		return;
	}
	if (ptInit->hObject->dwMode != 2)
		UnitSetMode(ptInit->hObject, 2);
}

void __cdecl QuestsClearGate(void)
{
	sgbQuestGate = 0;
}

void __fastcall QuestsObjectOperate(GAME *ptGame  , UNIT *hObject )
{
	QUEST *pQuest;
	GAMEROOM *hRoom;
	int nClass;
	int nLevelId;

	nClass = (int)hObject->dwClassId;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hObject);
	switch (nClass)
	{
	case 131:
		if (!hRoom)
			break;
		if (hObject->dwMode == 1)
			UnitSetMode(hObject, 2);
		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		switch (nLevelId)
		{
		case 76:
			MonsterSpawnNear(ptGame, hObject, 301, 1, -1, 0);
			break;
		case 108:
			A4Q3ObjectEvent(ptGame, hObject);
			break;
		}
		break;
	case 122:
		pQuest = QuestsFind(ptGame, 11);
		if (pQuest)
			A2Q4OperateObject(pQuest, hObject);
		break;
	case 26:
		A1Q4ObjectEvent(ptGame, hObject);
		break;
	case 189:
		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		if (!DrlgGetActNum(nLevelId))
		{
			pQuest = QuestsFind(ptGame, 4);
			if (pQuest)
				A1Q4OperateEvent(pQuest, hObject);
		}
		else if (nLevelId != 109 && nLevelId < 113)
		{
			pQuest = QuestsFind(ptGame, 32);
			if (pQuest)
				A5Q2PortalStep(pQuest, hObject);
		}
		else
		{
			pQuest = QuestsFind(ptGame, 33);
			if (pQuest)
				A5Q3PortalStep(pQuest, hObject);
		}
		break;
	case 341:
		pQuest = QuestsFind(ptGame, 20);
		if (pQuest)
			A3Q6ObjectOperated(pQuest, hObject);
		break;
	case 268:
		pQuest = QuestsFind(ptGame, 4);
		if (pQuest)
			A1Q4OperateDrop(pQuest, hObject);
		break;
	case 367:
		pQuest = QuestsFind(ptGame, 16);
		if (pQuest)
			A3Q2ObjectOperated(pQuest, hObject);
		break;
	case 376:
		pQuest = QuestsFind(ptGame, 24);
		if (pQuest)
			QuestsFXDropGems(pQuest, hObject);
		break;
	case 474:
	case 475:
	case 476:
		pQuest = QuestsFind(ptGame, 35);
		if (pQuest)
			A5Q5SpawnAncient(pQuest, hObject);
		break;
	case 459:
		A5Q4PortalEvent(ptGame, hObject);
		break;
	case 460:
		A5Q3MakeEntrance(ptGame, hObject);
		break;
	case 371:
		pQuest = QuestsFind(ptGame, 5);
		if (pQuest)
			A1Q5ObjectEvent(pQuest, hObject);
		break;
	}
}

void __fastcall QuestsInitLamTome(OBJINIT *ptInit  )
{
	QUEST *pQuestInfo;

	pQuestInfo = QuestsFind(ptInit->ptGame, 15);
	if (pQuestInfo)
	{
		A3Q1ObjectMode(pQuestInfo, ptInit);
		return;
	}
#line 2396
	D2ASSERT(pQuestInfo);
	A3Q1ObjectMode(pQuestInfo, ptInit);
}

void __fastcall QuestsOfferFigurineMonster(GAME *ptGame  , UNIT *hMonster)
{
	QUEST *pQuest;
	MONSTATSTXT *ptMonsterStats;

	if (DrlgGetActNum(DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hMonster))) != 2)
		return;
	pQuest = QuestsFind(ptGame, 18);
	if (!pQuest)
		return;
	if (pQuest->bActive != 1)
		return;
	if (hMonster->dwClassId == 407)
		return;
	ptMonsterStats = (MONSTATSTXT *)MonsterTblsGetStats(hMonster->dwClassId);
	if (ptMonsterStats->bFlying)
		return;
	A3Q4MonsterAct(pQuest, hMonster);
}

void __fastcall QuestsReleasePickedMonster(GAME *ptGame  , UNIT *hUnit  )
{
	QUESTLINK *pHead;
	QUEST *pQuest;

	pHead = hUnit->field_94;
	if (!pHead)
		return;
	if (DrlgGetActNum(DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit))) != 2)
		return;
	pQuest = pHead->pQuest;
	if (pQuest->eFilter != 20)
		return;
	if (pQuest->bCallbacksEnabled != 1)
		return;
	A3Q4UnitAct(pQuest, hUnit);
}

UNIT * __fastcall QuestsCreateItem(GAME *ptGame, UNIT *hUnit, DWORD dwCode, int nLevel, DWORD dwQuality, BOOL fDrop)
{
	UNIT *hItem;
	GAMEROOM *hRoom;
	GAMECOORD tCoord;
	DWORD dwClassId;
	int nUnitLevel;
	int nDurability;

	if (!ItemTblsFindItemByCode(dwCode, (int *)&dwClassId))
		return NULL;
	else
	{
		nUnitLevel = ITEMSGetUnitLevel(hUnit, LEVEL_ID_NONE);
		if (nLevel)
			nUnitLevel = nLevel;
		hItem = ITEMSCreate(hUnit, dwClassId, ptGame, 4, dwQuality, 0, 1, nUnitLevel, FALSE, 0, 0);
		if (hItem)
		{
			nDurability = StatsUnitCalcMaxDurability(hItem);
			if (nDurability > 0)
				StatsUnitSetValue(hItem, 72, nDurability);
			ITEMSDataSetPage(hItem, 0);
			if (ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, 0, 0, TRUE, TRUE, NULL))
			{
#line 2468
				if (!ITEMSDataTestFlagsDebug(hItem, 16, __LINE__, D2_THIS_FILE))
					ITEMSModeMarkHandItem(ptGame, hUnit, hItem);
				return hItem;
			}
			if (fDrop)
			{
				UnitGetPosition(hUnit, &tCoord);
				QuestsFindSpot((GAMEROOM *)UnitGetPathRoom(hUnit), &tCoord, 1, 15873, &hRoom);
				if (hRoom)
				{
					UnitSetMode(hItem, 3);
					UnitInitPosition(hItem, hRoom, tCoord.dwX, tCoord.dwY);
					UnitSetCollision(hItem, hRoom, tCoord.dwX, tCoord.dwY);
					AddUnitToRoom(hItem, (DUNGEONROOM *)hRoom);
					hItem->dwFlags0 |= 4098;
					UnitSetMode(hItem, 3);
					hItem->dwFlags0 |= 33554432;
					return hItem;
				}
				return hItem;
			}
			ITEMSFree(ptGame, hItem);
		}
		return NULL;
	}
}

static __inline BOOL QuestsListMetI(PLRINTRO *ptIntro, QUESTINTROMSG *ptMsg, const int *pnNpcs, int nCount)
{
	WORD *pwNpc;
	BOOL fAny;
	int i;

	fAny = FALSE;
	for (i = 0; i < (int)(sizeof(ptMsg->awNpcs) / (sizeof(DWORD))); i++)
		((DWORD *)ptMsg->awNpcs)[i] = 37683775;
	pwNpc = ptMsg->awNpcs;
	for (i = 0; i < nCount; i++)
	{
		if (PlrIntroTestIntroduced(ptIntro, pnNpcs[i]))
		{
			fAny = TRUE;
			*pwNpc++ = (WORD)pnNpcs[i];
		}
	}
	return fAny;
}

void __fastcall QuestsSendIntroduced(GAME *ptGame  , UNIT *hUnit , BYTE bAct)
{
	PLRINTRO *ptIntro;
	QUESTINTROMSG tMsg;
	BOOL fAny;

	ptIntro = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
	switch (bAct)
	{
	case 0:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct2, arrsize(sgnQuestNpcsAct2));
		break;
	case 1:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct3, arrsize(sgnQuestNpcsAct3));
		break;
	case 2:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct4, arrsize(sgnQuestNpcsAct4));
		break;
	case 4:
		fAny = QuestsListMetI(ptIntro, &tMsg, sgnQuestNpcsAct5, arrsize(sgnQuestNpcsAct5));
		break;
	default:
		return;
	}
	if (fAny)
	{
		tMsg.bCmd = 145;
		tMsg.bAct = bAct;
		SCmdSendNpcIntroduced(SUnitGetClient(hUnit), (const struct SCMDCOPY26 *)&tMsg);
	}
}

static __inline void QuestsSetIntroducedI(PLRINTRO *ptIntro, const int *pnNpcs, int nCount)
{
	int i;

	for (i = 0; i < nCount; i++)
		PlrIntroSetIntroduced(ptIntro, pnNpcs[i]);
}

void __fastcall QuestsChangedLevel(GAME *ptGame  , UNIT *hUnit , QUESTLEVELMSG *ptMsg, DWORD dwLevelNew, DWORD dwLevelOld)
{

	QUEST *pQuestInfo;
	PLRINFO *ptInfo;
	PLRINTRO *ptIntro;
	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	if (ptMsg->eType != 1)
		return;
	ptInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	switch (ptMsg->dwClassId)
	{
	case 210:
		if (!StepTestGridBit(pRecord, 15, 0))
		{
			if (!StepTestGridBit(pRecord, 10, 0))
			{
				QuestRecordSetBit(pRecord, 10, 0);
				QuestRecordSetBit(pRecord, 10, 13);
				QuestsRemoveItem(ptGame, hUnit, QUEST_CODE_SHAFT);
				QuestsRemoveItem(ptGame, hUnit, QUEST_CODE_AMULET);
				QuestsRemoveItem(ptGame, hUnit, QUEST_CODE_BOX);
			}
			QuestRecordSetBit(pRecord, 15, 0);
			QuestRecordSetBit(pRecord, 15, 13);
			ptIntro = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
			QuestsSetIntroducedI(ptIntro, sgnQuestNpcsAct3, arrsize(sgnQuestNpcsAct3));
			QuestsSendPlayerRecord(ptGame, hUnit);
			ptClient = SUnitGetClient(hUnit);
			if (ptInfo->bBusy != 1)
			{
				ptInfo->bBusy = 1;
				SCmdSendVideo(ptClient, 3);
			}
		}
		break;
	case 367:
		if (!StepTestGridBit(pRecord, 28, 0) && ptGame->fExpansion)
		{
			QuestRecordSetBit(pRecord, 28, 0);
			QuestRecordSetBit(pRecord, 28, 13);
			ptIntro = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
			QuestsSetIntroducedI(ptIntro, sgnQuestNpcsAct3, arrsize(sgnQuestNpcsAct3));
			QuestsSendPlayerRecord(ptGame, hUnit);
			ptClient = SUnitGetClient(hUnit);
			if (ptInfo->bBusy != 1)
			{
				QUESTSTATEMSG tMsg;

				ptInfo->bBusy = 1;
				tMsg.bCmd = 93;
				tMsg.bQuest = 23;
				tMsg.field_02 = 2;
				SCmdSendQuestStatus(ptClient, &tMsg);
				SCmdSendVideo(ptClient, 5);
			}
		}
		break;
	case 155:
		if (!StepTestGridBit(pRecord, 7, 0))
		{
			QuestRecordSetBit(pRecord, 7, 0);
			QuestRecordSetBit(pRecord, 7, 13);
			QuestsSendPlayerRecord(ptGame, hUnit);
			ptClient = SUnitGetClient(hUnit);
			if (ptInfo->bBusy != 1)
			{
				ptInfo->bBusy = 1;
				SCmdSendVideo(ptClient, 2);
			}
			ptIntro = ((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[ptGame->bDifficultyLevel];
			QuestsSetIntroducedI(ptIntro, sgnQuestNpcsAct2, arrsize(sgnQuestNpcsAct2));
		}
		if (StepTestGridBit(pRecord, 6, 13) == 1 && StepTestGridBit(pRecord, 6, 0) == 1)
		{
			pQuestInfo = QuestsFind(ptGame, 6);
			if (pQuestInfo && pQuestInfo->bActive)
			{ QUESTPARAM tParam;
				tParam.ptGame = ptGame;
				tParam.eCallback = QUESTCALLBACK_CHANGEDLEVEL;
				tParam.field_14 = 1;
				tParam.field_18 = 40;
				tParam.hPlayer = hUnit;
				if (pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL])
				{
#line 2709
					D2ASSERTMSG(!IsBadCodePtr((FARPROC)pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL]), "pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL]");
					pQuestInfo->pCallback[QUESTCALLBACK_CHANGEDLEVEL](pQuestInfo, &tParam);
				}
			}
		}
		A1Q4EnteredLevel(ptGame, hUnit);
		break;
	}
}

void __fastcall QuestsObjectLevel(GAME *ptGame  , UNIT *hPlayer , DWORD dwLevelId, UNIT *hObject  )
{
	PLRINFO *ptInfo;
	PLRINTRO *ptIntro;
	CLIENT *ptClient;
	QUESTBITARRAY *pRecord;

	ptInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
	pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (dwLevelId == 102)
	{
		if (StepTestGridBit(pRecord, 23, 0))
			return;
		if (!StepTestGridBit(pRecord, 18, 0))
		{
			QuestRecordSetBit(pRecord, 18, 0);
			QuestRecordSetBit(pRecord, 18, 13);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_EYE);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_HEART);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_BRAIN);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_FLAIL1);
			QuestsRemoveItem(ptGame, hPlayer, QUEST_CODE_FLAIL2);
		}
		QuestRecordSetBit(pRecord, 23, 0);
		QuestRecordSetBit(pRecord, 23, 13);
		ptIntro = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->ptIntro[ptGame->bDifficultyLevel];
		QuestsSetIntroducedI(ptIntro, sgnQuestNpcsAct4, arrsize(sgnQuestNpcsAct4));
		QuestsSendPlayerRecord(ptGame, hPlayer);
		ptClient = SUnitGetClient(hPlayer);
		if (ptInfo->bBusy != 1)
		{
			ptInfo->bBusy = 1;
			SCmdSendVideo(ptClient, 4);
		}
	}
	else
		A3Q7ObjectsDone(ptGame, hObject);
}

void __fastcall QuestsPlayersAdd(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	WORD nCount;
	int i;

	nCount = pPlayers->wCount;
	if (nCount >= 32)
		return;
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
			return;
	}
	pPlayers->adwUnitIds[nCount] = dwUnitId;
	pPlayers->wCount++;
}

BOOL __fastcall QuestsPlayersRemove(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = pPlayers->wCount;
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
		{
			if (i != nCount - 1)
				pPlayers->adwUnitIds[i] = pPlayers->adwUnitIds[nCount - 1];
			pPlayers->wCount--;
			return TRUE;
		}
	}
	return FALSE;
}

BOOL __fastcall QuestsPlayersFind(QUESTPLAYERS *pPlayers, DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = pPlayers->wCount;
	for (i = 0; i < nCount; i++)
	{
		if (pPlayers->adwUnitIds[i] == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall QuestsHasPlayer(QUEST *pQuest  , DWORD dwUnitId)
{
	int nCount;
	int i;

	nCount = pQuest->tPlayers.wCount;
	for (i = 0; i < nCount; i++)
	{
		if (pQuest->tPlayers.adwUnitIds[i] == dwUnitId)
			return TRUE;
	}
	return FALSE;
}

void __fastcall QuestsPlayersClear(QUESTPLAYERS *pPlayers)
{
	pPlayers->wCount = 0;
}

void __fastcall QuestsPlayerLeft(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	if (pQuest->tPlayers.wCount > 0)
		QuestsPlayersRemove(&pQuest->tPlayers, pqParam->hPlayer->dwId);
}

void __fastcall QuestsFindSpot(GAMEROOM *hRoom, GAMECOORD *ptCoord, int nSize, DWORD dwFlags, GAMEROOM **phRoom)
{
	GAMEROOM *hRow;
	GAMEROOM *hCell;
	GAMERECT atRect[2];
	GAMECOORD tStart;
	GAMECOORD tCoord;
	int nMax;
	int nRow;
	int nCol;

	tStart.dwX = ptCoord->dwX - (DWORD)nSize / 2;
	tStart.dwY = ptCoord->dwY - (DWORD)nSize / 2;
	tCoord.dwX = tStart.dwX;
	DungeonRoomCopyRects(hRoom, atRect);
	for (nMax = 1; nMax < 100; nMax++)
	{
		for (nRow = nMax; nRow > -nMax; nRow -= 2)
		{
			tCoord.dwY = tStart.dwY + nRow;
			hRow = hRoom;
			if ((int)tCoord.dwY < atRect[0].nY || (int)tCoord.dwY >= atRect[0].nY + atRect[0].nHeight)
				hRow = (GAMEROOM *)DungeonFindRoomGame(hRoom, tCoord.dwX, tCoord.dwY);
			if (!hRow)
				continue;
			for (nCol = -nMax; nCol < nMax; nCol += 2)
			{
				hCell = hRow;
				DungeonRoomCopyRects(hRow, atRect);
				tCoord.dwX = tStart.dwX + nCol;
				if ((int)tCoord.dwX < atRect[0].nX || (int)tCoord.dwY >= atRect[0].nX + atRect[0].nWidth)
					hCell = (GAMEROOM *)DungeonFindRoomGame(hRow, tCoord.dwX, tCoord.dwY);
				if (!hCell)
					continue;
				if (CollisnTestArea(hCell, tCoord.dwX, tCoord.dwY, nSize * 2 + 1, nSize * 2 + 1, dwFlags))
					continue;
				if (tCoord.dwX >= (DWORD)atRect[0].nX && tCoord.dwX < (DWORD)(atRect[0].nX + atRect[0].nWidth) && tCoord.dwY >= (DWORD)atRect[0].nY && tCoord.dwY < (DWORD)(atRect[0].nY + atRect[0].nHeight))
				{
					ptCoord->dwX = tCoord.dwX + (DWORD)nSize / 2;
					ptCoord->dwY = tCoord.dwY + (DWORD)nSize / 2;
					*phRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, ptCoord->dwX, ptCoord->dwY);
					return;
				}
			}
		}
	}
	*phRoom = NULL;
}

#line 2883
void __fastcall QuestsPlayerDone(QUEST *pQuest  , QUESTPARAM *pqParam )
{
	GAME *ptGame;
	QUESTBITARRAY *pRecord;

	ptGame = pQuest->ptGame;
	pRecord
		= ((PLRINFO *)UnitGetPlrInfo(pqParam->hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
	if (StepTestGridBit(pRecord, pQuest->eFilter, 1) != 1)
		return;
	if (!StepTestGridBit(pRecord, pQuest->eFilter, 0))
		return;
	if (pQuest->tPlayers.wCount > 0)
		QuestsPlayersRemove(&pQuest->tPlayers, pqParam->hPlayer->dwId);
}

void __fastcall QuestsSendPlayerRecord(GAME *ptGame  , UNIT *hUnit )
{
	QUESTBITARRAY *pRecord;

	pRecord = ((PLRINFO *)UnitGetPlrInfo(hUnit))->apQuestRecords[ptGame->bDifficultyLevel];
	SCmdSendQuests(SUnitGetClient(hUnit), S2C_NPC_DIALOG, 6, 0, pRecord, 0);
}

void __fastcall QuestsPlayersSetStatus(GAME *ptGame  , QUESTPLAYERS *pPlayers , int nQuest, DWORD dwEvent)
{
	UNIT *hPlayer;
	QUESTBITARRAY *pRecord;
	int i;

	for (i = 0; i < pPlayers->wCount; i++)
	{
		hPlayer = SUnitFind(ptGame, UNIT_PLAYER, pPlayers->adwUnitIds[i]);
		if (!hPlayer)
			continue;
		pRecord = ((PLRINFO *)UnitGetPlrInfo(hPlayer))->apQuestRecords[ptGame->bDifficultyLevel];
		if (StepTestGridBit(pRecord, nQuest, 0) == 1)
			continue;
		if (StepTestGridBit(pRecord, nQuest, 1) == 1)
			continue;
		QuestRecordSetBit(pRecord, nQuest, 13);
		QuestRecordSetBit(pRecord, nQuest, 1);
		if (dwEvent)
			SUnitSetEvent(hPlayer, dwEvent, hPlayer);
	}
}

void __fastcall QuestsSendUnitMessage(UNIT *hPlayer  , UNIT *hUnit , WORD wMessage)
{
	CLIENT *ptClient;
	QUESTSYSMSG tMsg;

	ptClient = SUnitGetClient(hPlayer);
	tMsg.field_02 = hUnit->dwId;
	tMsg.field_0a = wMessage;
	tMsg.bCmd = 39;
	tMsg.field_01 = 2;
	tMsg.field_08 = 0;
	tMsg.field_06 = 1;
	SCmdSendUnitMessage(ptClient, (const SCMDSYSTEMMSG *)&tMsg);
}

void __fastcall QuestsSetAll(GAME *ptGame  , BYTE bValue)
{
	ptGame->pQuestHead->bTrigger = bValue;
	SUnitIterate(ptGame, UNIT_PLAYER, NULL, QuestsSendAllCb);
}

BOOL __fastcall QuestsSendAllCb(GAME *ptGame  , UNIT *hUnit  , void *pArg)
{
	QUESTFLAGMSG tFlag;

	tFlag.bCmd = 137;
	tFlag.bValue = ptGame->pQuestHead->bTrigger;
	QuestsSendPlayerRecord(ptGame, hUnit);
	SCmdSendQuestTrigger(SUnitGetClient(hUnit), &tFlag);
	return FALSE;
}

void __fastcall QuestsTextMessage(GAME *ptGame  , UNIT *hUnit , UNIT *hNpc)
{
	QUESTPARAM tParam;
	QUESTSYSMSG tMsg;
	CLIENT *ptClient;
	TEXTNODE *pText;

	pText = (TEXTNODE *)TextListNew(ptGame->pMemPool);
	ptClient = SUnitGetClient(hUnit);
	tParam.ptGame = ClientGetGame(ptClient);
	tParam.hEventUnit = hNpc;
	tParam.eCallback = 0;
	tParam.hPlayer = hUnit;
	tParam.field_14 = (DWORD)pText;
	QuestsCallback(&tParam, TRUE, TRUE);
	tMsg.bCmd = 39;
	tMsg.field_02 = hNpc->dwId;
	tMsg.field_01 = (BYTE)hNpc->eType;
	TextListPack(pText, (TEXTLISTMSG *)&tMsg.field_06);
	SCmdSendUnitMessage(ptClient, (const SCMDSYSTEMMSG *)&tMsg);
	TextListFree(pText);
	QuestsSendRecord(ptGame, ptClient);
}

BOOL __fastcall QuestsPortalSpot(GAME *ptGame  , GAMECOORD *ptCoord, int nType, GAMEROOM **phRoom)
{
	if (nType == 73)
		return A2Q6PortalSpot(ptGame, ptCoord, phRoom);
	return FALSE;
}

BOOL __fastcall QuestsOperateObject(OBJOPERATE *pObjectParam  )
{
	MISSOBJECTSTXT *ptObjectTxt;
	GAMECOORD tCoord;

	if (!pObjectParam->hObject->dwMode)
	{
		UnitGetPosition(pObjectParam->hObject, &tCoord);
		ptObjectTxt = (MISSOBJECTSTXT *)ObjTblsGetObject(pObjectParam->dwClassId);
		if (ptObjectTxt->Mode[1])
		{
			UnitSetMode(pObjectParam->hObject, 1);
			EventAdd(pObjectParam->ptGame, pObjectParam->hObject, 1, (int)(((DWORD)ptObjectTxt->FrameCnt[1] >> 8) + pObjectParam->ptGame->nFrame));
		}
		else
			UnitSetMode(pObjectParam->hObject, 2);
		pObjectParam->hObject->dwFlags0 &= ~2u;
		return TRUE;
	}
	return FALSE;
}

void __fastcall QuestsSendFlag(UNIT *hUnit  , DWORD bQuest)
{
	QUESTSTATEMSG tMsg;

	tMsg.bCmd = 93;
	tMsg.field_02 = 2;
	tMsg.bQuest = bQuest;
	SCmdSendQuestStatus(SUnitGetClient(hUnit), &tMsg);
}

void __fastcall QuestsSendFlagInAct(UNIT *hUnit  , DWORD bQuest, DWORD bAct)
{
	QUESTSTATEMSG tMsg;
	GAMEROOM *hRoom;
	int nLevelId;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	if (hRoom)
	{
		nLevelId = (int)DungeonRoomGetLevelId(hRoom);
		if (!nLevelId)
			return;
		if (DrlgGetActNum(nLevelId) < (BYTE)bAct)
			return;
	}
	tMsg.bCmd = 93;
	tMsg.field_02 = 0;
	tMsg.bQuest = bQuest;
	tMsg.field_03 = 12;
	SCmdSendQuestStatus(SUnitGetClient(hUnit), &tMsg);
}

UNIT *__fastcall QuestsSpawnNear(GAME *ptGame, int nX, int nY, GAMEROOM *hRoom, BOOL fFlags, int nClass)
{
	GAMEROOM *hSpot;
	GAMERECT atRect[2];
	GAMECOORD tCoord;
	UNIT *hMonster;
	int nTries;

	hSpot = hRoom;
	DungeonRoomCopyRects(hRoom, atRect);
	tCoord.dwX = nX;
	tCoord.dwY = nY;
	nTries = 0;
	while ((int)tCoord.dwX < atRect[0].nX || (int)tCoord.dwY < atRect[0].nY || (int)tCoord.dwX >= atRect[0].nX + atRect[0].nWidth - 1 || (int)tCoord.dwY >= atRect[0].nY + atRect[0].nHeight - 1)
	{
		tCoord.dwX++;
		tCoord.dwY++;
		nTries++;
		if (nTries > 20)
		{
			tCoord.dwX = nY;
			break;
		}
	}
	QuestsFindSpot(hRoom, &tCoord, 2, 256, &hSpot);
	if (!hSpot)
	{
		hSpot = hRoom;
		tCoord.dwX = nX;
		tCoord.dwY = nY;
	}
	hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, -1, 0);
	if (!hMonster)
		hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, 5, 0);
	if (!hMonster)
	{
		nTries = 0;
		do
		{
			tCoord.dwX++;
			tCoord.dwY++;
			hSpot = (GAMEROOM *)DungeonFindRoomGame(hSpot, tCoord.dwX, tCoord.dwY);
			if (!hSpot)
			{
				hSpot = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			QuestsFindSpot(hSpot, &tCoord, 2, 256, &hSpot);
			if (!hSpot)
			{
				hSpot = hRoom;
				tCoord.dwX = nX;
				tCoord.dwY = nY;
			}
			nTries++;
			hMonster = MonsterSpawn(ptGame, hSpot, tCoord.dwX, tCoord.dwY, nClass, 1, 10, 0);
		} while (!hMonster && nTries < 20);
		if (!hMonster)
			hMonster = MonsterSpawn(ptGame, hRoom, nX, nY, nClass, 1, 15, 0);
	}
	if (hMonster && fFlags)
		hMonster->dwFlags0 |= 50331648;
	return hMonster;
}

void __fastcall QuestsMonsterSpawned(GAME *ptGame, UNIT *hUnit)
{
	int nLevelId;

	nLevelId = DungeonRoomGetLevelId((GAMEROOM *)UnitGetPathRoom(hUnit));
	if (nLevelId < 108)
	{
		A3Q5AddMonster(ptGame, hUnit);
		return;
	}
	QuestsFXOnAncientDeath(ptGame, hUnit);   /* FIT: names QuestsFXOnAncientDeath, the right function is A5Q5MonsterSpawned */
}

BOOL __fastcall QuestsWarpBlocked(GAME *ptGame, UNIT *hPlayer, DWORD dwFromLevel, DWORD dwToLevel)
{
	switch (dwToLevel)
	{
	case 73:
		return A2Q6TestLevel(ptGame, hPlayer);
	case 100:
		return A3Q5TestLevel(ptGame, hPlayer);
	case 118:
	case 128:
		if (dwFromLevel != 120)
			return FALSE;
		return A5Q5SummitClosed(ptGame, hPlayer, dwToLevel);
	case 132:
		return A5Q6ChamberClosed(ptGame, hPlayer);
	}
	return FALSE;
}

UNIT *__fastcall QuestsSpawnPreset(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord, int nClass)
{
	GAMEROOM *hRoom;

	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), ptCoord->dwX, ptCoord->dwY);
	if (hRoom)
		return MonsterSpawnClass(ptGame, hRoom, nClass, ptCoord->dwX, ptCoord->dwY, 1);
	return NULL;
}

void __fastcall QuestsObjectPreset(GAME *ptGame, UNIT *hObject, void *pArg)
{
	if (hObject->eType != 2)
		return;
	switch (hObject->dwClassId)
	{
	case 459:
		A5Q3ObjectPreset(ptGame, hObject, (PRESETFILELIST *)pArg);
		break;
	case 461:
		A5Q3ObjectPresetB(ptGame, hObject, (PRESETFILELIST *)pArg);
		break;
	case 543:
		A5Q1ObjectPreset(ptGame, hObject, (PRESETFILELIST *)pArg);
		break;
	}
}
