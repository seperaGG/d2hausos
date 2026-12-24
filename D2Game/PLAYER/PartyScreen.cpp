#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PartyScreen.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../OBJECTS/objrgn.h"
#include "PartyScreen.h"
#include "Player.h"
#include "../UNIT/Party.h"
#include "../UNIT/Friendly.h"
#include "../UNIT/PlayerList.h"
#include "../UNIT/SUnit.h"

#define PARTY_MSG_CMD			90
#define PARTY_MSG_EVENT			7
#define PARTY_NONE				65535
#define PARTY_MIN_LEVEL			9
#define STAT_LEVEL				12
#define UNIT_PLAYER				0

typedef void (__fastcall *PFNGAMEUNITCALLBACK)(GAME *ptGame, UNIT *hUnit, void *pArg);

void __fastcall PartyScreenTellLeft(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenInviteEach(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenResetEach(GAME *ptGame, UNIT *hPlayer, void *pArg);
void __fastcall PartyScreenSendMsg(CLIENT *ptClient, DWORD dwUnitId, BYTE bKind);
DWORD __fastcall PlayerListGetHostileTick(UNIT *hPlayer, UNIT *hUnit);
void __fastcall PlayerListSetHostileTick(UNIT *hPlayer, UNIT *hUnit, DWORD dwTick);
void __fastcall PlrSaveSendEventMsg(UNIT *hUnit, BYTE bEvent, char *szName);

typedef void (__fastcall *PFNPARTYCOMMAND)(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult);
struct PARTYCOMMAND
{
	PFNPARTYCOMMAND	pfnProcess;
};
typedef struct PARTYCOMMAND PARTYCOMMAND;

void __fastcall PartyScreenOnCancel(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListGetState(hUnit, hTarget) == 4)
	{
		if (SUnitGetParty(hTarget) == PARTY_NONE)
			PlayerListSetState(hUnit, hTarget, 0);
		else
			PlayerListSetState(hUnit, hTarget, 1);
		if (SUnitGetParty(hUnit) == PARTY_NONE)
			PlayerListSetState(hTarget, hUnit, 0);
		else
			PlayerListSetState(hTarget, hUnit, 1);
		PartyScreenSendMsg(SUnitGetClient(hTarget), hUnit->dwId, 6);
	}
	PlayerListSendState(hUnit, hTarget);
	PlayerListSendState(hTarget, hUnit);
}

void __fastcall PartyScreenOnInvite(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (!PlayerListGetState(hUnit, hTarget))
	{
		PlayerListSetState(hUnit, hTarget, 4);
		PlayerListSetState(hTarget, hUnit, 2);
		PartyScreenSendMsg(SUnitGetClient(hTarget), hUnit->dwId, 5);
	}
	PlayerListSendState(hUnit, hTarget);
	PlayerListSendState(hTarget, hUnit);
}

void __fastcall PartyScreenOnLeave(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	WORD t79 = SUnitGetParty(hUnit);
	PartyForEach(ptGame, t79, PartyScreenTellLeft, hUnit);
	PartyRemovePlayer(ptGame, hUnit);
}
#line 173

void __fastcall PartyScreenTellLeft(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hLeaver;

	hLeaver = (UNIT *)pArg;
	if (hPlayer == hLeaver)
		return;
	PartyScreenSendMsg(SUnitGetClient(hPlayer), hLeaver->dwId, 9);
}

void __fastcall PartyScreenOnHostile(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, DWORD dwArg, int *pnResult)
{
	WORD wParty;
	BOOL fDeclared;
	DUNGEONROOM *dwRoom;

	dwRoom = (DUNGEONROOM *)UnitGetPathRoom(hUnit);
	if (!dwRoom || !DungeonRoomIsTown(dwRoom) || StatsUnitGetBaseValue(hUnit, STAT_LEVEL) < PARTY_MIN_LEVEL || StatsUnitGetBaseValue(hTarget, STAT_LEVEL) < PARTY_MIN_LEVEL)
	{
		*pnResult = 1;
		return;
	}
	PlayerListAdd(ptGame, hUnit, hTarget);
	PlayerListAdd(ptGame, hTarget, hUnit);
	if (PlayerListTestFlag(hUnit, hTarget, 8) == dwArg)
	{
		PlayerListSendFlags(ptGame, hUnit, hTarget);
		PlayerListSendFlags(ptGame, hTarget, hUnit);
		return;
	}
	if (!PlayerListTestFlag(hUnit, hTarget, 8) && StatsUnitGetValue(hTarget, STAT_LEVEL) < PARTY_MIN_LEVEL)
		return;
	fDeclared = FALSE;
	if (dwArg)
	{
		if (PlayerListGetHostileTick(hUnit, hTarget) > GetTickCount())
		{
			SUnitSetEvent(hUnit, 18, hUnit);
			PlrSaveSendEventMsg(hUnit, 16, NULL);
			PlayerListSendFlags(ptGame, hUnit, hTarget);
			PlayerListSendFlags(ptGame, hTarget, hUnit);
			return;
		}
		PlayerListSetHostileTick(hUnit, hTarget, GetTickCount() + 60000);
		wParty = SUnitGetParty(hTarget);
		if (wParty == PARTY_NONE)
		{
			FriendlySetHostile(ptGame, hUnit, hTarget);
			FriendlySetHostile(ptGame, hTarget, hUnit);
			PartyScreenSendMsg(SUnitGetClient(hTarget), hUnit->dwId, 3);
		}
		else if (StatsUnitGetBaseValue(hUnit, STAT_LEVEL) >= PARTY_MIN_LEVEL)
		{
			PartyForEach(ptGame, wParty, PartyScreenInviteEach, hUnit);
		}
		PlayerRemovePortal(ptGame, hUnit);
		fDeclared = TRUE;
	}
	else
	{
		FriendlyClearHostile(ptGame, hUnit, hTarget);
		PartyScreenSendMsg(SUnitGetClient(hTarget), hUnit->dwId, 4);
	}
	if (fDeclared)
	{
		wParty = SUnitGetParty(hUnit);
		if (wParty != PARTY_NONE && wParty == SUnitGetParty(hTarget))
		{
			wParty = SUnitGetParty(hUnit);
			PartyForEach(ptGame, wParty, PartyScreenTellLeft, hUnit);
			PartyRemovePlayer(ptGame, hUnit);
		}
	}
}

void __fastcall PartyScreenInviteEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hUnit;

	hUnit = (UNIT *)pArg;
	if (hUnit == hPlayer)
		return;
	if (StatsUnitGetBaseValue(hPlayer, STAT_LEVEL) < PARTY_MIN_LEVEL)
		return;
	FriendlySetHostile(ptGame, hUnit, hPlayer);
	FriendlySetHostile(ptGame, hPlayer, hUnit);
	PartyScreenSendMsg(SUnitGetClient(hPlayer), hUnit->dwId, 3);
}

void __fastcall PartyScreenReset(GAME *ptGame, UNIT *hUnit)
{
	SUnitForEachPlayer(ptGame, PartyScreenResetEach, hUnit);
}

void __fastcall PartyScreenResetEach(GAME *ptGame, UNIT *hPlayer, void *pArg)
{
	UNIT *hUnit;

	hUnit = (UNIT *)pArg;
	if (hPlayer == hUnit)
	{
		PlayerListSetState(hPlayer, hPlayer, 1);
		SCmdSendPlayerInfo(hPlayer, hPlayer);
		return;
	}
	PlayerListSetState(hPlayer, hUnit, 0);
	if (SUnitGetParty(hPlayer) == PARTY_NONE)
		PlayerListSetState(hUnit, hPlayer, 0);
	else
		PlayerListSetState(hUnit, hPlayer, 1);
	SCmdSendPlayerInfo(hPlayer, hUnit);
	SCmdSendPlayerInfo(hUnit, hPlayer);
}

static const PARTYCOMMAND sgcptPartyCommands[10] =
{
	{ NULL },
	{ PartyScreenOnLoot },
	{ PartyScreenOnHear },
	{ PartyScreenOnSquelch },
	{ PartyScreenOnHostile },
	{ NULL },
	{ PartyScreenOnInvite },
	{ PartyScreenOnCancel },
	{ PartyScreenOnAccept },
	{ PartyScreenOnLeave },
};

int __fastcall PartyScreenCommand(GAME *ptGame, UNIT *hUnit, int eCommand  , DWORD dwUnitId, DWORD dwArg)
{
	UNIT *hTarget;
	int nResult;

	nResult = 0;
	hTarget = SUnitFind(ptGame, UNIT_PLAYER, dwUnitId);
	if (hTarget && sgcptPartyCommands[eCommand].pfnProcess)
	{
#line 562
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgcptPartyCommands[eCommand].pfnProcess),
			"sgcptPartyCommands[eCommand].pfnProcess");
		sgcptPartyCommands[eCommand].pfnProcess(ptGame, hUnit, hTarget, dwArg, &nResult);
		if (nResult)
			return 3;
	}
	return 0;
}
