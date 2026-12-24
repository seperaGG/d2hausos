#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UNIT\\PlrSkills.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static void __fastcall PlrSkillsOnStateStartNoVelocity(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndNoVelocity(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsSetLightColor(UNIT *ptUnit, DWORD dwValue);
static void __fastcall PlrSkillsOnStateStartEmptyList(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndFreeList(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartNewLook(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndNewLook(UNIT *ptUnit, DWORD nState);
void __fastcall PlrSkillsSetSkillLevel(UNIT *ptUnit, DWORD dwSkill, int nLevel);
static void __fastcall PlrSkillsOnStateStartBlaze(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEnd(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartWithLight(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndWithLight(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartNotOwn(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndNotOwn(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStart(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartCopy(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndCopy(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateEndNest(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartThunder(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndThirds(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartThirds(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsRemoveOverlay(UNIT *ptUnit, int nOverlay);
static void __fastcall PlrSkillsCreateThirds(UNIT *ptUnit, int nValue, int nMax);
static void __fastcall PlrSkillsOnStateStartRedemption(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartTwoValues(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndEmpty(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartLookA(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndLookA(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartLookB(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndLookB(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartNoFireGolem(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartNoIronGolem(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartItemBonus(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndItemBonus(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartMonster(UNIT *hUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartAlignment(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndBySkill(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartPassives(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndPassives(UNIT *ptUnit, DWORD nState);

static const PLRSTATE sgatPlrState[NUM_PLRSTATES] =
	{
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 352},
		{-1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 104, 363},
		{3, -1, 2, 39, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1790},
		{5, -1, 4, 43, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1789},
		{7, -1, 6, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1791},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{9, 10, 8, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1792},
		{128, -1, 69, 36, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1868},
		{38, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, 67, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 352},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartBlaze, NULL, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartThirds, PlrSkillsOnStateEndThirds, 0, 0},
		{-1, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, 153, 165, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{48, -1, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, NULL, PlrSkillsOnStateEndBySkill, 0, 0},
		{130, -1, 69, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1905},
		{40, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartEmptyList, PlrSkillsOnStateEndFreeList, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{129, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1892},
		{-1, -1, -1, -1, PlrSkillsOnStateStartNoVelocity, PlrSkillsOnStateEndNoVelocity, 0, 0},
		{83, -1, -1, 68, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{76, -1, 75, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{77, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1909},
		{120, 121, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1787},
		{120, 121, -1, 167, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{86, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{95, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{155, -1, 154, 9, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{11, 12, -1, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1785},
		{13, 14, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1786},
		{15, 16, -1, -1, PlrSkillsOnStateStartNoFireGolem, PlrSkillsOnStateEnd, 0, 1781},
		{19, 20, -1, -1, PlrSkillsOnStateStartNoIronGolem, PlrSkillsOnStateEnd, 0, 1795},
		{23, 24, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1779},
		{-1, 97, 98, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartThunder, NULL, 0, 0},
		{99, 100, -1, 119, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1776},
		{101, 102, -1, 11, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1794},
		{103, 104, -1, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1778},
		{105, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1783},
		{0, -1, 36, 67, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 352},
		{106, 107, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1777},
		{108, 109, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1782},
		{111, 112, -1, 162, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1793},
		{114, 115, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1784},
		{116, 117, -1, 68, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1780},
		{118, 119, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1788},
		{160, -1, 159, -1, PlrSkillsOnStateStartPassives, PlrSkillsOnStateEndPassives, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{124, -1, -1, -1, PlrSkillsOnStateStartCopy, PlrSkillsOnStateEndCopy, 0, 1800},
		{-1, -1, -1, -1, NULL, PlrSkillsOnStateEndNest, 0, 0},
		{131, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1894},
		{132, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1900},
		{133, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1869},
		{134, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1897},
		{135, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1879},
		{136, -1, 69, 170, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1891},
		{137, -1, 69, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartNewLook, PlrSkillsOnStateEndNewLook, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, 67, PlrSkillsOnStateStartNotOwn, PlrSkillsOnStateEndNotOwn, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{127, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{48, -1, -1, 161, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{39, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{149, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 1909},
		{-1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 100, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{166, -1, 165, -1, PlrSkillsOnStateStartLookA, PlrSkillsOnStateEndLookA, 0, 0},
		{-1, 163, -1, 169, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{161, 162, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartMonster, PlrSkillsOnStateEndWithLight, 73, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartItemBonus, PlrSkillsOnStateEndItemBonus, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartTwoValues, PlrSkillsOnStateEndEmpty, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartRedemption, NULL, 0, 1811},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, 171, PlrSkillsOnStateStartLookB, PlrSkillsOnStateEndLookB, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, 183, -1, 169, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, PlrSkillsOnStateStartAlignment, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{-1, -1, -1, -1, NULL, NULL, 0, 0},
		{59, 57, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{60, 57, -1, 19, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{61, 58, -1, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{62, 57, -1, 39, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{63, 58, -1, 43, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{64, 58, -1, 45, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{65, 57, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{66, 58, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{67, 58, -1, 10, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
		{68, 57, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0},
};

void __fastcall PlrSkillsOnDrawBeforePlayer(UNIT *ptUnit, DWORD dwLight)
{
	DWORD dwMode = ptUnit->dwMode;
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || dwMode != 18)
		return;
#line 57
	switch (D2CommonSkillsGetNodeType(hSkill))
	{
	case 107:
		if (SkillsGetNodeFlags(hSkill) & 1)
			SkillsPalDrawChargeTrail(ptUnit, dwLight, 1);
		break;
	case 151:
		SkillsBarDrawWhirlingUnit(ptUnit, dwLight, 1);
		break;
	}
}

void __fastcall PlrSkillsOnDrawBeforeMonster(UNIT *ptUnit, DWORD dwLight)
{
}

void __fastcall PlrSkillsOnDrawAfterPlayer(UNIT *ptUnit, DWORD dwLight)
{
	DWORD dwMode = ptUnit->dwMode;
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (dwMode != 18 || !hSkill)
		return;
#line 87
	switch (D2CommonSkillsGetNodeType(hSkill))
	{
	case 107:
		if (SkillsGetNodeFlags(hSkill) & 1)
			SkillsPalDrawChargeTrail(ptUnit, dwLight, 0);
		break;
	case 151:
		SkillsBarDrawWhirlingUnit(ptUnit, dwLight, 0);
		break;
	}
}

static void __fastcall PlrSkillsOnStateStartNoVelocity(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;

	hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
	StatsSetListState(hList, nState);
	StatsListSetValueA(hList, 67, -100);
	StatsUnitLinkList(ptUnit, hList);
	UnitUpdateAnimRate(ptUnit);
}

static void __fastcall PlrSkillsOnStateEndNoVelocity(UNIT *ptUnit, DWORD nState)
{
	DWORD hList;

	PlrSkillsSetLightColor(ptUnit, 0);
	hList = StatsFindListByState(ptUnit, 24);
	if (hList)
	{
		StatsUnitUnlinkList(ptUnit, hList);
		StatsListFree(hList);
	}
	UnitUpdateAnimRate(ptUnit);
}

static void __fastcall PlrSkillsSetLightColor(UNIT *ptUnit, DWORD dwValue)
{
	LIGHT *ptLight = (LIGHT *)ptUnit->field_84;

	if (StatsUnitTestLightColor(ptUnit))
	{
		ptUnit->field_8c = 108;
		if (ptUnit == UnitGetPlayer())
			DLightMapSetColor(ptLight, 150, 215, 255);
		return;
	}
	if (StatsGetState(ptUnit, 2))
	{
		if (ptUnit != UnitGetControlUnit() || !D2GfxTestDisplayType3D())
			ptUnit->field_8c = 104;
		if (ptUnit == UnitGetPlayer())
			DLightMapSetColor(ptLight, 128, 255, 128);
		return;
	}
	if (StatsGetState(ptUnit, 96))
	{
		ptUnit->field_8c = 73;
		if (ptUnit == UnitGetPlayer())
			DLightMapSetColor(ptLight, 255, 255, 255);
	}
	else
	{
		ptUnit->field_8c = dwValue;
		if (ptUnit == UnitGetPlayer())
			DLightMapSetColor(ptLight, 255, 255, 255);
	}
}

static void __fastcall PlrSkillsOnStateStartEmptyList(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;

	if (StatsFindListByState(ptUnit, nState))
		return;
	hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
	StatsSetListState(hList, nState);
	StatsUnitLinkList(ptUnit, hList);
}

static void __fastcall PlrSkillsOnStateEndFreeList(UNIT *ptUnit, DWORD nState)
{
	DWORD hList;

	hList = StatsFindListByState(ptUnit, nState);
	if (hList)
	{
		StatsUnitUnlinkList(ptUnit, hList);
		StatsListFree(hList);
	}
}

static void PlrSkillsNewLook(UNIT *ptUnit)
{
	GfxUnitFreeSetsAndFlags(ptUnit);
	UnitSndChangeMode(ptUnit, 1);
	GfxUnitLoadSet(ptUnit, 1);
	UnitInitModeAnim(ptUnit);
	ptUnit->nAnimPos = 0;
	UnitSetSkillThirdCached(ptUnit, 0);
}

static void __fastcall PlrSkillsOnStateStartNewLook(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
}

static void __fastcall PlrSkillsOnStateEndNewLook(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
}

void __fastcall PlrSkillsSetSkillLevel(UNIT *ptUnit, DWORD dwSkill, int nLevel)
{
	DWORD hSkill;
	int nHas;

	hSkill = SkillsFindByKey(ptUnit, dwSkill);
	if (hSkill)
		nHas = SkillsCalcNodeLevel(ptUnit, hSkill, 1);
	else
		nHas = 0;
	if (ptUnit == UnitGetControlUnit())
		return;
	if (nHas == nLevel)
		return;
	if (nLevel > 20)
	{
		SkillsSetSkillLevel(ptUnit, dwSkill, 20, 0);
		SkillsSetSkillBonus(ptUnit, dwSkill, nLevel - 20);
	}
	else
		SkillsSetSkillLevel(ptUnit, dwSkill, nLevel, 0);
}

static void __fastcall PlrSkillsOnStateStartBlaze(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (nState != 13)
		return;
	if (ptUnit->eType == UNIT_MONSTER)
		PlrSkillsSetSkillLevel(ptUnit, SKILL_PRIMEBLAZE, (int)dwValue);
	else
		PlrSkillsSetSkillLevel(ptUnit, SKILL_BLAZE, (int)dwValue);
}

static void __fastcall PlrSkillsOnStateEnd(UNIT *ptUnit, DWORD nState)
{
	DWORD hList;

	PlrSkillsRemoveOverlay(ptUnit, sgatPlrState[nState].nOverlay1);
	PlrSkillsRemoveOverlay(ptUnit, sgatPlrState[nState].nOverlay2);
	if (StatsTestStateSharedList(nState))
		hList = StatsFindListByMask(ptUnit, 32);
	else
		hList = StatsFindListByState(ptUnit, nState);
	if (hList && StatsGetListState(hList) == nState)
	{
		StatsUnitUnlinkList(ptUnit, hList);
		StatsListFree(hList);
		UnitUpdateAnimRate(ptUnit);
	}
}

static void __fastcall PlrSkillsOnStateStartWithLight(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
	PlrSkillsSetLightColor(ptUnit, sgatPlrState[nState].field_18);
}

static void __fastcall PlrSkillsOnStateEndWithLight(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsOnStateEnd(ptUnit, nState);
	PlrSkillsSetLightColor(ptUnit, 0);
}

static void __fastcall PlrSkillsOnStateStartNotOwn(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (ptUnit != UnitGetPlayer())
		PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateEndNotOwn(UNIT *ptUnit, DWORD nState)
{
	if (ptUnit != UnitGetPlayer())
		PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateStart(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nOverlay3 = sgatPlrState[nState].nStartOverlay;
	int nOverlay1 = sgatPlrState[nState].nOverlay1;
	int nOverlay2 = sgatPlrState[nState].nOverlay2;
	BOOL fFlag;
	int nCount;
	DWORD hList;
	DWORD dwType;
	int nValue;
	int nResist;

	fFlag = StatsTestStateInOverlayGroup(nState);
	if (nOverlay3 != -1)
	{
		nCount = OverlayTblsGet1ofN(nOverlay3);
		nOverlay3 += nCount ? SeedRand(&ptUnit->tSeed, nCount) : 0;
	}
	if (nOverlay1 != -1)
	{
		nCount = OverlayTblsGet1ofN(nOverlay1);
		nOverlay1 += nCount ? SeedRand(&ptUnit->tSeed, nCount) : 0;
	}
	if (nOverlay2 != -1)
	{
		nCount = OverlayTblsGet1ofN(nOverlay2);
		nOverlay2 += nCount ? SeedRand(&ptUnit->tSeed, nCount) : 0;
	}
	if (fFlag)
	{
		D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 0);
		if (StatsUnitTestOverlayGroup(ptUnit))
			nOverlay3 = -1;
		D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 1);
	}
	if (nOverlay3 != -1)
	{
		if (fFlag)
			GfxUnitAddOverlay(ptUnit, nOverlay3, 9, 0, nOverlay1, nOverlay2, nState, 0);
		else
			GfxUnitAddOverlay(ptUnit, nOverlay3, 4, 0, nOverlay1, nOverlay2, 0, 0);
	}
	else
	{
		if (nOverlay1 != -1)
		{
			if (fFlag)
				GfxUnitAddOverlay(ptUnit, nOverlay1, 8, 0, nState, 0, 0, 0);
			else
				GfxUnitAddOverlay(ptUnit, nOverlay1, 3, 0, 0, 0, 0, 0);
		}
		if (nOverlay2 != -1)
		{
			if (fFlag)
				GfxUnitAddOverlay(ptUnit, nOverlay2, 8, 0, nState, 0, 0, 0);
			else
				GfxUnitAddOverlay(ptUnit, nOverlay2, 3, 0, 0, 0, 0, 0);
		}
	}
	if (sgatPlrState[nState].nStat == -1)
		return;
	if (StatsTestStateSharedList(nState))
	{
		dwType = 32;
		hList = StatsFindListByMask(ptUnit, 32);
	}
	else
	{
		dwType = 0;
		hList = StatsFindListByState(ptUnit, nState);
	}
	if (!hList)
	{
		hList = StatsAllocList(0, dwType, 0, ptUnit->eType, ptUnit->dwId);
		StatsUnitLinkList(ptUnit, hList);
	}
	else
		StatsListReset(hList);
	StatsSetListState(hList, nState);
	switch (nState)
	{
	case 8:
		StatsListSetValueA(hList, 39, dwValue);
		StatsListSetValueA(hList, 43, dwValue);
		StatsListSetValueA(hList, 41, dwValue);
		break;
	case 129:
		StatsListSetValueA(hList, 19, dwValue);
		StatsListSetValueA(hList, 21, dwValue2);
		StatsListSetValueA(hList, 22, dwValue2);
		break;
	case 25:
		StatsListSetValueA(hList, 67, dwValue);
		StatsListSetValueA(hList, 68, dwValue);
		break;
	case 11:
	case 44:
		StatsListSetValueA(hList, 67, dwValue);
		StatsListSetValueA(hList, 68, dwValue);
		StatsListSetValueA(hList, 69, dwValue);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 32:
		StatsListSetValueA(hList, 77, dwValue);
		StatsListSetValueA(hList, 76, dwValue);
		StatsListSetValueA(hList, 162, dwValue);
		break;
	case 89:
		StatsListSetValueA(hList, 171, dwValue);
		StatsListSetValueA(hList, 25, dwValue2);
		break;
	case 95:
		StatsListSetValueA(hList, 31, dwValue);
		StatsListSetValueA(hList, 36, dwValue2);
		break;
	case 61:
		StatsListSetValueA(hList, 39, dwValue);
		StatsListSetValueA(hList, 43, dwValue);
		StatsListSetValueA(hList, 41, dwValue);
		StatsListSetValueA(hList, 45, dwValue);
		StatsListSetValueA(hList, 37, dwValue);
		break;
	case 29:
		if (ptUnit->eType != UNIT_PLAYER)
			break;
		StatsListSetValueB(hList, 171, -SkillsCalcCurveParamFive(dwValue, SKILL_CONVICTION));
		nValue = SkillsCalcCurveParamThree(dwValue, SKILL_CONVICTION);
		nResist = StatsUnitGetValue(ptUnit, 40) * nValue / 100;
		StatsListSetValueB(hList, 40, -nResist);
		nResist = StatsUnitGetValue(ptUnit, 42) * nValue / 100;
		StatsListSetValueB(hList, 42, -nResist);
		nResist = StatsUnitGetValue(ptUnit, 44) * nValue / 100;
		StatsListSetValueB(hList, 44, -nResist);
		break;
	case 20:
		StatsListSetValueA(hList, 171, dwValue);
		StatsListSetValueA(hList, 168, dwValue2);
		break;
	case 94:
		nValue = SkillsCalcCurveParamThree(dwValue, SKILL_FRENZY);
		StatsListSetValueB(hList, 67, nValue);
		StatsListSetValueB(hList, 68, nValue);
		StatsListSetValueB(hList, 69, nValue);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 49:
		StatsListSetValueB(hList, 68, dwValue);
		StatsListSetValueB(hList, 119, dwValue2);
		break;
	case 101:
		StatsListSetValueB(hList, 20, dwValue);
		break;
	case 60:
		StatsListSetValueB(hList, 170, dwValue);
		nValue = SkillsGetTypeParamFive(SKILL_DECREPIFY);
		StatsListSetValueB(hList, 67, nValue);
		StatsListSetValueB(hList, 36, nValue);
		StatsListSetValueB(hList, 25, nValue);
		break;
	case 41:
		StatsListSetValueB(hList, 28, dwValue);
		StatsListSetValueB(hList, 162, dwValue);
		StatsListSetValueB(hList, 67, dwValue2);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 103:
		nValue = SkillsCalcCurveParamThree(dwValue, SKILL_MONFRENZY);
		StatsListSetValueB(hList, 67, nValue);
		StatsListSetValueB(hList, 68, nValue);
		StatsListSetValueB(hList, 69, nValue);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 47:
		if (ptUnit == UnitGetPlayer())
			break;
		PlrSkillsSetSkillLevel(ptUnit, SKILL_SANCTUARY, (int)dwValue);
		break;
	default:
		if (sgatPlrState[nState].nStat != -1)
			StatsListSetValueA(hList, sgatPlrState[nState].nStat, dwValue);
		break;
	}
	if (UnitIsDead(ptUnit) && StatsUnitTestStateGroupB(ptUnit))
	{
		ptUnit->dwFlags |= 262144;
		ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~CUNITFLAG_02) | CUNITFLAG_20;
	}
}

static void __fastcall PlrSkillsOnStateStartCopy(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateEndCopy(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateEndNest(UNIT *ptUnit, DWORD nState)
{
	DWORD hSkill;
	void *hRoom;
	int nX;
	int nY;

	if (!ptUnit || nState != 54 || ptUnit->eType != UNIT_MONSTER)
		return;
	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
#line 1049
	if (D2CommonSkillsGetNodeType(hSkill) != 167)
		return;
	nX = SkillsGetNodeScratchD(hSkill);
	nY = SkillsGetNodeScratchE(hSkill);
	if (!nX && !nY)
		return;
	SkillsSetNodeScratchD(hSkill, 0);
	SkillsSetNodeScratchE(hSkill, 0);
	if (!D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), nX, nY))
		return;
	hRoom = D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptUnit), nX, nY);
	CollisnClearPattern(hRoom, nX, nY, 1, 256);
}

static void __fastcall PlrSkillsOnStateStartThunder(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	int nX;
	int nY;
	DWORD dwRandom;

	nX = D2CommonUnitGetX(ptUnit);
	nY = D2CommonUnitGetY(ptUnit);
	dwRandom = SeedRand(&ptUnit->tSeed, 4) + 166;
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 1;
	tArgs.hSource = ptUnit;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nLevel = 1;
	tArgs.dwMissile = dwRandom;
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (ptMissile)
	{
		ParticleSetPlace(ptMissile, 0, 0, 280);
		ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-40, 1);
	}
	EnvStartLightning(0);
}

static void __fastcall PlrSkillsOnStateEndThirds(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsOnStateEndFreeList(ptUnit, 14);
	PlrSkillsRemoveOverlay(ptUnit, 140);
	PlrSkillsRemoveOverlay(ptUnit, 141);
	PlrSkillsRemoveOverlay(ptUnit, 142);
	PlrSkillsRemoveOverlay(ptUnit, 143);
	PlrSkillsRemoveOverlay(ptUnit, 140);
	PlrSkillsRemoveOverlay(ptUnit, 141);
	PlrSkillsRemoveOverlay(ptUnit, 142);
	PlrSkillsRemoveOverlay(ptUnit, 144);
	PlrSkillsRemoveOverlay(ptUnit, 140);
	PlrSkillsRemoveOverlay(ptUnit, 141);
	PlrSkillsRemoveOverlay(ptUnit, 142);
}

static int PlrSkillsThirds(int nValue, int nMax)
{
	int nThird = nMax / 3;
	int nTwo = nThird + nThird;
	int nParts = 3;

	if (nValue < nThird)
		nParts = 2;
	if (nValue < nTwo)
		nParts--;
	return nParts;
}

static void __fastcall PlrSkillsOnStateStartThirds(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nValue = (int)dwValue;
	int nMax = (int)dwValue2;
	DWORD hList;
	int nOldValue;
	int nOldMax;
	int nLost;

	hList = StatsFindListByState(ptUnit, 14);
	if (hList)
	{
		nOldValue = StatsListGetValueA(hList, 132);
		nOldMax = StatsListGetValueA(hList, 133);
		if (nValue > nOldValue || nMax != nOldMax)
		{
			PlrSkillsOnStateEndThirds(ptUnit, nState);
			PlrSkillsCreateThirds(ptUnit, nValue, nMax);
			return;
		}
		nLost = PlrSkillsThirds(nOldValue, nOldMax) - PlrSkillsThirds(nValue, nMax);
		for (; nLost > 0; nLost--)
		{
			PlrSkillsRemoveOverlay(ptUnit, 141);
			PlrSkillsRemoveOverlay(ptUnit, 142);
		}
		StatsListSetValueB(hList, 132, nValue);
		return;
	}
	PlrSkillsCreateThirds(ptUnit, nValue, nMax);
}

static void __fastcall PlrSkillsRemoveOverlay(UNIT *ptUnit, int nOverlay)
{
	int nCount;
	int i;

	if (nOverlay == -1)
		return;
	nCount = OverlayTblsGet1ofN(nOverlay);
	for (i = 0; i < nCount; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, nOverlay + i);
}

static void __fastcall PlrSkillsCreateThirds(UNIT *ptUnit, int nValue, int nMax)
{
	DWORD hList;

	hList = StatsAllocList(0, 8, 0, ptUnit->eType, ptUnit->dwId);
#line 1199
	D2ASSERT(hList);
	StatsSetListState(hList, 14);
	StatsListSetValueB(hList, 132, nValue);
	StatsListSetValueB(hList, 133, nMax);
	StatsUnitLinkList(ptUnit, hList);
	switch (PlrSkillsThirds(nValue, nMax))
	{
	case 3:
		GfxUnitAddOverlay(ptUnit, 143, 7, 0, 0, 0, 0, 0);
	case 2:
		GfxUnitAddOverlay(ptUnit, 144, 7, 0, 0, 0, 0, 0);
	case 1:
		GfxUnitAddOverlay(ptUnit, 140, 4, 0, 141, 142, 0, 0);
		break;
	}
}

static void __fastcall PlrSkillsOnStateStartRedemption(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	CMISSILEARGS tArgs;

	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = ptUnit;
	tArgs.hSpawnLocation = ptUnit;
	tArgs.dwMissile = 173;
	tArgs.nLevel = 1;
	MissileSpawnFromArgs(&tArgs);
	ptUnit->dwFlags |= 262144;
	ptUnit->dwFlags0 |= CUNITFLAG_20;
}

static void __fastcall PlrSkillsOnStateStartTwoValues(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (dwValue != 6)
		UnitSetLinkedUnitIds(ptUnit, dwValue, dwValue2);
}

static void __fastcall PlrSkillsOnStateEndEmpty(UNIT *ptUnit, DWORD nState)
{
}

static void __fastcall PlrSkillsOnStateStartLookA(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateEndLookA(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
	PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateStartLookB(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateEndLookB(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsNewLook(ptUnit);
	PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateStartNoFireGolem(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 292)
		return;
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateStartNoIronGolem(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 291)
		return;
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static BOOL PlrSkillsTestState(const DWORD *pcdwStates, int nState)
{
	int nFlagBlock = nState / 32;

#line 1549
	D2ASSERT(nFlagBlock < UNIT_STATE_BLOCKS);
	return pcdwStates[nFlagBlock] & (1u << (nState % 32));
}

static void __fastcall PlrSkillsOnStateStartItemBonus(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;
	UNIT *hItem;
	DWORD ptSetMods;

	if (StatsFindListByState(ptUnit, 97))
		return;
	hList = StatsAllocList(0, 4096, 0, ptUnit->eType, ptUnit->dwId);
	if (!hList)
		return;
	StatsSetListState(hList, 97);
	StatsUnitLinkList(ptUnit, hList);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 97, 1);
	hItem = UnitGetFromId(dwValue, UNIT_ITEM);
#line 1594
	D2ASSERT(hItem);
	ptSetMods = ItemTblsGetSetItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
#line 1597
	D2ASSERT(ptSetMods);
	ITEMSModsApplySetProperties(ptUnit, hItem, ptSetMods);
	ItemSetStatLights(ptUnit, 0);
}

static void __fastcall PlrSkillsOnStateEndItemBonus(UNIT *ptUnit, DWORD nState)
{
	DWORD hList;

	hList = StatsFindListByMask(ptUnit, 4096);
	if (hList)
	{
		ItemSetListStatLights(ptUnit, 0, 1);
		StatsUnitUnlinkList(ptUnit, hList);
		StatsListFree(hList);
	}
}

static void __fastcall PlrSkillsOnStateStartMonster(UNIT *hUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;

#line 1628
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	UnitSndChangeMode(hUnit, 1);
	PlrSkillsOnStateStart(hUnit, dwValue, dwValue2, nState);
	PlrSkillsSetLightColor(hUnit, sgatPlrState[nState].field_18);
	hList = StatsAllocList(0, 0, 0, hUnit->eType, hUnit->dwId);
	if (hList)
	{
		StatsListSetValueB(hList, 67, SkillsGetTypeParamFive(SKILL_REVIVE));
		StatsUnitLinkList(hUnit, hList);
	}
}

void __fastcall PlrSkillsUpdateStatesFromServer(UNIT *ptUnit, BYTE *pbData)
{
	const DWORD *pcdwCurrentStates;
	const DWORD *pcdwStates = (const DWORD *)pbData;
	int nState;
	int nFlagBlock;
	DWORD dwMask;
	BOOL fEnded;

	pcdwCurrentStates = StatsUnitGetPendingFlags(ptUnit);
#line 1646
	D2ASSERT(pcdwCurrentStates);
	for (nState = 0; nState < NUM_PLRSTATES; nState++)
	{
		nFlagBlock = nState / 32;
		dwMask = 1u << (nState % 32);
#line 1549
		D2ASSERT(nFlagBlock < UNIT_STATE_BLOCKS);
		fEnded = FALSE;
		if (pcdwCurrentStates[nFlagBlock] & dwMask)
		{
			if (!(pcdwStates[nFlagBlock] & dwMask))
			{
				D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 0);
				fEnded = TRUE;
			}
		}
		else if (pcdwStates[nFlagBlock] & dwMask)
		{
			D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 1);
			if (sgatPlrState[nState].pfnSet)
				sgatPlrState[nState].pfnSet(ptUnit, 0, 0, nState);
			SoundInstCreateOrReuse(sgatPlrState[nState].dwSound, ptUnit, 0, 0, 0);
		}
		if (fEnded && sgatPlrState[nState].pfnEnd)
			sgatPlrState[nState].pfnEnd(ptUnit, nState);
	}
	StatsUnitClearActiveStates(ptUnit);
}

void __fastcall PlrSkillsAddState(UNIT *ptUnit, DWORD dwState, DWORD dwValue)
{
	if (!StatsGetState(ptUnit, dwState))
		SoundInstCreateOrReuse(sgatPlrState[dwState].dwSound, ptUnit, 0, 0, 0);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 1);
	if (sgatPlrState[dwState].pfnSet)
		sgatPlrState[dwState].pfnSet(ptUnit, dwValue, 0, dwState);
}

void __fastcall PlrSkillsAddStateTwoValues(UNIT *ptUnit, DWORD dwState, DWORD dwValue, DWORD dwValue2)
{
	if (!StatsGetState(ptUnit, dwState))
		SoundInstCreateOrReuse(sgatPlrState[dwState].dwSound, ptUnit, 0, 0, 0);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 1);
	if (sgatPlrState[dwState].pfnSet)
		sgatPlrState[dwState].pfnSet(ptUnit, dwValue, dwValue2, dwState);
}

static void __fastcall PlrSkillsOnStateStartAlignment(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;
	DWORD dwOld = 4;

	hList = StatsFindListByState(ptUnit, 105);
	if (!hList)
	{
		hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
		if (!hList)
		{
#line 1722
			D2WARN(hList);
		}
		else
		{
			StatsSetListState(hList, 105);
			StatsUnitLinkList(ptUnit, hList);
			D2CommonStatsUnitSetActiveStateBit(ptUnit, 105, 1);
		}
	}
	else
		dwOld = StatsListGetValueA(hList, 172);
	StatsListSetValueB(hList, 172, dwValue);
	UnitAdjustRoomPlayerUnits(ptUnit, (BYTE)dwOld, (BYTE)dwValue);
}

static void __fastcall PlrSkillsOnStateEndBySkill(UNIT *ptUnit, DWORD nState)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill)
		return;
#line 1749
	switch (D2CommonSkillsGetNodeType(hSkill))
	{
	case 132:
	case 143:
		SkillsBarOnLeapEnd(ptUnit);
		break;
	case 107:
		SkillsPalOnChargeEnd(ptUnit);
		break;
	case 151:
		SkillsBarOnWhirlwindEnd(ptUnit);
		break;
	}
}

static void __fastcall PlrSkillsOnStateStartPassives(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
	SkillsRefreshPassives(ptUnit);
}

static void __fastcall PlrSkillsOnStateEndPassives(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsOnStateEnd(ptUnit, nState);
	SkillsRefreshPassives(ptUnit);
}
