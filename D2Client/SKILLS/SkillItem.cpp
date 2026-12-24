#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\SKILLS\\SkillItem.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static DWORD sgdwNextBleedFrame;

#define SKILL_ITEM_START 217
#define NUM_ITEM_SKILLS 4

#define SKILLITEM_AROUND \
	{0, -1, -2, -1, 0, 1, 2, 1, 2, 1, 0, -1, -2, -1, 0, 1}

void __fastcall SkillsItemOnStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnActiveState(UNIT *ptUnit);
DWORD __fastcall SkillsCalcAheadPosition(UNIT *ptUnit, int *pnX, int *pnY);
BOOL __fastcall SkillsGetAimPosition(UNIT *ptUnit, DWORD *pdwArg2, DWORD *pdwArg3);

void __fastcall SkillsItemOnStart(UNIT *ptUnit, int nSkillId, int nLevel)
{
#line 21
	D2ASSERT(nSkillId >= SKILL_ITEM_START);
#line 22
	D2ASSERT(nSkillId - SKILL_ITEM_START < NUM_ITEM_SKILLS);
}

void __fastcall SkillsItemOnUse(UNIT *ptUnit, int nSkillId, int nLevel)
{
#line 32
	D2ASSERT(nSkillId >= SKILL_ITEM_START);
#line 33
	D2ASSERT(nSkillId - SKILL_ITEM_START < NUM_ITEM_SKILLS);
}

void __fastcall SkillsItemOnActiveState(UNIT *ptUnit)
{
	DWORD dwFrame;

	dwFrame = GameGetFrame();
	if (dwFrame <= sgdwNextBleedFrame)
		return;
	sgdwNextBleedFrame = dwFrame + 5;
	MonsterSpawnBleedMissiles(ptUnit, FALSE);
}

DWORD __fastcall SkillsCalcAheadPosition(UNIT *ptUnit, int *pnX, int *pnY)
{
	int nDir;
	int nY;

	nDir = UnitGetPathFlagByte(ptUnit) >> 3;
	{
		int anAround[16] = SKILLITEM_AROUND;

		*pnX = (int)D2CommonUnitGetX(ptUnit) + anAround[nDir];
		nY = (int)D2CommonUnitGetY(ptUnit) + anAround[8 + nDir];
		*pnY = nY;
		return (DWORD)nY;
	}
}

BOOL __fastcall SkillsGetAimPosition(UNIT *ptUnit, DWORD *pdwArg2, DWORD *pdwArg3)
{
	UNIT *ptTarget;
	DWORD hPath;
	int nDir;

	ptTarget = UnitFindPathTarget(ptUnit);
	if (ptTarget)
	{
		*pdwArg2 = D2CommonUnitGetX(ptTarget);
		*pdwArg3 = D2CommonUnitGetY(ptTarget);
	}
	else
	{
		hPath = (DWORD)ptUnit->ptPath;
		*pdwArg2 = PathGetTargetXRaw(hPath);
		*pdwArg3 = PathGetTargetYRaw(hPath);
	}
	if (!*pdwArg2 || !*pdwArg3)
	{
		nDir = UnitGetPathFlagByte(ptUnit) >> 3;
		{
			int anAround[16] = SKILLITEM_AROUND;

			*pdwArg2 = D2CommonUnitGetX(ptUnit) + (DWORD)anAround[nDir];
			*pdwArg3 = D2CommonUnitGetY(ptUnit) + (DWORD)anAround[8 + nDir];
		}
	}
	return TRUE;
}
