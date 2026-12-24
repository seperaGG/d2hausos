#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Missile.cpp"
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
static BOOL __fastcall MissileOnHitSpawnNextKeepFacing(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateRideOwner(UNIT *ptMissile);
static void __fastcall MissileUpdateSkillRide(UNIT *ptMissile);
static void __fastcall MissileUpdateScatter395(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitAssertStats41(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawnRings408(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawn580And623(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawn622(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawnAround412(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBounce452(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateFirewallSound(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitLargeMonster(UNIT *ptMissile, UNIT *ptTarget);
void __fastcall MissileSpawnBurst(UNIT *ptMissile, int nCount, int nVelocity, DWORD dwMissile);
static void __fastcall MissileUpdateSpawnByFrequency(UNIT *ptMissile);
static void __fastcall MissileUpdateSpawnNextByParam(UNIT *ptMissile);
static void __fastcall MissileUpdateTimedBursts(UNIT *ptMissile);
static void __fastcall MissileUpdateShenkCatapults(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitSpawn604And621(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateSparkStorm(UNIT *ptMissile);
static void __fastcall MissileUpdateCircleAround(UNIT *ptMissile);
void __fastcall MissileSpawnShenkCatapult(UNIT *ptOwner, UNIT *ptMissile, DWORD dwMissile);
void __fastcall MissileSpawnSideSpark(UNIT *ptOwner, UNIT *ptMissile);
static void __fastcall MissileUpdateRateSpawner(UNIT *ptMissile);
void __fastcall MissileSpawnFallingRock(UNIT *ptMissile, int nX, int nY);
static void __fastcall MissileUpdateFollowState(UNIT *ptMissile);
static void __fastcall MissileUpdateQuakeShake(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitEndShake(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateHeightBand(UNIT *ptMissile);
static void __fastcall MissileUpdateSpawnNextBothWays(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitSpawn500(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawnNextSlow(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitSpawnRings440Or433(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateSideWaves(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitBurst423(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitBurstAround(UNIT *ptMissile, UNIT *ptTarget);
static BOOL __fastcall MissileOnHitRing420(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateRainDown(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitSpawn482And483(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateSpawn521(UNIT *ptMissile);
static void __fastcall MissileUpdateEruption(UNIT *ptMissile);
static void __fastcall MissileUpdateSprayAround(UNIT *ptMissile);
static void __fastcall MissileUpdateKindByX(UNIT *ptMissile);
static void __fastcall MissileUpdateRideAndFire(UNIT *ptMissile);
static BOOL __fastcall MissileOnHitDisc591(UNIT *ptMissile, UNIT *ptTarget);
static void __fastcall MissileUpdateWander(UNIT *ptMissile);
static void __fastcall MissileUpdateCircleEveryOther(UNIT *ptMissile);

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

static const int sgaanRateD[5][NUM_RATE_FIELDS] =
{
	{ 420, 64, 0 },
	{ 435, 20, 1 },
	{ 470, 8, 1 },
	{ 270, 5, 1 },
	{ 0, 64, 0 },
};
extern const int scnRateD = 5;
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
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 429, 2413, 33 },
		{ MissileUpdateDefault, NULL, 429, 2413, 33 },
		{ MissileUpdateDefault, NULL, 429, 2413, 33 },
		{ MissileUpdateDefault, NULL, 429, 2413, 33 },
		{ MissileUpdateDefault, NULL, 429, 2413, 33 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2242, 2413, 29 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 2258, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2233, 359, 30 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 317, 0, 65535 },
		{ MissileUpdateDefault, NULL, 449, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 259, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2233, 359, 30 },
		{ MissileUpdateDefault, MissileOnHitExplodingArrow, 2242, 0, 65535 },
		{ MissileUpdateDefault, NULL, 407, 0, 65535 },
		{ MissileUpdatePoisonJav, MissileOnHitPlagueJavelin, 259, 410, 65535 },
		{ MissileUpdateDefault, MissileOnHitOilPotion, 259, 404, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 259, 407, 65535 },
		{ MissileUpdateDefault, MissileOnHitFulminatingPotion, 259, 410, 65535 },
		{ MissileUpdateDefault, MissileOnHitRancidGasPotion, 259, 407, 65535 },
		{ MissileUpdateDefault, MissileOnHitChokingGasPotion, 259, 407, 65535 },
		{ MissileUpdateDefault, MissileOnHitStranglingGasPotion, 259, 407, 65535 },
		{ MissileUpdateDefault, NULL, 259, 407, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 2381, 2384, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2410, 2413, 29 },
		{ MissileUpdateDefault, NULL, 2427, 359, 30 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 2416, 2419, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1953, 0, 75 },
		{ MissileUpdateDefault, NULL, 1953, 0, 75 },
		{ MissileUpdateDefault, NULL, 1953, 0, 75 },
		{ MissileUpdateDefault, NULL, 1953, 0, 75 },
		{ MissileUpdateDefault, NULL, 1953, 0, 75 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1119, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1119, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1119, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1119, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 407, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ NULL, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitImmolationArrow, 2242, 407, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 2258, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 2233, 2430, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 2439, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2427, 2430, 88 },
		{ MissileUpdateDefault, NULL, 2373, 2384, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 2434, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 2424, 2430, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 2434, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateMonBlizCenter, NULL, 2393, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitMonBliz, 2393, 2394, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2478, 2384, 204 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2473, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFrostNova, 2422, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2242, 2413, 29 },
		{ MissileUpdateDefault, NULL, 2233, 359, 30 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 438, 0, 65535 },
		{ MissileUpdateDefault, NULL, 430, 0, 30 },
		{ MissileUpdateDefault, NULL, 426, 2413, 29 },
		{ MissileUpdateDefault, NULL, 423, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 429, 2419, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2242, 2413, 29 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1953, 0, 140 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2595, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 146 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2490, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2490, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdateChillBloodCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlizzardCenter, NULL, 2393, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 2393, 2394, 65535 },
		{ MissileUpdateDefault, MissileOnHitBlizzard, 2393, 2394, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2444, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2444, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2444, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2444, 0, 65535 },
		{ MissileUpdateMonsterLight, MissileOnHitOverlayLightningHit, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDiabLight, 764, 958, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 761, 0, 65535 },
		{ MissileUpdateFingerMageSpider, MissileOnHitFingerMageSpider, 957, 958, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayLightningHit, 0, 0, 65535 },
		{ MissileUpdateDiabWallMaker, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 762, 0, 65535 },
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
		{ MissileUpdateBoneSpear, MissileOnHitBoneSpear, 2449, 2384, 216 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 2452, 2384, 327 },
		{ MissileUpdateDefault, NULL, 2422, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 309, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2242, 2413, 65535 },
		{ MissileUpdateDefault, NULL, 2258, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 2439, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayNova, 2439, 0, 65535 },
		{ MissileUpdateDefault, NULL, 448, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2255, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitLightningFury, 2255, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 438, 0, 65535 },
		{ MissileUpdateDefault, NULL, 430, 0, 65535 },
		{ MissileUpdateDefault, NULL, 429, 2413, 34 },
		{ MissileUpdateDefault, NULL, 423, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2261, 0, 65535 },
		{ MissileUpdateDefault, NULL, 317, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2490, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 2595, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 2434, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 2434, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFistOfHeavensDelay, 2379, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHolyBolt, 2381, 2384, 204 },
		{ MissileUpdateDefault, MissileOnHitWarcry, 2530, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2490, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2490, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitExplosivePotion, 259, 407, 65535 },
		{ MissileUpdateDefault, MissileOnHitPantherPotGreen, 259, 407, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2635, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2635, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2635, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2635, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2635, 0, 65535 },
		{ MissileUpdatePoisonJav, NULL, 2635, 0, 65535 },
		{ MissileUpdateDefault, NULL, 426, 2413, 29 },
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
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateFrozenOrb, MissileOnHitFrozenOrb, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2424, 0, 65535 },
		{ MissileUpdateFrozenOrbNova, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2427, 359, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFreezingArrowExplode, 430, 2430, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 385, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 385, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 385, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1297, 2419, 367 },
		{ MissileUpdateDefault, MissileOnHitFirehead, 429, 2419, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 429, 2413, 65535 },
		{ MissileUpdateDefault, NULL, 430, 2430, 65535 },
		{ MissileUpdateDefault, NULL, 1953, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitFireBall, 429, 2419, 65535 },
		{ MissileUpdateBRDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateBRDeathLightning, NULL, 2255, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDenOfEvilLight, NULL, 0, 0, 65535 },
		{ MissileUpdateCairnStones, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 704, 0, 65535 },
		{ MissileUpdateDefault, NULL, 704, 0, 330 },
		{ MissileUpdateDefault, NULL, 0, 0, 294 },
		{ MissileUpdateDefault, NULL, 0, 0, 295 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 619, 0, 297 },
		{ MissileUpdateDefault, NULL, 620, 0, 298 },
		{ MissileUpdateDefault, NULL, 621, 0, 65535 },
		{ MissileUpdateMephistoDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitMephistoFlyingRocks, 2410, 0, 303 },
		{ MissileUpdateDefault, NULL, 2419, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 305 },
		{ MissileUpdateDefault, NULL, 2413, 0, 65535 },
		{ MissileUpdateMephistoNoDraw, MissileOnHitMephistoNoDraw, 0, 0, 65535 },
		{ MissileUpdateAndyControl, NULL, 0, 0, 65535 },
		{ MissileUpdateMephistoFirewall, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 450, 0, 65535 },
		{ MissileUpdateDefault, NULL, 450, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAndyFallingDebris, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 453, 0, 65535 },
		{ MissileUpdateDefault, NULL, 453, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 453, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 453, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 453, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2595, 0, 65535 },
		{ MissileUpdateStopAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 438, 0, 65535 },
		{ MissileUpdateDefault, NULL, 426, 2419, 65535 },
		{ MissileUpdateDefault, NULL, 430, 2430, 65535 },
		{ MissileUpdateDefault, NULL, 438, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBoneSpirit, MissileOnHitBoneSpirit, 419, 2384, 327 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2577, 0, 65535 },
		{ MissileUpdateTowerChestSpawner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHellMeteorDown, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateHoradricStaff, NULL, 39, 0, 65535 },
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 40, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1953, 0, 342 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRadamentDeath, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitRadamentHandOfGod, 2379, 0, 65535 },
		{ MissileUpdateDefault, NULL, 42, 0, 65535 },
		{ MissileUpdateTaintedSunControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitTaintedSunFlash, 46, 0, 65535 },
		{ MissileUpdateTaintedSunBall, NULL, 49, 0, 65535 },
		{ MissileUpdateQueenDeathCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitQueenDeathGlob, 1673, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1678, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 1678, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitHealingBolt, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 359 },
		{ MissileUpdateDefault, NULL, 0, 0, 360 },
		{ MissileUpdateDefault, NULL, 0, 0, 361 },
		{ MissileUpdateDefault, NULL, 0, 0, 362 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDurielDeathControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDurielDeathRock, 0, 453, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateTowerMist, NULL, 669, 0, 65535 },
		{ MissileUpdateDefault, NULL, 669, 0, 370 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateDiabloAppears, NULL, 0, 0, 65535 },
		{ MissileUpdateHFControl, NULL, 0, 0, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentFirst, 0, 31, 65535 },
		{ MissileUpdateHFFragmentPair, MissileOnHitHFFragmentSecond, 0, 31, 65535 },
		{ MissileUpdateHFFragmentThird, NULL, 0, 31, 65535 },
		{ MissileUpdateHFSpirit, NULL, 36, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateIzualControl, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1210, 0, 381 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2255, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextKeepFacing, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 387 },
		{ MissileUpdateDefault, NULL, 2413, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextKeepFacing, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2323, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRideOwner, NULL, 589, 0, 65535 },
		{ MissileUpdateSkillRide, NULL, 0, 0, 65535 },
		{ MissileUpdateScatter395, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 433, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitAssertStats41, 1187, 2419, 405 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRideOwner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnRings408, 0, 2255, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRideOwner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnAround412, 0, 2419, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextKeepFacing, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 414 },
		{ MissileUpdateDefault, NULL, 0, 2413, 65535 },
		{ MissileUpdateRideOwner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBurstAround, 2424, 2430, 65535 },
		{ MissileUpdateDefault, MissileOnHitIceBreak, 0, 0, 65535 },
		{ MissileUpdateRideOwner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitRing420, 259, 1673, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateRideOwner, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBurst423, 0, 2419, 65535 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1428, 2381, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 430 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateSideWaves, MissileOnHitSpawnRings440Or433, 0, 0, 433 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 435 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 437 },
		{ MissileUpdatePoisonJavCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateSideWaves, MissileOnHitSpawnRings440Or433, 0, 0, 440 },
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
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2400, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateFirewallSound, MissileOnHitLargeMonster, 2331, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitBounce452, 2327, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2328, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2576, 0, 65535 },
		{ MissileUpdateDefault, NULL, 353, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 2576, 0, 65535 },
		{ MissileUpdateFirewallMaker, NULL, 2576, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2326, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2326, 0, 65535 },
		{ MissileUpdateSpawnByFrequency, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 537 },
		{ MissileUpdateDefault, NULL, 0, 0, 538 },
		{ MissileUpdateDefault, NULL, 0, 0, 539 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateSpawnNextByParam, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextSlow, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateSpawnNextByParam, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextSlow, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2350, 2394, 65535 },
		{ MissileUpdateDefault, NULL, 2349, 2394, 65535 },
		{ MissileUpdateRainDown, NULL, 2351, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawn482And483, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 450, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2416, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1890, 1893, 34 },
		{ MissileUpdateDefault, NULL, 1890, 1893, 34 },
		{ MissileUpdateDefault, NULL, 1890, 1893, 34 },
		{ MissileUpdateDefault, NULL, 1890, 1893, 34 },
		{ MissileUpdateDefault, NULL, 1890, 1893, 34 },
		{ MissileUpdateDefault, NULL, 2326, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2326, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2400, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextKeepFacing, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 387 },
		{ MissileUpdateTimedBursts, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawn500, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateKillAtAnimEnd, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 725, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawnNextKeepFacing, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2278, 2277, 65535 },
		{ MissileUpdateDefault, NULL, 2347, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateSpawnNextBothWays, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 259, 0, 65535 },
		{ MissileUpdateSpawn521, NULL, 0, 0, 522 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 2433, 65535 },
		{ MissileUpdateDefault, NULL, 0, 2433, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 2434, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 0, 0, 65535 },
		{ MissileUpdateEruption, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2424, 0, 530 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 27, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateTimedBursts, NULL, 0, 0, 65535 },
		{ MissileUpdateSprayAround, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 29, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateKindByX, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdatePoisonJavCloud, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitDisc591, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRideAndFire, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 472, 0, 65535 },
		{ MissileUpdateDefault, NULL, 476, 0, 34 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 362, 0, 65535 },
		{ MissileUpdateDefault, NULL, 359, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateMeteorCenter, MissileOnHitMeteorCenter, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateBlaze, NULL, 0, 0, 65535 },
		{ MissileUpdateChainLightning, MissileOnHitChainLightning, 2434, 0, 65535 },
		{ MissileUpdateWander, NULL, 2424, 2430, 65535 },
		{ MissileUpdateHeightBand, NULL, 0, 0, 65535 },
		{ MissileUpdateHeightBand, NULL, 0, 0, 65535 },
		{ MissileUpdateHeightBand, NULL, 0, 0, 65535 },
		{ MissileUpdateHeightBand, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateCurseCenter, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawn580And623, 450, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2340, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateCircleEveryOther, NULL, 2335, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 588 },
		{ MissileUpdateDefault, MissileOnHitSpawn622, 0, 0, 65535 },
		{ MissileUpdateSpawnNextBothWays, NULL, 461, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 1187, 2413, 34 },
		{ MissileUpdateDefault, NULL, 1187, 2413, 34 },
		{ MissileUpdateDefault, NULL, 1187, 2413, 34 },
		{ MissileUpdateDefault, NULL, 1187, 2413, 34 },
		{ MissileUpdateDefault, NULL, 1187, 2413, 34 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateShenkCatapults, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitSpawn604And621, 41, 0, 65535 },
		{ MissileUpdateDefault, NULL, 41, 0, 605 },
		{ MissileUpdateDefault, NULL, 41, 0, 65535 },
		{ MissileUpdateSparkStorm, NULL, 0, 0, 65535 },
		{ MissileUpdateCircleAround, NULL, 0, 0, 65535 },
		{ MissileUpdateCircleAround, NULL, 0, 0, 65535 },
		{ MissileUpdateCircleAround, NULL, 0, 0, 65535 },
		{ MissileUpdateCircleAround, NULL, 0, 0, 65535 },
		{ MissileUpdateCircleAround, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 478, 0, 65535 },
		{ MissileUpdateDefault, NULL, 479, 0, 65535 },
		{ MissileUpdateDefault, NULL, 28, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2433, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateRateSpawner, NULL, 0, 0, 65535 },
		{ MissileUpdateFollowState, NULL, 36, 0, 65535 },
		{ MissileUpdateFollowState, NULL, 36, 0, 65535 },
		{ MissileUpdateFollowState, NULL, 36, 0, 65535 },
		{ MissileUpdateFollowState, NULL, 36, 0, 65535 },
		{ MissileUpdateFollowState, NULL, 36, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 464, 0, 65535 },
		{ MissileUpdateDefault, NULL, 465, 0, 65535 },
		{ MissileUpdateDefault, NULL, 466, 0, 65535 },
		{ MissileUpdateDefault, NULL, 0, 0, 638 },
		{ MissileUpdateDefault, NULL, 0, 0, 638 },
		{ MissileUpdateDefault, NULL, 0, 0, 638 },
		{ MissileUpdateDefault, NULL, 0, 0, 65535 },
		{ MissileUpdateQuakeShake, MissileOnHitEndShake, 0, 0, 65535 },
		{ MissileUpdateDefault, NULL, 2373, 2384, 65535 },
		{ MissileUpdateChainLightning, NULL, 2434, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 0, 0, 65535 },
		{ MissileUpdateDefault, MissileOnHitOverlayChargedBolt, 2439, 0, 65535 },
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
	if (dwType == UNIT_MONSTER && !StatsUnitGetAlignment(ptUnit))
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
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptUnit->dwClassId);
	return ptStats->CanDestroy != 0;
}

void __fastcall MissileCreateUnitData(UNIT *ptUnit, DWORD hRoom, int nX, int nY, DWORD dwClass)
{
	MISSILESTXT *ptStats;
	PATH *hPath;
	DWORD dwFlags;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwClass);
#line 120
	D2ASSERT(ptStats);
	MissileCreateMissileData(ptUnit);
	UnitSetMode(ptUnit, ptStats->CollideType);
	PathCreate(0, hRoom, nX, nY, ptUnit, 1);
	hPath = ptUnit->ptPath;
	if (ptStats->Collision)
		PathSetCollisionMask(hPath, 64);
	else
		PathSetCollisionMask(hPath, 0);
	PathSetCollisionTestMask(hPath, sgtMissileData.sgatCollide[ptStats->CollideType].dwMask);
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
	MisStreamFree(ptUnit);
	MissileFreeMissileData(ptUnit);
	ParticleDestroyOnUnit(ptUnit);
	GfxDestroyUnitInfo(ptUnit);
	if (ghAct)
	{
		PathClearIfExists(ptUnit);
		UnitRoomRemoveUnit(ptUnit);
	}
	PathFreePool(0, ptUnit->ptPath);
}

void __fastcall MissileSpawnAroundUnit(UNIT *ptUnit, int nRadius, DWORD dwMissile, DWORD dwOneIn)
{
	int nX;
	int nY;

	nX = (int)D2CommonUnitGetX(ptUnit);
	nY = (int)D2CommonUnitGetY(ptUnit);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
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
			if (dwOneIn && SeedRand(&ptUnit->tSeed, dwOneIn))
				continue;
			tCreate.nX = nDX + nX;
			tCreate.nY = nDY + nY;
			if (ptStats->RandStart)
				tCreate.nStartFrame = (int)SeedRand(&ptUnit->tSeed, ptStats->RandStart);
			dwRoom = UnitGetPathRoom(ptUnit);
			if (D2CommonDungeonFindRoomGame(dwRoom, tCreate.nX, tCreate.nY))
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_EXPLODINGARROW);
#line 352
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
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_FREEZINGARROW);
#line 373
	D2ASSERT(ptStats);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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
	nSet = (int)SeedRand(&ptMissile->tSeed, 3);
	nTurn = (int)SeedRand(&ptMissile->tSeed, 8);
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
						PathTurnToSquare(ptNew->ptPath, anX[nDir] + nX, anY[nDir] + nY, 0);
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
	dwMissile = 644;
	switch (MissileGetClassId(ptMissile))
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
	case 417:
		dwMissile = 345;
		break;
	}
	nY = (int)D2CommonUnitGetY(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = 1;
		tCreate.dwMissile = dwMissile;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			PATH *ptSrcPath = ptMissile->ptPath;
			PATH *ptDstPath = ptNew->ptPath;

			PathSetFacingImmediate(ptDstPath, PathGetFacingRaw((DWORD)ptSrcPath));
			UnitSetMissileAnimRate(ptNew, 128);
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
	dwSkill = ptMissile->dwClassId != 133 ? (ptMissile->dwClassId != 564 ? 56 : 280) : 171;
	nLevel = (int)MissileGetLevel(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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
	tCreate.nRange = SkillsCalcParamThreeByLevel(dwSkill, nLevel);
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

	dwMissile = SeedRand(&ptMissile->tSeed, 3) + 163;
	nLevel = (int)MissileGetLevel(ptMissile);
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

	dwMissile = SeedRand(&ptMissile->tSeed, 3) + 111;
	nLevel = (int)MissileGetLevel(ptMissile);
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
		for (i = 0; i < (int)(sizeof(tFound) / sizeof(DWORD)); i++)
			((DWORD *)&tFound)[i] = 0;
		ptOwnerAgain = UnitFindReferenced(ptMissile);
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
			((DWORD *)&tQuery)[i] = 0;
		tQuery.dwFlags = 8835;
		tQuery.hExcluded = ptOwnerAgain;
		tQuery.nX = nX;
		tQuery.nY = nY;
		tQuery.nDistance = (int)SkillsGetTypeParamThree(SKILL_LIGHTNING_FURY);
		tQuery.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
		D2CommonFieldTblsSetPair(tQuery.pFieldPair, nX, nY);
		dwRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptMissile), nX, nY);
		if (dwRoom)
		{
			UnitFindsInit(0, &tFound, dwRoom, nX, nY, SkillsGetTypeParamThree(SKILL_LIGHTNING_FURY), 0, &tQuery);
			tFound.dwFlags = 8835;
			UnitFindsFindUnits(&tFound);
			D2CommonFieldTblsFreePair(tQuery.pFieldPair);
		}
		nLevel = (int)MissileGetLevel(ptMissile);
		nMade = 0;
		nMax = SkillsCalcParamOneByLevel(SKILL_LIGHTNING_FURY, nLevel);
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
			tCreate.nDX = (int)D2CommonUnitGetX(ptUnit);
			tCreate.nDY = (int)D2CommonUnitGetY(ptUnit);
			MissileSpawnFromArgs(&tCreate);
			nMade++; }
		UnitFindsFreeArray(&tFound);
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
	nCount = (int)MissileGetScratchFirst(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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
	case 568:
		dwSkill = 280;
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
	tFind.nRange = (int)SkillsGetTypeParamOne(dwSkill);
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
	tCreate.nDX = (int)D2CommonUnitGetX(ptTarget);
	tCreate.nDY = (int)D2CommonUnitGetY(ptTarget);
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		MissileSetScratchFirst(ptNew, nCount - 1);
		MissileSetLastCollideUnit(ptNew, ptHit);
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
	eType = MissileGetScratchFirst(ptMissile);
	ptFrom = UnitGetFromId(MissileGetScratchSecond(ptMissile), eType);
	if (!ptFrom)
		return FALSE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return FALSE;
	nX = (int)D2CommonUnitGetX(ptFrom);
	nY = (int)D2CommonUnitGetY(ptFrom);
	for (i = 0; i < (int)(sizeof(tQuery) / sizeof(DWORD)); i++)
		((DWORD *)&tQuery)[i] = 0;
	tQuery.dwFlags = 9859;
	tQuery.hExcluded = ptOwner;
	tQuery.nX = nX;
	tQuery.nY = nY;
	tQuery.nDistance = 20;
	tQuery.pFieldPair = (void *)D2CommonFieldTblsAllocPair();
	D2CommonFieldTblsSetPair(tQuery.pFieldPair, nX, nY);
	dwRoom = (DWORD)D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptMissile), nX, nY);
	if (!dwRoom)
		return FALSE;
	UnitFindsInit(0, &tFound, dwRoom, nX, nY, 20, 0, &tQuery);
	tFound.dwFlags = 9859;
	UnitFindsFindUnits(&tFound);
	nLevel = (int)MissileGetLevel(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptFrom;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = 234;
	nMax = SkillsCalcParamOneByLevel(SKILL_FIST_OF_THE_HEAVENS, nLevel);
	for (i = 0; i < tFound.nNumUnits && nMax > 0; i++)
	{
		if (UnitTestSelectEnemy(ptOwner, tFound.phUnitsArray[i]))
		{
			tCreate.nDX = (int)D2CommonUnitGetX(tFound.phUnitsArray[i]);
			tCreate.nDY = (int)D2CommonUnitGetY(tFound.phUnitsArray[i]);
			if (tCreate.nDX != nX || tCreate.nDY != nY)
				MissileSpawnFromArgs(&tCreate);
		}
	}
	UnitFindsFreeArray(&tFound);
	D2CommonFieldTblsFreePair(tQuery.pFieldPair);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREBALL);
#line 797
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
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREHEAD);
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
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
	int anX[16] = { 0, 1, 2, 2, 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1 };
	int anY[16] = { 2, 2, 2, 1, 0, -1, -2, -2, -2, -2, -2, -1, 0, 1, 2, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)MissileGetLevel(ptUnit);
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

	dwMissile = SeedRand(&ptMissile->tSeed, 3) + 52;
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
	int anX[8] = { 0, 2, 2, 2, 0, -2, -2, -2 };
	int anY[8] = { 2, 2, 0, -2, -2, -2, 0, 2 };
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 31;
	tCreate.hSource = UnitFindReferenced(ptUnit);
	tCreate.hSpawnLocation = ptUnit;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = (int)D2CommonUnitGetX(ptUnit);
	tCreate.nY = (int)D2CommonUnitGetY(ptUnit);
	tCreate.nVelocity = ptStats->Param1 << 7;
	tCreate.nLevel = (int)MissileGetLevel(ptUnit);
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
	nLevel = (int)MissileGetLevel(ptMissile);
	if (!ptOwner)
		return TRUE;
	dwMissile = ptMissile->dwClassId + 1;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = ptOwner;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = nLevel;
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	switch (dwMissile)
	{
	case 250:
	case 253:
	case 256:
		tCreate.dwFlags |= 32768;
		tCreate.nRange = SkillsCalcParamThreeByLevel(SKILL_GRIM_WARD, nLevel);
		break;
	}
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		PathSetFacingImmediate(ptNew->ptPath, PathGetFacingRaw((DWORD)ptMissile->ptPath));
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
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.dwMissile = 261;
		nDirection = (int)MissileGetScratchFirst(ptMissile);
#line 1070
		D2ASSERT(nDirection < nDirections);
#line 1071
		D2ASSERT(nDirection >= 0);
		tCreate.nDX = anA[nDirection];
		tCreate.nDY = anB[nDirection];
		MissileSpawnFromArgs(&tCreate);
		MissileSetScratchFirst(ptMissile, (nDirection + 19) % 64);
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

	nCount = (int)MissileCalcRangeUsed(ptMissile);
	if (nCount < 6 && nCount % 2 == 0)
	{
		hPath = ptMissile->ptPath;
		nA = (int)MissileGetScratchFirst(ptMissile);
		nB = (int)MissileGetScratchSecond(ptMissile);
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
		nY = (int)D2CommonUnitGetY(ptMissile) + nB;

		PathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nA), nY);
		PathCompute(hPath, ptMissile);
		MissileSetScratchFirst(ptMissile, nA);
		MissileSetScratchSecond(ptMissile, nB);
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
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.dwMissile = 262;
	for (i = 0; i < 64; i += 4)
	{
		tCreate.nDX = anA[i];
		tCreate.nDY = anB[i];
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			MissileSetScratchFirst(ptNew, anA[i]);
			MissileSetScratchSecond(ptNew, anB[i]);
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
			ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptTarget->dwClassId);
			if (ptMonStats->bLUndead || ptMonStats->bHUndead)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = (int)MissileGetLevel(ptMissile);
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
	MissileSpawnFireOnDisc(ptMissile, (int)SkillsGetTypeParamOne(SKILL_IMMOLATION_ARROW), 0);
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

	dwPair = (DWORD)D2CommonFieldTblsAllocPair();
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	nRadiusSq = nRadius * nRadius;
	D2CommonFieldTblsSetPair(dwPair, nX, nY);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nRange)
		tCreate.dwFlags |= 32768;
	dwRoom = UnitGetPathRoom(ptMissile);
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
			while (FieldTblsStep(dwPair, &nPosX, &nPosY))
			{
				if (CollisnTestPoint(dwRoom, nPosX, nPosY, 4) == 4)
				{
					fMasked = TRUE;
					break;
				}
			}
			if (fMasked)
				continue;
			dwRoom = (DWORD)D2CommonDungeonFindRoomGame(dwRoom, nA + nX, nAtY);
			if (!dwRoom)
				continue;
			if (DungeonRoomIsTown(dwRoom))
				continue;
			if (nRange)
				tCreate.nRange = (int)SeedRand(ptSeed, 25) + nRange - 12;
			switch (SeedRand(ptSeed, 3))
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
			if (SeedRand(ptSeed, 4))
				MissileSpawnFromArgs(&tCreate);
		}
	}
	D2CommonFieldTblsFreePair(dwPair);
}

static void __fastcall MissileUpdateKillAtAnimEnd(UNIT *ptMissile)
{
	if (UnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		UnitDestroyLight(ptMissile);
		return;
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateStopAtAnimEnd(UNIT *ptMissile)
{
	int nOff;

	if (UnitTestAnimComplete(ptMissile))
	{
		UnitSetDead(ptMissile);
		PathSetVelocity(ptMissile->ptPath, 0);
	}
	nOff = (int)UnitGetScreenX(ptMissile);
	nOff -= ScrollGetOffsetX();
	if (nOff < 0 || nOff > gnViewWidth)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	nOff = (int)UnitGetScreenY(ptMissile);
	nOff -= ScrollGetOffsetY();
	if (nOff < 0 || nOff > gnVisibleHeight + 64)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	MissileSetRangeLeft(ptMissile, 128);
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
		dwRoom = UnitGetPathRoom(ptMissile);
		if (!(dwRoom && DungeonRoomIsTown(dwRoom)) && (ptTarget || !(MissileGetScratchFirst(ptMissile) & 4)))
		{
			dwBits = MissileGetScratchFirst(ptMissile);
			if (dwBits & 1)
			{
				if (ptTarget && ptTarget != (UNIT *)PathGetTarget(hPath))
					return FALSE;
			}
			else if (dwBits & 2)
			{
				if ((int)MissileGetRangeLeft(ptMissile) <= 0)
				{
				if (!(MissileGetScratchFirst(ptMissile) & 4))
				{
					ptOwner = UnitFindReferenced(ptMissile);
					if (ptOwner)
					{
						switch (ptMissile->dwClassId)
						{
						case 86:
							nReach = (int)SkillsGetTypeParamOne(22);
							break;
						case 193:
							nReach = (int)SkillsGetTypeParamOne(93);
							break;
						case 329:
							nReach = (int)SkillsGetTypeParamOne(211);
							break;
						default:
							return TRUE;
						}
							for (i = 0; i < (int)(sizeof(tFind) / sizeof(DWORD)); i++)
								((DWORD *)&tFind)[i] = 0;
							tFind.dwFlags = 3;
							tFind.hUnit = ptOwner;
							tFind.dwUnitId = 0xFFFFFFFF;
							tFind.nX = (int)D2CommonUnitGetX(ptMissile);
							tFind.nY = (int)D2CommonUnitGetY(ptMissile);
							tFind.nRange = nReach;
							ptNext = SkillsFindNextTarget(&tFind);
							ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
							hPath = ptMissile->ptPath;
							if (!(ptNext && UnitIsDead(ptNext)))
						{
								nRange = ((int)MissileGetLevel(ptMissile) - 1) * ptStats->LevRange + ptStats->Range;
								MissileSetRange(ptMissile, nRange);
								MissileSetRangeLeft(ptMissile, nRange);
								if (ptNext)
								{
									PathSetTarget(hPath, ptNext);
									MissileSetScratchFirst(ptMissile, 5);
									nDist = (int)UnitGetProximityMetric(ptMissile, ptNext);
								}
								else
								{
									dwWay = MissileGetScratchSecond(ptMissile);
									nX = (int)D2CommonUnitGetX(ptMissile) + (short)dwWay;
									nY = (int)D2CommonUnitGetY(ptMissile) + (short)(dwWay >> 16);
									PathSetTargetCoord(hPath, nX, nY);
									MissileSetScratchFirst(ptMissile, 6);
									nDist = UnitUtilGetDistance(ptMissile, nX, nY);
								}
								if (nDist < 25)
									PathCompute(hPath, ptMissile);
						}
						return FALSE;
					}
				}
				}
				else
				{
					if (MissileGetScratchFirst(ptMissile) & 4)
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
	if (!ptOwner || UnitIsDead(ptOwner) || DungeonRoomIsTown(UnitGetPathRoom(ptMissile)))
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (MissileGetScratchFirst(ptMissile) & 1)
	{
		UnitModeRemoveStaleTarget(ptMissile);
		hPath = ptMissile->ptPath;
		ptTarget = (UNIT *)PathGetTarget(hPath);
		if (ptTarget && !UnitIsDead(ptTarget) && UnitTestSelectEnemy(ptOwner, ptTarget) && (int)MissileGetRangeLeft(ptMissile) % 5 == 0)
		{
			nDist = (int)UnitGetProximityMetric(ptMissile, ptTarget);
			if (nDist > 3 && nDist < 25)
				PathCompute(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdatePoisonJav(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	int nLevel;

	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8205;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.hSpawnLocation = ptMissile;
		tCreate.dwMissile = 39;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		nLevel = (int)MissileGetLevel(ptMissile);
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

	if (dwOneIn && SeedRand(&ptMissile->tSeed, dwOneIn) && MissileGetRangeLeft(ptMissile))
		return;
	ptOwner = UnitFindReferenced(ptMissile); MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.dwMissile = dwMissile;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nCount <= 0)
		return;
	dwBound = (DWORD)(nSpread + nSpread);
	i = nCount;
	do
	{
		nDX = (int)(dwBound ? SeedRand(ptSeed, dwBound) : 0) - nSpread;
		nDY = (int)(dwBound ? SeedRand(ptSeed, dwBound) : 0) - nSpread;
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
	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		switch (ptMissile->dwClassId)
		{
		default:
			switch (SeedRand(&ptMissile->tSeed, 3))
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
			break;
		case 458:
			tCreate.dwMissile = 457;
			break;
		case 452:
			tCreate.dwMissile = 455;
			break;
		case 130:
			tCreate.dwMissile = tCreate.hSource->dwClassId != 45 ? 131 : 331;
			break;
		}
		if (SeedRand(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			dwA = UnitGetXFixed(ptMissile);
			dwB = UnitGetYFixed(ptMissile);
			hPath = ptNew->ptPath;
			PathSetRawX(hPath, dwA);
			PathSetRawY(hPath, dwB);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)MissileCalcRangeUsed(ptMissile) >= (int)ptStats->InitSteps && StepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
	hPathFrom = ptFrom->ptPath;
	ParticleSetPlace(ptMissile, 0, 0, (int)SeedRand(&ptFrom->tSeed, 16) - 8);
	hPath = ptMissile->ptPath;
	PathSetFacingImmediate(hPath, PathGetFacingRaw((DWORD)hPathFrom));
	PathSetFacingFree(hPath, 0);
	DWORD dwLen = ptStats->AnimLen;
	ptMissile->nAnimPos = (dwLen ? SeedRand(&ptMissile->tSeed, dwLen) : 0) << 8;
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	hPath = ptMissile->ptPath;
	if ((int)MissileCalcRangeUsed(ptMissile) >= (int)ptStats->InitSteps && StepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.dwMissile = 248;
		tCreate.nSubLoops = 3;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			hPathNew = ptNew->ptPath;
			PathSetFacingImmediate(hPathNew, PathGetFacingRaw((DWORD)ptMissile->ptPath));
			dwA = UnitGetXFixed(ptMissile);
			dwB = UnitGetYFixed(ptMissile);
			PathSetRawX(hPathNew, dwA);
			PathSetRawY(hPathNew, dwB);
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
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	dwMissile = 99;
	if (ptOwner && MonsterUnitGetTypeLocalIndex(ptOwner) == 238)
		dwMissile = 258;
	if (StepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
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
	nWait = (int)MissileGetScratchFirst(ptMissile);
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
			tCreate.nDX = 20 - (int)SeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				MissileSetScratchFirst(ptNew, tCreate.nDX);
				MissileSetScratchSecond(ptNew, tCreate.nDY);
			}
			nSteps = (int)MissileCalcRangeUsed(ptMissile);
			if (nSteps < 125)
				nWait = 25;
			else if (nSteps < 175)
				nWait = 10;
			else
				nWait = nSteps < 300 ? 3 : 15;
		}
		MissileSetScratchFirst(ptMissile, nWait - 1);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBRDeathLightning(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	UNIT *ptOwner;
	UNIT *ptNew;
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
	if (StepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 286;
		tCreate.pfnModify = MissileCreateTrailParticle;
		tCreate.dwModifyArg = (DWORD)ptMissile;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			ParticleSetPlace(ptNew, 0, 0, ParticleGetUpWhole(ptMissile));
	}
	if ((int)MissileCalcRangeUsed(ptMissile) % 3 == 0)
	{
		nA = (int)MissileGetScratchFirst(ptMissile);
		nB = (int)MissileGetScratchSecond(ptMissile);
		if (SeedRand(&ptMissile->tSeed, 2))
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
		nY = (int)D2CommonUnitGetY(ptMissile) + nNewB;

		PathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nNewA), nY);
		PathCompute(hPath, ptMissile);
		MissileSetScratchFirst(ptMissile, nNewA);
		MissileSetScratchSecond(ptMissile, nNewB);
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
	nWait = (int)MissileGetScratchFirst(ptMissile);
	nCount = (int)MissileGetScratchSecond(ptMissile);
	if (ptOwner)
	{
		if (!nWait)
		{
			MissileSpawnToDrawnPlace(ptOwner, ptMissile, MISSILE_MEPHISTOFIREWALLMAKER);
			nWait = 16;
		}
		nWait--;
		MissileSetScratchFirst(ptMissile, nWait);
		if (!nCount)
		{
			MISSILE_CLEAR(tCreate);
			ptSeed = (D2SEED *)&ptMissile->tSeed;
			tCreate.dwFlags = 258;
			tCreate.dwMissile = 302;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)SeedRand(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)SeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand(ptSeed, 19) + 1;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				MissileSetScratchFirst(ptNew, SeedRand(ptSeed, 5));
			nCount = 4;
		}
		nCount--;
		MissileSetScratchSecond(ptMissile, nCount);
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
	tCreate.nDX = 20 - (int)SeedRand(ptSeed, 40);
	tCreate.nDY = 20 - (int)SeedRand(ptSeed, 40);
	if (!tCreate.nDX && !tCreate.nDY)
		tCreate.nDX = (int)SeedRand(ptSeed, 19) + 1;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		MissileSetScratchFirst(ptNew, tCreate.nDX);
		MissileSetScratchSecond(ptNew, tCreate.nDY);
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
	if (StepTestSquareCrossed(hPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 301;
		MissileSpawnFromArgs(&tCreate);
	}
	if ((int)MissileCalcRangeUsed(ptMissile) % 4 == 0)
	{
		nA = (int)MissileGetScratchFirst(ptMissile);
		nB = (int)MissileGetScratchSecond(ptMissile);
		switch (SeedRand(&ptMissile->tSeed, 4))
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
		nY = (int)D2CommonUnitGetY(ptMissile) + nNewB;

		PathSetTargetCoord(hPath, ((int)D2CommonUnitGetX(ptMissile) + nNewA), nY);
		PathCompute(hPath, ptMissile);
		MissileSetScratchFirst(ptMissile, nNewA);
		MissileSetScratchSecond(ptMissile, nNewB);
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

	if (MissileCalcRangeUsed(ptMissile) == 15)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)D2CommonUnitGetX(ptOwner);
			nY = (int)D2CommonUnitGetY(ptOwner);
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
	nSteps = (int)MissileCalcRangeUsed(ptMissile);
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
				nRange = ((MISSILESTXT *)MissileTblsGetMissile(MISSILE_ANDYCONTROL0))->Range;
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
					nA = nSpread / 2 - (int)(nSpread ? SeedRand(ptSeed, nSpread) : 0);
					nB = (int)(nSpread ? SeedRand(ptSeed, nSpread) : 0);
					dwThird = SeedRand(ptSeed, 6);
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
						nDX = nReach / 2 - (int)SeedRand(ptSeed, nReach);
						nDY = nReach / 2 - (int)(nReach ? SeedRand(ptSeed, nReach) : 0);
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
					tCreate.nX = (int)D2CommonUnitGetX(ptMissile) + nDX;
					tCreate.nY = (int)D2CommonUnitGetY(ptMissile) + nDY;
					MissileSpawnFromArgs(&tCreate);
				}
			}
			if (nSteps == 315)
				SoundInstCreateOrReuse(451, ptOwner, 0, 0, 0);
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
	dwDraw = SeedRand(&ptFrom->tSeed, 3);
	MISSILE_CLEAR(tCreate);
	tCreate.dwMissile = dwDraw + 312;
	tCreate.dwFlags = 1;
	tCreate.nLevel = 1;
	tCreate.hSource = ptOwner;
	nSpreadSq = nSpread * nSpread;
	for (i = 0; i < 4 && !ptNew; i++)
	{
		nX = nSpread / 2 - (int)(nSpread ? SeedRand(&ptFrom->tSeed, nSpread) : 0);
		nY = nSpread / 2 - (int)(nSpread ? SeedRand(&ptFrom->tSeed, nSpread) : 0);
		if (nY * nY + nX * nX >= nSpreadSq)
			continue;
		nX += (int)D2CommonUnitGetX(ptFrom);
		nY += (int)D2CommonUnitGetY(ptFrom);
		dwRoom = UnitGetPathRoom(ptFrom);
		if (!dwRoom)
			continue;
		dwRoom = (DWORD)D2CommonDungeonFindRoomGame(dwRoom, nX, nY);
		if (!dwRoom)
			continue;
		if (CollisnTestPatternAnyRaw(dwRoom, nX, nY, 0, 1))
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
		dwDraw = SeedRand(&ptMissile->tSeed, 5);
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
	nCount = (int)MissileGetScratchFirst(ptMissile);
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
			tCreate.nLevel = (int)SeedRand(ptSeed, 5) + 1;
			tCreate.nDX = 20 - (int)SeedRand(ptSeed, 40);
			tCreate.nDY = 20 - (int)SeedRand(ptSeed, 40);
			if (!tCreate.nDX && !tCreate.nDY)
				tCreate.nDX = (int)SeedRand(ptSeed, 19) + 1;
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

	dwMissile = SeedRand(&ptMissile->tSeed, 4) + 159;

	ptNew = MissileSpawnNearOnFrames(ptMissile, ((int)SkillsGetTypeParamOne(SKILL_BLIZZARD)), ((int)SkillsGetTypeParamThree(SKILL_BLIZZARD)), dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		MissileSetRange(ptNew, 24);
		MissileSetRangeLeft(ptNew, 24);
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

#line 307
	D2ASSERT(nFrequency);
	if (!((int)MissileGetRangeLeft(ptMissile) % nFrequency)) {
		ptOwner = UnitFindReferenced(ptMissile);
		if (!ptOwner)
			return NULL;
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)D2CommonUnitGetX(ptMissile);
		nDX += (int)MissileGetRangeLeft(ptMissile);
		SeedSet(ptSeed, nDX);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8195;
		tCreate.hSource = ptOwner;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		nSpread--;
		dwBound = (DWORD)(nSpread + nSpread);
		tCreate.dwMissile = dwMissile;
		nDX = nSpread - (int)(dwBound ? SeedRand(ptSeed, dwBound) : 0);
		nDY = (int)(dwBound ? SeedRand(&ptMissile->tSeed, dwBound) : 0);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile) + nDX;
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile) + (nSpread - nDY);
		dwRoom = UnitGetPathRoom(ptMissile);
		if (!dwRoom)
			return NULL;
		if (CollisnTestPoint(dwRoom, tCreate.nX, tCreate.nY, 4))
			return NULL;
		return MissileSpawnFromArgs(&tCreate); }
	return NULL;
}

static void __fastcall MissileUpdateMonBlizCenter(UNIT *ptMissile)
{
	UNIT *ptNew;
	DWORD dwMissile;
	int nLevel;

	dwMissile = SeedRand(&ptMissile->tSeed, 4) + 107;
	nLevel = (int)MissileGetLevel(ptMissile);
	ptNew = MissileSpawnNearOnFrames(ptMissile, nLevel + 5, nLevel, dwMissile);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 120);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-5, 1);
		MissileSetRange(ptNew, 24);
		MissileSetRangeLeft(ptNew, 24);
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
	nLevel = (int)MissileGetLevel(ptMissile) - 1;
	if (dwLight)
		nRadius = DLightMapGetRadius((LIGHT *)dwLight);
	else
		nRadius = 0;
	nLeft = (int)MissileGetRangeLeft(ptMissile);
	switch (ptMissile->dwClassId)
	{
	case 133:
		dwSkill = 171;
		dwMissile = 132;
		break;
	case 564:
		dwSkill = 280;
		dwMissile = 563;
		break;
	default:
		dwSkill = 56;
		dwMissile = 100;
		break;
	}
	if (dwSkill == 280)
		nMax = (int)SkillsGetTypeParamTwo(dwSkill);
	else
		nMax = SkillsCalcParamOneByLevel(dwSkill, nLevel);
	if (nMax > 60)
		nMax = 60;
	else if (!nMax)
		nMax = 1;
	if (nLeft % (60 / nMax) == 0 && nRadius < nMax && dwLight)
		DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius + 1);
	if (nLeft == 59)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.dwMissile = dwMissile;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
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
		SoundInstCreateOrReuse(2438, ptMissile, 0, 0, 0);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateBlaze(UNIT *ptMissile)
{
	MISSILESTXT *ptStats;
	int nFrame;
	int nStart;
	int nSpan;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
	nFrame = ptMissile->nAnimPos >> 8;
	if (nFrame == (int)ptStats->SubStart - 1)   /* FIT: the cast, as in the two compares below; one operator less turns two stack slots in MissileUpdateFingerMageSpider */
	{
		nStart = ptStats->SubStart;
		nSpan = (int)ptStats->SubStop - nStart;
		ptMissile->nAnimPos = ((nSpan ? SeedRand(&ptMissile->tSeed, nSpan) : 0) + nFrame) << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)MissileGetRangeLeft(ptMissile) == (int)ptStats->SubStart)
	{
		nFrame = ptStats->SubStart - 3;
		if (nFrame < 0)
		{
#line 2827
			D2WARN(nFrame >= 0);
			nFrame = 0;
		}
		ptMissile->nAnimPos = nFrame << 8;
		MissileUpdateDefault(ptMissile);
		return;
	}
	if ((int)MissileGetRangeLeft(ptMissile) < (int)ptStats->SubStart)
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

	dwMissile = MissileGetSpawnClass(ptMissile);
	nRadius = (int)MissileGetSpawnRadius(ptMissile);
	if (ptMissile->dwClassId == 576)
		dwMissile = 551;
	if ((int)MissileCalcRangeUsed(ptMissile) < 10)
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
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
		bDirection = PathGetFacing(ptUnit->ptPath);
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
				PathSetFacingSmoothed(ptNew->ptPath, bDirection);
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
	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		hSkill = SkillsFindByKey(ptOwner, 197);
#line 2924
		D2ASSERT(hSkill);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		if (SeedRand(&ptMissile->tSeed, 4))
			tCreate.dwFlags |= 16384;
		tCreate.hSource = ptOwner;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nLevel = (int)SkillsCalcNodeLevel(ptOwner, hSkill, 1);
		tCreate.dwMissile = 180;
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile);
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
#line 2951
	D2ASSERT(hPath);
	ptTarget = (UNIT *)PathGetTarget(hPath);
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	nLevel = (int)MissileGetLevel(ptMissile);
	if (nLevel < -20)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if (nLevel <= 0)
		MissileSetLevel(ptMissile, nLevel - 1);
	if (!ptTarget)
		ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget && (int)MissileGetRangeLeft(ptMissile) % 5 == 0 && nLevel > 0 && (int)UnitGetProximityMetric(ptMissile, ptTarget) < 20)
	{
		nDX = 0;
		nDY = 0;
		if (D2CommonUnitGetX(ptTarget) > D2CommonUnitGetX(ptMissile))
		{
			nDX = 2;
		}
		else
		{
			dwTheirs = D2CommonUnitGetX(ptTarget);
			if (dwTheirs < D2CommonUnitGetX(ptMissile))
				nDX = -2;
		}
		dwTheirs = D2CommonUnitGetY(ptTarget);
		if (dwTheirs > D2CommonUnitGetY(ptMissile))
		{
			nDY = 2;
		}
		else
		{
			dwTheirs = D2CommonUnitGetY(ptTarget);
			if (dwTheirs < D2CommonUnitGetY(ptMissile))
				nDY = -2;
		}
		PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) + nDX, (int)D2CommonUnitGetY(ptMissile) + nDY);
		PathCompute(hPath, ptMissile);
	}
	if ((int)MissileGetRangeLeft(ptMissile) % 3 == 0 && nLevel > 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nRange = (int)MissileGetRange(ptMissile) - 1;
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

	if (!ptTarget)
		return TRUE;
	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	if (ptOwner->eType == UNIT_PLAYER && ptTarget->eType == UNIT_MONSTER && RosterPetsGetOwnerId(ptTarget->dwId) == ptOwner->dwId)
	{
		switch (RosterPetsGetKind(ptTarget->dwId))
		{
		case 3:
		case 4:
		case 5:
		case 6:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
			return TRUE;
		}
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
	int nLeft = (int)MissileGetRangeLeft(ptMissile);
	if (nLeft < 100)
	{
		MissileSetRangeLeft(ptMissile, 500);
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_CAIRNSTONES);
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
			MissileSetRange(ptNew, 4);
			MissileSetRangeLeft(ptNew, 4);
		}
	}
	if (nLeft < nShowEnd && nLeft > nParam)
	{
		for (ptUnit = ((DUNGEONROOM *)UnitGetPathRoom(ptMissile))->ptUnitFirst; ptUnit; ptUnit = ptUnit->ptRoomNext)
		{
			if (ptUnit->eType != UNIT_OBJECT || ptUnit->dwClassId < 17 || ptUnit->dwClassId >= 22)
				continue;
			nY = (int)D2CommonUnitGetY(ptUnit);
			nX = (int)D2CommonUnitGetX(ptUnit);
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
					MissileSetRange(ptNew, 4);
					MissileSetRangeLeft(ptNew, 4);
				}
			}
			if (nLeft % 8)
				continue;
			dwId = MissileGetScratchFirst(ptMissile);
			ptOther = NULL;
			if (dwId)
				ptOther = UnitGetFromId(dwId, UNIT_OBJECT);
			if (!ptOther)
			{
				MissileSetScratchFirst(ptMissile, ptUnit->dwId);
				continue;
			}
			MISSILE_CLEAR(tBolt);
			tBolt.dwFlags = 1057;
			tBolt.hSource = ptOwner;
			tBolt.nX = (int)D2CommonUnitGetX(ptUnit);
			tBolt.nY = (int)D2CommonUnitGetY(ptUnit);
			tBolt.nLevel = 1;
			tBolt.dwMissile = 290;
			tBolt.nDX = (int)D2CommonUnitGetX(ptOther);
			tBolt.nDY = (int)D2CommonUnitGetY(ptOther);
			MissileSpawnFromArgs(&tBolt);
			if (!SeedRand(&ptOther->tSeed, 4))
				MissileSetScratchFirst(ptMissile, ptUnit->dwId);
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

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)SeedRand(ptSeed, 20) - 10;
	nDY = (int)SeedRand(ptSeed, 20) - 10;
	nRX = (int)SeedRand(ptSeed, 6);
	nX = (int)D2CommonUnitGetX(ptMissile) + nRX - 3;
	nRY = (int)SeedRand(ptSeed, 6);
	nY = (int)D2CommonUnitGetY(ptMissile) + nRY - 3;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = nX + nDX;
	tCreate.nDY = nY + nDY;
	tCreate.nLevel = 1;
	tCreate.dwMissile = ptMissile->dwClassId + 1;
	MissileSpawnFromArgs(&tCreate);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateDiabloAppears(UNIT *ptMissile)
{
	int nLeft;

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	if (nLeft == 150)
		ViewStartShake(25, 0, 4000, 0);
	else if (nLeft == 50)
		SoundInstCreateOrReuse(4638, NULL, 0, 0, 0);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateHFSpirit(UNIT *ptMissile)
{
	int nSteps;

	nSteps = (int)MissileCalcRangeUsed(ptMissile);
	switch (nSteps)
	{
	case 35:
		MissileTblsGetMissile(ptMissile->dwClassId);
		UnitSetMissileAnimRate(ptMissile, ptMissile->nAnimRate << 1);
		break;
	case 8:
		MissileTblsGetMissile(ptMissile->dwClassId);
		ParticleSetAcceleration(ptMissile, 0, 0, 256, 0);
		UnitSetMissileAnimRate(ptMissile, (int)ptMissile->nAnimRate >> 1);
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
		nWait = (int)MissileGetScratchSecond(ptMissile);
		if (!nWait)
		{
			nTheirs = (int)MissileGetScratchFirst(ptMissile);
			ptObject = UnitGetFromId(nTheirs, UNIT_OBJECT);
			if (ptObject)
			{
				nDX = (int)D2CommonUnitGetX(ptMissile) - (int)D2CommonUnitGetX(ptObject);
				nDY = (int)D2CommonUnitGetY(ptMissile) - (int)D2CommonUnitGetY(ptObject);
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
					MissileSetScratchFirst(ptNew, nDX);
					MissileSetScratchSecond(ptNew, nDY);
				}
			}
			nWait = (int)SeedRand(&ptMissile->tSeed, 35) + 10;
		}
		MissileSetScratchSecond(ptMissile, nWait - 1);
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
			MissileSetScratchFirst(ptNew, MissileGetScratchFirst(ptMissile));
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitHFFragmentSecond(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	UNIT *ptNew;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_HFCONTROL);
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
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			MissileSetScratchFirst(ptNew, MissileGetScratchFirst(ptMissile));
			MissileSetScratchSecond(ptNew, SeedRand(&ptMissile->tSeed, 35) + 10);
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

	dwId = MissileGetScratchFirst(ptMissile);
	nSteps = (int)MissileCalcRangeUsed(ptMissile);
	if (UnitGetFromId(dwId, UNIT_OBJECT) && nSteps == 10)
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_HFFRAGMENT1);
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
					MissileSetScratchFirst(ptNew, dwId);
					MissileSetScratchSecond(ptNew, SeedRand(&ptMissile->tSeed, 35) + 10);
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_IZUAL_CONTROL);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nDX = (int)SeedRand(ptSeed, 20) - 10;
	nDY = (int)SeedRand(ptSeed, 20);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) + nDX;
	nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nLevel = 1;
	tCreate.dwMissile = 380;
	tCreate.nDY = nY + nDY - 10;
	MissileSpawnFromArgs(&tCreate);
	if (nLeft < ptStats->Range - ptStats->Param1 && nLeft > ptStats->Range - ptStats->Param2)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			nX = (int)SeedRand(ptSeed, 10);
			nX = nX + (int)D2CommonUnitGetX(ptOwner) - 5;
			nY = (int)SeedRand(ptSeed, 10);
			nY = nY + (int)D2CommonUnitGetY(ptOwner) - 5;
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
				int nAccel = (int)SeedRand(ptSeed, 3) + 3;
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_TOWERCHESTSPAWNER);
	if (nLeft == ptStats->Range - ptStats->Param1)
		MissileSetScratchSecond(ptMissile, 1);
	if (MissileGetScratchSecond(ptMissile) && nLeft % ptStats->Param2 == 0)
	{
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		nDX = (int)SeedRand(ptSeed, 20) - 10;
		nDY = (int)SeedRand(ptSeed, 20);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) + nDX;
		nY = (int)D2CommonUnitGetY(ptMissile);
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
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
			nY = (int)D2CommonUnitGetY(ptMissile) + ptSpot->nDY;
			nX = (int)D2CommonUnitGetX(ptMissile) + ptSpot->nDX;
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
					PathSetFacingImmediate(ptNew->ptPath, (BYTE)ptSpot->dwDirection);
					MissileSetRange(ptNew, nLeft);
					MissileSetRangeLeft(ptNew, nLeft);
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
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		tCreate.nDX = (int)D2CommonUnitGetX(ptMissile) - 13;
		tCreate.nDY = (int)D2CommonUnitGetY(ptMissile) + 3;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 339;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 70);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-1, 1);
			hPath = ptNew->ptPath;
			PathSetFacingImmediate(hPath, 21);
			PathSetFacingFree(hPath, 0);
		}
	}
	if (nLeft < 150)
	{
		nX = (int)D2CommonUnitGetX(ptMissile) - 13;
		nY = (int)D2CommonUnitGetY(ptMissile) + 3;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = (int)SeedRand(&ptMissile->tSeed, 5) + nX + 1;
		tCreate.nDY = (int)SeedRand(&ptMissile->tSeed, 10) + nY - 5;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 150;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			UnitSetMissileAnimRate(ptNew, 64);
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
	SeedSet(ptSeed, MissileGetScratchSecond(ptMissile));
	nCount = (int)MissileGetScratchFirst(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.dwMissile = 349;
	tCreate.nLevel = 1;
	for (i = 0; i < nCount; i++)
	{
		tCreate.nDX = (int)SeedRand(ptSeed, 20) + (nX - 10);
		tCreate.nDY = (int)SeedRand(ptSeed, 20) + (nY - 10);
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	for (i = 0; i < 5; i++)
	{
		if (nLeft > sgaanRateA[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateA[i][RATE_EVERY] == 0)
	{
		nY = (int)D2CommonUnitGetY(ptMissile);
		nX = (int)D2CommonUnitGetX(ptMissile);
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
				MissileSetScratchFirst(ptNew, sgaanRateA[i][RATE_VALUE]);
				MissileSetScratchSecond(ptNew, nLeft);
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

	if (!CollisnTestSize(UnitGetPathRoom(ptMissile), ((int)D2CommonUnitGetX(ptMissile)), ((int)D2CommonUnitGetY(ptMissile)), 3, 1))
	{
		ptStats = (MISSILESTXT *)MissileTblsGetMissile(MISSILE_HELLMETEORDOWN);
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
	nLeft = (int)MissileGetRangeLeft(ptMissile);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateB[i][RATE_ABOVE])
			break;
	}
	if (nLeft % sgaanRateB[i][RATE_EVERY] == 0)
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nLevel = 1;
		tCreate.dwMissile = 351;
		for (j = 0; j < sgaanRateB[i][RATE_VALUE]; j++)
		{
			nA = (int)SeedRand(ptSeed, 10) - 5;
			if ((nA < 0 ? -nA : nA) < 2)
				nA = 5;
			nB = (int)SeedRand(ptSeed, 10) - 5;
			if ((nB < 0 ? -nB : nB) < 2)
				nB = 5;
			tCreate.nX = nX + nA * 2;
			tCreate.nY = nY + nB * 2;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				MissileSetScratchFirst(ptNew, ptMissile->dwId);
		}
	}
	if (nLeft < 25)
		MissileSetScratchFirst(ptMissile, 3);
	else if (nLeft < 75)
		MissileSetScratchFirst(ptMissile, 2);
	if (nLeft <= 1)
	{
		ptObject = UnitGetFromId(MissileGetScratchSecond(ptMissile), UNIT_OBJECT);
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
	ptOther = UnitGetFromClientId(MissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (!(ptOther))
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 40993;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.dwMissile = 352;
	tCreate.nLevel = 1;
	tCreate.nRange = (int)MissileGetRangeLeft(ptOther);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nDX = (int)D2CommonUnitGetX(ptOther);
	tCreate.nDY = (int)D2CommonUnitGetY(ptOther);
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		MissileSetScratchFirst(ptNew, ptOther->dwId);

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
	nState = (int)MissileGetScratchSecond(ptMissile);
	hPath = ptMissile->ptPath;
	ptOther = UnitGetFromClientId(MissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (ptOther)
	{
		nTheirs = (int)MissileGetScratchFirst(ptOther);
		nDist = (int)UnitGetProximityMetric(ptMissile, ptOther);
		nNear = (int)SeedRand(ptSeed, 5);
		if (nNear <= 1)
			nNear = 1;
		if (nState != nTheirs && nTheirs > 1)
		{
			MissileSetScratchSecond(ptMissile, nTheirs);
			switch (nTheirs)
			{
			case 2:
				PathSetVelocity(hPath, 0);
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 6, 1);
				ParticleSetEnd(ptMissile, 0, 0, SeedRand(ptSeed, 40) + 170, 0);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptOther), (int)D2CommonUnitGetY(ptOther));
				PathSetVelocity(hPath, 768);
				PathCompute(hPath, ptMissile);
				break;
			case 3:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, (DWORD)-6, 1);
				ParticleSetEnd(ptMissile, 0, 0, SeedRand(ptSeed, 40), 0);
				ParticleSetEndFromBelow(ptMissile, 0);
				PathCompute(hPath, ptMissile);
				break;
			case 4:
				ParticleSetResumed(ptMissile);
				ParticleSetSpeed(ptMissile, 0, 0, 20, 1);
				ParticleSetEnd(ptMissile, 0, 0, 400, 0);
				ParticleSetEndFromBelow(ptMissile, 1);
				PathCompute(hPath, ptMissile);
				break;
			}
		}
		else if (nDist < nNear && !nState)
		{
			MissileSetScratchSecond(ptMissile, 1);
			ParticleSetResumed(ptMissile);
			ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
		}
		else if (nState == 1)
		{
			nDX = (int)D2CommonUnitGetX(ptMissile) - (int)D2CommonUnitGetX(ptOther);
			nDY = (int)D2CommonUnitGetY(ptMissile) - (int)D2CommonUnitGetY(ptOther);
			if (nDX || nDY)
			{
				PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) - nDY, (int)D2CommonUnitGetY(ptMissile) + nDX);
				PathSetVelocity(hPath, 2560);
				PathCompute(hPath, ptMissile);
			}
		}
		else if (nState == 3)
		{
			PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptOther), (int)D2CommonUnitGetY(ptOther));
			PathSetVelocity(hPath, 512);
			PathCompute(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQueenDeathCenter(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;

	if ((int)MissileGetRangeLeft(ptMissile) % 4 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 9505;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 354;
		tCreate.nLevel = 1;
		tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
		tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
		ptSeed = (D2SEED *)&ptMissile->tSeed;
		tCreate.nDX = tCreate.nX - (int)SeedRand(ptSeed, 12);
		tCreate.nDY = (int)SeedRand(ptSeed, 13) + tCreate.nY - 6;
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
	if (SeedRand(ptSeed, 2) > 0)
		return TRUE;
	dwMissile = SeedRand(ptSeed, 2) + ptMissile->dwClassId + 1;
	nLevel = (int)MissileGetLevel(ptMissile);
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
				PathSetFacingImmediate(hPath, PathGetFacingRaw((DWORD)hOldPath));
				PathSetFacingFree(hPath, 0);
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

	nLeft = (int)MissileGetRangeLeft(ptMissile);
	if (nLeft == 325)
		ViewStartShake(20, 0, 6000, 0);
	for (i = 0; i < 4; i++)
	{
		if (nLeft > sgaanRateC[i][RATE_ABOVE])
			break;
	}
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (nLeft % sgaanRateC[i][RATE_EVERY] == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.dwMissile = 42;
		tCreate.nLevel = 1;
		nDX = (int)SeedRand(ptSeed, 40) - 20;
		nDY = (int)SeedRand(ptSeed, 40) - 20;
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
		nDX = (int)SeedRand(ptSeed, 40) - 20;
		nDY = (int)SeedRand(ptSeed, 40) - 20;
		tCreate.nX = nDX + nX;
		tCreate.nY = nDY + nY;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			ParticleSetPlace(ptNew, 0, 0, 150);
			ParticleSetSpeed(ptNew, 0, 0, (DWORD)-10, 1);
			MissileSetRange(ptNew, 15);
			MissileSetRangeLeft(ptNew, 15);
			MissileSetAnimRate(ptNew, 128);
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

static inline UNIT *MissileSpawnFromSelf(UNIT *ptUnit, DWORD dwMissile, int nLevel, int nDX, int nDY)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = ptUnit;
	if (!ptUnit)
		return NULL;
	if (ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	if (!ptOwner)
		return NULL;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 32;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = nDX;
	tCreate.nDY = nDY;
	tCreate.nLevel = nLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}

static BOOL __fastcall MissileOnHitSpawnNextKeepFacing(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	DWORD dwClass;
	DWORD dwNext;
	int nLevel;

	if (ptTarget)
		return FALSE;
	dwClass = ptMissile->dwClassId;
	nLevel = (int)MissileGetLevel(ptMissile);
	dwNext = dwClass + 1;
	ptNew = MissileSpawnFromSelf(ptMissile, dwNext, nLevel, 0, 0);
	if (ptNew)
	{
		hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
		PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
		PathSetFacingFree(hPath, 0);
		MissileSetScratchFirst(ptNew, MissileGetScratchFirst(ptMissile));
	}
	return TRUE;
}

static void __fastcall MissileUpdateRideOwner(UNIT *ptMissile)
{
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	if ((int)ptOwner->eType >= UNIT_PLAYER && (int)ptOwner->eType <= UNIT_MONSTER && UnitIsDead(ptOwner))
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	StepRideHorse(ptMissile, ptOwner);
	UnitStepAnimPos(ptMissile);
}

static __inline BOOL MissileTestRideSkill(UNIT *ptOwner)
{
	DWORD hSkill;

	if (!ptOwner)
		return FALSE;
	hSkill = UnitGetSkillThirdCached(ptOwner);
	if (!hSkill)
		return FALSE;
	if (D2CommonSkillsGetNodeType(hSkill) != 268 || D2CommonSkillsGetNodeType(hSkill) != 279)
		return FALSE;
	return TRUE;
}

static void __fastcall MissileUpdateSkillRide(UNIT *ptMissile)
{
	UNIT *ptOwner;
	int nLevel;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!MissileTestRideSkill(ptOwner))
		UnitDestroyClientById(ptMissile->dwId, ptMissile->eType);
	else
	{
		if (StepTestSquareCrossed(ptMissile->ptPath))
		{
			nLevel = (int)MissileGetLevel(ptMissile);
			MissileSpawnFromSelf(ptMissile, 394, nLevel, 0, 0);
		}
		StepRideHorse(ptMissile, ptOwner);
		MissileUpdateDefault(ptMissile);
	}
}

static void __fastcall MissileUpdateScatter395(UNIT *ptMissile)
{
	MissileSpawnScattered(ptMissile, 36, 1, 6, 395);
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitAssertStats41(UNIT *ptMissile, UNIT *ptTarget)
{
	MISSILESTXT *ptStats;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(41);
#line 4512
	D2ASSERT(ptStats);
	return TRUE;
}

static BOOL __fastcall MissileOnHitSpawnRings408(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	int nCount;

	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 3;
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.dwMissile = 408;
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.pfnModify = SkillsSorOnMissileMadeSetPath;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(407);
	nCount = ((int)MissileGetLevel(ptMissile) - 1) * ptStats->Param2 + ptStats->Param1;
	SkillsSpawnMissileRings(nCount, &tCreate);
	return TRUE;
}

static BOOL __fastcall MissileOnHitSpawn580And623(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
		return TRUE;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1;
	tCreate.hSource = ptOwner;
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.dwMissile = 580;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwMissile = 623;
	MissileSpawnFromArgs(&tCreate);
	return TRUE;
}

static BOOL __fastcall MissileOnHitSpawn622(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	int nLevel;

	if (!ptTarget)
	{
		nLevel = (int)MissileGetLevel(ptMissile);
		ptNew = MissileSpawnFromSelf(ptMissile, 622, nLevel, 0, 0);
		if (ptNew)
		{
			hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
			PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
			PathSetFacingFree(hPath, 0);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitSpawnAround412(UNIT *ptMissile, UNIT *ptTarget)
{
	int nLevel;
	int nCount;
	int nX;
	int nY;

	nLevel = (int)MissileGetLevel(ptMissile);
	nCount = (int)SkillsCalcParamOneByLevel(288, nLevel);
	SkillsSpawnMissilesAroundAim(ptMissile, 412, nCount, nCount / 4, nLevel);
	nY = (int)D2CommonUnitGetY(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	MissileSpawnFromSelf(ptMissile, 29, 1, nX, nY);
	return TRUE;
}

static BOOL __fastcall MissileOnHitBounce452(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;

	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 33;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.dwMissile = 452;
	tCreate.nDX = (int)PathGetTargetXRaw((DWORD)ptMissile->ptPath);
	tCreate.nDY = (int)PathGetTargetYRaw((DWORD)ptMissile->ptPath);
	ptNew = MissileSpawnFromArgs(&tCreate);
	ParticleSetBounce(ptNew, 2, 50);
	ParticleSetFall(ptNew, 0, 10);
	ParticleSetNoStepLimit(ptNew);
	return TRUE;
}

static void __fastcall MissileUpdateFirewallSound(UNIT *ptMissile)
{
	int nOld;
	int nBounces;

	nOld = (int)MissileGetScratchFirst(ptMissile);
	nBounces = ParticleGetBounces(ptMissile);
	if (nOld && nOld != nBounces)
		SoundInstCreateOrReuse(2416, ptMissile, 0, 0, 0);
	MissileSetScratchFirst(ptMissile, nBounces);
	MissileUpdateFirewallMaker(ptMissile);
}

static __inline BOOL MissileTestLargeTarget(UNIT *ptTarget)
{
	if (!ptTarget)
		return TRUE;
	if (ptTarget->eType != UNIT_MONSTER)
		return FALSE;
	if (!((MONSTATS *)MonsterTblsGetStats(ptTarget->dwClassId))->eLarge)
		return FALSE;
	return TRUE;
}

static BOOL __fastcall MissileOnHitLargeMonster(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nLevel;
	int nX;
	int nY;

	if (MissileTestLargeTarget(ptTarget))
	{
		nLevel = (int)MissileGetLevel(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		nX = (int)D2CommonUnitGetX(ptMissile);
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = nLevel;
			tCreate.dwMissile = 454;
			MissileSpawnFromArgs(&tCreate);
		}
		MissileSpawnBurst(ptMissile, 10, 15, 455);
		return TRUE;
	}
	return FALSE;
}

void __fastcall MissileSpawnBurst(UNIT *ptMissile, int nCount, int nVelocity, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	int nX;
	int nY;
	int nSpread;
	int nDX;
	int nDY;
	int nLevel;
	int i;
	DWORD *pSeed;

	ptOwner = UnitFindReferenced(ptMissile);
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 1316;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptMissile;
	tCreate.dwMissile = 456;
	tCreate.nVelocity = nVelocity;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	nSpread = nCount * 2;
	pSeed = &ptMissile->tSeed;
	for (i = 0; i < nCount; i++)
	{
		nDX = (nSpread * 2 ? SeedRand(pSeed, nSpread * 2) : 0) - nSpread + nX;
		nDY = (nSpread * 2 ? SeedRand(pSeed, nSpread * 2) : 0) - nSpread + nY;
		if ((int)UnitUtilGetDistance(ptMissile, nDX, nDY) > 3)
		{
			tCreate.nDX = nDX;
			tCreate.nDY = nDY;
			MissileSpawnFromArgs(&tCreate);
		}
	}
	nLevel = (int)MissileGetLevel(ptMissile);
	{
		int anDX[18] = { 2, -2, 0, 0, -3, 0, 3, -1, 1, -1, 2, -4, -3, -1, 0, 1, 3, 4 };
		int anDY[18] = { -2, -2, 2, 5, 3, 3, 3, 2, 1, -1, -1, -2, -2, -3, -4, -3, -3, -2 };
		CMISSILEARGS tRing;

		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		for (i = 0; i < 18; i++)
		{
			if (ptOwner)
			{
				MISSILE_CLEAR(tRing);
				tRing.dwFlags = 1;
				tRing.hSource = ptOwner;
				tRing.nX = anDX[i] + nX;
				tRing.nY = anDY[i] + nY;
				tRing.nLevel = nLevel;
				tRing.dwMissile = dwMissile;
				MissileSpawnFromArgs(&tRing);
			}
		}
	}
}

static void __fastcall MissileUpdateSpawnByFrequency(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	DWORD hRoom;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nRange;
	int nRadius;
	int nFrequency;
	int nX;
	int nY;
	D2SEED *ptSeed;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	hRoom = UnitGetPathRoom(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	nRange = (int)MissileGetRangeLeft(ptMissile);
	nRadius = (int)SkillsGetTypeParamOne(234);
	nFrequency = (int)SkillsGetTypeParamTwo(234);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
#line 4738
	D2ASSERT(nFrequency);
	if (ptOwner && hRoom && nRange % nFrequency == 0)
	{
		SeedSet(ptSeed, nX + nRange);
		nRadius--;
		nX += nRadius - (nRadius * 2 ? SeedRand(ptSeed, nRadius * 2) : 0);
		nY += nRadius - (nRadius * 2 ? SeedRand(ptSeed, nRadius * 2) : 0);
		if (!CollisnTestPoint(hRoom, nX, nY, 69))
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 8193;
			tCreate.hSource = ptOwner;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			tCreate.dwMissile = 462;
			tCreate.nX = nX;
			tCreate.nY = nY;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
			{
				UnitSetDead(ptNew);
				UnitSetMissileAnimRate(ptNew, 128);
				tCreate.dwMissile = 464;
				if (MissileSpawnFromArgs(&tCreate))
				{
					UnitSetDead(ptNew);
					UnitSetMissileAnimRate(ptNew, 128);
				}
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateSpawnNextByParam(UNIT *ptMissile)
{
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	MISSILESTXT *ptStats;
	DWORD dwClass;
	DWORD dwNext;
	int nRange;
	int nLevel;

	nRange = (int)MissileGetRangeLeft(ptMissile);
	dwClass = ptMissile->dwClassId;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwClass);
	if (nRange % ptStats->Param1 == 0)
	{
		nLevel = (int)MissileGetLevel(ptMissile);
		dwNext = dwClass + 1;
		ptNew = MissileSpawnFromSelf(ptMissile, dwNext, nLevel, 0, 0);
		if (ptNew)
		{
			hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
			PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
			UnitSetMissileAnimRate(ptNew, 32);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateTimedBursts(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nUsed;
	int nX;
	int nY;
	int i;

	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (nUsed == 20)
	{
		nX = (int)D2CommonUnitGetX(ptMissile) - 1;
		nY = (int)D2CommonUnitGetY(ptMissile) - 1;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 8193;
		tCreate.dwMissile = 499;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.nX = nX + 1;
		tCreate.nY = nY + 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			UnitSetMissileAnimRate(ptNew, 64);
		for (i = 0; i < 3; i++)
		{
			tCreate.nX = SeedRand(&ptMissile->tSeed, 3) + nX;
			tCreate.nY = SeedRand(&ptMissile->tSeed, 3) + nY;
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				UnitSetMissileAnimRate(ptNew, 64);
		}
	}
	else if (nUsed == 45)
	{
		ptOwner = UnitFindReferenced(ptMissile);
		if (ptOwner)
		{
			ptOwner->dwFlags |= 262144;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 8192;
			tCreate.dwMissile = 501;
			tCreate.hSource = ptOwner;
			tCreate.hSpawnLocation = ptMissile;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			ptNew = MissileSpawnFromArgs(&tCreate);
			if (ptNew)
				SoundInstCreateOrReuse(2458, ptNew, 0, 0, 0);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateShenkCatapults(UNIT *ptMissile)
{
	UNIT *ptOwner;
	int nDelay;
	int nUsed;

	ptOwner = UnitFindReferenced(ptMissile);
	nDelay = (int)MissileGetScratchFirst(ptMissile);
	if (ptOwner)
	{
		if (!nDelay)
		{
			if (SeedRand(&ptMissile->tSeed, 2))
				MissileSpawnShenkCatapult(ptOwner, ptMissile, 416);
			else
				MissileSpawnShenkCatapult(ptOwner, ptMissile, 422);
			nUsed = (int)MissileCalcRangeUsed(ptMissile);
			if (nUsed < 150)
				nDelay = 20;
			else if (nUsed < 200)
				nDelay = 15;
			else if (nUsed < 225)
				nDelay = 10;
			else if (nUsed < 375)
				nDelay = 5;
			else
				nDelay = 25;
		}
		MissileSetScratchFirst(ptMissile, nDelay - 1);
	}
	MissileUpdateDefault(ptMissile);
}

#define SHENK_CATAPULT_FRAMES	25

void __fastcall MissileSpawnShenkCatapult(UNIT *ptOwner, UNIT *ptMissile, DWORD dwMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	MISSILESTXT *ptStats;
	int nDX;
	int nDY;
	int nPlaceX;
	int nPlaceY;
	int nSpeedX;
	int nSpeedY;

	nDX = 0;
	nDY = 0;
	MonsterGetTypeDirection(ptOwner, &nDX, &nDY);
#line 4938
	D2ASSERT(nDX || nDY);
	MISSILE_CLEAR(tCreate);
	tCreate.hSource = ptOwner;
	tCreate.dwFlags = 1;
	tCreate.dwMissile = dwMissile;
	tCreate.nLevel = 1;
	tCreate.nX = (int)SeedRand(&ptMissile->tSeed, 20) + (int)D2CommonUnitGetX(ptMissile) - 10;
	tCreate.nY = (int)SeedRand(&ptMissile->tSeed, 20) + (int)D2CommonUnitGetY(ptMissile) - 10;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (!ptNew)
		return;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwMissile);
#line 4954
	D2ASSERTMSG(SHENK_CATAPULT_FRAMES == ptStats->Range, "SHENK_CATAPULT_FRAMES == ptStats->nRange");
	nPlaceX = -nDX * 25;
	nPlaceY = -nDY * 25;
	nSpeedX = nDX;
	nSpeedY = nDY;
	DungeonCalcSubtileToScreen(&nPlaceX, &nPlaceY);
	DungeonCalcSubtileToScreen(&nSpeedX, &nSpeedY);
	ParticleSetPlace(ptNew, nPlaceX, nPlaceY, 400);
	ParticleSetSpeed(ptNew, (DWORD)nSpeedX, (DWORD)nSpeedY, (DWORD)-16, 1);
	ParticleUpdate(ptNew);
}

static BOOL __fastcall MissileOnHitSpawn604And621(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;

	MISSILE_CLEAR(tCreate);
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.hSpawnLocation = ptMissile;
	tCreate.dwMissile = 604;
	tCreate.nLevel = 1;
	MissileSpawnFromArgs(&tCreate);
	tCreate.dwMissile = 621;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
		ParticleSetPlace(ptNew, 0, 0, 85);
	return TRUE;
}

static void __fastcall MissileUpdateSparkStorm(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nUsed;
	int nX;
	int nY;

	ptOwner = UnitFindReferenced(ptMissile);
	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	MissileSpawnSideSpark(ptOwner, ptMissile);
	MissileSpawnSideSpark(ptOwner, ptMissile);
	if (nUsed > 60 && nUsed % 20 == 0)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 2;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nDX = 20 - SeedRand(&ptMissile->tSeed, 40);
		tCreate.nDY = 20 - SeedRand(&ptMissile->tSeed, 40);
		tCreate.dwMissile = 285;
		tCreate.nLevel = 1;
		if (!tCreate.nDX && !tCreate.nDY)
			tCreate.nDX = SeedRand(&ptMissile->tSeed, 19) + 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			MissileSetScratchFirst(ptNew, tCreate.nDX);
			MissileSetScratchSecond(ptNew, tCreate.nDY);
			ParticleSetPlace(ptNew, 0, 0, -10);
		}
	}
	if (nUsed == 25)
	{
		nY = (int)D2CommonUnitGetY(ptMissile) + 2;
		nX = (int)D2CommonUnitGetX(ptMissile) + 2;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 618;
		MissileSpawnFromArgs(&tCreate);
		nY = (int)D2CommonUnitGetY(ptMissile) + 2;
		nX = (int)D2CommonUnitGetX(ptMissile) + 2;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.hSource = ptOwner;
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 617;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnSideSpark(UNIT *ptOwner, UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;
	DWORD dwMissile;
	int anDX[4] = { 1, 0, -1, 0 };
	int anDY[4] = { 0, 1, 0, -1 };
	int nHeight;
	int nDir;
	int nCX;
	int nCY;
	int nX;
	int nY;
	int nDX;
	int nDY;

	nHeight = SeedRand(&ptMissile->tSeed, 125);
	nDir = SeedRand(&ptMissile->tSeed, 4);
	nCX = (int)D2CommonUnitGetX(ptMissile);
	nCY = (int)D2CommonUnitGetY(ptMissile);
	nX = anDX[nDir] + nCX;
	nY = anDY[nDir] + nCY;
	nDX = nX - nCX;
	nDY = nY - nCY;
	switch (SeedRand(&ptMissile->tSeed, 30))
	{
	case 0:
		dwMissile = 608;
		break;
	case 1:
		dwMissile = 609;
		break;
	case 2:
		dwMissile = 610;
		break;
	case 3:
		dwMissile = 611;
		break;
	default:
		dwMissile = 607;
		break;
	}
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 3;
	tCreate.hSource = ptOwner;
	tCreate.dwMissile = dwMissile;
	tCreate.nX = nX;
	tCreate.nY = nY;
	tCreate.nDX = nDY;
	tCreate.nLevel = 1;
	tCreate.nDY = -nDX;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, nHeight);
		MissileSetScratchFirst(ptNew, D2CommonUnitGetX(ptMissile));
		MissileSetScratchSecond(ptNew, D2CommonUnitGetY(ptMissile));
	}
}

static void __fastcall MissileUpdateCircleAround(UNIT *ptMissile)
{
	PATH *hPath;
	int nX;
	int nY;
	int nDX;
	int nDY;

	hPath = ptMissile->ptPath;
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	nDX = nX - (int)MissileGetScratchFirst(ptMissile);
	nDY = nY - (int)MissileGetScratchSecond(ptMissile);
	PathSetTargetCoord(hPath, nX + nDY, nY - nDX);
	PathCompute(hPath, ptMissile);
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateRateSpawner(UNIT *ptMissile)
{
	D2SEED *ptSeed;
	UNIT *ptOwner;
	UNIT *ptNew;
	UNIT *ptTarget;
	DWORD dwMissile;
	int nRange;
	int nX;
	int nY;
	int nDX;
	int nDY;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nRange = (int)MissileGetRangeLeft(ptMissile);
	for (i = 0; i < 4; i++)
	{
		if (nRange > sgaanRateD[i][RATE_ABOVE])
			break;
	}
	if (nRange % sgaanRateD[i][RATE_EVERY] == 0 && sgaanRateD[i][RATE_VALUE])
	{
		CMISSILEARGS tCreate;

		dwMissile = SeedRand(ptSeed, 1) + 626;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 2;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nDX = SeedRand(ptSeed, 40) - 20;
		tCreate.nDY = SeedRand(ptSeed, 40) - 20;
		tCreate.dwMissile = dwMissile;
		tCreate.nLevel = 1;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
			MissileSetScratchFirst(ptNew, ptMissile->dwId);
	}
	if (nRange < 210)
		MissileSetScratchFirst(ptMissile, 2);
	else
		MissileSetScratchFirst(ptMissile, 1);
	switch (nRange)
	{
	case 450:
		{
			CMISSILEARGS tCreate;

			nY = (int)D2CommonUnitGetY(ptMissile) + 1;
			nX = (int)D2CommonUnitGetX(ptMissile) + 1;
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 631;
			MissileSpawnFromArgs(&tCreate);
		}
		break;
	case 425:
		{
			CMISSILEARGS tCreate;

			nY = (int)D2CommonUnitGetY(ptMissile);
			nX = (int)D2CommonUnitGetX(ptMissile);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 632;
			MissileSpawnFromArgs(&tCreate);
		}
		break;
	case 375:
		{
			CMISSILEARGS tCreate;

			nY = (int)D2CommonUnitGetY(ptMissile);
			nX = (int)D2CommonUnitGetX(ptMissile);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 633;
			MissileSpawnFromArgs(&tCreate);
		}
		break;
	case 325:
		{
			CMISSILEARGS tCreate;

			nY = (int)D2CommonUnitGetY(ptMissile);
			nX = (int)D2CommonUnitGetX(ptMissile);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 634;
			MissileSpawnFromArgs(&tCreate);
		}
		break;
	}
	if (MissileGetScratchSecond(ptMissile))
	{
		ptTarget = (UNIT *)UnitFindsTestUnitNearRoom(UnitGetPathRoom(ptMissile), UNIT_MONSTER, 521);
		if (ptTarget)
		{
			nDX = SeedRand(ptSeed, 10) - 5;
			nDY = SeedRand(ptSeed, 10) - 5;
			nX = (int)D2CommonUnitGetX(ptTarget) + nDX;
			nY = (int)D2CommonUnitGetY(ptTarget) + nDY;
			MissileSpawnFallingRock(ptMissile, nX, nY);
		}
	}
	MissileUpdateDefault(ptMissile);
}

void __fastcall MissileSpawnFallingRock(UNIT *ptMissile, int nX, int nY)
{
	CMISSILEARGS tCreate;
	UNIT *ptNew;

	if (CollisnTestSize(UnitGetPathRoom(ptMissile), nX, nY, 3, 1))
		return;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 8193;
	tCreate.hSource = UnitFindReferenced(ptMissile);
	tCreate.dwMissile = SeedRand(&ptMissile->tSeed, 3) + 635;
	tCreate.nLevel = 1;
	tCreate.nX = nX;
	tCreate.nY = nY;
	ptNew = MissileSpawnFromArgs(&tCreate);
	if (ptNew)
	{
		ParticleSetPlace(ptNew, 0, 0, 250);
		ParticleSetSpeed(ptNew, 0, 0, (DWORD)-10, 1);
		MissileSetRange(ptNew, 25);
		MissileSetRangeLeft(ptNew, 25);
		MissileSetAnimRate(ptNew, 128);
	}
}

static void __fastcall MissileUpdateFollowState(UNIT *ptMissile)
{
	PATH *hPath;
	UNIT *ptOther;
	int nState;
	int nTheirs;
	int nDX;
	int nDY;

	nState = (int)MissileGetScratchSecond(ptMissile);
	hPath = ptMissile->ptPath;
	ptOther = UnitGetFromClientId(MissileGetScratchFirst(ptMissile), UNIT_MISSILE);
	if (!ptOther)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	nTheirs = (int)MissileGetScratchFirst(ptOther);
	if (nState != nTheirs && nTheirs >= 2 && !SeedRand(&ptMissile->tSeed, 25))
	{
		MissileSetScratchSecond(ptMissile, nTheirs);
		switch (nTheirs)
		{
		case 2:
			PathSetVelocity(hPath, 3840);
			PathSetTargetCoord(hPath, 15135, 5900);
			PathCompute(hPath, ptMissile);
			break;
		}
	}
	else if (nState == 0)
	{
		if (!SeedRand(&ptMissile->tSeed, 10))
		{
			MissileSetScratchSecond(ptMissile, 1);
			ParticleSetResumed(ptMissile);
			PathSetVelocity(hPath, 3840);
			if (SeedRand(&ptMissile->tSeed, 2))
				ParticleSetSpeed(ptMissile, 0, 0, 1, 1);
		}
	}
	else if (nState == 1)
	{
		nDX = (int)D2CommonUnitGetX(ptMissile) - (int)D2CommonUnitGetX(ptOther);
		nDY = (int)D2CommonUnitGetY(ptMissile) - (int)D2CommonUnitGetY(ptOther);
		if (ptMissile->dwId & 2)
		{
			nDX = -nDX;
			nDY = -nDY;
		}
		if (nDX || nDY)
		{
			PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) - nDY, (int)D2CommonUnitGetY(ptMissile) + nDX);
			PathCompute(hPath, ptMissile);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateQuakeShake(UNIT *ptMissile)
{
	UNIT *ptOwner;
	int nDX;
	int nDY;
	int nX;
	int nY;
	BOOL fInLevel;
	D2SEED *ptSeed;
	int nLevelId;

	ptOwner = UnitFindReferenced(ptMissile);
	fInLevel = FALSE;
	if (ptOwner)
	{
		nLevelId = (int)D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(ptOwner));
		if (nLevelId >= 131 && nLevelId <= 132)
			fInLevel = TRUE;
	}
	if (!ptOwner || !fInLevel)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	StepRideHorse(ptMissile, ptOwner);
	UnitStepAnimPos(ptMissile);
	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if (!MissileGetScratchFirst(ptMissile) || !SeedRand(ptSeed, 64))
	{
		ViewStartShake(6, 2000, 3000, 2000);
		MissileSetScratchFirst(ptMissile, 1);
	}
	if (!SeedRand(ptSeed, 10))
	{
		nDX = SeedRand(ptSeed, 60) - 30;
		nDY = SeedRand(ptSeed, 60) - 30;
		nX = (int)D2CommonUnitGetX(ptMissile) + nDX;
		nY = (int)D2CommonUnitGetY(ptMissile) + nDY;
		MissileSpawnFallingRock(ptMissile, nX, nY);
	}
}

static BOOL __fastcall MissileOnHitEndShake(UNIT *ptMissile, UNIT *ptTarget)
{
	if (!ptTarget)
	{
		ViewEndShake();
		return TRUE;
	}
	return FALSE;
}

static void __fastcall MissileUpdateHeightBand(UNIT *ptMissile)
{
	int nLow;
	int nHigh;
	int nUp;

	nLow = -(int)MissileGetScratchFirst(ptMissile);
	nHigh = (int)MissileGetScratchSecond(ptMissile);
	nUp = ParticleGetUpWhole(ptMissile);
	if (nUp >= nLow && nUp <= nHigh)
		MissileUpdateDefault(ptMissile);
	else
		ClientKillMissile(ptMissile, NULL, FALSE);
}

static void __fastcall MissileUpdateSpawnNextBothWays(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	DWORD dwMissile;
	int nDX;
	int nDY;

	ptOwner = UnitFindReferenced(ptMissile);
	if (!ptOwner)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	dwMissile = ptMissile->dwClassId + 1;
	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		nDX = (int)MissileGetScratchFirst(ptMissile);
		nDY = (int)MissileGetScratchSecond(ptMissile);
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 2;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.nDX = nDX;
		tCreate.dwMissile = dwMissile;
		tCreate.nDY = nDY;
		MissileSpawnFromArgs(&tCreate);
		tCreate.nDX = -nDX;
		tCreate.nDY = -nDY;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitSpawn500(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath, *hOldPath;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwMissile = 500;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			UnitSetMissileAnimRate(ptNew, 64);
			hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
			PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitSpawnNextSlow(UNIT *ptMissile, UNIT *ptTarget)
{
	UNIT *ptNew;
	PATH *hPath, *hOldPath;
	DWORD dwClass;
	DWORD dwNext;
	int nLevel;

	if (!ptTarget)
	{
		dwClass = ptMissile->dwClassId;
		nLevel = (int)MissileGetLevel(ptMissile);
		dwNext = dwClass + 1;
		ptNew = MissileSpawnFromSelf(ptMissile, dwNext, nLevel, 0, 0);
		if (ptNew)
		{
			hPath = ptNew->ptPath; hOldPath = ptMissile->ptPath;
			PathSetFacingImmediate(hPath, PathGetFacing(hOldPath));
			UnitSetMissileAnimRate(ptNew, 32);
		}
		return TRUE;
	}
	return FALSE;
}

static BOOL __fastcall MissileOnHitSpawnRings440Or433(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	DWORD dwClass;
	int nCount;

	dwClass = ptMissile->dwClassId;
	MISSILE_CLEAR(tCreate);
	tCreate.dwFlags = 3;
	tCreate.nX = (int)D2CommonUnitGetX(ptMissile);
	tCreate.nY = (int)D2CommonUnitGetY(ptMissile);
	tCreate.hSource = UnitFindReferenced(ptMissile);
	if (dwClass == 438)
	{
		tCreate.dwMissile = 440;
		nCount = 18;
	}
	else
	{
		tCreate.dwMissile = 433;
		nCount = 10;
	}
	tCreate.nLevel = (int)MissileGetLevel(ptMissile);
	tCreate.pfnModify = SkillsSorOnMissileMadeSetPath;
	SkillsSpawnMissileRings(nCount, &tCreate);
	return TRUE;
}

static void __fastcall MissileUpdateSideWaves(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	PATH *hPath;
	int nX;
	int nY;
	int nDX;
	int nDY;

	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	if ((int)MissileCalcRangeUsed(ptMissile) < 2)
	{
		hPath = ptMissile->ptPath;
#line 5664
		D2ASSERT(hPath);
		nDX = (int)PathGetTargetXRaw((DWORD)hPath) - (int)D2CommonUnitGetX(ptMissile);
		nDY = (int)PathGetTargetYRaw((DWORD)hPath) - (int)D2CommonUnitGetY(ptMissile);
		MissileSetScratchFirst(ptMissile, -nDY);
		MissileSetScratchSecond(ptMissile, nDX);
	}
	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		if (ptMissile->dwClassId == 438)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 11;
			tCreate.hSource = UnitFindReferenced(ptMissile);
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			tCreate.dwMissile = 439;
			tCreate.nSubLoops = 3;
			tCreate.nDX = (int)MissileGetScratchFirst(ptMissile);
			tCreate.nDY = (int)MissileGetScratchSecond(ptMissile);
			MissileSpawnFromArgs(&tCreate);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 11;
			tCreate.hSource = UnitFindReferenced(ptMissile);
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			tCreate.dwMissile = 439;
			tCreate.nSubLoops = 3;
			tCreate.nDX = -(int)MissileGetScratchFirst(ptMissile);
			tCreate.nDY = -(int)MissileGetScratchSecond(ptMissile);
			MissileSpawnFromArgs(&tCreate);
		}
		else
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 11;
			tCreate.hSource = UnitFindReferenced(ptMissile);
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			tCreate.dwMissile = 432;
			tCreate.nSubLoops = 3;
			tCreate.nDX = (int)MissileGetScratchFirst(ptMissile);
			tCreate.nDY = (int)MissileGetScratchSecond(ptMissile);
			MissileSpawnFromArgs(&tCreate);
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 11;
			tCreate.hSource = UnitFindReferenced(ptMissile);
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = (int)MissileGetLevel(ptMissile);
			tCreate.dwMissile = 432;
			tCreate.nSubLoops = 3;
			tCreate.nDX = -(int)MissileGetScratchFirst(ptMissile);
			tCreate.nDY = -(int)MissileGetScratchSecond(ptMissile);
			MissileSpawnFromArgs(&tCreate);
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitBurst423(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnBurst(ptMissile, 10, 15, 423);
	return TRUE;
}

static BOOL __fastcall MissileOnHitBurstAround(UNIT *ptMissile, UNIT *ptTarget)
{
	int anDX[8] = { 0, 1, 1, 1, 0, -1, -1, -1 };
	int anDY[8] = { 1, 1, 0, -1, -1, -1, 0, 1 };
	UNIT *ptNew;
	PATH *hPath;
	int nX;
	int nY;
	int nPX;
	int nPY;
	int nRange;
	int i;

	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	MissileSpawnFromSelf(ptMissile, 88, (int)MissileGetLevel(ptMissile), 0, 0);
	for (i = 0; i < 8; i++)
	{
		nPX = anDX[i] + nX;
		nPY = anDY[i] + nY;
		ptNew = MissileSpawnFromSelf(ptMissile, 89, (int)MissileGetLevel(ptMissile), 0, 0);
		if (ptNew)
			PathTurnToSquare(ptNew->ptPath, nPX, nPY, 0);
		ptNew = MissileSpawnFromSelf(ptMissile, 417, (int)MissileGetLevel(ptMissile), nPX, nPY);
		if (ptNew)
		{
			nRange = (int)MissileGetRange(ptNew);
			nRange -= SeedRand(&ptMissile->tSeed, nRange / 2);
			MissileSetRange(ptNew, nRange);
			hPath = ptNew->ptPath;
			PathSetVelocity(hPath, SeedRand(&ptMissile->tSeed, PathGetVelocity(hPath)));
			ParticleSetFall(ptNew, 30, nRange);
		}
	}
	return TRUE;
}

static BOOL __fastcall MissileOnHitRing420(UNIT *ptMissile, UNIT *ptTarget)
{
	MissileSpawnRing(ptMissile, 420, 2);
	return TRUE;
}

static void __fastcall MissileUpdateRainDown(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	UNIT *ptOwner;
	int nSeed;
	int nRange;
	int nDelay;
	int nLevel;
	int nUsed;
	int nX;
	int nY;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	nSeed = (int)MissileGetScratchFirst(ptMissile);
	nRange = (int)SkillsGetTypeParamOne(244);
	nDelay = (int)SkillsGetTypeParamTwo(244);
	nLevel = (int)MissileGetLevel(ptMissile);
	nUsed = (int)MissileCalcRangeUsed(ptMissile);
#line 5827
	D2ASSERT(nDelay);
	D2ASSERT(nRange);
	if (nUsed > 2 && nUsed < 128 && nUsed % nDelay == 0)
	{
		SeedSet(ptSeed, nSeed);
		nX = SeedRand(ptSeed, nRange * 2) - nRange + (int)D2CommonUnitGetX(ptMissile);
		nY = SeedRand(ptSeed, nRange * 2) - nRange + (int)D2CommonUnitGetY(ptMissile);
		MissileSetScratchFirst(ptMissile, SeedGetLow(ptSeed));
		if (ptMissile)
		{
			switch (ptMissile->eType)
			{
			case UNIT_PLAYER:
				ptOwner = ptMissile;
				break;
			case UNIT_MONSTER:
				ptOwner = ptMissile;
				break;
			default:
				ptOwner = UnitFindReferenced(ptMissile);
				break;
			}
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1312;
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nDX = nX;
				tCreate.nDY = nY;
				tCreate.dwFallHeight = 30;
				tCreate.nLevel = nLevel;
				tCreate.dwMissile = 481;
				MissileSpawnFromArgs(&tCreate);
			}
		}
	}
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitSpawn482And483(UNIT *ptMissile, UNIT *ptTarget)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (ptOwner)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwMissile = 482;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		MissileSpawnFromArgs(&tCreate);
		tCreate.dwMissile = 483;
		MissileSpawnFromArgs(&tCreate);
	}
	return TRUE;
}

static void __fastcall MissileUpdateSpawn521(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;

	ptOwner = UnitFindReferenced(ptMissile);
	if (StepTestSquareCrossed(ptMissile->ptPath))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptMissile;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.dwMissile = 521;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateBoneSpirit(ptMissile);
}

static inline BOOL MissileFindFreePointNear(UNIT *ptMissile, UNIT *ptOwner, int nX, int nY, int *pnX, int *pnY)
{
	DWORD hRoom;
	BOOL fFail;
	int nDX;
	int nDY;
	int i;

	*pnX = nX;
	*pnY = nY;
	fFail = TRUE;
	i = 0;
	if (!ptMissile || !ptOwner)
		return FALSE;
	hRoom = UnitGetPathRoom(ptMissile);
	if (!hRoom)
		return FALSE;
	for (; fFail && i < 4; i++)
	{
		nDX = 17 - SeedRand(&ptMissile->tSeed, 34);
		nDY = 17 - SeedRand(&ptMissile->tSeed, 34);
		if ((nDX < -1 || nDX > 1 || nDY < -1) && !CollisnTestPoint(hRoom, *pnX + nDX, *pnY + nDY, 4))
		{
			*pnX += nDX;
			*pnY += nDY;
			fFail = FALSE;
		}
	}
	if (fFail)
		return FALSE;
	return TRUE;
}

static void __fastcall MissileUpdateEruption(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	int nUsed;
	int nX;
	int nY;
	int nCount;
	int nPX;
	int nPY;
	int nRise;
	int i;

	ptOwner = UnitFindReferenced(ptMissile);
	nUsed = (int)MissileCalcRangeUsed(ptMissile);
	nX = (int)D2CommonUnitGetX(ptMissile);
	nY = (int)D2CommonUnitGetY(ptMissile);
	if (nUsed < 110)
	{
		if (!nUsed && ptOwner)
		{
			MISSILE_CLEAR(tCreate);
			tCreate.dwFlags = 1;
			tCreate.hSource = ptOwner;
			tCreate.nX = nX;
			tCreate.nY = nY;
			tCreate.nLevel = 1;
			tCreate.dwMissile = 532;
			MissileSpawnFromArgs(&tCreate);
			nCount = 8;
		}
		else if (nUsed < 50)
			nCount = 8;
		else if (nUsed < 80)
			nCount = 5;
		else
			nCount = 1;
		for (i = 0; i < nCount; i++)
		{
			if (ptOwner)
			{
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 1;
				tCreate.hSource = ptOwner;
				tCreate.nX = nX + 2;
				tCreate.nY = nY + 2;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 597;
				ptNew = MissileSpawnFromArgs(&tCreate);
				if (ptNew)
				{
					nPX = 50 - SeedRand(&ptMissile->tSeed, 100);
					nPY = 50 - SeedRand(&ptMissile->tSeed, 100);
					nRise = SeedRand(&ptMissile->tSeed, 8) + 2;
					ParticleSetPlace(ptNew, nPX, nPY, 0);
					ParticleSetSpeed(ptNew, 0, 0, (DWORD)nRise, 1);
				}
			}
		}
	}
	if (nUsed == 5)
		ViewStartShake(3, 600, 4000, 3000);
	else if (nUsed >= 200)
	{
		MissileUpdateDefault(ptMissile);
		return;
	}
	if (nUsed % 7 == 0 && MissileFindFreePointNear(ptMissile, ptOwner, nX, nY, &nPX, &nPY))
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 1;
		tCreate.nLevel = 1;
		tCreate.hSource = ptOwner;
		tCreate.dwMissile = 615;
		tCreate.nX = nPX;
		tCreate.nY = nPY;
		MissileSpawnFromArgs(&tCreate);
		tCreate.dwMissile = 616;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateSprayAround(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	D2SEED *ptSeed;
	int nDX;
	int nDY;
	int nX;
	int nY;
	int nRX;
	int nRY;

	ptSeed = (D2SEED *)&ptMissile->tSeed;
	if ((int)MissileCalcRangeUsed(ptMissile) % 3 == 0)
	{
		nDX = SeedRand(ptSeed, 20) - 10;
		nDY = SeedRand(ptSeed, 20) - 10;
		nRX = (int)SeedRand(ptSeed, 2);
		nX = (int)D2CommonUnitGetX(ptMissile) + nRX - 1;
		nRY = (int)SeedRand(ptSeed, 2);
		nY = (int)D2CommonUnitGetY(ptMissile) + nRY - 1;
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 33;
		tCreate.hSource = UnitFindReferenced(ptMissile);
		tCreate.nX = nX;
		tCreate.nY = nY;
		tCreate.nDX = nX + nDX;
		tCreate.nDY = nY + nDY;
		tCreate.nLevel = 1;
		tCreate.dwMissile = 542;
		MissileSpawnFromArgs(&tCreate);
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateKindByX(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	MISSILESTXT *ptStats;
	UNIT *ptOwner;
	DWORD dwSeed;
	int nRange;
	int nKind;
	int nDelay;
	int nSpread;
	int nX;
	int nY;
	int nPX;
	int nPY;

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
	nRange = (int)MissileGetRangeLeft(ptMissile);
	dwSeed = D2CommonUnitGetX(ptMissile);
	SeedSet(&ptMissile->tSeed, dwSeed);
	nKind = SeedRand(&ptMissile->tSeed, 2);
	if (nRange <= ptStats->Range - ptStats->Param1)
	{
		switch (nKind)
		{
		case 0:
			nDelay = (int)SkillsGetTypeParamTwo(284);
#line 6083
			D2ASSERT(nDelay);
			ptOwner = UnitFindReferenced(ptMissile);
			if (ptOwner && nRange % nDelay == 0)
			{
				dwSeed = D2CommonUnitGetX(ptMissile) + nRange;
				SeedSet(&ptMissile->tSeed, dwSeed);
				nSpread = ((MISSILESTXT *)MissileTblsGetMissile(547))->Param1;
				nX = (int)D2CommonUnitGetX(ptMissile);
				nY = (int)D2CommonUnitGetY(ptMissile);
				nPX = SeedRand(&ptMissile->tSeed, nSpread * 2) + nX - nSpread;
				nPY = SeedRand(&ptMissile->tSeed, nSpread * 2) + nY - nSpread;
				MISSILE_CLEAR(tCreate);
				tCreate.dwFlags = 32;
				tCreate.hSource = ptOwner;
				tCreate.hSpawnLocation = ptMissile;
				tCreate.nLevel = 1;
				tCreate.dwMissile = 547;
				tCreate.nDX = nPX;
				tCreate.nDY = nPY;
				MissileSpawnFromArgs(&tCreate);
			}
			break;
		case 1:
			if (nRange % (int)SkillsGetTypeParamOne(284) == 0)
				MissileSpawnRing(ptMissile, 549, 2);
			break;
		}
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateRideAndFire(UNIT *ptMissile)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptNew;
	PATH *hPath;
	DWORD dwX;
	DWORD dwY;
	int nNeed;
	int nCount;

	nNeed = (int)MissileGetScratchFirst(ptMissile);
	nCount = (int)MissileGetScratchSecond(ptMissile);
	ptOwner = UnitFindReferenced(ptMissile);
	MissileUpdateRideOwner(ptMissile);
	if (!SkillsGetAimPosition(ptOwner, &dwX, &dwY))
		return;
	if (nCount >= nNeed)
	{
		MISSILE_CLEAR(tCreate);
		tCreate.dwFlags = 32;
		tCreate.hSource = ptOwner;
		tCreate.hSpawnLocation = ptOwner;
		tCreate.nDX = (int)dwX;
		tCreate.nDY = (int)dwY;
		tCreate.nLevel = (int)MissileGetLevel(ptMissile);
		tCreate.dwMissile = 552;
		ptNew = MissileSpawnFromArgs(&tCreate);
		if (ptNew)
		{
			hPath = ptNew->ptPath;
			PathSetType(hPath, 14);
			PathCompute(hPath, ptNew);
		}
		MissileSetScratchSecond(ptMissile, 0);
	}
	else
		MissileSetScratchSecond(ptMissile, nCount + 1);
	MissileUpdateDefault(ptMissile);
}

static BOOL __fastcall MissileOnHitDisc591(UNIT *ptMissile, UNIT *ptTarget)
{
	int nX;
	int nY;

	if (!ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		MissileSpawnOnDisc(ptMissile, nX, nY, 10, 591, 20);
		return TRUE;
	}
	return FALSE;
}

static void __fastcall MissileUpdateWander(UNIT *ptMissile)
{
	D2SEED *hRand;
	PATH *hPath;
	DWORD dwDir;
	int nDirX;
	int nDirY;
	int nDX;
	int nDY;

	if ((int)MissileCalcRangeUsed(ptMissile) % 3 == 0)
	{
		hRand = (D2SEED *)&ptMissile->tSeed;
#line 6235
		D2ASSERT(hRand);
		SeedSet(hRand, MissileGetScratchFirst(ptMissile));
		dwDir = MissileGetScratchSecond(ptMissile);
		nDirX = (short)dwDir;
		nDirY = (short)(dwDir >> 16);
		if (SeedRand(hRand, 2))
		{
			nDX = -nDirY;
			nDY = nDirX;
		}
		else
		{
			nDX = nDirY;
			nDY = -nDirX;
		}
		nDX = (nDX + nDirX * 4) / 4;
		nDY = (nDY + nDirY * 4) / 4;
		if (!nDX)
			nDX = 1;
		if (!nDY)
			nDY = 1;
		hPath = ptMissile->ptPath;
#line 6263
		D2ASSERT(hPath);
		PathSetTargetCoord(hPath, (int)D2CommonUnitGetX(ptMissile) + nDX, (int)D2CommonUnitGetY(ptMissile) + nDY);
		PathCompute(hPath, ptMissile);
		MissileSetScratchFirst(ptMissile, SeedGetLow(&ptMissile->tSeed));
		MissileSetScratchSecond(ptMissile, ((nDY & 65535) << 16) + (nDX & 65535));
	}
	MissileUpdateDefault(ptMissile);
}

static void __fastcall MissileUpdateCircleEveryOther(UNIT *ptMissile)
{
	PATH *hPath;
	int nX;
	int nY;
	int nDX;
	int nDY;

	if ((int)MissileCalcRangeUsed(ptMissile) % 2 == 0)
	{
		hPath = ptMissile->ptPath;
		nX = (int)D2CommonUnitGetX(ptMissile);
		nY = (int)D2CommonUnitGetY(ptMissile);
		nDX = nX - (int)MissileGetScratchFirst(ptMissile);
		nDY = nY - (int)MissileGetScratchSecond(ptMissile);
		PathSetTargetCoord(hPath, nX + nDY, nY - nDX);
		PathCompute(hPath, ptMissile);
	}
	MissileUpdateDefault(ptMissile);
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
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwClass);
#line 6985
	D2ASSERT(ptStats);
	if (ptStats->Flicker)
	{
		ptStats2 = (MISSILESTXT *)MissileTblsGetMissile(ptUnit->dwClassId);
		if (!(ptUnit->nAnimPos & 768))
		{
			dwLight = ptUnit->field_84;
			if (dwLight && DLightMapGetRadius((LIGHT *)dwLight) >= (int)ptStats2->Light && ptStats2->Param1 > 0)
			{
				dwRand = SeedRand(&ptUnit->tSeed, ptStats2->Param1);
				DLightMapSetRadius((LIGHT *)dwLight, ptStats2->Light + dwRand);
			}
		}
	}
	dwRoom = UnitGetPathRoom(ptUnit);
	dwY = D2CommonUnitGetY(ptUnit);

	if (DungeonRoomIsTown(D2CommonDungeonFindRoomGame(dwRoom, D2CommonUnitGetX(ptUnit), dwY)))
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

	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptMissile->dwClassId);
#line 7007
	D2ASSERT(ptStats);
	if ((int)MissileCalcRangeUsed(ptMissile) > (int)ptStats->InitSteps)
		ptMissile->dwFlags &= ~262144;
	if (!ParticleTestActive(ptMissile))
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (!ptStats->LoopAnim)
	{
		if (!UnitTestAnimComplete(ptMissile))
			UnitStepAnimPos(ptMissile);
	}
	else
	{
		if (ptStats->SubLoop)
		{
			nSubStop = ptStats->SubStop;
			if ((int)MissileGetRangeLeft(ptMissile) > (int)ptStats->AnimLen - nSubStop + 1)
				UnitStepAnimPosTo(ptMissile, ptStats->SubStart, nSubStop);
			else
				UnitStepAnimPos(ptMissile);
		}
		else
			UnitStepAnimPos(ptMissile);
	}
	hPath = ptMissile->ptPath;
	if (PathGetVelocity(hPath))
		StepUnitWalk(ptMissile, GameGetWalkStepArg());
	MissileSetRangeLeft(ptMissile, MissileGetRangeLeft(ptMissile) - 1);
	if ((int)MissileGetRangeLeft(ptMissile) <= 0)
	{
		ClientKillMissile(ptMissile, NULL, FALSE);
		return;
	}
	dwMode = ptMissile->dwMode;
	if (!dwMode)
		return;

	if ((int)MissileGetRangeLeft(ptMissile) > ((int)MissileGetActivateAt(ptMissile)))
		return;
	dwHit = PathGetLineOfSightRaw((DWORD)hPath);
	if (dwHit & 5)
	{
		ClientKillMissile(ptMissile, NULL, TRUE);
		return;
	}
	if (dwMode == 6 || !ptStats->ClientCol || !(WORD)dwHit)
		return;
	nPoints = (int)PathGetSavedSteps(hPath, &pwPoints);
	dwRoom = UnitGetPathRoom(ptMissile);
	for (i = 0; i < nPoints; i++)
	{
		pwPoint = pwPoints + i * 2;
		dwSize = UnitGetSizeX(ptMissile);
		ptHit = (UNIT *)UnitUtilFindUnitAtPoint(dwRoom, pwPoint[0], pwPoint[1], sgtMissileData.sgatCollide[dwMode].pfnCollide, dwSize);
		if (ptHit && !UnitIsDead(ptHit))
		{
			ClientKillMissile(ptMissile, ptHit, FALSE);
			return;
		}
	}
}

static __inline DWORD MissileSpendPierce(UNIT *ptMissile)
{
	DWORD dwResult;
	MISSILESTXT *ptOwn;
	DWORD dwPierce;

	dwResult = 3;
	ptOwn = (MISSILESTXT *)MissileTblsGetMissile(MissileGetClassId(ptMissile));
	if (!ptOwn->Pierce)
		return dwResult;
	dwPierce = MissileGetIndexedByteRaw((DWORD)ptMissile, 1);
	if (dwPierce)
	{
		dwResult = 2;
		MissileSetIndexedByte(ptMissile, 1, dwPierce - 1);
	}
	return dwResult;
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
	DWORD hList;
	PFNMHIT pfnHit;
	int nLevel;
	UNIT *ptMaker;
	DWORD dwSound;
	DWORD dwLight;

	nClass = (int)ptMissile->dwClassId;
	dwNext = sgtMissileData.sgatMissileFns[nClass].dwNext;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(nClass);
	dwEnd = 3;
	ptOwner = UnitFindReferenced(ptMissile);
	ptNew = NULL;
	if (!ptMissile || !ptStats || nClass < 0 || nClass >= 644)
		return NULL;

	if (ptTarget)
	{
		if (ptStats->NextHit && StatsGetState(ptTarget, 86))
			return NULL;
		if (MissileTestLastCollideUnit(ptMissile, ptTarget))
			return NULL;
		MissileSetLastCollideUnit(ptMissile, ptTarget);
		if (!(ptTarget->dwFlags0 & 4))
			return NULL;
		if (ptOwner && !UnitTestSelectEnemy(ptOwner, ptTarget) && !ptStats->CollideFriend)
			return NULL;
	}
	if (ptOwner && ptTarget && (int)ptOwner->eType >= UNIT_PLAYER && (int)ptOwner->eType <= UNIT_MONSTER && (StatsGetState(ptOwner, 69) || StatsGetTotalValue(ptOwner, 156)))
	{
		dwEnd = MissileSpendPierce(ptMissile);
	}
	if (ptTarget || fExplode || ptStats->AlwaysExplode)
	{
		if (dwEnd & 2)
		{
			if (ptStats->NextHit && ptTarget)
			{
				hList = StatsAllocList(0, 2, ptStats->NextDelay, ptTarget->eType, ptTarget->dwId);
				if (hList)
				{
					StatsSetListState(hList, 86);
					StatsSetListRemoveCallback(hList, MissileOnStateEnd);
					StatsUnitLinkList(ptTarget, hList);
					D2CommonStatsUnitSetActiveStateBit(ptTarget, 86, 1);
				}
			}
			if (ptTarget && StatsGetState(ptTarget, 20))
				SkillsSorSpawnReturnFire(ptMissile, ptTarget);
			pfnHit = sgtMissileData.sgatMissileFns[nClass].pfnHit;
			if (pfnHit && !pfnHit(ptMissile, ptTarget))
				return NULL;
			if (sgtMissileData.sgatMissileFns[nClass].dwHitSound)
				SoundInstCreateOrReuse(sgtMissileData.sgatMissileFns[nClass].dwHitSound, ptMissile, 0, 0, 0);
			if (dwNext != 65535)
			{
				nLevel = (int)MissileGetLevel(ptMissile);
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
						if (ptNew->dwClassId != 146)
							PathSetFacingSmoothed(ptNew->ptPath, PathGetFacing(ptMissile->ptPath));
						else
							PathSetFacingSmoothed(ptNew->ptPath, SeedRand(&ptNew->tSeed, 64));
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
	dwLight = UnitTakeLight(ptMissile);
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
	D2CommonStatsUnitSetActiveStateBit(ptUnit, dwState, 0);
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
	DWORD dwFacing;

	nPercent = 100;
	if (!ptCreate->hSource)
		return NULL;
	ptStats = (MISSILESTXT *)MissileTblsGetMissile(ptCreate->dwMissile);
#line 7393
	D2ASSERT(ptStats);
	if (ptCreate->dwFlags & 1)
	{
		nX = ptCreate->nX;
		nY = ptCreate->nY;
	}
	else
	{
#line 7409
		D2ASSERT(ptCreate->hSpawnLocation);
		nX = (int)D2CommonUnitGetX(ptCreate->hSpawnLocation);
		nY = (int)D2CommonUnitGetY(ptCreate->hSpawnLocation);
	}
	if (!D2CommonDungeonFindRoomGame(UnitGetPathRoom(ptCreate->hSource), nX, nY) && !DungeonActFindRoomByPoint(ghAct, nX, nY))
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
	if (ptStats->CanSlow && ptCreate->hSource && StatsGetState(ptCreate->hSource, 87))
	{
		hList = StatsFindListByState(ptCreate->hSource, 87);
		if (hList)
		{
			nPercent = (int)StatsListGetValueA(hList, 161);
			nVel = nVel * nPercent / 100;
		}
	}
	if (nVel)
	{
		nVel = nVel * 75 / 100;
		if (nVel)
		{
			if (!ptCreate->hTarget && nTargetX == nX && nTargetY == nY)
				SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
			else if (ptCreate->hTarget && ptCreate->hSource && ptCreate->hTarget != ptCreate->hSource)
			{
				nAtX = (int)D2CommonUnitGetX(ptCreate->hTarget);
				if (nAtX == (int)D2CommonUnitGetX(ptCreate->hSource))
				{
					nAtY = (int)D2CommonUnitGetY(ptCreate->hTarget);
					if (nAtY == (int)D2CommonUnitGetY(ptCreate->hSource))
					{
						SkillsCalcAheadPosition(ptCreate->hSource, &nTargetX, &nTargetY);
						ptCreate->hTarget = NULL;
					}
				}
			}
			nAtX = nTargetX;
			nAtY = nTargetY;
			if (ptCreate->hTarget)
			{
				nAtX = (int)D2CommonUnitGetX(ptCreate->hTarget);
				nAtY = (int)D2CommonUnitGetY(ptCreate->hTarget);
			}
			nDelta = nAtX - nX;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
			nDelta = nAtY - nY;
			if ((nDelta < 0 ? -nDelta : nDelta) >= 100)
				return NULL;
		}
	}
	ptMissile = UnitCreateWithClientId(ptCreate->dwMissile, nX, nY, UNIT_MISSILE, 0);
	if (!ptMissile)
		return NULL;
	UnitInitModeAnim(ptMissile);
	ptMissile->nAnimLength = (DWORD)ptStats->AnimLen << 8;
	MissileSetAnimRate(ptMissile, ptStats->AnimSpeed << 4);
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
	MissileSetRange(ptMissile, nRange);
	MissileSetRangeLeft(ptMissile, nRange);
	if (ptCreate->dwFlags & 2048)
	{ nRange -= ptCreate->nActivate; MissileSetActivateAt(ptMissile, nRange); }
	else
	{ nRange -= ptStats->Activate; MissileSetActivateAt(ptMissile, nRange); }

	hPath = ptMissile->ptPath;
#line 7517
	D2ASSERT(hPath);
	PathSetVelocity(hPath, 0);
	if (ptCreate->hTarget)
		PathSetTarget(hPath, ptCreate->hTarget);
	else
		PathSetTargetCoord(hPath, nTargetX, nTargetY);
	if (nVel)
	{
		PathSetVelocity(hPath, nVel);
		PathCompute(hPath, ptMissile);
	}
	if (ptStats->InitSteps)
		ptMissile->dwFlags |= 262144;
	MissileSetLastCollideUnit(ptMissile, ptCreate->hSource);
	PathSetAccel(hPath, ptStats->Accel);
	PathSetMaxVelocity(hPath, (DWORD)ptStats->MaxVel << 8);
	if (ptCreate->dwFlags & 8192)
	{
		dwFacing = SeedRand(&ptMissile->tSeed, 64);
		PathSetFacingImmediate(ptMissile->ptPath, dwFacing);
	}
	ParticleCreateOnUnit(ptMissile);
	ParticleSetResumed(ptMissile);
	if (ptCreate->dwFlags & 1024)
	{
		dwDist = UnitUtilGetDistance(ptMissile, nTargetX, nTargetY);
		if (!dwDist)
			dwDist = 1;
		nXYVel = (DWORD)nVel << 4;
#line 7548
		D2ASSERT(nXYVel);
		dwFrames = (dwDist << 16) / nXYVel;
		MissileSetRangeLeft(ptMissile, dwFrames);
		MissileSetRange(ptMissile, dwFrames);
	}
	if (ptCreate->dwFlags & 256)
	{
		ParticleSetFall(ptMissile, ptCreate->dwFallHeight, MissileGetRange(ptMissile));
		ParticleUpdate(ptMissile);
		PathSetFacingImmediate(hPath, (BYTE)((BYTE)nTargetX + (BYTE)nTargetY) & 63);
		PathSetFacingFree(hPath, 0);
	}
	UnitSetLinkedUnit(ptMissile, ptCreate->hSource);
	MissileSetLevel(ptMissile, ptCreate->nLevel);
	ptMissile->dwFlags0 &= ~8;
	nBonus = 0;
	nPierce = 0;
	ptOwner = ptCreate->hSource;
	if (!ptOwner || ptOwner->eType == UNIT_PLAYER || ptOwner->eType == UNIT_MONSTER)
	{
		ptOwn = (MISSILESTXT *)MissileTblsGetMissile(MissileGetClassId(ptMissile));
		if (ptOwn->Pierce)
		{
			hList = StatsFindListByState(ptOwner, 69);
			if (hList)
				nBonus = (int)StatsListGetValueA(hList, 166);
			nBonus += (int)StatsGetTotalValue(ptOwner, 156);
			if (nBonus)
			{ DWORD dwSeedLow;
				DWORD dwSeedHigh;
				nChance = SkillsCalcCurveParamOne(nBonus, SKILL_PIERCE);
				ptSeed = (D2SEED *)&ptMissile->tSeed;
				UnitFindPathTarget(ptOwner);
				if (SkillsGetAimPosition(ptOwner, &dwSeedLow, &dwSeedHigh))
				{
					SeedSet(ptSeed, dwSeedHigh + dwSeedLow);
					nMax = (int)SkillsGetTypeParamThree(SKILL_PIERCE);
					while (1)
					{
						if (nPierce >= nMax)
							break;
						if ((int)SeedRand(ptSeed, 100) >= nChance)
							break;
						nPierce++;
					}
					MissileSetIndexedByte(ptMissile, 1, nPierce);
				}
			}
		}
	}
	if (sgdwMissileLightSwitch)
	{
		if (ptStats->Light || (BYTE)ptCreate->dwField4cNew)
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
			dwSound = UnitSndFindInstanceInGroup(ptCreate->hSource, 314);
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

	if (!ptUnit)
		return NULL;
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		ptOwner = ptUnit;
		break;
	case UNIT_MONSTER:
		ptOwner = ptUnit;
		break;
	default:
		ptOwner = UnitFindReferenced(ptUnit);
		break;
	}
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

UNIT * __fastcall MissileSpawnFromOwnerAtTarget(UNIT *ptUnit, DWORD dwMissile, DWORD dwLevel)
{
	CMISSILEARGS tCreate;
	UNIT *ptOwner;
	UNIT *ptTarget;
	int nX;
	int nY;

	ptOwner = ptUnit;
	if (ptUnit && ptUnit->eType != UNIT_PLAYER && ptUnit->eType != UNIT_MONSTER)
		ptOwner = UnitFindReferenced(ptUnit);
	if (!ptOwner)
		return NULL;
	ptTarget = UnitFindPathTarget(ptOwner);
	if (ptTarget)
	{
		nX = (int)D2CommonUnitGetX(ptTarget);
		nY = (int)D2CommonUnitGetY(ptTarget);
	}
	else
	{
		nX = (int)PathGetTargetXRaw((DWORD)ptOwner->ptPath);
		nY = (int)PathGetTargetYRaw((DWORD)ptOwner->ptPath);
	}
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.dwFlags = 1056;
	tCreate.hSource = ptOwner;
	tCreate.hSpawnLocation = ptUnit;
	tCreate.nDX = nX;
	tCreate.nDY = nY;
	tCreate.nLevel = (int)dwLevel;
	tCreate.dwMissile = dwMissile;
	return MissileSpawnFromArgs(&tCreate);
}
