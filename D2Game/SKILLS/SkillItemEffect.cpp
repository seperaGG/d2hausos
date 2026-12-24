#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\SKILLS\\SkillItemEffect.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "SkillAma.h"
#include "SkillDruid.h"
#include "SkillItemEffect.h"
#include "SkillNec.h"
#include "SkilPal.h"
#include "Skills.h"
#include "SkillSor.h"

#define MISSILE_NONE 65535
#define TELEPORT_TRIES 10
#define TELEPORT_RANGE 20

struct ITEMEFFECT
{
	int nSkillId;
	PFNSKILLFN pfnStart;
	int nMissile;
	PFNSKILLFN pfnDo;
};
typedef struct ITEMEFFECT ITEMEFFECT;

static const ITEMEFFECT sgtItemEffects[] =
	{
		{SKILL_INNER_SIGHT, NULL, MISSILE_NONE, SkillsInnerSight},
		{SKILL_SLOW_MISSILES, NULL, MISSILE_NONE, SkillsSlowMissiles},
		{SKILL_SORCERESS_START, NULL, 58, NULL},
		{SKILL_CHARGED_BOLT, NULL, MISSILE_NONE, SkillsChargedBolt},
		{SKILL_ICE_BOLT, NULL, 59, NULL},
		{SKILL_FROZEN_ARMOR, NULL, MISSILE_NONE, SkillsFrozenArmor},
		{SKILL_STATIC_FIELD, NULL, MISSILE_NONE, SkillsStaticField},
		{SKILL_FROST_NOVA, NULL, MISSILE_NONE, SkillsFrostNova},
		{SKILL_ICE_BLAST, NULL, 91, NULL},
		{SKILL_FIRE_BALL, NULL, 62, NULL},
		{SKILL_NOVA, NULL, MISSILE_NONE, SkillsSorNova},
		{SKILL_LIGHTNING, NULL, 98, NULL},
		{SKILL_FIRE_WALL, NULL, MISSILE_NONE, SkillsFireWall},
		{SKILL_ENCHANT, SkillsItemEffectSelf, MISSILE_NONE, SkillsEnchant},
		{SKILL_CHAIN_LIGHTNING, NULL, MISSILE_NONE, SkillsChainLightning},
		{SKILL_TELEPORT, SkillsItemEffectRandomSpot, MISSILE_NONE, SkillsTeleport},
		{SKILL_GLACIAL_SPIKE, NULL, 96, NULL},
		{SKILL_METEOR, NULL, MISSILE_NONE, SkillsMeteor},
		{SKILL_BLIZZARD, NULL, MISSILE_NONE, SkillsBlizzard},
		{SKILL_CHILLING_ARMOR, NULL, MISSILE_NONE, SkillsChillingArmor},
		{SKILL_HYDRA, SkillsHydraStart, MISSILE_NONE, SkillsHydra},
		{SKILL_FROZEN_ORB, NULL, MISSILE_NONE, SkillsFrozenOrb},
		{SKILL_NECROMANCER_START, NULL, MISSILE_NONE, SkillsAmplifyDamage},
		{SKILL_TEETH, NULL, MISSILE_NONE, SkillsTeeth},
		{SKILL_BONE_ARMOR, NULL, MISSILE_NONE, SkillsBoneArmor},
		{SKILL_DIM_VISION, NULL, MISSILE_NONE, SkillsDimVision},
		{SKILL_WEAKEN, NULL, MISSILE_NONE, SkillsWeaken},
		{SKILL_CORPSE_EXPLOSION, SkillsItemEffectCorpse, MISSILE_NONE, SkillsCorpseExplosion},
		{SKILL_IRON_MAIDEN, NULL, MISSILE_NONE, SkillsIronMaiden},
		{SKILL_TERROR, NULL, MISSILE_NONE, SkillsTerror},
		{SKILL_BONE_WALL, NULL, MISSILE_NONE, SkillsBoneWall},
		{SKILL_CONFUSE, NULL, MISSILE_NONE, SkillsConfuse},
		{SKILL_LIFE_TAP, NULL, MISSILE_NONE, SkillsLifeTap},
		{SKILL_POISON_EXPLOSION, SkillsItemEffectCorpse, MISSILE_NONE, SkillsPoisonExplosion},
		{SKILL_BONE_SPEAR, NULL, 192, NULL},
		{SKILL_DECREPIFY, NULL, MISSILE_NONE, SkillsDecrepify},
		{SKILL_BONE_PRISON, SkillsBonePrisonStart, MISSILE_NONE, SkillsBonePrison},
		{SKILL_LOWER_RESIST, NULL, MISSILE_NONE, SkillsLowerResist},
		{SKILL_POISON_NOVA, NULL, MISSILE_NONE, SkillsPoisonNova},
		{SKILL_BONE_SPIRIT, SkillsItemEffectAttacker, MISSILE_NONE, SkillsBoneSpirit},
		{SKILL_HOLY_BOLT, NULL, 55, NULL},
		{SKILL_BLESSED_HAMMER, NULL, MISSILE_NONE, SkillsBlessedHammer},
		{SKILL_FIST_OF_THE_HEAVENS, SkillsItemEffectAttacker, MISSILE_NONE, SkillsFistOfTheHeavens},
		{SKILL_FIRESTORM, NULL, MISSILE_NONE, SkillsFirestorm},
		{SKILL_MOLTEN_BOULDER, NULL, 453, NULL},
		{SKILL_ERUPTION, NULL, MISSILE_NONE, SkillsEruption},
		{SKILL_TWISTER, NULL, MISSILE_NONE, SkillsTwister},
		{SKILL_VOLCANO, NULL, MISSILE_NONE, SkillsVolcano},
		{SKILL_TORNADO, NULL, MISSILE_NONE, SkillsTornado},
};

BOOL __fastcall SkillsItemEffectSelf(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UnitSetTarget(hUnit, hUnit);
	return TRUE;
}

BOOL __fastcall SkillsItemEffectRandomSpot(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	void *hRoom;
	void *ptPath;
	DWORD dwPattern;
	DWORD dwMask;
	int nX;
	int nY;
	int i;

	hRoom = UnitGetPathRoom(hUnit);
	ptPath = hUnit->ptPath;
	dwPattern = PathGetCollisionPatternByUnit(hUnit);
	dwMask = PathGetCollisionMask(ptPath);
	for (i = 0; i < TELEPORT_TRIES; i++)
	{
		nX = (int)SeedRand(&hUnit->tSeed, TELEPORT_RANGE * 2) + (int)UnitGetX(hUnit) - TELEPORT_RANGE;
		nY = (int)SeedRand(&hUnit->tSeed, TELEPORT_RANGE * 2) + (int)UnitGetY(hUnit) - TELEPORT_RANGE;
		if (!CollisnTestPattern(hRoom, nX, nY, dwPattern, dwMask))
			break;
	}
	if (i >= TELEPORT_TRIES)
		return FALSE;
	PathSetTargetCoord(hUnit->ptPath, nX, nY);
	return TRUE;
}

BOOL __fastcall SkillsItemEffectCorpse(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	UNIT *hTarget;
	UNIT *hCorpse;

	hTarget = SUnitGetTarget(ptGame, hUnit);
	hCorpse = SkillsFindCorpseNear(hUnit, hTarget, SKILL_CORPSE_EXPLOSION, nLevel);
	if (hCorpse)
	{
		UnitSetTarget(hUnit, hCorpse);
		return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SkillsItemEffectAttacker(GAME *ptGame, UNIT *hUnit, int nLevel)
{
	if (!SUnitGetTarget(ptGame, hUnit))
		UnitSetTarget(hUnit, SUnitGetLastAttacker(ptGame, hUnit));
	return TRUE;
}

void __fastcall SkillsItemEffectOn(UNIT *hUnit, int nSkillId, int nLevel, UNIT *hTarget)
{
	if (hTarget && (!hUnit || !StatsGetState(hUnit, 54)))
	{
		SkillsItemEffectDo(hUnit, nSkillId, nLevel, hTarget, 0, 0);
		SUnitMsgItemEffectOn(hUnit, nSkillId, nLevel, hTarget->eType, hTarget->dwId);
	}
}

void __fastcall SkillsItemEffectDo(UNIT *hUnit, int nSkillId, int nLevel, UNIT *hTarget, int nX, int nY)
{
	const ITEMEFFECT *ptEffect;
	SKILLSTXT *ptSkillData;
	GAME *ptGame;
	UNIT *hOldTarget;
	int i;
	int nOldX;
	int nOldY;

	if (!hUnit)
		return;
	ptSkillData = (SKILLSTXT *)DataTblsGetSkill(nSkillId);
#line 167
	D2ASSERT(ptSkillData);
#line 168
	D2ASSERTMSG(ptSkillData->itemeffect, "Item assigned a skill effect, but the skill should not do effects");
	if (StatsGetState(hUnit, 54))
		return;
	ptEffect = NULL;
	for (i = 0; i < (int)(sizeof(sgtItemEffects) / sizeof(sgtItemEffects[0])); i++)
	{
		if (sgtItemEffects[i].nSkillId == nSkillId)
		{
			ptEffect = &sgtItemEffects[i];
			break;
		}
	}
	if (!ptEffect)
		return;
	ptGame = SUnitGetGame(hUnit);
	hOldTarget = SUnitGetTarget(ptGame, hUnit);
	nOldX = (int)PathGetTargetX(hUnit->ptPath);
	nOldY = (int)PathGetTargetY(hUnit->ptPath);
	if (hTarget)
		UnitSetTarget(hUnit, hTarget);
	else
		PathSetTargetCoord(hUnit->ptPath, nX, nY);
	if (!ptEffect->pfnStart || ptEffect->pfnStart(ptGame, hUnit, nLevel))
	{
		if (ptEffect->pfnDo)
			ptEffect->pfnDo(ptGame, hUnit, nLevel);
		if (ptEffect->nMissile != MISSILE_NONE)
			SkillsCreateMissile(ptGame, ptEffect->nMissile, hUnit, nLevel, 0, 0, 0, 0, FALSE);
	}
	PathGetTargetX(hUnit->ptPath);
	PathGetTargetY(hUnit->ptPath);
	SUnitGetTarget(ptGame, hUnit);
	if (hOldTarget)
		UnitSetTarget(hUnit, hOldTarget);
	else
		PathSetTargetCoord(hUnit->ptPath, nOldX, nOldY);
}

void __fastcall SkillsItemEffectAt(UNIT *hUnit, int nSkillId, int nLevel, int nX, int nY)
{
	if (hUnit && StatsGetState(hUnit, 54))
		return;
	SkillsItemEffectDo(hUnit, nSkillId, nLevel, NULL, nX, nY);
	SUnitMsgItemEffectAt(hUnit, nSkillId, nLevel, nX, nY);
}
