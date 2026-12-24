#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillEMonst.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/SCmd.h"
#include "../MISSILES/Missiles.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "Skills.h"
#include "SkillEMonst.h"
#include "SkillAma.h"
#include "SkillMonst.h"
#include "../GAME/Targets.h"
#include "../AI/AiGeneral.h"
#include "../MONSTER/MonsterSpawn.h"
#include "SkillNec.h"
#include "SkillSor.h"
#include "SkilPal.h"
#include "SkillDruid.h"
#include "../AI/AiThink.h"
#include "../AI/AiTatics.h"
#include "../MONSTER/Monster.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../MISSILES/MissMode.h"

#define SKILL_EXPANSION_MONSTER_START	281
#define NUM_EXPANSION_MONSTER_SKILLS	38

void __fastcall SUnitMsgSkillEvent(UNIT *hUnit, UNIT *hTarget, WORD wSkill, WORD wLevel, DWORD dwSeed, DWORD dwArg4, BYTE bCharges);

BOOL __fastcall SkillsEMonst281Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hTarget;
	UNIT *hMissile;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2;
	tCreate.eMissile = 517;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.nDX = UnitGetX(hTarget) - UnitGetX(hUnit);
	tCreate.nDY = UnitGetY(hTarget) - UnitGetY(hUnit);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		MissileSetScratchFirst(hMissile, -tCreate.nDY);
		MissileSetScratchSecond(hMissile, tCreate.nDX);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst282Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	int nDelay;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	nDelay = SeedRand(&hUnit->tSeed, 100) + 20;
	SkillsSetNodeScratchC(hSkill, ptGame->nFrame + nDelay);
	if (!StatsGetState(hUnit, 12))
		StatsUnitSetActiveStateBit(hUnit, 12, 1);
	return TRUE;
}

BOOL __fastcall SkillsEMonst282Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	MISSILESTXT *ptMissilesTxt;
	UNIT *hTarget;
	UNIT *hMissile;
	PATH *hPath;
	int nRange;
	int i;

	ptMissilesTxt = (MISSILESTXT *)MissileTblsGetMissile(398);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 37;
	tCreate.hSource = hUnit;
	tCreate.nX = UnitGetX(hUnit);
	tCreate.nY = UnitGetY(hUnit);
	tCreate.eMissile = 398;
	tCreate.nLevel = nLevel;
	tCreate.nVelocity = ptMissilesTxt->Vel;
	if (hTarget)
	{
		hPath = hUnit->ptPath;
#line 177
		D2ASSERT(hPath);
		PathSetTargetCoord(hPath, UnitGetX(hTarget), UnitGetY(hTarget));
		UnitSetTarget(hUnit, hTarget);
	}
	tCreate.nDX = PathGetTargetX(hUnit->ptPath);
	tCreate.nDY = PathGetTargetY(hUnit->ptPath);
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		hPath = hMissile->ptPath;
#line 189
		D2ASSERT(hPath);
		nRange = ptMissilesTxt->Param2 + nLevel - 1;
		PathSetDistMax(hPath, nRange);
		MissileSetRange(hMissile, nRange);
		MissileSetRangeLeft(hMissile, nRange);
	}
	hUnit->nAnimPos = 1536;
	if (ptGame->nFrame < (int)SkillsGetNodeScratchC((SKILL *)UnitGetSkillThirdCached(hUnit)) && StatsGetState(hUnit, 12))
	{
		EventRemoveByType(ptGame, hUnit, 1);
		EventAdd(ptGame, hUnit, 0, ptGame->nFrame + 2);
	}
	else
	{
		EventRemoveByType(ptGame, hUnit, 0);
		EventAdd(ptGame, hUnit, 2, ptGame->nFrame + 13);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst283Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsThrowMissile(ptGame, 404, hUnit, nLevel, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsEMonst284Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 546, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst299Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nRunCount;
	int nRunIndex;

	hUnit->dwFlags0 |= 64;
	MonsterTblsGetRun(hUnit->dwClassId, &nRunCount, &nRunIndex);
	SkillsCreateMissile(ptGame, nRunIndex + 592, hUnit, nLevel, 0, 0, 0, 0, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsEMonstValidTarget(void *pUnused, UNIT *hUnit)
{
	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	switch (MonsterUnitGetTypeLocalIndex(hUnit))
	{
	case 546:
	case 551:
		return FALSE;
	}
	if (SUnitIsDead(hUnit) || StatsGetState(hUnit, 110))
		return FALSE;
	return StatsUnitGetAlignment(hUnit) != 0;
}

void __fastcall SkillsEMonstStateEnd(UNIT *hUnit, DWORD dwState);

static __inline BOOL SkillsEMonstCanTake(UNIT *hUnit)
{
	if (hUnit->eType != UNIT_MONSTER)
		return FALSE;
	switch (MonsterUnitGetTypeLocalIndex(hUnit))
	{
	case 546:
	case 551:
		return FALSE;
	}
	if (SUnitIsDead(hUnit) || StatsGetState(hUnit, 110))
		return FALSE;
	if (!StatsUnitGetAlignment(hUnit))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SkillsEMonst300Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	UNIT *hTarget;
	int i;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (!SkillsEMonstCanTake(hTarget))
		return FALSE;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 300;
	tState.nLevel = nLevel;
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 110;
	tState.pfnRemove = (DWORD)SkillsEMonstStateEnd;
	SkillsSetState(&tState);
	return TRUE;
}

void __fastcall SkillsEMonstStateEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
	if (SUnitIsDead(hUnit))
		MonsterSpawnFromPopulation(SUnitGetGame(hUnit), hUnit, 551, 1, 1, 0);
}

void __fastcall SkillsEMonst285Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsEMonst285Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLEFFECT tEffect;
	int i;

	memset(&tEffect, 0, sizeof(tEffect));
	tEffect.dwFlags = 12290;
	tEffect.nX = UnitGetX(hUnit);
	tEffect.nY = UnitGetY(hUnit);
	tEffect.hUnit = hUnit;
	tEffect.nSkill = 285;
	tEffect.nLevel = nLevel;
	tEffect.pfnAreaAffect = SkillsEMonst285Affect;
	tEffect.nRange = SkillsCalcParamFiveByLevel(285, nLevel);
	SkillsAreaEffect(ptGame, &tEffect);
	return TRUE;
}

void __fastcall SkillsEMonst285Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	UnitSetTarget(hUnit, hTarget);
	SkillsExplodeCorpse(ptGame, hUnit, hTarget, 285, nLevel);
}

BOOL __fastcall SkillsEMonst286Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsThrowMissile(ptGame, 550, hUnit, nLevel, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsEMonst287Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 407, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst288Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 411, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst303Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 416, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst304Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 419, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst305Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsCreateMissileAt(ptGame, hUnit, nLevel, 422, 0, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst289Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	DAMAGE tDamage;
	UNIT *hTarget;
	int i;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.wFlags = SUnitDmgHit(ptGame, hUnit, hTarget, 0);
	if (tDamage.wFlags & 1)
	{
		tDamage.nPhysicalDamage = SUnitDmgRollDamage(hUnit, FALSE, SkillsCalcValueA(289, hUnit, nLevel) << 8, SkillsCalcValueB(289, hUnit, nLevel) << 8, 0, 0);
		tDamage.dwFlags0 = 1;
	}
	SUnitDmgHold(ptGame, hUnit, hTarget, &tDamage);
	return TRUE;
}

BOOL __fastcall SkillsEMonst289Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	UNIT *hOwner;
	DAMAGE *ptHeld;
	int nLife;
	int nMaxLife;
	int nDamage;
	int nHeal;

	hUnit->dwFlags0 |= 64;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return FALSE;
	ptHeld = SUnitDmgFindHeld(hUnit, hTarget);
	if (!ptHeld)
		return FALSE;
	if (ptHeld->wFlags & 1)
	{
		nLife = StatsUnitGetValue(hOwner, 6);
		nMaxLife = StatsUnitCalcMaxHp(hOwner);
		nDamage = min(ptHeld->nPhysicalDamage, (int)StatsUnitGetValue(hTarget, 6));
		nHeal = SkillsGetTypeParamOne(289) * (nDamage / 100);

		if (nLife + nHeal > nMaxLife)
			StatsUnitSetValue(hOwner, 6, nMaxLife);
		else
			StatsUnitAddValue(hOwner, 6, nHeal);
	}
	SUnitDmgDeliver(ptGame, hUnit, hTarget);
	return TRUE;
}

#define UnitGetType(hUnit)		((hUnit)->eType)

BOOL __fastcall SkillsEMonst290Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	AICOMMAND tCommand;
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
#line 428
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	tCommand.nCommand = 1;
	tCommand.dwArg1 = hTarget->eType;
	tCommand.dwArg2 = hTarget->dwId;
	tCommand.dwArg3 = SkillsCalcParamOneByLevel(290, nLevel) + ptGame->nFrame;
	AiCommandMinions(ptGame, hUnit, &tCommand);
	UnitAddAnimOverlay(hTarget, 133, 0);
	return TRUE;
}

BOOL __fastcall SkillsEMonst302Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	int nClass;
	int nX;
	int nY;
	int nMode;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, 0, AiGetField3C);
	SkillsSetNodeScratchC(hSkill, nClass);
	SkillsSetNodeScratchD(hSkill, nX);
	SkillsSetNodeScratchE(hSkill, nY);
	SkillsSetNodeScratchF(hSkill, nMode);
	return TRUE;
}

BOOL __fastcall SkillsEMonst301Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	DAMAGE tDamage;
	UNIT *hMissile;
	int nMin;
	int nMax;
	int nRadius;
	int i;

	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcValueA(301, hUnit, nLevel);
	nMax = SkillsCalcValueB(301, hUnit, nLevel);
	nRadius = SkillsGetTypeParamFive(301);
	tDamage.nPhysicalDamage = (SeedRand(&hUnit->tSeed, nMax - nMin) + nMin) << 8;
	memset(&tCreate, 0, sizeof(tCreate));
	tDamage.wFlags = 1;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = 1;
	tCreate.eMissile = 536;
	hMissile = MissilesCreate(ptGame, &tCreate);
	if (hMissile)
	{
		SUnitDmgSplash(ptGame, hMissile, UnitGetX(hUnit), UnitGetY(hUnit), nRadius, &tDamage, FALSE, FALSE, NULL, 0);
		MissModeCollide(ptGame, hMissile, NULL, FALSE);
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst302Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILL *hSkill;
	GAMEROOM *hRoom;
	UNIT *hSpawn;
	int nClass;
	int nX;
	int nY;
	int nMode;

	hSkill = (SKILL *)UnitGetSkillThirdCached(hUnit);
	nClass = SkillsGetNodeScratchC(hSkill);
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	nMode = SkillsGetNodeScratchF(hSkill);
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
	if (hRoom)
	{
		hSpawn = MonsterSpawn(ptGame, (GAMEROOM *)hRoom, nX, nY, nClass, nMode, -1, 0);
		if (!hSpawn)
			hSpawn = MonsterSpawn(ptGame, (GAMEROOM *)hRoom, nX, nY, nClass, nMode, 4, 0);
		if (hSpawn)
		{
			hSpawn->dwFlags0 |= 67239936;
			UnitAddAnimOverlay(hSpawn, 202, 0);
			if (MonsterUnitGetTypeLocalIndex(hUnit) == 537)
				UnitSetLinkedUnit(hSpawn, (DWORD *)hUnit);
		}
	}
	return TRUE;
}

#define D2ASSERTEXPR(expr)	((expr) ? (void)0 : (FogAssert(#expr, D2_THIS_FILE, __LINE__), exit(-1)))

BOOL __fastcall SkillsEMonst306Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreateMissile;
	int nCount;
	int i;

	hUnit->dwFlags0 |= 64;
	nCount = SkillsCalcParamThreeByLevel(261, nLevel);
	memset(&tCreateMissile, 0, sizeof(tCreateMissile));
	tCreateMissile.dwFlags = 33;
	tCreateMissile.hSource = hUnit;
	tCreateMissile.nX = UnitGetX(hUnit);
	tCreateMissile.nY = UnitGetY(hUnit);
	tCreateMissile.nLevel = nLevel;
	tCreateMissile.eMissile = 495;
	tCreateMissile.pfnModify = SkillsChargedBoltModify;
	for (i = 0; i < nCount; i++)
	{
		tCreateMissile.dwModifyArg = i;
		if (SkillsGetTargetSpot(ptGame, hUnit, &tCreateMissile.nDX, &tCreateMissile.nDY))
		{
#line 559
			D2ASSERTEXPR(tCreateMissile.nDX && tCreateMissile.nDY);
			MissilesCreate(ptGame, &tCreateMissile);
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst293Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsMonstRevive(ptGame, hUnit);
	hUnit->dwFlags0 &= ~14;
	PathSetCollisionMask(hUnit->ptPath, 256);
	return TRUE;
}

extern const int PLACEHOLDER_UnreferencedData_6fd2da98 = 2;   static const int sganBoltDirX[4] = { 0, 0, 1, -1 };
static const int sganBoltDirY[4] = { 1, -1, 0, 0 };

BOOL __fastcall SkillsEMonst294Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nSkill;
	int nMissile;
	int nCount;
	int i;

	if (hUnit->dwClassId != 425)
	{
		nSkill = 241;
		nMissile = 471;
	}
	else
	{
		nSkill = 222;
		nMissile = 474;
	}
	nCount = SkillsCalcParamOneByLevel(nSkill, nLevel);
	hUnit->dwFlags0 |= 64;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.nLevel = nLevel;
	tCreate.dwFlags = 3;
	tCreate.hSource = hUnit;
	tCreate.eMissile = nMissile;
	tCreate.pfnModify = SkillsChargedBoltModify;
	if (!SkillsGetTargetSpot(ptGame, hUnit, &tCreate.nX, &tCreate.nY))
		return TRUE;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = sganBoltDirX[i % 4];
		tCreate.dwModifyArg = i;
		tCreate.nDY = sganBoltDirY[i % 4];
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

UNIT *__fastcall SkillsEMonstFindCorpse(GAME *ptGame, UNIT *hUnit, int nUnused)
{
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	UNIT *hCorpse;
	GAMEROOM *hRoom;
	int nRange;
	int nX;
	int nY;
	int i;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nRange = SkillsGetTypeParamOne(231);
	nX = UnitGetX(hUnit);
	nY = UnitGetY(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 4098;
	tArgs.hExcluded = hUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = nRange;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, nRange, 0, &tArgs);
	UnitFindsFindUnits(&tFind);
	for (i = 0; i < tFind.nNumUnits; i++)
	{
		hCorpse = tFind.phUnitsArray[i];
		if (UnitTestCorpseUsable(hCorpse) && SUnitIsHostile(ptGame, hUnit, hCorpse))
		{
			UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
			return hCorpse;
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	return NULL;
}

BOOL __fastcall SkillsEMonst307Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	UNIT *hOwner;
	UNIT *hTarget;
	int nMissile;
	int i;

	hOwner = AiGetOwner(hUnit);
	if (!hOwner)
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	UnitSetTarget(hUnit, hTarget);
	nMissile = hUnit->dwClassId == 426 ? 498 : 540;
	StatsUnitSetActiveStateBit(hTarget, 154, 1);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.eMissile = nMissile;
	tCreate.hSource = hOwner;
	tCreate.nLevel = nLevel;
	tCreate.hSpawnLocation = hTarget;
	MissilesCreate(ptGame, &tCreate);
	SUnitMsgSkillEvent(hUnit, hTarget, 307, 1, 0, 0, 0);
	return TRUE;
}

#define MONSTERCLASS_MINION	453

BOOL __fastcall SkillsEMonst295Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTXT *ptSkill;
	UNIT *hTarget;
	BOOL bRoll;
	BOOL bState;
	int eBaseClass;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (SUnitIsDead(hTarget))
		return FALSE;
	ptSkill = (SKILLSTXT *)DataTblsGetSkill(295);
	bRoll = (int)SeedRand(&hUnit->tSeed, 100) < ptSkill->Param[0];
	bState = hTarget->eType != UNIT_MONSTER || MonsterUnitGetTypeLocalIndex(hTarget) != MONSTERCLASS_MINION || bRoll || StatsGetState(hTarget, 141);
	if (bState)
	{
		SKILLSTATE tState;
		STATLIST *hList;
		int i;

		ptSkill = (SKILLSTXT *)DataTblsGetSkill(295);
		memset(&tState, 0, sizeof(tState));
		tState.hSource = hUnit;
		tState.hTarget = hTarget;
		tState.nSkill = 295;
		tState.nLevel = nLevel;
		tState.nDuration = ptSkill->Param[1];
		tState.dwStatId = 67;
		tState.nStatValue = ptSkill->Param[2];
		tState.dwState = 141;
		hList = (STATLIST *)SkillsSetState(&tState);
		if (hList)
		{
			StatsListSetValueB(hList, 68, ptSkill->Param[3]);
			StatsListSetValueB(hList, 69, ptSkill->Param[3]);
			StatsListSetValueB(hList, 171, ptSkill->Param[4]);
			StatsListSetValueB(hList, 25, ptSkill->Param[5]);
		}
		return TRUE;
	}
	{
		MONMODECHANGE tMode;

		MonsterModeInit(hTarget, 8, &tMode);
		eBaseClass = MonsterUnitGetTypeLocalIndex(hTarget);
#line 740
		D2ASSERT(eBaseClass == MONSTERCLASS_MINION);
		MonsterChangeClass(ptGame, hTarget, hTarget->dwClassId + 8, 8);
		AiThinkSet(ptGame, hTarget, ((MONSTERDATA *)hTarget->uTypeData)->ptAi, 15);
		MonsterModeSet(ptGame, &tMode, TRUE);
		StatsUnitSetActiveStateBit(hTarget, 142, 1);
		MonsterUniqueAddMod(ptGame, hTarget, 33, FALSE);
		return TRUE;
	}
}

void __fastcall SkillsEMonst296Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsEMonst296Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsAreaEffectAt(ptGame, 8195, UnitGetX(hUnit), UnitGetY(hUnit), hUnit, 296, nLevel, SkillsEMonst296Affect);
	if (SUnitIsAlly(ptGame, hUnit, hUnit))
		SkillsAuraSetState(hUnit, hUnit, 246, nLevel, 131, nLevel << 16, 147, 0);
	return TRUE;
}

void __fastcall SkillsEMonst296Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (SUnitIsAlly(ptGame, hUnit, hTarget))
		SkillsAuraSetState(hUnit, hTarget, 246, nLevel, 131, nLevel << 16, 147, 0);
}

void __fastcall SkillsEMonst297Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsEMonst297Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	STATLIST *hList;

	SkillsAreaEffectAt(ptGame, 8195, UnitGetX(hUnit), UnitGetY(hUnit), hUnit, 236, nLevel, SkillsEMonst297Affect);
	if (SUnitIsAlly(ptGame, hUnit, hUnit))
	{
		hList = (STATLIST *)SkillsAuraSetState(hUnit, hUnit, 297, nLevel, 119, SkillsCalcParamThreeByLevel(236, nLevel), 148, 0);
		if (hList)
			StatsListSetValueA(hList, 25, SkillsCalcParamFiveByLevel(236, nLevel));
	}
	return TRUE;
}

void __fastcall SkillsEMonst297Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	STATLIST *hList;

	if (SUnitIsAlly(ptGame, hUnit, hTarget))
	{
		hList = (STATLIST *)SkillsAuraSetState(hUnit, hTarget, 297, nLevel, 119, SkillsCalcParamThreeByLevel(236, nLevel), 148, 0);
		if (hList)
			StatsListSetValueA(hList, 25, SkillsCalcParamFiveByLevel(236, nLevel));
	}
}

void __fastcall SkillsEMonst298Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg);

BOOL __fastcall SkillsEMonst298Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsAreaEffectAt(ptGame, 8195, UnitGetX(hUnit), UnitGetY(hUnit), hUnit, 226, nLevel, SkillsEMonst298Affect);
	if (SUnitIsAlly(ptGame, hUnit, hUnit))
		SkillsDruidOakSageAffect(ptGame, hUnit, nLevel);
	return TRUE;
}

void __fastcall SkillsEMonst298Affect(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel, DWORD dwArg)
{
	if (SUnitIsAlly(ptGame, hUnit, hTarget))
		SkillsDruidOakSageAffect(ptGame, hTarget, nLevel);
}

#define MonsterGetClassBase(hUnit)		MonsterUnitGetTypeLocalIndex(hUnit)
#define MONSTERCLASS_IMP1				492
#define MONSTERCLASS_BARRICADE_TOWER	435
#define MONSTERCLASS_SIEGE_BEAST		441

void __fastcall SkillsEMonstImpMount(GAME *ptGame, UNIT *hImp, UNIT *hTower)
{
#line 910
	D2ASSERT(hImp);
#line 911
	D2ASSERT(hTower);
#line 912
	D2ASSERT(MonsterGetClassBase (hImp) == MONSTERCLASS_IMP1);
#line 914
	D2ASSERT(MonsterGetClassBase (hTower) == MONSTERCLASS_BARRICADE_TOWER || MonsterGetClassBase (hTower) == MONSTERCLASS_SIEGE_BEAST);
	StatsUnitSetActiveStateBit(hImp, 143, 1);
	UnitSetLinkedUnit(hImp, (DWORD *)hTower);
	UnitSetLinkedUnit(hTower, (DWORD *)hImp);
	EventAddPersistent(ptGame, hImp, 5);
	hImp->dwFlags0 &= ~14;
	AiThinkSet(ptGame, hImp, ((MONSTERDATA *)hImp->uTypeData)->ptAi, 16);
}

void __fastcall SkillsEMonstImpDismount(GAME *ptGame, UNIT *hImp, UNIT *hTower)
{
#line 932
	D2ASSERT(hImp);
#line 933
	D2ASSERT(hTower);
#line 934
	D2ASSERT(MonsterGetClassBase (hImp) == MONSTERCLASS_IMP1);
#line 936
	D2ASSERT(MonsterGetClassBase (hTower) == MONSTERCLASS_BARRICADE_TOWER || MonsterGetClassBase (hTower) == MONSTERCLASS_SIEGE_BEAST);
	StatsUnitSetActiveStateBit(hImp, 143, 0);
	UnitSetLinkedUnit(hImp, NULL);
	UnitSetLinkedUnit(hTower, NULL);
	hImp->dwFlags0 |= 14;
	EventRemoveByType(ptGame, hImp, 5);
	AiThinkSet(ptGame, hImp, ((MONSTERDATA *)hImp->uTypeData)->ptAi, 0);
}

BOOL __fastcall SkillsEMonst292Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	UNIT *hTower;
	BOOL fRet;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (MonsterGetClassBase(hUnit) != MONSTERCLASS_IMP1)
		return SkillsMonTeleport(ptGame, hUnit, nLevel);
	hTower = SUnitGetOwner(ptGame, hUnit);
	if (hTower)
	{
		int nX;
		int nY;

		SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY);
		SUnitMoveToRoom(ptGame, hUnit, NULL, nX, nY, FALSE, FALSE);
		SkillsEMonstImpDismount(ptGame, hUnit, hTower);
		return TRUE;
	}
	if (!hTarget)
		return SkillsMonTeleport(ptGame, hUnit, nLevel);
	if (SUnitGetOwner(ptGame, hTarget) || SUnitIsDead(hTarget))
		return FALSE;
	fRet = SUnitMoveToRoom(ptGame, hUnit, (GAMEROOM *)UnitGetPathRoom(hTarget), UnitGetX(hTarget), UnitGetY(hTarget), TRUE, FALSE);
#line 984
	D2ASSERT(fRet);
	SkillsEMonstImpMount(ptGame, hUnit, hTarget);
	return TRUE;
}

BOOL __fastcall SkillsEMonst308Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hMissile;

	hMissile = SkillsCreateMissileAt(ptGame, hUnit, 1, 502, 0, 0);
	if (hMissile)
		UnitSetMissileAnimRate(hMissile, 96);
	return TRUE;
}

void __fastcall SkillsDefenseCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int nValue;
	int i;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	nValue = SkillsCalcCurveParamFive(nLevel, 309);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 309;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(309, nLevel);
	tState.dwStatId = 171;
	tState.nStatValue = nValue;
	tState.dwState = 113;
	tState.pfnRemove = 0;
	SkillsSetState(&tState);
}

void __fastcall SkillsLifeForManaCurse(GAME *ptGame, UNIT *hUnit, UNIT *hTarget, int nLevel)
{
	SKILLSTATE tState;
	int i;

	if (!SkillsMonstValidTarget(ptGame, hUnit, hTarget))
		return;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hTarget;
	tState.nSkill = 310;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamThreeByLevel(310, nLevel);
	tState.dwStatId = 0xFFFFFFFF;
	tState.dwState = 114;
	tState.pfnRemove = 0;
	SkillsSetState(&tState);
}

static __inline void SkillsEMonstRemoveState114(UNIT *hUnit)
{
	STATLIST *hList;

	hList = (STATLIST *)StatsFindListByState(hUnit, 114);
	if (hList)
	{
		StatsUnitUnlinkList(hUnit, hList);
		StatsListFree(hList);
	}
}

BOOL __fastcall SkillsSpendLife(UNIT *hUnit, int nLife)
{
	SKILLSTXT *ptSkill;

	if ((int)StatsUnitGetValue(hUnit, 6) >= nLife)
	{
		StatsUnitAddValue(hUnit, 6, -nLife);
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(310);
		if ((int)StatsUnitGetValue(hUnit, 6) < ptSkill->Param[4] << 8)
			SkillsEMonstRemoveState114(hUnit);
		return TRUE;
	}
	SkillsEMonstRemoveState114(hUnit);
	StatsUnitSetValue(hUnit, 6, 256);
	return FALSE;
}

BOOL __fastcall SkillsEMonst312Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	return SkillsExplodeCorpse(ptGame, hUnit, hTarget, 312, nLevel);
}

BOOL __fastcall SkillsEMonst313Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	int nMissile;

	nMissile = 526;
	if (hUnit->dwClassId == 416)
		nMissile = 641;
	SkillsCreateMissile(ptGame, nMissile, hUnit, nLevel, 0, 0, 0, 0, FALSE);
	return TRUE;
}

BOOL __fastcall SkillsEMonst314Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SKILLSTATE tState;
	UNIT *hTarget;
	int i;

	if (!AiGetOwner(hUnit))
		return FALSE;
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (!hTarget)
		return FALSE;
	if (!SkillsUnitTestGuardD(hTarget))
		return FALSE;
	StatsUnitSetActiveStateBit(hTarget, 104, 1);
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hUnit;
	tState.hTarget = hUnit;
	tState.nSkill = 314;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsGetTypeParamFour(237);
	tState.dwStatId = 25;
	tState.nStatValue = SkillsGetTypeParamFive(237);
	tState.dwState = 138;
	tState.pfnRemove = 0;
	SkillsSetState(&tState);
	return TRUE;
}

BOOL __fastcall SkillsEMonst316Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	SkillsNova(ptGame, hUnit, hUnit, 555, nLevel, MissileTblsGetVel(555));
	return TRUE;
}

BOOL __fastcall SkillsEMonst315Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	UNIT *hSpawn;
	GAMEROOM *hRoom;
	D2SEED *ptSeed;
	int nDifficulty;
	int nCount;
	int nClass;
	int nMode;
	int nX;
	int nY;
	int nBaseX;
	int nBaseY;
	int i;

	if (!hUnit)
		return FALSE;
	nDifficulty = ptGame->bDifficultyLevel;
	ptSeed = &hUnit->tSeed;
	nCount = SeedRand(ptSeed, 3) + nDifficulty + 2;
	MonsterGetSpecialPosition(hUnit, &nClass, &nX, &nY, &nMode, nDifficulty, NULL);
	hTarget = SUnitGetTarget(ptGame, hUnit);
	if (hTarget)
	{
		nBaseX = UnitGetX(hTarget);
		nBaseY = UnitGetY(hTarget);
	}
	else
	{
		nBaseX = UnitGetX(hUnit);
		nBaseY = UnitGetY(hUnit);
	}
	for (i = 0; i < nCount; i++)
	{
		nX = SeedRand(ptSeed, 18) + nBaseX - 9;
		nY = SeedRand(ptSeed, 18) + nBaseY - 9;
		hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
		if (hRoom)
		{
			DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hUnit), nX, nY);
			hSpawn = MonsterSpawn(ptGame, (GAMEROOM *)hRoom, nX, nY, nClass, nMode, -1, 0);
			if (hSpawn)
			{
				hSpawn->dwFlags0 |= 67239936;
				AiThinkIn(ptGame, hSpawn, 15);
				UnitSetLinkedUnit(hSpawn, (DWORD *)hUnit);
			}
		}
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst317Start(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	return SkillsSorInfernoStart(ptGame, hUnit, 317, nLevel, 554);
}

BOOL __fastcall SkillsEMonst317Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	MISSILECREATE tCreate;
	int nCount;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int nRange;
	int i;

	nCount = SkillsGetTypeParamThree(317);
	if (!SkillsGetTargetSpot(ptGame, hUnit, &nX, &nY))
		return TRUE;
	nDX = nX - UnitGetX(hUnit);
	nDY = nY - UnitGetY(hUnit);
	SkillsStepLengthen(&nDX, &nDY);
	SkillsStepTurn(&nDX, &nDY);
	nX -= nDX * nCount / 2;
	nY -= nDY * nCount / 2;
	nRange = SkillsCalcParamOneByLevel(317, nLevel) >> 1;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = hUnit;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 554;
	tCreate.nRange = nRange;
	for (i = nCount; i > 0; i--)
	{
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		MissilesCreate(ptGame, &tCreate);
		nX += nDX;
		nY += nDY;
	}
	if (StatsGetState(hUnit, 12))
	{
		UnitSetAnimSequencePos(hUnit, 8);
		hUnit->nAnimLength = 1536;
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonst318Use(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hMissile;
	int nX;
	int nY;
	int nDX;
	int nDY;

	hMissile = SkillsCreateMissile(SUnitGetGame(hUnit), 589, hUnit, nLevel, 0, 0, 0, 0, FALSE);
	if (hMissile && SkillsGetTargetSpot(SUnitGetGame(hUnit), hUnit, &nX, &nY))
	{
		nDX = nX - UnitGetX(hUnit);
		nDY = nY - UnitGetY(hUnit);
		MissileSetScratchFirst(hMissile, -nDY);
		MissileSetScratchSecond(hMissile, nDX);
		return TRUE;
	}
	return TRUE;
}

static SKILLCHART sgptSkillChart[NUM_EXPANSION_MONSTER_SKILLS] =
{
	{ SkillsEMonst281Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst282Start, SkillsEMonst282Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst283Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst284Start, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst285Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst286Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst287Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst288Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst289Start, SkillsEMonst289Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst290Use, SKILLCHART_NOMISSILE },
	{ NULL, NULL, 425 },
	{ NULL, SkillsEMonst292Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst293Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst294Start, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst295Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst296Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst297Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst298Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst299Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst300Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst301Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst302Start, SkillsEMonst302Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst303Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst304Start, NULL, SKILLCHART_NOMISSILE },
	{ SkillsEMonst305Start, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst306Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst307Start, NULL, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst308Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsMonCurseCast, SKILLCHART_NOMISSILE },
	{ NULL, SkillsMonCurseCast, SKILLCHART_NOMISSILE },
	{ SkillsFetishInfernoStart, SkillsFetishInferno, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst312Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst313Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst314Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst315Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst316Use, SKILLCHART_NOMISSILE },
	{ SkillsEMonst317Start, SkillsEMonst317Use, SKILLCHART_NOMISSILE },
	{ NULL, SkillsEMonst318Use, SKILLCHART_NOMISSILE },
};

BOOL __fastcall SkillsEMonstStart(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 1364
	D2ASSERT(nSkillId >= SKILL_EXPANSION_MONSTER_START);
#line 1365
	D2ASSERT(nSkillId - SKILL_EXPANSION_MONSTER_START < NUM_EXPANSION_MONSTER_SKILLS);
	if (!SkillsHasMana(hUnit))
		return FALSE;
	if (sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].pfnStart)
	{
		if (sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].pfnStart(ptGame, hUnit, nLevel))
			SkillsUseMana(ptGame, hUnit);
		else
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SkillsEMonstUse(GAME *ptGame, UNIT *hUnit, int nSkillId, int nLevel)
{
#line 1383
	D2ASSERT(nSkillId >= SKILL_EXPANSION_MONSTER_START);
#line 1384
	D2ASSERT(nSkillId - SKILL_EXPANSION_MONSTER_START < NUM_EXPANSION_MONSTER_SKILLS);
	if (sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].pfnUse)
	{
		if (sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].pfnUse(ptGame, hUnit, nLevel))
		{
			if (!sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].pfnStart)
				SkillsUseMana(ptGame, hUnit);
		}
		else
			return FALSE;
	}
	if (sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].nMissile != SKILLCHART_NOMISSILE)
	{
		hUnit->dwFlags0 |= 64;
		SkillsCreateMissile(ptGame, sgptSkillChart[nSkillId - SKILL_EXPANSION_MONSTER_START].nMissile, hUnit, nLevel, 0, 0, 0, 0, FALSE);
	}
	return TRUE;
}

void __fastcall SkillsFollowOwnerStep(GAME *ptGame, UNIT *hUnit)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hUnit);
	if (hOwner)
		StepRideHorse(hUnit, hOwner);
}
