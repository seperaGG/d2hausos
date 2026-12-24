#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\SKILLS\\SkillItem.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static DWORD sgdwNextBleedFrame;

#define SKILL_ITEM_START 217
#define NUM_ITEM_SKILLS 4
#define NUM_SKILL_ITEM_EFFECTS 48

#define SKILLITEM_AROUND \
	{0, -1, -2, -1, 0, 1, 2, 1, 2, 1, 0, -1, -2, -1, 0, 1}

struct SKILLITEMEFFECT
{
	int nSkill;
	DWORD dwSound;
	DWORD dwSound2;
	int nOverlay;
	PFNSKILLSTART pfnStart;
	DWORD dwMissile;
	PFNSKILLDO pfnDo;
};

void __fastcall SkillsItemOnStart(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnUse(UNIT *ptUnit, int nSkillId, int nLevel);
void __fastcall SkillsItemOnActiveState(UNIT *ptUnit);
DWORD __fastcall SkillsCalcAheadPosition(UNIT *ptUnit, int *pnX, int *pnY);
BOOL __fastcall SkillsGetAimPosition(UNIT *ptUnit, DWORD *pdwArg2, DWORD *pdwArg3);
void __fastcall SkillsNecSpawnCorpseExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId);
void __fastcall SkillsNecSpawnPoisonExplosion(UNIT *ptUnit, int nLevel, int nX, int nY, DWORD dwClassId);
void __fastcall SkillsSorOnChargedBoltUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFrostNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFireWallUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnChainLightningUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnMeteorUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnBlizzardUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsSorOnFrozenOrbUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnAmplifyDamageUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnTeethUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnDimVisionUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnWeakenUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnTerrorUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnConfuseUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnLifeTapUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnDecrepifyUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnLowerResistUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnPoisonNovaUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsNecOnBoneSpiritUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnBlessedHammerUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsPalOnFistOfTheHeavensUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnFirestormUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnFissureUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnTwisterUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnVolcanoItemUse(UNIT *ptUnit, int nLevel);
void __fastcall SkillsDruidOnTornadoUse(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsItemOnCorpseExplosion(UNIT *ptUnit, int nLevel);
static void __fastcall SkillsItemOnPoisonExplosion(UNIT *ptUnit, int nLevel);
void __fastcall SkillItemUse(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, UNIT *ptTarget, DWORD dwX, DWORD dwY, WORD wArg);

static const SKILLITEMEFFECT sgatSkillItemEffects[NUM_SKILL_ITEM_EFFECTS] =
	{
		{8, 2241, 0, 47, NULL, 65535, NULL},
		{17, 2246, 0, 49, NULL, 65535, NULL},
		{36, 2399, 0, -1, NULL, 58, NULL},
		{38, 2398, 0, -1, NULL, 65535, SkillsSorOnChargedBoltUse},
		{39, 2397, 0, -1, NULL, 59, NULL},
		{40, 2397, 2423, 31, NULL, 65535, NULL},
		{42, 2398, 0, -1, NULL, 65535, NULL},
		{44, 2397, 0, -1, NULL, 65535, SkillsSorOnFrostNovaUse},
		{45, 2397, 0, -1, NULL, 91, NULL},
		{47, 2399, 0, -1, NULL, 62, NULL},
		{48, 2398, 0, -1, NULL, 65535, SkillsSorOnNovaUse},
		{49, 2398, 0, -1, NULL, 98, NULL},
		{51, 2399, 0, -1, NULL, 65535, SkillsSorOnFireWallUse},
		{52, 2403, 0, -1, NULL, 65535, NULL},
		{53, 2398, 0, -1, NULL, 65535, SkillsSorOnChainLightningUse},
		{54, 2441, 0, 45, NULL, 65535, NULL},
		{55, 2397, 0, -1, NULL, 96, NULL},
		{56, 2399, 0, 30, NULL, 65535, SkillsSorOnMeteorUse},
		{59, 2397, 0, 33, NULL, 65535, SkillsSorOnBlizzardUse},
		{60, 2397, 2440, 33, NULL, 65535, NULL},
		{62, 2399, 0, 30, NULL, 65535, NULL},
		{64, 2397, 0, -1, NULL, 65535, SkillsSorOnFrozenOrbUse},
		{66, 2464, 0, -1, NULL, 65535, SkillsNecOnAmplifyDamageUse},
		{67, 2447, 0, -1, NULL, 65535, SkillsNecOnTeethUse},
		{68, 2448, 0, -1, NULL, 65535, NULL},
		{71, 2464, 0, -1, NULL, 65535, SkillsNecOnDimVisionUse},
		{72, 2464, 0, -1, NULL, 65535, SkillsNecOnWeakenUse},
		{74, 2457, 0, -1, NULL, 65535, SkillsItemOnCorpseExplosion},
		{77, 2464, 0, -1, NULL, 65535, SkillsNecOnTerrorUse},
		{78, 2447, 0, -1, NULL, 65535, NULL},
		{81, 2464, 0, -1, NULL, 65535, SkillsNecOnConfuseUse},
		{82, 2464, 0, -1, NULL, 65535, SkillsNecOnLifeTapUse},
		{83, 2457, 0, -1, NULL, 65535, SkillsItemOnPoisonExplosion},
		{84, 2447, 0, -1, NULL, 192, NULL},
		{87, 2464, 0, -1, NULL, 65535, SkillsNecOnDecrepifyUse},
		{88, 2447, 0, -1, NULL, 65535, NULL},
		{91, 2464, 0, -1, NULL, 65535, SkillsNecOnLowerResistUse},
		{92, 2472, 0, -1, NULL, 65535, SkillsNecOnPoisonNovaUse},
		{93, 2447, 0, -1, NULL, 65535, SkillsNecOnBoneSpiritUse},
		{101, 2380, 0, 28, NULL, 55, NULL},
		{112, 2380, 0, -1, NULL, 65535, SkillsPalOnBlessedHammerUse},
		{121, 0, 0, -1, NULL, 65535, SkillsPalOnFistOfTheHeavensUse},
		{225, 2334, 0, 194, NULL, 65535, SkillsDruidOnFirestormUse},
		{229, 2334, 0, 194, NULL, 453, NULL},
		{234, 2333, 0, 195, NULL, 65535, SkillsDruidOnFissureUse},
		{240, 0, 0, -1, NULL, 65535, SkillsDruidOnTwisterUse},
		{244, 2399, 0, 195, NULL, 65535, SkillsDruidOnVolcanoItemUse},
		{245, 0, 0, -1, NULL, 65535, SkillsDruidOnTornadoUse},

};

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

static void __fastcall SkillsItemOnCorpseExplosion(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD dwX;
	DWORD dwY;
	DWORD dwClassId;

	SkillsGetAimPosition(ptUnit, &dwX, &dwY);
	ptTarget = UnitFindPathTarget(ptUnit);
	dwClassId = 0;
	if (ptTarget)
		dwClassId = ptTarget->dwClassId;
	SkillsNecSpawnCorpseExplosion(ptUnit, nLevel, (int)dwX, (int)dwY, dwClassId);
}

static void __fastcall SkillsItemOnPoisonExplosion(UNIT *ptUnit, int nLevel)
{
	UNIT *ptTarget;
	DWORD dwX;
	DWORD dwY;
	DWORD dwClassId;

	SkillsGetAimPosition(ptUnit, &dwX, &dwY);
	ptTarget = UnitFindPathTarget(ptUnit);
	dwClassId = 0;
	if (ptTarget)
		dwClassId = ptTarget->dwClassId;
	SkillsNecSpawnPoisonExplosion(ptUnit, nLevel, (int)dwX, (int)dwY, dwClassId);
}

void __fastcall SkillItemUseOnUnit(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, UNIT *ptTarget, WORD wArg)
{
	if (ptTarget)
		SkillItemUse(ptUnit, dwSkill, dwLevel, ptTarget, 0, 0, wArg);
}

static const SKILLITEMEFFECT *__fastcall SkillItemFindEffect(int nSkill)
{
	int i;

	for (i = 0; i < NUM_SKILL_ITEM_EFFECTS; i++)
	{
		if (sgatSkillItemEffects[i].nSkill == nSkill)
			return &sgatSkillItemEffects[i];
	}
	return NULL;
}

void __fastcall SkillItemUse(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, UNIT *ptTarget, DWORD dwX, DWORD dwY, WORD wArg)
{
	SKILLSTXT *ptSkillData;
	const SKILLITEMEFFECT *ptEffect;
	UNIT *ptOldTarget;
	DWORD dwOldX;
	DWORD dwOldY;

	if (!ptUnit)
		return;
	ptSkillData = (SKILLSTXT *)DataTblsGetSkill(dwSkill);
#line 172
	D2ASSERT(ptSkillData);
#line 173
	D2ASSERTMSG(ptSkillData->itemeffect, "Item assigned a skill effect, but the skill should not do effects");
	ptEffect = SkillItemFindEffect((int)dwSkill);
	if (!ptEffect)
		return;
	ptOldTarget = UnitFindPathTarget(ptUnit);
	dwOldX = PathGetTargetXRaw((DWORD)ptUnit->ptPath);
	dwOldY = PathGetTargetYRaw((DWORD)ptUnit->ptPath);
	if (ptTarget)
		UnitSetTarget(ptUnit, ptTarget);
	else
		PathSetTargetCoordRaw((DWORD)ptUnit->ptPath, dwX, dwY);
	if (!ptEffect->pfnStart || ptEffect->pfnStart(ptUnit, (int)dwLevel))
	{
		if (ptEffect->pfnDo)
			ptEffect->pfnDo(ptUnit, (int)dwLevel);
		if (ptEffect->dwSound)
			SoundInstCreateOrReuse(ptEffect->dwSound, ptUnit, 0, 0, 0);
		if (ptEffect->dwSound2)
			SoundInstCreateOrReuse(ptEffect->dwSound2, ptUnit, 0, 0, 0);
		if (ptEffect->nOverlay != -1)
			GfxUnitAddOverlay(ptUnit, (DWORD)ptEffect->nOverlay, 2, 0, 0, 0, 0, 0);
		if (ptEffect->dwMissile != 65535)
			SkillsSpawnMissileTowardAim(ptUnit, ptEffect->dwMissile, dwLevel);
	}
	if (ptOldTarget)
		UnitSetTarget(ptUnit, ptOldTarget);
	else
		PathSetTargetCoordRaw((DWORD)ptUnit->ptPath, dwOldX, dwOldY);
}

void __fastcall SkillItemUseAtPoint(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, DWORD dwX, DWORD dwY, WORD wArg)
{
	SkillItemUse(ptUnit, dwSkill, dwLevel, NULL, dwX, dwY, wArg);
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
