#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UI\\SkillDesc.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
typedef int SkillDescPad01; typedef int SkillDescPad02; typedef int SkillDescPad03; typedef int SkillDescPad04; typedef int SkillDescPad05; typedef int SkillDescPad06; typedef int SkillDescPad07; typedef int SkillDescPad08; typedef int SkillDescPad09; typedef int SkillDescPad10; typedef int SkillDescPad11; typedef int SkillDescPad12; typedef int SkillDescPad13; typedef int SkillDescPad14; typedef int SkillDescPad15; typedef int SkillDescPad16; typedef int SkillDescPad17; typedef int SkillDescPad18; typedef int SkillDescPad19; typedef int SkillDescPad20; typedef int SkillDescPad21; typedef int SkillDescPad22; typedef int SkillDescPad23; typedef int SkillDescPad24; typedef int SkillDescPad25; typedef int SkillDescPad26; typedef int SkillDescPad27;
typedef void (__fastcall *PFNSKILLDESCHINT)(int nSkill, int nLevel, int nX, int nY);
typedef void (__fastcall *PFNSKILLDESCBUTTON)(int nSkill, DWORD dwColor, int nLevel, int nX, int nY);
typedef int (__fastcall *PFNSKILLDESCTEXT)(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
typedef void (__fastcall *PFNSKILLDESCDRAW)(DWORD dwSkill, DWORD dwSkillTxt, int nLevel, int nLeft, int nY, int nRight);
typedef void (__fastcall *PFNSKILLDESCNUMBERS)(DWORD dwSkill, DWORD dwSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);

struct SKILLDESC
{
 	PFNSKILLDESCBUTTON	pfnDrawButtonHint;
 	PFNSKILLDESCHINT	pfnDrawRequiredHint;
 	PFNSKILLDESCHINT	pfnDrawTreeHint;
 	PFNSKILLDESCTEXT	pfnWriteExtraText;
 	PFNSKILLDESCTEXT	pfnWriteLevelText;
 	PFNSKILLDESCDRAW	pfnDrawSheetRow;
 	PFNSKILLDESCNUMBERS	pfnCalcSheetRating;
};

struct SKILLDESCPLACE
{
 	int			nLeft;
 	int			nY;
 	int			nRight;
};

static int sgnSkillDesc10108a88 = 16;

static int sgnSkillDesc10108a8c = -6;
static int sgnSkillDesc10108a90 = 2;
static DWORD sgdwSkillDesc10142d00 = 0;
static BYTE sgbSkillDesc10142d04 = 0;
static BYTE sgbSkillDesc10142d05 = 0;

static int __fastcall UISkillDescWriteManaCost(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSeconds(WORD *pwszText, DWORD dwString, int nValue);
static int __fastcall UISkillDescWriteElementLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, DWORD dwString);
static int __fastcall UISkillDescWriteRangeLine(WORD *pwszText, int nMin, int nMax, DWORD dwEType, DWORD dwString);
static int __fastcall UISkillDescWriteDamageLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteYards(WORD *pwszText, DWORD dwString, int nValue);

static void __fastcall UISkillDescDrawElementDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescDrawKick(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawElementThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingWeapon(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescDrawLeftHandThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingLeftThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static int __fastcall UISkillDescWriteAttackSkill(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawPlainDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawElementDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteInnerSight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePercentChance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteJabHits(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteJab(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawParamSecondPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteMultipleShot(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePoisonJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSlowMissiles(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteImpale(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawParamFirstPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteIceArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteGuidedArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePenetrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteChargedStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePlagueJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteStrafe(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteImmolationArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteDopplezon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFend(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFreezingRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFreezingArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteValkyrie(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLightningStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLightningFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteWarmth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteChargedBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFrozenArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteInfernoMinMana(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawInferno(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteStaticWeakens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteStaticField(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteTelekinesis(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteNova(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIceBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBlaze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawElementPlain(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteFireBallRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteShiverArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFireWall(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteEnchant(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteChainLightning(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteGlacialRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteGlacialSpike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteMeteor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteThunderStorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteEnergyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBlizzard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteChillingArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFireMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHydra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteMasteryPercent(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteDamageTaken(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCurse(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteTeeth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBoneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSkeletonMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSkeletonStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteRaiseSkeleton(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCurseDivided(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteTargetDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePoisonDagger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCorpseDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCorpseExplosion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteClayGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIronMaiden(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBoneWallPrison(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteGolemMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSkeletalMageLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSkeletalMage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLifeTap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePoisonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBloodGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBloodGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSummonResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIronGolemStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIronGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLowerResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBoneSpirit(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFireGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFireGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteReviveDuration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteRevive(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSacrificeSelf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSacrifice(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSmite(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawSmite(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteMight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWritePrayer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteResistAura(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHolyBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHolyFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteThorns(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteDefiance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteZeal(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCharge(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBlessedAim(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteCleansing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteVengeanceBonus(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteVengeance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawVengeance(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteConcentration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHolyFreeze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteVigor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteConversion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHolyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHolyShock(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteSanctuary(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteMeditation(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFistOfTheHeavens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFanaticism(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteConviction(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteRedemption(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBash(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawBash(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteWeaponMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteHowl(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFindPotion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLeap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteDoubleSwing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteTaunt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteShout(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteStun(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteDoubleThrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawDoubleThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteIncreasedStamina(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFindItem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteLeapAttack(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteConcentrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIronSkin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBattleCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteFrenzy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteIncreasedSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBattleOrders(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteGrimWard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteWhirlwind(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBerserk(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static void __fastcall UISkillDescDrawBerserk(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingBerserk(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static int __fastcall UISkillDescWriteNaturalResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteWarCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteBattleCommand(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);

static SKILLDESC sgatSkillDesc[156] =
{
	{ NULL, NULL, NULL, NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDual,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawKick, NULL },
	{ NULL, NULL, NULL, NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingThrown },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawLeftHandThrow,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingLeftThrow },
	{ NULL, NULL, NULL, NULL, NULL, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteInnerSight, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePercentChance, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteJabHits, (PFNSKILLDESCTEXT)UISkillDescWriteJab,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMultipleShot,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePercentChance, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePoisonJavelin,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSlowMissiles, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePercentChance, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteImpale,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIceArrow,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteGuidedArrow,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePenetrate, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteChargedStrike,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePlagueJavelin,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteStrafe,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteImmolationArrow,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteDopplezon, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePercentChance, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFend,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFreezingRadius,
		(PFNSKILLDESCTEXT)UISkillDescWriteFreezingArrow, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage,
		NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteValkyrie, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePercentChance, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLightningStrike,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLightningFury,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWarmth, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteChargedBolt,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFrozenArmor, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteInfernoMinMana,
		(PFNSKILLDESCTEXT)UISkillDescWriteInferno, (PFNSKILLDESCDRAW)UISkillDescDrawInferno, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteStaticWeakens,
		(PFNSKILLDESCTEXT)UISkillDescWriteStaticField, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteTelekinesis,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteNova,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIceBlast,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBlaze,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFireBallRadius,
		(PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteNova,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteShiverArmor,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFireWall,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteEnchant, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteChainLightning,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteManaCost, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteGlacialRadius,
		(PFNSKILLDESCTEXT)UISkillDescWriteGlacialSpike, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage,
		NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMeteor,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteThunderStorm,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteEnergyShield, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBlizzard,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteChillingArmor,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFireMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHydra, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMasteryPercent, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMasteryPercent, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteDamageTaken,
		(PFNSKILLDESCTEXT)UISkillDescWriteCurse, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteTeeth,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBoneArmor, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSkeletonMastery, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSkeletonStats,
		(PFNSKILLDESCTEXT)UISkillDescWriteRaiseSkeleton, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCurseDivided, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteTargetDamage,
		(PFNSKILLDESCTEXT)UISkillDescWriteCurse, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePoisonDagger,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCorpseDamage,
		(PFNSKILLDESCTEXT)UISkillDescWriteCorpseExplosion, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteClayGolem, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIronMaiden, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCurse, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBoneWallPrison, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteGolemMastery, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSkeletalMageLife,
		(PFNSKILLDESCTEXT)UISkillDescWriteSkeletalMage, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCurseDivided, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLifeTap, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePoisonDamage,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBloodGolemLife,
		(PFNSKILLDESCTEXT)UISkillDescWriteBloodGolem, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCurseDivided, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCurse, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBoneWallPrison, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSummonResist, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIronGolemStats,
		(PFNSKILLDESCTEXT)UISkillDescWriteIronGolem, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLowerResist, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePoisonDamage,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBoneSpirit,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFireGolemLife,
		(PFNSKILLDESCTEXT)UISkillDescWriteFireGolem, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteReviveDuration,
		(PFNSKILLDESCTEXT)UISkillDescWriteRevive, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSacrificeSelf,
		(PFNSKILLDESCTEXT)UISkillDescWriteSacrifice, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSmite, (PFNSKILLDESCDRAW)UISkillDescDrawSmite,
		NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMight, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWritePrayer, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteResistAura, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHolyBolt,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHolyFire,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteThorns, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteDefiance, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteResistAura, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteZeal,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCharge,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBlessedAim, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteCleansing, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteResistAura, NULL, NULL },
	{ NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteVengeanceBonus,
		(PFNSKILLDESCTEXT)UISkillDescWriteVengeance, (PFNSKILLDESCDRAW)UISkillDescDrawVengeance,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteAttackSkill,
		(PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteConcentration, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHolyFreeze, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteVigor, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteConversion,
		(PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHolyShield, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHolyShock,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteSanctuary,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteMeditation, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFistOfTheHeavens,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFanaticism, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteConviction, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteRedemption, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteResistAura, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBash, (PFNSKILLDESCDRAW)UISkillDescDrawBash,
		(PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteHowl, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFindPotion, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLeap, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteDoubleSwing,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWeaponMastery, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteTaunt, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteShout, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteStun,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteDoubleThrow,
		(PFNSKILLDESCDRAW)UISkillDescDrawDoubleThrow, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIncreasedStamina, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFindItem, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteLeapAttack,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteConcentrate,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIronSkin, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBattleCry, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteFrenzy,
		(PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteIncreasedSpeed, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBattleOrders, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteGrimWard, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWhirlwind,
		(PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBerserk,
		(PFNSKILLDESCDRAW)UISkillDescDrawBerserk, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingBerserk },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteNaturalResist, NULL, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteWarCry,
		(PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ NULL, NULL, NULL, NULL, (PFNSKILLDESCTEXT)UISkillDescWriteBattleCommand, NULL, NULL },
};

static int sgnSkillDescCount = 156;
static struct
{
	SKILLDESCPLACE atSkillDescSheet[12];
} sgtSkillDescSheetBlock =
{
	{
		{ 162, 93, 258 },
		{ 162, 101, 258 },
		{ 263, 98, 307 },
		{ 162, 160, 270 },
		{ 162, 163, 270 },
		{ 270, 160, 310 },
		{ 162, 117, 258 },
		{ 162, 125, 258 },
		{ 263, 122, 307 },
		{ 162, 184, 270 },
		{ 162, 187, 270 },
		{ 270, 184, 310 },
	},
};
typedef SKILLDESCPLACE T_sgatSkillDescSheet[12];
#define sgatSkillDescSheet (*(T_sgatSkillDescSheet *)((BYTE *)&sgtSkillDescSheetBlock + 0))

#define SKILLDESC_STRING(nSkill)	((nSkill) < 156 ? (nSkill) * 4 + 4373 \
	: (nSkill) >= 217 && (nSkill) <= 220 ? (nSkill) * 4 + 4129 : 4373)

static BOOL __fastcall UISkillDescHasClassSkill(void);

struct SKILLDESCDIFFICULTY
{
 	BYTE		unobserved_00[28];
 	int			nMonsterAICurseDivisor;
};

static inline int UISkillDescCurseLength(int nLength)
{
	const SKILLDESCDIFFICULTY *ptDifficultyLevel;
	BYTE bDifficulty;

	bDifficulty = GameGetDifficulty();
	ptDifficultyLevel = (const SKILLDESCDIFFICULTY *)DataTblsGetDifficultyLevel(bDifficulty);
#line 118
	D2ASSERT(ptDifficultyLevel->nMonsterAICurseDivisor);
	return nLength / ptDifficultyLevel->nMonsterAICurseDivisor;
}

static inline int UISkillDescWriteLabelNumber(WORD *pwszText, DWORD dwLabel, int nValue, BOOL bSigned)
{
	Unicode wszNumber[32];
	char szNumber[32];

	if (!nValue)
		return 0;
	if (bSigned && nValue >= 0)
		wsprintfA(szNumber, "+%d", nValue);
	else
		wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwLabel));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static inline int UISkillDescWriteNumberLabel(WORD *pwszText, DWORD dwLabel, int nValue, BOOL bSigned)
{
	Unicode wszNumber[32];
	char szNumber[32];

	if (!nValue)
		return 0;
	if (bSigned && nValue >= 0)
		wsprintfA(szNumber, "+%d", nValue);
	else
		wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwLabel));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static inline int UISkillDescWriteLabelNumberUnit(WORD *pwszText, DWORD dwLabel, int nValue, DWORD dwUnit, BOOL bSigned)
{
	Unicode wszNumber[32];
	char szNumber[32];

	if (!nValue)
		return 0;
	if (bSigned && nValue >= 0)
		wsprintfA(szNumber, "+%d", nValue);
	else
		wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwLabel));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwUnit));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static inline int UISkillDescWriteLabelNumberPerTarget(WORD *pwszText, DWORD dwLabel, int nValue)
{
	Unicode wszNumber[32];
	char szNumber[32];

	if (!nValue)
		return 0;
	if (nValue >= 0)
		wsprintfA(szNumber, "+%d", nValue);
	else
		wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwLabel));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4275));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4314));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static inline int UISkillDescWriteElementLength(WORD *pwszText, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	Unicode wszNumber[32];
	int nLength;
	DWORD dwString;
	int nLine;

	nLine = 0;
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	if (nLength)
	{
		switch (ptSkillTxt->EType)
		{
		case 4:
			dwString = 4265;
			break;
		case 5:
			dwString = 4266;
			break;
		default:
			return 0;
		}
		nLine = UISkillDescWriteSeconds(pwszText, dwString, nLength);
	}
	return nLine;
}

static int __fastcall UISkillDescWriteManaCost(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szTenths[32];
	UNIT *ptPlayer;
	int nLevelMana;
	int nMana;
	int nTenth;

	Unicode wszTenths[32];
	ptPlayer = UnitGetPlayer();
	if (!ptSkillTxt->mana && !ptSkillTxt->lvlmana)
		return 0;
	nLevelMana = ptSkillTxt->lvlmana << ptSkillTxt->manashift;
	nMana = ((nLevel - 1) * ptSkillTxt->lvlmana + ptSkillTxt->mana) << ptSkillTxt->manashift;
	if (nMana && StatsGetState(ptPlayer, 72) && ptSkillTxt->skillpage == 2)
		nMana += SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 63), 1), SKILL_LIGHTNING_MASTERY) * nMana / -100;
	if (nSkill != 6)
	{
		if (nMana < 256)
			nMana = 256;
	}
	else if (nMana < 0)
		nMana = 0;
	if (ptSkillTxt->manashift != 8 && nLevelMana <= 256 && nMana <= 3072)
	{
		nTenth = nMana % 256 * 10 / 256;
		nMana /= 256;
		if (nTenth)
		{
			wsprintfA(szTenths, "%d.%d", nMana, nTenth);
			D2LangUnicodetoUnicode(wszTenths, szTenths, 32);
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4255));
			D2LangUnicodestrcat(pwszText, wszTenths);
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
			return 1;
		}
		return UISkillDescWriteLabelNumber(pwszText, 4255, nMana, FALSE);
	}
	nMana >>= 8;
	return UISkillDescWriteLabelNumber(pwszText, 4255, nMana, FALSE);
}

static const int sgaanSkillDescDamageStats[4][2] =
{
	{ 48, 49 }, { 50, 51 }, { 54, 55 }, { 52, 53 },
};

void __fastcall UISkillDescDrawTwoTexts(const WORD *pwszFirst, const WORD *pwszSecond, int nLeft, int nY, int nRight, DWORD dwFirstColor, DWORD dwSecondColor)
{
	D2WinFontSet(6);
	if (!sgbSkillDesc10142d04)
	{
		if (StrGetUseLanguage() >= 6 && StrGetUseLanguage() <= 9)
			sgnSkillDesc10108a8c = -7;
		else
			sgnSkillDesc10108a8c = -6;
		sgbSkillDesc10142d04 = 1;
	}
	UICharDrawTextCentered(nLeft, sgnSkillDesc10108a8c + nY, nRight, pwszFirst, dwFirstColor);
	UICharDrawTextCentered(nLeft, sgnSkillDesc10108a90 + nY, nRight, pwszSecond, dwSecondColor);
}

static void __fastcall UISkillDescCalcElementDamage(const SKILLSTXT *ptSkillTxt, int nLevel, int *pnMin, int *pnMax, DWORD *pdwColor);
static void __fastcall UISkillDescCalcWeaponDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap);
static void __fastcall UISkillDescCalcAddedDamage(int *pnMin, int *pnMax, DWORD *pdwColor, UNIT *hWeap);
static void __fastcall UISkillDescDrawMinMax(int nMin, int nMax, DWORD dwColor, int nLeft, int nY, int nRight);

static void __fastcall UISkillDescDrawElementDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nWeaponMin;
	int nWeaponMax;
	int nMin;
	int nMax;
	DWORD dwColor;
	int nSrcDam;
	const SKILLSTXT *ptRecord;
	int nPercent;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	nSrcDam = ptSkillTxt->SrcDam;
	if (!nSrcDam)
	{
		if (!hSkill)
			goto draw;
		ptRecord = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (!ptRecord)
			goto draw;
		if (ptRecord->dwSkillId == 112)
		{
			nPercent = StatsUnitGetValue(UnitGetPlayer(), 25);
			if (nPercent)
				dwColor = 3;
			nMin = nMin * (nPercent + 100) / 100;
			nMax = nMax * (nPercent + 100) / 100;
			goto draw;
		}
	}
	UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL);
	nMin += nWeaponMin * nSrcDam / 2;
	nMax += nWeaponMax * nSrcDam / 2;
draw:
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcElementDamage(const SKILLSTXT *ptSkillTxt, int nLevel, int *pnMin, int *pnMax, DWORD *pdwColor)
{
	UNIT *ptPlayer;
	int nLength;
	int nPercent;
	int nELev;

	nELev = ptSkillTxt->ELev;
	if (ptSkillTxt->EType == 5)
	{
		*pdwColor = 2;
		nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
		*pnMin = ((nLevel - 1) * ptSkillTxt->ELev + ptSkillTxt->EMin) << ptSkillTxt->HitShift;
		*pnMax = ((nLevel - 1) * ptSkillTxt->ELev + ptSkillTxt->EMax) << ptSkillTxt->HitShift;
		*pnMin = (*pnMin * nLength) >> 8;
		*pnMax = (*pnMax * nLength) >> 8;
	}
	else
	{
		*pnMin = (ptSkillTxt->EMin + (nLevel - 1) * nELev) >> (8 - ptSkillTxt->HitShift);
		*pnMax = (ptSkillTxt->EMax + (nLevel - 1) * nELev) >> (8 - ptSkillTxt->HitShift);
	}
	if (ptSkillTxt->dwSkillId == 20 || ptSkillTxt->dwSkillId == 49 || ptSkillTxt->dwSkillId == 53)
		*pnMin = 1;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		*pnMin += *pnMin * nPercent / 100;
		*pnMax += *pnMax * nPercent / 100;
	}
}

static void __fastcall UISkillDescCalcWeaponDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap)
{
	int nItem;
	UNIT *ptUnit;
	DWORD dwInventory;
	const ITEMSTXT *ptItemStats;

	nItem = 0;
#line 586
	D2WARN(hSkill);
	ptUnit = UnitGetControlUnit();
	dwInventory = ptUnit->ptInventory;
	if (!hWeap)
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	*pnMin = StatsUnitCalcMinDamage(ptUnit);
	*pnMax = StatsUnitCalcMaxDamage(ptUnit);
	if (INVENTORYTestCanEquipSlot(ptUnit, dwInventory) == 2 && hWeap)
	{
		ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(hWeap->dwClassId);
#line 599
		D2ASSERT(ptItemStats);
		*pnMin += ptItemStats->bTwoHandMinDam - ptItemStats->mindam;
		*pnMax += ptItemStats->bTwoHandMaxDam - ptItemStats->maxdam;
	}
	if (*pnMin < 1)
		*pnMin = 1;
	if (*pnMax <= *pnMin)
		*pnMax = *pnMin + 1;
	nPercent += StatsUnitGetValue(ptUnit, 25);
	nPercent += SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 0);
	if (hWeap)
	{
		if (ITEMSGetTypeStrBonus(hWeap))
			nPercent += StatsUnitGetValue(ptUnit, 0);
		if (ITEMSGetTypeDexBonus(hWeap))
			nPercent += StatsUnitGetValue(ptUnit, 2);
		nItem = (int)StatsGetTotalValue(hWeap, 111);
	}
	if (StatsUnitTestDamageRaised(ptUnit))
		*pdwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit))
		*pdwColor = 1;
	*pnMin = *pnMin * (nPercent + 100) / 100 + nItem + nBonus;
	*pnMax = *pnMax * (nPercent + 100) / 100 + nItem + nBonus;
}

static void __fastcall UISkillDescCalcAddedDamage(int *pnMin, int *pnMax, DWORD *pdwColor, UNIT *hWeap)
{
	UNIT *ptUnit;
	int nLow, nHigh;
	int nFirst, nSecond, nLength;
	int i;

	ptUnit = UnitGetControlUnit();
	for (i = 0; i < 4; i++)
	{
		nLow = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][0]);
		nHigh = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][1]);
		if (nLow >= nHigh)
			nLow = nHigh;
		*pnMin += nLow;
		*pnMax += nHigh;
	}
	nFirst = StatsUnitGetValue(ptUnit, 57);
	nSecond = StatsUnitGetValue(ptUnit, 58);
	if (nSecond)
	{
		nLength = StatsUnitGetValue(ptUnit, 59);
		*pdwColor = 2;
		*pnMin += (nLength * nFirst) >> 8;
		*pnMax += (nLength * nSecond) >> 8;
	}
	if (StatsGetState(ptUnit, 16))
	{
		if (!hWeap)
			hWeap = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
		SkillsAddListRange(ptUnit, pnMin, pnMax, 0);
	}
	if (StatsUnitTestDamageRaised(ptUnit))
		*pdwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit))
		*pdwColor = 1;
}

static void __fastcall UISkillDescDrawMinMax(int nMin, int nMax, DWORD dwColor, int nLeft, int nY, int nRight)
{
	char szNumber[32];
	int nHeight;
	int nWidth;

	Unicode wszNumber[32];
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	nWidth = 0;
	nHeight = 0;
	D2WinFontGetTextSize(wszNumber, &nWidth, &nHeight);
	nWidth = nWidth * 11 / 7;
	if (nWidth > nRight - nLeft)
	{
		D2WinFontSet(6);
		nY--;
	}
	else
		D2WinFontSet(1);
	UICharDrawTextCentered(nLeft, nY, nRight, (WORD *)wszNumber, dwColor);
}

static void __fastcall UISkillDescDrawPlainDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nWeaponMax;
	int nWeaponMin;
	int nMin, nMax;
	int nSrcDam;
	int nLevDam;
	const SKILLSTXT *ptRecord;
	int nPercent;

	nLevDam = ptSkillTxt->LevDam;
	nMin = (ptSkillTxt->MinDam + (nLevel - 1) * nLevDam) >> (8 - ptSkillTxt->HitShift);
	nMax = (ptSkillTxt->MaxDam + (nLevel - 1) * nLevDam) >> (8 - ptSkillTxt->HitShift);
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = 0;
	if (!nSrcDam)
	{
		if (!hSkill)
			goto draw;
		ptRecord = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (!ptRecord)
			goto draw;
		if (ptRecord->dwSkillId == 112)
		{
			nPercent = StatsUnitGetValue(UnitGetPlayer(), 25);
			if (nPercent)
				dwColor = 3;
			nMin = nMin * (nPercent + 100) / 100;
			nMax = nMax * (nPercent + 100) / 100;
			goto draw;
		}
	}
	UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL);
	nMin += nWeaponMin * nSrcDam / 2;
	nMax += nWeaponMax * nSrcDam / 2;
draw:
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawElementPlain(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nSrcDam;
	int nPerLevel;
	int nMin, nMax;
	UNIT *ptPlayer;
	int nPercent;
	const SKILLSTXT *ptRecord;

	nPerLevel = ptSkillTxt->ELev + ptSkillTxt->LevDam;
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = 0;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->MinDam + (nLevel - 1) * nPerLevel) << ptSkillTxt->HitShift) * 75) >> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->MaxDam + (nLevel - 1) * nPerLevel) << ptSkillTxt->HitShift) * 75) >> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	if (!nSrcDam)
	{
		if (!hSkill)
			goto draw;
		ptRecord = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (!ptRecord)
			goto draw;
		if (ptRecord->dwSkillId == 112)
		{
			nPercent = StatsUnitGetValue(UnitGetPlayer(), 25);
			if (nPercent)
				dwColor = 3;
			nMin = nMin * (nPercent + 100) / 100;
			nMax = nMax * (nPercent + 100) / 100;
			goto draw;
		}
	}
	{
		int nWeaponMin;
		int nWeaponMax;

		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL);
		nMin += nWeaponMin * nSrcDam / 2;
		nMax += nWeaponMax * nSrcDam / 2;
	}
draw:
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawInferno(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nELev;
	int nMin, nMax;
	UNIT *ptPlayer;
	int nPercent;

	nELev = ptSkillTxt->ELev;
	nMin = (((ptSkillTxt->EMin + (nLevel - 1) * nELev) << ptSkillTxt->HitShift) * 25) >> 8;
	nMax = (((ptSkillTxt->EMax + (nLevel - 1) * nELev) << ptSkillTxt->HitShift) * 25) >> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	UISkillDescDrawMinMax(nMin, nMax, 0, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcAttackRating(int *pnFirst, DWORD *pdwFirstColor, int nPercent, int nBonus, int nLevel, DWORD hSkill, UNIT *hWeap);

static void __fastcall UISkillDescCalcRatingWeapon(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UNIT *hWeap;

	hWeap = (UNIT *)INVENTORYFindEquippedMatch(UnitGetControlUnit()->ptInventory);
	*pnFirst = 0;
	*pdwFirstColor = 0;
	UISkillDescCalcAttackRating(pnFirst, pdwFirstColor, 0, 0, nLevel, hSkill, hWeap);
}

static void __fastcall UISkillDescCalcAttackRating(int *pnFirst, DWORD *pdwFirstColor, int nPercent, int nBonus, int nLevel, DWORD hSkill, UNIT *hWeap)
{
	UNIT *ptUnit;
	int nToHit;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwInventory;

	ptUnit = UnitGetControlUnit();
	*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
#line 734
	D2WARN(hSkill);
	if (!hWeap)
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	}
#line 741
	if (hWeap && ITEMSGetTypeDebug(hWeap) == 38)
	{
		*pnFirst = 0;
		*pdwFirstColor = 0;
	}
	nToHit = SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 1);
	nToHit += (int)StatsGetTotalValue(ptUnit, 119);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (SkillsGetNodeRangeForUnit(ptUnit, hSkill) == 2 && StatsGetState(ptUnit, 67))
		nToHit += SkillsCalcParamOneByLevel(SKILL_PENETRATE, SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, 23), 1));
	*pnFirst = (ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit + nToHit) * *pnFirst / 100
		+ *pnFirst;
	*pdwFirstColor = 0;
	if (StatsUnitTestToHitRaised(ptUnit))
		*pdwFirstColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit))
		*pdwFirstColor = 1;
}

static void __fastcall UISkillDescCalcThrownAttackRating(int *pnFirst, DWORD *pdwFirstColor, int nPercent, int nBonus, int nLevel, DWORD hSkill, UNIT *hWeap)
{
	UNIT *ptUnit;
	int nToHit;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwInventory;

	ptUnit = UnitGetPlayer();
	*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
	nToHit = 0;
#line 773
	D2WARN(hSkill);
	if (!hWeap)
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	}
#line 780
	if (hWeap && ITEMSGetTypeDebug(hWeap) == 38)
	{
		*pnFirst = 0;
		*pdwFirstColor = 0;
	}
	if (StatsGetState(ptUnit, 78))
		nToHit = SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 1);
	nToHit += (int)StatsGetTotalValue(ptUnit, 119);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (SkillsGetNodeRangeForUnit(ptUnit, hSkill) == 2 && StatsGetState(ptUnit, 67))
		nToHit += SkillsCalcParamOneByLevel(SKILL_PENETRATE, SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, 23), 1));
	*pnFirst = (ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit + nToHit) * *pnFirst / 100
		+ *pnFirst;
	*pdwFirstColor = 0;
	if (StatsUnitTestToHitRaised(ptUnit))
		*pdwFirstColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit))
		*pdwFirstColor = 1;
}

static void __fastcall UISkillDescCalcRatingThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *hWeap;

	ptPlayer = UnitGetPlayer();
	dwInventory = ptPlayer->ptInventory;
	hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	*pnFirst = 0;
	*pdwFirstColor = 0;
	UISkillDescCalcThrownAttackRating(pnFirst, pdwFirstColor, 0, 0, nLevel, hSkill, hWeap);
}

static void __fastcall UISkillDescCalcWeaponTotal(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap);
typedef void (__fastcall *PFNSKILLDESCDAMAGE)(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap);
static void __fastcall UISkillDescDrawWeaponPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus, int nLeft, int nY, int nRight);

static void __fastcall UISkillDescDrawElementDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin;
	int nMax;
	DWORD dwColor;
	int nSrcDam;
	const SKILLSTXT *ptRecord;
	int nPercent;

	if (UnitIsBarbarian(UnitGetControlUnit()))
	{
		UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, 0, 0, nLeft, nY, nRight);
		return;
	}
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	nSrcDam = ptSkillTxt->SrcDam;
	if (!nSrcDam)
	{
		if (!hSkill)
			goto draw;
		ptRecord = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (!ptRecord)
			goto draw;
		if (ptRecord->dwSkillId == 112)
		{
			nPercent = StatsUnitGetValue(UnitGetPlayer(), 25);
			if (nPercent)
				dwColor = 3;
			nMin = nMin * (nPercent + 100) / 100;
			nMax = nMax * (nPercent + 100) / 100;
			goto draw;
		}
	}
	{
		int nWeaponMin;
		int nWeaponMax;

		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL);
		nMin += nWeaponMin * nSrcDam / 2;
		nMax += nWeaponMax * nSrcDam / 2;
	}
draw:
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcWeaponTotal(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap)
{
	UISkillDescCalcWeaponDamage(pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, hWeap);
	UISkillDescCalcAddedDamage(pnMin, pnMax, pdwColor, hWeap);
}

static BOOL __fastcall UISkillDescCalcWeaponPair(int *pnMin, int *pnMax, DWORD *pdwColor, int *pnSecondMin, int *pnSecondMax, DWORD *pdwSecondColor, DWORD hSkill, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus);

static void __fastcall UISkillDescDrawWeaponPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus, int nLeft, int nY, int nRight)
{
	char szNumber[32];
	int nElementMin;
	int nElementMax;
	int nMin;
	int nSecondMin;
	DWORD dwSecondColor;
	DWORD dwColor;
	int nMax;
	int nSecondMax;
	int nSrcDam;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	nSecondMin = 0;
	nSecondMax = 0;
	dwSecondColor = 0;
	nElementMin = 0;
	nElementMax = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nElementMin, &nElementMax, &dwColor);
	dwSecondColor = dwColor;
	nSrcDam = ptSkillTxt->SrcDam;
#line 1162
	D2ASSERT(pfnDamageCallback);
	UISkillDescCalcWeaponPair(&nMin, &nMax, &dwColor, &nSecondMin, &nSecondMax, &dwSecondColor, hSkill, pfnDamageCallback, nPercent, nBonus);
	if (nMin && nMax)
	{
		nMin = nElementMin + nSrcDam * nMin / 2;
		nMax = nSrcDam * nMax / 2 + nElementMax;
	}
	if (nSecondMin && nSecondMax)
	{
		nSecondMin = nElementMin + nSrcDam * nSecondMin / 2;
		nSecondMax = nSrcDam * nSecondMax / 2 + nElementMax;
	}
	if (!nMin && !nMax)
	{
		UISkillDescDrawMinMax(nSecondMin, nSecondMax, dwSecondColor, nLeft, nY, nRight);
		return;
	}
	if (!nSecondMin && !nSecondMax)
	{
		UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
		return;
	}
	Unicode wszFirst[32];
	Unicode wszSecond[32];
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszFirst, szNumber, 32);
	if (nSecondMin == nSecondMax)
		wsprintfA(szNumber, "%d-%d", nSecondMin);
	else
		wsprintfA(szNumber, "%d-%d", nSecondMin, nSecondMax);
	D2LangUnicodetoUnicode(wszSecond, szNumber, 32);
	UISkillDescDrawTwoTexts((const WORD *)wszFirst, (const WORD *)wszSecond, nLeft, nY, nRight, dwColor, dwSecondColor);
}

static UNIT * __fastcall UISkillDescSelectOtherWeapon(UNIT *ptUnit);
static UNIT * __fastcall UISkillDescRestoreWeapon(UNIT *ptUnit);

static BOOL __fastcall UISkillDescCalcWeaponPair(int *pnMin, int *pnMax, DWORD *pdwColor, int *pnSecondMin, int *pnSecondMax, DWORD *pdwSecondColor, DWORD hSkill, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus)
{
	UNIT *ptPlayer;
	DWORD dwInventory;
	UNIT *ptFirst, *ptSecond;
	UNIT *hWeap;

	ptPlayer = UnitGetPlayer();
	if (!UnitIsBarbarian(ptPlayer))
		return FALSE;
	dwInventory = ptPlayer->ptInventory;
	ptFirst = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
	if (!D2CommonITEMSTestEffectsActive(ptFirst))
		ptFirst = NULL;
	ptSecond = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
	if (!D2CommonITEMSTestEffectsActive(ptSecond))
		ptSecond = NULL;
#line 916
	if (ptFirst && ptSecond && ITEMSGetTypeDebug(ptFirst) != 38)
	{
		if (ITEMSGetTypeDebug(ptSecond) == 38)
			ptSecond = NULL;
		if (ptFirst && ptSecond)
		{
			hWeap = UISkillDescSelectOtherWeapon(ptPlayer);
			if (hWeap)
				pfnDamageCallback(pnSecondMin, pnSecondMax, pdwSecondColor, nPercent, nBonus, hSkill, hWeap);
			else
			{
				*pnSecondMin = 0;
				*pnSecondMax = 0;
			}
			hWeap = UISkillDescRestoreWeapon(ptPlayer);
			if (hWeap)
				pfnDamageCallback(pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, hWeap);
			else
			{
				*pnMin = 0;
				*pnMax = 0;
			}
			return TRUE;
		}
	}
	pfnDamageCallback(pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, NULL);
	return FALSE;
}

static UNIT * __fastcall UISkillDescSelectOtherWeapon(UNIT *ptUnit)
{
	DWORD dwInventory;
	UNIT *hWeap;
	UNIT *hSecondary;

	if (UnitIsBarbarian(ptUnit))
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
		if (hWeap)
		{
			if (D2CommonITEMSGetCategory(hWeap) == 4)
				hSecondary = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
			else
				hSecondary = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
#line 823
			D2ASSERT(hSecondary);
			if (D2CommonITEMSIsWeapon(hSecondary))
			{
				if (D2CommonITEMSTestEffectsActive(hWeap))
				{
					StatsUnitRemoveDye(ptUnit, hWeap);
					StatsUnitApplyDye(ptUnit, hWeap, 0);
				}
				if (D2CommonITEMSTestEffectsActive(hSecondary))
				{
					StatsUnitRemoveDye(ptUnit, hSecondary);
					StatsUnitApplyDye(ptUnit, hSecondary, 1);
					return hSecondary;
				}
			}
		}
	}
	return NULL;
}

static UNIT * __fastcall UISkillDescRestoreWeapon(UNIT *ptUnit)
{
	DWORD dwInventory;
	UNIT *hWeap;
	UNIT *hSecondary;

	if (UnitIsBarbarian(ptUnit))
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
		if (hWeap)
		{
			if (D2CommonITEMSGetCategory(hWeap) == 4)
				hSecondary = (UNIT *)INVENTORYGetLocSlot(dwInventory, 5);
			else
				hSecondary = (UNIT *)INVENTORYGetLocSlot(dwInventory, 4);
#line 863
			D2ASSERT(hSecondary);
			if (D2CommonITEMSIsWeapon(hSecondary))
			{
				if (D2CommonITEMSTestEffectsActive(hSecondary))
				{
					StatsUnitRemoveDye(ptUnit, hSecondary);
					StatsUnitApplyDye(ptUnit, hSecondary, 0);
				}
				if (!D2CommonITEMSTestEffectsActive(hWeap))
					return NULL;
				StatsUnitRemoveDye(ptUnit, hWeap);
				StatsUnitApplyDye(ptUnit, hWeap, 1);
			}
		}
		return hWeap;
	}
	return NULL;
}

static void __fastcall UISkillDescCalcRatingPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UNIT *hWeap;

	if (UnitIsBarbarian(UnitGetControlUnit()))
	{
		UISkillDescCalcWeaponPair(pnFirst, (int *)pdwFirstColor, NULL, pnSecond, (int *)pdwSecondColor, NULL, hSkill, (PFNSKILLDESCDAMAGE)UISkillDescCalcAttackRating, 0, nLevel);
		return;
	}
	hWeap = (UNIT *)INVENTORYFindEquippedMatch(UnitGetControlUnit()->ptInventory);
	*pnFirst = 0;
	*pdwFirstColor = 0;
	UISkillDescCalcAttackRating(pnFirst, pdwFirstColor, 0, 0, nLevel, hSkill, hWeap);
}

static void __fastcall UISkillDescDrawKick(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *ptUnit;
	int nDamage;

	ptUnit = UnitGetControlUnit();
	nDamage = ptSkillTxt->MinDam << (ptSkillTxt->HitShift - 8);
	nDamage += (int)StatsGetTotalValue(ptUnit, 137);
	UISkillDescDrawMinMax(nDamage, nDamage, 0, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcThrownDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap);

static void __fastcall UISkillDescDrawElementThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nWeaponMin;
	int nWeaponMax;
	DWORD dwColor;
	int nMax;
	int nMin;
	int nSrcDam;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	nSrcDam = ptSkillTxt->SrcDam;
	UISkillDescCalcThrownDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL);
	nMin += nWeaponMin * nSrcDam / 2;
	nMax += nWeaponMax * nSrcDam / 2;
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcThrownDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap)
{
	UNIT *ptUnit;
	const MISSILESTXT *ptMissile;
	int nMin, nMax;
	int nRaise;

	*pnMin = 0;
	*pnMax = 0;
	nRaise = 0;
	ptUnit = UnitGetControlUnit();
	if (!hWeap)
	{
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
#line 1263
		D2WARN(hWeap);
	}
	if (!ITEMSGetTypeThrowable(hWeap))
		return;
	if (ITEMSGetTypeDebug(hWeap) == 38)
	{
		ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(ITEMSGetTypeMissileType(hWeap));
		nMin = ptMissile->EMin;
		nMax = ptMissile->EMax;
		if (ptMissile->EType == 5)
		{
			nMin *= ptMissile->ELen;
			nMax *= ptMissile->ELen;
			*pdwColor = 2;
		}
		*pnMin = (nMin << ptMissile->HitShift) >> 8;
		*pnMax = (nMax << ptMissile->HitShift) >> 8;
		return;
	}
	if (ITEMSGetTypeStrBonus(hWeap))
		nRaise = StatsUnitGetValue(ptUnit, 0);
	if (ITEMSGetTypeDexBonus(hWeap))
		nRaise += StatsUnitGetValue(ptUnit, 2);
	if (StatsGetState(ptUnit, 78))
		nRaise += SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 0);
	*pnMin = (int)StatsGetTotalValue(hWeap, 159);
	*pnMax = (int)StatsGetTotalValue(hWeap, 160);
	*pnMin = *pnMin * nRaise / 100 + *pnMin;
	*pnMax = *pnMax * nRaise / 100 + *pnMax;
	if (StatsGetState(ptUnit, 16))
		*pdwColor = 3;
	SkillsAddListRange(ptUnit, pnMin, pnMax, 1);
}

static void __fastcall UISkillDescDrawLeftHandThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin;
	int nMax;
	DWORD dwColor;
	UNIT *ptUnit;
	UNIT *hWeap;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	ptUnit = UnitGetControlUnit();
	hWeap = UISkillDescSelectOtherWeapon(ptUnit);
	if (!hWeap)
		return;
	UISkillDescCalcThrownDamage(&nMin, &nMax, &dwColor, 0, 0, hSkill, hWeap);
	UISkillDescRestoreWeapon(ptUnit);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcRatingLeftThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	UISkillDescCalcWeaponPair(pnFirst, (int *)pdwFirstColor, NULL, pnSecond, (int *)pdwSecondColor, NULL, hSkill, (PFNSKILLDESCDAMAGE)UISkillDescCalcAttackRating, 0, nLevel);
	*pnFirst = *pnSecond;
	*pdwFirstColor = *pdwSecondColor;
	*pnSecond = 0;
	*pdwSecondColor = 0;
}

static void __fastcall UISkillDescDrawDoubleThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcThrownDamage, 0, 0, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawParamFirstPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
#line 1369
	nPercent = SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawParamSecondPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
#line 1380
	nPercent = SkillsCalcParamThreeByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawBash(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nBonus;
	int nPercent;

	dwColor = 0;
#line 1393
	nBonus = SkillsCalcParamThreeByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
#line 1392
	nPercent = SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, nBonus, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawBerserk(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
	nPercent = SkillsGetDifficultyTableEntry(nLevel, 152, 0) << 1;
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcRatingBerserk(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor)
{
	int nFirst;

	UISkillDescCalcAttackRating(pnFirst, pdwFirstColor, 0, 0, nLevel, hSkill, NULL);
	nFirst = *pnFirst;
	*pnFirst = ((SkillsGetDifficultyTableEntry(nLevel, 152, 1) * nFirst) << 1) / 100 + nFirst;
}

static void __fastcall UISkillDescDrawSmite(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	UNIT *ptItem;
	UNIT *ptUnit;
	const ITEMSTXT *ptItemTxt;
	int nMin, nMax;
	DWORD dwSkill;
	int nSkillLevel;
	int nPercent;

	ptUnit = UnitGetControlUnit();
	ptItem = NULL;
	if (!INVENTORYFindShieldInHands(ptUnit->ptInventory, &ptItem))
		return;
	ptItemTxt = (const ITEMSTXT *)ItemTblsGetItemStats(ptItem->dwClassId);
	nMax = ptItemTxt->maxdam;
	nMin = ptItemTxt->mindam;
	dwSkill = SkillsFindByKey(ptUnit, 117);
	if (dwSkill && StatsGetState(ptUnit, 101))
	{
		nSkillLevel = (int)SkillsCalcNodeLevel(ptUnit, dwSkill, 1);
		nMin += SkillsCalcValueA(SKILL_HOLY_SHIELD, ptUnit, nSkillLevel);
		nMax += SkillsCalcValueB(SKILL_HOLY_SHIELD, ptUnit, nSkillLevel);
	}
	dwColor = 0;
	nPercent = SkillsCalcParamThreeByLevel(SKILL_SMITE, nLevel);
	if (ITEMSGetTypeStrBonus(ptItem))
		nPercent += StatsUnitGetValue(ptUnit, 0);
	if (ITEMSGetTypeDexBonus(ptItem))
		nPercent += StatsUnitGetValue(ptUnit, 2);
	nPercent += StatsUnitGetValue(ptUnit, 25);
	if (StatsUnitTestDamageRaised(ptUnit))
		dwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit))
		dwColor = 1;
	UISkillDescDrawMinMax(nPercent * nMin / 100 + nMin, nPercent * nMax / 100 + nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawVengeance(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nMin;
	int nMax;
	UNIT *ptUnit;
	int nPercent;
	int nStatMin, nStatMax;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, 0, 0, hSkill, NULL);
	ptUnit = UnitGetControlUnit();
	nPercent = SkillsCalcParamOneByLevel(SKILL_VENGEANCE, nLevel);
	nStatMin = StatsUnitGetValue(ptUnit, 21);
	nStatMax = StatsUnitGetValue(ptUnit, 22);
	nMin += nStatMin * nPercent * 3 / 100;
	nMax += nStatMax * nPercent * 3 / 100;
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static int __fastcall UISkillDescWriteDamageLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);

static int __fastcall UISkillDescWriteAttackSkill(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteElementLength(pwszText, ptSkillTxt, nLevel);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit;
	if (nValue)
	{
		Unicode wszNumber[32];
		if (nValue >= 0)
			wsprintfA(szNumber, "+%d", nValue);
		else
			wsprintfA(szNumber, "%d", nValue);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4262));
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4275));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	return 1;
}

static int __fastcall UISkillDescWriteSeconds(WORD *pwszText, DWORD dwString, int nValue)
{
	char szNumber[32];
	int nWhole;
	int nTenth;

	Unicode wszNumber[32];
	nWhole = nValue / 25;
	nTenth = nValue % 25 * 10 / 25;
	if (!nWhole && !nTenth)
		return 0;
	if (nTenth)
	{
		if (nWhole)
			wsprintfA(szNumber, "%d.%d", nWhole, nTenth);
		else
			wsprintfA(szNumber, "0.%d", nTenth);
	}
	else
		wsprintfA(szNumber, "%d", nWhole);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszNumber);
	if (nWhole == 1 && !nTenth)
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4267));
	else
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4268));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteElementLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, DWORD dwString)
{
	int nMin, nMax;
	UNIT *ptPlayer;
	int nPercent;

	nMin = ptSkillTxt->EMin + (nLevel - 1) * ptSkillTxt->ELev;
	nMax = ptSkillTxt->EMax + (nLevel - 1) * ptSkillTxt->ELev;
	if (!nMin && !nMax && !ptSkillTxt->ELev)
		return 0;
	nMin = (nMin << ptSkillTxt->HitShift) >> 8;
	nMax = (nMax << ptSkillTxt->HitShift) >> 8;
	if (nSkill == 20 || nSkill == 49 || nSkill == 53)
		nMin = 1;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptSkillTxt->EType, dwString);
}

static int __fastcall UISkillDescWriteRangeLine(WORD *pwszText, int nMin, int nMax, DWORD dwEType, DWORD dwString)
{
	char szSingle[32];
	char szNumber[32];

	Unicode wszNumber[32];
	if (!(WORD)dwString)
	{
		switch (dwEType)
		{
		case 1:
			dwString = 4257;
			break;
		case 2:
			dwString = 4259;
			break;
		case 4:
			dwString = 4258;
			break;
		case 3:
			dwString = 4291;
			break;
		case 5:
			dwString = 4260;
			break;
		default:
			return 0;
		}
	}
	if ((nMin || nMax) && nMin != nMax)
	{
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	}
	else
	{
		wsprintfA(szSingle, "%d", nMin);
		D2LangUnicodetoUnicode(wszNumber, szSingle, 32);
	}
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteDamageLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	char szSingle[32];
	int nMin, nMax, nStep;
	int nValue;

	Unicode wszNumber[32];
	nStep = ptSkillTxt->LevDam;
	nMin = ptSkillTxt->MinDam + (nLevel - 1) * nStep;
	nMax = ptSkillTxt->MaxDam + (nLevel - 1) * nStep;
	if (!nMin && !nMax && !nStep)
		return 0;
	nMin = (nMin << ptSkillTxt->HitShift) >> 8;
	nStep = (nStep << ptSkillTxt->HitShift) >> 8;
	nMax = (nMax << ptSkillTxt->HitShift) >> 8;
	if ((nMin || nMax) && nMin != nMax)
	{
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	}
	else
	{
		nValue = (nLevel - 1) * nStep;
		if (nValue >= 0)
			wsprintfA(szSingle, "+%d", nValue);
		else
			wsprintfA(szSingle, "%d", nValue);
		D2LangUnicodetoUnicode(wszNumber, szSingle, 32);
	}
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4256));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteInnerSight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamFiveByLevel(nSkill, nLevel));
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumber(pwszText, 4277, nValue, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteYards(WORD *pwszText, DWORD dwString, int nValue)
{
	char szNumber[32];
	int nTenths;
	int nTenth;
	int nWhole;

	Unicode wszNumber[32];
	nTenths = nValue * 20 / 3;
	nTenth = nTenths % 10;
	nWhole = nTenths / 10;
	if (nWhole < 1)
		nWhole = 1;
	if (nTenth)
		wsprintfA(szNumber, "%d.%d", nWhole, nTenth);
	else
		wsprintfA(szNumber, "%d", nWhole);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszNumber);
	if (nWhole == 1)
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4288));
	else
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4278));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteSlowMissiles(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamFiveByLevel(nSkill, nLevel));
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4321, nValue, 4275, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteMultipleShot(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(SKILL_MULTIPLE_SHOT, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4261, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWritePercentChance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE);
}

static int __fastcall UISkillDescWritePenetrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteChargedStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4326, nValue, 4327, FALSE);
	return 1;
}

static int __fastcall UISkillDescWritePoisonJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLength;
	int nMin, nMax;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength)
		>> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength)
		>> 8;
	nLine = UISkillDescWriteSeconds(pwszText, 10011, nLength);
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0) + nLine + nCount;
}

static int __fastcall UISkillDescWritePlagueJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLength;
	int nMin, nMax;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength)
		>> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength)
		>> 8;
	nLine = UISkillDescWriteSeconds(pwszText, 10011, nLength);
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0) + nLine + nCount;
}

static int __fastcall UISkillDescWriteStrafe(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel) + nLevel;
	return UISkillDescWriteLabelNumberUnit(pwszText, 4340, nValue, 4341, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteImmolationArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nCount;
	int nLength;
	UNIT *ptPlayer;
	const MISSILESTXT *ptMissile;
	int nMin, nMax;
	int nPercent;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_IMMOLATIONFIRE);
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nMin = (((ptMissile->EMin + ptMissile->ELevel * (nLevel - 1)) << ptMissile->HitShift) * 75) >> 8;
	nMax = (((ptMissile->EMax + ptMissile->ELevel * (nLevel - 1)) << ptMissile->HitShift) * 75) >> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	Unicode wszNumber[32];
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4322));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4257));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	nLength = ptMissile->LevRange * nLevel + ptMissile->Range;
	nCount += UISkillDescWriteSeconds(pwszText, 4336, nLength) + 1;
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 4337) + nCount;
}

static int __fastcall UISkillDescWriteDopplezon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteFend(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteFreezingRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteYards(pwszText, 4270, ptSkillTxt->Param[0]);
	return 1;
}

static int __fastcall UISkillDescWriteFreezingArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteSeconds(pwszText, 4316, ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteValkyrie(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nLevel > 1)
	{
		nLevel--;
		nValue = ptSkillTxt->Param[2] * nLevel;
		UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, TRUE);
		nValue = ptSkillTxt->Param[3] * nLevel;
		UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
		nValue = ptSkillTxt->Param[1] * nLevel;
		UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
		nLevel++;
	}
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(357);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nValue += ptSkillTxt->Param[0] * nValue * nLevel / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}

static inline int UISkillDescWriteBoltDamage(WORD *pwszText, int nSkill, int nMissile, int nLevel)
{
	const MISSILESTXT *ptMissile;
	int nMin, nMax;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(nMissile);
	nMin = ptMissile->EMin + (nLevel - 1) * ptMissile->ELevel;
	nMax = ptMissile->EMax + (nLevel - 1) * ptMissile->ELevel;
	if (!nMin && !nMax && !ptMissile->ELevel)
		return 0;
	if (nSkill >= 34 && (nSkill <= 35 || nSkill == 121))
		nMin = 1;
	else
		nMin = (nMin << ptMissile->HitShift) >> 8;
	nMax = (nMax << ptMissile->HitShift) >> 8;
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptMissile->EType, 4338);
}

static int __fastcall UISkillDescWriteLightningStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	return UISkillDescWriteBoltDamage(pwszText, nSkill, MISSILE_LIGHTNINGSTRIKE, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteLightningFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4326, nValue, 4279, FALSE);
	return UISkillDescWriteBoltDamage(pwszText, nSkill, MISSILE_FURYLIGHTNING, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteImpale(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLeast;
	int nValue;
	int nChance;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLeast = (int)SkillsGetTypeParamFive(SKILL_IMPALE);
	nChance = SkillsCalcParamThreeByLevel(SKILL_IMPALE, nLevel);
	if (nChance > nLeast)
		nValue = nChance;
	else
		nValue = nLeast;
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4319, nValue, 4275, FALSE);
	nValue = SkillsCalcToHitByLevel(SKILL_IMPALE, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(SKILL_IMPALE, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteIceArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLength;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	nCount += UISkillDescWriteSeconds(pwszText, 4316, nLength);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteGuidedArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamThreeByLevel(SKILL_GUIDED_ARROW, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteJab(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamThreeByLevel(SKILL_JAB, nLevel);
	nCount += UISkillDescWriteLabelNumberPerTarget(pwszText, 4256, nValue);
	nValue = SkillsCalcToHitByLevel(SKILL_JAB, nLevel);
	return UISkillDescWriteLabelNumberPerTarget(pwszText, 4274, nValue) + nCount;
}

static int __fastcall UISkillDescWriteJabHits(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(10029));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteWarmth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(SKILL_WARMTH, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, FALSE);
}

static int __fastcall UISkillDescWriteChargedBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(SKILL_CHARGED_BOLT, nLevel);
	nLine = UISkillDescWriteNumberLabel(pwszText, 4279, nValue, FALSE);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nLine + nCount;
}

static int __fastcall UISkillDescWriteFrozenArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamFiveByLevel(SKILL_FROZEN_ARMOR, nLevel));
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(SKILL_FROZEN_ARMOR, nLevel));
	nValue = SkillsCalcParamOneByLevel(SKILL_FROZEN_ARMOR, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE);
	return 1;
}
static int __fastcall UISkillDescWriteInfernoMinMana(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	nValue = ptSkillTxt->Param[2];
	UISkillDescWriteLabelNumber(pwszText, 4255, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szRange[32];
	UNIT *ptPlayer;
	DWORD dwString;
	int nLine;
	int nRange;
	int nCount;
	int nValue;
	int nMin, nMax;
	int nPercent;

	Unicode wszRange[32];
	nValue = (((ptSkillTxt->lvlmana * (nLevel - 1) + ptSkillTxt->mana) * 25 / 2) << ptSkillTxt->manashift) >> 8;
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4255, nValue, 4286, FALSE);
	nRange = SkillsCalcParamOneByLevel(nSkill, nLevel) / 4;
	nCount = UISkillDescWriteYards(pwszText, 4310, nRange) + nLine;
	nCount += UISkillDescWriteElementLength(pwszText, ptSkillTxt, nLevel);
	switch (ptSkillTxt->EType)
	{
	case 1:
		dwString = 4257;
		break;
	case 4:
		dwString = 4258;
		break;
	default:
		return nCount;
	}
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 25)
		>> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 25)
		>> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	wsprintfA(szRange, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszRange, szRange, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszRange);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return nCount + 1;
}

static int __fastcall UISkillDescWriteStaticField(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteStaticWeakens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	return UISkillDescWriteLabelNumberUnit(pwszText, 4285, ptSkillTxt->Param[3], 4275, FALSE);
}

static int __fastcall UISkillDescWriteTelekinesis(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteNova(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nMin, nMax;
	DWORD dwString;
	int nELev;

	Unicode wszFirst[32];
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nSkill == 44)
		nCount += UISkillDescWriteElementLength(pwszText, ptSkillTxt, nLevel);
	nELev = ptSkillTxt->ELev;
	nMin = ((ptSkillTxt->EMin + (nLevel - 1) * nELev) << ptSkillTxt->HitShift) >> 8;
	nMax = ((ptSkillTxt->EMax + (nLevel - 1) * nELev) << ptSkillTxt->HitShift) >> 8;
	switch (ptSkillTxt->EType)
	{
	case 2:
		dwString = 4259;
		break;
	case 4:
		dwString = 4258;
		break;
	case 5:
		dwString = 4260;
		break;
	default:
		return nCount;
	}
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptSkillTxt->EType, dwString) + nCount;
}

static int __fastcall UISkillDescWriteIceBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamOneByLevel(SKILL_ICE_BLAST, nLevel));
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteBlaze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	const MISSILESTXT *ptStats;
	UNIT *ptPlayer;
	int nMin, nMax;
	int nPercent;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	ptStats = NULL;
	if (nSkill == 46)
		ptStats = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_BLAZE);
#line 2464
	D2ASSERT(ptStats);
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 75)
		>> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 75)
		>> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	Unicode wszNumber[32];
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4322));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4257));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	UISkillDescWriteSeconds(pwszText, 4336, ptStats->LevRange * nLevel + ptStats->Range);
	return 1;
}

static int __fastcall UISkillDescWriteFireWall(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	const MISSILESTXT *ptMissile;
	UNIT *ptPlayer;
	int nValue;
	int nMin, nMax;
	int nPercent;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREWALLMAKER);
	nValue = (ptMissile->LevRange * (nLevel - 1) + ptMissile->Range) * 2 / 3;
	{
		Unicode wszNumber[32];
		if (nValue)
		{
			wsprintfA(szNumber, "%d", nValue);
			D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
			D2LangUnicodestrcat(pwszText, wszNumber);
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4278));
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		}
		nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 75)
			>> 8;
		nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * 75)
			>> 8;
		ptPlayer = UnitGetPlayer();
		if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
		{
			nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
			nMin += nPercent * nMin / 100;
			nMax += nPercent * nMax / 100;
		}
	}
	{
		Unicode wszNumber[32];
		if (nMin == nMax)
			wsprintfA(szNumber, "%d", nMin);
		else
			wsprintfA(szNumber, "%d-%d", nMin, nMax);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4322));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4257));
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREWALL);
		UISkillDescWriteSeconds(pwszText, 4336, ptMissile->LevRange * nLevel + ptMissile->Range);
		return 1;
	}
}

static int __fastcall UISkillDescWriteEnchant(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteChainLightning(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = (int)SkillsGetTypeParamTwo(nSkill);
	UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFireBallRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	return UISkillDescWriteYards(pwszText, 4270, ((const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREBALL))->Param1);
}

static int __fastcall UISkillDescWriteShiverArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLength;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLength = UISkillDescWriteElementLength(pwszText, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nLength;
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteGlacialRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
}

static int __fastcall UISkillDescWriteGlacialSpike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamThreeByLevel(SKILL_GLACIAL_SPIKE, nLevel));
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}
static int __fastcall UISkillDescWriteMeteor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nCount;
	const MISSILESTXT *ptMissile;
	UNIT *ptPlayer;
	int nMin, nMax;
	int nPercent;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_METEORFIRE);
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nMin = (((ptMissile->EMin + ptMissile->ELevel * (nLevel - 1)) << ptMissile->HitShift) * 75) >> 8;
	nMax = (((ptMissile->EMax + ptMissile->ELevel * (nLevel - 1)) << ptMissile->HitShift) * 75) >> 8;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71))
	{
		nPercent = SkillsCalcCurveParamOne(SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1), SKILL_FIRE_MASTERY);
		nMin += nPercent * nMin / 100;
		nMax += nPercent * nMax / 100;
	}
	Unicode wszNumber[32];
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4322));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4257));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	nCount += UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ 1;
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteThunderStorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteEnergyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 4275, FALSE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteBlizzard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	const MISSILESTXT *ptStats;
	int nLength;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	ptStats = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_BLIZZARDCENTER);
#line 2694
	D2ASSERT(ptStats);
	nLength = ptStats->LevRange * nLevel + ptStats->Range;
	nCount += UISkillDescWriteSeconds(pwszText, 4272, nLength);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteChillingArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteFireMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4257, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteHydra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 4366);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteMasteryPercent(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, FALSE);
}

static int __fastcall UISkillDescWriteCurse(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteCurseDivided(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, UISkillDescCurseLength(SkillsCalcParamThreeByLevel(nSkill, nLevel)));
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteLowerResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[4], ptSkillTxt->Param[5]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4308, nValue, 4275, FALSE);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nLine;
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteDamageTaken(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = (int)SkillsGetTypeParamFive(SKILL_NECROMANCER_START);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4289, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteTargetDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = -(int)SkillsGetTypeParamFive(SKILL_WEAKEN);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4290, nValue, 4275, FALSE);
}

static int __fastcall UISkillDescWriteTeeth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4280, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteBoneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 4293, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletonMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nFirst;
	int nLine;
	int nValue;

	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4350));
	nValue = nLevel * ptSkillTxt->Param[1];
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4350));
	nValue = ptSkillTxt->Param[0] * nLevel;
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	if (nLevel > 1)
	{
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4349));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4295));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4348));
	nValue = nLevel * ptSkillTxt->Param[1];
	UISkillDescWriteLabelNumber(pwszText, 4256, nValue, TRUE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4348));
	nValue = ptSkillTxt->Param[0] * nLevel;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletonStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nMin, nMax;
	int nValue;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(363);
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 69);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nMin = ptMonStats->pnAttack1MinDamage[0];
	nMax = ptMonStats->pnAttack1MaxDamage[0];
	nMin += (int)SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nSkillLevel;
	nMax += (int)SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nSkillLevel;
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 0, 4256);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nValue += (int)SkillsGetTypeParamOne(SKILL_SKELETON_MASTERY) * nSkillLevel;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}
static int __fastcall UISkillDescWriteRaiseSkeleton(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nLevel == 1)
		UISkillDescWriteNumberLabel(pwszText, 4347, 1, FALSE);
	else
		UISkillDescWriteNumberLabel(pwszText, 4296, nLevel, FALSE);
	return 1;
}

static int __fastcall UISkillDescWritePoisonDagger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLength;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10011, nLength);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return 1;
}

static int __fastcall UISkillDescWriteCorpseExplosion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nRadius;
	int nTenths;
	int nTenth;
	int nWhole;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nRadius = (int)SkillsCalcParamThreeByLevel(SKILL_CORPSE_EXPLOSION, nLevel);
	Unicode wszNumber[32];
	nTenths = nRadius * 10 / 3;
	nTenth = nTenths % 10;
	nWhole = nTenths / 10;
	if (nWhole < 1)
		nWhole = 1;
	if (nTenth)
		wsprintfA(szNumber, "%d.%d", nWhole, nTenth);
	else
		wsprintfA(szNumber, "%d", nWhole);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4270));
	D2LangUnicodestrcat(pwszText, wszNumber);
	if (nWhole == 1)
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4288));
	else
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4278));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}
static int __fastcall UISkillDescWriteCorpseDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	Unicode wszNumber[32];
	char szNumber[32];

	wsprintfA(szNumber, "%d-%d", ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4256));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4300));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteClayGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nMin, nMax;
	int nPercent;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nValue;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(289);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nMin = ptMonStats->pnAttack1MinDamage[0];
	nMax = ptMonStats->pnAttack1MaxDamage[0];
	nPercent = ptSkillTxt->Param[1] * (nLevel - 1);
	UISkillDescWriteRangeLine(pwszText, nPercent * nMin / 100 + nMin, nPercent * nMax / 100 + nMax, 0, 4256);
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nPercent = ptSkillTxt->Param[0] * (nLevel - 1);
	nValue += ((int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel + nPercent) * nValue / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteIronMaiden(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteBoneWallPrison(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteSeconds(pwszText, 4272, ptSkillTxt->Param[1]);
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(344);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nValue += ptSkillTxt->Param[0] * (nLevel - 1) * nValue / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteGolemMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
	nValue = ptSkillTxt->Param[0] * nLevel;
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletalMageLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = ((const MONSTATS *)MonsterTblsGetStats(364))->anMinHP[0];
	return UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
}

static int __fastcall UISkillDescWriteSkeletalMage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nLevel == 1)
		nCount += UISkillDescWriteNumberLabel(pwszText, 4297, 1, FALSE);
	else
		nCount += UISkillDescWriteNumberLabel(pwszText, 4298, nLevel, FALSE);
	return nCount;
}

static int __fastcall UISkillDescWriteLifeTap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4304, nValue, 4333, FALSE);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nLine;
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWritePoisonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nLength;
	int nMin, nMax;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nLength = ptSkillTxt->ELevLen * (nLevel - 1) + ptSkillTxt->ELen;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift) * nLength) >> 8;
	nLine = UISkillDescWriteSeconds(pwszText, 10011, nLength);
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0) + nLine + nCount;
}

static int __fastcall UISkillDescWriteBoneSpirit(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteFireGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nValue;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(292);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nValue += (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel * nValue / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFireGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nMin, nMax;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(292);
	nMin = ptMonStats->pnAttack1MinDamage[0];
	nMax = ptMonStats->pnAttack1MaxDamage[0];
	nMin += SkillsCalcParamThreeByLevel(nSkill, nLevel) * nMin / 100;
	nMax += SkillsCalcParamThreeByLevel(nSkill, nLevel) * nMax / 100;
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 1, 0);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 4356, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteReviveDuration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UNIT *ptPlayer;
	DWORD hMastery;
	int nMastery;
	int nValue;

	ptPlayer = UnitGetPlayer();
	nMastery = 0;
	if (ptPlayer)
	{
		hMastery = SkillsFindByKey(ptPlayer, SKILL_SKELETON_MASTERY);
		if (hMastery)
		{
			nMastery = SkillsCalcNodeLevel(ptPlayer, hMastery, TRUE);
			if (nMastery)
			{
				nValue = SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nMastery;
				UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
			}
		}
	}
	nValue = SkillsGetTypeParamOne(nSkill);
	if (nMastery)
		nValue += SkillsGetTypeParamOne(SKILL_SKELETON_MASTERY) * nMastery;
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteRevive(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nLevel == 1)
		UISkillDescWriteNumberLabel(pwszText, 4357, 1, FALSE);
	else
		UISkillDescWriteNumberLabel(pwszText, 4358, nLevel, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBloodGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nValue;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(290);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nValue += (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel * nValue / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBloodGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nPercent;
	int nMin, nMax;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(290);
	nMin = ptMonStats->pnAttack1MinDamage[0];
	nMax = ptMonStats->pnAttack1MaxDamage[0];
	nPercent = ptSkillTxt->Param[3] * (nLevel - 1);
	UISkillDescWriteRangeLine(pwszText, nPercent * nMin / 100 + nMin, nPercent * nMax / 100 + nMax, 0, 4256);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4334, nValue, 4335, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteSummonResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4308, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteIronGolemStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MONSTATS *ptMonStats;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nValue;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(291);
	UISkillDescWriteRangeLine(pwszText, ptMonStats->pnAttack1MinDamage[0], ptMonStats->pnAttack1MaxDamage[0], 0, 4256);
	nValue = (ptMonStats->MaxHP[0] + ptMonStats->anMinHP[0]) / 2;
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nValue += (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel * nValue / 100;
	UISkillDescWriteLabelNumber(pwszText, 4294, nValue, FALSE);
	return 1;
}
static int __fastcall UISkillDescWriteIronGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	if (nLevel > 1)
	{
		nValue = SkillsCalcParamOneByLevel(nSkill, nLevel - 1);
		UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4365));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	return 1;
}

static int __fastcall UISkillDescWriteSacrifice(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(SKILL_PALADIN_START, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = SkillsCalcToHitByLevel(SKILL_PALADIN_START, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteSacrificeSelf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nValue;

	Unicode wszNumber[32];
	nValue = (int)SkillsGetTypeParamThree(SKILL_PALADIN_START);
	wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4275));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4301));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteSmite(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(SKILL_SMITE, nLevel);
	if (nValue > 250)
		nValue = 250;
	nCount += UISkillDescWriteSeconds(pwszText, 4302, nValue);
	nValue = SkillsCalcParamThreeByLevel(SKILL_SMITE, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteMight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWritePrayer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumber(pwszText, 4304, nValue, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteResistAura(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	DWORD dwString;
	int nValue;
	int nLine;

	switch (nSkill)
	{
	case 100:
		dwString = 4305;
		break;
	case 105:
		dwString = 4306;
		break;
	case 110:
		dwString = 4307;
		break;
	case 125:
		dwString = 4367;
		break;
	default:
		return 0;
	}
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	Unicode wszNumber[32];
	if (!nValue)
		nLine = 0;
	else
	{
		if (nValue >= 0)
			wsprintfA(szNumber, "+%d", nValue);
		else
			wsprintfA(szNumber, "%d", nValue);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4275));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		nLine = 1;
	}
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteHolyBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nCount;
	int nMin, nMax;

	Unicode wszNumber[32];
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nMin = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nMax = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4304));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount + 1;
}

static int __fastcall UISkillDescWriteHolyFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szDash[32];
	char szNumber[32];
	int nCount;
	int nMin, nMax;

	Unicode wszDash[32];
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nMin = (ptSkillTxt->EMin + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift;
	nMax = (ptSkillTxt->EMax + ptSkillTxt->ELev * (nLevel - 1)) << ptSkillTxt->HitShift;
	strcpy(szDash, "-");
	D2LangUnicodetoUnicode(wszDash, szDash, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4257));
	{
		Unicode wszNumber[32];
		if (nMin & 128)
			wsprintfA(szNumber, "%d.5", nMin >> 8);
		else
			wsprintfA(szNumber, "%d", nMin >> 8);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, wszDash);
	}
	{
		Unicode wszNumber[32];
		if (nMax & 128)
			wsprintfA(szNumber, "%d.5", nMax >> 8);
		else
			wsprintfA(szNumber, "%d", nMax >> 8);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
			+ nCount + 1;
	}
}

static int __fastcall UISkillDescWriteThorns(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 0;
}

static int __fastcall UISkillDescWriteDefiance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteZeal(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	nCount += nLine;
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteCharge(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 0;
}

static int __fastcall UISkillDescWriteBlessedAim(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteCleansing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4328, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteVengeanceBonus(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteVengeance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4329, nValue, 4275, TRUE);
	nCount += nLine;
	return UISkillDescWriteElementLength(pwszText, ptSkillTxt, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteConcentration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = (int)SkillsGetTypeParamFive(nSkill);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4330, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteHolyFreeze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4331, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteVigor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nFirst;
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nFirst = UISkillDescWriteLabelNumberUnit(pwszText, 4323, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4325, nValue, 4275, TRUE);
	nCount = nLine + nFirst;
	nValue = SkillsCalcCurveParamFive(nLevel, nSkill);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteConversion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel));
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4352, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteHolyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveParamFive(nLevel, nSkill);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4363, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, TRUE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteHolyShock(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteSanctuary(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteMeditation(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nCount = UISkillDescWriteLabelNumberUnit(pwszText, 4342, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteFistOfTheHeavens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	const MISSILESTXT *ptMissile;
	int nMin, nMax;
	int nFirst;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FISTOFTHEHEAVENSBOLT);
	nMin = ptMissile->EMin + (nLevel - 1) * ptMissile->ELevel;
	nMax = ptMissile->EMax + (nLevel - 1) * ptMissile->ELevel;
	if (nMin || nMax || ptMissile->ELevel)
	{
		if (nSkill >= 34 && (nSkill <= 35 || nSkill == 121))
			nFirst = 1;
		else
			nFirst = (nMin << ptMissile->HitShift) >> 8;
		UISkillDescWriteRangeLine(pwszText, nFirst, (nMax << ptMissile->HitShift) >> 8, ptMissile->EType, 4345);
	}
	return 1;
}

static int __fastcall UISkillDescWriteFanaticism(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4359, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteConviction(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nCount = UISkillDescWriteLabelNumberUnit(pwszText, 4351, nValue, 4275, FALSE);
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[4], ptSkillTxt->Param[5]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteRedemption(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	nCount = UISkillDescWriteLabelNumberUnit(pwszText, 4360, nValue, 4361, FALSE);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4362, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteWeaponMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 1);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 0);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteBash(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumber(pwszText, 4256, nValue, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteHowl(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4313, SkillsCalcParamFiveByLevel(nSkill, nLevel));
	return UISkillDescWriteYards(pwszText, 4312, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteFindPotion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteLeap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcCurveParamOne(nLevel, nSkill));
	return 1;
}

static int __fastcall UISkillDescWriteDoubleSwing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteTaunt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4311, nValue, 4275, FALSE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4290, nValue, 4275, FALSE);
	return nCount;
}

static int __fastcall UISkillDescWriteShout(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteStun(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteSeconds(pwszText, 4272, nValue > 250 ? 250 : nValue);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteDoubleThrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nValue;

	nValue = ((ptSkillTxt->mana << ptSkillTxt->manashift) << 1) >> 8;
	{
		Unicode wszNumber[32];
		if (nValue)
		{
			wsprintfA(szNumber, "%d", nValue);
			Unicode::toUnicode(wszNumber, szNumber, 32);
			Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4255));
			Unicode::strcat(pwszText, wszNumber);
			Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		}
	}
	nValue = ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit;
	if (nValue)
	{
		Unicode wszNumber[32];
		if (nValue >= 0)
			wsprintfA(szNumber, "+%d", nValue);
		else
			wsprintfA(szNumber, "%d", nValue);
		Unicode::toUnicode(wszNumber, szNumber, 32);
		Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4262));
		Unicode::strcat(pwszText, wszNumber);
		Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4275));
		Unicode::strcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	return 1;
}

static int __fastcall UISkillDescWriteIncreasedStamina(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4325, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteFindItem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveParamOne(nLevel, nSkill);
	UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteLeapAttack(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteConcentrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE);
	return nCount;
}

static int __fastcall UISkillDescWriteIronSkin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, TRUE);
}

static int __fastcall UISkillDescWriteBattleCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, FALSE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, FALSE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteFrenzy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteIncreasedSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteBattleOrders(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4354, nValue, 4275, FALSE);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4353, nValue, 4275, FALSE);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4355, nValue, 4275, FALSE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteGrimWard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteWhirlwind(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return nCount;
}

static int __fastcall UISkillDescWriteBerserk(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;
	int nLength;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcCurveValue(nLevel, 0, ptSkillTxt->Param[3] - ptSkillTxt->Param[2]);
	nLength = ptSkillTxt->Param[3] - nValue;
	nCount += UISkillDescWriteSeconds(pwszText, 4272, nLength);
	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 0) << 1;
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4291, nValue, 4275, TRUE);
	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 1) << 1;
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
	return nCount;
}

static int __fastcall UISkillDescWriteNaturalResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4344, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteWarCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	if (nValue > 250)
		nValue = 250;
	nCount += UISkillDescWriteSeconds(pwszText, 4302, nValue);
	return UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteBattleCommand(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static inline BOOL UISkillDescTestBonus(UNIT *ptPlayer, int nSkill)
{
	DWORD dwSkill;

	dwSkill = SkillsFindByKey(ptPlayer, nSkill);
	return dwSkill && SkillsCalcNodeLevel(ptPlayer, dwSkill, 1) && !SkillsCalcNodeLevel(ptPlayer, dwSkill, 0);
}

void __fastcall UISkillDescDrawTreeHint(int nSkill, int nLevel, int nX, int nY)
{
	WORD wString;
	char szLevel[32];
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESC *ptDesc;
	BOOL fBonus;
	UNIT *ptPlayer;
	DWORD dwSkill;
	int i;

	ptDesc = nSkill < sgnSkillDescCount ? &sgatSkillDesc[nSkill] : NULL;
	if (!ptDesc)
		return;
	if (ptDesc->pfnDrawTreeHint)
	{
		ptDesc->pfnDrawTreeHint(nSkill, nLevel, nX, nY);
		return;
	}
	ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
	Unicode wszText[512];
	Unicode wszLevel[32];
	fBonus = FALSE;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && UISkillDescTestBonus(ptPlayer, nSkill))
		fBonus = TRUE;
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4252));
	if (ptDesc->pfnWriteLevelText)
	{
		ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel + 1);
		if (nLevel)
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4253));
		else
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4269));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		if (nLevel)
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel);
			wsprintfA(szLevel, "%d", nLevel);
			D2LangUnicodetoUnicode(wszLevel, szLevel, 32);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4254));
			D2LangUnicodestrcat(wszText, wszLevel);
			if (fBonus)
				D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4370));
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		}
	}
	if (ptDesc->pfnWriteExtraText)
	{
		ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, nLevel);
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	wString = UISkillDescGetNameStringIndex(nSkill) + 2;
	if (wString == 4543)
		wString = 10000;
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(wString));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(SKILLDESC_STRING(nSkill)));
	if (fBonus)
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4371));
	}
	ptPlayer = UnitGetPlayer();
	if (!sgdwSkillDesc10142d00)
	{
		if (ptPlayer)
		{
			for (i = 6; i < 156; i++)
			{
				dwSkill = SkillsFindByKey(ptPlayer, i);
				if (dwSkill && SkillsCalcNodeLevel(ptPlayer, dwSkill, 0))
				{
					sgdwSkillDesc10142d00 = 1;
					goto learnt;
				}
			}
		}
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4372));
	}
learnt:
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX - 24, nHeight + nY + 3, 0, 0);
}

static void UISkillDescDrawCountHint(const WORD *pwszName, DWORD dwCount)
{
	Unicode wszCount[100];

	D2LangUnicodesprintf(100, wszCount, (DWORD)D2LangStrGetStringByIndex(4184), dwCount);
	D2LangUnicodestrcat(wszCount, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszCount, pwszName);
	D2WinFontSetHoverText(wszCount, 512, 428, 0, 1);
}

void __fastcall UISkillDescDrawButtonHint(int nSkill, DWORD dwColor, int nLevel, int nX, int nY)
{
	char szLevel[32];
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESC *ptDesc;
	PFNSKILLDESCBUTTON pfnHint;
	const WORD *pwszName;

	ptDesc = nSkill < sgnSkillDescCount ? &sgatSkillDesc[nSkill] : NULL;
	if (ptDesc)
	{
		pfnHint = ptDesc->pfnDrawButtonHint;
		if (pfnHint)
		{
			pfnHint(nSkill, dwColor, nLevel, nX, nY);
			return;
		}
		ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
		Unicode wszText[512];
		Unicode wszLevel[32];
		D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4252));
		if (ptDesc->pfnWriteLevelText)
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel);
			if (ptDesc->pfnWriteExtraText)
				ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, nLevel);
			wsprintfA(szLevel, "%d", nLevel);
			D2LangUnicodetoUnicode(wszLevel, szLevel, 32);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4254));
			D2LangUnicodestrcat(wszText, wszLevel);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		}
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill) + 1));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill)));
		D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
		D2WinFontSetHoverText(wszText, nX, nY + nHeight + 3, dwColor, 0);
		return;
	}
	if (nSkill < 217 || nSkill > 220)
		return;
	switch (nSkill - 217)
	{
	case 0:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2202);
		UISkillDescDrawCountHint(pwszName, UISpellselGetNumScrollIdentify());
		return;
	case 2:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2200);
		UISkillDescDrawCountHint(pwszName, UISpellselGetNumScrollTownportal());
		return;
	case 1:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2201);
		UISkillDescDrawCountHint(pwszName, UISpellselGetNumBookIdentify());
		return;
	case 3:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2199);
		UISkillDescDrawCountHint(pwszName, UISpellselGetNumBookTownportal());
		return;
	}
}

static void UISkillDescDrawRequiredText(int nSkill, int nLevel, int nX, int nY, const SKILLDESC *ptDesc)
{
	char szReq[32];
	char szLevel[32];
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	DWORD dwSkill;
	int nReq;

	if (ptDesc->pfnDrawRequiredHint)
	{
		ptDesc->pfnDrawRequiredHint(nSkill, nLevel, nX, nY);
		return;
	}
	ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
	Unicode wszText[512];
	Unicode wszLevel[32];
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4252));
	if (ptDesc->pfnWriteLevelText)
	{
		if (!nLevel)
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, 1);
			if (ptDesc->pfnWriteExtraText)
				ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, 0);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4269));
		}
		else
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel);
			wsprintfA(szLevel, "%d", nLevel);
			D2LangUnicodetoUnicode(wszLevel, szLevel, 32);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4254));
			D2LangUnicodestrcat(wszText, wszLevel);
		}
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	ptPlayer = UnitGetPlayer();
	if (ptPlayer && (dwSkill = SkillsFindByKey(ptPlayer, nSkill)) != 0 && (int)SkillsCalcNodeLevel(ptPlayer, dwSkill, 0) >= 20)
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4369));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	else
	{
		nReq = ptSkillTxt->reqlevel + nLevel;
		Unicode wszReq[32];
		if (nReq)
		{
			wsprintfA(szReq, "%d", nReq);
			D2LangUnicodetoUnicode(wszReq, szReq, 32);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4187));
			D2LangUnicodestrcat(wszText, wszReq);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		}
	}
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill) + 1));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(SKILLDESC_STRING(nSkill)));
	if (!UISkillDescHasClassSkill())
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4372));
	}
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX, nHeight + nY + 3, 1, 0);
}

void __fastcall UISkillDescDrawRequiredHint(int nSkill, int nLevel, int nX, int nY)
{
	const SKILLDESC *ptDesc;

	ptDesc = nSkill < sgnSkillDescCount ? &sgatSkillDesc[nSkill] : NULL;
	if (!ptDesc)
		return;
	UISkillDescDrawRequiredText(nSkill, nLevel, nX, nY, ptDesc);
}

static BOOL __fastcall UISkillDescHasClassSkill(void)
{
	UNIT *ptPlayer;
	DWORD dwSkill;
	int i;

	ptPlayer = UnitGetPlayer();
	if (sgdwSkillDesc10142d00)
		return TRUE;
	if (ptPlayer)
	{
		for (i = 6; i < 156; i++)
		{
			dwSkill = SkillsFindByKey(ptPlayer, i);
			if (dwSkill && SkillsCalcNodeLevel(ptPlayer, dwSkill, 0))
			{
				sgdwSkillDesc10142d00 = 1;
				return TRUE;
			}
		}
	}
	return FALSE;
}

static void UISkillDescDrawSheetNumber(int nValue, DWORD dwColor, int nLeft, int nY, int nRight)
{
	char szNumber[32];
	Unicode wszNumber[32];

	wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode((WORD *)wszNumber, szNumber, 32);
	if (nValue < 1000)
		D2WinFontSet(1);
	else
		D2WinFontSet(0);
	UICharDrawTextCentered(nLeft, nY, nRight, (const WORD *)wszNumber, dwColor);
}

void __fastcall UISkillDescDrawSheetSkills(void)
{
	WORD *pwszSecond;
	UNIT *ptUnit;
	BOOL fDraw, fNumbers;
	int nUsable;
	int nLevel;
	DWORD dwSkillTxt;
	const SKILLDESC *ptDesc;
	int nKind;
	int nString;
	DWORD dwSkill;
	int nPlace;

	if (!sgbSkillDesc10142d05)
	{
		if (StrGetUseLanguage() >= 6 && StrGetUseLanguage() <= 9)
		{
			sgatSkillDescSheet[0].nY--;
			sgatSkillDescSheet[6].nY--;
		}
		sgbSkillDesc10142d05 = 1;
	}
	ptUnit = UnitGetControlUnit();
	dwSkill = UnitGetLeftSkill(ptUnit);
	nPlace = 0;
	do
	{
		dwSkillTxt = SkillsGetNodeTypeRecord(dwSkill);
		nLevel = (int)SkillsCalcNodeLevel(ptUnit, dwSkill, 1);
#line 6274
		nKind = (int)D2CommonSkillsGetNodeType(dwSkill);
		D2WinFontSet(6);
		Unicode wszName[31];
#line 6278
		nString = (int)D2CommonSkillsGetNodeType(dwSkill);
		D2LangUnicodestrcpy((WORD *)wszName, (const WORD *)D2LangStrGetStringByIndex(SKILLDESC_STRING(nString) + 3));
		UIUpperCaseText((WORD *)wszName);
		UICharDrawTextCentered(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszName, 0);
		ptDesc = nKind < sgnSkillDescCount ? &sgatSkillDesc[nKind] : NULL;
		nUsable = SkillsTestUsable(ptUnit, dwSkill);
		fDraw = FALSE;
		fNumbers = FALSE;
		Unicode wszText[200];
		if (nUsable >= 0 && (nUsable <= 1 || nUsable == 6))
		{
			fDraw = TRUE;
			fNumbers = TRUE;
		}
		if (!ptDesc || !ptDesc->pfnDrawSheetRow)
			fDraw = FALSE;
		if (!ptDesc || !ptDesc->pfnCalcSheetRating)
			fNumbers = FALSE;
		if (fDraw)
		{
			nPlace++;
			UICharDrawTextCentered(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, (const WORD *)D2LangStrGetStringByIndex(4061), 0);
			nPlace++;
			ptDesc->pfnDrawSheetRow(dwSkill, dwSkillTxt, nLevel, sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight);
		}
		else
			nPlace += 2;
		if (fNumbers)
		{
			int nFirst;
			int nSecond;
			DWORD dwFirstColor;
			DWORD dwSecondColor;

			nFirst = 0;
			nSecond = 0;
			dwFirstColor = 0;
			dwSecondColor = 0;
			ptDesc->pfnCalcSheetRating(dwSkill, dwSkillTxt, nLevel, &nFirst, &dwFirstColor, &nSecond, &dwSecondColor);
			if (nFirst || nSecond)
			{
				nPlace++;
				D2WinFontSet(6);
				if (nKind)
					D2LangUnicodesprintf(200, (WORD *)wszText, (DWORD)D2LangStrGetStringByIndex(4063), (WORD *)wszName);
				else
					D2LangUnicodesprintf(200, (WORD *)wszText, (DWORD)D2LangStrGetStringByIndex(4065), (WORD *)wszName);
				wszText[199].wChar = 0;
				if (UICharSplitText((WORD *)wszText, &pwszSecond))
				{
					UICharDrawTextCentered(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY - 4, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszText, 0);
					UICharDrawTextCentered(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY + 4, sgatSkillDescSheet[nPlace].nRight, pwszSecond, 0);
				}
				else
					UICharDrawTextCentered(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszName, 0);
				nPlace += 2;
				if (nSecond)
				{
					Unicode wszFirst[32];
					Unicode wszSecond[32];
					char szNumber[32];
					wsprintfA(szNumber, "%d", nFirst);
					D2LangUnicodetoUnicode((WORD *)wszFirst, szNumber, 32);
					wsprintfA(szNumber, "%d", nSecond);
					D2LangUnicodetoUnicode((WORD *)wszSecond, szNumber, 32);
					UISkillDescDrawTwoTexts((const WORD *)wszFirst, (const WORD *)wszSecond, sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, dwFirstColor, dwSecondColor);
				}
				else if (nFirst)
					UISkillDescDrawSheetNumber(nFirst, dwFirstColor, sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight);
			}
			else
				nPlace += 3;
		}
		else
			nPlace += 3;
		dwSkill = UnitGetRightSkill(ptUnit);
		nPlace++;
	} while (nPlace < 12);
}
int __fastcall UISkillDescCalcSheetRating(BOOL fLeft)
{
	DWORD dwFirstColor;
	DWORD dwSecondColor;
	int nSecond;
	int nFirst;
	UNIT *ptUnit;
	DWORD dwSkill;
	DWORD dwSkillTxt;
	int nLevel;
	int nKind;
	const SKILLDESC *ptDesc;
	ptUnit = UnitGetControlUnit();
	if (fLeft)
		dwSkill = UnitGetLeftSkill(ptUnit);
	else
		dwSkill = UnitGetRightSkill(ptUnit);
	dwSkillTxt = SkillsGetNodeTypeRecord(dwSkill);
	nLevel = (int)SkillsCalcNodeLevel(ptUnit, dwSkill, 1);
#line 6426
	nKind = (int)D2CommonSkillsGetNodeType(dwSkill);
	ptDesc = nKind < sgnSkillDescCount ? &sgatSkillDesc[nKind] : NULL;
	nFirst = 0;
	nSecond = 0;
	if (ptDesc && ptDesc->pfnCalcSheetRating)
		ptDesc->pfnCalcSheetRating(dwSkill, dwSkillTxt, nLevel, &nFirst, &dwFirstColor, &nSecond, &dwSecondColor);
	return nFirst;
}
