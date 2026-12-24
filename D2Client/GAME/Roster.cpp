#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\Roster.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static ROSTERINFO *sgptRoster = 0;
static ROSTERINFO *sgptRosterPending = 0;
static ROSTERGROUP *sgptRosterGroups = 0;

void __fastcall RosterAddPlayer(DWORD dwUnitId, DWORD dwClassId, char *pszName, WORD wLevel, WORD wParty, WORD wUnused6, DWORD dwButton, WORD wArg8, char *pszText, char *pszText2);
static BOOL __fastcall RosterHasOtherUnit(ROSTERINFO *ptRoster, DWORD dwId);
void __fastcall RosterSetLevelPartyButton(DWORD dwId, WORD wParty, WORD wLevel, WORD wUnused4, DWORD dwButton);
void __fastcall RosterRemovePlayer(DWORD dwUnitId);
void __fastcall RosterFreeEntries(void);
ROSTERINFO * __fastcall RosterGetNext(ROSTERINFO *ptRoster);
const char * __fastcall RosterGetName(ROSTERINFO *ptRoster);
static ROSTERINFO * __fastcall RosterSortListByName(ROSTERINFO *ptList);
static ROSTERINFO * __fastcall RosterSortListByKey(ROSTERINFO *ptList);
static ROSTERGROUP * __fastcall RosterFindGroup(WORD wParty);
static ROSTERGROUP * __fastcall RosterAddGroup(WORD wParty);
static void __fastcall RosterFreeGroups(void);
static void __fastcall RosterMoveEntriesToGroup(ROSTERGROUP *ptGroup);
static void __fastcall RosterSortGroupsByParty(void);
static void __fastcall RosterMoveOwnPartyFirst(DWORD dwId, WORD wParty);
static void __fastcall RosterSortGroupEntries(void);
static void __fastcall RosterMergeGroups(void);
static void __fastcall RosterMoveEntryToHead(DWORD dwId);
void RosterSort(void);
void __fastcall RosterSetSortKey(DWORD dwId, WORD wSortKey);
int __fastcall RosterGetSortKey(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetLevel(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetClass(ROSTERINFO *ptRoster);
ROSTERINFO * __fastcall RosterFindEntry(DWORD dwId);
WORD __fastcall RosterGetSharedParty(ROSTERINFO *ptRoster);
WORD __fastcall RosterGetUnitParty(UNIT *ptUnit);
DWORD __fastcall RosterTestLootAllowed(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestHearOff(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestSquelched(ROSTERINFO *ptRoster);
DWORD __fastcall RosterTestHostileToEntry(ROSTERINFO *ptRoster);
DWORD __fastcall RosterGetButton(ROSTERINFO *ptRoster);
void __fastcall RosterToggleLootAllowed(ROSTERINFO *ptRoster);
void __fastcall RosterToggleHearOff(ROSTERINFO *ptRoster);
void __fastcall RosterToggleSquelched(ROSTERINFO *ptRoster);
void __fastcall RosterOnButtonPressed(ROSTERINFO *ptRoster);
void __fastcall RosterLeaveParty(void);
void __fastcall RosterToggleHostile(ROSTERINFO *ptRoster);
BOOL __fastcall RosterTestHostileBetween(DWORD dwId, DWORD dwId2);
DWORD __fastcall RosterGetUnitId(ROSTERINFO *ptRoster);
void __fastcall RosterSetLifeAndLevelId(DWORD dwId, DWORD dwLifePercent, WORD wLevelId);
void __fastcall RosterSetPosition(DWORD dwId, DWORD dwX, DWORD dwY);
DWORD __fastcall RosterGetLife(DWORD dwId);
BOOL __fastcall RosterTestNotSquelched(DWORD dwId);
void __fastcall RosterGetPosition(ROSTERINFO *ptRoster, DWORD *pdwArg2, DWORD *pdwArg3);
DWORD __fastcall RosterGetLevelId(ROSTERINFO *ptRoster);
const char * __fastcall RosterGetNameById(DWORD dwId);
const char * __fastcall RosterGetPlayerName(UNIT *hPlayer);
void __fastcall RosterSetBoundIds(DWORD dwId, DWORD dwObjectIdA, DWORD dwObjectIdB);
const char * __fastcall RosterFindNameByBoundId(DWORD dwId);
BOOL __fastcall RosterTestPartyMate(UNIT *ptUnit);
PLAYERLISTINFO * __fastcall RosterGetPlayerList(DWORD dwId);
void __fastcall RosterSetParty(DWORD dwId, WORD wParty);
void __fastcall RosterSetButton(DWORD dwId, BYTE bButton);
void __fastcall RosterAddPlayerListEntry(DWORD dwId, DWORD dwId2, WORD wValue);
void __fastcall RosterAddOtherUnit(DWORD dwId, DWORD dwId2);
void __fastcall RosterRemoveOtherUnit(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestSelfOrLootAllowed(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestSameParty(DWORD dwId, DWORD dwId2);
BOOL __fastcall RosterTestAnyHostileToOwn(void);
BOOL __fastcall RosterTestEntryHostileToOwn(ROSTERINFO *ptRoster);
void __fastcall RosterSetLife(DWORD dwId, BYTE bLife);
int __fastcall RosterGetLifeNotOwn(DWORD dwId);
static inline void RosterSetTexts(ROSTERINFO *ptRoster, char *pszName, char *pszText, char *pszText2)
{
	strcpy(ptRoster->szBracedText, pszText);
	strcpy(ptRoster->field_4a, pszText2);
	if (*pszText)
		sprintf(ptRoster->szDisplayName, "%s {%s}", pszName, pszText);
	else
		strcpy(ptRoster->szDisplayName, pszName);
}

static inline ROSTERINFO *RosterFindPlayerEntry(DWORD dwUnitId, char *pszName)
{
	ROSTERINFO *ptRoster;

	for (ptRoster = sgptRoster; ptRoster; ptRoster = ptRoster->ptNext)
		if (ptRoster->dwUnitId == dwUnitId || !strcmp(ptRoster->szName, pszName))
			return ptRoster;
	return NULL;
}

static void RosterFillNewEntry(ROSTERINFO *ptRoster, DWORD dwUnitId, DWORD dwClassId, char *pszName, WORD wLevel, WORD wParty, DWORD dwButton, WORD wArg8, char *pszText, char *pszText2)
{
	ptRoster->ptPlayerList = PlayerListCreate();
	strcpy(ptRoster->szName, pszName);
	ptRoster->dwUnitId = dwUnitId;
	ptRoster->nClassId = (int)dwClassId;
	ptRoster->wLevel = wLevel;
	ptRoster->wParty = wParty;
	ptRoster->eButton = dwButton;
	ptRoster->field_44 = wArg8;
	RosterSetTexts(ptRoster, pszName, pszText, pszText2);
}

void __fastcall RosterAddPlayer(DWORD dwUnitId, DWORD dwClassId, char *pszName, WORD wLevel, WORD wParty, WORD wUnused6, DWORD dwButton, WORD wArg8, char *pszText, char *pszText2)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptWait = sgptRosterPending;
	ROSTERINFO *ptPrev = NULL;
	int i;

#line 176
	D2ASSERT(dwUnitId != INVALID_PLAYER_ID);
	ptRoster = RosterFindPlayerEntry(dwUnitId, pszName);
	if (ptRoster)
	{
		strcpy(ptRoster->szName, pszName);
		ptRoster->dwUnitId = dwUnitId;
		ptRoster->nClassId = (int)dwClassId;
		ptRoster->wLevel = wLevel;
		ptRoster->wParty = wParty;
		ptRoster->eButton = dwButton;
		ptRoster->field_44 = wArg8;
		RosterSetTexts(ptRoster, pszName, pszText, pszText2);
		RosterSort();
		UIPartyRebuildRows();
		return;
	}
	while (ptWait)
	{
		if (ptWait->dwUnitId == dwUnitId)
		{
			ptRoster = ptWait;
			ptWait = NULL;
		}
		else
		{
			ptPrev = ptWait;
			ptWait = ptWait->ptNext;
		}
	}
	if (ptRoster)
	{
		if (ptPrev)
			ptPrev->ptNext = ptRoster->ptNext;
		else
			sgptRosterPending = ptRoster->ptNext;
		ptRoster->ptNext = NULL;
	}
	else
	{
#line 213
		ptRoster = (ROSTERINFO *)D2ALLOC2(sizeof(ROSTERINFO));
		for (i = 0; i < (int)(sizeof(ROSTERINFO) / sizeof(DWORD)); i++)
			((DWORD *)ptRoster)[i] = 0;
	}
	RosterFillNewEntry(ptRoster, dwUnitId, dwClassId, pszName, wLevel, wParty, dwButton, wArg8, pszText, pszText2);
	ptRoster->ptNext = sgptRoster;
	sgptRoster = ptRoster;
	RosterSort();
	UIPartyRebuildRows();
}

static BOOL __fastcall RosterHasOtherUnit(ROSTERINFO *ptRoster, DWORD dwId)
{
	ROSTERBODY *ptBody;

	for (ptBody = ptRoster->ptBodyList; ptBody; ptBody = ptBody->ptNext)
		if (ptBody->dwUnitId == dwId)
			return TRUE;
	return FALSE;
}

void __fastcall RosterSetLevelPartyButton(DWORD dwId, WORD wParty, WORD wLevel, WORD wUnused4, DWORD dwButton)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster || RosterHasOtherUnit(ptRoster, dwId))
		return;
	ptRoster->wParty = wParty;
	ptRoster->wLevel = wLevel;
	ptRoster->eButton = dwButton;
	RosterPetsUpdateAllFlags();
	RosterSort();
	UIPartyRebuildRows();
}

static inline void RosterFreeLists(ROSTERINFO *ptRoster)
{
	ROSTERBODY *ptBody;
	ROSTERBODY *ptNext;

	PlayerListDestroy(ptRoster->ptPlayerList);
	ptRoster->ptPlayerList = NULL;
	ptBody = ptRoster->ptBodyList;
	while (ptBody)
	{
		ptNext = ptBody->ptNext;
#line 269
		D2FREE2(ptBody);
		ptBody = ptNext;
	}
	ptRoster->ptBodyList = NULL;
}

void __fastcall RosterRemovePlayer(DWORD dwUnitId)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptPrev = NULL;

	ptRoster = sgptRoster;
#line 286
	D2WARN(dwUnitId != INVALID_PLAYER_ID);
	while (ptRoster)
	{
		if (ptRoster->dwUnitId == dwUnitId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptRoster->ptNext;
			else
				sgptRoster = ptRoster->ptNext;
			RosterFreeLists(ptRoster);
#line 302
			D2FREE2(ptRoster);
			break;
		}
		ptPrev = ptRoster;
		ptRoster = ptRoster->ptNext;
		if (!ptRoster)
			break;
	}
	RosterSort();
	UIPartyRebuildRows();
}

void __fastcall RosterFreeEntries(void)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptNext;

	ptRoster = sgptRoster;
	while (ptRoster)
	{
		ptNext = ptRoster->ptNext;
		RosterFreeLists(ptRoster);
#line 330
		D2FREE2(ptRoster);
		ptRoster = ptNext;
	}
	sgptRoster = NULL;
	ptRoster = sgptRosterPending;
	while (ptRoster)
	{
		ptNext = ptRoster->ptNext;
		RosterFreeLists(ptRoster);
#line 342
		D2FREE2(ptRoster);
		ptRoster = ptNext;
	}
	sgptRosterPending = NULL;
}

ROSTERINFO * __fastcall RosterGetNext(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return ptRoster->ptNext;
	return sgptRoster;
}

const char * __fastcall RosterGetName(ROSTERINFO *ptRoster)
{
#line 369
	D2WARN(ptRoster);
	return ptRoster->szDisplayName;
}

static ROSTERINFO * __fastcall RosterSortListByName(ROSTERINFO *ptList)
{
	ROSTERINFO *ptSorted = NULL;
	ROSTERINFO *ptThis;
	ROSTERINFO *ptAt;
	ROSTERINFO *ptPrev;

	for (ptThis = ptList; ptThis; ptThis = ptList)
	{
		ptList = ptList->ptNext;
		ptPrev = NULL;
		for (ptAt = ptSorted; ptAt; ptAt = ptAt->ptNext)
		{
			if (strcmp(ptThis->szName, ptAt->szName) < 0)
				break;
			ptPrev = ptAt;
		}
		if (ptPrev)
		{
			ptThis->ptNext = ptPrev->ptNext;
			ptPrev->ptNext = ptThis;
		}
		else
		{
			ptThis->ptNext = ptSorted;
			ptSorted = ptThis;
		}
	}
	return ptSorted;
}

void __fastcall RosterSortByName(void)
{
	sgptRoster = RosterSortListByName(sgptRoster);
}
static ROSTERINFO * __fastcall RosterSortListByKey(ROSTERINFO *ptList)
{
	ROSTERINFO *ptSorted = NULL;
	ROSTERINFO *ptThis;
	ROSTERINFO *ptAt;
	ROSTERINFO *ptPrev;

	for (ptThis = ptList; ptThis; ptThis = ptList)
	{
		ptList = ptList->ptNext;
		ptPrev = NULL;
		for (ptAt = ptSorted; ptAt; ptAt = ptAt->ptNext)
		{
			if (ptThis->nSortKey > ptAt->nSortKey)
				break;
			ptPrev = ptAt;
		}
		if (ptPrev)
		{
			ptThis->ptNext = ptPrev->ptNext;
			ptPrev->ptNext = ptThis;
		}
		else
		{
			ptThis->ptNext = ptSorted;
			ptSorted = ptThis;
		}
	}
	return ptSorted;
}

void __fastcall RosterSortByKey(void)
{
	sgptRoster = RosterSortListByKey(sgptRoster);
}
static ROSTERGROUP * __fastcall RosterFindGroup(WORD wParty)
{
	ROSTERGROUP *ptGroup;

	for (ptGroup = sgptRosterGroups; ptGroup; ptGroup = ptGroup->ptNext)
		if (ptGroup->wParty == wParty)
			return ptGroup;
	return NULL;
}

static ROSTERGROUP * __fastcall RosterAddGroup(WORD wParty)
{
	ROSTERGROUP *ptGroup = RosterFindGroup(wParty);

	if (!ptGroup)
	{
#line 505
		ptGroup = (ROSTERGROUP *)D2ALLOC2(sizeof(ROSTERGROUP));
		memset(ptGroup, 0, sizeof(ROSTERGROUP));
		ptGroup->wParty = wParty;
		ptGroup->ptNext = sgptRosterGroups;
		sgptRosterGroups = ptGroup;
	}
	return ptGroup;
}

static void __fastcall RosterFreeGroups(void)
{
	ROSTERGROUP *ptGroup;
	ROSTERGROUP *ptNext;

	ptGroup = sgptRosterGroups;
	while (ptGroup)
	{
		ptNext = ptGroup->ptNext;
#line 556
		D2FREE2(ptGroup);
		ptGroup = ptNext;
	}
	sgptRosterGroups = NULL;
}

static void __fastcall RosterMoveEntriesToGroup(ROSTERGROUP *ptGroup)
{
	ROSTERINFO *ptRoster = sgptRoster;
	ROSTERINFO *ptPrev = NULL;
	ROSTERINFO *ptThis;

	while (ptRoster)
	{
		if (ptRoster->wParty == ptGroup->wParty)
		{
			ptThis = ptRoster;
			ptRoster = ptRoster->ptNext;
			if (ptPrev)
				ptPrev->ptNext = ptRoster;
			else
				sgptRoster = ptRoster;
			ptThis->ptNext = ptGroup->ptRosterList;
			ptGroup->ptRosterList = ptThis;
		}
		else
		{
			ptPrev = ptRoster;
			ptRoster = ptRoster->ptNext;
		}
	}
}

static void __fastcall RosterSortGroupsByParty(void)
{
	ROSTERGROUP *ptList = sgptRosterGroups;
	ROSTERGROUP *ptSorted = NULL;
	ROSTERGROUP *ptThis;
	ROSTERGROUP *ptAt;
	ROSTERGROUP *ptPrev;

	for (ptThis = ptList; ptThis; ptThis = ptList)
	{
		ptList = ptList->ptNext;
		ptPrev = NULL;
		for (ptAt = ptSorted; ptAt; ptAt = ptAt->ptNext)
		{
			if (ptThis->wParty < ptAt->wParty)
				break;
			ptPrev = ptAt;
		}
		if (ptPrev)
		{
			ptThis->ptNext = ptPrev->ptNext;
			ptPrev->ptNext = ptThis;
		}
		else
		{
			ptThis->ptNext = ptSorted;
			ptSorted = ptThis;
		}
	}
	sgptRosterGroups = ptSorted;
}

static void __fastcall RosterMoveOwnPartyFirst(DWORD dwId, WORD wParty)
{
	ROSTERGROUP *ptGroup = sgptRosterGroups;
	ROSTERGROUP *ptPrev = NULL;
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptBefore = NULL;

	if (wParty == 65535)
		return;
	while (1)
	{
		if (!ptGroup)
			break;
		if (ptGroup->wParty == wParty)
		{
			if (ptPrev)
			{
				ptPrev->ptNext = ptGroup->ptNext;
				ptGroup->ptNext = sgptRosterGroups;
				sgptRosterGroups = ptGroup;
			}
			ptRoster = ptGroup->ptRosterList;
			while (1)
			{
				if (!ptRoster)
					break;
				if (ptRoster->dwUnitId == dwId)
				{
					if (ptBefore)
					{
						ptBefore->ptNext = ptRoster->ptNext;
						ptRoster->ptNext = ptGroup->ptRosterList;
						ptGroup->ptRosterList = ptRoster;
					}
					break;
				}
				ptBefore = ptRoster;
				ptRoster = ptRoster->ptNext;
			}
			break;
		}
		ptPrev = ptGroup;
		ptGroup = ptGroup->ptNext;
	}
}

static void __fastcall RosterSortGroupEntries(void)
{
	ROSTERGROUP *ptGroup;

	for (ptGroup = sgptRosterGroups; ptGroup; ptGroup = ptGroup->ptNext)
	{
		if (EnvTestFlagsSecondBit())
			ptGroup->ptRosterList = RosterSortListByKey(ptGroup->ptRosterList);
		else
			ptGroup->ptRosterList = RosterSortListByName(ptGroup->ptRosterList);
	}
	RosterSortGroupsByParty();
}

static void __fastcall RosterMergeGroups(void)
{
	ROSTERGROUP *ptGroup;
	ROSTERINFO *ptTail = NULL;

	for (ptGroup = sgptRosterGroups; ptGroup; ptGroup = ptGroup->ptNext)
	{
		if (ptTail)
			ptTail->ptNext = ptGroup->ptRosterList;
		else
		{
			sgptRoster = ptGroup->ptRosterList;
			ptTail = ptGroup->ptRosterList;
		}
		ptGroup->ptRosterList = NULL;
		if (ptTail)
			while (ptTail->ptNext)
				ptTail = ptTail->ptNext;
	}
}

static void __fastcall RosterMoveEntryToHead(DWORD dwId)
{
	ROSTERINFO *ptRoster;
	ROSTERINFO *ptPrev = NULL;

	for (ptRoster = sgptRoster; ptRoster; ptRoster = ptRoster->ptNext)
	{
		if (ptRoster->dwUnitId == dwId && ptPrev)
		{
			ptPrev->ptNext = ptRoster->ptNext;
			ptRoster->ptNext = sgptRoster;
			sgptRoster = ptRoster;
		}
		ptPrev = ptRoster;
	}
}

static void RosterGroupByParty(void)
{
	ROSTERINFO *ptHead;
	ROSTERGROUP *ptGroup;
	WORD wParty;

	for (ptHead = sgptRoster; ptHead; ptHead = sgptRoster)
	{
		wParty = ptHead->wParty;
		ptGroup = RosterAddGroup(wParty);
		RosterMoveEntriesToGroup(ptGroup);
	}
}

void RosterSort(void)
{
	UNIT *ptPlayer = UnitGetPlayer();
	int nId = ptPlayer->dwId;
	ROSTERINFO *ptOwn = RosterFindEntry(nId);
	WORD wParty;

	if (ptOwn)
		wParty = ptOwn->wParty;
	else
		wParty = 65535;
	RosterGroupByParty();
	RosterSortGroupEntries();
	RosterMoveOwnPartyFirst(nId, wParty);
	RosterMergeGroups();
	RosterFreeGroups();
	if (wParty != 65535)
		return;
	RosterMoveEntryToHead(nId);
}

void __fastcall RosterSetSortKey(DWORD dwId, WORD wSortKey)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	if (wSortKey & 32768)
		ptRoster->nSortKey = wSortKey - 65536;
	else
		ptRoster->nSortKey = wSortKey;
	RosterSort();
	UIPartyRebuildRows();
}

WORD __fastcall RosterGetTrailingWord(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return 0;
	return ptRoster->field_44;
}

char * __fastcall RosterGetFirstText(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return NULL;
	return ptRoster->szBracedText;
}

char * __fastcall RosterGetSecondText(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return NULL;
	return ptRoster->field_4a;
}
int __fastcall RosterGetSortKey(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return 0;
	return ptRoster->nSortKey;
}

DWORD __fastcall RosterGetLevel(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return ptRoster->wLevel;
	return 0;
}

DWORD __fastcall RosterGetClass(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return (DWORD)ptRoster->nClassId;
	return 0;
}

ROSTERINFO * __fastcall RosterFindEntry(DWORD dwId)
{
	ROSTERINFO *ptRoster = sgptRoster;

	if (dwId == INVALID_PLAYER_ID)
		return NULL;
	for (; ptRoster; ptRoster = ptRoster->ptNext)
	{
		if (ptRoster->dwUnitId == dwId)
			return ptRoster;
		if (RosterHasOtherUnit(ptRoster, dwId))
			return ptRoster;
	}
	return NULL;
}

WORD __fastcall RosterGetSharedParty(ROSTERINFO *ptRoster)
{
	ROSTERINFO *ptAt = sgptRoster;
	int nCount = 0;

	if (!ptRoster || !ptAt)
		return 65535;
	for (; ptAt; ptAt = ptAt->ptNext)
		if (ptAt->wParty == ptRoster->wParty)
			nCount++;
	if (nCount > 1)
		return ptRoster->wParty;
	return 65535;
}

WORD __fastcall RosterGetUnitParty(UNIT *ptUnit)
{
	ROSTERINFO *ptRoster;

	if (ptUnit) {
		ptRoster = RosterFindEntry(ptUnit->dwId);
		if (!ptRoster)
			return 65535;
		return ptRoster->wParty; }
	return 65535;
}

DWORD __fastcall RosterTestLootAllowed(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 1);
	return 0;
}

DWORD __fastcall RosterTestHearOff(ROSTERINFO *ptRoster)
{
	if (ptRoster) {
		return PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 2); }
	return 0;
}

DWORD __fastcall RosterTestSquelched(ROSTERINFO *ptRoster)
{
	if (ptRoster) {
		return PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 4); }
	return 0;
}

DWORD __fastcall RosterTestHostileToEntry(ROSTERINFO *ptRoster)
{
	if (ptRoster && PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 8))
		return 1;
	return 0;
}

DWORD __fastcall RosterGetButton(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return ptRoster->eButton;
	return 1;
}

static void RosterToggleFlag(ROSTERINFO *ptRoster, WORD wFlag)
{
	DWORD dwOwn = UnitGetPlayer()->dwId;
	BOOL fSet;

	PlayerListAddPlayer(dwOwn, ptRoster->dwUnitId);
	fSet = !PlayerListGetFlagsMasked(dwOwn, ptRoster->dwUnitId, wFlag);
	PlayerListSetFlags(dwOwn, ptRoster->dwUnitId, wFlag, fSet);
}

void __fastcall RosterToggleLootAllowed(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return;
	RosterToggleFlag(ptRoster, 1);
	MsgSendPartyCommandFlag(1, ptRoster->dwUnitId, PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 1));
}

void __fastcall RosterToggleHearOff(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return;
	RosterToggleFlag(ptRoster, 2);
	MsgSendPartyCommandFlag(2, ptRoster->dwUnitId, PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 2));
}

void __fastcall RosterToggleSquelched(ROSTERINFO *ptRoster)
{
	if (!ptRoster)
		return;
	RosterToggleFlag(ptRoster, 4);
	MsgSendPartyCommandFlag(3, ptRoster->dwUnitId, PlayerListGetFlagsMasked(UnitGetPlayer()->dwId, ptRoster->dwUnitId, 4));
}

void __fastcall RosterOnButtonPressed(ROSTERINFO *ptRoster)
{
	int bMsg = 0;

	if (!ptRoster)
		return;
	switch (ptRoster->eButton)
	{
	case 0:
		ptRoster->eButton = 4;
		bMsg = 6;
		break;
	case PARTYBUTTON_NONE:
#line 1213
		D2ASSERT(ptRoster->eButton != PARTYBUTTON_NONE);
	case 2:
		ptRoster->eButton = 1;
		bMsg = 8;
		break;
	case 4:
		ptRoster->eButton = 0;
		bMsg = 7;
		break;
	case 3:
		ptRoster->eButton = 1;
		bMsg = 9;
		break;
	}
	MsgSendPartyCommand(bMsg, ptRoster->dwUnitId);
	RosterSort();
	UIPartyRebuildRows();
}

static inline ROSTERINFO *RosterLeave(void)
{
	ROSTERINFO *ptRoster = RosterFindEntry(UnitGetPlayer()->dwId);

#line 1251
	D2ASSERT(ptRoster);
	ptRoster->wParty = 65535;
	ptRoster->eButton = 1;
	RosterSort();
	UIPartyRebuildRows();
	return ptRoster;
}

void __fastcall RosterLeaveParty(void)
{
	ROSTERINFO *ptRoster = RosterLeave();

	MsgSendPartyCommand(9, ptRoster->dwUnitId);
}

static inline ROSTERINFO *RosterOwn(void)
{
	ROSTERINFO *ptRoster = RosterFindEntry(UnitGetPlayer()->dwId);

#line 114
	D2ASSERT(ptRoster);
	return ptRoster;
}

void __fastcall RosterToggleHostile(ROSTERINFO *ptRoster)
{
	DWORD dwOwn = UnitGetPlayer()->dwId;

	if (!ptRoster)
		return;
	if (!PlayerListGetFlagsMasked(dwOwn, ptRoster->dwUnitId, 8) && ptRoster->wLevel < 9)
		return;
	RosterToggleFlag(ptRoster, 8);
	MsgSendPartyCommandFlag(4, ptRoster->dwUnitId, PlayerListGetFlagsMasked(dwOwn, ptRoster->dwUnitId, 8));
	if (!PlayerListGetFlagsMasked(dwOwn, ptRoster->dwUnitId, 8))
		return;
	if (ptRoster->wParty == 65535)
		return;
	if (RosterOwn()->wParty != ptRoster->wParty)
		return;
	RosterLeave();
}

BOOL __fastcall RosterTestHostileBetween(DWORD dwId, DWORD dwId2)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);
	ROSTERINFO *ptOther = RosterFindEntry(dwId2);

	if (!ptRoster || !ptOther)
		return TRUE;
	if (ptRoster->wParty == ptOther->wParty && ptRoster->wParty != 65535)
		return FALSE;
	return PlayerListGetFlagsMasked(ptRoster->dwUnitId, ptOther->dwUnitId, 8) != 0;
}

DWORD __fastcall RosterGetUnitId(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return ptRoster->dwUnitId;
	return INVALID_PLAYER_ID;
}

void __fastcall RosterSetLifeAndLevelId(DWORD dwId, DWORD dwLifePercent, WORD wLevelId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	ptRoster->dwLifePercent = dwLifePercent;
	ptRoster->dwLevelId = wLevelId;
	RosterSort();
	UIPartyRebuildRows();
}

void __fastcall RosterSetPosition(DWORD dwId, DWORD dwX, DWORD dwY)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	ptRoster->dwX = dwX;
	ptRoster->dwY = dwY;
}

BOOL __fastcall RosterTestOwnParty(ROSTERINFO *ptRoster)
{
	if (ptRoster && ptRoster->wParty != 65535 && FriendlyGetUnitParty(UnitGetPlayer()) == ptRoster->wParty)
		return TRUE;
	return FALSE;
}
DWORD __fastcall RosterGetLife(DWORD dwId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (ptRoster)
		return ptRoster->dwLifePercent;
	return 0;
}

BOOL __fastcall RosterTestNotSquelched(DWORD dwId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (ptRoster)
		return !RosterTestSquelched(ptRoster);
	return TRUE;
}

void __fastcall RosterGetPosition(ROSTERINFO *ptRoster, DWORD *pdwArg2, DWORD *pdwArg3)
{
	if (ptRoster)
	{
		*pdwArg2 = ptRoster->dwX;
		*pdwArg3 = ptRoster->dwY;
		return;
	}
	*pdwArg2 = 0;
	*pdwArg3 = 0;
}

DWORD __fastcall RosterGetLevelId(ROSTERINFO *ptRoster)
{
	if (ptRoster)
		return ptRoster->dwLevelId;
	return 0;
}

const char * __fastcall RosterGetNameById(DWORD dwId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (ptRoster)
		return ptRoster->szDisplayName;
	return NULL;
}

const char * __fastcall RosterGetPlayerName(UNIT *hPlayer)
{
	ROSTERINFO *ptRoster;
	PLRINFO *ptPlayerInfo;

#line 1489
	D2ASSERT(hPlayer);
#line 1490
	D2ASSERT(UnitGetType (hPlayer) == UNIT_PLAYER);
	ptRoster = RosterFindEntry(hPlayer->dwId);
	if (!(ptRoster)) {
		ptPlayerInfo = (PLRINFO *)UnitGetPlrInfo(hPlayer);
#line 1499
		D2ASSERT(ptPlayerInfo);
		return ptPlayerInfo->szName; }
	return ptRoster->szDisplayName;
}

void __fastcall RosterSetBoundIds(DWORD dwId, DWORD dwObjectIdA, DWORD dwObjectIdB)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	ptRoster->dwObjectIdA = dwObjectIdA;
	ptRoster->dwObjectIdB = dwObjectIdB;
}

const char * __fastcall RosterFindNameByBoundId(DWORD dwId)
{
	ROSTERINFO *ptRoster;

	for (ptRoster = sgptRoster; ptRoster; ptRoster = ptRoster->ptNext)
		if (ptRoster->dwObjectIdA == dwId || ptRoster->dwObjectIdB == dwId)
			return ptRoster->szDisplayName;
	return NULL;
}

BOOL __fastcall RosterTestPartyMate(UNIT *ptUnit)
{
	ROSTERINFO *ptRoster = sgptRoster;
	DWORD dwId = ptUnit->dwId;
	WORD wParty = FriendlyGetUnitParty(ptUnit);

	if (wParty == 65535)
		return FALSE;
	for (; ptRoster; ptRoster = ptRoster->ptNext)
		if (ptRoster->wParty == wParty && ptRoster->dwUnitId != dwId)
			return TRUE;
	return FALSE;
}

PLAYERLISTINFO * __fastcall RosterGetPlayerList(DWORD dwId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (ptRoster)
		return ptRoster->ptPlayerList;
	return NULL;
}

void __fastcall RosterSetParty(DWORD dwId, WORD wParty)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	ptRoster->wParty = wParty;
	RosterSort();
	UIPartyRebuildRows();
}

void __fastcall RosterSetButton(DWORD dwId, BYTE bButton)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (!ptRoster)
		return;
	ptRoster->eButton = bButton;
	UIPartyRebuildRows();
}

void __fastcall RosterAddPlayerListEntry(DWORD dwId, DWORD dwId2, WORD wValue)
{
	if (!RosterFindEntry(dwId))
		return;
	PlayerListAddPlayer(dwId, dwId2);
	PlayerListSetFlagsWord(dwId, dwId2, wValue);
	UIPartyRebuildRows();
	if (dwId2 == UnitGetPlayer()->dwId)
		RosterPetsUpdateFlagsOfLeaver(dwId);
}

void __fastcall RosterAddOtherUnit(DWORD dwId, DWORD dwId2)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);
	ROSTERBODY *ptBody;
	int i;

	if (!ptRoster)
	{
#line 1660
		ptRoster = (ROSTERINFO *)D2ALLOC2(sizeof(ROSTERINFO));
#line 1661
		D2ASSERT(ptRoster);
		for (i = 0; i < (int)(sizeof(ROSTERINFO) / sizeof(DWORD)); i++)
			((DWORD *)ptRoster)[i] = 0;
		ptRoster->dwUnitId = dwId;
		ptRoster->ptNext = sgptRosterPending;
		sgptRosterPending = ptRoster;
	}
	if (RosterHasOtherUnit(ptRoster, dwId2))
		return;
#line 1677
	ptBody = (ROSTERBODY *)D2ALLOC2(sizeof(ROSTERBODY));
#line 1678
	D2ASSERT(ptBody);
	memset(ptBody, 0, sizeof(ROSTERBODY));
	ptBody->dwUnitId = dwId2;
	ptBody->ptNext = ptRoster->ptBodyList;
	ptRoster->ptBodyList = ptBody;
}

void __fastcall RosterRemoveOtherUnit(DWORD dwId, DWORD dwId2)
{
	ROSTERBODY *ptPrev = NULL;
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);
	ROSTERBODY *ptBody;

	if (!ptRoster)
		return;
	for (ptBody = ptRoster->ptBodyList; ptBody; ptBody = ptBody->ptNext)
	{
		if (ptBody->dwUnitId == dwId2)
		{
			if (ptPrev)
				ptPrev->ptNext = ptBody->ptNext;
			else
				ptRoster->ptBodyList = ptBody->ptNext;
#line 1715
			D2FREE2(ptBody);
			return;
		}
		ptPrev = ptBody;
	}
}

BOOL __fastcall RosterTestSelfOrLootAllowed(DWORD dwId, DWORD dwId2)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId2);

	if (ptRoster) {
		if (dwId == ptRoster->dwUnitId)
			return TRUE;
		if (PlayerListGetFlagsMasked(ptRoster->dwUnitId, dwId, 1) != 0)
			return TRUE; }
	return FALSE;
}

BOOL __fastcall RosterTestSameParty(DWORD dwId, DWORD dwId2)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);
	ROSTERINFO *ptOther = RosterFindEntry(dwId2);

	if (ptRoster && ptOther && ptRoster->wParty == ptOther->wParty && ptRoster->wParty != 65535)
		return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestAnyHostileToOwn(void)
{
	ROSTERINFO *ptRoster = sgptRoster;
	DWORD dwOwn = UnitGetPlayer()->dwId;

	for (; ptRoster; ptRoster = ptRoster->ptNext)
		if (PlayerListGetFlagsMasked(ptRoster->dwUnitId, dwOwn, 8))
			return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestEntryHostileToOwn(ROSTERINFO *ptRoster)
{
	UNIT *ptPlayer = UnitGetPlayer();

	if (ptRoster && ptPlayer && PlayerListGetFlagsMasked(ptRoster->dwUnitId, ptPlayer->dwId, 8))
		return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestOwnHostileToEntry(ROSTERINFO *ptRoster)
{
	UNIT *ptPlayer = UnitGetPlayer();

	if (ptRoster && ptPlayer && PlayerListGetFlagsMasked(ptPlayer->dwId, ptRoster->dwUnitId, 8))
		return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestEntryLootToOwn(ROSTERINFO *ptRoster)
{
	UNIT *ptPlayer = UnitGetPlayer();

	if (ptRoster && ptPlayer && PlayerListGetFlagsMasked(ptRoster->dwUnitId, ptPlayer->dwId, 1))
		return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestOwnLootToEntry(ROSTERINFO *ptRoster)
{
	UNIT *ptPlayer = UnitGetPlayer();

	if (ptRoster && ptPlayer && PlayerListGetFlagsMasked(ptPlayer->dwId, ptRoster->dwUnitId, 1))
		return TRUE;
	return FALSE;
}

BOOL __fastcall RosterTestEntryMale(ROSTERINFO *ptRoster)
{
	if (ptRoster)
	{
		switch (ptRoster->nClassId)
		{
		case 0:
		case 1:
		case 6:
			return FALSE;
		}
	}
	return TRUE;
}

void __fastcall RosterSetLife(DWORD dwId, BYTE bLife)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (ptRoster)
		ptRoster->dwLifePercent = bLife;
}

int __fastcall RosterGetLifeNotOwn(DWORD dwId)
{
	ROSTERINFO *ptRoster = RosterFindEntry(dwId);

	if (dwId != UnitGetPlayer()->dwId && ptRoster)
		return (int)ptRoster->dwLifePercent;
	return 0;
}
