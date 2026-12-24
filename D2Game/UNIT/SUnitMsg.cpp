#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\UNIT\\SUnitMsg.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Clients.h"
#include "../GAME/SCmd.h"
#include "../INVENTORY/InvMode.h"
#include "../MISSILES/Missiles.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterMsg.h"
#include "../MONSTER/MonsterUnique.h"
#include "../PLAYER/Player.h"
#include "../PLAYER/PlrMsg.h"
#include "PlayerList.h"
#include "SUnit.h"
#include "SUnitMsg.h"
#include "../AI/AiGeneral.h"

#define UNIT_PLAYER			0
void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient);
void __fastcall SCmdSendUnitWord98(CLIENT *ptClient, DWORD dwUnitId, WORD wValue);
#define UNIT_OBJECT			2
#define UNIT_MISSILE		3
#define UNIT_ITEM			4
#define UNIT_ROOMTILE		5
#define MMODE_SEQUENCE		14
#define MMODE_NEUTRAL		1
#define NUM_OVERLAY_CLASSES	293
#define NUM_STATES			160
#define OBJECT_PORTAL		59
#define UNITFLAG_7			7
#define STATE_5D			93
#define MONSTER_123			291
#define ITEMMODE_3			3
#define ITEMFLAG_SEND		16
#define ITEMFLAG_OWNED		4096
#define MONFLAG_SEQUENCE	16
#define MONFLAG_FULL		512
#define OBJFLAG_SEND		4
#define PLAYERLIST_4		4
#define PLAYERLIST_2		2
#define STAT_LIFE			6
#define SKILL_BB			187
#define SKILL_2E			46
#define SKILL_AD			173
#define SKILL_77			119
#define STATE_13			13
#define STATE_22			22
#define STATE_29			41
#define STATE_47			47
#define STATE_62			98
#define STATE_97			97
#define STATE_1F			31
#define STATE_31			49
#define STATE_75			117
#define STATE_78			120
#define STATE_7A			122
#define STATE_7B			123
#define STATE_7C			124
#define STATE_7D			125
#define STATE_7E			126
#define STATE_7F			127
#define STATE_8B			139
#define STATE_8C			140
#define STATE_99			153
#define SKILL_116			278
#define SKILL_DF			223
#define SKILL_E0			224
#define SKILL_E4			228
#define SKILL_E8			232
#define SKILL_E9			233
#define STATE_12			18
#define MONSTER_210			528
#define MONSTER_1A1			417
#define MONSTER_1A2			418

void __fastcall SUnitMsgSendUnit(GAME *ptGame  , UNIT *hUnit , CLIENT *ptClient  )
{
	GAMECOORD tPos;
	WORD wClassId;
	UNIT *hClientPlayer;
	UNIT *hPlayer;
	UNIT *hTarget;
	DWORD dwTargetId;
	struct MONSTERUNIQUE *ptUnique;
	int eMode;
	void *ptPath;
	void *pInventory;

	wClassId = (WORD)hUnit->dwClassId;
	UnitGetPosition(hUnit, &tPos);
	hClientPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		SCmdSendPlayerWithInfo(ptClient, hUnit->dwId, (BYTE)hUnit->dwClassId, (const char *)hUnit->uTypeData, (WORD)tPos.dwX, (WORD)tPos.dwY);
		break;
	case UNIT_ITEM:
		if (!(hUnit->dwFlags0 & ITEMFLAG_SEND))
			break;
		if (hUnit->dwMode == ITEMMODE_3 && (hUnit->dwFlags0 & ITEMFLAG_OWNED))
			SCmdSendItemDropped(ptClient, hClientPlayer, hUnit, 0);
		else
			SCmdSendItemNoOwner(ptClient, hUnit, 0);
		break;
	case UNIT_OBJECT:
		SCmdSendObjectAt(ptClient, S2C_OBJECT_STATE, UNIT_OBJECT, hUnit->dwId, (WORD)hUnit->dwClassId, (WORD)tPos.dwX, (WORD)tPos.dwY, (BYTE)hUnit->dwMode, OBJDATA(hUnit)->field_04);
		if (OBJDATA(hUnit)->ptTypeData->SubClass & OBJFLAG_SEND)
		{
			SCmdSendObject(ptClient, hUnit);
			if (wClassId == OBJECT_PORTAL)
			{
				hTarget = SUnitGetPortalTarget(ptGame, hUnit);
				dwTargetId = (DWORD)-1;
				if (hTarget)
					dwTargetId = hTarget->dwId;
				SCmdSendPortalOwner(ptGame, ptClient, hUnit->dwId, dwTargetId);
			}
		}
		break;
	case UNIT_MONSTER:
		ptUnique = ((MONSTERDATA *)hUnit->uTypeData)->ptUnique;
		eMode = (int)hUnit->dwMode;
		if (!(hUnit->dwFlags0 & MONFLAG_SEQUENCE))
			eMode = MMODE_NEUTRAL;
		else if (eMode == MMODE_SEQUENCE)
		{
			ErrorManagerLog(" ----- RJS NOTE: Would have crashed, see code at UnitNewToClient. MC: %u", hUnit->dwClassId);
			eMode = MMODE_NEUTRAL;
		}
		if (MonsterUniqueHasMods(ptUnique) || MonsterHasComponents(hUnit) || (hUnit->dwFlags0 & MONFLAG_FULL))
		{
			SCmdSendMonster(ptClient, hUnit, (BYTE)eMode);
		}
		else
		{
			int nLife;
			int nMaxLife;
			BYTE bLife;

			nLife = StatsUnitGetValue(hUnit, STAT_LIFE) >> 8;
			nMaxLife = StatsUnitCalcMaxHp(hUnit) >> 8;
			if (nMaxLife)
				bLife = (BYTE)((nLife << 7) / nMaxLife);
			else
				bLife = 128;
			SCmdSendMonsterShort(ptClient, hUnit->dwId, (WORD)hUnit->dwClassId, (WORD)tPos.dwX, (WORD)tPos.dwY, bLife, (BYTE)eMode);
			if (hUnit->dwClassId == MONSTER_210)
				SCmdSendUnitWord98(ptClient, hUnit->dwId, AiGetField3C(hUnit));
		}
		SUnitMsgSendStates(hUnit, ptClient, TRUE);
		SUnitMsgSendQueued(hUnit, ptClient);
		break;
	case UNIT_MISSILE:
		ptPath = hUnit->ptPath;
		MissilesSendToClient(ptClient, ptGame, hUnit, PathGetVelocity(ptPath));
		break;
	default:
		SCmdSendUnitClass(ptClient, 9, (BYTE)hUnit->eType, hUnit->dwId, (BYTE)hUnit->dwClassId, (WORD)tPos.dwX, (WORD)tPos.dwY);
		break;
	}
	switch (hUnit->eType)
	{
	case UNIT_PLAYER:
		if (SUnitIsDead(hUnit) && StatsGetState(hUnit, UNITFLAG_7))
		{
			pInventory = hUnit->ptInventory;
			hPlayer = SUnitFind(ptGame, UNIT_PLAYER, INVENTORYGetOwnerId(pInventory));
#line 155
			D2ASSERT(hPlayer);
			SCmdSendCorpseOwner(ptClient, hPlayer, hUnit, (hUnit->dwFlags >> 12) & 1);
		}
		else
			PlayerSendItems(hUnit, ptClient);
		SUnitMsgSendStates(hUnit, ptClient, TRUE);
		PlrMsgSendMode(ptGame, hUnit, ptClient);
		SUnitMsgSendQueued(hUnit, ptClient);
		SUnitMsgSendChat(hUnit, ptClient);
		PlrMsgSendStats(hUnit, ptClient);
		break;
	case UNIT_MONSTER:
		MonsterSendMode(ptGame, hUnit, ptClient);
		if (StatsGetState(hUnit, STATE_5D) || hUnit->dwClassId == MONSTER_123 || hUnit->dwClassId == MONSTER_1A1 || hUnit->dwClassId == MONSTER_1A2)
			PlayerSendItems(hUnit, ptClient);
		break;
	case UNIT_ITEM:
		INVENTORYModeSendGroundItem(hUnit, ptClient);
		break;
	case UNIT_ROOMTILE:
		return;
	}
}

void __fastcall SUnitMsgSendStates(UNIT *hUnit  , CLIENT *ptClient , BOOL bAll)
{
	void *hList;
	UNIT *hOwner;
	GAME *ptGame;
	int nState;
	int dwValue;
	int dwValue2;
	BOOL bSent;
	DWORD adwSent[(NUM_STATES + 31) / 32];
	const DWORD *pcdwStatesChanged;
	int i;

	dwValue = 0;
	dwValue2 = 0;
	memset(adwSent, 0, sizeof(adwSent));
	ptGame = SUnitGetGame(hUnit);
	for (nState = 0; nState < NUM_STATES; nState++)
	{
		if (!StatsUnitTestActiveStateBit(hUnit, nState) && !bAll)
			continue;
		if (!StatsGetState(hUnit, nState))
			continue;
		bSent = TRUE;
		hList = (void *)StatsFindListByState(hUnit, nState);
		if (!hList)
			bSent = FALSE;
		if (StatsTestStateSendsValue(nState))
		{
			switch (nState)
			{
			case STATE_13:
				if (hUnit->eType == UNIT_MONSTER)
					dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_BB, -1), 1);
				else
					dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_2E, -1), 1);
				bSent = TRUE;
				break;
			case STATE_22:
				dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_AD, -1), 1);
				bSent = TRUE;
				break;
			case STATE_99:
				dwValue = StatsGetListEndFrame(hList) - ptGame->nFrame;
				bSent = TRUE;
				break;
			case STATE_1F:
				bSent = TRUE;
				dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_116, -1), 1);
				break;
			default:
				if (hList)
					dwValue = StatsContainerGetEntry(hList, 0);
				if (!bSent)
					continue;
				break;
			}
			SCmdSendUnitChangeStateVal(ptClient, (BYTE)hUnit->eType, hUnit->dwId, nState, dwValue);
		}
		else if (StatsTestStateSendsTwoValues(nState))
		{
			switch (nState)
			{
			case STATE_29:
				dwValue = StatsListGetValueA(hList, 28);
				dwValue2 = StatsListGetValueA(hList, 67);
				break;
			case STATE_62:
				bSent = TRUE;
				hOwner = SUnitGetOwner(SUnitGetGame(hUnit), hUnit);
				if (hOwner)
				{
					dwValue = hOwner->eType;
					dwValue2 = hOwner->dwId;
				}
				else
				{
					dwValue = 6;
					dwValue2 = (DWORD)-1;
				}
				break;
			case STATE_47:
				dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_77, -1), 1);
				if (hList)
					dwValue2 = StatsListGetValueA(hList, 122);
				bSent = TRUE;
				break;
			case STATE_31:
			{
				int nLow;

				dwValue2 = StatsListGetValueA(hList, 119);
				nLow = StatsListGetValueA(hList, 25);
				dwValue = StatsListGetValueA(hList, 68);
				if (dwValue2 > 65535)
					dwValue2 &= 65535;
				if (nLow > 65535)
					nLow &= 65535;
				dwValue2 = (dwValue2 << 16) + nLow;
				break;
			}
			case STATE_8B:
				bSent = TRUE;
				dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_DF, -1), 0) + (SkillsGetBonusByKey(hUnit, SKILL_DF) << 16);
				dwValue2 = 0;
				if (SkillsFindByKey(hUnit, SKILL_E0, -1))
				{
					dwValue2 = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_E0, -1), 0);
					dwValue2 += SkillsGetBonusByKey(hUnit, SKILL_E0) << 16;
				}
				break;
			case STATE_8C:
				bSent = TRUE;
				dwValue = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_E4, -1), 0) + (SkillsGetBonusByKey(hUnit, SKILL_E4) << 16);
				dwValue2 = 0;
				if (SkillsFindByKey(hUnit, SKILL_E0, -1))
				{
					dwValue2 = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_E0, -1), 0);
					dwValue2 += SkillsGetBonusByKey(hUnit, SKILL_E0) << 16;
				}
				break;
			case STATE_78:
				bSent = TRUE;
				dwValue = StatsListGetValueA(hList, 169);
				dwValue2 = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_E8, -1), 1);
				break;
			case STATE_75:
				bSent = TRUE;
				dwValue = StatsListGetValueA(hList, 169);
				dwValue2 = SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, SKILL_E9, -1), 1);
				break;
			case STATE_7A:
				dwValue = StatsUnitGetValue(hUnit, 318);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			case STATE_7B:
				dwValue = StatsUnitGetValue(hUnit, 319);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			case STATE_7C:
				dwValue = StatsUnitGetValue(hUnit, 320);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			case STATE_7D:
				dwValue = StatsUnitGetValue(hUnit, 321);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			case STATE_7E:
				dwValue = StatsUnitGetValue(hUnit, 322);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			case STATE_7F:
				dwValue = StatsUnitGetValue(hUnit, 323);
				dwValue2 = StatsUnitGetValue(hUnit, 325);
				bSent = TRUE;
				break;
			default:
				if (hList)
				{
					dwValue = StatsContainerGetEntry(hList, 0);
					dwValue2 = StatsContainerGetEntry(hList, 1);
				}
				break;
			}
			if (!bSent)
				continue;
			SCmdSendUnitChangeStateValVal(ptClient, (BYTE)hUnit->eType, hUnit->dwId, nState, dwValue, dwValue2);
		}
		else
		{
			SCmdSendUnitChangeStateVal(ptClient, (BYTE)hUnit->eType, hUnit->dwId, nState, 0);
			bSent = TRUE;
		}
		if (bSent)
			adwSent[nState / 32] |= 1 << (nState % 32);
	}
	pcdwStatesChanged = StatsUnitGetChangedFlags(hUnit);
#line 394
	D2ASSERT(pcdwStatesChanged);
	for (i = 0; i < (NUM_STATES + 31) / 32; i++)
	{
		if (adwSent[i] != pcdwStatesChanged[i])
		{
			if (!bAll && StatsUnitTestAnyActiveState(hUnit))
				SCmdSendUnitChangeState(ptClient, (BYTE)hUnit->eType, hUnit->dwId, (const BYTE *)StatsUnitGetPendingFlags(hUnit));
			return;
		}
	}
}

void __fastcall SUnitMsgSendOverlay(UNIT *hUnit  , CLIENT *ptClient )
{
	STATLIST *hList;
	int nOverlay;

	hList = (STATLIST *)StatsFindListByMask(hUnit, 128);
	if (!hList)
		return;
	nOverlay = StatsListGetValueB(hList, 178);
#line 444
	D2ASSERT(nOverlay >= 0 && nOverlay < NUM_OVERLAY_CLASSES);
	SCmdSendOverlay(ptClient, (BYTE)hUnit->eType, hUnit->dwId, (WORD)nOverlay, 0);
}

void __fastcall SUnitMsgSendRemove(UNIT *hUnit  , CLIENT *ptClient )
{
	SCmdSendUnitRemove(ptClient, S2C_UNIT_DESPAWN, (BYTE)hUnit->eType, hUnit->dwId);
}

void __fastcall SUnitMsgSendChat(UNIT *hUnit  , CLIENT *ptClient )
{
	SCMDCHATDATA tChatData;
	CHATNODE *hChatNode;
	UNIT *hPlayer;
	int i;

	hChatNode = hUnit->ptChatNode;
	if (hChatNode)
	{
	ClientGetGame(ptClient);
	hPlayer = ClientGetPlayerUnit(ptClient, FALSE);
	if (hUnit && hPlayer && hUnit->eType == UNIT_PLAYER)
	{
		if (PlayerListTestFlag(hPlayer, hUnit, PLAYERLIST_4))
			return;
		if (PlayerListTestFlag(hUnit, hPlayer, PLAYERLIST_2))
			return;
	}
	tChatData.bCmd = S2C_CHAT_MESSAGE;
	tChatData.dwId = hUnit->dwId;
	tChatData.bType = (BYTE)hUnit->eType;
	tChatData.szName[0] = 0;
	tChatData.bKind = 5;
	tChatData.field_02 = ChatNodeGetMessageByte(hChatNode);
	for (i = 0; i < (int)(sizeof(tChatData.bCustomText) / sizeof(DWORD)); i++)
		((DWORD *)tChatData.bCustomText)[i] = 0;
	ChatNodeCopyString(hChatNode, (char *)tChatData.bCustomText);
	SCmdSendChat(ptClient, &tChatData);
	return;
	}
	SCmdSendUnitTypeId(ptClient, S2C_CLEAR_UNIT_OVERHEAD_TEXT, (BYTE)hUnit->eType, hUnit->dwId);
}

#define SCMD_UNITEVENT			44

#pragma pack(push, 1)
struct NPCEVENTPACKET
{
 	BYTE		bCmd;
 	BYTE		bType;
 	DWORD		dwUnitId;
 	WORD		wEvent;
};
#pragma pack(pop)
typedef struct NPCEVENTPACKET NPCEVENTPACKET;

void __fastcall SUnitNpcSendUnitEvent(UNIT *hUnit, CLIENT *ptClient)
{
	UNIT *hOther;
	NPCEVENTPACKET tPacket;

	hOther = hUnit->field_90;
	if (hOther && ClientGetPlayerUnit(ptClient, FALSE) != hOther)
		return;
	tPacket.bCmd = SCMD_UNITEVENT;
	tPacket.dwUnitId = hUnit->dwId;
	tPacket.bType = (BYTE)hUnit->eType;
	tPacket.wEvent = hUnit->wEvent;
	SCmdSendUnitSound(ptClient, (const struct SCMDCOPY8 *)&tPacket);
}

struct UNITMSG
{
	struct UNITMSG	*ptNext;
	BYTE		bCmd;
	BYTE		unobserved_05[3];
};

struct UNITMSGTARGET
{
	struct UNITMSG	tHead;
	WORD		wSkillId;
	BYTE		bLevel;
	BYTE		bTargetType;
	DWORD		dwTargetId;
};

struct UNITMSGPOINT
{
	struct UNITMSG	tHead;
	WORD		wSkillId;
	BYTE		bLevel;
	BYTE		unobserved_0b;
	WORD		wX;
	WORD		wY;
};

struct UNITMSGSTAT
{
	struct UNITMSG	tHead;
	DWORD		dwUnitId;
	BYTE		bStat;
	BYTE		unobserved_0d[3];
	DWORD		dwValue;
};

struct UNITMSGSTATDELTA
{
	struct UNITMSG	tHead;
	DWORD		dwUnitId;
	BYTE		bStat;
	BYTE		unobserved_0d[3];
	DWORD		dwOld;
	DWORD		dwNew;
};

struct UNITMSGEVENT
{
	struct UNITMSG	tHead;
	BYTE		bArg;
	BYTE		unobserved_09;
	WORD		wArg1;
	WORD		wArg2;
	BYTE		unobserved_0e[2];
	DWORD		dwUnitType;
	DWORD		dwUnitId;
	DWORD		dwTargetType;
	DWORD		dwTargetId;
	DWORD		dwArg3;
	DWORD		dwArg4;
};

struct UNITMSGWORD
{
	struct UNITMSG	tHead;
	WORD		wValue;
	BYTE		unobserved_0a[2];
};

struct UNITMSGSKILLDONE
{
	struct UNITMSG	tHead;
	BYTE		bUnitType;
	BYTE		unobserved_09[3];
	DWORD		dwUnitId;
	WORD		wSkillId;
	BYTE		unobserved_12[2];
};

struct UNITMSGSKILL
{
	struct UNITMSG	tHead;
	DWORD		dwItemId;
	WORD		wSkillId;
	BYTE		bLeft;
	BYTE		unobserved_0f;
};

void __fastcall SCmdSendUnitStatValue(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwValue);
void __fastcall SCmdSendUnitStatDelta(CLIENT *ptClient, UNIT *hUnit, WORD wStat, DWORD dwOld, DWORD dwNew);
void __fastcall SCmdSendSkillEvent(CLIENT *ptClient, BYTE bArg, WORD wArg1, WORD wArg2, DWORD dwUnitType, DWORD dwUnitId, DWORD dwTargetType, DWORD dwTargetId, DWORD dwArg3, DWORD dwArg4);
void __fastcall SCmdSendCmdA4(CLIENT *ptClient, WORD wValue);
void __fastcall SCmdSendSkillDone(CLIENT *ptClient, BYTE bUnitType, DWORD dwUnitId, WORD wSkillId);

static void SUnitMsgQueue(UNIT *hUnit, struct UNITMSG *ptMsg)
{
	if (!hUnit->ptMsgFirst)
		hUnit->ptMsgFirst = ptMsg;
	if (hUnit->ptMsgLast)
		hUnit->ptMsgLast->ptNext = ptMsg;
	hUnit->ptMsgLast = ptMsg;
}

void __fastcall SUnitMsgItemEffectOn(UNIT *hUnit, int nSkillId, int nLevel, DWORD dwTargetType, DWORD dwTargetId)
{
	struct UNITMSGTARGET *ptMsg;

#line 551
	ptMsg = (struct UNITMSGTARGET *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGTARGET));
	ptMsg->tHead.bCmd = 153;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wSkillId = (WORD)nSkillId;
	ptMsg->bLevel = (BYTE)nLevel;
	ptMsg->bTargetType = (BYTE)dwTargetType;
	ptMsg->dwTargetId = dwTargetId;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgItemEffectAt(UNIT *hUnit, int nSkillId, int nLevel, int nX, int nY)
{
	struct UNITMSGPOINT *ptMsg;

#line 569
	ptMsg = (struct UNITMSGPOINT *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGPOINT));
	ptMsg->tHead.bCmd = 154;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wSkillId = (WORD)nSkillId;
	ptMsg->bLevel = (BYTE)nLevel;
	ptMsg->wX = (WORD)nX;
	ptMsg->wY = (WORD)nY;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue)
{
	struct UNITMSGSTAT *ptMsg;

#line 587
	D2ASSERT(wStat < ((BYTE) - 1));
#line 589
	ptMsg = (struct UNITMSGSTAT *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGSTAT));
	ptMsg->tHead.bCmd = 158;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->dwUnitId = hUnit->dwId;
	ptMsg->bStat = (BYTE)wStat;
	ptMsg->dwValue = dwValue;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wArg1, WORD wArg2, DWORD dwArg3, DWORD dwArg4, BYTE bArg)
{
	struct UNITMSGEVENT *ptMsg;

#line 629
	ptMsg = (struct UNITMSGEVENT *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGEVENT));
	memset(ptMsg, 0, sizeof(struct UNITMSGEVENT));
	ptMsg->tHead.ptNext = NULL;
	ptMsg->tHead.bCmd = 163;
	ptMsg->bArg = bArg;
	ptMsg->wArg1 = wArg1;
	ptMsg->wArg2 = wArg2;
	ptMsg->dwUnitType = hUnit->eType;
	ptMsg->dwUnitId = hUnit->dwId;
	ptMsg->dwArg3 = dwArg3;
	ptMsg->dwArg4 = dwArg4;
	if (hTarget)
	{
		ptMsg->dwTargetType = hTarget->eType;
		ptMsg->dwTargetId = hTarget->dwId;
	}
	else
		ptMsg->dwTargetId = (DWORD)-1;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSkillDone(UNIT *hUnit, int nSkillId)
{
	struct UNITMSGSKILLDONE *ptMsg;

	StatsUnitSetActiveStateBit(hUnit, STATE_12, 0);
#line 662
	ptMsg = (struct UNITMSGSKILLDONE *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGSKILLDONE));
	memset(ptMsg, 0, sizeof(struct UNITMSGSKILLDONE));
	ptMsg->tHead.bCmd = 165;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->bUnitType = (BYTE)hUnit->eType;
	ptMsg->dwUnitId = hUnit->dwId;
	ptMsg->wSkillId = (WORD)nSkillId;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgCmdA4(UNIT *hUnit, int nValue)
{
	struct UNITMSGWORD *ptMsg;

#line 681
	ptMsg = (struct UNITMSGWORD *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGWORD));
	ptMsg->tHead.bCmd = 164;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->wValue = (WORD)nValue;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgCurrentSkill(UNIT *hUnit, BOOL bLeft, WORD wSkillId, DWORD dwItemId)
{
	struct UNITMSGSKILL *ptMsg;

#line 697
	ptMsg = (struct UNITMSGSKILL *)D2ALLOCPOOL(hUnit->pMemPool, sizeof(struct UNITMSGSKILL));
	ptMsg->tHead.bCmd = S2C_SKILL_TOGGLE;
	ptMsg->tHead.ptNext = NULL;
	ptMsg->bLeft = (BYTE)bLeft;
	ptMsg->wSkillId = wSkillId;
	ptMsg->dwItemId = dwItemId;
	SUnitMsgQueue(hUnit, &ptMsg->tHead);
}

void __fastcall SUnitMsgSendQueued(UNIT *hUnit, CLIENT *ptClient)
{
	struct UNITMSG *ptMsg;

	for (ptMsg = hUnit->ptMsgFirst; ptMsg; ptMsg = ptMsg->ptNext)
	{
		switch (ptMsg->bCmd)
		{
		case 153:
			SCmdSendUnitAt(ptClient, (BYTE)hUnit->eType, hUnit->dwId, ((struct UNITMSGTARGET *)ptMsg)->bTargetType, ((struct UNITMSGTARGET *)ptMsg)->dwTargetId, ((struct UNITMSGTARGET *)ptMsg)->wSkillId, 0, ((struct UNITMSGTARGET *)ptMsg)->bLevel, 1);
			break;
		case 154:
			SCmdSendTargetPoint(ptClient, (BYTE)hUnit->eType, hUnit->dwId, ((struct UNITMSGPOINT *)ptMsg)->wX, ((struct UNITMSGPOINT *)ptMsg)->wY, ((struct UNITMSGPOINT *)ptMsg)->wSkillId, 0, ((struct UNITMSGPOINT *)ptMsg)->bLevel, 1);
			break;
		case 158:
			SCmdSendUnitStatValue(ptClient, hUnit, ((struct UNITMSGSTAT *)ptMsg)->bStat, ((struct UNITMSGSTAT *)ptMsg)->dwValue);
			break;
		case 161:
			SCmdSendUnitStatDelta(ptClient, hUnit, ((struct UNITMSGSTATDELTA *)ptMsg)->bStat, ((struct UNITMSGSTATDELTA *)ptMsg)->dwOld, ((struct UNITMSGSTATDELTA *)ptMsg)->dwNew);
			break;
		case 164:
			SCmdSendCmdA4(ptClient, ((struct UNITMSGWORD *)ptMsg)->wValue);
			break;
		case 163:
			SCmdSendSkillEvent(ptClient, ((struct UNITMSGEVENT *)ptMsg)->bArg, ((struct UNITMSGEVENT *)ptMsg)->wArg1, ((struct UNITMSGEVENT *)ptMsg)->wArg2, ((struct UNITMSGEVENT *)ptMsg)->dwUnitType, ((struct UNITMSGEVENT *)ptMsg)->dwUnitId, ((struct UNITMSGEVENT *)ptMsg)->dwTargetType, ((struct UNITMSGEVENT *)ptMsg)->dwTargetId, ((struct UNITMSGEVENT *)ptMsg)->dwArg3, ((struct UNITMSGEVENT *)ptMsg)->dwArg4);
			break;
		case 165:
			SCmdSendSkillDone(ptClient, ((struct UNITMSGSKILLDONE *)ptMsg)->bUnitType, ((struct UNITMSGSKILLDONE *)ptMsg)->dwUnitId, ((struct UNITMSGSKILLDONE *)ptMsg)->wSkillId);
			break;
		case S2C_SKILL_TOGGLE:
			SCmdSendCurrentSkill(ptClient, (BYTE)hUnit->eType, hUnit->dwId, ((struct UNITMSGSKILL *)ptMsg)->bLeft, ((struct UNITMSGSKILL *)ptMsg)->wSkillId, ((struct UNITMSGSKILL *)ptMsg)->dwItemId);
			break;
		}
	}
}

void __fastcall SUnitMsgFreeQueue(UNIT *hUnit)
{
	struct UNITMSG *ptMsg;
	struct UNITMSG *ptFree;

	ptMsg = hUnit->ptMsgFirst;
	if (ptMsg)
	{
		do
		{
			ptFree = ptMsg;
			ptMsg = ptMsg->ptNext;
#line 816
			D2FREEPOOL(hUnit->pMemPool, ptFree);
		} while (ptMsg);
		hUnit->ptMsgLast = ptMsg;
		hUnit->ptMsgFirst = ptMsg;
	}
}
