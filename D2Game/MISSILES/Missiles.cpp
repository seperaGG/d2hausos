#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\MISSILES\\Missiles.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/SCmd.h"
#include "../GAME/Event.h"
#include "../MONSTER/MonsterUnique.h"
#include "Missiles.h"
#include "MissMode.h"
#include "../UNIT/SUnit.h"
#include "../SKILLS/Skills.h"

#define UNIT_MONSTER		1
#define UNIT_MISSILE		3

#define MISSFLAG_POSITION	1
#define MISSFLAG_TARGETREL	2
#define MISSFLAG_VELOCITY	4
#define MISSFLAG_SUBLOOP	8
#define MISSFLAG_VELOCITY256	16
#define MISSFLAG_TARGETABS	32
#define MISSFLAG_RANGEDEC	512
#define MISSFLAG_ARRIVE		1024
#define MISSFLAG_ACTIVATE	2048
#define MISSFLAG_STAT13		4096
#define MISSFLAG_RANGE		32768

struct MISSILESKILLTXT
{
 	BYTE		unobserved_000[380];
 	BYTE		HitShift;
 	BYTE		SrcDam;
 	BYTE		unobserved_17e[2];
 	int			MinDam;
 	int			MaxDam;
 	int			LevDam;
 	BYTE		EType;
 	BYTE		unobserved_18d[3];
 	int			EMin;
 	int			EMax;
 	int			ELev;
 	int			ELen;
 	int			ELevLen;
};

#pragma pack(push, 1)
struct MISSILEPACKET66
{
 	BYTE		bCmd;
 	BYTE		unobserved_01[4];
 	WORD		wClass;
 	int			nX;
 	int			nY;
 	int			nTargetX;
 	int			nTargetY;
 	WORD		wRangeLeft;
 	BYTE		bOwnerType;
 	DWORD		dwOwnerId;
 	BYTE		bLevel;
 	BYTE		abField1f[2];
};
#pragma pack(pop)

struct EVENT *__fastcall MissilesUnitInit(GAME *ptGame, UNIT *hUnit, DWORD dwUnitId)
{
	MissileCreateMissileData(hUnit);
	hUnit->dwFlags0 &= ~10;
	hUnit->dwId = dwUnitId;
	EventUnitInit(ptGame, hUnit);
	return EventAddPersistent(ptGame, hUnit, 0);
}

void __fastcall MissilesUnitFree(GAME *ptGame, UNIT *hUnit)
{
	MissileFreeMissileData(hUnit);
	StatsUnitFreeStats(hUnit);
	EventUnitFree(ptGame, hUnit);
}

UNIT *__fastcall MissilesCreate(GAME *ptGame, MISSILECREATE *ptCreate)
{
	MISSILESTXT *ptStats = NULL;
	struct MISSILESKILLTXT *ptSkill;
	GAMEROOM *hRoom;
	UNIT *hMissile, *hSource, *hWeapon;
	void *hPath;
	void *ptStatList;
	DWORD nXYVel;
	int nX, nY, nTargetX, nTargetY, nTX, nTY, nDist, nVel, nVelPct, nRange, nLevel;
	int nHitShift, nSrcDam, nMinDam, nMaxDam, nLevDam, nEMin, nEMax, nELev, nELen, nELevLen, nLevelUp;
	int nPct, nMin, nMax, nSrcMin, nSrcMax, nDmgPct, nELenTot, nPierce, nChance, nPierceMax, i, nSpeed;

	BYTE bEType;

	nVelPct = 100;
	if (!ptCreate->hSource)
	return NULL;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptCreate->eMissile);
#line 333
	D2ASSERT(ptStats);
#line 334
	D2WARN(UnitGetType (ptCreate->hSource) == UNIT_PLAYER || UnitGetType (ptCreate->hSource) == UNIT_MONSTER);
	if (ptCreate->dwFlags & MISSFLAG_POSITION)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
#line 351
		D2ASSERT(ptCreate->hSpawnLocation);
		nX = UnitGetX(ptCreate->hSpawnLocation);
		nY = UnitGetY(ptCreate->hSpawnLocation);
	}
	hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(ptCreate->hSource), nX, nY);
	if (!hRoom)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_TARGETREL)
	{
		nTargetX = ptCreate->nDX + nX;
		nTargetY = ptCreate->nDY + nY;
	}
	else if (ptCreate->dwFlags & MISSFLAG_TARGETABS)
	{
		nTargetX = ptCreate->nDX;
		nTargetY = ptCreate->nDY;
	}
	else
	{
		nTargetX = nX;
		nTargetY = nY;
	}
	if (ptCreate->dwFlags & MISSFLAG_VELOCITY)
	{
		nSpeed = ptCreate->nVelocity;
		if (ptCreate->dwFlags & MISSFLAG_VELOCITY256)
			nVel = nSpeed;
		else
			nVel = nSpeed << 8;
	}
	else
		nVel = ptStats->Vel << 8;
	if (!ptStats->Explosion && ptCreate->hSource && StatsGetState(ptCreate->hSource, 87))
	{
		ptStatList = (void *)StatsFindListByState(ptCreate->hSource, 87);
		if (ptStatList)
		{
			nVelPct = StatsListGetValueA(ptStatList, 161);
			nVel = nVel * nVelPct / 100;
		}
	}
	if (nVel)
	{
		nVel = nVel * 75 / 100;
		if (nVel)
		{
			nTX = nTargetX;
			nTY = nTargetY;
			if (ptCreate->hTarget)
			{
				nTX = UnitGetX(ptCreate->hTarget);
				nTY = UnitGetY(ptCreate->hTarget);
			}
			nDist = nTX - nX;
			if (nDist < 0)
				nDist = -nDist;
			if (nDist >= 100)
				return NULL;
			nDist = nTY - nY;
			if (nDist < 0)
				nDist = -nDist;
			if (nDist >= 100)
				return NULL;
			if (!ptCreate->hTarget && nTargetX == nX && nTargetY == nY)
			{
				nTargetX++;
				nTargetY++;
			}
			else if (ptCreate->hTarget && ptCreate->hSource && ptCreate->hTarget != ptCreate->hSource && nTX == (int)UnitGetX(ptCreate->hSource) && nTY == (int)UnitGetY(ptCreate->hSource))
			{
				nTargetX++;
				nTargetY++;
				ptCreate->hTarget = NULL;
			}
		}
	}
	hMissile = SUnitCreate(UNIT_MISSILE, ptCreate->eMissile, nX, nY, ptGame, hRoom, 1, ptStats->CollideType, 0);
	if (!hMissile)
		return NULL;
	if (ptCreate->dwFlags & MISSFLAG_RANGE)
		nRange = ptCreate->nRange;
	else
	{
		nRange = ptCreate->nLevel * ptStats->LevRange + ptStats->Range;
		if ((ptCreate->dwFlags & MISSFLAG_SUBLOOP) && ptStats->SubLoop)
			nRange += (ptStats->SubStop - ptStats->SubStart) * ptCreate->nSubLoops;
		if (nVelPct && nVelPct != 100)
			nRange += nRange * 100 / nVelPct;
	}
	if (ptCreate->dwFlags & MISSFLAG_RANGEDEC)
	{
		nRange -= ptCreate->nRangeDec;
		UNIT7(hMissile)->nAnimPos = ptCreate->nRangeDec << 8;
	}
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	if (ptCreate->dwFlags & MISSFLAG_ACTIVATE)
	{ nRange -= ptCreate->nActivate; MissileSetActivateAt(hMissile, nRange); }
	else
	{ nRange -= ptStats->Activate; MissileSetActivateAt(hMissile, nRange); }

	hPath = hMissile->ptPath;
#line 461
	D2ASSERT(hPath);
	PathSetVelocity(hPath, 0);
	if (ptCreate->hTarget)
		PathSetTarget(hPath, ptCreate->hTarget);
	else
		PathSetTargetCoord(hPath, nTargetX, nTargetY);
	if (ptStats->Collision) PathSetCollisionMask(hPath, 64); else PathSetCollisionMask(hPath, 0);
	PathSetCollisionTestMask(hPath, gptMissileModeChart[ptStats->CollideType].dwPattern);
	if (ptStats->CanDestroy)
		hMissile->dwFlags0 |= 4;
	if (nVel)
	{
		PathSetVelocity(hPath, nVel);
		PathCompute(hPath, hMissile);
	}
	MissileSetLastCollideUnit(hMissile, ptCreate->hSource);
	PathSetAccel(hPath, ptStats->Accel);
	PathSetMaxVelocity(hPath, ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & MISSFLAG_ARRIVE)
	{
		nDist = UnitUtilGetDistance(hMissile, nTargetX, nTargetY);
		if (!nDist)
			nDist = 1;
		nXYVel = nVel << 4;
#line 495
		D2ASSERT(nXYVel);
		MissileSetRangeLeft(hMissile, (nDist << 16) / nXYVel);
	}

	nLevel = ptCreate->nLevel;
	hSource = ptCreate->hSource;
	if (ptStats->Skill)
	{
		ptSkill = (struct MISSILESKILLTXT *)DataTblsGetSkill(ptStats->Skill);
		nHitShift = ptSkill->HitShift;
		nSrcDam = ptSkill->SrcDam;
		if (ptStats->SrcDamage == -1)
			nSrcDam = 0;
		nMinDam = ptSkill->MinDam;
		nMaxDam = ptSkill->MaxDam;
		nLevDam = ptSkill->LevDam;
		bEType = ptSkill->EType;
		nEMin = ptSkill->EMin;
		nEMax = ptSkill->EMax;
		nELev = ptSkill->ELev;
		nELen = ptSkill->ELen;
		nELevLen = ptSkill->ELevLen;
	}
	else
	{
		nHitShift = ptStats->HitShift;
		nSrcDam = ptStats->SrcDamage;
		nMinDam = ptStats->nMinDamage;
		nMaxDam = ptStats->nMaxDamage;
		nLevDam = ptStats->LevDamage;
		bEType = ptStats->EType;
		nEMin = ptStats->EMin;
		nEMax = ptStats->EMax;
		nELev = ptStats->ELevel;
		nELen = ptStats->ELen;
		nELevLen = ptStats->ELevelLen;
	}
	StatsUnitAllocStats(hMissile, 0);
	StatsUnitSetValue(hMissile, 12, nLevel);
	nSrcMin = 0;
	nSrcMax = 0;
	if (nSrcDam)
	{
		nPct = 0;
		hWeapon = NULL;
		if (UnitGetType(hSource) == UNIT_PLAYER)
			hWeapon = (UNIT *)UnitGetActiveWeapon(hSource);
		if (hWeapon)
		{
			if (ITEMSGetTypeStrBonus(hWeapon))
				nPct = StatsUnitGetValue(hSource, 0);
			if (ITEMSGetTypeDexBonus(hWeapon))
				nPct += (DWORD)StatsUnitGetValue(hSource, 2);
			if (ITEMSGetTypeThrowable(hWeapon))
			{
				nSrcMin = StatsGetTotalValue(hWeapon, 159) << 8;
				nSrcMax = StatsGetTotalValue(hWeapon, 160);
			}
			else
			{
				nSrcMin = (DWORD)StatsUnitGetValue(hWeapon, 21) << 8;
				nSrcMax = StatsUnitGetValue(hWeapon, 22);
			}
		}
		else
		{
			nSrcMin = (DWORD)StatsUnitGetValue(hSource, 21) << 8;
			nSrcMax = StatsUnitGetValue(hSource, 22);
		}
		nSrcMin = (nPct * nSrcMin / 100 + nSrcMin) * nSrcDam / 2;
		nSrcMax <<= 8;
		nSrcMax = (nPct * nSrcMax / 100 + nSrcMax) * nSrcDam / 2;
	}
	nLevelUp = nLevel - 1;
	nSrcMin += (nLevelUp * nLevDam + nMinDam) << nHitShift;
	nSrcMax += (nLevelUp * nLevDam + nMaxDam) << nHitShift;
	nDmgPct = StatsUnitGetValue(hSource, 25);
	StatsUnitSetValue(hMissile, 21, nDmgPct * nSrcMin / 100 + nSrcMin);
	StatsUnitSetValue(hMissile, 22, nDmgPct * nSrcMax / 100 + nSrcMax);
	if (bEType)
	{
		nMin = (nLevelUp * nELev + nEMin) << nHitShift;
		nMax = (nLevelUp * nELev + nEMax) << nHitShift;
		nELenTot = nLevelUp * nELevLen + nELen;
		switch (bEType)
		{
		case 1:
			StatsUnitSetValue(hMissile, 48, nMin);
			StatsUnitSetValue(hMissile, 49, nMax);
			break;
		case 2:
			switch (MissileGetClassId(hMissile))
			{
			case 93:
			case 98:
			case 205:
			case 231:
			case 232:
			case 234:
				nMin = 256;
				break;
			}
			StatsUnitSetValue(hMissile, 50, nMin);
			StatsUnitSetValue(hMissile, 51, nMax);
			break;
		case 3:
			StatsUnitSetValue(hMissile, 52, nMin);
			StatsUnitSetValue(hMissile, 53, nMax);
			break;
		case 4:
			StatsUnitSetValue(hMissile, 54, nMin);
			StatsUnitSetValue(hMissile, 55, nMax);
			StatsUnitSetValue(hMissile, 56, nELenTot);
			break;
		case 5:
			StatsUnitSetValue(hMissile, 57, nMin);
			StatsUnitSetValue(hMissile, 58, nMax);
			StatsUnitSetValue(hMissile, 59, nELenTot);
			break;
		case 6:
			StatsUnitSetValue(hMissile, 60, nMin);
			StatsUnitSetValue(hMissile, 61, nMax);
			break;
		case 7:
			StatsUnitSetValue(hMissile, 62, nMin);
			StatsUnitSetValue(hMissile, 63, nMax);
			break;
		case 8:
			StatsUnitSetValue(hMissile, 64, nMin);
			StatsUnitSetValue(hMissile, 65, nMax);
			break;
		case 9:
			StatsUnitSetValue(hMissile, 66, nELenTot);
			break;
		}
	}
	if (nSrcDam)
	{
		UnitApplyPrimaryWeaponSwap(hSource);
		StatsUnitSetValue(hMissile, 48, ((DWORD)StatsUnitGetValue(hSource, 48) << 8) + (DWORD)StatsUnitGetValue(hMissile, 48));
		StatsUnitSetValue(hMissile, 49, ((DWORD)StatsUnitGetValue(hSource, 49) << 8) + (DWORD)StatsUnitGetValue(hMissile, 49));
		StatsUnitSetValue(hMissile, 50, ((DWORD)StatsUnitGetValue(hSource, 50) << 8) + (DWORD)StatsUnitGetValue(hMissile, 50));
		StatsUnitSetValue(hMissile, 51, ((DWORD)StatsUnitGetValue(hSource, 51) << 8) + (DWORD)StatsUnitGetValue(hMissile, 51));
		StatsUnitSetValue(hMissile, 52, ((DWORD)StatsUnitGetValue(hSource, 52) << 8) + (DWORD)StatsUnitGetValue(hMissile, 52));
		StatsUnitSetValue(hMissile, 53, ((DWORD)StatsUnitGetValue(hSource, 53) << 8) + (DWORD)StatsUnitGetValue(hMissile, 53));
		StatsUnitSetValue(hMissile, 54, ((DWORD)StatsUnitGetValue(hSource, 54) << 8) + (DWORD)StatsUnitGetValue(hMissile, 54));
		StatsUnitSetValue(hMissile, 55, ((DWORD)StatsUnitGetValue(hSource, 55) << 8) + (DWORD)StatsUnitGetValue(hMissile, 55));
		StatsUnitSetValue(hMissile, 56, StatsUnitGetValue(hSource, 56) + (DWORD)StatsUnitGetValue(hMissile, 56));
		StatsUnitSetValue(hMissile, 57, StatsUnitGetValue(hSource, 57) + (DWORD)StatsUnitGetValue(hMissile, 57));
		StatsUnitSetValue(hMissile, 58, StatsUnitGetValue(hSource, 58) + (DWORD)StatsUnitGetValue(hMissile, 58));
		StatsUnitSetValue(hMissile, 59, StatsUnitGetValue(hSource, 59) + (DWORD)StatsUnitGetValue(hMissile, 59));
		StatsUnitSetValue(hMissile, 62, StatsUnitGetValue(hSource, 62) + (DWORD)StatsUnitGetValue(hMissile, 62));
		StatsUnitSetValue(hMissile, 60, StatsUnitGetValue(hSource, 60) + (DWORD)StatsUnitGetValue(hMissile, 60));
		{
			int nAddMin;
			int nAddMax;

			nAddMin = 0;
			nAddMax = 0;
			SkillsAddListRange(hSource, &nAddMin, &nAddMax, 1);
			StatsUnitAddValue(hMissile, 48, nAddMin << 8);
			StatsUnitAddValue(hMissile, 49, nAddMax << 8);
		}
		UnitApplyEquipStatSwap(hSource);
	}
	MissileSetLevel(hMissile, ptCreate->nLevel);
	UnitSetLinkedUnit(hMissile, (DWORD *)ptCreate->hSource);
	hMissile->dwFlags0 &= ~8;
	nPierce = 0;
	i = 0;
	hSource = ptCreate->hSource;
	if ((!hSource || UnitGetType(hSource) == UNIT_PLAYER || UnitGetType(hSource) == UNIT_MONSTER) && ((MISSILESTXT *)MissileTblsGetMissile(MissileGetClassId(hMissile)))->Pierce)
	{
		ptStatList = (void *)StatsFindListByState(hSource, 69);
		if (ptStatList)
			nPierce = StatsListGetValueA(ptStatList, 166);
		nPierce += StatsGetTotalValue(hSource, 156);
		if (nPierce)
		{
			DWORD dwSeedA, dwSeedB;
			D2SEED *ptSeed;

			nChance = SkillsCalcCurveParamOne(nPierce, SKILL_PIERCE);
			ptSeed = &hMissile->tSeed;
			SUnitGetTarget(ptGame, hSource);
			if (SkillsGetTargetSpot(ptGame, hSource, (int *)&dwSeedA, (int *)&dwSeedB))
			{
				SeedSet(ptSeed, dwSeedB + dwSeedA);
				nPierceMax = SkillsGetTypeParamThree(SKILL_PIERCE);
				while (1)
				{
					if (i >= nPierceMax)
						break;
					if ((int)SeedRand(ptSeed, 100) >= nChance)
						break;
					i++;
				}
				MissileSetIndexedByte(hMissile, 1, i);
			}
		}
	}
	if (StatsGetState(ptCreate->hSource, 64))
		MissileSetIndexedByte(hMissile, 0, SkillsCalcNodeLevel(ptCreate->hSource, (SKILL *)SkillsFindByKey(ptCreate->hSource, 9), 1));
	if (ptCreate->pfnModify)
	{
#line 515
		D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptCreate->pfnModify), "ptCreate->pfnModify");
		ptCreate->pfnModify(hMissile, ptCreate->dwModifyArg); }
	if (ptCreate->dwFlags & MISSFLAG_STAT13)
		StatsUnitSetValue(hMissile, 19, ptCreate->nToHit);
	MonsterUniqueMissileMods(ptGame, ptCreate->hSource, hMissile);
	return hMissile;
}

void __fastcall MissilesSendToClient(CLIENT *ptClient, GAME *ptGame, UNIT *hMissile, BOOL fTarget)
{
	struct MISSILEPACKET66 tPacket;
	UNIT *hOwner;
	DWORD i;
	int j;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return;
#line 545
	D2ASSERT(UnitGetType (hMissile) == UNIT_MISSILE);
	if (!((MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId))->ClientSend)
		return;
	memset(&tPacket, 0, sizeof(tPacket));
	tPacket.bCmd = 102;
	tPacket.wClass = (WORD)MissileGetClassId(hMissile);
	tPacket.nX = UnitGetX(hMissile);
	tPacket.nY = UnitGetY(hMissile);
	if (fTarget)
	{
		tPacket.nTargetX = PathGetTargetX(hMissile->ptPath);
		tPacket.nTargetY = PathGetTargetY(hMissile->ptPath);
	}
	tPacket.wRangeLeft = (WORD)MissileGetRangeLeft(hMissile);
	tPacket.bOwnerType = (BYTE)hOwner->eType;
	tPacket.dwOwnerId = hOwner->dwId;
	tPacket.bLevel = (BYTE)MissileGetLevel(hMissile);
	for (j = 0; j < 2; j++)
		tPacket.abField1f[j] = (BYTE)MissileGetIndexedByte(hMissile, j);
	SCmdSendMissile(ptClient, (const struct SCMDCOPY33 *)&tPacket);
}

BOOL __fastcall MissilesCollideMonster(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollidePlayer(UNIT *hUnit)
{
	int nType;

	nType = UnitGetType(hUnit);
	if (nType == UNIT_MONSTER && !StatsUnitGetAlignment(hUnit))
		return TRUE;
	if (nType != UNIT_PLAYER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollideUnit(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_PLAYER && UnitGetType(hUnit) != UNIT_MONSTER)
		return FALSE;
	if (hUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

BOOL __fastcall MissilesCollideMissile(UNIT *hUnit)
{
	if (UnitGetType(hUnit) != UNIT_MISSILE)
		return FALSE;
	return ((MISSILESTXT *)MissileTblsGetMissile(hUnit->dwClassId))->CanDestroy != 0;
}

static __inline BOOL MissilesInRadiusClear(DWORD *tField, GAMEROOM *hRoom, int *pnX, int *pnY)
{
	while (FieldTblsStep(tField, pnX, pnY))
	{
		if (CollisnTestPoint(hRoom, *pnX, *pnY, 4) == 4)
			return FALSE;
	}
	return TRUE;
}

void __fastcall MissilesCreateInRadius(GAME *ptGame, UNIT *hUnit, int nRadius, int eMissile)
{
	MISSILECREATE tCreate;
	GAMEROOM *hRoom;
	DWORD *tField;
	DWORD i;
	int nX, nY, nRadiusSq, nDX, nDY, nPosX, nPosY, nStepX, nStepY;

	tField = FieldTblsAllocPair();
	nX = UnitGetX(hUnit);
	nY = UnitGetY(hUnit);
	nRadiusSq = nRadius * nRadius;
	FieldTblsSetPair(tField, nX, nY);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = MISSFLAG_POSITION;
	tCreate.hSource = SUnitGetOwner(ptGame, hUnit);
	tCreate.nLevel = StatsUnitGetValue(hUnit, 12);
	tCreate.eMissile = eMissile;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hUnit);
	nDX = -nRadius;
	if (nDX <= nRadius)
	{
		nPosX = nDX + nX;
		do
		{
			nDY = -nRadius;
			if (nDY <= nRadius)
			{
				for (nPosY = nDY + nY; nDY <= nRadius; nDY++, nPosY++)
				{
					nStepY = nPosY;
					nStepX = nPosX;
					if (!hRoom || nDY * nDY + nDX * nDX > nRadiusSq)
						continue;
					if (!MissilesInRadiusClear(tField, hRoom, &nStepX, &nStepY))
						continue;
					hRoom = (GAMEROOM *)DungeonFindRoomGame(hRoom, nPosX, nPosY);
					if (hRoom && !DungeonRoomIsTown((DUNGEONROOM *)hRoom))
					{
						tCreate.nX = nPosX;
						tCreate.nY = nPosY;
						MissilesCreate(ptGame, &tCreate);
					}
				}
			}
		} while (++nDX, nPosX++, nDX <= nRadius);
	}
	FieldTblsFreePair(tField);
}
