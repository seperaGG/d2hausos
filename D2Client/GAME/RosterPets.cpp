#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\RosterPets.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

static ROSTERPET *sgptRosterPets;

void __fastcall RosterPetsFreeAll(void);
void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass);
void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs);
void __fastcall RosterPetsRemove(DWORD dwId);
int __fastcall RosterPetsGetOwnerRelation(DWORD dwId);
ROSTERPETARGS * __fastcall RosterPetsFindInfo(DWORD dwId);
BOOL RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther);
DWORD __fastcall RosterPetsCalcKindCount(UNIT *ptUnit, DWORD dwKind);
DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind, BOOL fAny);
ROSTERPET *RosterPetsFindPet(DWORD dwUnitId);
BOOL __fastcall RosterPetsTestHasPet(UNIT *ptUnit);
void __fastcall RosterPetsUpdateAllFlags(void);
void __fastcall RosterPetsSetLifeAndWord(DWORD dwId, DWORD dwLife, WORD wLevelId);
DWORD __fastcall RosterPetsGetLife(DWORD dwId);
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
#line 47
			D2FREE2(ptPet);
			ptPet = ptNext;
		}
		while (ptNext);
	}
	sgptRosterPets = NULL;
}

static __inline void RosterPetsFreeOtherHireling(DWORD dwId)
{
	ROSTERPET *ptPet = sgptRosterPets;
	ROSTERPET *ptPrev = NULL;

	for (; ptPet; ptPet = ptPet->ptNext)
	{
		if (ptPet->nClassId == 7 && ptPet->dwUnitId != dwId)
		{
			if (ptPrev)
				ptPrev->ptNext = ptPet->ptNext;
			else
				sgptRosterPets = ptPet->ptNext;
#line 89
			D2FREE2(ptPet);
			return;
		}
		ptPrev = ptPet;
	}
}

static __inline void RosterPetsSetRecord(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass)
{
	ROSTERPET *ptPet;

	if (dwKind == 7)
		RosterPetsFreeOtherHireling(dwId);
	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (ptPet)
	{
		ptPet->dwOwnerId = dwOwner;
		ptPet->nKind = (int)dwKind;
		ptPet->nClassId = (int)dwClass;
		ptPet->fGone = 0;
		return;
	}
#line 122
	ptPet = (ROSTERPET *)D2ALLOC2(sizeof(ROSTERPET));
	memset(ptPet, 0, sizeof(ROSTERPET));
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->nKind = (int)dwKind;
	ptPet->nClassId = (int)dwClass;
	ptPet->dwLifePercent = 100;
	ptPet->ptNext = sgptRosterPets;
	sgptRosterPets = ptPet;
}

void __fastcall RosterPetsAddOrUpdate(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass)
{
	RosterPetsSetRecord(dwId, dwOwner, dwKind, dwClass);
}

void __fastcall RosterPetsAddOrUpdateInfo(DWORD dwId, DWORD dwOwner, DWORD dwKind, DWORD dwClass, ROSTERPETARGS *ptArgs)
{
	ROSTERPET *ptPet;
	MONUNIQUE100B4080 tUnique;
	UNIT *ptUnit;

	if (dwKind == 7)
		RosterPetsFreeOtherHireling(dwId);
	ptPet = RosterPetsFindPet(dwId);
	RosterPetsSetRecord(dwId, dwOwner, dwKind, dwClass);
	ptPet = RosterPetsFindPet(dwId);
#line 149
	D2ASSERT(ptPet);
	ptPet->dwUnitId = dwId;
	ptPet->dwOwnerId = dwOwner;
	ptPet->nKind = (int)dwKind;
	ptPet->tInfo.field_00 = ptArgs->field_00;
	ptPet->tInfo.field_04 = ptArgs->field_04;
	ptPet->tInfo.field_08 = ptArgs->field_08;
	if (dwKind == 7)
	{
		tUnique.dwSeed = ptArgs->field_00;
		tUnique.wNameString = (WORD)ptArgs->field_04;
		ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptUnit)
		{
			MonsterApplyPetRecord(ptUnit, &tUnique);
			UnitSetAlive(ptUnit);
			UnitSetMode(ptUnit, 1);
		}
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
			if (ptPet->nKind == 7 && ptPet->dwOwnerId == UnitGetPlayer()->dwId)
			{
				ptPet->fGone = 1;
				return;
			}
			if (ptPrev)
				ptPrev->ptNext = ptPet->ptNext;
			else
				sgptRosterPets = ptPet->ptNext;
#line 208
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
		if (ptPet->nKind >= 17 && ptPet->nKind <= 18)
			return 3;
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

ROSTERPET *RosterPetsFindPet(DWORD dwUnitId)
{
	ROSTERPET *ptPet;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwUnitId)
			return ptPet;
	return NULL;
}

BOOL RosterPetsTestHostile(UNIT *ptUnit, UNIT *ptOther)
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
		if (ptPet->nKind == (int)dwKind && ptPet->dwOwnerId == dwOwner)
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
	case 10:
		dwSkill = 221;
		break;
	case 11:
		dwSkill = 227;
		break;
	case 12:
		dwSkill = 237;
		break;
	case 15:
		dwSkill = 247;
		break;
	default:
		return (DWORD)nCount;
	}
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, dwSkill), 1);
	if (nLevel && nCount > nLevel)
		nCount = nLevel;
	return (DWORD)nCount;
}

DWORD __fastcall RosterPetsFindFirstOfKind(UNIT *ptUnit, DWORD dwKind, BOOL fAny)
{
	ROSTERPET *ptPet;
	DWORD dwOwner;

	if (!ptUnit)
		return 0xFFFFFFFF;
	dwOwner = ptUnit->dwId;
	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->nKind == (int)dwKind && ptPet->dwOwnerId == dwOwner && (fAny || !ptPet->fGone))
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
		if (ptPet->nKind != 4)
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
	UNIT *ptUnit;

	for (ptPet = sgptRosterPets; ptPet; ptPet = ptPet->ptNext)
		if (ptPet->dwUnitId == dwId)
			break;
	if (!ptPet)
		return;
	ptPet->dwLifePercent = dwLife;
	ptPet->dwLevelId = wLevelId;
	if (ptPet->nKind == 7)
	{
		ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
		if (ptUnit)
			StatsUnitSetValue(ptUnit, 6, (int)(StatsUnitCalcMaxHp(ptUnit) * dwLife) / 100);
	}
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
	return ptPet ? ptPet->nKind : 0;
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
#line 574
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
