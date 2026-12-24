#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\MISSILES\\MissMode.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "../GAME/Event.h"
#include "../GAME/Targets.h"
#include "../ITEMS/Items.h"
#include "../MONSTER/MonsterMode.h"
#include "../MONSTER/MonsterUnique.h"
#include "../OBJECTS/Objects.h"
#include "Missiles.h"
#include "MissMode.h"
#include "../OBJECTS/ObjMode.h"
#include "../SKILLS/SkillBar.h"
#include "../PLAYER/PlrMsg.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitDmg.h"
#include "../AI/AiGeneral.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "../SKILLS/SkillSor.h"
#include "../SKILLS/SkilPal.h"
static UNIT *__fastcall MissModeCreateNearby(GAME *ptGame, UNIT *hMissile, int nRange, int nDelay, int eMissile, DWORD dwPattern);

#define UNIT_MONSTER		1
#define UNIT_OBJECT			2
#define UNIT_MISSILE		3
#define NUM_DIFFICULTY_LEVELS	3
#define NUM_MISSILE_CLASSES	385

typedef struct MISSSKILLSTXT MISSSKILLSTXT;
typedef struct MISSOBJECTSTXT MISSOBJECTSTXT;
typedef struct MISSLEVELDATA MISSLEVELDATA;
typedef struct UNITFINDARGS UNITFINDARGS;
typedef struct UNITFINDDATA UNITFINDDATA;
typedef struct SKILLFINDTARGET SKILLFINDTARGET;
typedef struct SKILLSUMMON SKILLSUMMON;
typedef struct SKILLSTATE SKILLSTATE;
typedef struct OBJOPERATE OBJOPERATE;
typedef struct PATHPOINT PATHPOINT;

typedef void (__fastcall *PFNRADAMENTCALLBACK)(GAME *ptGame, UNIT *hMissile, UNIT *hUnit, DWORD dwArg, DWORD dwUnused);

#define Objects31480	((PFNMISSILEHIT)ObjectThemeNone)

MISSILEMODECHART gptMissileModeChart[NUM_MISSILE_MODES] =
{
	{ NULL,                    0 },
	{ MissilesCollidePlayer,   132 },
	{ MissilesCollideMonster,  260 },
	{ MissilesCollideUnit,     388 },
	{ NULL,                    0 },
	{ MissilesCollideMonster,  260 },
	{ NULL,                    4 },
	{ MissilesCollideMissile,  64 },
	{ MissilesCollideUnit,     389 },
};

struct MISSILECHART
{
 	PFNMISSILEMODE		pfnMode;
 	PFNMISSILEHIT		pfnHit;
 	PFNMISSILEDAMAGE	pfnDamage;
};
static const MISSILECHART sgptMissileChart[NUM_MISSILE_CLASSES] =
{
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, MissModeDamageIceArrow },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModePoisonJav, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitFireBall, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModePlagueJavelin, MissModeHitPlagueJavelin, NULL },
	{ MissModeModeDefault, MissModeHitPotion, NULL },
	{ MissModeModeDefault, MissModeHitPotion, NULL },
	{ MissModeModeDefault, MissModeHitPotion, NULL },
	{ MissModeModeDefault, MissModeHitRancidGasPotion, NULL },
	{ MissModeModeDefault, MissModeHitChokingGasPotion, NULL },
	{ MissModeModeDefault, MissModeHitStranglingGasPotion, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitHolyBolt, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitFireBall, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFire, MissModeHitBlaze, MissModeDamageFire },
	{ MissModeModeFirewallMaker, NULL, NULL },
	{ MissModeModeFire, NULL, MissModeDamageFire },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitImmolationArrow, NULL },
	{ MissModeModeGuided, MissModeHitGuided, MissModeDamageGuidedArrow },
	{ MissModeModeDefault, MissModeHitFreezingArrow, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, MissModeDamageIceBlast },
	{ MissModeModeDefault, NULL, MissModeDamageBlessedHammer },
	{ MissModeModeDefault, MissModeHitChainLightning, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitGlacialSpike, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitMeteor, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeMonBlizCenter, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, MissModeDamageRogue },
	{ MissModeModeDefault, NULL, MissModeDamageRogue },
	{ MissModeModeDefault, NULL, MissModeDamageRogue },
	{ MissModeModeBatLightning, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFirewallMaker, NULL, NULL },
	{ MissModeModeFire, NULL, MissModeDamageFire },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitMeteor, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitSpiderGooLay, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitSpiderGoo, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitHowl, NULL },
	{ MissModeModeDefault, MissModeHitShout, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeBlizzardCenter, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFingerMageSpider, MissModeHitFingerMageSpider, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDiabWallMaker, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeGuided, MissModeHitGuided, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitLightningFury, NULL },
	{ MissModeModeBoneWallMaker, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitBattleCry, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeCloud, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFire, NULL, MissModeDamageFire },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitChainLightning, NULL },
	{ MissModeModeDefault, MissModeHitFistOfTheHeavens, NULL },
	{ MissModeModeDefault, MissModeHitHolyBolt, NULL },
	{ MissModeModeDefault, NULL, MissModeDamageWarcry },
	{ MissModeModeDefault, MissModeHitBattleCommand, NULL },
	{ MissModeModeDefault, MissModeHitBattleOrders, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitPantherPot, NULL },
	{ MissModeModeFire, NULL, MissModeDamageFire },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModePoisonJav, NULL, NULL },
	{ MissModeModePoisonJav, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitGrimWardStart, NULL },
	{ MissModeModeGrimWard, Objects31480, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitGrimWardStart, NULL },
	{ MissModeModeGrimWard, Objects31480, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitGrimWardStart, NULL },
	{ MissModeModeGrimWard, Objects31480, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitGrimWardScare, NULL },
	{ MissModeModeFrozenOrb, MissModeHitFrozenOrb, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFrozenOrbNova, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitChainLightning, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, MissModeHitMonGlacialSpike, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitFirehead, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitFireBall, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeCairnStones, MissModeHitCairnStones, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ NULL, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeGuided, MissModeHitGuided, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeFire, NULL, NULL },
	{ MissModeModeTowerChestSpawner, MissModeHitTowerChestSpawner, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitHellMeteorDown, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeRadamentDeath, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, MissModeHitOrbMist, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
	{ MissModeModeDefault, NULL, NULL },
};

static inline int MissModeRollStat(UNIT *hMissile, int nStatMin, int nStatMax)
{
	int nMin;
	int nMax;
	int nRange;
	int nRoll;

	nMin = StatsUnitGetValue(hMissile, nStatMin);
	nMax = StatsUnitGetValue(hMissile, nStatMax);
	if (!nMin && !nMax)
		return 0;
	if (nMin >= nMax)
		nMin = nMax;
	nRange = nMax - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hMissile->tSeed, nRange);
	else
		nRoll = 0;
	return nRoll + nMin;
}

void __fastcall MissModeApplyDamage(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hOwner;
	MISSILESTXT *ptTxt;
	DWORD dwResult;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	dwResult = 0;
#line 305
	D2WARN(UnitGetType (hMissile) == UNIT_MISSILE);
	if (!hOwner)
		return;
	SkillsFireMasteryDamage(hOwner, ptDamage);
	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	ptDamage->wFlags |= 1;
	if (hMissile->eType == UNIT_MISSILE)
	{
		ptDamage->wFlags |= 1;
		if (!StatsGetState(hTarget, 54))
		{
			if (ptTxt->GetHit)
				ptDamage->wFlags |= 4;
			if (ptTxt->KnockBack && SeedRand(&hMissile->tSeed, 100) < ptTxt->KnockBack)
				ptDamage->wFlags |= 8;
		}
	}
	if (ptDamage->nPhysicalDamage)
	{
		dwResult = SUnitDmgBlock(hOwner, hTarget, TRUE, TRUE);
		if ((dwResult & 1) && !ptTxt->GetHit && !ptTxt->KnockBack)
			ptDamage->wFlags = (WORD)((ptDamage->wFlags & 65534) | 16384);
	}
	if (dwResult & 8)
		ptDamage->wFlags |= 512;
	if (dwResult & 2)
		ptDamage->wFlags |= 256;
	if (dwResult & 1)
		ptDamage->wFlags |= 16;
	if (dwResult)
		ptDamage->wFlags &= 65534;
	ptDamage->dwHitClass = MissileGetHitClass(hMissile) | (ptDamage->dwHitClass & 240);
	if (!ptDamage->dwHitClass)
		ptDamage->dwFixedHitClass = 1;
	MonsterModeCriticalHit(hOwner, hTarget, ptDamage);
	if (ptDamage->wFlags & 1)
		SUnitDmgApply(ptGame, hOwner, hTarget, 1, ptDamage);
	SUnitDmgReact(ptGame, hOwner, hTarget, ptDamage);
}

int __fastcall MissModeHitBlaze(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nResult = 2;

	if (hTarget)
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hTarget == hOwner && StatsGetState(hOwner, 13))
			nResult = 0;
	}
	return nResult;
}

void __fastcall MissModeDamageIceArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->nFreezeLength = StatsUnitGetValue(hMissile, 56);
	ptDamage->nColdLength = 0;
}

int __fastcall MissModeHitFireBall(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nX;
	int nY;
	int nParam;
	DAMAGE tDamage;
	int i;

	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	nParam = ptTxt->Param1;
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nFireDamage = MissModeRollStat(hMissile, 48, 49);
	SUnitDmgSplash(ptGame, hMissile, nX, nY, nParam, &tDamage, FALSE, FALSE, NULL, 0);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = MissModeRollStat(hMissile, 21, 22);
	tDamage.nMagicDamage = MissModeRollStat(hMissile, 52, 52);
	tDamage.nLightningDamage = MissModeRollStat(hMissile, 50, 51);
	tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
	tDamage.nColdLength = StatsUnitGetValue(hMissile, 56);
	tDamage.nPoisonDamage = MissModeRollStat(hMissile, 57, 58);
	tDamage.nPoisonLength = StatsUnitGetValue(hMissile, 59);
	if (hTarget)
		MissModeApplyDamage(ptGame, hMissile, hTarget, &tDamage);
	return 1;
}

int __fastcall MissModeHitPotion(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	MISSILESTXT *ptTxt;
	int nX;
	int nY;
	DAMAGE tDamage;
	int i;
	int nParam;

	if (!(hTarget)) {
		ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
		nX = (int)UnitGetX(hMissile);
		nY = (int)UnitGetY(hMissile);
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nPhysicalDamage = MissModeRollStat(hMissile, 21, 22);
		tDamage.nFireDamage = MissModeRollStat(hMissile, 48, 49);
		tDamage.nMagicDamage = MissModeRollStat(hMissile, 52, 52);
		tDamage.nLightningDamage = MissModeRollStat(hMissile, 50, 51);
		tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
		tDamage.nColdLength = StatsUnitGetValue(hMissile, 56);
		tDamage.nPoisonDamage = MissModeRollStat(hMissile, 57, 58);
		tDamage.nPoisonLength = StatsUnitGetValue(hMissile, 59);
		nParam = ptTxt->Param1;
		if (SUnitDmgSplash(ptGame, hMissile, nX, nY, nParam, &tDamage, FALSE, FALSE, NULL, 0))
			return 1;
		else
			return 3;
	}
	return 0;
}

int __fastcall MissModeHitFreezingArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	int nParam;
	int nX;
	int nY;
	int i;

	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = MissModeRollStat(hMissile, 21, 22);
	tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
	tDamage.nFreezeLength = StatsUnitGetValue(hMissile, 56);

	if (SUnitDmgSplash(ptGame, hMissile, ((int)UnitGetX(hMissile)), ((int)UnitGetY(hMissile)), ((int)SkillsGetTypeParamOne(SKILL_FREEZING_ARROW)), &tDamage, FALSE, FALSE, NULL, 0))
		return 1;
	else
		return 3;
}

int __fastcall MissModeHitHolyBolt(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nMin;
	int nRange;
	int nRoll;
	int nLife;
	int nMaxLife;
	MONSTATSTXT *ptStats;

	if (hTarget)
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner && hOwner->eType == UNIT_PLAYER && (SUnitIsTargetPet(ptGame, hOwner, hTarget, SKILL_HOLY_BOLT) || SUnitIsTargetAlly(ptGame, hOwner, hTarget, SKILL_HOLY_BOLT)))
		{
			nMin = SkillsCalcParamOneByLevel(SKILL_HOLY_BOLT, MissileGetLevel(hMissile)) << 8;
			nRange
				= (SkillsCalcParamThreeByLevel(SKILL_HOLY_BOLT, MissileGetLevel(hMissile)) << 8) - nMin;
			if (nRange)
				nRoll = (int)SeedRand(&hMissile->tSeed, nRange);
			else
				nRoll = 0;
			nLife = StatsUnitGetValue(hTarget, 6);
			nMaxLife = StatsUnitCalcMaxHp(hTarget);
			nLife += nRoll + nMin;
			if (nLife > nMaxLife)
				nLife = nMaxLife;
			StatsUnitSetValue(hTarget, 6, nLife);
			UnitAddAnimOverlay(hTarget, 26, 0);
			return 1;
		}
		switch (hTarget->eType)
		{
		case UNIT_PLAYER:
		lFour:
			return 4;
		case UNIT_MONSTER:
			ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
			if (!ptStats->bLUndead && !ptStats->bHUndead)
				goto lFour;
			return 3;
		default:
			return 4;
		}
	}
	return 1;
}

int __fastcall MissModeHitBattleCommand(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	SkillsBattleCommandApply(ptGame, hTarget, hOwner, (int)MissileGetLevel(hMissile));
	return 1;
}

int __fastcall MissModeHitBattleOrders(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	SkillsBattleOrdersApply(ptGame, hTarget, hOwner, (int)MissileGetLevel(hMissile));
	return 1;
}

BOOL __fastcall MissModeCreateRingOfSixteen(GAME *ptGame, UNIT *hOwner, UNIT *hSpawn, int eMissile, int nType, int nLevel)
{
	MISSILESTXT *ptTxt = (MISSILESTXT *)MissileTblsGetMissile(eMissile);
	int anX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
	int anY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
	MISSILECREATE tCreate;
	int nStep;
	int i;

	if (!hOwner && !hSpawn)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 31;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hSpawn;
	tCreate.eMissile = eMissile;
	tCreate.nX = (int)UnitGetX(hSpawn);
	tCreate.nY = (int)UnitGetY(hSpawn);
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	tCreate.nVelocity = ptTxt->Param1 << 7;
	for (i = 0; i < 16; i += 2)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissilesCreate(ptGame, &tCreate);
	}
	tCreate.nVelocity = ptTxt->Param2 << 7;
	if (nType == 2)
		nStep = 2;
	else if (nType == 3)
		nStep = 1;
	else
		return TRUE;
	for (i = 1; i < 16; i += nStep)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

int __fastcall MissModeHitPlagueJavelin(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{

	if (!hTarget)
		hTarget = hMissile;
	MissModeCreateRingOfSixteen(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, MISSILE_PLAGUEJAVCLOUD, 3, (int)MissileGetLevel(hMissile));
	return 3;
}

int __fastcall MissModeHitRancidGasPotion(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{

	if (!hTarget)
		hTarget = hMissile;
	MissModeCreateRingOfSixteen(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, MISSILE_RANCIDGASCLOUD, 1, (int)MissileGetLevel(hMissile));
	return 3;
}

int __fastcall MissModeHitChokingGasPotion(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{

	if (!hTarget)
		hTarget = hMissile;
	MissModeCreateRingOfSixteen(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, MISSILE_CHOKINGGASCLOUD, 2, (int)MissileGetLevel(hMissile));
	return 3;
}

int __fastcall MissModeHitStranglingGasPotion(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{

	if (!hTarget)
		hTarget = hMissile;
	MissModeCreateRingOfSixteen(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, MISSILE_STRANGLINGGASCLOUD, 3, (int)MissileGetLevel(hMissile));
	return 3;
}

BOOL __fastcall MissModeCreateRingOfEight(GAME *ptGame, UNIT *hOwner, UNIT *hSpawn, int eMissile, int nType, int nLevel)
{
	MISSILESTXT *ptTxt = (MISSILESTXT *)MissileTblsGetMissile(eMissile);
	int anX[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
	int anY[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };
	MISSILECREATE tCreate;
	int i;

	if (!hOwner && !hSpawn)
		return FALSE;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 31;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hSpawn;
	tCreate.eMissile = eMissile;
	tCreate.nX = (int)UnitGetX(hSpawn);
	tCreate.nY = (int)UnitGetY(hSpawn);
	tCreate.nLevel = nLevel;
	tCreate.nSubLoops = nLevel - 1;
	tCreate.nVelocity = ptTxt->Param1 << 7;
	for (i = 0; i < 8; i++)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissilesCreate(ptGame, &tCreate);
	}
	return TRUE;
}

int __fastcall MissModeHitPantherPot(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{

	if (!hTarget)
		hTarget = hMissile;
	MissModeCreateRingOfEight(ptGame, SUnitGetOwner(ptGame, hMissile), hTarget, MISSILE_RANCIDGASCLOUD, 1, (int)MissileGetLevel(hMissile));
	return 3;
}

void __fastcall MissModeDamageRogue(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner && (hOwner->dwFlags0 & 512))
	{
		if (!hTarget)
			return;
		if (hTarget->eType == UNIT_MONSTER)
		{
			if (MonsterUniqueIsCounted(((MONSTERDATA *)hTarget->uTypeData)->ptUnique))
				return;
			if (SeedRand(&hOwner->tSeed, 100) >= 50)
				return;
		}
		hTarget->dwFlags0 |= 131072;
		return;
	}
	if (hTarget)
		hTarget->dwFlags0 |= 131072;
}

void __fastcall MissModeDamageWarcry(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->nStunLength = SkillsCalcParamOneByLevel(SKILL_WAR_CRY, MissileGetLevel(hMissile));
}

int __fastcall MissModeHitImmolationArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	int nParam;
	int nX;
	int nY;
	int i;

	MissilesCreateInRadius(ptGame, hMissile, (int)SkillsGetTypeParamOne(SKILL_IMMOLATION_ARROW), MISSILE_IMMOLATIONFIRE);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = MissModeRollStat(hMissile, 21, 22);
	tDamage.nFireDamage = MissModeRollStat(hMissile, 48, 49);

	if (SUnitDmgSplash(ptGame, hMissile, ((int)UnitGetX(hMissile)), ((int)UnitGetY(hMissile)), ((int)SkillsGetTypeParamTwo(SKILL_IMMOLATION_ARROW)), &tDamage, FALSE, FALSE, NULL, 0))
		return 1;
	else
		return 3;
}

void __fastcall MissModeDamageIceBlast(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	ptDamage->nFreezeLength = SkillsCalcParamOneByLevel(SKILL_ICE_BLAST, MissileGetLevel(hMissile));
}

void __fastcall MissModeDamageBlessedHammer(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	MONSTATSTXT *ptStats;

	if (hTarget->eType != UNIT_MONSTER)
		return;
	ptStats = (MONSTATSTXT *)MonsterTblsGetStats(hTarget->dwClassId);
	if (ptStats->bLUndead || ptStats->bHUndead)
		ptDamage->nPhysicalDamage += ptDamage->nPhysicalDamage >> 1;
}

int __fastcall MissModeHitChainLightning(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nSkill;
	int nX;
	int eClass;
	int nJumps;
	int nY;
	SKILLFINDTARGET tFind;
	MISSILECREATE tCreate;
	UNIT *hPrev;
	UNIT *hBolt;
	int i;

	hPrev = hTarget;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nJumps = (int)MissileGetScratchFirst(hMissile);
	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	eClass = hMissile->dwClassId;
	switch (eClass)
	{
	case 93:
		nSkill = 53;
		break;
	case 232:
		nSkill = 34;
		break;
	default:
		return 3;
	}
	if (nJumps <= 1 || !hTarget || !hOwner)
		return 3;
	memset(&tFind, 0, sizeof(tFind));
	tFind.hUnit = hOwner;
	tFind.dwUnitId = hTarget->dwId;
	tFind.dwFlags = 3;
	tFind.nX = nX;
	tFind.nY = nY;
	tFind.nRange = (int)SkillsGetTypeParamOne(nSkill);
	hTarget = SkillsFindTarget(ptGame, &tFind);
	if (!hTarget || hTarget == hPrev)
		return 3;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.hSource = hOwner;
	tCreate.dwFlags = 33;
	tCreate.hTarget = hTarget;
	tCreate.eMissile = eClass;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = (int)UnitGetX(hTarget);
	tCreate.nDY = (int)UnitGetY(hTarget);
	tCreate.nLevel = (int)MissileGetLevel(hMissile);
	hBolt = MissilesCreate(ptGame, &tCreate);
	if (hBolt)
		MissileSetScratchFirst(hBolt, nJumps - 1);
	return 3;
}

int __fastcall MissModeHitFistOfTheHeavens(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hUnit;
	UNIT *hOwner;
	int nX;
	int nY;
	GAMEROOM *hRoom;
	UNITFINDDATA tFind;
	UNITFINDARGS tArgs;
	MISSILECREATE tCreate;
	int nLevel;
	int nMax;
	DWORD dwId;
	int i;

	if (hTarget)
		return 0;

	hUnit = SUnitFind(ptGame, MissileGetScratchFirst(hMissile), MissileGetScratchSecond(hMissile));
	if (!hUnit)
		return 0;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return 0;
	MissModeHitUnit(ptGame, hMissile, hUnit, NULL);
	nX = (int)UnitGetX(hUnit);
	nY = (int)UnitGetY(hUnit);
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.dwFlags = 9859;
	tArgs.hExcluded = hOwner;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nDistance = 20;
	tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
	FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
	hRoom = (GAMEROOM *)DungeonFindRoomGame((GAMEROOM *)UnitGetPathRoom(hMissile), nX, nY);
	if (!hRoom)
		return 0;
	UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, 20, 0, &tArgs);
	tFind.dwFlags = 9859;
	UnitFindsFindUnits(&tFind);
	nLevel = (int)MissileGetLevel(hMissile);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hUnit;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 234;
	nMax = SkillsCalcParamOneByLevel(SKILL_FIST_OF_THE_HEAVENS, nLevel);
	for (i = 0; i < tFind.nNumUnits && nMax > 0; i++)
	{
		if (SUnitIsHostile(ptGame, hOwner, tFind.phUnitsArray[i]))
		{
			tCreate.nDX = (int)UnitGetX(tFind.phUnitsArray[i]);
			tCreate.nDY = (int)UnitGetY(tFind.phUnitsArray[i]);
			if (tCreate.nDX != nX || tCreate.nDY != nY)
				MissilesCreate(ptGame, &tCreate);
		}
	}
	UnitFindsFreeArray((UNITFINDSRECORD *)&tFind);
	FieldTblsFreePair(tArgs.pFieldPair);
	return 1;
}

int __fastcall MissModeHitGlacialSpike(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int nX;
	int nY;
	int nLevel;
	int nParam;
	int nLength;
	DAMAGE tDamage;
	int i;

	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	nLevel = (int)MissileGetLevel(hMissile);
	nParam = SkillsCalcParamOneByLevel(SKILL_GLACIAL_SPIKE, nLevel);
	nLength = SkillsCalcParamThreeByLevel(SKILL_GLACIAL_SPIKE, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
	tDamage.nFreezeLength = nLength;
	if (SUnitDmgSplash(ptGame, hMissile, nX, nY, nParam, &tDamage, FALSE, FALSE, NULL, 0))
		return 1;
	else
		return 3;
}

int __fastcall MissModeHitMonGlacialSpike(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int nX;
	int nY;
	int nLevel;
	int nParam;
	int nLength;
	DAMAGE tDamage;
	int i;

	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	nLevel = (int)MissileGetLevel(hMissile);
	nParam = SkillsCalcParamOneByLevel(SKILL_PRIMESPIKE, nLevel);
	nLength = SkillsCalcParamThreeByLevel(SKILL_PRIMESPIKE, nLevel);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
	tDamage.nFreezeLength = nLength;
	if (SUnitDmgSplash(ptGame, hMissile, nX, nY, nParam, &tDamage, FALSE, FALSE, NULL, 0))
		return 1;
	else
		return 3;
}

int __fastcall MissModeHitMeteor(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int nResult = 1;
	int anX[18] = { 2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4 };
	int anY[18] = { -2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2 };
	int nSkill;
	int nX;
	int nY;
	int nParam;
	UNIT *hOwner;
	int nLevel;
	int nMin;
	int nRange;
	int nRoll;
	MISSILECREATE tCreate;
	DAMAGE tDamage;
	int i;

	switch (hMissile->dwClassId)
	{
	case 101:
		nSkill = 56;
		break;
	case 133:
		nSkill = 171;
		break;
	default:
		return 1;
	}
	nLevel = (int)MissileGetLevel(hMissile);
	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	nParam = SkillsCalcParamOneByLevel(nSkill, nLevel);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return 1;
	memset(&tDamage, 0, sizeof(tDamage));
	nMin = SkillsCalcEMinByLevel(nSkill, nLevel);
	nRange = SkillsCalcEMaxByLevel(nSkill, nLevel) - nMin;
	if (nRange)
		nRoll = (int)SeedRand(&hMissile->tSeed, nRange);
	else
		nRoll = 0;
	tDamage.nFireDamage = (nRoll + nMin) << 8;
	tDamage.dwFlags0 = 4;
	if (!SUnitDmgSplash(ptGame, hMissile, nX, nY, nParam, &tDamage, FALSE, FALSE, NULL, 1411))
		nResult = 3;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32769;
	tCreate.hSource = hOwner;
	tCreate.nLevel = nLevel;
	tCreate.eMissile = 240;
	tCreate.nRange = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	for (i = 0; i < 18; i++)
	{
		tCreate.nX = anX[i] + nX;
		tCreate.nY = anY[i] + nY;
		MissilesCreate(ptGame, &tCreate);
	}
	return nResult;
}

int __fastcall MissModeHitBattleCry(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nLevel;
	SKILLSTATE tState;
	STATLIST *hList;
	int i;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	nLevel = (int)MissileGetLevel(hMissile);
	if (!hOwner || !hTarget)
		return 0;
	if (SUnitIsDead(hTarget))
		return 0;
	if (!SUnitIsHostile(ptGame, hOwner, hTarget))
		return 0;
	memset(&tState, 0, sizeof(tState));
	tState.hSource = hOwner;
	tState.hTarget = hTarget;
	tState.nSkill = 146;
	tState.nLevel = nLevel;
	tState.nDuration = SkillsCalcParamOneByLevel(SKILL_BATTLE_CRY, nLevel);
	tState.dwStatId = 171;
	tState.nStatValue = SkillsCalcParamThreeByLevel(SKILL_BATTLE_CRY, nLevel);
	tState.dwState = 89;
	tState.pfnRemove = 0;
	hList = (STATLIST *)SkillsSetState(&tState);
	if (hList)
		StatsListSetValueB(hList, 25, SkillsCalcParamFiveByLevel(SKILL_BATTLE_CRY, nLevel));
	return 0;
}

int __fastcall MissModeModeCloud(GAME *ptGame, UNIT *hMissile)
{
	GAMEROOM *hRoom;
	PATH *ptPath;
	int nX;
	int nY;

	hRoom = (GAMEROOM *)UnitGetPathRoom(hMissile);
	ptPath = hMissile->ptPath;
	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	if (!ptPath || !PathGetVelocity(ptPath))
		CollisnSetPoint(hRoom, nX, nY, 64);
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModePoisonJav(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	int nLevel;
	int i;

	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 13;
		tCreate.hSpawnLocation = tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.eMissile = 39;
		tCreate.nX = (int)UnitGetX(hMissile);
		tCreate.nY = (int)UnitGetY(hMissile);
		nLevel = StatsUnitGetValue(hMissile, 12);
		tCreate.nSubLoops = nLevel * 2 - 2;
		tCreate.nLevel = nLevel;
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModePlagueJavelin(GAME *ptGame, UNIT *hMissile)
{
	MISSILECREATE tCreate;
	int nLevel;
	int i;

	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 13;
		tCreate.hSpawnLocation = tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.eMissile = 221;
		tCreate.nX = (int)UnitGetX(hMissile);
		tCreate.nY = (int)UnitGetY(hMissile);
		nLevel = StatsUnitGetValue(hMissile, 12);
		tCreate.nSubLoops = nLevel * 2 - 2;
		tCreate.nLevel = nLevel;
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFire(GAME *ptGame, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	int nFrame;
	int nRange;
	int nRoll;

	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	nFrame = UNIT8(hMissile)->nAnimPos >> 8;
	CollisnSetSize((GAMEROOM *)UnitGetPathRoom(hMissile), UnitGetX(hMissile), UnitGetY(hMissile), UnitGetSizeX(hMissile), 64);
	if (nFrame == ptTxt->SubStart - 1)
	{
		nRange = ptTxt->SubStop - ptTxt->SubStart;
		if (nRange)
			nRoll = (int)SeedRand(&hMissile->tSeed, nRange);
		else
			nRoll = 0;
		UNIT8(hMissile)->nAnimPos = (nRoll + nFrame) << 8;
	}
	else if ((int)MissileGetRangeLeft(hMissile) == ptTxt->SubStart)
		UNIT8(hMissile)->nAnimPos = (ptTxt->SubStart - 3) << 8;
	else if ((int)MissileGetRangeLeft(hMissile) < (int)ptTxt->SubStart)
	{
		nFrame -= 2;
		if (nFrame < 0)
			nFrame = 0;
		UNIT8(hMissile)->nAnimPos = nFrame << 8;
	}
	return MissModeModeDefault(ptGame, hMissile);
}

void __fastcall MissModeDamageFire(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	if (SeedRand(&hMissile->tSeed, 100) < 15)
		ptDamage->wFlags |= 16384;
}

int __fastcall MissModeModeFirewallMaker(GAME *ptGame, UNIT *hMissile)
{
	int nX;
	int nY;
	MISSILECREATE tCreate;
	int i;

	if (!SUnitGetOwner(ptGame, hMissile))
		return 2;
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		nX = (int)UnitGetX(hMissile);
		nY = (int)UnitGetY(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = StatsUnitGetValue(hMissile, 12);
		if (hMissile->dwClassId != 130)
			tCreate.eMissile = 69;
		else if (tCreate.hSource->dwClassId != 45)
			tCreate.eMissile = 131;
		else
			tCreate.eMissile = 331;
		tCreate.nDX = (int)UnitGetX(hMissile);
		tCreate.nDY = (int)UnitGetY(hMissile);
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeBoneWallMaker(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hTargetUnit;
	UNIT *hOwner;
	SKILLSUMMON tSummon;
	UNIT *hWall;
	int nLevel;
	int nLife;
	int i;

	if (!(!SUnitGetOwner(ptGame, hMissile)))
	{
		if (!MissileGetScratchSecond(hMissile))
			return 2;
		if (StepTestSquareCrossed(hMissile->ptPath))
		{
			hOwner = SUnitGetOwner(ptGame, hMissile);
			hTargetUnit = SUnitFind(ptGame, UNIT_MONSTER, MissileGetScratchFirst(hMissile));
			if (hOwner && hTargetUnit)
			{
				memset(&tSummon, 0, sizeof(tSummon));
				tSummon.dwFlags = 13;
				tSummon.hOwner = hOwner;
				tSummon.dwClassId = 344;
				tSummon.dwAiKind = 1;
				tSummon.dwMode = 8;
				tSummon.nX = (int)UnitGetX(hMissile);
				tSummon.nY = (int)UnitGetY(hMissile);
				tSummon.dwPetType = 0;
				hWall = SkillsSummon(ptGame, &tSummon);
				if (hWall)
				{
					AiSetOwner(ptGame, hWall, MissileGetScratchFirst(hMissile), 1, 0, 0);
					AiAddMinion(ptGame, hTargetUnit, hWall);
					MonsterUniqueAddMod(ptGame, hWall, 15, 0);
					nLevel = (int)SkillsCalcNodeLevel(hOwner, (SKILL *)SkillsFindByKey(hOwner, 78), 1);
					nLife = StatsUnitCalcMaxHp(hWall);
					nLife += (int)SkillsGetTypeParamOne(SKILL_BONE_WALL) * (nLevel - 1) * nLife / 100;
					StatsUnitSetValue(hWall, 6, nLife);
					StatsUnitSetValue(hWall, 7, nLife);
					TargetsAddToFurtherList(ptGame, hWall, 0, 9);
					MissileSetScratchSecond(hMissile, MissileGetScratchSecond(hMissile) - 1);
				}
			}
		}
		return MissModeModeDefault(ptGame, hMissile);
	}
	return 2;
}

int __fastcall MissModeModeGrimWard(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hOwner;
	MISSILECREATE tCreate;
	UNIT *hScare;
	int i;

	if (!((int)MissileCalcRangeUsed(hMissile) % 6))
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner)
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = 2;
			tCreate.hSource = hOwner;
			tCreate.hSpawnLocation = hMissile;
			tCreate.nLevel = (int)MissileGetLevel(hMissile);
			tCreate.eMissile = 259;
			tCreate.nDX = 10 - (int)SeedRand(&hMissile->tSeed, 20);
			tCreate.nDY = 10 - (int)SeedRand(&hMissile->tSeed, 20);
			hScare = MissilesCreate(ptGame, &tCreate);
			if (hScare)
				MissileSetScratchFirst(hScare, hMissile->dwId);
		}
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitGrimWardScare(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hWard;
	int nRange;
	DWORD dwDuration;

	if (hTarget && hTarget->eType == UNIT_MONSTER)
	{
		hWard = SUnitFind(ptGame, UNIT_MISSILE, MissileGetScratchFirst(hMissile));
		if (hWard)
		{
			nRange = SkillsCalcParamOneByLevel(SKILL_GRIM_WARD, MissileGetLevel(hMissile));
			if ((int)UnitGetProximityMetric(hWard, hTarget) < nRange)
			{
				dwDuration = SkillsGetTypeParamSix(SKILL_GRIM_WARD);
				MonsterScare(ptGame, hWard, hTarget, SkillsGetTypeParamFive(SKILL_GRIM_WARD), dwDuration);
			}
		}
	}
	return 1;
}

int __fastcall MissModeModeFrozenOrb(GAME *ptGame, UNIT *hMissile)
{
	int anX[64] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	};
	int anY[64] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	};
	int nDirections;
	int nDirection;
	UNIT *hOwner;
	MISSILECREATE tCreate;
	int i;

	nDirections = 64;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hOwner)
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 2;
		tCreate.hSource = hOwner;
		tCreate.hSpawnLocation = hMissile;
		tCreate.nLevel = (int)MissileGetLevel(hMissile);
		tCreate.eMissile = 261;
		nDirection = (int)MissileGetScratchFirst(hMissile);
#line 1567
		D2ASSERT(nDirection < nDirections);
#line 1568
		D2ASSERT(nDirection >= 0);
		tCreate.nDX = anX[nDirection];
		tCreate.nDY = anY[nDirection];
		MissilesCreate(ptGame, &tCreate);
		nDirection = (nDirection + 19) % 64;
		MissileSetScratchFirst(hMissile, nDirection);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFrozenOrbNova(GAME *ptGame, UNIT *hMissile)
{
	int nFrame;
	PATH *ptPath;
	int nA;
	int nB;
	int nOldA;
	int nNegB;
	int nY;

	nFrame = (int)MissileCalcRangeUsed(hMissile);
	if (nFrame < 6 && !(nFrame % 2))
	{
		ptPath = hMissile->ptPath;
		nA = (int)MissileGetScratchFirst(hMissile);
		nB = (int)MissileGetScratchSecond(hMissile);
		if (nA > 0)
		{
			if (nB > 0)
				nNegB = -nB;
			else
				nNegB = -nB;
		}
		else
			nNegB = -nB;
		nOldA = nA;
		nA = (nA + nNegB) / 2;
		nB = (nOldA + nB) / 2;
		nY = (int)UnitGetY(hMissile) + nB;
		PathSetTargetCoord(ptPath, UnitGetX(hMissile) + nA, nY);
		PathCompute(ptPath, hMissile);
		MissileSetScratchFirst(hMissile, nA);
		MissileSetScratchSecond(hMissile, nB);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitFrozenOrb(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int anX[64] =
	{
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
	};
	int anY[64] =
	{
		0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
		30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
		0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
		-30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
	};
	UNIT *hOwner;
	MISSILECREATE tCreate;
	UNIT *hShard;
	int i;

	if (hTarget)
		return 3;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return 3;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 2;
	tCreate.hSource = hOwner;
	tCreate.hSpawnLocation = hMissile;
	tCreate.nLevel = (int)MissileGetLevel(hMissile);
	tCreate.eMissile = 262;
	for (i = 0; i < 64; i += 4)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		hShard = MissilesCreate(ptGame, &tCreate);
		if (hShard)
		{
			MissileSetScratchFirst(hShard, anX[i]);
			MissileSetScratchSecond(hShard, anY[i]);
		}
	}
	return 3;
}

int __fastcall MissModeHitGrimWardStart(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int eMissile;
	UNIT *hOwner;
	int nLevel;
	int nRange;
	MISSILECREATE tCreate;
	int i;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	nLevel = (int)MissileGetLevel(hMissile);
	if (!hOwner)
		return 1;
	switch (hMissile->dwClassId)
	{
	case 249:
		eMissile = 250;
		break;
	case 252:
		eMissile = 253;
		break;
	case 255:
		eMissile = 256;
		break;
	default:
		return 1;
	}
	nRange = SkillsCalcParamThreeByLevel(SKILL_GRIM_WARD, nLevel);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 32769;
	tCreate.hSource = hOwner;
	tCreate.eMissile = eMissile;
	tCreate.nRange = nRange;
	tCreate.nLevel = nLevel;
	tCreate.nX = (int)UnitGetX(hMissile);
	tCreate.nY = (int)UnitGetY(hMissile);
	MissilesCreate(ptGame, &tCreate);
	return 1;
}

int __fastcall MissModeModeBatLightning(GAME *ptGame, UNIT *hMissile)
{
	int nX;
	int nY;
	MISSILECREATE tCreate;
	int i;

	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 1;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel(hMissile);
		tCreate.eMissile = 124;
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeMonBlizCenter(GAME *ptGame, UNIT *hMissile)
{
	int nLevel;
	int nDelay;
	int nRange;

	nLevel = (int)MissileGetLevel(hMissile);
	nRange = nLevel + 5;
	nDelay = 8 - nLevel;
	if (nDelay < 3)
		nDelay = 3;
	MissModeCreateNearby(ptGame, hMissile, nRange, nDelay, MISSILE_BLIZZARD1, 5);
	return MissModeModeDefault(ptGame, hMissile);
}

static UNIT *__fastcall MissModeCreateNearby(GAME *ptGame, UNIT *hMissile, int nRange, int nDelay, int eMissile, DWORD dwPattern)
{
	UNIT *hOwner;
	MISSILECREATE tCreate;
	int nSpan;
	int nRollX;
	int nRollY;
	DWORD dwSeed;
	D2SEED *ptSeed;
	int i;

#line 176
	D2ASSERT(nDelay);
	if (!((int)MissileGetRangeLeft(hMissile) % nDelay))
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (!hOwner)
			return NULL;
		ptSeed = &hMissile->tSeed;
		dwSeed = UnitGetX(hMissile);
		dwSeed += MissileGetRangeLeft(hMissile);
		SeedSet(ptSeed, dwSeed);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 3;
		tCreate.hSource = hOwner;
		tCreate.nLevel = (int)MissileGetLevel(hMissile);
		tCreate.eMissile = eMissile;
		nRange--;
		nSpan = nRange * 2;
		if (nSpan)
			nRollX = (int)SeedRand(ptSeed, nSpan);
		else
			nRollX = 0;
		nRollX = nRange - nRollX;
		if (nSpan)
			nRollY = (int)SeedRand(&hMissile->tSeed, nSpan); else
			nRollY = 0;
		tCreate.nX = (int)UnitGetX(hMissile) + nRollX;
		tCreate.nY = (int)UnitGetY(hMissile) + (nRange - nRollY);
		if (!UnitGetPathRoom(hMissile))
			return NULL;
		if (CollisnTestPoint((GAMEROOM *)UnitGetPathRoom(hMissile), tCreate.nX, tCreate.nY, dwPattern))
			return NULL;
		return MissilesCreate(ptGame, &tCreate); }
	return NULL;
}

int __fastcall MissModeModeBlizzardCenter(GAME *ptGame, UNIT *hMissile)
{

	MissModeCreateNearby(ptGame, hMissile, (int)SkillsGetTypeParamOne(SKILL_BLIZZARD), (int)SkillsGetTypeParamThree(SKILL_BLIZZARD), MISSILE_BLIZZARD1, 5);
	return MissModeModeDefault(ptGame, hMissile);
}

static __inline void MissModeGuidedSteer(UNIT *hFound, UNIT *hMissile)
{
	MISSILESTXT *ptTxt;
	PATH *ptPath;
	int nRange;
	int nDistance;
	DWORD dwStep;
	int nX;
	int nY;

	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	ptPath = hMissile->ptPath;
	if (hFound && SUnitIsDead(hFound))
		hFound = NULL;
	nRange = ((int)MissileGetLevel(hMissile) - 1) * ptTxt->LevRange + ptTxt->Range;
	MissileSetRange(hMissile, nRange);
	MissileSetRangeLeft(hMissile, nRange);
	if (hFound)
	{
		PathSetTarget(ptPath, hFound);
		MissileSetScratchFirst(hMissile, 5);
		nDistance = (int)UnitGetProximityMetric(hMissile, hFound);
	}
	else
	{
		dwStep = MissileGetScratchSecond(hMissile);
		nX = (int)UnitGetX(hMissile) + (short)LOWORD(dwStep);
		nY = (int)UnitGetY(hMissile) + (short)HIWORD(dwStep);
		PathSetTargetCoord(ptPath, nX, nY);
		MissileSetScratchFirst(hMissile, 6);
		nDistance = UnitUtilGetDistance(hMissile, nX, nY);
	}
	if (nDistance >= 25)
		return;
	PathCompute(ptPath, hMissile);
}

static __inline BOOL MissModeGuidedSeek(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hOwner;
	int nRadius;
	SKILLFINDTARGET tFind;
	int i;

	if (MissileGetScratchFirst(hMissile) & 4)
		return TRUE;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return TRUE;
	switch (hMissile->dwClassId)
	{
	case 86:
		nRadius = (int)SkillsGetTypeParamOne(22);
		break;
	case 193:
		nRadius = (int)SkillsGetTypeParamOne(93);
		break;
	case 329:
		nRadius = (int)SkillsGetTypeParamOne(211);
		break;
	default:
		return TRUE;
	}
	memset(&tFind, 0, sizeof(tFind));
	tFind.dwFlags = 3;
	tFind.hUnit = hOwner;
	tFind.dwUnitId = 0xFFFFFFFF;
	tFind.nX = (int)UnitGetX(hMissile);
	tFind.nY = (int)UnitGetY(hMissile);
	tFind.nRange = nRadius;
	MissModeGuidedSteer(SkillsFindTarget(ptGame, &tFind), hMissile);
	return FALSE;
}

int __fastcall MissModeHitGuided(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	PATH *ptPath;
	WORD wSight;
	DWORD dwFlags;

	ptPath = hMissile->ptPath;
	if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hMissile)))
		return 1;
	if (!hTarget && (MissileGetScratchFirst(hMissile) & 4))
		return 1;
	wSight = PathGetLineOfSight(ptPath);
	if (!hTarget && (wSight & 4))
		return 1;
	dwFlags = MissileGetScratchFirst(hMissile);
	if (dwFlags & 1)
	{
		if (hTarget && hTarget != SUnitGetTarget(ptGame, hMissile))
			return 4;
	}
	else if (dwFlags & 2)
	{
		if ((int)MissileGetRangeLeft(hMissile) <= 0)
		{
			if (MissModeGuidedSeek(ptGame, hMissile))
				return 1;
			return 4;
		}
		if (dwFlags & 4)
			return 3;
		else
			return 4;
	}
	return 3;
}

int __fastcall MissModeHitLightningFury(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	UNIT *hFinder;
	int nX;
	int nY;
	UNITFINDARGS tArgs;
	UNITFINDDATA tFind;
	void *hRoom;
	int nLevel;
	int nCount;
	int nMax;
	MISSILECREATE tCreate;
	UNIT *hUnit;
	int i;
	int j;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!(!hOwner))
	{
		hFinder = SUnitGetOwner(ptGame, hMissile);
		nX = (int)UnitGetX(hMissile);
		nY = (int)UnitGetY(hMissile);
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.dwFlags = 8835;
		tArgs.hExcluded = hFinder;
		tArgs.nX = nX;
		tArgs.nY = nY;
		tArgs.nDistance = (int)SkillsGetTypeParamThree(SKILL_LIGHTNING_FURY);
		tArgs.pFieldPair = (DWORD *)FieldTblsAllocPair();
		FieldTblsSetPair(tArgs.pFieldPair, nX, nY);
		hRoom = (GAMEROOM *)DungeonFindRoomGame(UnitGetPathRoom(hMissile), nX, nY);
		if (hRoom)
		{
			UnitFindsInit(ptGame->pMemPool, &tFind, hRoom, nX, nY, SkillsGetTypeParamThree(SKILL_LIGHTNING_FURY), 0, &tArgs);
			tFind.dwFlags = 8835;
			UnitFindsFindUnits(&tFind);
			FieldTblsFreePair(tArgs.pFieldPair);
		}
		nLevel = (int)MissileGetLevel(hMissile);
		nCount = 0;
		nMax = SkillsCalcParamOneByLevel(SKILL_LIGHTNING_FURY, nLevel);
		for (i = 0; i < tFind.nNumUnits && nCount < nMax; i++)
		{
			hUnit = tFind.phUnitsArray[i];
			if (hTarget != hUnit && SUnitIsHostile(ptGame, hOwner, hUnit))
			{
				memset(&tCreate, 0, sizeof(tCreate));
				tCreate.dwFlags = 32;
				tCreate.hSource = hOwner;
				tCreate.hSpawnLocation = hMissile;
				tCreate.nLevel = nLevel;
				tCreate.eMissile = 231;
				tCreate.nDX = (int)UnitGetX(hUnit);
				tCreate.nDY = (int)UnitGetY(hUnit);
				MissilesCreate(ptGame, &tCreate);
				nCount++;
			}
		}
		UnitFindsFreeArray(&tFind);
		return 3;
	}
	return 3;
}

void __fastcall MissModeDamageGuidedArrow(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, DAMAGE *ptDamage)
{
	int nPercent;

	nPercent = SkillsCalcParamThreeByLevel(SKILL_GUIDED_ARROW, MissileGetLevel(hMissile));
	ptDamage->nPhysicalDamage = ptDamage->nPhysicalDamage * nPercent / 100 + ptDamage->nPhysicalDamage;
}

int __fastcall MissModeModeGuided(GAME *ptGame, UNIT *hMissile)
{
	UNIT *hOwner;
	PATH *ptPath;
	UNIT *hTarget;
	int nDistance;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!(!hOwner))
	{
		if (SUnitIsDead(hOwner))
			return 2;
		if (DungeonRoomIsTown((DUNGEONROOM *)UnitGetPathRoom(hMissile)))
			return 2;
		if (MissileGetScratchFirst(hMissile) & 1)
		{
			SUnitUpdateTarget(ptGame, hMissile);
			ptPath = hMissile->ptPath;
			hTarget = SUnitGetTarget(ptGame, hMissile);
			if (hTarget && !SUnitIsDead(hTarget) && SUnitIsHostile(ptGame, hOwner, hTarget) && !((int)MissileGetRangeLeft(hMissile) % 5))
			{
				nDistance = (int)UnitGetProximityMetric(hMissile, hTarget);
				if (nDistance > 3 && nDistance < 25)
					PathCompute(ptPath, hMissile);
			}
		}
		return MissModeModeDefault(ptGame, hMissile);
	}
	return 2;
}

int __fastcall MissModeHitSpiderGooLay(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int nX;
	int nY;
	MISSILECREATE tCreate;
	int i;

	nX = (int)UnitGetX(hMissile);
	nY = (int)UnitGetY(hMissile);
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1;
	tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nLevel = (int)MissileGetLevel(hMissile);
	tCreate.eMissile = 146;
	if (tCreate.hSource)
		MissilesCreate(ptGame, &tCreate);
	return 0;
}

void __fastcall MissModeSpiderGooEnd(UNIT *hUnit, int nState)
{
	StatsUnitSetActiveStateBit(hUnit, nState, 0);
	UnitUpdateAnimRate(hUnit);
}

int __fastcall MissModeHitSpiderGoo(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	int nFrame;
	void *hList;

	if (!hTarget)
		return 0;
	nFrame = ptGame->nFrame + 10;
	hList = (void *)StatsFindListByState(hTarget, 24);
	if (!hList)
	{
		StatsUnitSetActiveStateBit(hTarget, 24, 1);
		hList = (void *)StatsAllocList(ptGame->pMemPool, 2, nFrame, hTarget->eType, hTarget->dwId);
		EventAdd(ptGame, hTarget, 12, nFrame);
		StatsSetListState(hList, 24);
		StatsSetListRemoveCallback(hList, (DWORD)MissModeSpiderGooEnd);
		StatsUnitLinkList(hTarget, hList);
		StatsListSetValueA(hList, 67, -100);
		UnitUpdateAnimRate(hTarget);
	}
	else
	{
		StatsSetListEndFrameSecond(hList, nFrame);
		EventAdd(ptGame, hTarget, 12, nFrame);
		UnitUpdateAnimRate(hTarget);
	}
	return 0;
}

int __fastcall MissModeHitHowl(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	int nLevel;
	int nOwnerLevel;
	int nPower;
	DWORD dwDuration;

	if (hTarget)
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner && hTarget->eType == UNIT_MONSTER && !StatsGetState(hTarget, 56))
		{
			nLevel = (int)MissileGetLevel(hMissile);

			nPower = (int)SkillsGetTypeParamTwo(SKILL_HOWL) + (nLevel + StatsUnitGetValue(hOwner, 12));
			if (nPower > StatsUnitGetValue(hTarget, 12))
			{
				dwDuration = SkillsCalcParamFiveByLevel(SKILL_HOWL, nLevel);
				MonsterScare(ptGame, hOwner, hTarget, SkillsCalcParamThreeByLevel(SKILL_HOWL, nLevel), dwDuration);
			}
		}
	}
	return 0;
}

int __fastcall MissModeHitShout(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;

	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (hTarget && hOwner && SUnitIsAlly(ptGame, hOwner, hTarget))
		SkillsShoutApply(ptGame, hTarget, hOwner, (int)MissileGetLevel(hMissile));
	return 0;
}

int __fastcall MissModeHitFirehead(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	MISSILESTXT *ptTxt;
	int nHeal;
	int nLife;
	int nMaxLife;

	if (!hTarget)
		return 1;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return 1;
	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(hMissile->dwClassId);
	nHeal = MissModeRollStat(hMissile, 48, 49);
	nLife = StatsUnitGetValue(hOwner, 6);
	nMaxLife = StatsUnitCalcMaxHp(hOwner);
	if (nLife + nHeal > nMaxLife)
		StatsUnitSetValue(hOwner, 6, nMaxLife);
	else
		StatsUnitAddValue(hOwner, 6, nHeal);
	return (ptTxt->CollideKill != 0) + 2;
}

int __fastcall MissModeModeDiabWallMaker(GAME *ptGame, UNIT *hMissile)
{
	int nX;
	int nY;
	MISSILECREATE tCreate;
	int i;

	if (!SUnitGetOwner(ptGame, hMissile))
		MissModeCollide(ptGame, hMissile, NULL, FALSE);
	if (StepTestSquareCrossed(hMissile->ptPath))
	{
		nX = (int)UnitGetX(hMissile);
		nY = (int)UnitGetY(hMissile);
		memset(&tCreate, 0, sizeof(tCreate));
		tCreate.dwFlags = 33;
		tCreate.hSource = SUnitGetOwner(ptGame, hMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = StatsUnitGetValue(hMissile, 12);
		tCreate.eMissile = 180;
		tCreate.nDX = (int)UnitGetX(hMissile);
		tCreate.nDY = (int)UnitGetY(hMissile);
		MissilesCreate(ptGame, &tCreate);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeFingerMageSpider(GAME *ptGame, UNIT *hMissile)
{
	PATH *hPath;
	UNIT *hTarget;
	UNIT *hOwner;
	int nStepX;
	int nStepY;

	hPath = hMissile->ptPath;
#line 2299
	D2ASSERT(hPath);
	hTarget = SUnitGetTarget(ptGame, hMissile);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hTarget)
	{
		if (hOwner)
			hTarget = SUnitGetTarget(ptGame, hOwner);
	}
	if (hTarget && !((int)MissileGetRangeLeft(hMissile) % 5) && (int)UnitGetProximityMetric(hMissile, hTarget) < 20)
	{
		nStepX = 0;
		nStepY = 0;
		if (UnitGetX(hTarget) > UnitGetX(hMissile))
			nStepX = 2;
		else
		{
			if (UnitGetX(hTarget) < UnitGetX(hMissile))
				nStepX = -2;
		}
		if (UnitGetY(hTarget) > UnitGetY(hMissile))
			nStepY = 2;
		else
		{
			if (UnitGetY(hTarget) < UnitGetY(hMissile))
				nStepY = -2;
		}
		PathSetTargetCoord(hPath, UnitGetX(hMissile) + nStepX, UnitGetY(hMissile) + nStepY);
		PathCompute(hPath, hMissile);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitFingerMageSpider(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	UNIT *hOwner;
	MISSSKILLSTXT *ptSkill;
	int nLevel;
	int nSlow;
	int nEnd;
	int nCurrent;
	STATLIST *hList;

	ptSkill = (MISSSKILLSTXT *)DataTblsGetSkill(SKILL_FINGERMAGESPIDER);
	nLevel = (int)MissileGetLevel(hMissile);
	if (!hTarget)
		return 3;
	hOwner = SUnitGetOwner(ptGame, hMissile);
	if (!hOwner)
		return 3;
	nSlow = ptSkill->Param[2] * nLevel;
	nEnd = ptSkill->Param[1] * (nLevel - 1) + ptSkill->Param[0] + ptGame->nFrame;
	hList = (STATLIST *)StatsFindListByState(hTarget, 84);
	if (!hList)
	{
		hList = (STATLIST *)StatsAllocList(ptGame->pMemPool, 2, nEnd, hOwner->eType, hOwner->dwId);
		StatsListSetValueA(hList, 26, -nSlow);
		StatsSetListState(hList, 84);
		StatsSetListRemoveCallback(hList, (DWORD)SkillsStateRemove);
		StatsUnitLinkList(hTarget, hList);
	}
	else
	{
		nCurrent = -(int)StatsListGetValueA(hList, 26);
		if (nCurrent > nSlow)
			nSlow = nCurrent;
		StatsSetListEndFrame(hList, nEnd);
		StatsListSetValueB(hList, 26, -nSlow);
	}
	EventAdd(ptGame, hTarget, 12, nEnd);
	StatsUnitSetActiveStateBit(hTarget, 84, 1);
	return 3;
}

int __fastcall MissModeModeCairnStones(GAME *ptGame, UNIT *hMissile)
{
	GAMEROOM *hRoomX;
	int nFrame;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	DWORD dwY;
	DWORD dwX;

	nFrame = (int)MissileGetRangeLeft(hMissile);
	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_CAIRNSTONES);
	if (nFrame < ptTxt->Range - ptTxt->Param1 && nFrame > ptTxt->Param1)
		MissModeCreateNearby(ptGame, hMissile, 17, ptTxt->Param2, MISSILE_CAIRNSTONESSKY, 5);
	if (!MissileGetScratchFirst(hMissile) && nFrame <= ptTxt->Param1 + 100)
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		MissileSetScratchFirst(hMissile, 1);
		SkillsOpenPortal(ptGame, hOwner, (GAMEROOM *)UnitGetPathRoom(hMissile), (int)UnitGetX(hMissile), (int)UnitGetY(hMissile), LEVEL_ACT_1_TRISTRAM, 0, 60, 1);
		hRoomX = (GAMEROOM *)UnitGetPathRoom(hMissile);
		DungeonRoomSetHold(hRoomX, 1);
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeHitCairnStones(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	GAMEROOM *hRoomX;
	UNIT *hOwner;
	DWORD dwY;
	DWORD dwX;

	if (!(hTarget)) {
		if (MissileGetScratchFirst(hMissile))
			return 0;
		hOwner = SUnitGetOwner(ptGame, hMissile);
		MissileSetScratchFirst(hMissile, 1);
		SkillsOpenPortal(ptGame, hOwner, (GAMEROOM *)UnitGetPathRoom(hMissile), (int)UnitGetX(hMissile), (int)UnitGetY(hMissile), LEVEL_ACT_1_TRISTRAM, 0, 60, 1);
		hRoomX = (GAMEROOM *)UnitGetPathRoom(hMissile);
		DungeonRoomSetHold(hRoomX, 1);
		return 0; }
	return 0;
}

int __fastcall MissModeHitTowerChestSpawner(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	GAMEROOM *hRoom;

	if (!hTarget)
	{
		hRoom = (GAMEROOM *)UnitGetPathRoom(hMissile);
#line 2441
		D2ASSERT(hRoom);
		DungeonRoomSetHold(hRoom, 1);
	}
	return 0;
}

int __fastcall MissModeModeTowerChestSpawner(GAME *ptGame, UNIT *hMissile)
{
	int nFrame;
	MISSILESTXT *ptTxt;
	UNIT *hObject;
	OBJOPERATE tOperate;
	COLPOINT tFrom;
	COLPOINT tTo;
	GAMEROOM *hRoom;
	MISSLEVELDATA *ptLvlData;
	int nLevel;
	ITEMCREATE tCreate;
	DWORD dwId;
	int i;

	nFrame = (int)MissileGetRangeLeft(hMissile);
	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_TOWERCHESTSPAWNER);
	if (nFrame == 1)
	{
		hObject = SUnitFind(ptGame, UNIT_OBJECT, MissileGetScratchFirst(hMissile));
		if (hObject)
			SUnitSetEvent(hObject, 73, NULL);
	}
	if (nFrame == ptTxt->Range - ptTxt->Param1)
	{
		dwId = MissileGetScratchFirst(hMissile);
		tOperate.ptGame = ptGame;
		tOperate.hPlayer = NULL;
		hObject = SUnitFind(ptGame, UNIT_OBJECT, dwId);
		if (hObject)
		{
			tOperate.hObject = hObject;
			tOperate.ptSeed = &hObject->tSeed;
			tOperate.dwClassId = hObject->dwClassId;
			ObjectModeOperateTowerChest(&tOperate);
		}
		MissileSetScratchSecond(hMissile, 1);
	}
	if (MissileGetScratchSecond(hMissile) && !(nFrame % (ptTxt->Param2 * 4)))
	{
		UnitGetPosition(hMissile, &tFrom);
		tFrom.nX = tFrom.nX + (int)SeedRand(&hMissile->tSeed, 10) - 5;
		tFrom.nY = tFrom.nY + (int)SeedRand(&hMissile->tSeed, 10) - 5;
		hRoom = ITEMSFindDropSpot((GAMEROOM *)UnitGetPathRoom(hMissile), &tFrom, &tTo, 1);
		if (hRoom)
		{
			ptLvlData = (MISSLEVELDATA *)LvlTblsGetLevelData(DungeonRoomGetLevelId(hRoom));
#line 2498
			D2ASSERT(ptLvlData);
#line 2499
			D2ASSERT(ptGame->bDifficultyLevel < NUM_DIFFICULTY_LEVELS);
			nLevel = ptLvlData->MonLvl[ptGame->bDifficultyLevel];
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.hSpawner = hMissile;
			tCreate.ptSeed = NULL;
			tCreate.ptGame = ptGame;
			tCreate.dwClassId = ItemTblsFindItemIndexByCode(543452263);
			tCreate.nX = tTo.nX;
			tCreate.nY = tTo.nY;
			tCreate.dwMode = 3;
			tCreate.hRoom = hRoom;
			tCreate.nLevel = nLevel;
			tCreate.wCreateFlags = 1;
			tCreate.dwQuality = 2;
			ITEMSCreateFromRecord(ptGame, &tCreate, 0);
		}
	}
	return MissModeModeDefault(ptGame, hMissile);
}

int __fastcall MissModeModeRadamentDeath(GAME *ptGame, UNIT *hMissile)
{
	int nFrame;
	PFNRADAMENTCALLBACK pfnCallback;
	DWORD dwY;

	nFrame = (int)MissileGetRangeLeft(hMissile);
	if (nFrame > 1 && nFrame < 25)
		SkillsAreaEffectAt(ptGame, 12290, (int)UnitGetX(hMissile), (int)UnitGetY(hMissile), hMissile, SKILL_REDEMPTION, 1, (PFNAREAAFFECT)MissModeRadamentDeathFirst);
	else if (nFrame == 1)
		SkillsAreaEffectAt(ptGame, 12290, (int)UnitGetX(hMissile), (int)UnitGetY(hMissile), hMissile, SKILL_REDEMPTION, 1, (PFNAREAAFFECT)MissModeRadamentDeathLast);
	return MissModeModeDefault(ptGame, hMissile);
}

void __fastcall MissModeRadamentDeathFirst(GAME *ptGame, UNIT *hMissile, UNIT *hUnit, DWORD dwArg, DWORD dwUnused)
{
	SkillsRedemptionAffect(ptGame, hMissile, hUnit, (int)dwArg, 0);
}

void __fastcall MissModeRadamentDeathLast(GAME *ptGame, UNIT *hMissile, UNIT *hUnit, DWORD dwArg, DWORD dwUnused)
{
	SkillsRedemptionAffect(ptGame, hMissile, hUnit, (int)dwArg, 1);
}

int __fastcall MissModeHitHellMeteorDown(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	DAMAGE tDamage;
	int nParam;
	int nY;
	int nX;
	int i;

	if (!(hTarget)) {
		memset(&tDamage, 0, sizeof(tDamage));
		tDamage.nFireDamage = MissModeRollStat(hMissile, 48, 49);
		nParam = ((MISSILESTXT *)MissileTblsGetMissile(MISSILE_HELLMETEORDOWN))->Param1;

		if (SUnitDmgSplash(ptGame, hMissile, ((int)UnitGetX(hMissile)), ((int)UnitGetY(hMissile)), nParam, &tDamage, FALSE, FALSE, NULL, 0))
			return 1;
		else
			return 3;
	}
	return 0;
}

int __fastcall MissModeHitOrbMist(GAME *ptGame, UNIT *hMissile, UNIT *hTarget)
{
	GAMEROOM *hRoomX;
	UNIT *hStairs;

	if (!(hTarget))
	{
		hStairs = SUnitFind(ptGame, UNIT_OBJECT, MissileGetScratchFirst(hMissile));
#line 2630
		D2ASSERT(hStairs);
		hRoomX = (GAMEROOM *)UnitGetPathRoom(hStairs);
		DungeonRoomSetHold(hRoomX, 1);
		if (!hStairs->dwMode)
		{
			UnitSetMode(hStairs, 1);
			EventAdd(ptGame, hStairs, 1, ((DWORD)((MISSOBJECTSTXT *)ObjTblsGetObject(386))->FrameCnt[1] >> 8) + ptGame->nFrame); }
		return 1; }
	return 0;
}

void __fastcall MissModeHitUnit(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, PFNMISSILEDAMAGE pfnDamage)
{
	DAMAGE tDamage;
	void *hSkill;
	UNIT *hOwner;
	int nChance;
	int i;

#line 3911
	D2ASSERT(hTarget);
	memset(&tDamage, 0, sizeof(tDamage));
	tDamage.nPhysicalDamage = MissModeRollStat(hMissile, 21, 22);
	tDamage.nFireDamage = MissModeRollStat(hMissile, 48, 49);
	tDamage.nMagicDamage = MissModeRollStat(hMissile, 52, 53);
	tDamage.nLightningDamage = MissModeRollStat(hMissile, 50, 51);
	tDamage.nColdDamage = MissModeRollStat(hMissile, 54, 55);
	tDamage.nPoisonDamage = MissModeRollStat(hMissile, 57, 58);
	tDamage.nPoisonLength = StatsUnitGetValue(hMissile, 59);
	tDamage.nColdLength = StatsUnitGetValue(hMissile, 56);
	tDamage.nManaDrain = StatsUnitGetValue(hMissile, 62);
	tDamage.nLifeDrain = StatsUnitGetValue(hMissile, 60);
	hSkill = (void *)MissileGetIndexedByte(hMissile, 0);
	if (hSkill)
	{
		hOwner = SUnitGetOwner(ptGame, hMissile);
		if (hOwner)
		{
			nChance = SkillsCalcCurveParamOne((int)hSkill, SKILL_CRITICAL_STRIKE);
			if ((int)SeedRand(&hOwner->tSeed, 100) < nChance)
			{
				tDamage.nPhysicalDamage = tDamage.nPhysicalDamage + tDamage.nPhysicalDamage;
				if (!SUnitDmgSetFlag(&tDamage, 16))
					UnitAddAnimOverlay(hTarget, 54, 0);
			}
		}
	}
	if (pfnDamage)
		pfnDamage(ptGame, hMissile, hTarget, &tDamage);
	MissModeApplyDamage(ptGame, hMissile, hTarget, &tDamage);
}

int __fastcall MissModeModeDefault(GAME *ptGame, UNIT *hMissile)
{
	int nRange;
	int eMode;
	PATH *ptPath;
	DWORD dwSize;
	WORD wCollide;
	int nSteps;
	PATHPOINT *ptSteps;
	GAMEROOM *hRoom;
	const MISSILEMODECHART *ptChart;
	UNIT *hHit;
	int nActivate;
	int i;

	if (PathGetVelocity(hMissile->ptPath) && SUnitStepAnim(ptGame, hMissile) == 2)
		return MissModeCollide(ptGame, hMissile, NULL, TRUE);
	nRange = (int)MissileGetRangeLeft(hMissile) - 1;
	MissileSetRangeLeft(hMissile, nRange);
	if (nRange <= 0)
		return MissModeCollide(ptGame, hMissile, NULL, TRUE);
	UnitGetPathRoom(hMissile);
	eMode = hMissile->dwMode;
	if (!eMode)
		return 1;
	ptPath = hMissile->ptPath;
	dwSize = UnitGetSizeX(hMissile);
	wCollide = PathGetLineOfSight(ptPath);
	if (wCollide & 5)
		return 2;
	if (eMode == 6)
		return 1;

	if ((int)MissileGetRangeLeft(hMissile) > ((int)MissileGetActivateAt(hMissile)))
		return 1;
	if (!wCollide)
		return 1;
	nSteps = (int)PathGetSavedSteps(ptPath, (TARGETCOORD **)&ptSteps);
	hRoom = (GAMEROOM *)UnitGetPathRoom(hMissile);
	ptChart = &gptMissileModeChart[eMode];
#line 3997
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)gptMissileModeChart[eMode].pfnUnitTest), "gptMissileModeChart[eMode].pfnUnitTest");
	for (i = 0; i < nSteps; i++)
	{
		wCollide = CollisnTestSize(hRoom, ptSteps[i].wX, ptSteps[i].wY, dwSize, gptMissileModeChart[eMode].dwPattern);
		if (wCollide)
		{
			hHit = (UNIT *)UnitUtilFindUnitAtPoint((DUNGEONROOM *)hRoom, ptSteps[i].wX, ptSteps[i].wY, ptChart->pfnUnitTest, UnitGetSizeX(hMissile));
			if (hHit)
				return MissModeCollide(ptGame, hMissile, hHit, FALSE);
			if (wCollide & 4)
			{
				MissModeCollide(ptGame, hMissile, NULL, TRUE);
				return 2;
			}
		}
	}
	return 1;
}

static __inline int MissModeToHitI(UNIT *hMissile)
{
	int nToHit = 0;
	if (hMissile)
		nToHit = StatsUnitGetValue(hMissile, 19);
	return nToHit;
}

extern BOOL MissModeCollideKind(DWORD eMode, UNIT *hUnit);
__inline BOOL MissModeCollideKind(DWORD eMode, UNIT *hUnit)
{
	DWORD eType = hUnit->eType;

	switch (eMode)
	{
	case 0:
		return FALSE;
	case 1:
		if (eType != UNIT_PLAYER)
			return FALSE;
		break;
	case 2:
		if (eType != UNIT_MONSTER)
			return FALSE;
		break;
	case 3:
		return TRUE;
	}
	return TRUE;
}

int __fastcall MissModeCollide(GAME *ptGame, UNIT *hMissile, UNIT *hTarget, BOOL fExplode)
{
	int eClass;
	MISSILESTXT *ptTxt;
	UNIT *hOwner;
	int nResult;
	int nHit;
	int nPierce;
	int nFrame;
	void *hList;
	void *hRoom;
	DWORD dwSize;
	DWORD dwY;

	eClass = hMissile->dwClassId;
	ptTxt = (MISSILESTXT *)MissileTblsGetMissile(eClass);
	hOwner = SUnitGetOwner(ptGame, hMissile);
	nResult = 2;
	nHit = 3;
	if (ptTxt->Explosion)
		nResult = 0;
	if (hTarget)
	{
		if (ptTxt->NextHit && StatsGetState(hTarget, 86))
			goto lOne;
		if (MissileTestLastCollideUnit(hMissile, hTarget))
			goto lOne;
		MissileSetLastCollideUnit(hMissile, hTarget);
		if (!MissModeCollideKind(hMissile->dwMode, hTarget))
			goto lOne;
		if (hOwner && !SUnitIsHostile(ptGame, hOwner, hTarget) && !ptTxt->CollideFriend)
			goto lOne;
	}
	if (hOwner && hTarget && (StatsGetState(hOwner, 69) || StatsGetTotalValue(hOwner, 156)))
	{
		int nNewHit = 3;
		if (!((MISSILESTXT *)MissileTblsGetMissile(MissileGetClassId(hMissile)))->Pierce)
			nHit = nNewHit;
		else
		{
			nPierce = (int)MissileGetIndexedByte(hMissile, 1);
			if (nPierce)
			{
				nNewHit = 2;
				if (MissileTestLastCollideUnit(hMissile, hTarget))
					nNewHit = 0;
				MissileSetIndexedByte(hMissile, 1, nPierce - 1);
			}
			nHit = nNewHit;
		}
	}
	if (ptTxt->CollideKill)
		nResult |= 1;
	if (hTarget)
	{
		if (ptTxt->ToHit && !SUnitDmgRollHit(hOwner, hTarget, MissModeToHitI(hMissile), 1))
		{
			SkillsChillingArmorHit(ptGame, hMissile, hTarget);
			return 2;
		}
	}
	else if (!fExplode && !ptTxt->AlwaysExplode)
		goto Done;
	if (nHit & 2)
	{
		if (ptTxt->NextHit)
		{
			if (!hTarget)
				goto Hit;
			nFrame = ptTxt->NextDelay + ptGame->nFrame;
			hList = (void *)StatsAllocList(ptGame->pMemPool, 2, nFrame, hTarget->eType, hTarget->dwId);
			if (hList)
			{
				EventAdd(ptGame, hTarget, 12, nFrame);
				StatsSetListState(hList, 86);
				StatsSetListRemoveCallback(hList, (DWORD)PlrMsgStateEnd);
				StatsUnitLinkList(hTarget, hList);
				StatsUnitSetActiveStateBit(hTarget, 86, 1);
			}
		}
		if (hTarget && StatsGetState(hTarget, 20))
			SkillsChillingArmorHit(ptGame, hMissile, hTarget);
Hit:
		if (sgptMissileChart[eClass].pfnHit)
		{
#line 4224
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptMissileChart[eClass].pfnHit), "sgptMissileChart[eClass].pfnHit");
			nResult = sgptMissileChart[eClass].pfnHit(ptGame, hMissile, hTarget);
			if (nResult & 4)
				goto lOne;
		}
	}
	if (hTarget && (nResult & 2))
		MissModeHitUnit(ptGame, hMissile, hTarget, sgptMissileChart[eClass].pfnDamage);
Done:
	if (!(nResult & 1) && !fExplode)
		goto lOne;
	if (nHit & 1)
	{
		hRoom = UnitGetPathRoom(hMissile);
		if (hRoom)
			CollisnClearSize(hRoom, UnitGetX(hMissile), UnitGetY(hMissile), UnitGetSizeX(hMissile), 64);
		return 2;
	}
lOne:
	return 1;

}

void __fastcall PlrMsgStateEnd(UNIT *hUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit(hUnit, dwState, 0);
}

void __fastcall MissModeRun(GAME *ptGame, UNIT *hMissile, int eEventType)
{
	int eClass;
	GAMEROOM *hRoom;
	DWORD dwY;

	eClass = hMissile->dwClassId;
	if (!sgptMissileChart[eClass].pfnMode)
		return;
	hRoom = (GAMEROOM *)UnitGetPathRoom(hMissile);
	dwY = UnitGetY(hMissile);
	if (DungeonRoomIsTown((DUNGEONROOM *)DungeonFindRoomGame(hRoom, UnitGetX(hMissile), dwY)))
	{
		SUnitFree(ptGame, hMissile);
		return;
	}
#line 4274
	D2ASSERTMSG(!IsBadCodePtr((FARPROC)sgptMissileChart[eClass].pfnMode), "sgptMissileChart[eClass].pfnMode");
	if (sgptMissileChart[eClass].pfnMode(ptGame, hMissile) == 2)
		SUnitFree(ptGame, hMissile);
}
