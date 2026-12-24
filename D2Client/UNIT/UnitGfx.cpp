#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\UnitGfx.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

void __fastcall UnitGfxDrawServerPosition(UNIT *ptUnit);

void __fastcall UnitInitGFX(UNIT *ptUnit)
{
	ptUnit->uGfx.hGFX = GfxCreateUnitInfo();
#line 21
	D2ASSERT(ptUnit->uGfx.hGFX);
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
	case UNIT_OBJECT:
		GfxUnitLoadSet(ptUnit, 0);
		break;
	case UNIT_MONSTER:
		GfxUnitLoadSet(ptUnit, 1);
		break;
	case UNIT_MISSILE:
	case UNIT_ITEM:
		break;
	default:
#line 39
		D2FATAL("[UnitInitGFX] Invalid unit type!\n");
	}
}

void __fastcall UnitGfxDrawServerPosition(UNIT *ptUnit)
{
	int nX;
	int nY;
	int nX1;
	int nY1;

#line 82
	D2ASSERT(ptUnit);
	nX = ptUnit->dwServerX;
	nY = ptUnit->dwServerY;
	DungeonCalcSubtileToScreen(&nX, &nY);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY(), nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX() - 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	D2GfxScaleDrawLine(nX - ScrollGetOffsetX() + 16, nY - ScrollGetOffsetY() + 8, nX - ScrollGetOffsetX(), nY - ScrollGetOffsetY() + 16, 255, 255);
	nX1 = UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
	nY1 = UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	D2GfxScaleFillSpan(nX1, nY1, nX1 + 4, nY1 + 4, 255, 5);
}

static inline BOOL UnitGfxTestInSight(UNIT *ptUnit)
{
	UNIT *hControlUnit;
	DWORD hRoom;

	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		hControlUnit = UnitGetControlUnit();
		if (hControlUnit == ptUnit || ptUnit->dwMode == 0 || ptUnit->dwMode == 17)
		{
			ptUnit->dwFlags |= 128;
			return TRUE;
		}
		break;
	case UNIT_MONSTER:
		if (ptUnit->dwMode == 0 || ptUnit->dwMode == 12)
		{
			ptUnit->dwFlags |= 128;
			return TRUE;
		}
		hControlUnit = UnitGetControlUnit();
		break;
	case UNIT_ITEM:
		hControlUnit = UnitGetControlUnit();
		break;
	default:
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	if (!hControlUnit)
	{
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	hRoom = UnitGetPathRoom(hControlUnit);
	if (hRoom && !DrlgGetLevelLOSDraw(D2CommonDungeonRoomGetLevelId(hRoom)))
	{
		ptUnit->dwFlags |= 128;
		return TRUE;
	}
	if (UnitTestLineBlocked(hControlUnit, ptUnit, 2))
	{
		ptUnit->dwFlags &= ~128;
		return FALSE;
	}
	ptUnit->dwFlags |= 128;
	return TRUE;
}

BOOL __fastcall MonsterTestDataFlag4(UNIT *ptUnit);

void __fastcall PlrSkillsOnDrawAfterMonster(UNIT *ptUnit, DWORD dwLight);

void __fastcall UnitGfxDraw(UNIT *ptUnit, DWORD dwLight, DWORD fForce)
{
	BOOL fPerspective;
	int nX;
	int nY;
	int nScreenX;
	int nScreenY;
	DWORD eTOU;
	BOOL fFlag;
	BOOL fGhost;
	OBJECTSTXT *ptObjectData;
	DWORD dwMode;

	if (!fForce && (ptUnit->dwFlags & 262144))
		return;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->dwMode == 17 && !StatsGetState(ptUnit, 7))
		return;
	if (!fForce)
	{
		int eType = (int)ptUnit->eType;

		switch (eType)
		{
		case UNIT_MONSTER:
		case UNIT_OBJECT:
			if (StatsGetState(ptUnit, 143) || StatsGetState(ptUnit, 146))
				return;
			break;
		}
	}
	fPerspective = D2GfxGetPerspective();
	nX = UnitGetXFixed(ptUnit);
	nY = UnitGetYFixed(ptUnit);
	if (fPerspective && !D2GfxScaleTestPerspectiveRange(nX, nY))
		return;
	if (!UnitGfxTestInSight(ptUnit))
		return;
	eTOU = ptUnit->eType;
	if (fPerspective)
	{
		fFlag = FALSE;
		if (eTOU == UNIT_OBJECT)
		{
			ptObjectData = (OBJECTSTXT *)ObjTblsGetObject(ptUnit->dwClassId);
			dwMode = UnitGetAnimMode(ptUnit);
			if (ptObjectData->OrderFlag[dwMode] == 2)
				fFlag = TRUE;
		}
		D2GfxScaleProjectPointDepth(nX, nY, 96, &nScreenX, &nScreenY, fFlag);
		nScreenX += ScrollGetOffsetX();
		nScreenY += ScrollGetOffsetY();
	}
	else
	{
		nScreenX = UnitGetScreenX(ptUnit);
		nScreenY = UnitGetScreenY(ptUnit);
	}
	fGhost = FALSE;
	switch (eTOU)
	{
	case UNIT_PLAYER:
		PlrSkillsOnDrawBeforePlayer(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, 0, 1))
			ptUnit->dwFlags0 |= 268435456;
		PlrSkillsOnDrawAfterPlayer(ptUnit, dwLight);
		break;
	case UNIT_MONSTER:
		if (MonsterTestDataFlag4(ptUnit))
			fGhost = TRUE;
		PlrSkillsOnDrawBeforeMonster(ptUnit, dwLight);
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			ptUnit->dwFlags0 |= 268435456;
		PlrSkillsOnDrawAfterMonster(ptUnit, dwLight);
		break;
	default:
		if (GfxUnitDraw(ptUnit, dwLight, nScreenX, nScreenY, fGhost, 1))
			ptUnit->dwFlags0 |= 268435456;
		break;
	}
	if (fPerspective)
		D2GfxScaleResetPerspectiveDepth();
}

BOOL __fastcall GfxUnitDrawShadowCel(UNIT *ptUnit);

BOOL __fastcall UnitGfxDrawShadow(UNIT *ptUnit)
{
	return GfxUnitDrawShadowCel(ptUnit);
}
