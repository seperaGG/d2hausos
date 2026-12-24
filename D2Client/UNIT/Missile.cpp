#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\Missile.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

typedef DWORD T_sgadwMonRegion[109];
#define sgadwMonRegion (*(T_sgadwMonRegion *)((BYTE *)&sgtMonRegionBlock + 0))
typedef DWORD T_sgdwMonRegionSeed;
#define sgdwMonRegionSeed (*(T_sgdwMonRegionSeed *)((BYTE *)&sgtMonRegionBlock + 436))
typedef BOOL T_sgfMonRegion;
#define sgfMonRegion (*(T_sgfMonRegion *)((BYTE *)&sgtMonRegionBlock + 440))
DWORD sgdwMissileLightSwitch = 1;

typedef BOOL (__fastcall *PFNMCOLLIDE)(UNIT *ptUnit);
typedef void (__fastcall *PFNMDO)(UNIT *ptMissile);
typedef BOOL (__fastcall *PFNMHIT)(UNIT *ptMissile, UNIT *ptTarget);

struct MISSILECOLLIDE
{
 	PFNMCOLLIDE	pfnCollide;
 	DWORD		dwMask;
};
struct MISSILEFNS
{
 	PFNMDO	pfnDo;
 	PFNMHIT	pfnHit;
 	DWORD		dwSound;
 	DWORD		dwHitSound;
 	DWORD		dwNext;
};

struct MISSILESPOT
{
 	int			nDX;
 	int			nDY;
 	DWORD		dwDirection;
};
#define RATE_ABOVE		0
#define RATE_EVERY		1
#define RATE_VALUE		2
#define NUM_RATE_FIELDS	3
struct MISSILERATE
{
 	int			nAbove;
 	int			nEvery;
 	int			nValue;
};

#define MISSILE_CLEAR(t) \
	{ int iClear_; for (iClear_ = 0; iClear_ < (int)(sizeof(t) / sizeof(DWORD)); iClear_++) \
		((DWORD *)&(t))[iClear_] = 0; }

static BOOL __fastcall MissileTestCollideMonsterFlag(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideMonsterPlayer(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideUnitFlag(UNIT *ptUnit);
static BOOL __fastcall MissileTestCollideCanDestroy(UNIT *ptUnit);
void __fastcall MissileUpdateDefault(UNIT *ptMissile);
UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode);
static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState);
void __fastcall MissileSpawnAroundUnit(UNIT *ptUnit, int nRadius, DWORD dwMissile, DWORD dwOneIn);
void __fastcall MissileSpawnOnDisc(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwMissile, DWORD dwOneIn);
static BOOL __fastcall MissileOnHitExplodingArrow(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayLightningHit(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBlizzard(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMonBliz(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayNova(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnRing(UNIT *ptUnit, DWORD dwMissile, int nKind);
static BOOL __fastcall MissileOnHitPlagueJavelin(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOilPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFulminatingPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitRancidGasPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitChokingGasPotion(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitStranglingGasPotion(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnRingOfEight(UNIT *ptUnit, DWORD dwMissile, DWORD dwUnused3);
static BOOL __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile);
static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitWarcry(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitOverlayChargedBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileSpawnFireOnDisc(UNIT *ptMissile, int nRadius, int nRange);
static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile);
static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdatePoisonJav(UNIT *ptMissile);
static void __fastcall MissileUpdatePoisonJavCloud(UNIT *ptMissile);
static void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD dwOneIn, int nCount, int nSpread, DWORD dwMissile);
static void __fastcall MissileUpdateChillBloodCloud(UNIT *ptMissile);
static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile);
static void __fastcall MissileCreateTrailParticle(UNIT *ptMissile, DWORD dwFrom);
static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile);
static void __fastcall MissileUpdateMonsterLight(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile);
static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile);
static UNIT * __fastcall MissileSpawnToDrawnPlace(UNIT *ptOwner, UNIT *ptFrom, DWORD dwMissile);
static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile);
static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile);
static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile);
static void __fastcall MissileSpawnAndyFallingDebris(UNIT *ptOwner, UNIT *ptFrom, int nSpread);
static BOOL __fastcall MissileOnHitAndyFallingDebris(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile);
static UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nSpread, int nFrequency, DWORD dwMissile);
static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile);
static void __fastcall MissileUpdateBlaze(UNIT *ptMissile);
static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile);
UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptUnit, int nFrame);
static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile);
static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFingerMageSpider(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitDiabLight(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitFrostNova(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile);
static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile);
static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile);
static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile);
static void __fastcall MissileUpdateHFFragmentPair(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHFFragmentFirst(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateHFControl(UNIT *ptMissile);
static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile);
static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile);
static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile);
static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget);

static const MISSILESPOT sgatSpot[7] =
{
	{ 3, -2, 4 },
	{ 1, -3, 58 },
	{ 3, 1, 13 },
	{ -2, -3, 49 },
	{ 1, 3, 22 },
	{ -3, 0, 40 },
	{ -2, 2, 31 },
};

static const int sgaanRateA[6][NUM_RATE_FIELDS] =
{
	{ 300, 25, 1 },
	{ 250, 10, 3 },
	{ 100, 8, 4 },
	{ 75, 6, 4 },
	{ 30, 4, 3 },
	{ 0, 100, 0 },
};

static const int sgaanRateB[5][NUM_RATE_FIELDS] =
{
	{ 350, 10, 1 },
	{ 300, 5, 1 },
	{ 200, 4, 1 },
	{ 175, 3, 1 },
	{ 0, 100, 0 },
};

static const int sgaanRateC[5][NUM_RATE_FIELDS] =
{
	{ 350, 3, 5 },
	{ 300, 2, 3 },
	{ 200, 3, 2 },
	{ 175, 5, 1 },
	{ 0, 100, 5 },
};

static struct
{
	MISSILECOLLIDE sgatCollide[9];
	MISSILEFNS sgatMissileFns[NUM_MISSILE_CLASSES];
} sgtMissileData =
{
	{
		{ NULL, 0 },
		{ MissileTestCollideMonsterPlayer, 132 },
		{ MissileTestCollideMonsterFlag, 260 },
		{ MissileTestCollideUnitFlag, 388 },
		{ NULL, 0 },
		{ MissileTestCollideMonsterFlag, 260 },
		{ NULL, 4 },
		{ MissileTestCollideCanDestroy, 64 },
		{ MissileTestCollideUnitFlag, 389 },
	},
	{
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 416, 1836, 33 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 1757, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 304, 0, 65535 },
		{ MissileUpdateDefault, NULL, 436, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 246, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateDefault, MissileOnHitExplodingArrow, 1741, 0, 65535 },
		{ MissileUpdateDefault, NULL, 394, 0, 65535 },
		{ MissileUpdatePoisonJav, MissileOnHitPlagueJavelin, 246, 397, 65535 },
		{ MissileUpdateDefault, MissileOnHitOilPotion, 246, 391, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitFulminatingPotion, 246, 397, 65535 },
		{ MissileUpdateDefault, MissileOnHitRancidGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitChokingGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitStranglingGasPotion, 246, 394, 65535 },
		{ MissileUpdateDefault, NULL, 246, 394, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 1804, 1807, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1833, 1836, 29 },
		{ MissileUpdateDefault, NULL, 1850, 346, 30 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 1839, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 1452, 0, 75 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 836, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 394, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitImmolationArrow, 1741, 394, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 1757, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 1732, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1850, 1853, 88 },
		{ MissileUpdateDefault, NULL, 1796, 1807, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 1857, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 1847, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 1857, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateMonBlizCenter, NULL, 1816, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 1816, 1817, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1901, 1807, 204 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1896, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFrostNova, 1845, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 1732, 346, 30 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 417, 0, 30 },
		{ MissileUpdateDefault, NULL, 413, 1836, 29 },
		{ MissileUpdateDefault, NULL, 410, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 416, 1842, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 29 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 140 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 146 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1856, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateChillBloodCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlizzardCenter, NULL, 1816, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 1816, 1817, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1867, 0, 65535 },
		{ MissileUpdateMonsterLight, MissileOnHitOverlayLightningHit, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDiabLight, 629, 715, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 626, 0, 65535 },
		{ MissileUpdateFingerMageSpider, MissileOnHitFingerMageSpider, 714, 715, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDiabWallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 627, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateCurseCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateBoneSpear, MissileOnHitBoneSpear, 1872, 1807, 216 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 1875, 1807, 327 },
		{ MissileUpdateDefault, NULL, 1845, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 296, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1741, 1836, 65535 },
		{ MissileUpdateDefault, NULL, 1757, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 1862, 0, 65535 },
		{ MissileUpdateDefault, NULL, 435, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1754, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitLightningFury, 1754, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 417, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 34 },
		{ MissileUpdateDefault, NULL, 410, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1760, 0, 65535 },
		{ MissileUpdateDefault, NULL, 304, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2018, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 1823, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 1857, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 1857, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFistOfHeavensDelay, 1802, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 1804, 1807, 204 },
		{ MissileUpdateDefault, MissileOnHitWarcry, 1953, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1913, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 246, 394, 65535 },
		{ MissileUpdateDefault, MissileOnHitPantherPotGreen, 246, 394, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2058, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2058, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2058, 0, 65535 },
		{ MissileUpdateDefault, NULL, 413, 1836, 29 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitGrimWard, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateFrozenOrb, MissileOnHitFrozenOrb, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1847, 0, 65535 },
		{ MissileUpdateFrozenOrbNova, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1850, 346, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 417, 1853, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 372, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 977, 1842, 367 },
		{ MissileUpdateDefault, MissileOnHitFirehead, 416, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 416, 1836, 65535 },
		{ MissileUpdateDefault, NULL, 417, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 416, 1842, 65535 },
		{ MissileUpdateBRDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateBRDeathLightning, NULL, 1754, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDenOfEvilLight, NULL, 0, 0, 65535 },
		{ MissileUpdateCairnStones, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 596, 0, 65535 },
		{ MissileUpdateDefault, NULL, 596, 0, 330 },
		{ MissileUpdateDefault, NULL, 0, 0, 294 },
		{ MissileUpdateDefault, NULL, 0, 0, 295 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 532, 0, 297 },
		{ MissileUpdateDefault, NULL, 533, 0, 298 },
		{ MissileUpdateDefault, NULL, 534, 0, 65535 },
		{ MissileUpdateMephistoDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMephistoFlyingRocks, 1833, 0, 303 },
		{ MissileUpdateDefault, NULL, 1842, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 305 },
		{ MissileUpdateDefault, NULL, 1836, 0, 65535 },
		{ MissileUpdateMephistoNoDraw, MissileOnHitMephistoNoDraw, 0, 0, 65535 },
		{ MissileUpdateAndyControl, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 437, 0, 65535 },
		{ MissileUpdateDefault, NULL, 437, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 440, 0, 65535 },
		{ MissileUpdateDefault, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 440, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2018, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 413, 1842, 65535 },
		{ MissileUpdateDefault, NULL, 417, 1853, 65535 },
		{ MissileUpdateDefault, NULL, 425, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 406, 1807, 327 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2000, 0, 65535 },
		{ MissileUpdateTowerChestSpawner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHellMeteorDown, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateHoradricStaff, NULL, 33, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 34, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1452, 0, 342 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 420, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRadamentDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitRadamentHandOfGod, 1802, 0, 65535 },
		{ MissileUpdateDefault, NULL, 35, 0, 65535 },
		{ MissileUpdateTaintedSunControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitTaintedSunFlash, 39, 0, 65535 },
		{ MissileUpdateTaintedSunBall, NULL, 42, 0, 65535 },
		{ MissileUpdateQueenDeathCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitQueenDeathGlob, 1222, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1227, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1227, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHealingBolt, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 359 },
		{ MissileUpdateDefault, NULL, 0, 0, 360 },
		{ MissileUpdateDefault, NULL, 0, 0, 361 },
		{ MissileUpdateDefault, NULL, 0, 0, 362 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDurielDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDurielDeathRock, 0, 440, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 561, 0, 65535 },
		{ MissileUpdateDefault, NULL, 561, 0, 370 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 246, 0, 65535 },
		{ MissileUpdateDiabloAppears, NULL, 0, 0, 65535 },
		{ MissileUpdateHFControl, NULL, 0, 0, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentFirst, 0, 25, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentSecond, 0, 25, 65535 },
		{ MissileUpdateHFFragmentThird, NULL, 0, 25, 65535 },
		{ MissileUpdateHFSpirit, NULL, 30, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateIzualControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 904, 0, 381 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1754, 0, 65535 },
	},
};

void __fastcall MissileSetLightSwitch(DWORD dwValue)
{
	sgdwMissileLightSwitch = dwValue;
}

DWORD __fastcall MissileGetLightSwitch(void)
{
	return sgdwMissileLightSwitch;
}

static BOOL __fastcall MissileTestCollideMonsterFlag(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideMonsterPlayer(UNIT *ptUnit)
{
	DWORD dwType;

	dwType = ptUnit->eType;
	if (dwType == UNIT_MONSTER && !StatsUnitGetAlignment_qs4(ptUnit))
		return TRUE;
	if (dwType != UNIT_PLAYER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideUnitFlag(UNIT *ptUnit)
{
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		return FALSE;
	if (ptUnit->dwFlags0 & 8)
		return TRUE;
	return FALSE;
}

static BOOL __fastcall MissileTestCollideCanDestroy(UNIT *ptUnit)
{
	MISSILESTXT *ptStats;

	if (ptUnit->eType != UNIT_MISSILE)
		return FALSE;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptUnit->dwClassId);
	return ptStats->CanDestroy != 0;
}

void __fastcall MissileCreateUnitData(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass)
{
	MISSILESTXT *ptStats;
	PATH *hPath;
	DWORD dwFlags;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwClass);
#line 119
	D2ASSERT(ptStats);
	MissileCreateMissileData_bg0(ptUnit);
	UnitSetMode_hny(ptUnit, ptStats->CollideType);
	PathCreate_2f(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
	if (ptStats->Collision)
		PathSetCollisionMask_pz(hPath, 64);
	else
		PathSetCollisionMask_pz(hPath, 0);
	PathSetCollisionTestMask_4rx(hPath, sgtMissileData.sgatCollide[ptStats->CollideType].dwMask);
	dwFlags = ptUnit->dwFlags0;
	if (ptStats->CanDestroy)
		ptUnit->dwFlags0 |= 4;
	else
		ptUnit->dwFlags0 &= ~4;
	ptUnit->dwFlags0 = ptUnit->dwFlags0;
	ptUnit->dwFlags0 &= ~10;
	ptUnit->dwFlags0 |= 32;
	ptUnit->dwFlags0 = ptUnit->dwFlags0;
}

void __fastcall MissileDestroyUnit(UNIT *ptUnit)
{
	MissileFreeMissileData_bgk(ptUnit);
	ParticleDestroyOnUnit(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		PathClearIfExists_8s6(ptUnit);
		UnitRoomRemoveUnit_8ei(ptUnit);
	}
	PathFreePool_rg(0, ptUnit->ptPath);
}

void __fastcall MissileSpawnAroundUnit(UNIT *ptUnit, int nRadius, DWORD dwMissile, DWORD dwOneIn)
{
	int nX;
	int nY;

	nX = (int)UnitGetX_ypi(ptUnit);
	nY = (int)UnitGetY_a1(ptUnit);
	MissileSpawnOnDisc(ptUnit, nX, nY, nRadius, dwMissile, dwOneIn);
}

void __fastcall MissileSpawnOnDisc(UNIT *ptUnit, int nX, int nY, int nRadius, DWORD dwMissile, DWORD dwOneIn)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	DWORD dwRoom;
	int nRadiusSq;
	int nDX;
	int nDY;
	int nDYSq;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwMissile);
	nRadiusSq = nRadius * nRadius;
	ptOwner = ptUnit;
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 513;
	tCreate.hSource = ptOwner;
	tCreate.nLevel = 1;
	tCreate.dwMissile = dwMissile;
	if (ptStats->RandStart)
		tCreate.dwFlags = 513;
	for (nDY = -nRadius; nDY <= nRadius; nDY++)
	{
		nDYSq = nDY * nDY;
		for (nDX = -nRadius; nDX <= nRadius; nDX++)
		{
			if (nDX * nDX + nDYSq > nRadiusSq)
				continue;
			if (dwOneIn && SeedRand_0fv(&ptUnit->tSeed, dwOneIn))
				continue;
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (ptStats->RandStart)
				tCreate.nStartFrame = (int)SeedRand_0fv(&ptUnit->tSeed, ptStats->RandStart);
			dwRoom = UnitGetPathRoom_018(ptUnit);
			if (DungeonFindRoomGame_pr(dwRoom, tCreate.nX, tCreate.nY))
				MissileSpawnFromArgs(&tCreate);
		}
	}
}

static BOOL __fastcall MissileOnHitExplodingArrow(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_EXPLODINGARROW);
#line 351
	D2ASSERT(ptStats);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFreezingArrowExplode(UNIT *ptMissile, UNIT *ptTarget)
{
	int anX[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };
	int anY[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
	int aanSet[3][5] = { { 4, 0, 1, 4, 5 }, { 4, 0, 2, 4, 6 }, { 3, 0, 3, 5, 0 } };
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nX;
	int nY;
	int nSet;
	int nTurn;
	int nCount;
	int *pnDir;
	int nDir;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_FREEZINGARROW);
#line 372
	D2ASSERT(ptStats);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 88;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nSet = (int)SeedRand_0fv(&ptMissile->tSeed, 3);
	nTurn = (int)SeedRand_0fv(&ptMissile->tSeed, 8);
	if (aanSet[nSet][0] > 0)
	{
		nCount = aanSet[nSet][0];
		pnDir = &aanSet[nSet][1];
		do
		{
			nDir = (*pnDir + nTurn) % 8;
			ptOwner = ptMissile;
			if (ptMissile)
			{
				if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
					ptOwner = UnitFindReferenced(ptMissile);
				if (ptOwner)
				{
					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 32;
					tCreate.hSource = ptOwner;
					tCreate.hSpawnLocation = ptMissile;
					tCreate.nDX = 0;
					tCreate.nDY = 0;
					tCreate.nLevel = 1;
					tCreate.dwMissile = 89;
					ptNew = MissileSpawnFromArgs(&tCreate);
					if (ptNew)
						PathTurnToSquare_rsj(ptNew->ptPath, anX[nDir] + nX, anY[nDir] + nY, 0);
				}
			}
			pnDir++;
			nCount--;
		} while (nCount);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitIceBreak(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptNew;
	UNIT *ptOwner;
	int nX;
	int nY;

	if (ptTarget)
		return FALSE;
	dwMissile = 385;
	switch (MissileGetClassId_1x7(ptMissile))
	{
	case 272:
		dwMissile = 344;
		break;
	case 273:
		dwMissile = 345;
		break;
	case 274:
		dwMissile = 345;
		break;
	}
	nY = (int)UnitGetY_a1(ptMissile);
	nX = (int)UnitGetX_ypi(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nLevel = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.dwMissile = dwMissile;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			PATH *ptSrcPath = ptMissile->ptPath;
			PATH *ptDstPath = ptNew->ptPath;

			PathSetFacingImmediate_xt(ptDstPath, PathGetFacing_hcbRaw((DWORD)ptSrcPath));
			UnitSetMissileAnimRate_6i(ptNew, 128);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayLightningHit(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitMeteorCenter(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwSkill;
	int nLevel;
	int nX;
	int nY;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	{
		int anFiveX[5] = { 0, 4, 0, -4, 0 };
		int anFiveY[5] = { 0, 0, 4, 0, -4 };
		int anX[18] = { 2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4 };
		int anY[18] = { -2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2 };
	dwSkill = ptMissile->dwClassId != 133 ? 56 : 171;
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	if (!ptOwner)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 16385;
	tCreate.hSource = ptOwner;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 103;
	for (i = 0; i < 5; i++)
	{
		tCreate.nX = anFiveX[i] + nX;
		tCreate.nY = anFiveY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.dwMissile = 154;
	tCreate.dwFlags = 32769;
	tCreate.nRange = SkillsCalcParamThreeByLevel_h80r(dwSkill, nLevel);
	tCreate.nX = nX;
	tCreate.nY = nY;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew && ptNew->field_84)
		DLightMapSetRadiusNow((LIGHT *)ptNew->field_84, 12);
	tCreate.dwFlags = 49153;
	tCreate.dwMissile = 105;
	for (i = 0; i < 3; i++)
	{
		tCreate.nX = anX[i] + nX;
		tCreate.nY = anY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.dwMissile = 104;
	for (; i < 18; i++)
	{
		tCreate.nX = anX[i] + nX;
		tCreate.nY = anY[i] + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitBlizzard(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	int nLevel;

	dwMissile = SeedRand_0fv(&ptMissile->tSeed, 3) + 163;
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMonBliz(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	int nLevel;

	dwMissile = SeedRand_0fv(&ptMissile->tSeed, 3) + 111;
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayNova(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitLightningFury(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNITFINDDATA tFound;
	UNITFINDARGS tQuery;
	UNIT *ptOwner;
	UNIT *ptOwnerAgain;
	UNIT *ptUnit;
	DWORD dwRoom;
	int nX;
	int nY;
	int nLevel;
	int nMade;
	int nMax;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		ptOwnerAgain = UnitFindReferenced(ptMissile);
		nX = (int)UnitGetX_ypi(ptMissile);
		nY = (int)UnitGetY_a1(ptMissile);
		for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
			((DWORD *)&tQuery)[i] = 0;
		tQuery.dwFlags = 8835;
		tQuery.hExcluded = ptOwnerAgain;
		tQuery.nX = nX;
		tQuery.nY = nY;
		tQuery.nDistance = (int)SkillsGetTypeParamThree_vn9(SKILL_LIGHTNING_FURY);
		tQuery.pFieldPair = (void *)FieldTblsAllocPair_q08i();
		FieldTblsSetPair_2oo6(tQuery.pFieldPair, nX, nY);
		dwRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptMissile), nX, nY);
		if (dwRoom)
		{
			UnitFindsInit_vq0(0, &tFound, dwRoom, nX, nY, SkillsGetTypeParamThree_vn9(SKILL_LIGHTNING_FURY), 0, &tQuery);
			tFound.dwFlags = 8835;
			UnitFindsFindUnits_wj(&tFound);
			FieldTblsFreePair_01v0(tQuery.pFieldPair);
		}
		nLevel = (int)MissileGetLevel_a07(ptMissile);
		nMade = 0;
		nMax = SkillsCalcParamOneByLevel_001(SKILL_LIGHTNING_FURY, nLevel);
		for (i = 0; i < tFound.nNumUnits && nMade < nMax; i++)
		{
			ptUnit = tFound.phUnitsArray[i];
			if (ptTarget == ptUnit)
				continue;
			if (!UnitTestSelectEnemy(ptOwner, ptUnit))
				continue;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = 231;
			tCreate.nDX = (int)UnitGetX_ypi(ptUnit);
			tCreate.nDY = (int)UnitGetY_a1(ptUnit);
			MissileSpawnFromArgs(&tCreate);
			nMade++; }
		UnitFindsFreeArray_88d(&tFound);
		return TRUE; }
	return TRUE;
}
static BOOL __fastcall MissileOnHitChainLightning(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	SKILLFINDTARGET tFind;
	UNIT *ptOwner;
	UNIT *ptHit;
	UNIT *ptNew;
	DWORD dwClass;
	DWORD dwSkill;
	int nCount;
	int nX;
	int nY;

	ptHit = ptTarget;
	ptOwner = UnitFindReferenced(ptMissile);
	nCount = (int)MissileGetScratchFirst_qyz(ptMissile);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	dwClass = ptMissile->dwClassId;
	switch (dwClass)
	{
	case 232:
		dwSkill = 34;
		break;
	case 93:
		dwSkill = 53;
		break;
	default:
		return FALSE;
	}

	if (nCount <= 1 || !ptTarget || !ptOwner)
		return TRUE;
	MISSILE_CLEAR(tFind);
	tFind.dwUnitId = ptTarget->dwId;
	tFind.dwFlags = 3;
	tFind.hUnit = ptOwner;
	tFind.nX = nX;
	tFind.nY = nY;
	tFind.nRange = (int)SkillsGetTypeParamOne_9t8(dwSkill);
	ptTarget = SkillsFindNextTarget(&tFind);
	if (!ptTarget || ptTarget == ptHit)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = ptOwner;
	tCreate.hTarget = ptTarget;
	tCreate.dwMissile = dwClass;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = (int)UnitGetX_ypi(ptTarget);
	tCreate.nDY = (int)UnitGetY_a1(ptTarget);
	tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		MissileSetScratchFirst_4s(ptNew, nCount - 1);
		MissileSetLastCollideUnit_k9j(ptNew, ptHit);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitFistOfHeavensDelay(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNITFINDARGS tQuery;
	UNITFINDDATA tFound;
	UNIT *ptFrom;
	UNIT *ptOwner;
	DWORD eType;
	DWORD dwRoom;
	int nX;
	int nY;
	int nLevel;
	int nMax;
	int i;

	if (ptTarget)
		return FALSE;
	eType = MissileGetScratchFirst_qyz(ptMissile);
	ptFrom = UnitGetFromId(MissileGetScratchSecond_qru(ptMissile), eType);
	if (!ptFrom)
		return FALSE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return FALSE;
	nX = (int)UnitGetX_ypi(ptFrom);
	nY = (int)UnitGetY_a1(ptFrom);
	for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
		((DWORD *)&tQuery)[i] = 0;
	tQuery.dwFlags = 9859;
	tQuery.hExcluded = ptOwner;
	tQuery.nX = nX;
	tQuery.nY = nY;
	tQuery.nDistance = 20;
	tQuery.pFieldPair = (void *)FieldTblsAllocPair_q08i();
	FieldTblsSetPair_2oo6(tQuery.pFieldPair, nX, nY);
	dwRoom = (DWORD)DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptMissile), nX, nY);
	if (!dwRoom)
		return FALSE;
	UnitFindsInit_vq0(0, &tFound, dwRoom, nX, nY, 20, 0, &tQuery);
	tFound.dwFlags = 9859;
	UnitFindsFindUnits_wj(&tFound);
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptFrom;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 234;
	nMax = SkillsCalcParamOneByLevel_001(SKILL_FIST_OF_THE_HEAVENS, nLevel);
	for (i = 0; i < tFound.nNumUnits && nMax > 0; i++)
	{
		if (UnitTestSelectEnemy(ptOwner, tFound.phUnitsArray[i]))
		{
			tCreate.nDX = (int)UnitGetX_ypi(tFound.phUnitsArray[i]);
			tCreate.nDY = (int)UnitGetY_a1(tFound.phUnitsArray[i]);
			if (tCreate.nDX != nX || tCreate.nDY != nY)
				MissileSpawnFromArgs(&tCreate);
		}
	}
	UnitFindsFreeArray_88d(&tFound);
	FieldTblsFreePair_01v0(tQuery.pFieldPair);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFireBall(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_FIREBALL);
#line 787
	D2ASSERT(ptStats);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFirehead(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	int nRadius;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_FIREHEAD);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nRadius = ptStats->Param1;
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, MISSILE_265, 1);
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 151, 2, 0, 0, 0, 0, 0);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && ptTarget)
		GfxUnitAddOverlay(ptOwner, 168, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

void __fastcall MissileSpawnRing(UNIT *ptUnit, DWORD dwMissile, int nKind)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	int nStep;
	int i;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwMissile);
	int anX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
	int anY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)MissileGetLevel_a07(ptUnit);
	tCreate.nSubLoops = tCreate.nLevel - 1;
	for (i = 0; i < 16; i += 2)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissileSpawnFromArgs(&tCreate);
	}
	tCreate.nVelocity = ptStats->Param2 << 7;
	nStep = 2;
	if (nKind != 2)
	{
		if (nKind != 3)
			return;
		nStep = 1;
	}
	for (i = 0; i < 15; i += nStep)
	{
		tCreate.nDX = anX[i + 1];
		tCreate.nDY = anY[i + 1];
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall MissileOnHitPlagueJavelin(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_PLAGUEJAVCLOUD, 3);
	return TRUE;
}

static BOOL __fastcall MissileOnHitOilPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 29;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitExplosivePotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 42;
			MissileSpawnFromArgs(&tCreate);
			return TRUE;
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitFulminatingPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwMissile;
	UNIT *ptOwner;
	UNIT *ptSpawned;

	dwMissile = SeedRand_0fv(&ptMissile->tSeed, 3) + 52;
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 51;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	ptOwner = ptMissile;
	if (ptMissile && ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		ptSpawned = NULL;
	else
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 32;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nDX = 0;
		tCreate.nDY = 0;
		tCreate.nLevel = 1;
		tCreate.dwMissile = dwMissile;
		ptSpawned = MissileSpawnFromArgs(&tCreate);
	}
	UnitSetDead(ptSpawned);
	return TRUE;
}

static BOOL __fastcall MissileOnHitRancidGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_RANCIDGASCLOUD, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitChokingGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_CHOKINGGASCLOUD, 2);
	return TRUE;
}

static BOOL __fastcall MissileOnHitStranglingGasPotion(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, MISSILE_STRANGLINGGASCLOUD, 3);
	return TRUE;
}

void __fastcall MissileSpawnRingOfEight(UNIT *ptUnit, DWORD dwMissile, DWORD dwUnused3)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	int i;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwMissile);
	int anX[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
	int anY[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)UnitGetX_ypi(ptUnit);
	tCreate.nY = (int)UnitGetY_a1(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)MissileGetLevel_a07(ptUnit);
	tCreate.nSubLoops = tCreate.nLevel - 1;
	for (i = 0; i < 8; i++)
	{
		tCreate.nDX = anX[i];
		tCreate.nDY = anY[i];
		MissileSpawnFromArgs(&tCreate);
	}
}

static BOOL __fastcall MissileOnHitPantherPotGreen(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRingOfEight(ptMissile, MISSILE_RANCIDGASCLOUD, 1);
	return TRUE;
}

static BOOL __fastcall MissileOnHitGrimWard(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwMissile;
	int nLevel;

	ptOwner = UnitFindReferenced(ptMissile);
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	if (!ptOwner)
		return TRUE;
	dwMissile = ptMissile->dwClassId + 1;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = ptOwner;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	tCreate.nX = (int)UnitGetX_ypi(ptMissile);
	tCreate.nY = (int)UnitGetY_a1(ptMissile);
	switch (dwMissile)
	{
	case 250:
	case 253:
	case 256:
		tCreate.dwFlags |= 32768;
		tCreate.nRange = SkillsCalcParamThreeByLevel_h80r(SKILL_GRIM_WARD, nLevel);
		break;
	}
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		PathSetFacingImmediate_xt(ptNew->ptPath, PathGetFacing_hcbRaw((DWORD)ptMissile->ptPath));
	return TRUE;
}

#define MISSILE_CIRCLE_A \
	{ 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, \
	  -23, -24, -26, -27, -28, -29, -29, -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, \
	  -8, -5, -2, 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 }
#define MISSILE_CIRCLE_B \
	{ 0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29, 30, 29, 29, 28, 27, 26, 24, 23, 21, 19, \
	  16, 14, 11, 8, 5, 2, 0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29, -30, \
	  -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 }

static void __fastcall MissileUpdateFrozenOrb(UNIT *ptMissile)
{
	static const int nDirections = 64;
	int anA[64] = MISSILE_CIRCLE_A;
	int anB[64] = MISSILE_CIRCLE_B;
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nDirection;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 2;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		tCreate.dwMissile = 261;
		nDirection = (int)MissileGetScratchFirst_qyz(ptMissile);
#line 1060
		D2ASSERT(nDirection < nDirections);
#line 1061
		D2ASSERT(nDirection >= 0);
		tCreate.nDX = anA[nDirection];
		tCreate.nDY = anB[nDirection];
		MissileSpawnFromArgs(&tCreate);
		MissileSetScratchFirst_4s(ptMissile, (nDirection + 19) % 64);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFrozenOrbNova(UNIT *ptMissile)
{
	PATH *hPath;
	int nCount;
	int nA;
	int nB;
	int nOldA;
	int nNegB;
	int nY;

	nCount = (int)MissileCalcRangeUsed_qy7(ptMissile);
	if (nCount < 6 && nCount % 2 == 0)
	{
		hPath = ptMissile->ptPath;
		nA = (int)MissileGetScratchFirst_qyz(ptMissile);
		nB = (int)MissileGetScratchSecond_qru(ptMissile);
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
		nY = (int)UnitGetY_a1(ptMissile) + nB;

		PathSetTargetCoord_gx(hPath, ((int)UnitGetX_ypi(ptMissile) + nA), nY);
		PathCompute_34d(hPath, ptMissile);
		MissileSetScratchFirst_4s(ptMissile, nA);
		MissileSetScratchSecond_hj5(ptMissile, nB);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitFrozenOrb(UNIT *ptMissile, UNIT *ptTarget)
{
	int anA[64] = MISSILE_CIRCLE_A;
	int anB[64] = MISSILE_CIRCLE_B;
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int i;

	if (ptTarget)
		return TRUE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 2;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
	tCreate.dwMissile = 262;
	for (i = 0; i < 64; i += 4)
	{
		tCreate.nDX = anA[i];
		tCreate.nDY = anB[i];
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			MissileSetScratchFirst_4s(ptNew, anA[i]);
			MissileSetScratchSecond_hj5(ptNew, anB[i]);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHolyBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MONSTATS *ptMonStats;
	UNIT *ptOwner;
	BOOL fOwner;

	fOwner = TRUE;
	if (ptTarget)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
			fOwner = FALSE;
		switch (ptTarget->eType)
		{
		case UNIT_PLAYER:
			break;
		case UNIT_MONSTER:
			ptMonStats = (MONSTATS *)MonsterTblsGetStats_e3(ptTarget->dwClassId);
			if (ptMonStats->bLUndead || ptMonStats->bHUndead)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
				tCreate.dwMissile = 204;
				if (fOwner)
					MissileSpawnFromArgs(&tCreate);
				return TRUE;
			}
			break;
		default:
			return FALSE;
		}
		if (ptOwner && ptOwner->eType == UNIT_PLAYER && (UnitTestSelectPet(ptOwner, ptTarget) || UnitTestSelectAlly(ptOwner, ptTarget)))
		{
			GfxUnitAddOverlay(ptTarget, 26, 2, 0, 0, 0, 0, 0);
			return TRUE;
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitWarcry(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		UnitAddOverlay(ptTarget, 54, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitOverlayChargedBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 1, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitImmolationArrow(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnFireOnDisc(ptMissile, (int)SkillsGetTypeParamOne_9t8(SKILL_IMMOLATION_ARROW), 0);
	return TRUE;
}

static void __fastcall MissileSpawnFireOnDisc(UNIT *ptMissile, int nRadius, int nRange)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	DWORD dwPair;
	DWORD dwRoom;
	BOOL fMasked;
	int nX;
	int nY;
	int nRadiusSq;
	int nA;
	int nB;
	int nAtY;
	int nPosX;
	int nPosY;

	dwPair = (DWORD)FieldTblsAllocPair_q08i();
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	nRadiusSq = nRadius * nRadius;
	FieldTblsSetPair_2oo6(dwPair, nX, nY);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nRange)
		tCreate.dwFlags |= 32768;
	dwRoom = UnitGetPathRoom_018(ptMissile);
	for (nA = -nRadius; nA <= nRadius; nA++)
	{
		for (nB = -nRadius; nB <= nRadius; nB++)
		{
			nAtY = nB + nY;
			nPosY = nAtY;
			nPosX = nA + nX;
			if (!dwRoom)
				continue;
			if (nB * nB + nA * nA > nRadiusSq)
				continue;
			fMasked = FALSE;
			while (FieldTblsStep_h(dwPair, &nPosX, &nPosY))
			{
				if (CollisnTestPoint_gu6(dwRoom, nPosX, nPosY, 4) == 4)
				{
					fMasked = TRUE;
					break;
				}
			}
			if (fMasked)
				continue;
			dwRoom = (DWORD)DungeonFindRoomGame_pr(dwRoom, nA + nX, nAtY);
			if (!dwRoom)
				continue;
			if (DungeonRoomIsTown_5b(dwRoom))
				continue;
			if (nRange)
				tCreate.nRange = (int)SeedRand_0fv(ptSeed, 25) + nRange - 12;
			switch (SeedRand_0fv(ptSeed, 3))
			{
			case 0:
				tCreate.dwMissile = 69;
				break;
			case 1:
				tCreate.dwMissile = 104;
				break;
			case 2:
				tCreate.dwMissile = 105;
				break;
			}
			tCreate.nX = nA + nX;
			tCreate.nY = nAtY;
			if (SeedRand_0fv(ptSeed, 4))
				MissileSpawnFromArgs(&tCreate);
		}
	}
	FieldTblsFreePair_01v0(dwPair);
}

static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile)
{
	if (UnitTestAnimComplete_msu(ptMissile))
	{
		UnitSetDead(ptMissile);
		UnitDestroyLight(ptMissile);
		return;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile)
{
	if (UnitTestAnimComplete_msu(ptMissile))
	{
		UnitSetDead(ptMissile);
		PathSetVelocity_t8(ptMissile->ptPath, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitBoneSpear(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	if (ptTarget)
	{
		ptOwner = ptMissile;
		if (ptMissile)
		{
			if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
				ptOwner = UnitFindReferenced(ptMissile);
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 32;
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nDX = 0;
				tCreate.nDY = 0;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 204;
				MissileSpawnFromArgs(&tCreate);
			}
		}
		return FALSE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitBoneSpirit(UNIT *ptMissile, UNIT *ptTarget)
{
	SKILLFINDTARGET tFind;
	MISSILESTXT *ptStats;
	PATH *hPath;
	UNIT *ptOwner;
	UNIT *ptNext;
	DWORD dwRoom;
	DWORD dwBits;
	DWORD dwWay;
	int nReach;
	int nRange;
	int nDist;
	int nX;
	int nY;
	int i;

	hPath = ptMissile->ptPath;
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && !UnitIsDead(ptOwner))
	{
		dwRoom = UnitGetPathRoom_018(ptMissile);
		if (!(dwRoom && DungeonRoomIsTown_5b(dwRoom)) && (ptTarget || !(MissileGetScratchFirst_qyz(ptMissile) & 4)))
		{
			dwBits = MissileGetScratchFirst_qyz(ptMissile);
			if (dwBits & 1)
			{
				if (ptTarget && ptTarget != (UNIT *)PathGetTarget_kx6(hPath))
					return FALSE;
			}
			else if (dwBits & 2)
			{
				if ((int)MissileGetRangeLeft_8k(ptMissile) <= 0)
				{
				if (!(MissileGetScratchFirst_qyz(ptMissile) & 4))
				{
					ptOwner = UnitFindReferenced(ptMissile);
					if (ptOwner)
					{
						switch (ptMissile->dwClassId)
						{
						case 86:
							nReach = (int)SkillsGetTypeParamOne_9t8(22);
							break;
						case 193:
							nReach = (int)SkillsGetTypeParamOne_9t8(93);
							break;
						case 329:
							nReach = (int)SkillsGetTypeParamOne_9t8(211);
							break;
						default:
							return TRUE;
						}
							for (i = 0; i < (int)(sizeof(tFind) / sizeof(DWORD)); i++)
								((DWORD *)&tFind)[i] = 0;
							tFind.dwFlags = 3;
							tFind.hUnit = ptOwner;
							tFind.dwUnitId = 0xFFFFFFFF;
							tFind.nX = (int)UnitGetX_ypi(ptMissile);
							tFind.nY = (int)UnitGetY_a1(ptMissile);
							tFind.nRange = nReach;
							ptNext = SkillsFindNextTarget(&tFind);
							ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
							hPath = ptMissile->ptPath;
							if (!(ptNext && UnitIsDead(ptNext)))
						{
								nRange = ((int)MissileGetLevel_a07(ptMissile) - 1) * ptStats->LevRange + ptStats->Range;
								MissileSetRange_5bx(ptMissile, nRange);
								MissileSetRangeLeft_3i(ptMissile, nRange);
								if (ptNext)
								{
									PathSetTarget_ec(hPath, ptNext);
									MissileSetScratchFirst_4s(ptMissile, 5);
									nDist = (int)UnitGetProximityMetric_1g1(ptMissile, ptNext);
								}
								else
								{
									dwWay = MissileGetScratchSecond_qru(ptMissile);
									nX = (int)UnitGetX_ypi(ptMissile) + (short)dwWay;
									nY = (int)UnitGetY_a1(ptMissile) + (short)(dwWay >> 16);
									PathSetTargetCoord_gx(hPath, nX, nY);
									MissileSetScratchFirst_4s(ptMissile, 6);
									nDist = UnitUtilGetDistance_73(ptMissile, nX, nY);
								}
								if (nDist < 25)
									PathCompute_34d(hPath, ptMissile);
						}
						return FALSE;
					}
				}
				}
				else
				{
					if (MissileGetScratchFirst_qyz(ptMissile) & 4)
						return TRUE;
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateBoneSpirit(UNIT *ptMissile)
{
	PATH *hPath;
	UNIT *ptOwner;
	UNIT *ptTarget;
	int nDist;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner || UnitIsDead(ptOwner) || DungeonRoomIsTown_5b(UnitGetPathRoom_018(ptMissile)))
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (MissileGetScratchFirst_qyz(ptMissile) & 1)
	{
		UnitModeRemoveStaleTarget(ptMissile);
		hPath = ptMissile->ptPath;
		ptTarget = (UNIT *)PathGetTarget_kx6(hPath);
		if (ptTarget && !UnitIsDead(ptTarget) && UnitTestSelectEnemy(ptOwner, ptTarget) && (int)MissileGetRangeLeft_8k(ptMissile) % 5 == 0)
		{
			nDist = (int)UnitGetProximityMetric_1g1(ptMissile, ptTarget);
			if (nDist > 3 && nDist < 25)
				PathCompute_34d(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdatePoisonJav(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	int nLevel;

	if (StepTestSquareCrossed_wau(ptMissile->ptPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8205;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.hSpawnLocation = ptMissile;
		tCreate.dwMissile = 39;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		nLevel = (int)MissileGetLevel_a07(ptMissile);
		tCreate.nSubLoops = nLevel + nLevel - 2;
		tCreate.nLevel = nLevel;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdatePoisonJavCloud(UNIT *ptMissile)
{
	MissileSpawnScattered(ptMissile, 24, 1, 6, MISSILE_POISONPUFF);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileSpawnScattered(UNIT *ptMissile, DWORD dwOneIn, int nCount, int nSpread, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	int nX;
	int nY;
	int nDX;
	int nDY;
	DWORD dwBound; UNIT *ptOwner;
	int i;

	if (dwOneIn && SeedRand_0fv(&ptMissile->tSeed, dwOneIn) && MissileGetRangeLeft_8k(ptMissile))
		return;
	ptOwner = UnitFindReferenced(ptMissile); MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
	tCreate.dwMissile = dwMissile;
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nCount <= 0)
		return;
	dwBound = (DWORD)(nSpread + nSpread);
	i = nCount;
	do
	{
		nDX = (int)(dwBound ? SeedRand_0fv(ptSeed, dwBound) : 0) - nSpread;
		nDY = (int)(dwBound ? SeedRand_0fv(ptSeed, dwBound) : 0) - nSpread;
		if (nDX < 0)
			nDX -= nSpread;
		else
			nDX += nSpread;
		if (nDY < 0)
			nDY -= nSpread;
		else
			nDY += nSpread;
		tCreate.nDX = nDX + nX;
		tCreate.nDY = nDY + nY;
		MissileSpawnFromArgs(&tCreate);
		i--;
	} while (i);
}

static void __fastcall MissileUpdateChillBloodCloud(UNIT *ptMissile)
{
	MissileSpawnScattered(ptMissile, 6, 2, 6, MISSILE_CHILLBLOODPUFF);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFirewallMaker(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath;
	DWORD dwA;
	DWORD dwB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (StepTestSquareCrossed_wau(ptMissile->ptPath))
	{
		nX = (int)UnitGetX_ypi(ptMissile);
		nY = (int)UnitGetY_a1(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		if (ptMissile->dwClassId != 130)
		{
			switch (SeedRand_0fv(&ptMissile->tSeed, 3))
			{
			case 0:
				tCreate.dwMissile = 104;
				break;
			case 1:
				tCreate.dwMissile = 105;
				break;
			case 2:
				tCreate.dwMissile = 69;
				break;
			}
		}
		else
		{
			tCreate.dwMissile = tCreate.hSource->dwClassId != 45 ? 131 : 331;
		}
		if (SeedRand_0fv(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.nDX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nDY = (int)UnitGetY_a1(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			dwA = UnitGetXFixed_71h(ptMissile);
			dwB = UnitGetYFixed_qdz(ptMissile);
			hPath = ptNew->ptPath;
			PathSetRawX_gv(hPath, dwA);
			PathSetRawY_ao(hPath, dwB);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateChainLightning(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	PATH *hPath;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) >= (int)ptStats->InitSteps && StepTestSquareCrossed_wau(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		tCreate.dwMissile = 99;
		tCreate.nSubLoops = 3;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileCreateTrailParticle(UNIT *ptMissile, DWORD dwFrom)
{
	UNIT *ptFrom = (UNIT *)dwFrom;
	MISSILESTXT *ptStats;
	PATH *hPathFrom;
	PATH *hPath;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
	hPathFrom = ptFrom->ptPath;
	ParticleSetPlace(ptMissile, 0, 0, (int)SeedRand_0fv(&ptFrom->tSeed, 16) - 8);
	hPath = ptMissile->ptPath;
	PathSetFacingImmediate_xt(hPath, PathGetFacing_hcbRaw((DWORD)hPathFrom));
	PathSetFacingFree_279(hPath, 0);
	DWORD dwLen = ptStats->AnimLen;
	ptMissile->nAnimPos = (dwLen ? SeedRand_0fv(&ptMissile->tSeed, dwLen) : 0) << 8;
}

static void __fastcall MissileUpdateBoneSpear(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptNew;
	PATH *hPath;
	PATH *hPathNew;
	DWORD dwA;
	DWORD dwB;
	int nX;
	int nY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) >= (int)ptStats->InitSteps && StepTestSquareCrossed_wau(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		tCreate.dwMissile = 248;
		tCreate.nSubLoops = 3;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			hPathNew = ptNew->ptPath;
			PathSetFacingImmediate_xt(hPathNew, PathGetFacing_hcbRaw((DWORD)ptMissile->ptPath));
			dwA = UnitGetXFixed_71h(ptMissile);
			dwB = UnitGetYFixed_qdz(ptMissile);
			PathSetRawX_gv(hPathNew, dwA);
			PathSetRawY_ao(hPathNew, dwB);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMonsterLight(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	DWORD dwMissile;
	int nX;
	int nY;

	hPath = ptMissile->ptPath;
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	dwMissile = 99;
	if (ptOwner && MonsterUnitGetTypeLocalIndex_82(ptOwner) == 238)
		dwMissile = 258;
	if (StepTestSquareCrossed_wau(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		tCreate.dwMissile = dwMissile;
		tCreate.nSubLoops = 3;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nWait;
	int nSteps;

	ptOwner = UnitFindReferenced(ptMissile);
	nWait = (int)MissileGetScratchFirst_qyz(ptMissile);
	if (ptOwner)
	{
		if (!nWait)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptOwner;
			ptSeed = (D2SEED *)&ptMissile->tSeed;
			tCreate.dwFlags = 2;
			tCreate.dwMissile = 285;
			tCreate.nLevel = 1;
			tCreate.nDX = 20 - (int)SeedRand_0fv(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand_0fv(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand_0fv(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				MissileSetScratchFirst_4s(ptNew, tCreate.nDX);
				MissileSetScratchSecond_hj5(ptNew, tCreate.nDY);
			}
			nSteps = (int)MissileCalcRangeUsed_qy7(ptMissile);
			if (nSteps < 125)
				nWait = 25;
			else if (nSteps < 175)
				nWait = 10;
			else
				nWait = nSteps < 300 ? 3 : 15;
		}
		MissileSetScratchFirst_4s(ptMissile, nWait - 1);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	int nA;
	int nB;
	int nNewA;
	int nNewB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	hPath = ptMissile->ptPath;
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (StepTestSquareCrossed_wau(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 286;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		MissileSpawnFromArgs(&tCreate);
	}
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) % 3 == 0)
	{
		nA = (int)MissileGetScratchFirst_qyz(ptMissile);
		nB = (int)MissileGetScratchSecond_qru(ptMissile);
		if (SeedRand_0fv(&ptMissile->tSeed, 2))
		{
			nNewA = nA - nB;
			nNewB = nB + nA;
		}
		else
		{
			nNewA = nB + nA;
			nNewB = nB - nA;
		}
		nNewA = (nNewA * 3) / 4;
		nNewB = (nNewB * 3) / 4;
		nY = (int)UnitGetY_a1(ptMissile) + nNewB;

		PathSetTargetCoord_gx(hPath, ((int)UnitGetX_ypi(ptMissile) + nNewA), nY);
		PathCompute_34d(hPath, ptMissile);
		MissileSetScratchFirst_4s(ptMissile, nNewA);
		MissileSetScratchSecond_hj5(ptMissile, nNewB);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMephistoDeath(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nWait;
	int nCount;

	ptOwner = UnitFindReferenced(ptMissile);
	nWait = (int)MissileGetScratchFirst_qyz(ptMissile);
	nCount = (int)MissileGetScratchSecond_qru(ptMissile);
	if (ptOwner)
	{
		if (!nWait)
		{
			MissileSpawnToDrawnPlace(ptOwner, ptMissile, MISSILE_MEPHISTOFIREWALLMAKER);
			nWait = 16;
		}
		nWait--;
		MissileSetScratchFirst_4s(ptMissile, nWait);
		if (!nCount)
		{
			MISSILE_CLEAR(tCreate);
			ptSeed = (D2SEED *)&ptMissile->tSeed;
			tCreate.dwFlags = 258;
			tCreate.dwMissile = 302;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)SeedRand_0fv(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)SeedRand_0fv(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand_0fv(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand_0fv(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				MissileSetScratchFirst_4s(ptNew, SeedRand_0fv(ptSeed, 5));
			nCount = 4;
		}
		nCount--;
		MissileSetScratchSecond_hj5(ptMissile, nCount);
	}
	MissileUpdateDefault(ptMissile);
}

static UNIT * __fastcall MissileSpawnToDrawnPlace(UNIT *ptOwner, UNIT *ptFrom, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;

	MISSILE_CLEAR(tCreate);
	tCreate.hSource = ptOwner;
	ptSeed = (D2SEED *)&ptFrom->tSeed;
	tCreate.hSpawnLocation = ptFrom;
	tCreate.dwFlags = 2;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = 1;
	tCreate.nDX = 20 - (int)SeedRand_0fv(ptSeed, 40);
	tCreate.nDY = 20 - (int)SeedRand_0fv(ptSeed, 40);
	if (!tCreate.nDX && !tCreate.nDY)
		tCreate.nDX = (int)SeedRand_0fv(ptSeed, 19) + 1;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		MissileSetScratchFirst_4s(ptNew, tCreate.nDX);
		MissileSetScratchSecond_hj5(ptNew, tCreate.nDY);
	}
	return ptNew;
}

static void __fastcall MissileUpdateMephistoFirewall(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	int nA;
	int nB;
	int nNewA;
	int nNewB;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	hPath = ptMissile->ptPath;
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (StepTestSquareCrossed_wau(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 301;
		MissileSpawnFromArgs(&tCreate);
	}
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) % 4 == 0)
	{
		nA = (int)MissileGetScratchFirst_qyz(ptMissile);
		nB = (int)MissileGetScratchSecond_qru(ptMissile);
		switch (SeedRand_0fv(&ptMissile->tSeed, 4))
		{
		case 0:
			nNewA = ((nA - nB) * 3) / 4;
			nNewB = ((nB + nA) * 3) / 4;
			break;
		case 2:
			nNewA = ((nB + nA) * 3) / 4;
			nNewB = ((nB - nA) * 3) / 4;
			break;
		default:
			nNewA = nA;
			nNewB = nB;
			break;
		}
		nY = (int)UnitGetY_a1(ptMissile) + nNewB;

		PathSetTargetCoord_gx(hPath, ((int)UnitGetX_ypi(ptMissile) + nNewA), nY);
		PathCompute_34d(hPath, ptMissile);
		MissileSetScratchFirst_4s(ptMissile, nNewA);
		MissileSetScratchSecond_hj5(ptMissile, nNewB);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMephistoNoDraw(UNIT *ptMissile)
{
	int anX[4] = { -1, 0, 1, 0 };
	int anY[4] = { 0, -1, 0, 1 };
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nX;
	int nY;
	int i;

	if (MissileCalcRangeUsed_qy7(ptMissile) == 15)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)UnitGetX_ypi(ptOwner);
			nY = (int)UnitGetY_a1(ptOwner);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 8193;
			tCreate.hSource = ptOwner;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 115;
			for (i = 0; i < 4; i++)
			{
				tCreate.nX = anX[i] + nX;
				tCreate.nY = anY[i] + nY;
				MissileSpawnFromArgs(&tCreate);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateAndyControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nSteps;
	int nSize;
	int nRange;
	int nLow;
	int nSpread;
	int nCount;
	int i;
	int nReach;
	int nA;
	int nB;
	int nDX;
	int nDY;
	DWORD dwThird;

	ptOwner = UnitFindReferenced(ptMissile);
	nSteps = (int)MissileCalcRangeUsed_qy7(ptMissile);
	if (ptOwner)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		if (nSteps > 10)
		{
			if (nSteps < 30)
			{
				nSize = 1;
			}
			else if (nSteps < 85)
			{
				nSize = (nSteps - 15) / 4;
			}
			else
			{
				nRange = ((MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_ANDYCONTROL0))->Range;
				nLow = nRange - 50;
				if (nSteps < nLow)
					nSize = 12;
				else if (nSteps < nRange)
					nSize = 12 - (nSteps - nLow) / 4;
				else
					nSize = 1;
			}
			nSpread = nSize * 7;
			nCount = nSpread <= 8 ? nSpread : 8;
			for (i = 0; i < nCount; i++)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 311;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					nA = nSpread / 2 - (int)(nSpread ? SeedRand_0fv(ptSeed, nSpread) : 0);
					nB = (int)(nSpread ? SeedRand_0fv(ptSeed, nSpread) : 0);
					dwThird = SeedRand_0fv(ptSeed, 6);
					ParticleCreateOnUnit(ptNew);
					ParticleSetPlace(ptNew, nA, nSpread / 2 - nB, -30);
					ParticleSetSpeed(ptNew, 0, 0, dwThird, 1);
					ParticleSetAcceleration(ptNew, 0, 0, 3, 1);
				}
			}
			if (nSteps % 2 == 0)
			{
				if (nSize >= 3 || nSteps % 16 == 0)
				{
					if (nSize >= 3)
					{
						if (nSize < 6)
							nReach = 2;
						else
							nReach = (nSize >= 9) + 3;
						nDX = nReach / 2 - (int)SeedRand_0fv(ptSeed, nReach);
						nDY = nReach / 2 - (int)(nReach ? SeedRand_0fv(ptSeed, nReach) : 0);
					}
					else
					{
						nDX = 0;
						nDY = 0;
					}

					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 1;
					tCreate.hSource = ptOwner;
					tCreate.nLevel = 1;
					tCreate.dwMissile = 310;
					tCreate.nX = (int)UnitGetX_ypi(ptMissile) + nDX;
					tCreate.nY = (int)UnitGetY_a1(ptMissile) + nDY;
					MissileSpawnFromArgs(&tCreate);
				}
			}
			if (nSteps == 315)
				SoundInstCreateOrReuse(438, ptOwner, 0, 0, 0);
		}
		if (nSteps % 25 == 0)
			MissileSpawnToDrawnPlace(ptOwner, ptMissile, MISSILE_ANDYFIREWALLMAKER);
		if (nSteps == 90)
		{
			ViewStartShake(8, 2000, 3000, 2000);
		}
		else if (nSteps > 115 && nSteps < 315)
		{
			if (nSteps > 200 && nSteps < 225)
			{
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 8);
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 8);
			}
			else if (nSteps % 4 == 0)
			{
				MissileSpawnAndyFallingDebris(ptOwner, ptMissile, 40);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileSpawnAndyFallingDebris(UNIT *ptOwner, UNIT *ptFrom, int nSpread)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	DWORD dwRoom;
	DWORD dwDraw;
	int nSpreadSq;
	int nX;
	int nY;
	int i;

	ptNew = NULL;
	dwDraw = SeedRand_0fv(&ptFrom->tSeed, 3);
	MISSILE_CLEAR(tCreate);
	tCreate.dwMissile = dwDraw + 312;
	tCreate.dwFlags = 1;
	tCreate.nLevel = 1;
	tCreate.hSource = ptOwner;
	nSpreadSq = nSpread * nSpread;
	for (i = 0; i < 4 && !ptNew; i++)
	{
		nX = nSpread / 2 - (int)(nSpread ? SeedRand_0fv(&ptFrom->tSeed, nSpread) : 0);
		nY = nSpread / 2 - (int)(nSpread ? SeedRand_0fv(&ptFrom->tSeed, nSpread) : 0);
		if (nY * nY + nX * nX >= nSpreadSq)
			continue;
		nX += (int)UnitGetX_ypi(ptFrom);
		nY += (int)UnitGetY_a1(ptFrom);
		dwRoom = UnitGetPathRoom_018(ptFrom);
		if (!dwRoom)
			continue;
		dwRoom = (DWORD)DungeonFindRoomGame_pr(dwRoom, nX, nY);
		if (!dwRoom)
			continue;
		if (CollisnTestPatternAny_yxRaw(dwRoom, nX, nY, 0, 1))
			continue;
		tCreate.nX = nX;
		tCreate.nY = nY;
		ptNew = MissileSpawnFromArgs(&tCreate);
	}
	if (!ptNew)
		return;
	ParticleCreateOnUnit(ptNew);
	if (nSpread == 8)
	{
		ParticleSetPlace(ptNew, 0, 0, 400);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-50, 1);
	}
	else
	{
		ParticleSetPlace(ptNew, 0, 0, 200);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-25, 1);
	}
}

static BOOL __fastcall MissileOnHitAndyFallingDebris(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD dwDraw;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner && ptMissile)
	{
		dwDraw = SeedRand_0fv(&ptMissile->tSeed, 5);
		MISSILE_CLEAR(tCreate);
		tCreate.dwMissile = dwDraw + 315;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		MissileSpawnFromArgs(&tCreate);
		return TRUE;
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMephistoFlyingRocks(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	int nCount;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	nCount = (int)MissileGetScratchFirst_qyz(ptMissile);
	if (nCount > 0)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		i = nCount;
		do {
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 258;
			tCreate.dwMissile = 304;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)SeedRand_0fv(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)SeedRand_0fv(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand_0fv(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand_0fv(ptSeed, 19) + 1;
			MissileSpawnFromArgs(&tCreate);
			i--;
		} while (i);
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitMephistoNoDraw(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
		ptOwner->dwFlags |= 262144;
	return TRUE;
}

static void __fastcall MissileUpdateBlizzardCenter(UNIT *ptMissile)
{
	UNIT *ptNew;
	DWORD dwMissile;
	int nFrequency;
	int nSpread;

	dwMissile = SeedRand_0fv(&ptMissile->tSeed, 4) + 159;

	ptNew = MissileSpawnNearOnFrames(ptMissile, ((int)SkillsGetTypeParamOne_9t8(SKILL_BLIZZARD)), ((int)SkillsGetTypeParamThree_vn9(SKILL_BLIZZARD)), dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		MissileSetRange_5bx(ptNew, 24);
		MissileSetRangeLeft_3i(ptNew, 24);
	}
	MissileUpdateDefault(ptMissile);
}

static UNIT * __fastcall MissileSpawnNearOnFrames(UNIT *ptMissile, int nSpread, int nFrequency, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	DWORD dwRoom;
	DWORD dwBound;
	int nDX;
	int nDY;

#line 306
	D2ASSERT(nFrequency);
	if (!((int)MissileGetRangeLeft_8k(ptMissile) % nFrequency)) {
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
			return NULL;
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)UnitGetX_ypi(ptMissile);
		nDX += (int)MissileGetRangeLeft_8k(ptMissile);
		SeedSet_zey(ptSeed, nDX);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8195;
		tCreate.hSource = ptOwner;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		nSpread--;
		dwBound = (DWORD)(nSpread + nSpread);
		tCreate.dwMissile = dwMissile;
		nDX = nSpread - (int)(dwBound ? SeedRand_0fv(ptSeed, dwBound) : 0);
		nDY = (int)(dwBound ? SeedRand_0fv(&ptMissile->tSeed, dwBound) : 0);
		tCreate.nX = (int)UnitGetX_ypi(ptMissile) + nDX;
		tCreate.nY = (int)UnitGetY_a1(ptMissile) + (nSpread - nDY);
		dwRoom = UnitGetPathRoom_018(ptMissile);
		if (!dwRoom)
			return NULL;
		if (CollisnTestPoint_gu6(dwRoom, tCreate.nX, tCreate.nY, 4))
			return NULL;
		return MissileSpawnFromArgs(&tCreate); }
	return NULL;
}

static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile)
{
	UNIT *ptNew;
	DWORD dwMissile;
	int nLevel;

	dwMissile = SeedRand_0fv(&ptMissile->tSeed, 4) + 107;
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptNew = MissileSpawnNearOnFrames(ptMissile, nLevel + 5, nLevel, dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		MissileSetRange_5bx(ptNew, 24);
		MissileSetRangeLeft_3i(ptNew, 24);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateMeteorCenter(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	DWORD dwLight;
	DWORD dwSkill;
	DWORD dwMissile;
	DWORD dwSound;
	int nLevel;
	int nRadius;
	int nMax;
	int nLeft;

	dwLight = ptMissile->field_84;
	nLevel = (int)MissileGetLevel_a07(ptMissile) - 1;
	if (dwLight)
		nRadius = DLightMapGetRadius((LIGHT *)dwLight);
	else
		nRadius = 0;
	if (ptMissile->dwClassId != 133)
	{
		dwSkill = 56;
		dwMissile = 100;
	}
	else
	{
		dwSkill = 171;
		dwMissile = 132;
	}
	nMax = SkillsCalcParamOneByLevel_001(dwSkill, nLevel);
	if (nMax > 60)
		nMax = 60;
	else if (!nMax)
		nMax = 1;
	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	if (nLeft % (60 / nMax) == 0 && nRadius < nMax && dwLight)
		DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius + 1);
	if (nLeft == 59)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		tCreate.dwMissile = dwMissile;
		tCreate.nLevel = (int)MissileGetLevel_a07(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, -885, 0, 1475);
			ParticleSetSpeed(ptNew, 15, 0, (DWORD)-25, 1);
		}
		tCreate.dwMissile = 102;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, -885, 0, 1475);
			ParticleSetSpeed(ptNew, 15, 0, (DWORD)-25, 1);
		}
	}
	else if (nLeft == 2)
	{
		dwSound = UnitSndGetFirstInstance(ptMissile);
		if (dwSound)
			SoundInstRemoveUnitMaybeStop(dwSound, ptMissile, 1);
		SoundInstCreateOrReuse(1861, ptMissile, 0, 0, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBlaze(UNIT *ptMissile)
{
	MISSILESTXT *ptStats;
	int nFrame;
	int nStart;
	int nSpan;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
	nFrame = ptMissile->nAnimPos >> 8;
	if (nFrame == ptStats->SubStart - 1)
	{
		nStart = ptStats->SubStart;
		nSpan = (int)ptStats->SubStop - nStart;
		ptMissile->nAnimPos = ((nSpan ? SeedRand_0fv(&ptMissile->tSeed, nSpan) : 0) + nFrame) << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)MissileGetRangeLeft_8k(ptMissile) == (int)ptStats->SubStart)
	{
		nFrame = ptStats->SubStart - 3;
		if (nFrame < 0)
		{
#line 2786
			D2WARN(nFrame >= 0);
			nFrame = 0;
		}
		ptMissile->nAnimPos = nFrame << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)MissileGetRangeLeft_8k(ptMissile) < (int)ptStats->SubStart)
	{
		nFrame -= 2;
		if (nFrame < 0)
			nFrame = 0;
		ptMissile->nAnimPos = nFrame << 8;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCurseCenter(UNIT *ptMissile)
{
	DWORD dwMissile;
	int nRadius;
	int nX;
	int nY;

	dwMissile = MissileGetSpawnClass_3gd(ptMissile);
	nRadius = (int)MissileGetSpawnRadius_cvg(ptMissile);
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) < 10)
	{
		nX = (int)UnitGetX_ypi(ptMissile);
		nY = (int)UnitGetY_a1(ptMissile);
		MissileSpawnOnDisc(ptMissile, nX, nY, nRadius, dwMissile, 20);
	}
	MissileUpdateDefault(ptMissile);
}

UNIT * __fastcall MissileSpawnFootPrint(UNIT *ptUnit, int nFrame)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	BYTE bDirection;

	ptNew = NULL;
	if (ptUnit->ptPath)
	{
		bDirection = PathGetFacing_hcb(ptUnit->ptPath);
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptUnit;
		tCreate.hSpawnLocation = ptUnit;
		tCreate.dwMissile = 84;
		tCreate.nLevel = 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ptNew->nAnimPos = nFrame << 8;
			if (ptNew->ptPath)
				PathSetFacingSmoothed_3d(ptNew->ptPath, bDirection);
			UnitSetDead(ptNew); }
	}
	return ptNew;
}

static void __fastcall MissileUpdateDiabWallMaker(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD hSkill;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (StepTestSquareCrossed_wau(ptMissile->ptPath))
	{
		hSkill = SkillsFindByKey_ij(ptOwner, 197);
#line 2879
		D2ASSERT(hSkill);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		if (SeedRand_0fv(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.hSource = ptOwner;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		tCreate.nLevel = (int)SkillsCalcNodeLevel_yz8(ptOwner, hSkill, 1);
		tCreate.dwMissile = 180;
		tCreate.nDX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nDY = (int)UnitGetY_a1(ptMissile);
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateFingerMageSpider(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptTarget;
	UNIT *ptOwner;
	int nLevel;
	DWORD dwTheirs;
	int nDX;
	int nDY;

	hPath = ptMissile->ptPath;
#line 2906
	D2ASSERT(hPath);
	ptTarget = (UNIT *)PathGetTarget_kx6(hPath);
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	if (nLevel < -20)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (nLevel <= 0)
		MissileSetLevel_0uw(ptMissile, nLevel - 1);
	if (!ptTarget)
		ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget && (int)MissileGetRangeLeft_8k(ptMissile) % 5 == 0 && nLevel > 0 && (int)UnitGetProximityMetric_1g1(ptMissile, ptTarget) < 20)
	{
		nDX = 0;
		nDY = 0;
		if (UnitGetX_ypi(ptTarget) > UnitGetX_ypi(ptMissile))
		{
			nDX = 2;
		}
		else
		{
			dwTheirs = UnitGetX_ypi(ptTarget);
			if (dwTheirs < UnitGetX_ypi(ptMissile))
				nDX = -2;
		}
		dwTheirs = UnitGetY_a1(ptTarget);
		if (dwTheirs > UnitGetY_a1(ptMissile))
		{
			nDY = 2;
		}
		else
		{
			dwTheirs = UnitGetY_a1(ptTarget);
			if (dwTheirs < UnitGetY_a1(ptMissile))
				nDY = -2;
		}
		PathSetTargetCoord_gx(hPath, (int)UnitGetX_ypi(ptMissile) + nDX, (int)UnitGetY_a1(ptMissile) + nDY);
		PathCompute_34d(hPath, ptMissile);
	}
	if ((int)MissileGetRangeLeft_8k(ptMissile) % 3 == 0 && nLevel > 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		tCreate.nRange = (int)MissileGetRange_l40(ptMissile) - 1;
		tCreate.nVelocity = 0;
		tCreate.dwMissile = ptMissile->dwClassId;
		tCreate.hSource = ptOwner;
		tCreate.nLevel = 0;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHealingBolt(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptOwner;
	int nKind;

	if (!ptTarget)
		return TRUE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	if (ptOwner->eType == UNIT_PLAYER && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptOwner->dwId)
	{
		nKind = (int)RosterPetsGetKind(ptTarget->dwId);
		if (nKind >= 3 && nKind <= 6)
			return TRUE;
	}
	return FALSE;
}

static BOOL __fastcall MissileOnHitFingerMageSpider(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 126, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitDiabLight(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 145, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static BOOL __fastcall MissileOnHitFrostNova(UNIT *ptMissile, UNIT *ptTarget)
{
	if (ptTarget)
		GfxUnitAddOverlay(ptTarget, 36, 2, 0, 0, 0, 0, 0);
	return TRUE;
}

static void __fastcall MissileUpdateDenOfEvilLight(UNIT *ptMissile)
{
	int nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	if (nLeft < 100)
	{
		MissileSetRangeLeft_3i(ptMissile, 500);
	}

	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCairnStones(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	CMISSILEARGS tBolt;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	UNIT *ptUnit;
	UNIT *ptOther;
	DWORD dwId;
	int nLeft;
	int nParam;
	int nShowEnd;
	int nX;
	int nY;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_CAIRNSTONES);
	ptOwner = UnitFindReferenced(ptMissile);
	nParam = ptStats->Param1;
	nShowEnd = nParam + 125;
	if (nLeft < ptStats->Range - nParam && nLeft > nParam)
	{
		ptNew = MissileSpawnNearOnFrames(ptMissile, 17, ptStats->Param2, MISSILE_CAIRN_STONES_BOLT);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 280);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-70, 1);
			MissileSetRange_5bx(ptNew, 4);
			MissileSetRangeLeft_3i(ptNew, 4);
		}
	}
	if (nLeft < nShowEnd && nLeft > nParam)
	{
		for (ptUnit = ((DUNGEONROOM *)UnitGetPathRoom_018(ptMissile))->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			if (ptUnit->eType != UNIT_OBJECT || ptUnit->dwClassId < 17 || ptUnit->dwClassId >= 22)
				continue;
			nY = (int)UnitGetY_a1(ptUnit);
			nX = (int)UnitGetX_ypi(ptUnit);
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1;
				tCreate.hSource = ptOwner;
				tCreate.nX = nX;
				tCreate.nY = nY;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 384;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					ParticleSetPlace(ptNew, 0, 0, 280);
					ParticleSetSpeed(ptNew, 0, 0, (DWORD)-70, 1);
					MissileSetRange_5bx(ptNew, 4);
					MissileSetRangeLeft_3i(ptNew, 4);
				}
			}
			if (nLeft % 8)
				continue;
			dwId = MissileGetScratchFirst_qyz(ptMissile);
			ptOther = NULL;
			if (dwId)
				ptOther = UnitGetFromId(dwId, UNIT_OBJECT);
			if (!ptOther)
			{
				MissileSetScratchFirst_4s(ptMissile, ptUnit->dwId);
				continue;
			}
			MISSILE_CLEAR(tBolt);
			tBolt.dwFlags = 1057;
			tBolt.hSource = ptOwner;
			tBolt.nX = (int)UnitGetX_ypi(ptUnit);
			tBolt.nY = (int)UnitGetY_a1(ptUnit);
			tBolt.nLevel = 1;
			tBolt.dwMissile = 290;
			tBolt.nDX = (int)UnitGetX_ypi(ptOther);
			tBolt.nDY = (int)UnitGetY_a1(ptOther);
			MissileSpawnFromArgs(&tBolt);
			if (!SeedRand_0fv(&ptOther->tSeed, 4))
				MissileSetScratchFirst_4s(ptMissile, ptUnit->dwId);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTowerMist(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	int nDX;
	int nDY;
	int nX;
	int nY;
	int nRX;
	int nRY;

	MISSILE_CLEAR(tCreate);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)SeedRand_0fv(ptSeed, 20) - 10;
	nDY = (int)SeedRand_0fv(ptSeed, 20) - 10;
	nRX = (int)SeedRand_0fv(ptSeed, 6);
	nX = (int)UnitGetX_ypi(ptMissile) + nRX - 3;
	nRY = (int)SeedRand_0fv(ptSeed, 6);
	nY = (int)UnitGetY_a1(ptMissile) + nRY - 3;
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nDX = nX + nDX;
	tCreate.nY = nY;
	tCreate.nDY = nY + nDY;
	tCreate.nLevel = 1;
	tCreate.dwMissile = ptMissile->dwClassId + 1;
	MissileSpawnFromArgs(&tCreate);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile)
{
	int nLeft;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	else if (nLeft == 50)
		SoundInstCreateOrReuse(3540, NULL, 0, 0, 0);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile)
{
	int nSteps;

	nSteps = (int)MissileCalcRangeUsed_qy7(ptMissile);
	switch (nSteps)
	{
	case 35:
		MissileTblsGetMissile_ga(ptMissile->dwClassId);
		UnitSetMissileAnimRate_6i(ptMissile, ptMissile->nAnimRate << 1);
		break;
	case 8:
		MissileTblsGetMissile_ga(ptMissile->dwClassId);
		ParticleSetAcceleration(ptMissile, 0, 0, 256, 0);
		UnitSetMissileAnimRate_6i(ptMissile, (int)ptMissile->nAnimRate >> 1);
		break;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFFragmentThird(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptObject;
	UNIT *ptNew;
	int nWait;
	int nTheirs;
	int nDX;
	int nDY;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		nWait = (int)MissileGetScratchSecond_qru(ptMissile);
		if (!nWait)
		{
			nTheirs = (int)MissileGetScratchFirst_qyz(ptMissile);
			ptObject = UnitGetFromId(nTheirs, UNIT_OBJECT);
			if (ptObject)
			{
				nDX = (int)UnitGetX_ypi(ptMissile) - (int)UnitGetX_ypi(ptObject);
				nDY = (int)UnitGetY_a1(ptMissile) - (int)UnitGetY_a1(ptObject);
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 377;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					ParticleCreateOnUnit(ptNew);
					ParticleSetPlace(ptNew, 0, 0, 0);
					ParticleSetSpeed(ptNew, 0, 0, 2, 1);
					ParticleSetAcceleration(ptNew, 0, 0, 0, 1);
					MissileSetScratchFirst_4s(ptNew, nDX);
					MissileSetScratchSecond_hj5(ptNew, nDY);
				}
			}
			nWait = (int)SeedRand_0fv(&ptMissile->tSeed, 35) + 10;
		}
		MissileSetScratchSecond_hj5(ptMissile, nWait - 1);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFFragmentPair(UNIT *ptMissile)
{
	UNIT *ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		ptMissile->nAnimPos = 0;
	}

	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHFFragmentFirst(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.dwMissile = 375;
		tCreate.nLevel = 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			MissileSetScratchFirst_4s(ptNew, MissileGetScratchFirst_qyz(ptMissile));
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_HFCONTROL);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 32773;
		tCreate.hSource = ptOwner;
		tCreate.dwMissile = 376;
		tCreate.nLevel = 1;
		tCreate.nVelocity = 0;
		tCreate.nRange = ptStats->Range;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			MissileSetScratchFirst_4s(ptNew, MissileGetScratchFirst_qyz(ptMissile));
			MissileSetScratchSecond_hj5(ptNew, SeedRand_0fv(&ptMissile->tSeed, 35) + 10);
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateHFControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwId;
	int nSteps;
	int nAbsX;
	int nAbsY;
	int nWay;
	int i;

	dwId = MissileGetScratchFirst_qyz(ptMissile);
	nSteps = (int)MissileCalcRangeUsed_qy7(ptMissile);
	if (UnitGetFromId(dwId, UNIT_OBJECT) && nSteps == 10)
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_HFFRAGMENT1);
		int anX[14] = { -4, 2, 4, -3, -2, 3, 5, -3, -5, 5, -6, -1, 0, 6 };
		int anY[14] = { 6, 4, -4, -2, 1, 7, 0, 3, -4, -3, 4, -5, 5, -3 };
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			memset(&tCreate, 0, sizeof(tCreate));
			tCreate.dwFlags = 33026;
			tCreate.dwMissile = 374;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = 1;
			for (i = 0; i < 14; i++)
			{
				tCreate.nDX = anX[i];
				tCreate.nDY = anY[i];
				nAbsX = anX[i] < 0 ? -anX[i] : anX[i];
				nAbsY = anY[i] < 0 ? -anY[i] : anY[i];
				if (anX[i] >= anY[i])
					nWay = (nAbsX + nAbsY * 2) >> 1;
				else
					nWay = (nAbsY + nAbsX * 2) >> 1;
				tCreate.nRange = ptStats->Range * nWay / 6;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					MissileSetScratchFirst_4s(ptNew, dwId);
					MissileSetScratchSecond_hj5(ptNew, SeedRand_0fv(&ptMissile->tSeed, 35) + 10);
				}
			}
		}
		ViewStartShake(4, 80, 80, 400);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateIzualControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nLeft;
	int nDX;
	int nDY;
	int nX;
	int nY;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_IZUAL_CONTROL);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)SeedRand_0fv(ptSeed, 20) - 10;
	nDY = (int)SeedRand_0fv(ptSeed, 20);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = (int)UnitGetX_ypi(ptMissile);
	tCreate.nY = (int)UnitGetY_a1(ptMissile);
	tCreate.nDX = (int)UnitGetX_ypi(ptMissile) + nDX;
	nY = (int)UnitGetY_a1(ptMissile);
	tCreate.nLevel = 1;
	tCreate.dwMissile = 380;
	tCreate.nDY = nY + nDY - 10;
	MissileSpawnFromArgs(&tCreate);
	if (nLeft < ptStats->Range - ptStats->Param1 && nLeft > ptStats->Range - ptStats->Param2)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)SeedRand_0fv(ptSeed, 10);
			nX = nX + (int)UnitGetX_ypi(ptOwner) - 5;
			nY = (int)SeedRand_0fv(ptSeed, 10);
			nY = nY + (int)UnitGetY_a1(ptOwner) - 5;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.nDX = nX;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 382;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				int nAccel = (int)SeedRand_0fv(ptSeed, 3) + 3;
				ParticleSetAcceleration(ptNew, 0, 0, (DWORD)-nAccel, 1);
				ParticleSetFall(ptNew, 0, 15);
				ParticleSetNoStepLimit(ptNew);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTowerChestSpawner(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	D2SEED *ptSeed;
	int nLeft;
	int nDX;
	int nDY;
	int nY;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_TOWERCHESTSPAWNER);
	if (nLeft == ptStats->Range - ptStats->Param1)
		MissileSetScratchSecond_hj5(ptMissile, 1);
	if (MissileGetScratchSecond_qru(ptMissile) && nLeft % ptStats->Param2 == 0)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)SeedRand_0fv(ptSeed, 20) - 10;
		nDY = (int)SeedRand_0fv(ptSeed, 20);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		tCreate.nDX = (int)UnitGetX_ypi(ptMissile) + nDX;
		nY = (int)UnitGetY_a1(ptMissile);
		tCreate.nLevel = 1;
		tCreate.nDY = nY + nDY - 10;
		tCreate.dwMissile = 292;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHoradricStaff(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	const MISSILESPOT *ptSpot;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath;
	int nLeft;
	int nAt;
	int nX;
	int nY, nCur;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	nAt = 325;
	for (nCur = (int)&sgatSpot[0].dwDirection; nCur < (int)&sgatSpot[7].dwDirection; nCur += sizeof(MISSILESPOT))
	{	ptSpot = (const MISSILESPOT *)(nCur - 8);
		if (nLeft > nAt)
			break;
		if (nLeft == nAt)
		{
			nY = (int)UnitGetY_a1(ptMissile) + ptSpot->nDY;
			nX = (int)UnitGetX_ypi(ptMissile) + ptSpot->nDX;
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1;
				tCreate.hSource = ptOwner;
				tCreate.nX = nX;
				tCreate.nY = nY;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 340;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					PathSetFacingImmediate_xt(ptNew->ptPath, (BYTE)ptSpot->dwDirection);
					MissileSetRange_5bx(ptNew, nLeft);
					MissileSetRangeLeft_3i(ptNew, nLeft);
				}
			}
		}
		nAt -= 25;
	}
	if (nLeft < 165 && nLeft % 2 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		tCreate.nDX = (int)UnitGetX_ypi(ptMissile) - 13;
		tCreate.nDY = (int)UnitGetY_a1(ptMissile) + 3;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 339;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 70);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-1, 1);
			hPath = ptNew->ptPath;
			PathSetFacingImmediate_xt(hPath, 21);
			PathSetFacingFree_279(hPath, 0);
		}
	}
	if (nLeft < 150)
	{
		nX = (int)UnitGetX_ypi(ptMissile) - 13;
		nY = (int)UnitGetY_a1(ptMissile) + 3;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = (int)SeedRand_0fv(&ptMissile->tSeed, 5) + nX + 1;
		tCreate.nDY = (int)SeedRand_0fv(&ptMissile->tSeed, 10) + nY - 5;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 150;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			UnitSetMissileAnimRate_6i(ptNew, 64);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitRadamentHandOfGod(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;
	int nCount;
	int nX;
	int nY;
	int i;

	if (ptTarget)
		return FALSE;
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	SeedSet_zey(ptSeed, MissileGetScratchSecond_qru(ptMissile));
	nCount = (int)MissileGetScratchFirst_qyz(ptMissile);
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = 349;
	tCreate.nLevel = 1;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = (int)SeedRand_0fv(ptSeed, 20) + (nX - 10);
		tCreate.nDY = (int)SeedRand_0fv(ptSeed, 20) + (nY - 10);
		if (tCreate.nDX == nX && tCreate.nDY == nY)
		{
			i--;
		}
		else
		{
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				SkillsSorOnMissileMadeSetPath(ptNew, tCreate.nDX);
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateRadamentDeath(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nLeft;
	int nX;
	int nY;
	int i;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	for (i = 0; i < 5; i++)
	{
		if (nLeft > sgaanRateA[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateA[i][RATE_EVERY] == 0)
	{
		nY = (int)UnitGetY_a1(ptMissile);
		nX = (int)UnitGetX_ypi(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 348;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				MissileSetScratchFirst_4s(ptNew, sgaanRateA[i][RATE_VALUE]);
				MissileSetScratchSecond_hj5(ptNew, nLeft);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitHellMeteorDown(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptStats;
	int nX;
	int nY;

	if (ptTarget)
		return FALSE;

	if (!CollisnTestSize_n0h(UnitGetPathRoom_018(ptMissile), ((int)UnitGetX_ypi(ptMissile)), ((int)UnitGetY_a1(ptMissile)), 3, 1))
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(MISSILE_HELLMETEORDOWN);
		MissileSpawnFireOnDisc(ptMissile, ptStats->Param1, 25);
	}
	return TRUE;
}

static void __fastcall MissileUpdateTaintedSunControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	UNIT *ptObject;
	int nLeft;
	int nX;
	int nY;
	int nA;
	int nB;
	int i;
	int j;
	D2SEED *ptSeed;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateB[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateB[i][RATE_EVERY] == 0)
	{
		nX = (int)UnitGetX_ypi(ptMissile);
		nY = (int)UnitGetY_a1(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nLevel = 1;
		tCreate.dwMissile = 351;
		for (j = 0; j < sgaanRateB[i][RATE_VALUE]; j++)
		{
			nA = (int)SeedRand_0fv(ptSeed, 10) - 5;
			if ((nA < 0 ? -nA : nA) < 2)
				nA = 5;
			nB = (int)SeedRand_0fv(ptSeed, 10) - 5;
			if ((nB < 0 ? -nB : nB) < 2)
				nB = 5;
			tCreate.nX = nX + nA * 2;
			tCreate.nY = nY + nB * 2;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				MissileSetScratchFirst_4s(ptNew, ptMissile->dwId);
		}
	}
	if (nLeft < 25)
		MissileSetScratchFirst_4s(ptMissile, 3);
	else if (nLeft < 75)
		MissileSetScratchFirst_4s(ptMissile, 2);
	if (nLeft <= 1)
	{
		ptObject = UnitGetFromId(MissileGetScratchSecond_qru(ptMissile), UNIT_OBJECT);
		if (ptObject)
		{
			GfxUnitAddOverlay(ptObject, 182, 3, 0, 0, 0, 0, 0);
			if (!ptObject->field_84)
				ptObject->field_84 = (DWORD)DLightMapCreateLight(ptObject, 2, 60, 255, 255, 255, 255);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitTaintedSunFlash(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOther;
	UNIT *ptNew;

	if (ptTarget)
		return FALSE;
	ptOther = UnitGetFromClientId(MissileGetScratchFirst_qyz(ptMissile), UNIT_MISSILE);
	if (!(ptOther))
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 40993;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.dwMissile = 352;
	tCreate.nLevel = 1;
	tCreate.nRange = (int)MissileGetRangeLeft_8k(ptOther);
	tCreate.nX = (int)UnitGetX_ypi(ptMissile);
	tCreate.nY = (int)UnitGetY_a1(ptMissile);
	tCreate.nDX = (int)UnitGetX_ypi(ptOther);
	tCreate.nDY = (int)UnitGetY_a1(ptOther);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		MissileSetScratchFirst_4s(ptNew, ptOther->dwId);

	return TRUE;
}

static void __fastcall MissileUpdateTaintedSunBall(UNIT *ptMissile)
{
	D2SEED *ptSeed;
	PATH *hPath;
	UNIT *ptOther;
	int nState;
	int nTheirs;
	int nDist;
	int nNear;
	int nDX;
	int nDY;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nState = (int)MissileGetScratchSecond_qru(ptMissile);
	hPath = ptMissile->ptPath;
	ptOther = UnitGetFromClientId(MissileGetScratchFirst_qyz(ptMissile), UNIT_MISSILE);
	if (ptOther)
	{
		nTheirs = (int)MissileGetScratchFirst_qyz(ptOther);
		nDist = (int)UnitGetProximityMetric_1g1(ptMissile, ptOther);
		nNear = (int)SeedRand_0fv(ptSeed, 5);
		if (nNear <= 1)
			nNear = 1;
		if (nState != nTheirs && nTheirs > 1)
		{
			MissileSetScratchSecond_hj5(ptMissile, nTheirs);
			switch (nTheirs)
			{
			case 2:
				PathSetVelocity_t8(hPath, 0);
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
				ParticleSetEnd(ptMissile, 0, 0, SeedRand_0fv(ptSeed, 40) + 170);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathSetTargetCoord_gx(hPath, (int)UnitGetX_ypi(ptOther), (int)UnitGetY_a1(ptOther));
				PathSetVelocity_t8(hPath, 768);
				PathCompute_34d(hPath, ptMissile);
				break;
			case 3:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
				ParticleSetEnd(ptMissile, 0, 0, SeedRand_0fv(ptSeed, 40));
				ParticleSetEndFromBelow(ptMissile, 0);
				PathCompute_34d(hPath, ptMissile);
				break;
			case 4:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 20, 1);
				ParticleSetEnd(ptMissile, 0, 0, 400);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathCompute_34d(hPath, ptMissile);
				break;
			}
		}
		else if (nDist < nNear && !nState)
		{
			MissileSetScratchSecond_hj5(ptMissile, 1);
			ParticleSetResumed(ptMissile);
			ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
		}
		else if (nState == 1)
		{
			nDX = (int)UnitGetX_ypi(ptMissile) - (int)UnitGetX_ypi(ptOther);
			nDY = (int)UnitGetY_a1(ptMissile) - (int)UnitGetY_a1(ptOther);
			if (nDX || nDY)
			{
				PathSetTargetCoord_gx(hPath, (int)UnitGetX_ypi(ptMissile) - nDY, (int)UnitGetY_a1(ptMissile) + nDX);
				PathSetVelocity_t8(hPath, 2560);
				PathCompute_34d(hPath, ptMissile);
			}
		}
		else if (nState == 3)
		{
			PathSetTargetCoord_gx(hPath, (int)UnitGetX_ypi(ptOther), (int)UnitGetY_a1(ptOther));
			PathSetVelocity_t8(hPath, 512);
			PathCompute_34d(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;

	if ((int)MissileGetRangeLeft_8k(ptMissile) % 4 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 9505;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 354;
		tCreate.nLevel = 1;
		tCreate.nX = (int)UnitGetX_ypi(ptMissile);
		tCreate.nY = (int)UnitGetY_a1(ptMissile);
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		tCreate.nDX = tCreate.nX - (int)SeedRand_0fv(ptSeed, 12);
		tCreate.nDY = (int)SeedRand_0fv(ptSeed, 13) + tCreate.nY - 6;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitQueenDeathGlob(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	DWORD dwMissile;
	int nLevel;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (SeedRand_0fv(ptSeed, 2) > 0)
		return TRUE;
	dwMissile = SeedRand_0fv(ptSeed, 2) + ptMissile->dwClassId + 1;
	nLevel = (int)MissileGetLevel_a07(ptMissile);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = dwMissile;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
				PathSetFacingImmediate_xt(hPath, PathGetFacing_hcbRaw((DWORD)hOldPath));
				PathSetFacingFree_279(hPath, 0);
			}
		}
	}
	return TRUE;
}

static void __fastcall MissileUpdateDurielDeathControl(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptNew;
	int nLeft;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	nLeft = (int)MissileGetRangeLeft_8k(ptMissile);
	if (nLeft == 325)
		ViewStartShake(20, 0, 6000, 0);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateC[i][RATE_ABOVE])
			break;
	}
	nX = (int)UnitGetX_ypi(ptMissile);
	nY = (int)UnitGetY_a1(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nLeft % sgaanRateC[i][RATE_EVERY] == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 42;
		tCreate.nLevel = 1;
		nDX = (int)SeedRand_0fv(ptSeed, 40) - 20;
		nDY = (int)SeedRand_0fv(ptSeed, 40) - 20;
		tCreate.nX = nDX + nX;
		tCreate.nY = nDY + nY;
		MissileSpawnFromArgs(&tCreate);
	}
	if (nLeft % sgaanRateC[i][RATE_VALUE] == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 364;
		tCreate.nLevel = 1;
		nDX = (int)SeedRand_0fv(ptSeed, 40) - 20;
		nDY = (int)SeedRand_0fv(ptSeed, 40) - 20;
		tCreate.nX = nDX + nX;
		tCreate.nY = nDY + nY;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 150);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-10, 1);
			MissileSetRange_5bx(ptNew, 15);
			MissileSetRangeLeft_3i(ptNew, 15);
			MissileSetAnimRate_uh(ptNew, 128);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitDurielDeathRock(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	if (ptTarget)
		return FALSE;
	SkillsSpawnMissilesAroundAim(ptMissile, MISSILE_DURIELDEATHDEBRIS, 3, 6, 1);
	ptOwner = ptMissile;
	if (ptMissile)
	{
		if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
			ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 32;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nDX = 0;
			tCreate.nDY = 0;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 366;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	return TRUE;
}

void __fastcall MissileUpdate(UNIT *ptUnit)
{
	DWORD dwClass;
	MISSILESTXT *ptStats;
	MISSILESTXT *ptStats2;
	DWORD dwLight;
	DWORD dwRand;
	DWORD dwRoom;
	DWORD dwY;
	DWORD dwX;
	PFNMDO pfnDo;

	dwClass = ptUnit->dwClassId;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(dwClass);
#line 5352
	D2ASSERT(ptStats);
	if (ptStats->Flicker)
	{
		ptStats2 = (MISSILESTXT *)MissileTblsGetMissile_ga(ptUnit->dwClassId);
		if (!(ptUnit->nAnimPos & 768))
		{
			dwLight = ptUnit->field_84;
			if (dwLight && DLightMapGetRadius((LIGHT *)dwLight) >= (int)ptStats2->Light && ptStats2->Param1 > 0)
			{
				dwRand = SeedRand_0fv(&ptUnit->tSeed, ptStats2->Param1);
				DLightMapSetRadius((LIGHT *)dwLight, ptStats2->Light + dwRand);
			}
		}
	}
	dwRoom = UnitGetPathRoom_018(ptUnit);
	dwY = UnitGetY_a1(ptUnit);

	if (DungeonRoomIsTown_5b(DungeonFindRoomGame_pr(dwRoom, UnitGetX_ypi(ptUnit), dwY)))
	{
		ClientKillMissile(ptUnit, NULL, FALSE);
		return;
	}
	pfnDo = sgtMissileData.sgatMissileFns[dwClass].pfnDo;
	if (pfnDo)
		pfnDo(ptUnit);
}

void __fastcall MissileUpdateDefault(UNIT *ptMissile)
{
	MISSILESTXT *ptStats;
	PATH *hPath;
	DWORD dwClass;
	int nOff;
	DWORD dwMode;
	int nActivate;
	DWORD dwHit;
	WORD *pwPoints;
	int nPoints;
	DWORD dwRoom;
	int i;
	WORD *pwPoint;
	DWORD dwSize;
	UNIT *ptHit;
	int nSubStop;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptMissile->dwClassId);
#line 5374
	D2ASSERT(ptStats);
	if ((int)MissileCalcRangeUsed_qy7(ptMissile) > (int)ptStats->InitSteps)
		ptMissile->dwFlags &= ~262144;
	if (!ParticleTestActive(ptMissile))
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (!ptStats->LoopAnim)
	{
		if (!UnitTestAnimComplete_msu(ptMissile))
			UnitStepAnimPos_382(ptMissile);
	}
	else
	{
		if (ptStats->SubLoop)
		{
			nSubStop = ptStats->SubStop;
			if ((int)MissileGetRangeLeft_8k(ptMissile) > (int)ptStats->AnimLen - nSubStop + 1)
				UnitStepAnimPosTo_a2e(ptMissile, ptStats->SubStart, nSubStop);
			else
				UnitStepAnimPos_382(ptMissile);
		}
		else
			UnitStepAnimPos_382(ptMissile);
	}
	hPath = ptMissile->ptPath;
	if (PathGetVelocity_kho(hPath))
		StepUnitWalk_4qf(ptMissile, GameGetWalkStepArg());
	dwClass = ptMissile->dwClassId;
	if (((int)dwClass >= 18 && (int)dwClass <= 21) || dwClass == 76 || dwClass == 322)
	{
		nOff = (int)UnitGetScreenX_yb5(ptMissile);
		nOff -= ScrollGetOffsetX();
		if (nOff < 0 || nOff > 640)
		{
			ClientKillMissile(ptMissile, NULL, FALSE);
			return;
		}
		nOff = (int)UnitGetScreenY_lew(ptMissile);
		nOff -= ScrollGetOffsetY();
		if (nOff < 0 || nOff > 544)
		{
			ClientKillMissile(ptMissile, NULL, FALSE);
			return;
		}
		MissileSetRangeLeft_3i(ptMissile, 128);
	}
	MissileSetRangeLeft_3i(ptMissile, MissileGetRangeLeft_8k(ptMissile) - 1);
	if ((int)MissileGetRangeLeft_8k(ptMissile) <= 0)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	dwMode = ptMissile->dwMode;
	if (!dwMode)
		return;

	if ((int)MissileGetRangeLeft_8k(ptMissile) > ((int)MissileGetActivateAt_xr(ptMissile)))
		return;
	dwHit = PathGetLineOfSight_gseRaw((DWORD)hPath);
	if (dwHit & 5)
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (dwMode == 6 || !(WORD)dwHit)
		return;
	nPoints = (int)PathGetSavedSteps_09a(hPath, &pwPoints);
	dwRoom = UnitGetPathRoom_018(ptMissile);
	for (i = 0; i < nPoints; i++)
	{
		pwPoint = pwPoints + i * 2;
		dwSize = UnitGetSizeX_eg7(ptMissile);
		ptHit = (UNIT *)UnitUtilFindUnitAtPoint_hw(dwRoom, pwPoint[0], pwPoint[1], sgtMissileData.sgatCollide[dwMode].pfnCollide, dwSize);
		if (ptHit && !UnitIsDead(ptHit))
		{
			ClientKillMissile(ptMissile, ptHit, FALSE);
			return;
		}
	}
}

UNIT * __fastcall ClientKillMissile(UNIT *ptMissile, UNIT *ptTarget, BOOL fExplode)
{
	CMISSILEARGS tCreate;
	int nClass;
	DWORD dwNext;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;
	DWORD dwEnd;
	DWORD dwEndNew;
	MISSILESTXT *ptOwn;
	DWORD dwPierce;
	DWORD hList;
	PFNMHIT pfnHit;
	int nLevel;
	UNIT *ptMaker;
	DWORD dwSound;
	DWORD dwLight;

	nClass = (int)ptMissile->dwClassId;
	dwNext = sgtMissileData.sgatMissileFns[nClass].dwNext;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(nClass);
	dwEnd = 3;
	ptOwner = UnitFindReferenced(ptMissile);
	ptNew = NULL;
#line 5531
	D2ASSERTMSG(ptMissile, "ClientKillMissile, no missile!\nPlease tell Ted Bisson.");
#line 5532
	D2ASSERTMSG(ptStats, "ClientKillMissile, no missile stats!\nPlease tell Ted Bisson.");
#line 5533
	D2ASSERTMSG(nClass >= 0 && nClass < 385, "ClientKillMissile, missile class out of range!\nPlease tell Ted Bisson");

	if (ptTarget)
	{
		if (ptStats->NextHit && StatsGetState_yq(ptTarget, 86))
			return NULL;
		if (MissileTestLastCollideUnit_pe7(ptMissile, ptTarget))
			return NULL;
		MissileSetLastCollideUnit_k9j(ptMissile, ptTarget);
		if (!(ptTarget->dwFlags0 & 4))
			return NULL;
		if (ptOwner && !UnitTestSelectEnemy(ptOwner, ptTarget) && !ptStats->CollideFriend)
			return NULL;
	}
	if (ptOwner && ptTarget && (int)ptOwner->eType >= UNIT_PLAYER && (int)ptOwner->eType <= UNIT_MONSTER && (StatsGetState_yq(ptOwner, 69) || StatsGetTotalValue_xbn(ptOwner, 156)))
	{
		dwEndNew = 3;
		ptOwn = (MISSILESTXT *)MissileTblsGetMissile_ga(MissileGetClassId_1x7(ptMissile));
		if (ptOwn->Pierce)
		{
			dwPierce = MissileGetIndexedByte_gf1Raw((DWORD)ptMissile, 1);
			if (dwPierce)
			{
				dwEndNew = 2;
				if (MissileTestLastCollideUnit_pe7(ptMissile, ptTarget))
					dwEndNew = 0;
				MissileSetIndexedByte_7q3(ptMissile, 1, dwPierce - 1);
			}
		}
		dwEnd = dwEndNew;
	}
	if (ptTarget || fExplode || ptStats->AlwaysExplode)
	{
		if (dwEnd & 2)
		{
			if (ptStats->NextHit && ptTarget)
			{
				hList = StatsAllocList_67n(0, 2, ptStats->NextDelay, ptTarget->eType, ptTarget->dwId);
				if (hList)
				{
					StatsSetListState_lxp(hList, 86);
					StatsSetListRemoveCallback_9o7(hList, MissileOnStateEnd);
					StatsUnitLinkList_bw(ptTarget, hList);
					StatsUnitSetActiveStateBit_7p8(ptTarget, 86, 1);
				}
			}
			if (ptTarget && StatsGetState_yq(ptTarget, 20))
				SkillsSorSpawnReturnFire(ptMissile, ptTarget);
			pfnHit = sgtMissileData.sgatMissileFns[nClass].pfnHit;
			if (pfnHit && !pfnHit(ptMissile, ptTarget))
				return NULL;
			if (sgtMissileData.sgatMissileFns[nClass].dwHitSound)
				SoundInstCreateOrReuse(sgtMissileData.sgatMissileFns[nClass].dwHitSound, ptMissile, 0, 0, 0);
			if (dwNext != 65535)
			{
				nLevel = (int)MissileGetLevel_a07(ptMissile);
				ptMaker = ptMissile;
				if (ptMissile->eType != UNIT_PLAYER && ptMissile->eType != UNIT_MONSTER)
					ptMaker = UnitFindReferenced(ptMissile);
				if (!ptMaker)
				{
					ptNew = NULL;
				}
				else
				{
					MISSILE_CLEAR(tCreate);
					tCreate.dwFlags = 32;
					tCreate.hSource = ptMaker;
					tCreate.hSpawnLocation = ptMissile;
					tCreate.nDX = 0;
					tCreate.nDY = 0;
					tCreate.nLevel = nLevel;
					tCreate.dwMissile = dwNext;
					ptNew = MissileSpawnFromArgs(&tCreate);
					if (ptNew)
					{
						ParticleSetPlace(ptNew, ParticleGetAcrossWhole(ptMissile), ParticleGetDownWhole(ptMissile), ParticleGetUpWhole(ptMissile));

						ParticleSetEnded(ptNew);
						ParticleSetResumed(ptNew);
						if (ptNew->dwClassId == 146)
						{
							PathSetFacingSmoothed_3d(ptNew->ptPath, SeedRand_0fv(&ptNew->tSeed, 64));
						}
					}
				}
			}
		}
		if (ptTarget && !ptStats->CollideKill)
			return NULL;
	}
	dwSound = UnitSndFindInstanceInGroup(ptMissile, sgtMissileData.sgatMissileFns[nClass].dwSound);
	if (dwSound)
		SoundInstRemoveUnitMaybeStop(dwSound, ptMissile, 0);
	dwLight = UnitTakeLight_1z(ptMissile);
	if (dwLight)
		DLightMapEndLight((LIGHT *)dwLight);
	if (dwEnd & 1)
	{
		if ((ptMissile->dwFlags0 & 2097152) == 2097152)
			UnitDestroyClientById(ptMissile->dwId, ptMissile->eType);
		else
			UnitDestroyById(ptMissile->dwId, ptMissile->eType);
	}
	return ptNew;
}

static void __fastcall MissileOnStateEnd(UNIT *ptUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit_7p8(ptUnit, dwState, 0);
}

UNIT * __fastcall MissileSpawnFromArgs(CMISSILEARGS *ptCreate)
{
	int nPercent;
	MISSILESTXT *ptStats;
	int nX;
	int nY;
	DWORD dwFlags;
	int nTargetX;
	int nTargetY;
	int nVel;
	DWORD hList;
	int nAtX;
	int nAtY;
	int nDelta;
	UNIT *ptMissile;
	int nRange;
	PATH *hPath;
	DWORD dwDist;
	DWORD nXYVel;
	DWORD dwFrames;
	int nBonus;
	UNIT *ptOwner;
	MISSILESTXT *ptOwn;
	int nChance;
	D2SEED *ptSeed;

	int nMax;
	int nPierce;
	DWORD dwSound;

	nPercent = 100;
	if (!ptCreate->hSource)
		return NULL;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile_ga(ptCreate->dwMissile);
#line 5751
	D2ASSERT(ptStats);
	if (ptCreate->dwFlags & 1)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
#line 5767
		D2ASSERT(ptCreate->hSpawnLocation);
		nX = (int)UnitGetX_ypi(ptCreate->hSpawnLocation);
		nY = (int)UnitGetY_a1(ptCreate->hSpawnLocation);
	}
	if (!DungeonFindRoomGame_pr(UnitGetPathRoom_018(ptCreate->hSource), nX, nY) && !DungeonActFindRoomByPoint_1a(ghAct, nX, nY))
		return NULL;
	dwFlags = ptCreate->dwFlags;
	if (dwFlags & 2)
	{
		nTargetX = ptCreate->nDX + nX;
		nTargetY = ptCreate->nDY + nY;
	}
	else if (dwFlags & 32)
	{
		nTargetX = ptCreate->nDX;
		nTargetY = ptCreate->nDY;
	}
	else
	{
		nTargetX = nX;
		nTargetY = nY;
	}
	nVel = (dwFlags & 4)
		? ((dwFlags & 16) ? ptCreate->nVelocity : ptCreate->nVelocity << 8)
		: (int)((DWORD)ptStats->Vel << 8);
	if (!ptStats->Explosion && ptCreate->hSource && StatsGetState_yq(ptCreate->hSource, 87))
	{
		hList = StatsFindListByState_0j(ptCreate->hSource, 87);
		if (hList)
		{
			nPercent = (int)StatsListGetValueA_ax(hList, 161);
			nVel = nVel * nPercent / 100;
		}
	}
	if (nVel)
	{
		nVel = nVel * 75 / 100;
		if (nVel)
		{
			nAtX = nTargetX;
			nAtY = nTargetY;
			if (ptCreate->hTarget)
			{
				nAtX = (int)UnitGetX_ypi(ptCreate->hTarget);
				nAtY = (int)UnitGetY_a1(ptCreate->hTarget);
			}
			nDelta = nAtX - nX;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
			nDelta = nAtY - nY;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
			if (!ptCreate->hTarget && nTargetX == nX && nTargetY == nY)
				SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
			else if (ptCreate->hTarget && ptCreate->hSource && ptCreate->hTarget != ptCreate->hSource && nAtX == (int)UnitGetX_ypi(ptCreate->hSource) && nAtY == (int)UnitGetY_a1(ptCreate->hSource))
			{
				SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
				ptCreate->hTarget = NULL;
			}
		}
	}
	ptMissile = UnitCreateWithClientId(ptCreate->dwMissile, nX, nY, UNIT_MISSILE, 0);
	if (!ptMissile)
		return NULL;
	UnitInitModeAnim_lpr(ptMissile);
	ptMissile->nAnimLength = (DWORD)ptStats->AnimLen << 8;
	dwFlags = ptCreate->dwFlags;
	if (dwFlags & 32768)
	{
		nRange = ptCreate->nRange;
	}
	else
	{
		nRange = ptCreate->nLevel * ptStats->LevRange + ptStats->Range;
		if ((dwFlags & 8) && ptStats->SubLoop)
			nRange += ((int)ptStats->SubStop - (int)ptStats->SubStart) * ptCreate->nSubLoops;
		if (nPercent && nPercent != 100)
			nRange += nRange * 100 / nPercent;
	}
	if (dwFlags & 512)
	{
		nRange -= ptCreate->nStartFrame;
		ptMissile->nAnimPos = ptCreate->nStartFrame << 8;
	}
	MissileSetRange_5bx(ptMissile, nRange);
	MissileSetRangeLeft_3i(ptMissile, nRange);
	if (ptCreate->dwFlags & 2048)
	{ nRange -= ptCreate->nActivate; MissileSetActivateAt_zw(ptMissile, nRange); }
	else
	{ nRange -= ptStats->Activate; MissileSetActivateAt_zw(ptMissile, nRange); }

	hPath = ptMissile->ptPath;
#line 5872
	D2ASSERT(hPath);
	PathSetVelocity_t8(hPath, 0);
	if (ptCreate->hTarget)
		PathSetTarget_ec(hPath, ptCreate->hTarget);
	else
		PathSetTargetCoord_gx(hPath, nTargetX, nTargetY);
	if (nVel)
	{
		PathSetVelocity_t8(hPath, nVel);
		PathCompute_34d(hPath, ptMissile);
	}
	if (ptStats->InitSteps)
		ptMissile->dwFlags |= 262144;
	MissileSetLastCollideUnit_k9j(ptMissile, ptCreate->hSource);
	PathSetAccel_h6(hPath, ptStats->Accel);
	PathSetMaxVelocity_250(hPath, (DWORD)ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & 8192)
	{
		PathSetFacingImmediate_xt(ptMissile->ptPath, SeedRand_0fv(&ptMissile->tSeed, 64));
	}
	ParticleCreateOnUnit(ptMissile);
	ParticleSetResumed(ptMissile);
	if (ptCreate->dwFlags & 1024)
	{
		dwDist = UnitUtilGetDistance_73(ptMissile, nTargetX, nTargetY);
		if (!dwDist)
			dwDist = 1;
		nXYVel = (DWORD)nVel << 4;
#line 5903
		D2ASSERT(nXYVel);
		dwFrames = (dwDist << 16) / nXYVel;
		MissileSetRangeLeft_3i(ptMissile, dwFrames);
		MissileSetRange_5bx(ptMissile, dwFrames);
	}
	if (ptCreate->dwFlags & 256)
	{
		ParticleSetFall(ptMissile, ptCreate->dwFallHeight, MissileGetRange_l40(ptMissile));
		ParticleUpdate(ptMissile);
		PathSetFacingImmediate_xt(hPath, (BYTE)((BYTE)nTargetX + (BYTE)nTargetY) & 63);
		PathSetFacingFree_279(hPath, 0);
	}
	UnitSetLinkedUnit_o(ptMissile, ptCreate->hSource);
	MissileSetLevel_0uw(ptMissile, ptCreate->nLevel);
	ptMissile->dwFlags0 &= ~8;
	nBonus = 0;
	nPierce = 0;
	ptOwner = ptCreate->hSource;
	if (!ptOwner || ptOwner->eType == UNIT_PLAYER || ptOwner->eType == UNIT_MONSTER)
	{
		ptOwn = (MISSILESTXT *)MissileTblsGetMissile_ga(MissileGetClassId_1x7(ptMissile));
		if (ptOwn->Pierce)
		{
			hList = StatsFindListByState_0j(ptOwner, 69);
			if (hList)
				nBonus = (int)StatsListGetValueA_ax(hList, 166);
			nBonus += (int)StatsGetTotalValue_xbn(ptOwner, 156);
			if (nBonus)
			{ DWORD dwSeedLow;
				DWORD dwSeedHigh;
				nChance = SkillsCalcCurveParamOne_9vn(nBonus, SKILL_PIERCE);
				ptSeed = (D2SEED *)&ptMissile->tSeed;
				UnitFindPathTarget(ptOwner);
				if (SkillsGetAimPosition(ptOwner, &dwSeedLow, &dwSeedHigh))
				{
					SeedSet_zey(ptSeed, dwSeedHigh + dwSeedLow);
					nMax = (int)SkillsGetTypeParamThree_vn9(SKILL_PIERCE);
					while (1)
					{
						if (nPierce >= nMax)
							break;
						if ((int)SeedRand_0fv(ptSeed, 100) >= nChance)
							break;
						nPierce++;
					}
					MissileSetIndexedByte_7q3(ptMissile, 1, nPierce);
				}
			}
		}
	}
	if (sgdwMissileLightSwitch)
	{
		if (ptStats->Light)
		{
			UnitDestroyLight(ptMissile);
			ptMissile->field_84 = (DWORD)DLightMapCreateLight(ptMissile, 1, ptStats->Light, 255, ptStats->Red, ptStats->Green, ptStats->Blue);
		}
		if (ptCreate->dwFlags & 16384)
			UnitDestroyLight(ptMissile);
	}
	else
	{
		UnitDestroyLight(ptMissile);
	}
	if (ptCreate->pfnModify)
		ptCreate->pfnModify(ptMissile, ptCreate->dwModifyArg);
	dwSound = sgtMissileData.sgatMissileFns[ptCreate->dwMissile].dwSound;
	if (dwSound)
	{
		SoundInstCreateOrReuse(dwSound, ptMissile, 0, 0, 0);
		if (ptCreate->hSource)
		{
			dwSound = UnitSndFindInstanceInGroup(ptCreate->hSource, 301);
			if (dwSound)
				SoundInstStopByHandle(dwSound);
		}
	}
	MonUniqueRunModsAtMissile(ptCreate->hSource, ptMissile);
	return ptMissile;
}

UNIT * __fastcall MissileSpawnAtPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel)
{
	CMISSILEARGS tCreate;

	if (!ptUnit)
		return NULL;
	MISSILE_CLEAR(tCreate);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwFlags = 1;
	tCreate.hSource = ptUnit;
	tCreate.nLevel = (int)dwLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}

UNIT * __fastcall MissileSpawnTowardsPosition(UNIT *ptUnit, DWORD dwMissile, int nX, int nY, DWORD dwLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptUnit;
	if (ptUnit && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	{
		if (!ptOwner)
			return NULL;
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.dwFlags = 32;
		tCreate.hSpawnLocation = ptUnit;
		tCreate.nDX = nX;
		tCreate.nDY = nY;
		tCreate.nLevel = (int)dwLevel;
		tCreate.dwMissile = dwMissile;
		return MissileSpawnFromArgs(&tCreate); }
}

UNIT * __fastcall MissileSpawnWithParticles(UNIT *ptUnit, DWORD dwMissile, DWORD dwX, DWORD dwY, DWORD dwLevel, DWORD dwFallHeight)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD dwParticles;

	ptOwner = ptUnit;
	if (ptUnit && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	if (!ptOwner)
		return NULL;
	dwParticles = dwFallHeight ? dwFallHeight : 30;
	MISSILE_CLEAR(tCreate);
	tCreate.hSource = ptOwner;
	tCreate.dwFlags = 1312;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = (int)dwX;
	tCreate.nDY = (int)dwY;
	tCreate.dwFallHeight = dwParticles;
	tCreate.nLevel = (int)dwLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}
