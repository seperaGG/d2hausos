#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\GAME\\RosterPets.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

static ROSTERPET *sgptRosterPets;

void __fastcall RosterPetsFreeAll(void);
void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass);
void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs);
void __fastcall RosterPetsRemove(DWORD dwId);
int __fastcall RosterPetsGetOwnerRelation(DWORD dwId);
ROSTERPETARGS * __fastcall RosterPetsFindInfo(DWORD dwId);
BOOL __fastcall RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther);
DWORD __fastcall RosterPetsCalcKindCount(UNIT *ptUnit, DWORD dwKind);
DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind);
static ROSTERPET *RosterPetsFindPet(DWORD dwUnitId);
BOOL __fastcall RosterPetsTestHasPet(UNIT *ptUnit);
void __fastcall RosterPetsUpdateAllFlags(void);
void __fastcall RosterPetsSetLifeAndWord(DWORD dwId, DWORD dwLife, WORD wLevelId);
DWORD __fastcall RosterPetsGetLife(DWORD dwId);
void __fastcall RosterPetsGetUnsetDwords(DWORD dwId, DWORD *pdwArg2, DWORD *pdwArg3);
DWORD __fastcall RosterPetsGetWord(DWORD dwId);
DWORD __fastcall RosterPetsGetClass(DWORD dwId);
DWORD __fastcall RosterPetsGetOwnerId(DWORD dwId);
DWORD __fastcall RosterPetsGetKind(DWORD dwId);
DWORD __fastcall RosterPetsTestHostileToPlayer(UNIT *ptUnit);
void __fastcall RosterPetsUpdateFlagsOfLeaver(DWORD dwId);

void __fastcall RosterPetsFreeAll(void)
{
	ROSTERPET *ptPet = sgptRosterPets;
	ROSTERPET *ptNext;

	if (ptPet)
	{
		do
		{
			ptNext = ptPet->ptNext;
#line 46
			D2FREE2(ptPet);
			ptPet = ptNext;
		}
		while (ptNext);
	}
	sgptRosterPets = NULL;
}

void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet)
	{
		ptPet->dwOwnerId = dwOwner;
		ptPet->dwKind = dwKind;
		ptPet->nClassId = (int)dwClass;
		return;
	}
#line 89
	ptPet = (ROSTERPET *)D2ALLOC2(sizeof(ROSTERPET));
	memset(ptPet, 0, sizeof(ROSTERPET));
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->dwKind = dwKind;
	ptPet->nClassId = (int)dwClass;
	ptPet->dwLifePercent = 100;
	ptPet->ptNext = sgptRosterPets;
	sgptRosterPets = ptPet;
}

void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs)
{
	ROSTERPET *ptPet;
	MONUNIQUE100B4080 tUnique;

	ptPet = RosterPetsFindPet(dwId);
	RosterPetsAddOrUpdate(dwId, dwOwner, dwKind, dwClass);
	ptPet = RosterPetsFindPet(dwId);
#line 113
	D2ASSERT(ptPet);
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->dwKind = dwKind;
	ptPet->tInfo.field_00 = ptArgs->field_00;
	ptPet->tInfo.field_04 = ptArgs->field_04;
	ptPet->tInfo.field_08 = ptArgs->field_08;
	if (dwKind == 7)
	{
		tUnique.dwSeed = ptArgs->field_00;
		tUnique.wNameString = (WORD)ptArgs->field_04;
		MonsterApplyPetRecord(UnitGetFromId(dwId, UNIT_MONSTER), &tUnique);
	}
}

void __fastcall RosterPetsRemove(DWORD dwId)
{
	ROSTERPET *ptPet;
	ROSTERPET *ptPrev = NULL;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->dwUnitId == dwId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptPet->ptNext;
			else
				sgptRosterPets = ptPet->ptNext;
#line 154
			D2FREE2(ptPet);
			return;
		}
		ptPrev = ptPet;
	}
}

int __fastcall RosterPetsGetOwnerRelation(DWORD dwId)
{
	ROSTERPET *ptPet;
	DWORD dwPlayerId;
	WORD wParty;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet) {
		dwPlayerId = UnitGetPlayer()->dwId;
		if (ptPet->dwOwnerId == dwPlayerId)
			return 1;
		wParty = RosterGetSharedParty(RosterFindEntry(dwPlayerId));
		if (wParty == 65535)
			return 0;
		if (wParty == RosterGetSharedParty(RosterFindEntry(ptPet->dwOwnerId)))
			return 2; }
	return 0;
}

ROSTERPETARGS * __fastcall RosterPetsFindInfo(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? &ptPet->tInfo : NULL;
}

static ROSTERPET *RosterPetsFindPet(DWORD dwUnitId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwUnitId)
			return ptPet;
	return NULL;
}

BOOL __fastcall RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther)
{
	ROSTERPET *ptPet;
	DWORD dwId;

	ptPet = RosterPetsFindPet(ptOther->dwId);
	if (!ptOther || !ptUnit)
		return TRUE;
	dwId = ptUnit->dwId;
	if (!ptPet)
	{
		if (ptUnit->eType != UNIT_MONSTER || ptOther->eType != UNIT_MONSTER || !StatsUnitsTestSameAlignment(ptUnit, ptOther))
			return TRUE;
		return FALSE;
	}
	if (ptPet->dwOwnerId == dwId)
		return FALSE;
	return RosterTestHostileBetween(dwId, ptPet->dwOwnerId);
}

DWORD __fastcall RosterPetsCalcKindCount(UNIT *ptUnit, DWORD dwKind)
{
	ROSTERPET *ptPet;
	int nCount = 0;
	DWORD dwOwner = ptUnit->dwId;
	DWORD dwSkill;
	int nLevel;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwKind == dwKind && ptPet->dwOwnerId == dwOwner)
			nCount++;
	switch (dwKind)
	{
	case 4:
		dwSkill = 70;
		break;
	case 5:
		dwSkill = 80;
		break;
	case 6:
		dwSkill = 95;
		break;
	default:
		return (DWORD)nCount;
	}
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, dwSkill), 1);
	if (nLevel && nCount > nLevel)
		nCount = nLevel;
	return (DWORD)nCount;
}

DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind)
{
	ROSTERPET *ptPet;
	DWORD dwOwner = ptUnit->dwId;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwKind == dwKind && ptPet->dwOwnerId == dwOwner)
			return ptPet->dwUnitId;
	return 0xFFFFFFFF;
}

BOOL __fastcall RosterPetsTestHasPet(UNIT *ptUnit)
{
	ROSTERPET *ptPet;
	DWORD dwOwner = ptUnit->dwId;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwOwnerId == dwOwner)
			return TRUE;
	return FALSE;
}

void __fastcall RosterPetsUpdateAllFlags(void)
{
	ROSTERPET *ptPet = sgptRosterPets;
	UNIT *ptPlayer = UnitGetPlayer();
	UNIT *ptUnit;
	BOOL fFriend;

	for (; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->dwKind != 4)
			continue;
		ptUnit = UnitGetFromId(ptPet->dwUnitId, UNIT_MONSTER);
		if (!ptUnit)
			continue;
		if (RosterPetsTestHostile(ptPlayer, ptUnit))
			fFriend = FALSE;
		else
			fFriend = TRUE;
		UnitSetFirstShift(ptUnit, fFriend);
		UnitSetShift(ptUnit, fFriend);
	}
}

void __fastcall RosterPetsSetLifeAndWord(DWORD dwId, DWORD dwLife, WORD wLevelId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (!ptPet)
		return;
	ptPet->dwLifePercent = dwLife;
	ptPet->dwLevelId = wLevelId;
}

DWORD __fastcall RosterPetsGetLife(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			return ptPet->dwLifePercent;
	return 0;
}

void __fastcall RosterPetsGetUnsetDwords(DWORD dwId, DWORD *pdwArg2, DWORD *pdwArg3)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet)
	{
		*pdwArg2 = ptPet->field_14;
		*pdwArg3 = ptPet->field_18;
		return;
	}
	*pdwArg2 = 0;
	*pdwArg3 = 0;
}

DWORD __fastcall RosterPetsGetWord(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->dwLevelId : 0;
}

DWORD __fastcall RosterPetsGetClass(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->nClassId : 0;
}

DWORD __fastcall RosterPetsGetOwnerId(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->dwOwnerId : 0xFFFFFFFF;
}

DWORD __fastcall RosterPetsGetKind(DWORD dwId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	return ptPet ? ptPet->dwKind : 0;
}

DWORD __fastcall RosterPetsTestHostileToPlayer(UNIT *ptUnit)
{
	ROSTERPET *ptPet;
	DWORD dwOwner;
	DWORD dwControlId;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == ptUnit->dwId)
			break;
	dwOwner = ptPet ? ptPet->dwOwnerId : 0xFFFFFFFF;
	dwControlId = UnitGetPlayer()->dwId;
#line 473
	D2ASSERT(dwControlId != INVALID_PLAYER_ID);
	if (!(dwOwner == 0xFFFFFFFF)) {
		return PlayerListGetFlagsMasked(dwOwner, dwControlId, 8); }
	return 1;
}

void __fastcall RosterPetsUpdateFlagsOfLeaver(DWORD dwId)
{
	ROSTERPET *ptPet;
	UNIT *ptUnit;
	DWORD dwFirst;
	BOOL fFriend;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->dwOwnerId != dwId || ptPet->nClassId < 363 || ptPet->nClassId > 364)
			continue;
		ptUnit = UnitGetFromId(ptPet->dwUnitId, UNIT_MONSTER);
		if (!ptUnit)
			continue;
		dwFirst = UnitGetShift(ptUnit);
		if (RosterPetsTestHostileToPlayer(ptUnit))
			fFriend = FALSE;
		else
			fFriend = TRUE;
		if (dwFirst == UnitGetFirstShift(ptUnit))
			UnitSetShift(ptUnit, fFriend);
		UnitSetFirstShift(ptUnit, fFriend);
	}
}
