#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UI\\SkillDesc.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"
#include "D2Lang.imports.h"
extern int gnUiPanelX;
extern int gnUiPanelY;
#define UIPANELX(nX)	(gnUiPanelX + (nX))
#define UIPANELY(nY)	(gnScreenHeight + gnUiPanelY + (nY) - 480)
typedef int (__fastcall *PFNSKILLDESCTEXT)(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
typedef void (__fastcall *PFNSKILLDESCDRAW)(DWORD dwSkill, DWORD dwSkillTxt, int nLevel, int nLeft, int nY, int nRight);
typedef void (__fastcall *PFNSKILLDESCNUMBERS)(DWORD dwSkill, DWORD dwSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);

struct SKILLDESC
{
 	PFNSKILLDESCTEXT	pfnWriteLevelText;
 	PFNSKILLDESCTEXT	pfnWriteExtraText;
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

static int __fastcall UISkillDescWriteManaCost(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSeconds(WORD *pwszText, DWORD dwString, int nValue, BOOL fSigned);
static int __fastcall UISkillDescWriteRangeLine(WORD *pwszText, int nMin, int nMax, DWORD dwEType, DWORD dwString);
static int __fastcall UISkillDescWriteDamageLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteYards(WORD *pwszText, DWORD dwString, int nValue);
static int __fastcall UISkillDescWriteMinMax(WORD *pwszText, DWORD dwString, int nMin, int nMax, BOOL fSigned, BOOL fSpace);
static int __fastcall UISkillDescWriteMinMaxUnit(WORD *pwszText, DWORD dwString, DWORD dwUnit, int nMin, int nMax, BOOL fSigned);
static int __fastcall UISkillDescWriteSummonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);
static int __fastcall UISkillDescWriteChargeMissile(WORD *pwszText, int nMissile, int nLevel);
static int __fastcall UISkillDescWriteSecondsRange(WORD *pwszText, DWORD dwString, int nMin, int nMax);

static void __fastcall UISkillDescDrawElementDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescDrawKick(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawElementThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingWeapon(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescCalcRatingThrown(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static void __fastcall UISkillDescDrawLeftHandThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescCalcRatingLeftThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int *pnFirst, DWORD *pdwFirstColor, int *pnSecond, DWORD *pdwSecondColor);
static int __fastcall UISkillDescWriteAttackSkill(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawPlainDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawElementDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteInnerSight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePercentChance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteJabHits(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteJab(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawParamSecondPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteMultipleShot(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePoisonJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSlowMissiles(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteImpale(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawParamFirstPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteIceArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGuidedArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePenetrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChargedStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePlagueJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteStrafe(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteImmolationArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDopplezon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFend(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFreezingRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFreezingArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteValkyrie(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLightningStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLightningFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWarmth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChargedBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFrozenArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteInfernoMinMana(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawInferno(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteStaticWeakens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteStaticField(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTelekinesis(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteNova(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIceBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBlaze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawElementPlain(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteFireBallRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteShiverArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireWall(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteEnchant(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChainLightning(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGlacialRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGlacialSpike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMeteor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteThunderStorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteEnergyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBlizzard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChillingArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHydra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMasteryPercent(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDamageTaken(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCurse(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTeeth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBoneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSkeletonMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSkeletonStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRaiseSkeleton(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCurseDivided(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTargetDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePoisonDagger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCorpseDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCorpseExplosion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteClayGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIronMaiden(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBoneWallPrison(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGolemMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSkeletalMageLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSkeletalMage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLifeTap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePoisonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBloodGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBloodGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSummonResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIronGolemStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIronGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLowerResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBoneSpirit(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteReviveDuration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRevive(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSacrificeSelf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSacrifice(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSmite(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawSmite(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteMight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePrayer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteResistAura(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHolyBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHolyFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteThorns(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDefiance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteZeal(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCharge(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBlessedAim(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCleansing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteVengeanceBonus(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteVengeance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawVengeance(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteConcentration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHolyFreeze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteVigor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteConversion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHolyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHolyShock(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSanctuary(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMeditation(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFistOfTheHeavens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFanaticism(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteConviction(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRedemption(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBash(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawBash(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteWeaponMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHowl(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFindPotion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLeap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDoubleSwing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTaunt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteShout(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteStun(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDoubleThrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawDoubleThrow(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteIncreasedStamina(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFindItem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLeapAttack(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteConcentrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIronSkin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBattleCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFrenzy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteIncreasedSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBattleOrders(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGrimWard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWhirlwind(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBerserk(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteNaturalResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWarCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBattleCommand(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);

static void __fastcall UISkillDescDrawParamThirdPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawParamDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawFlatPercent(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static void __fastcall UISkillDescDrawBlessedHammer(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteLightningMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBlessedHammer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFrenzyLength(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRaven(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWritePoisonCreeper(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWerewolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWerewolfExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLycanthropy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFirestorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteOakSage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSpiritWolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSummonLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWerebear(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWerebearExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCarrionVine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFeralRage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFeralRageExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMaul(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMaulExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFissure(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCycloneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHeartOfWolverine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDireWolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRabies(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireClaws(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTwister(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSolarCreeper(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHunger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteHungerExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteShockWave(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSpiritOfBarbs(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteGrizzly(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteStormDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteStormExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFireBlastExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteClawMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteTigerStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawChargeSkill(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteDragonTalon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static void __fastcall UISkillDescDrawKickSkill(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight);
static int __fastcall UISkillDescWriteShockWeb(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBladeSentinel(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBladeSentinelExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBurstOfSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFistsOfFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDragonClaw(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChargedBoltSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteChargedBoltSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWakeOfFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCloakOfShadows(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCloakOfShadowsExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteCobraStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBladeFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteFade(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteShadowWarrior(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteClawsOfThunder(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDragonTail(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDragonTailExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteLightningSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteWakeOfInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMindBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteMindBlastExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBladesOfIce(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDragonFlight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDeathSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteDeathSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteBladeShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteVenom(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteShadowMaster(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);
static int __fastcall UISkillDescWriteRoyalStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges);

static SKILLDESC sgatSkillDesc[156] =
{
	{ NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawKick, NULL },
	{ NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingThrown },
	{ NULL, NULL, NULL, NULL },
	{ NULL, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawLeftHandThrow, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingLeftThrow },
	{ NULL, NULL, NULL, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteInnerSight, NULL, NULL, NULL },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteJab, UISkillDescWriteJabHits, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteMultipleShot, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWritePoisonJavelin, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteSlowMissiles, NULL, NULL, NULL },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteImpale, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ UISkillDescWriteIceArrow, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteGuidedArrow, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, NULL },
	{ UISkillDescWritePenetrate, NULL, NULL, NULL },
	{ UISkillDescWriteChargedStrike, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWritePlagueJavelin, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ UISkillDescWriteStrafe, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteImmolationArrow, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteDopplezon, NULL, NULL, NULL },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteFend, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteFreezingArrow, UISkillDescWriteFreezingRadius, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteValkyrie, NULL, NULL, NULL },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteLightningStrike, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteLightningFury, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementThrown, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteWarmth, NULL, NULL, NULL },
	{ UISkillDescWriteChargedBolt, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFrozenArmor, NULL, NULL, NULL },
	{ UISkillDescWriteInferno, UISkillDescWriteInfernoMinMana, (PFNSKILLDESCDRAW)UISkillDescDrawInferno, NULL },
	{ UISkillDescWriteStaticField, UISkillDescWriteStaticWeakens, NULL, NULL },
	{ UISkillDescWriteTelekinesis, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteNova, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteIceBlast, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteBlaze, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ UISkillDescWriteAttackSkill, UISkillDescWriteFireBallRadius, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteNova, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteShiverArmor, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFireWall, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ UISkillDescWriteEnchant, NULL, NULL, NULL },
	{ UISkillDescWriteChainLightning, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteManaCost, NULL, NULL, NULL },
	{ UISkillDescWriteGlacialSpike, UISkillDescWriteGlacialRadius, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteMeteor, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteThunderStorm, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteEnergyShield, NULL, NULL, NULL },
	{ UISkillDescWriteBlizzard, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteChillingArmor, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFireMastery, NULL, NULL, NULL },
	{ UISkillDescWriteHydra, NULL, NULL, NULL },
	{ UISkillDescWriteLightningMastery, NULL, NULL, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteMasteryPercent, NULL, NULL, NULL },
	{ UISkillDescWriteCurse, UISkillDescWriteDamageTaken, NULL, NULL },
	{ UISkillDescWriteTeeth, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteBoneArmor, NULL, NULL, NULL },
	{ UISkillDescWriteSkeletonMastery, NULL, NULL, NULL },
	{ UISkillDescWriteRaiseSkeleton, UISkillDescWriteSkeletonStats, NULL, NULL },
	{ UISkillDescWriteCurseDivided, NULL, NULL, NULL },
	{ UISkillDescWriteCurse, UISkillDescWriteTargetDamage, NULL, NULL },
	{ UISkillDescWritePoisonDagger, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteCorpseExplosion, UISkillDescWriteCorpseDamage, NULL, NULL },
	{ UISkillDescWriteClayGolem, NULL, NULL, NULL },
	{ UISkillDescWriteIronMaiden, NULL, NULL, NULL },
	{ UISkillDescWriteCurse, NULL, NULL, NULL },
	{ UISkillDescWriteBoneWallPrison, NULL, NULL, NULL },
	{ UISkillDescWriteGolemMastery, NULL, NULL, NULL },
	{ UISkillDescWriteSkeletalMage, UISkillDescWriteSkeletalMageLife, NULL, NULL },
	{ UISkillDescWriteCurseDivided, NULL, NULL, NULL },
	{ UISkillDescWriteLifeTap, NULL, NULL, NULL },
	{ UISkillDescWritePoisonDamage, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteBloodGolem, UISkillDescWriteBloodGolemLife, NULL, NULL },
	{ UISkillDescWriteCurseDivided, NULL, NULL, NULL },
	{ UISkillDescWriteCurse, NULL, NULL, NULL },
	{ UISkillDescWriteBoneWallPrison, NULL, NULL, NULL },
	{ UISkillDescWriteSummonResist, NULL, NULL, NULL },
	{ UISkillDescWriteIronGolem, UISkillDescWriteIronGolemStats, NULL, NULL },
	{ UISkillDescWriteLowerResist, NULL, NULL, NULL },
	{ UISkillDescWritePoisonDamage, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteBoneSpirit, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFireGolem, UISkillDescWriteFireGolemLife, NULL, NULL },
	{ UISkillDescWriteRevive, UISkillDescWriteReviveDuration, NULL, NULL },
	{ UISkillDescWriteSacrifice, UISkillDescWriteSacrificeSelf, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteSmite, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawSmite, NULL },
	{ UISkillDescWriteMight, NULL, NULL, NULL },
	{ UISkillDescWritePrayer, NULL, NULL, NULL },
	{ UISkillDescWriteResistAura, NULL, NULL, NULL },
	{ UISkillDescWriteHolyBolt, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteHolyFire, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteThorns, NULL, NULL, NULL },
	{ UISkillDescWriteDefiance, NULL, NULL, NULL },
	{ UISkillDescWriteResistAura, NULL, NULL, NULL },
	{ UISkillDescWriteZeal, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteCharge, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteBlessedAim, NULL, NULL, NULL },
	{ UISkillDescWriteCleansing, NULL, NULL, NULL },
	{ UISkillDescWriteResistAura, NULL, NULL, NULL },
	{ UISkillDescWriteVengeance, UISkillDescWriteVengeanceBonus, (PFNSKILLDESCDRAW)UISkillDescDrawVengeance, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteBlessedHammer, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawBlessedHammer, NULL },
	{ UISkillDescWriteConcentration, NULL, NULL, NULL },
	{ UISkillDescWriteHolyFreeze, NULL, NULL, NULL },
	{ UISkillDescWriteVigor, NULL, NULL, NULL },
	{ UISkillDescWriteConversion, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteHolyShield, NULL, NULL, NULL },
	{ UISkillDescWriteHolyShock, NULL, NULL, NULL },
	{ UISkillDescWriteSanctuary, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteMeditation, NULL, NULL, NULL },
	{ UISkillDescWriteFistOfTheHeavens, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFanaticism, NULL, NULL, NULL },
	{ UISkillDescWriteConviction, NULL, NULL, NULL },
	{ UISkillDescWriteRedemption, NULL, NULL, NULL },
	{ UISkillDescWriteResistAura, NULL, NULL, NULL },
	{ UISkillDescWriteBash, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawBash, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteHowl, NULL, NULL, NULL },
	{ UISkillDescWriteFindPotion, NULL, NULL, NULL },
	{ UISkillDescWriteLeap, NULL, NULL, NULL },
	{ UISkillDescWriteDoubleSwing, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteWeaponMastery, NULL, NULL, NULL },
	{ UISkillDescWriteTaunt, NULL, NULL, NULL },
	{ UISkillDescWriteShout, NULL, NULL, NULL },
	{ UISkillDescWriteStun, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteDoubleThrow, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawDoubleThrow, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteIncreasedStamina, NULL, NULL, NULL },
	{ UISkillDescWriteFindItem, NULL, NULL, NULL },
	{ UISkillDescWriteLeapAttack, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteConcentrate, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteIronSkin, NULL, NULL, NULL },
	{ UISkillDescWriteBattleCry, NULL, NULL, NULL },
	{ UISkillDescWriteFrenzy, UISkillDescWriteFrenzyLength, (PFNSKILLDESCDRAW)UISkillDescDrawParamDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteIncreasedSpeed, NULL, NULL, NULL },
	{ UISkillDescWriteBattleOrders, NULL, NULL, NULL },
	{ UISkillDescWriteGrimWard, NULL, NULL, NULL },
	{ UISkillDescWriteWhirlwind, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteBerserk, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamFirstPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteNaturalResist, NULL, NULL, NULL },
	{ UISkillDescWriteWarCry, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteBattleCommand, NULL, NULL, NULL },
};

static int sgnSkillDescCount = 156;

static SKILLDESC sgatSkillDescExpansion[60] =
{
	{ UISkillDescWriteRaven, NULL, NULL, NULL },
	{ UISkillDescWritePoisonCreeper, NULL, NULL, NULL },
	{ UISkillDescWriteWerewolf, UISkillDescWriteWerewolfExtra, NULL, NULL },
	{ UISkillDescWriteLycanthropy, NULL, NULL, NULL },
	{ UISkillDescWriteFirestorm, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ UISkillDescWriteOakSage, NULL, NULL, NULL },
	{ UISkillDescWriteSpiritWolf, UISkillDescWriteSummonLife, NULL, NULL },
	{ UISkillDescWriteWerebear, UISkillDescWriteWerebearExtra, NULL, NULL },
	{ UISkillDescWriteBlaze, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementPlain, NULL },
	{ UISkillDescWriteInferno, UISkillDescWriteInfernoMinMana, (PFNSKILLDESCDRAW)UISkillDescDrawInferno, NULL },
	{ UISkillDescWriteCarrionVine, NULL, NULL, NULL },
	{ UISkillDescWriteFeralRage, UISkillDescWriteFeralRageExtra, (PFNSKILLDESCDRAW)UISkillDescDrawParamThirdPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteMaul, UISkillDescWriteMaulExtra, (PFNSKILLDESCDRAW)UISkillDescDrawElementDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteFissure, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteCycloneArmor, NULL, NULL, NULL },
	{ UISkillDescWriteHeartOfWolverine, NULL, NULL, NULL },
	{ UISkillDescWriteDireWolf, UISkillDescWriteSummonLife, NULL, NULL },
	{ UISkillDescWriteRabies, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteFireClaws, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteTwister, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteSolarCreeper, NULL, NULL, NULL },
	{ UISkillDescWriteHunger, UISkillDescWriteHungerExtra, (PFNSKILLDESCDRAW)UISkillDescDrawFlatPercent, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteShockWave, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteSpiritOfBarbs, NULL, NULL, NULL },
	{ UISkillDescWriteGrizzly, UISkillDescWriteSummonLife, NULL, NULL },
	{ UISkillDescWriteFury, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamSecondPair, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteStormDamage, UISkillDescWriteStormExtra, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteStormDamage, UISkillDescWriteStormExtra, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteFireBlast, UISkillDescWriteFireBlastExtra, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteClawMastery, NULL, NULL, NULL },
	{ UISkillDescWriteAttackSkill, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteTigerStrike, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteDragonTalon, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawKickSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteShockWeb, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawElementDamage, NULL },
	{ UISkillDescWriteBladeSentinel, UISkillDescWriteBladeSentinelExtra, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteBurstOfSpeed, NULL, NULL, NULL },
	{ UISkillDescWriteFistsOfFire, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteDragonClaw, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawParamDual, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteChargedBoltSentry, UISkillDescWriteChargedBoltSentryExtra, NULL, NULL },
	{ UISkillDescWriteWakeOfFire, UISkillDescWriteSentryExtra, NULL, NULL },
	{ UISkillDescWritePercentChance, NULL, NULL, NULL },
	{ UISkillDescWriteCloakOfShadows, UISkillDescWriteCloakOfShadowsExtra, NULL, NULL },
	{ UISkillDescWriteCobraStrike, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteBladeFury, UISkillDescWriteInfernoMinMana, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteFade, NULL, NULL, NULL },
	{ UISkillDescWriteShadowWarrior, NULL, NULL, NULL },
	{ UISkillDescWriteClawsOfThunder, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteDragonTail, UISkillDescWriteDragonTailExtra, (PFNSKILLDESCDRAW)UISkillDescDrawKickSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteLightningSentry, UISkillDescWriteSentryExtra, NULL, NULL },
	{ UISkillDescWriteWakeOfInferno, UISkillDescWriteSentryExtra, NULL, NULL },
	{ UISkillDescWriteMindBlast, UISkillDescWriteMindBlastExtra, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteBladesOfIce, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
	{ UISkillDescWriteDragonFlight, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawKickSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingWeapon },
	{ UISkillDescWriteDeathSentry, UISkillDescWriteDeathSentryExtra, NULL, NULL },
	{ UISkillDescWriteBladeShield, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawPlainDamage, NULL },
	{ UISkillDescWriteVenom, NULL, NULL, NULL },
	{ UISkillDescWriteShadowMaster, NULL, NULL, NULL },
	{ UISkillDescWriteRoyalStrike, NULL, (PFNSKILLDESCDRAW)UISkillDescDrawChargeSkill, (PFNSKILLDESCNUMBERS)UISkillDescCalcRatingPair },
};
static int sgnSkillDescExpansionCount = 60;

static inline const SKILLDESC *UISkillDescGetRecord(int nSkill)
{
	if (nSkill < sgnSkillDescCount)
		return &sgatSkillDesc[nSkill];
	nSkill -= 221;
	if (nSkill >= 0 && nSkill < sgnSkillDescExpansionCount)
		return &sgatSkillDescExpansion[nSkill];
	return NULL;
}
static SKILLDESCPLACE sgatSkillDescSheet[12] =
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
};
static BOOL __fastcall UISkillDescHasClassSkill(void);

struct SKILLDESCDIFFICULTY
{
 	BYTE		unobserved_00[28];
 	int			nMonsterAICurseDivisor;
};

static inline int UISkillDescMin(int nFirst, int nSecond)
{
	return nFirst < nSecond ? nFirst : nSecond;
}

static inline int UISkillDescMax(int nFirst, int nSecond)
{
	return nFirst > nSecond ? nFirst : nSecond;
}

static inline int UISkillDescCurseLength(int nLength)
{
	const SKILLDESCDIFFICULTY *ptDifficultyLevel;
	BYTE bDifficulty;

	bDifficulty = GameGetDifficulty();
	ptDifficultyLevel = (const SKILLDESCDIFFICULTY *)DataTblsGetDifficultyLevel(bDifficulty);
#line 135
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

static inline BOOL UISkillDescIsMinOne(int nSkill)
{
	return nSkill == 20 || nSkill == 49 || nSkill == 53;
}

static inline void UISkillDescAddPercent(int *pnValue, int nPercent)
{
	*pnValue += *pnValue * nPercent / 100;
}

static inline void UISkillDescAddFireMastery(const SKILLSTXT *ptSkillTxt, int *pnMin, int *pnMax)
{
	UNIT *ptPlayer;
	int nPercent;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 71) && (!ptSkillTxt || ptSkillTxt->skillpage == 1))
	{
		nPercent = SkillsCalcParamOneByLevel(SKILL_FIRE_MASTERY, SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 61), 1));
		UISkillDescAddPercent(pnMin, nPercent);
		UISkillDescAddPercent(pnMax, nPercent);
	}
}

static inline void UISkillDescAddLightningMastery(const SKILLSTXT *ptSkillTxt, int *pnMin, int *pnMax)
{
	UNIT *ptPlayer;
	int nPercent;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer->dwClassId == 1 && StatsGetState(ptPlayer, 72) && (!ptSkillTxt || ptSkillTxt->skillpage == 2))
	{
		nPercent = SkillsCalcParamOneByLevel(SKILL_LIGHTNING_MASTERY, SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 63), 1));
		UISkillDescAddPercent(pnMin, nPercent);
		UISkillDescAddPercent(pnMax, nPercent);
	}
}

static inline int UISkillDescWriteElementLength(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	Unicode wszNumber[32];
	int nLength;
	DWORD dwString;
	int nLine;

	nLine = 0;
	nLength = SkillsGetELevLen(nSkill, nLevel) * (nLevel - 1) + ptSkillTxt->ELen;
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
		nLine = UISkillDescWriteSeconds(pwszText, dwString, nLength, FALSE);
	}
	return nLine;
}

static inline int UISkillDescWriteElementLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, DWORD dwString)
{
	int nMin, nMax;
	int nBonus;

	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = ptSkillTxt->EMin + nBonus;
	nMax = ptSkillTxt->EMax + nBonus;
	if (!nMin && !nMax && !nBonus)
		return 0;
	nMin = (nMin << ptSkillTxt->HitShift) >> 8;
	nMax = (nMax << ptSkillTxt->HitShift) >> 8;
	if (UISkillDescIsMinOne(nSkill))
		nMin = 1;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
	UISkillDescAddLightningMastery(ptSkillTxt, &nMin, &nMax);
	return UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptSkillTxt->EType, dwString);
}

static inline int UISkillDescWriteCharges(WORD *pwszText, int nCharges)
{
	const WORD *pwszCharges;
	const WORD *pwszOpen;
	const WORD *pwszClose;
	const WORD *pwszSpace;
	char szNumber[16];

	pwszCharges = (const WORD *)D2LangStrGetStringByIndex(21248);
	pwszOpen = (const WORD *)D2LangStrGetStringByIndex(21252);
	pwszClose = (const WORD *)D2LangStrGetStringByIndex(21253);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	Unicode wszNumber[16];
	SStrPrintf(szNumber, sizeof(szNumber), "%d", nCharges);
	D2LangUnicodewin2Unicode(wszNumber, szNumber, 15);
	D2LangUnicodestrcat(pwszText, pwszOpen);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, pwszSpace);
	D2LangUnicodestrcat(pwszText, pwszCharges);
	D2LangUnicodestrcat(pwszText, pwszClose);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteManaCost(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szTenths[32];
	int nLevelMana;
	int nMana;
	int nTenth;
	DWORD dwString;

	Unicode wszTenths[32];
	if (!ptSkillTxt->mana && !ptSkillTxt->lvlmana)
		return 0;
	if (nCharges)
		return UISkillDescWriteCharges(pwszText, nCharges);
	nLevelMana = ptSkillTxt->lvlmana << ptSkillTxt->manashift;
	nMana = ((nLevel - 1) * ptSkillTxt->lvlmana + ptSkillTxt->mana) << ptSkillTxt->manashift;
	if (nSkill != 6)
	{
		if (nMana < 256)
			nMana = 256;
	}
	else if (nMana < 0)
		nMana = 0;
	switch (nSkill)
	{
	case 221:
		dwString = 21777;
		break;
	default:
		dwString = 4255;
		break;
	}
	if (ptSkillTxt->manashift != 8 && nLevelMana <= 256 && nMana <= 3072)
	{
		nTenth = nMana % 256 * 10 / 256;
		nMana /= 256;
		if (nTenth)
		{
			wsprintfA(szTenths, "%d.%d", nMana, nTenth);
			D2LangUnicodetoUnicode(wszTenths, szTenths, 32);
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
			D2LangUnicodestrcat(pwszText, wszTenths);
			D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
			return 1;
		}
		return UISkillDescWriteLabelNumber(pwszText, dwString, nMana, FALSE);
	}
	return UISkillDescWriteLabelNumber(pwszText, dwString, nMana >> 8, FALSE);
}

static const int sgaanSkillDescChargeSkills[3][2] =
{
	{ 321, 259 }, { 322, 274 }, { 323, 269 },
};
extern const int scnSkillDescChargeSkills = 3;
static const int sgaanSkillDescDamageStats[4][2] =
{
	{ 48, 49 }, { 50, 51 }, { 54, 55 }, { 52, 53 },
};

static const DWORD sgadwSkillDescDamageColors[4] = { 1, 9, 3, 3 };

static void __fastcall UISkillDescDrawTwoTexts(const WORD *pwszFirst, const WORD *pwszSecond, int nLeft, int nY, int nRight, DWORD dwFirstColor, DWORD dwSecondColor)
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
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(sgnSkillDesc10108a8c + nY), UIPANELX(nRight), pwszFirst, dwFirstColor);
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(sgnSkillDesc10108a90 + nY), UIPANELX(nRight), pwszSecond, dwSecondColor);
}

static void __fastcall UISkillDescCalcElementDamage(const SKILLSTXT *ptSkillTxt, int nLevel, int *pnMin, int *pnMax, DWORD *pdwColor);
static void __fastcall UISkillDescCalcWeaponDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap, BOOL fWeaponOnly);
static void __fastcall UISkillDescCalcAddedDamage(int *pnMin, int *pnMax, DWORD *pdwColor, UNIT *hWeap, DWORD hSkill);
static void __fastcall UISkillDescDrawMinMax(int nMin, int nMax, DWORD dwColor, int nLeft, int nY, int nRight);

static void __fastcall UISkillDescDrawElementDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nWeaponMin;
	int nWeaponMax;
	int nMin;
	int nMax;
	DWORD dwColor;
	int nSrcDam;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	nSrcDam = ptSkillTxt->SrcDam;
	if (nSrcDam)
	{
		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL, hSkill);
		nMin += nWeaponMin * nSrcDam / 8;
		nMax += nWeaponMax * nSrcDam / 8;
	}
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcElementDamage(const SKILLSTXT *ptSkillTxt, int nLevel, int *pnMin, int *pnMax, DWORD *pdwColor)
{
	int nLength;
	int nBonus;

	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	if (ptSkillTxt->EType == 5)
	{
		*pdwColor = 2;
		nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * (nLevel - 1) + ptSkillTxt->ELen;
		*pnMin = (ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift;
		*pnMax = (ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift;
		*pnMin = (*pnMin * nLength) >> 8;
		*pnMax = (*pnMax * nLength) >> 8;
	}
	else
	{
		*pnMin = (ptSkillTxt->EMin + nBonus) >> (8 - ptSkillTxt->HitShift);
		*pnMax = (ptSkillTxt->EMax + nBonus) >> (8 - ptSkillTxt->HitShift);
	}
	if (UISkillDescIsMinOne(ptSkillTxt->dwSkillId))
		*pnMin = 1;
	UISkillDescAddFireMastery(ptSkillTxt, pnMin, pnMax);
	UISkillDescAddLightningMastery(ptSkillTxt, pnMin, pnMax);
}

static inline int UISkillDescCalcChargePercent(void)
{
	UNIT *ptPlayer;
	DWORD ptStatsList;
	int nCharges;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return 0;
	ptStatsList = StatsFindListByMask(ptPlayer, 16);
	if (!ptStatsList)
		return 0;
	nCharges = StatsListGetValueA(ptStatsList, 318);
	if (!nCharges)
		return 0;
	return SkillsCalcParamOneByLevel(254, SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, 254), 1)) * nCharges;
}

static void __fastcall UISkillDescCalcWeaponDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap, BOOL fWeaponOnly)
{
	int nItem;
	UNIT *ptUnit;
	DWORD dwInventory;
	const ITEMSTXT *ptItemStats;
	const SKILLSTXT *ptSkillTxt;
	int nMinPercent;
	int nMaxPercent;
	int nStat;
	int nStrBonus;
	int nDexBonus;

	nItem = 0;
#line 829
	D2WARN(hSkill);
	ptUnit = UnitGetControlUnit();
	dwInventory = ptUnit->ptInventory;
	if (!hWeap)
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	if (hWeap)
	{
		ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats(hWeap->dwClassId);
#line 839
		D2ASSERT(ptItemStats);
	}
	if (hWeap)
	{
		if (fWeaponOnly)
		{
			*pnMin = StatsUnitCalcMinDamage(hWeap, FALSE);
			*pnMax = StatsUnitCalcMaxDamage(hWeap, FALSE);
		}
		else if (INVENTORYTestCanEquipSlot(ptUnit, dwInventory) != 2)
		{
			*pnMin = StatsUnitGetValue(ptUnit, 21);
			*pnMax = StatsUnitGetValue(ptUnit, 22);
		}
		else
		{
			*pnMin = StatsUnitGetValue(ptUnit, 23);
			*pnMax = StatsUnitGetValue(ptUnit, 24);
		}
	}
	else
	{
		*pnMin = StatsUnitGetValue(ptUnit, 21) + 1;
		*pnMax = StatsUnitGetValue(ptUnit, 22) + 2;
	}
	if (*pnMin < 1)
		*pnMin = 1;
	if (*pnMax < 2)
		*pnMax = 2;
	nPercent += StatsUnitGetValue(ptUnit, 25);
	nPercent += SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 0);
	nMinPercent = StatsUnitGetValue(ptUnit, 18);
	nMaxPercent = StatsUnitGetValue(ptUnit, 17);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	if (ptSkillTxt && ptSkillTxt->Finishing)
	{
		nStat = UISkillDescCalcChargePercent();
		if (nStat)
		{
			nPercent += nStat;
			*pdwColor = 3;
		}
	}
	if (hWeap)
	{
		nStrBonus = ITEMSGetTypeStrBonus(hWeap);
		if (nStrBonus)
			nPercent += (int)StatsUnitGetValue(ptUnit, 0) * nStrBonus / 100;
		nDexBonus = ITEMSGetTypeDexBonus(hWeap);
		if (nDexBonus)
			nPercent += (int)StatsUnitGetValue(ptUnit, 2) * nDexBonus / 100;
		nItem = (int)StatsGetTotalValue(hWeap, 111);
	}
	if (StatsUnitTestDamageRaised(ptUnit))
		*pdwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit))
		*pdwColor = 1;
	*pnMin = *pnMin * (nMinPercent + nPercent + 100) / 100 + nItem + nBonus;
	*pnMax = *pnMax * (nMaxPercent + nPercent + 100) / 100 + nItem + nBonus;
}

static inline void UISkillDescAddChargeDamage(int *pnMin, int *pnMax, DWORD *pdwColor)
{
	UNIT *ptPlayer;
	DWORD ptStatsList;
	int nSkill;
	int nLevel;
	int i;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return;
	ptStatsList = StatsFindListByMask(ptPlayer, 16);
	if (!ptStatsList)
		return;
	for (i = 0; i < 3; i++)
	{
		if (StatsListGetValueA(ptStatsList, sgaanSkillDescChargeSkills[i][0]))
		{
			nSkill = sgaanSkillDescChargeSkills[i][1];
			nLevel = SkillsCalcNodeLevel(ptPlayer, SkillsFindByKey(ptPlayer, nSkill), 1);
			*pnMin += SkillsCalcEMinByLevel(nSkill, nLevel);
			*pnMax += SkillsCalcEMaxByLevel(nSkill, nLevel);
			*pdwColor = 3;
		}
	}
}

static void __fastcall UISkillDescCalcAddedDamage(int *pnMin, int *pnMax, DWORD *pdwColor, UNIT *hWeap, DWORD hSkill)
{
	UNIT *ptUnit;
	int nLow, nHigh;
	int nFirst, nSecond, nLength;
	int i;
	const SKILLSTXT *ptSkillTxt;

	ptUnit = UnitGetControlUnit();
	for (i = 0; i < 4; i++)
	{
		nLow = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][0]);
		nHigh = StatsUnitGetValue(ptUnit, sgaanSkillDescDamageStats[i][1]);
		if (nLow >= nHigh)
			nLow = nHigh;
		*pnMin += nLow;
		*pnMax += nHigh;
		if (nLow || nHigh)
			*pdwColor = sgadwSkillDescDamageColors[i];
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
	if (*pnMin < 1)
		*pnMin = 1;
	if (*pnMax <= *pnMin)
		*pnMax = *pnMin + 1;
	if (hSkill)
	{
		ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
		if (ptSkillTxt && ptSkillTxt->Finishing)
			UISkillDescAddChargeDamage(pnMin, pnMax, pdwColor);
	}
	if (StatsGetState(ptUnit, 16))
	{
		if (!hWeap)
			hWeap = (UNIT *)INVENTORYFindEquippedMatch(ptUnit->ptInventory);
		SkillsAddListRange(ptUnit, pnMin, pnMax, COMPOSITIsRangedAttack(ptUnit));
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
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(nY), UIPANELX(nRight), (WORD *)wszNumber, dwColor);
}

static void __fastcall UISkillDescDrawPlainDamage(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nWeaponMax;
	int nWeaponMin;
	int nMin, nMax;
	int nSrcDam;
	int nBonus;

	nBonus = SkillsCalcLevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (ptSkillTxt->MinDam + nBonus) >> (8 - ptSkillTxt->HitShift);
	nMax = (ptSkillTxt->MaxDam + nBonus) >> (8 - ptSkillTxt->HitShift);
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = 0;
	if (nSrcDam)
	{
		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL, hSkill);
		nMin += nWeaponMin * nSrcDam / 8;
		nMax += nWeaponMax * nSrcDam / 8;
	}
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawElementPlain(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nSrcDam;
	int nBonus;
	int nMin, nMax;

	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nBonus += SkillsCalcLevDamage(ptSkillTxt->dwSkillId, nLevel);
	nSrcDam = ptSkillTxt->SrcDam;
	dwColor = 0;
	nMin = (((ptSkillTxt->EMin + ptSkillTxt->MinDam + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	nMax = (((ptSkillTxt->EMax + ptSkillTxt->MaxDam + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
	UISkillDescAddLightningMastery(ptSkillTxt, &nMin, &nMax);
	if (nSrcDam)
	{
		int nWeaponMin;
		int nWeaponMax;

		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL, hSkill);
		nMin += nWeaponMin * nSrcDam / 8;
		nMax += nWeaponMax * nSrcDam / 8;
	}
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawInferno(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nBonus;
	int nMin, nMax;

	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 25) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 25) >> 8;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
	UISkillDescAddLightningMastery(ptSkillTxt, &nMin, &nMax);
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
	int nStat;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwInventory;

	ptUnit = UnitGetControlUnit();
	*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
#line 1029
	D2WARN(hSkill);
	if (!hWeap)
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	}
	if (hWeap && D2CommonITEMSGetType(hWeap) == 38)
	{
		*pnFirst = 0;
		*pdwFirstColor = 0;
	}
	nToHit = SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 1);
	nToHit += (int)StatsGetTotalValue(ptUnit, 119);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
	nToHit += ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit;
	if (ptSkillTxt && ptSkillTxt->Finishing)
	{
		nStat = StatsUnitGetValue(ptUnit, 325);
		if (nStat)
		{
			nToHit += nStat;
			*pdwFirstColor = 3;
		}
	}
	*pnFirst = *pnFirst * nToHit / 100 + *pnFirst;
	*pdwFirstColor = 0;
	if (StatsUnitTestToHitRaised(ptUnit))
		*pdwFirstColor = 3;
	if (StatsUnitTestToHitLowered(ptUnit))
		*pdwFirstColor = 1;
}

extern void __fastcall UISkillDescCalcThrownAttackRating(int *pnFirst, DWORD *pdwFirstColor, int nPercent, int nBonus, int nLevel, DWORD hSkill, UNIT *hWeap);   __inline void __fastcall UISkillDescCalcThrownAttackRating(int *pnFirst, DWORD *pdwFirstColor, int nPercent, int nBonus, int nLevel, DWORD hSkill, UNIT *hWeap)
{
	UNIT *ptUnit;
	int nToHit;
	const SKILLSTXT *ptSkillTxt;
	DWORD dwInventory;

	ptUnit = UnitGetPlayer();
	*pnFirst = (int)UnitGetAttackerIndexedValue(ptUnit);
	nToHit = 0;
#line 1078
	D2WARN(hSkill);
	if (!hWeap)
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
	}
	if (hWeap && D2CommonITEMSGetType(hWeap) == 38)
	{
		*pnFirst = 0;
		*pdwFirstColor = 0;
	}
	if (StatsGetState(ptUnit, 78))
		nToHit = SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 1);
	nToHit += (int)StatsGetTotalValue(ptUnit, 119);
	ptSkillTxt = (const SKILLSTXT *)SkillsGetNodeTypeRecord(hSkill);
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
static void __fastcall UISkillDescDrawWeaponPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus, int nLeft, int nY, int nRight, BOOL fElement);

static void __fastcall UISkillDescDrawElementDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMin;
	int nMax;
	DWORD dwColor;
	int nSrcDam;

	if (UnitIsBarbarian(UnitGetControlUnit()))
	{
		UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, 0, 0, nLeft, nY, nRight, TRUE);
		return;
	}
	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nMin, &nMax, &dwColor);
	nSrcDam = ptSkillTxt->SrcDam;
	if (nSrcDam)
	{
		int nWeaponMin;
		int nWeaponMax;

		UISkillDescCalcWeaponDamage(&nWeaponMin, &nWeaponMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
		UISkillDescCalcAddedDamage(&nWeaponMin, &nWeaponMax, &dwColor, NULL, hSkill);
		nMin += nWeaponMin * nSrcDam / 8;
		nMax += nWeaponMax * nSrcDam / 8;
	}
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescCalcWeaponTotal(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap)
{
	UISkillDescCalcWeaponDamage(pnMin, pnMax, pdwColor, nPercent, nBonus, hSkill, hWeap, FALSE);
	UISkillDescCalcAddedDamage(pnMin, pnMax, pdwColor, hWeap, hSkill);
}

static BOOL __fastcall UISkillDescCalcWeaponPair(int *pnMin, int *pnMax, DWORD *pdwColor, int *pnSecondMin, int *pnSecondMax, DWORD *pdwSecondColor, DWORD hSkill, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus);

static void __fastcall UISkillDescDrawWeaponPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, PFNSKILLDESCDAMAGE pfnDamageCallback, int nPercent, int nBonus, int nLeft, int nY, int nRight, BOOL fElement)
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
	if (fElement)
		UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nElementMin, &nElementMax, &dwColor);
	dwSecondColor = dwColor;
	nSrcDam = ptSkillTxt->SrcDam;
#line 1476
	D2ASSERT(pfnDamageCallback);
	UISkillDescCalcWeaponPair(&nMin, &nMax, &dwColor, &nSecondMin, &nSecondMax, &dwSecondColor, hSkill, pfnDamageCallback, nPercent, nBonus);
	if (nMin && nMax)
	{
		nMin = nElementMin + nSrcDam * nMin / 8;
		nMax = nSrcDam * nMax / 8 + nElementMax;
	}
	if (nSecondMin && nSecondMax)
	{
		nSecondMin = nElementMin + nSrcDam * nSecondMin / 8;
		nSecondMax = nSrcDam * nSecondMax / 8 + nElementMax;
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
	if (ptFirst && ptSecond && D2CommonITEMSGetType(ptFirst) != 38)
	{
		if (D2CommonITEMSGetType(ptSecond) == 38)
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
#line 1128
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
#line 1168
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
	nMin += nWeaponMin * nSrcDam / 8;
	nMax += nWeaponMax * nSrcDam / 8;
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

extern void UISkillDescCalcPotionDamage(const MISSILESTXT *ptMissile, int *pnMin, int *pnMax, DWORD *pdwColor);   __inline void UISkillDescCalcPotionDamage(const MISSILESTXT *ptMissile, int *pnMin, int *pnMax, DWORD *pdwColor)
{
	Unicode wszText[256];
	int nMin, nMax;
	int nSeconds;

	*pdwColor = 0;
	nMin = ptMissile->EMin + ptMissile->nMinDamage;
	nMax = ptMissile->EMax + ptMissile->nMaxDamage;
	switch (ptMissile->EType)
	{
	case 5:
		*pdwColor = 2;
		nSeconds = ptMissile->ELen / 25;
		if (nSeconds <= 0)
			nSeconds = 1;
		nMin /= nSeconds;
		nMax /= nSeconds;
		break;
	case 4:
		*pdwColor = 3;
		break;
	case 1:
		*pdwColor = 1;
		break;
	case 2:
		*pdwColor = 4;
		break;
	}
	nMax = UISkillDescMax(nMax, nMin);
	*pnMin = (nMin << ptMissile->HitShift) >> 8;
	*pnMax = (nMax << ptMissile->HitShift) >> 8;
}

static void __fastcall UISkillDescCalcThrownDamage(int *pnMin, int *pnMax, DWORD *pdwColor, int nPercent, int nBonus, DWORD hSkill, UNIT *hWeap)
{
	UNIT *ptUnit;
	const MISSILESTXT *ptMissile;
	int nRaise;
	int nStat;
	DWORD dwInventory;

	*pnMin = 0;
	*pnMax = 0;
	nRaise = 0;
	ptUnit = UnitGetControlUnit();
	if (!hWeap)
	{
		dwInventory = ptUnit->ptInventory;
		hWeap = (UNIT *)INVENTORYFindEquippedMatch(dwInventory);
#line 1567
		D2WARN(hWeap);
	}
	if (!ITEMSGetTypeThrowable(hWeap))
		return;
	if (D2CommonITEMSIsA(hWeap, 38))
	{
		ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(ITEMSGetTypeMissileType(hWeap));
		if (ptMissile)
			UISkillDescCalcPotionDamage(ptMissile, pnMin, pnMax, pdwColor);
		return;
	}
	nStat = ITEMSGetTypeStrBonus(hWeap);
	if (nStat)
		nRaise = (int)StatsUnitGetValue(ptUnit, 0) * nStat / 100;
	nStat = ITEMSGetTypeDexBonus(hWeap);
	if (nStat)
		nRaise += (int)StatsUnitGetValue(ptUnit, 2) * nStat / 100;
	if (StatsGetState(ptUnit, 78))
		nRaise += SkillsGetItemSkillValueAny(ptUnit, 0, hWeap, 0, hSkill, 0);
	*pnMin = (int)StatsGetTotalValue(hWeap, 159);
	*pnMax = (int)StatsGetTotalValue(hWeap, 160);
	*pnMin = *pnMin * nRaise / 100 + *pnMin;
	*pnMax = *pnMax * nRaise / 100 + *pnMax;
	if (StatsGetState(ptUnit, 16))
		*pdwColor = 1;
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
	UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcThrownDamage, 0, 0, nLeft, nY, nRight, TRUE);
}

static void __fastcall UISkillDescDrawParamFirstPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
	nPercent = SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL, FALSE);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawParamSecondPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
	nPercent = SkillsCalcParamThreeByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL, FALSE);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawParamThirdPair(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nPercent;

	dwColor = 0;
	nPercent = SkillsCalcParamFiveByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, 0, hSkill, NULL, FALSE);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawParamDual(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *hUnit;

	hUnit = UnitGetPlayer();
#line 1753
	D2ASSERTMSG(UnitIsBarbarian(hUnit), "UnitCanCarryTwoWeapons (hUnit)");
	UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel), 0, nLeft, nY, nRight, TRUE);
}

static void __fastcall UISkillDescDrawBash(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nMax;
	int nMin;
	DWORD dwColor;
	int nBonus;
	int nPercent;

	dwColor = 0;
	nBonus = SkillsCalcParamThreeByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	nPercent = SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, nPercent, nBonus, hSkill, NULL, FALSE);
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawFlatPercent(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nMin;
	int nMax;
	int nPercent;

	dwColor = 0;
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
	nPercent = SkillsGetTypeParamFive(D2CommonSkillsGetNodeType(hSkill));
	nMin += nMin * nPercent / 100;
	nMax += nMax * nPercent / 100;
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, hSkill);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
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
	int nStrBonus;
	int nDexBonus;
	int nMinPercent;
	int nMaxPercent;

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
	nStrBonus = ITEMSGetTypeStrBonus(ptItem);
	if (nStrBonus)
		nPercent += (int)StatsUnitGetValue(ptUnit, 0) * nStrBonus / 100;
	nDexBonus = ITEMSGetTypeDexBonus(ptItem);
	if (nDexBonus)
		nPercent += (int)StatsUnitGetValue(ptUnit, 2) * nDexBonus / 100;
	nPercent += StatsUnitGetValue(ptUnit, 25);
	nMinPercent = StatsUnitGetValue(ptUnit, 18);
	nMaxPercent = StatsUnitGetValue(ptUnit, 17);
	if (StatsUnitTestDamageRaised(ptUnit))
		dwColor = 3;
	if (StatsUnitTestDamageLowered(ptUnit))
		dwColor = 1;
	UISkillDescDrawMinMax((nPercent * nMin + nMinPercent) / 100 + nMin, (nPercent * nMax + nMaxPercent) / 100 + nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawVengeance(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	DWORD dwColor;
	int nMin;
	int nMax;
	UNIT *ptUnit;
	UNIT *hWeap;
	BOOL fTwoHanded;
	int nPercent;
	int nStatMin, nStatMax;

	nMin = 0;
	nMax = 0;
	dwColor = 0;
	UISkillDescCalcWeaponDamage(&nMin, &nMax, &dwColor, 0, 0, hSkill, NULL, FALSE);
	ptUnit = UnitGetControlUnit();
	nPercent = SkillsCalcParamOneByLevel(SKILL_VENGEANCE, nLevel);
	hWeap = (UNIT *)UnitGetActiveWeapon(ptUnit, TRUE);
	if (hWeap)
	{
		fTwoHanded = INVENTORYTestCanEquipSlot(ptUnit, ptUnit->ptInventory) == 2;
		nStatMin = StatsUnitCalcMinDamage(hWeap, fTwoHanded);
		nStatMax = StatsUnitCalcMaxDamage(hWeap, fTwoHanded);
	}
	else
	{
		nStatMin = StatsUnitGetValue(ptUnit, 21);
		nStatMax = StatsUnitGetValue(ptUnit, 22);
	}
	if (nStatMin <= 1)
		nStatMin = 1;
	if (nStatMax <= 2)
		nStatMax = 2;
	nMin += nStatMin * nPercent * 3 / 100;
	nMax += nStatMax * nPercent * 3 / 100;
	UISkillDescCalcAddedDamage(&nMin, &nMax, &dwColor, NULL, 0);
	UISkillDescDrawMinMax(nMin, nMax, dwColor, nLeft, nY, nRight);
}

static void __fastcall UISkillDescDrawBlessedHammer(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UNIT *ptUnit;
	const MISSILESTXT *ptMissile;
	int nMin, nMax;
	int nPercent;
	int nRaise;
	int nBonus;

	ptUnit = UnitGetPlayer();
	if (GameIsExpansion())
	{
		int nElementMin;
		int nElementMax;
		DWORD dwColor;

		nElementMin = 0;
		nElementMax = 0;
		dwColor = 0;
		UISkillDescCalcElementDamage(ptSkillTxt, nLevel, &nElementMin, &nElementMax, &dwColor);
		nPercent = SkillsCalcStateDamage(ptUnit);
		nElementMin += nPercent * nElementMin / 100;
		nElementMax += nPercent * nElementMax / 100;
		UISkillDescDrawMinMax(nElementMin, nElementMax, dwColor, nLeft, nY, nRight);
	}
	else
	{
		ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(640);
		nMin = ptMissile->nMinDamage;
		nMax = ptMissile->nMaxDamage;
		nRaise = StatsUnitGetValue(ptUnit, 25);
		nBonus = MissileCalcLevDamage(640, nLevel);
		nMin += nBonus;
		nMax += nBonus;
		UISkillDescDrawMinMax(nRaise * nMin / 100 + nMin, nRaise * nMax / 100 + nMax, 0, nLeft, nY, nRight);
	}
}

static int __fastcall UISkillDescWriteDamageLine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel);

static int __fastcall UISkillDescWriteAttackSkill(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLength(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = ptSkillTxt->LevToHit * (nLevel - 1) + ptSkillTxt->ToHit;
	if (nValue)
		UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteSeconds(WORD *pwszText, DWORD dwString, int nValue, BOOL fSigned)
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
		if (fSigned)
			wsprintfA(szNumber, "+%d.%d", nWhole, nTenth);
		else
			wsprintfA(szNumber, "%d.%d", nWhole, nTenth);
	}
	else
	{
		if (fSigned)
			wsprintfA(szNumber, "+%d", nWhole);
		else
			wsprintfA(szNumber, "%d", nWhole);
	}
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
		case 6:
			dwString = 3524;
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
	int nMin, nMax, nBonus;

	Unicode wszNumber[32];
	nBonus = SkillsCalcLevDamage(nSkill, nLevel);
	nMin = ptSkillTxt->MinDam + nBonus;
	nMax = ptSkillTxt->MaxDam + nBonus;
	if (!nMin && !nMax && !nBonus)
		return 0;
	nMin = (nMin << ptSkillTxt->HitShift) >> 8;
	nMax = (nMax << ptSkillTxt->HitShift) >> 8;
	if ((nMin || nMax) && nMin != nMax)
	{
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	}
	else
	{
		if (nMin >= 0)
			wsprintfA(szSingle, "+%d", nMin);
		else
			wsprintfA(szSingle, "%d", nMin);
		D2LangUnicodetoUnicode(wszNumber, szSingle, 32);
	}
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4256));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteInnerSight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamFiveByLevel(nSkill, nLevel));
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumber(pwszText, 4277, nValue, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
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

static int __fastcall UISkillDescWriteSlowMissiles(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamFiveByLevel(nSkill, nLevel));
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4321, nValue, 4275, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteMultipleShot(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(SKILL_MULTIPLE_SHOT, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4261, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWritePercentChance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE);
}

static int __fastcall UISkillDescWritePenetrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteChargedStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4326, nValue, 4327, FALSE);
	return 1;
}

static int __fastcall UISkillDescWritePoisonJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nLength;
	int nBonus;
	int nMin, nMax;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return nCount + 1;
}

static int __fastcall UISkillDescWritePlagueJavelin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nLength;
	int nBonus;
	int nMin, nMax;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return nCount + 1;
}

static int __fastcall UISkillDescWriteStrafe(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = UISkillDescMin((int)SkillsGetTypeParamThree(nSkill) + nLevel, SkillsGetTypeParamFour(nSkill));
	return UISkillDescWriteLabelNumberUnit(pwszText, 4340, nValue, 4341, FALSE) + nCount;
}

static inline void UISkillDescCalcMissileFire(int nMissile, int nLevel, int *pnMin, int *pnMax)
{
	const MISSILESTXT *ptMissile;
	int nBonus;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(nMissile);
	nBonus = MissileCalcELevDamage(nMissile, nLevel);
	*pnMin = (((ptMissile->EMin + nBonus) << ptMissile->HitShift) * 75) >> 8;
	*pnMax = (((ptMissile->EMax + nBonus) << ptMissile->HitShift) * 75) >> 8;
	UISkillDescAddFireMastery(NULL, pnMin, pnMax);
}

static int __fastcall UISkillDescWriteImmolationArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	const MISSILESTXT *ptMissile;
	int nMin, nMax;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_IMMOLATIONFIRE);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescCalcMissileFire(MISSILE_IMMOLATIONFIRE, nLevel, &nMin, &nMax);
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
	UISkillDescWriteSeconds(pwszText, 4336, ptMissile->LevRange * nLevel + ptMissile->Range, FALSE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 4337);
	return 1;
}

static int __fastcall UISkillDescWriteDopplezon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFend(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteFreezingRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteYards(pwszText, 4270, ptSkillTxt->Param[0]);
	return 1;
}

static int __fastcall UISkillDescWriteFreezingArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLength;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(nSkill, nLevel) * (nLevel - 1) + ptSkillTxt->ELen;
	UISkillDescWriteSeconds(pwszText, 4316, nLength, FALSE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static inline int UISkillDescWriteMonsterLife(WORD *pwszText, int nMonster, int nFlat, int nPercent)
{
	const MONSTATS *ptMonStats;
	char szNumber[32];
	int nDifficulty;
	int nValue;

	nDifficulty = GameGetDifficulty();
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(nMonster);
	if (!ptMonStats)
		return 0;
	nValue = (ptMonStats->MaxHP[nDifficulty] + ptMonStats->anMinHP[nDifficulty]) / 2;
	nValue += nValue * nPercent / 100;
	nValue += nFlat;
	if (!nValue)
		return 0;
	Unicode wszNumber[32];
	wsprintfA(szNumber, "%d", nValue);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4294));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteValkyrie(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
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
	UISkillDescWriteMonsterLife(pwszText, 357, 0, ptSkillTxt->Param[0] * nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteLightningStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteLightningFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4326, nValue, 4279, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteImpale(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = ptSkillTxt->Param[5] - SkillsCalcCurveParamThree(nLevel, nSkill);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4319, nValue, 4275, FALSE);
	nValue = SkillsCalcToHitByLevel(SKILL_IMPALE, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(SKILL_IMPALE, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteIceArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLength;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(nSkill, nLevel) * (nLevel - 1) + ptSkillTxt->ELen;
	UISkillDescWriteSeconds(pwszText, 4316, nLength, FALSE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteGuidedArrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(SKILL_GUIDED_ARROW, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteJab(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(SKILL_JAB, nLevel);
	nCount += UISkillDescWriteLabelNumberPerTarget(pwszText, 4256, nValue);
	nValue = SkillsCalcToHitByLevel(SKILL_JAB, nLevel);
	return UISkillDescWriteLabelNumberPerTarget(pwszText, 4274, nValue) + nCount;
}

static int __fastcall UISkillDescWriteJabHits(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(10837));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteWarmth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(SKILL_WARMTH, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, FALSE);
}

static int __fastcall UISkillDescWriteChargedBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(SKILL_CHARGED_BOLT, nLevel);
	nCount += UISkillDescWriteNumberLabel(pwszText, 4279, nValue, FALSE);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteFrozenArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamFiveByLevel(SKILL_FROZEN_ARMOR, nLevel), FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(SKILL_FROZEN_ARMOR, nLevel), FALSE);
	nValue = SkillsCalcParamOneByLevel(SKILL_FROZEN_ARMOR, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szRange[32];
	DWORD dwString;
	int nValue;
	int nBonus;
	int nMin, nMax;

	Unicode wszRange[32];
	nValue = (((ptSkillTxt->lvlmana * (nLevel - 1) + ptSkillTxt->mana) * 25 / 2) << ptSkillTxt->manashift) >> 8;
	UISkillDescWriteLabelNumberUnit(pwszText, 4255, nValue, 4286, FALSE);
	UISkillDescWriteYards(pwszText, 4310, (int)SkillsCalcParamOneByLevel(nSkill, nLevel) / 4);
	UISkillDescWriteElementLength(pwszText, nSkill, ptSkillTxt, nLevel);
	switch (ptSkillTxt->EType)
	{
	case 1:
		dwString = 4257;
		break;
	case 4:
		dwString = 4258;
		break;
	default:
		return 1;
	}
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 25) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 25) >> 8;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
	wsprintfA(szRange, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszRange, szRange, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszRange);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteStaticField(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteStaticWeakens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	return UISkillDescWriteLabelNumberUnit(pwszText, 4285, ptSkillTxt->Param[3], 4275, FALSE);
}

static int __fastcall UISkillDescWriteTelekinesis(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteNova(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nBonus;
	int nMin, nMax;
	DWORD dwString;

	Unicode wszFirst[32];
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nSkill == 44)
		UISkillDescWriteElementLength(pwszText, nSkill, ptSkillTxt, nLevel);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = ((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) >> 8;
	nMax = ((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) >> 8;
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
		return 1;
	}
	UISkillDescAddLightningMastery(ptSkillTxt, &nMin, &nMax);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptSkillTxt->EType, dwString);
	return 1;
}

static int __fastcall UISkillDescWriteIceBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamOneByLevel(SKILL_ICE_BLAST, nLevel), FALSE);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteBlaze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	const MISSILESTXT *ptStats;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptStats = NULL;
	switch (nSkill)
	{
	case 46:
		ptStats = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_BLAZE);
		break;
	case 229:
		ptStats = (const MISSILESTXT *)MissileTblsGetMissile(455);
		break;
	}
#line 2915
	D2ASSERT(ptStats);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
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
	if (nSkill != 229)
		UISkillDescWriteSeconds(pwszText, 4336, ptStats->LevRange * nLevel + ptStats->Range, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFireWall(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	const MISSILESTXT *ptMissile;
	int nValue;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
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
		nBonus = SkillsCalcELevDamage(nSkill, nLevel);
		nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
		nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
		UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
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
		UISkillDescWriteSeconds(pwszText, 4336, ptMissile->LevRange * nLevel + ptMissile->Range, FALSE);
		return 1;
	}
}

static int __fastcall UISkillDescWriteEnchant(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLine = UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE) + nLine + nCount;
}

static int __fastcall UISkillDescWriteChainLightning(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = (int)SkillsCalcParamThreeByLevel(nSkill, nLevel) / 5;
	UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFireBallRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	return UISkillDescWriteYards(pwszText, 4270, ((const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FIREBALL))->Param1);
}

static int __fastcall UISkillDescWriteShiverArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteElementLength(pwszText, nSkill, ptSkillTxt, nLevel);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE) + nLine + nCount;
}

static int __fastcall UISkillDescWriteGlacialRadius(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
}

static int __fastcall UISkillDescWriteGlacialSpike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4316, SkillsCalcParamThreeByLevel(SKILL_GLACIAL_SPIKE, nLevel), FALSE);
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}
static int __fastcall UISkillDescWriteMeteor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescCalcMissileFire(MISSILE_METEORFIRE, nLevel, &nMin, &nMax);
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
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteThunderStorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteEnergyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 4275, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBlizzard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MISSILESTXT *ptStats;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptStats = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_BLIZZARDCENTER);
#line 3131
	D2ASSERT(ptStats);
	UISkillDescWriteSeconds(pwszText, 4272, ptStats->LevRange * nLevel + ptStats->Range, FALSE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteChillingArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFireMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4257, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteHydra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 4366);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteLightningMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4259, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteMasteryPercent(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, FALSE);
}

static int __fastcall UISkillDescWriteCurse(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteCurseDivided(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, UISkillDescCurseLength(SkillsCalcParamThreeByLevel(nSkill, nLevel)), FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteLowerResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[4], ptSkillTxt->Param[5]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4308, nValue, 4275, FALSE);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE)
		+ nLine;
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteDamageTaken(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = (int)SkillsGetTypeParamFive(SKILL_NECROMANCER_START);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4289, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteTargetDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = -(int)SkillsGetTypeParamFive(SKILL_WEAKEN);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4290, nValue, 4275, FALSE);
}

static int __fastcall UISkillDescWriteTeeth(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4280, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteBoneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 10002, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletonMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteSkeletonStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MONSTATS *ptMonStats;
	int nDifficulty;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nMin, nMax;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(363);
	nDifficulty = GameGetDifficulty();
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 69);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nMin = ptMonStats->pnAttack1MinDamage[nDifficulty];
	nMax = ptMonStats->pnAttack1MaxDamage[nDifficulty];
	nMin += (int)SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nSkillLevel;
	nMax += (int)SkillsGetTypeParamTwo(SKILL_SKELETON_MASTERY) * nSkillLevel;
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 0, 4256);
	UISkillDescWriteMonsterLife(pwszText, 363, (int)SkillsGetTypeParamOne(SKILL_SKELETON_MASTERY) * nSkillLevel, 0);
	return 1;
}
static int __fastcall UISkillDescWriteRaiseSkeleton(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel == 1)
		UISkillDescWriteNumberLabel(pwszText, 4347, 1, FALSE);
	else
		UISkillDescWriteNumberLabel(pwszText, 4296, nLevel, FALSE);
	return 1;
}

static int __fastcall UISkillDescWritePoisonDagger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLength;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return 1;
}

static inline int UISkillDescWriteRadius(WORD *pwszText, int nRadius)
{
	char szNumber[32];
	int nTenths;
	int nTenth;
	int nWhole;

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
static int __fastcall UISkillDescWriteCorpseExplosion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteRadius(pwszText, SkillsCalcParamThreeByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteCorpseDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteClayGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MONSTATS *ptMonStats;
	int nDifficulty;
	int nMin, nMax;
	int nPercent;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(289);
	nDifficulty = GameGetDifficulty();
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nMin = ptMonStats->pnAttack1MinDamage[nDifficulty];
	nMax = ptMonStats->pnAttack1MaxDamage[nDifficulty];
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
	UISkillDescWriteMonsterLife(pwszText, 289, 0, (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel + ptSkillTxt->Param[0] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteIronMaiden(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteBoneWallPrison(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, ptSkillTxt->Param[1], FALSE);
	UISkillDescWriteMonsterLife(pwszText, 344, 0, ptSkillTxt->Param[0] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteGolemMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
	nValue = ptSkillTxt->Param[0] * nLevel;
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletalMageLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteMonsterLife(pwszText, 364, 0, 0);
	return 1;
}

static int __fastcall UISkillDescWriteSkeletalMage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel == 1)
		nCount += UISkillDescWriteNumberLabel(pwszText, 4297, 1, FALSE);
	else
		nCount += UISkillDescWriteNumberLabel(pwszText, 4298, nLevel, FALSE);
	return nCount;
}

static int __fastcall UISkillDescWriteLifeTap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4304, nValue, 4333, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWritePoisonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLength;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return 1;
}

static int __fastcall UISkillDescWriteBoneSpirit(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteFireGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;

	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	UISkillDescWriteMonsterLife(pwszText, 292, 0, (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel);
	return 1;
}

static int __fastcall UISkillDescWriteFireGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MONSTATS *ptMonStats;
	int nDifficulty;
	int nMin, nMax;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(292);
	nDifficulty = GameGetDifficulty();
	nMin = ptMonStats->pnAttack1MinDamage[nDifficulty];
	nMax = ptMonStats->pnAttack1MaxDamage[nDifficulty];
	nMin += (int)SkillsCalcParamThreeByLevel(nSkill, nLevel) * nMin / 100;
	nMax += (int)SkillsCalcParamThreeByLevel(nSkill, nLevel) * nMax / 100;
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 1, 0);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 4356, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteReviveDuration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteRevive(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel == 1)
		UISkillDescWriteNumberLabel(pwszText, 4357, 1, FALSE);
	else
		UISkillDescWriteNumberLabel(pwszText, 4358, nLevel, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBloodGolemLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;

	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	UISkillDescWriteMonsterLife(pwszText, 290, 0, (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel);
	return 1;
}

static int __fastcall UISkillDescWriteBloodGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MONSTATS *ptMonStats;
	int nDifficulty;
	int nPercent;
	int nMin, nMax;
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(290);
	nDifficulty = GameGetDifficulty();
	nMin = ptMonStats->pnAttack1MinDamage[nDifficulty];
	nMax = ptMonStats->pnAttack1MaxDamage[nDifficulty];
	nPercent = ptSkillTxt->Param[3] * (nLevel - 1);
	UISkillDescWriteRangeLine(pwszText, nPercent * nMin / 100 + nMin, nPercent * nMax / 100 + nMax, 0, 4256);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4334, nValue, 4335, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteSummonResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4308, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteIronGolemStats(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MONSTATS *ptMonStats;
	int nDifficulty;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;

	ptMonStats = (const MONSTATS *)MonsterTblsGetStats(291);
	nDifficulty = GameGetDifficulty();
	UISkillDescWriteRangeLine(pwszText, ptMonStats->pnAttack1MinDamage[nDifficulty], ptMonStats->pnAttack1MaxDamage[nDifficulty], 0, 4256);
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 79);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	UISkillDescWriteMonsterLife(pwszText, 291, 0, (int)SkillsGetTypeParamOne(SKILL_GOLEM_MASTERY) * nSkillLevel);
	return 1;
}
static int __fastcall UISkillDescWriteIronGolem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel > 1)
	{
		nValue = SkillsCalcParamOneByLevel(nSkill, nLevel - 1);
		UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4365));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	return 1;
}

static int __fastcall UISkillDescWriteSacrifice(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(SKILL_PALADIN_START, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = SkillsCalcToHitByLevel(SKILL_PALADIN_START, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteSacrificeSelf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteSmite(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(SKILL_SMITE, nLevel);
	if (nValue > 250)
		nValue = 250;
	nCount += UISkillDescWriteSeconds(pwszText, 4302, nValue, FALSE);
	nValue = SkillsCalcParamThreeByLevel(SKILL_SMITE, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteMight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWritePrayer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumber(pwszText, 4304, nValue, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine + nCount;
}

static int __fastcall UISkillDescWriteResistAura(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteHolyBolt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	int nCount;
	int nMin, nMax;

	Unicode wszNumber[32];
	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nMin = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nMax = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4304));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	nCount++;
	return UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0) + nCount;
}

static int __fastcall UISkillDescWriteHolyFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szDash[32];
	char szNumber[32];
	int nBonus;
	int nMin, nMax;

	Unicode wszDash[32];
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift;
	nMax = (ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift;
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
		UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
		return 1;
	}
}

static int __fastcall UISkillDescWriteThorns(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 0;
}

static int __fastcall UISkillDescWriteDefiance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteZeal(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = UISkillDescMin(ptSkillTxt->Param[4] + nLevel - 1, ptSkillTxt->Param[5]);
	nCount += UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteCharge(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 0;
}

static int __fastcall UISkillDescWriteBlessedAim(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteCleansing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4328, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteVengeanceBonus(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteVengeance(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4329, nValue, 4275, TRUE);
	return UISkillDescWriteElementLength(pwszText, nSkill, ptSkillTxt, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteBlessedHammer(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MISSILESTXT *ptMissile;
	int nBonus;

	if (GameIsExpansion())
		return UISkillDescWriteAttackSkill(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(640);
	nBonus = MissileCalcLevDamage(640, nLevel);
	UISkillDescWriteMinMax(pwszText, 4256, ptMissile->nMinDamage + nBonus, ptMissile->nMaxDamage + nBonus, TRUE, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteMinMax(WORD *pwszText, DWORD dwString, int nMin, int nMax, BOOL fSigned, BOOL fSpace)
{
	char szNumber[32];

	if (nMin == nMax)
		return UISkillDescWriteLabelNumber(pwszText, dwString, nMin, fSigned);
	Unicode wszNumber[32];
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	if (fSigned)
		wsprintfA(szNumber, "+%d-%d", nMin, nMax);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	if (fSpace)
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3995));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteConcentration(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;
	int nLine;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nCount += nLine;
	nValue = (int)SkillsGetTypeParamFive(nSkill);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4330, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteHolyFreeze(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLine;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	nLine = UISkillDescWriteLabelNumberUnit(pwszText, 4331, nValue, 4275, FALSE);
	return UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel))
		+ nLine;
}

static int __fastcall UISkillDescWriteVigor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteConversion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4352, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteHolyShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	UNIT *ptPlayer;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamFive(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4363, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4283, nValue, 4275, TRUE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	ptPlayer = UnitGetPlayer();
	nMin = SkillsCalcValueA(nSkill, ptPlayer, nLevel);
	nMax = SkillsCalcValueB(nSkill, ptPlayer, nLevel);
	UISkillDescWriteMinMax(pwszText, 3468, nMin, nMax, TRUE, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteHolyShock(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];

	Unicode wszNumber[32];
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	wsprintfA(szNumber, "1-%d", SkillsCalcParamThreeByLevel(nSkill, nLevel));
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4259));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(10052));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteSanctuary(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 22300, TRUE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteMeditation(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4342, nValue, 4275, TRUE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteFistOfTheHeavens(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MISSILESTXT *ptMissile;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(MISSILE_FISTOFTHEHEAVENSBOLT);
	nBonus = MissileCalcELevDamage(MISSILE_FISTOFTHEHEAVENSBOLT, nLevel);
	nMin = ptMissile->EMin + nBonus;
	nMax = ptMissile->EMax + nBonus;
	if (nMin || nMax || nBonus)
	{
		if (nSkill >= 34 && nSkill <= 35)
			nMin = 1;
		else
			nMin = (nMin << ptMissile->HitShift) >> 8;
		UISkillDescWriteRangeLine(pwszText, nMin, (nMax << ptMissile->HitShift) >> 8, ptMissile->EType, 4345);
	}
	return 1;
}

static int __fastcall UISkillDescWriteFanaticism(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4359, nValue, 4275, TRUE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteConviction(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 22299, nValue, 4275, FALSE);
	nValue = -SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[4], ptSkillTxt->Param[5]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, FALSE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteRedemption(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4360, nValue, 4361, FALSE);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[2], ptSkillTxt->Param[3]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4362, nValue, 4275, FALSE);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return 1;
}

static int __fastcall UISkillDescWriteWeaponMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	Unicode wszText[128];
	D2LangUnicodesprintf(128, wszText, (DWORD)D2LangStrGetStringByIndex(21776), SkillsCalcCurveValue(nLevel, 0, 25));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(pwszText, wszText);
	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 1);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsGetDifficultyTableEntry(nLevel, nSkill, 0);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteBash(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumber(pwszText, 4256, nValue, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteHowl(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4313, SkillsCalcParamFiveByLevel(nSkill, nLevel), FALSE);
	return UISkillDescWriteYards(pwszText, 4312, SkillsCalcParamThreeByLevel(nSkill, nLevel))
		+ nCount;
}

static int __fastcall UISkillDescWriteFindPotion(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteLeap(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcCurveParamOne(nLevel, nSkill));
	return 1;
}

static int __fastcall UISkillDescWriteDoubleSwing(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, FALSE) + nCount;
}

static int __fastcall UISkillDescWriteTaunt(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4311, nValue, 4275, FALSE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4290, nValue, 4275, FALSE);
	return nCount;
}

static int __fastcall UISkillDescWriteShout(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteStun(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteSeconds(pwszText, 4272, nValue > 250 ? 250 : nValue, FALSE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteDoubleThrow(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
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

static int __fastcall UISkillDescWriteIncreasedStamina(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4325, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteFindItem(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamOne(nLevel, nSkill);
	UISkillDescWriteNumberLabel(pwszText, 4276, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteLeapAttack(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteConcentrate(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteIronSkin(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	return UISkillDescWriteNumberLabel(pwszText, 4275, nValue, TRUE);
}

static int __fastcall UISkillDescWriteBattleCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, FALSE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFrenzyLength(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteSeconds(pwszText, 4272, 150, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFrenzy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteMinMaxUnit(pwszText, 4343, 4275, SkillsCalcCurveParamThree(1, nSkill), SkillsCalcCurveParamThree(nLevel, nSkill), TRUE);
	UISkillDescWriteMinMaxUnit(pwszText, 4359, 4275, SkillsCalcCurveParamFive(1, nSkill), SkillsCalcCurveParamFive(nLevel, nSkill), TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteMinMaxUnit(WORD *pwszText, DWORD dwString, DWORD dwUnit, int nMin, int nMax, BOOL fSigned)
{
	char szNumber[32];

	if (nMin == nMax)
		return UISkillDescWriteLabelNumberUnit(pwszText, dwString, nMin, dwUnit, FALSE);
	Unicode wszNumber[32];
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	if (fSigned)
		wsprintfA(szNumber, "+%d-%d", nMin, nMax);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwUnit));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteIncreasedSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteBattleOrders(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4354, nValue, 4275, FALSE);
	UISkillDescWriteLabelNumberUnit(pwszText, 4353, nValue, 4275, FALSE);
	UISkillDescWriteLabelNumberUnit(pwszText, 4355, nValue, 4275, FALSE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteGrimWard(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nCount += UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(nSkill, nLevel));
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE)
		+ nCount;
}

static int __fastcall UISkillDescWriteWhirlwind(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return nCount;
}

static int __fastcall UISkillDescWriteBerserk(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;
	int nValue;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = ptSkillTxt->Param[3] - SkillsCalcCurveValue(nLevel, 0, ptSkillTxt->Param[3] - ptSkillTxt->Param[2]);
	nCount += UISkillDescWriteSeconds(pwszText, 4272, nValue, FALSE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	nCount += UISkillDescWriteLabelNumberUnit(pwszText, 4291, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE) + nCount;
}

static int __fastcall UISkillDescWriteNaturalResist(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[0], ptSkillTxt->Param[1]);
	return UISkillDescWriteLabelNumberUnit(pwszText, 4344, nValue, 4275, TRUE);
}

static int __fastcall UISkillDescWriteWarCry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	if (nValue > 250)
		nValue = 250;
	nCount += UISkillDescWriteSeconds(pwszText, 4302, nValue, FALSE);
	return UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel) + nCount;
}

static int __fastcall UISkillDescWriteBattleCommand(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nCount;

	nCount = UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	return UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE)
		+ nCount;
}

static int __fastcall UISkillDescWriteRaven(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
#line 5103
	D2ASSERTMSG(ptSkillTxt->Param[1], "ptSkill->nParam2");
	nValue = UISkillDescMin(nLevel, ptSkillTxt->Param[1]);
	UISkillDescWriteLabelNumber(pwszText, 22278, nValue, FALSE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWritePoisonCreeper(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLength;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	UISkillDescWriteMonsterLife(pwszText, 425, 0, ptSkillTxt->Param[2] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteFirestorm(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 75) >> 8;
	UISkillDescAddFireMastery(ptSkillTxt, &nMin, &nMax);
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
	return 1;
}

static int __fastcall UISkillDescWriteSpiritOfBarbs(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(296, nLevel));
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteNumberLabel(pwszText, 4309, nValue, FALSE);
	UISkillDescWriteMonsterLife(pwszText, 422, 0, ptSkillTxt->Param[0] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteSummonLife(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UNIT *ptPlayer;
	DWORD hSkill;
	int nSkillLevel;
	int nPercent;

	ptPlayer = UnitGetPlayer();
	hSkill = SkillsFindByKey(ptPlayer, 237);
	nSkillLevel = SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	if (nSkillLevel)
		nPercent = SkillsCalcParamOneByLevel(237, nSkillLevel);
	else
		nPercent = 0;
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nSkill == 237)
		UISkillDescWriteMonsterLife(pwszText, 421, 0, nPercent);
	else if (nSkill == 227)
		UISkillDescWriteMonsterLife(pwszText, 420, 0, nPercent);
	else if (nSkill == 247)
		UISkillDescWriteMonsterLife(pwszText, 428, 0, nPercent);
	return 1;
}

static int __fastcall UISkillDescWriteSpiritWolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(21773));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	nValue = UISkillDescMin(nLevel, ptSkillTxt->Param[2]);
	UISkillDescWriteLabelNumber(pwszText, 22282, nValue, FALSE);
	UISkillDescWriteSummonDamage(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteSummonDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel)
{
	char szNumber[32];
	int nBonus;
	int nMin, nMax;
	int nSkillLevel;
	UNIT *ptPlayer;
	DWORD hSkill;
	int nPercent;

	Unicode wszNumber[32];
	nBonus = SkillsCalcLevDamage(nSkill, nLevel);
	nMin = ((ptSkillTxt->MinDam + nBonus) << ptSkillTxt->HitShift) >> 8;
	nMax = ((ptSkillTxt->MaxDam + nBonus) << ptSkillTxt->HitShift) >> 8;
	nSkillLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hSkill = SkillsFindByKey(ptPlayer, 247);
		if (hSkill)
			nSkillLevel = (int)SkillsCalcNodeLevel(ptPlayer, hSkill, 1);
	}
	nPercent = SkillsCalcParamOneByLevel(247, nSkillLevel);
	wsprintfA(szNumber, "%d-%d", nPercent * nMin / 100 + nMin, nPercent * nMax / 100 + nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4256));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteDireWolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(21773));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	nValue = UISkillDescMin(nLevel, ptSkillTxt->Param[2]);
	UISkillDescWriteLabelNumber(pwszText, 22282, nValue, FALSE);
	UISkillDescWriteSummonDamage(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteGrizzly(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(21773));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	UISkillDescWriteSummonDamage(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteRabies(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nLength;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteFireClaws(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteTwister(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4302, ptSkillTxt->Param[1], FALSE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteSolarCreeper(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamFive(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4342, nValue, 4275, FALSE);
	UISkillDescWriteMonsterLife(pwszText, 427, 0, ptSkillTxt->Param[2] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteHungerExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = ptSkillTxt->Param[4];
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteHunger(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 22301, nValue, 4275, FALSE);
	nValue = SkillsCalcCurveParamOne(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 22287, nValue, 4275, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteShockWave(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	UISkillDescWriteSeconds(pwszText, 4302, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteOakSage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	UISkillDescWriteMonsterLife(pwszText, 424, 0, ptSkillTxt->Param[0] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4282, nValue, 4275, TRUE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	nValue = UISkillDescMin(ptSkillTxt->Param[4] + nLevel - 1, ptSkillTxt->Param[5]);
	UISkillDescWriteNumberLabel(pwszText, 4263, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteStormExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteYards(pwszText, 4270, ptSkillTxt->Param[2]);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteStormDamage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteLycanthropy(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteSeconds(pwszText, 4272, nValue, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4353, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteWerewolfExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UNIT *ptPlayer;
	int nValue;

	ptPlayer = UnitGetPlayer();
	nValue = ptSkillTxt->Param[0];
	UISkillDescWriteLabelNumberUnit(pwszText, 4325, nValue, 4275, TRUE);
	nValue = SkillsGetFormLifePercent(ptPlayer) + ptSkillTxt->Param[1];
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsGetFormLength(ptPlayer), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteWerewolf(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4359, nValue, 4275, TRUE);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4262, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteCarrionVine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcCurveParamFive(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4304, nValue, 4275, FALSE);
	UISkillDescWriteMonsterLife(pwszText, 426, 0, ptSkillTxt->Param[2] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteFeralRageExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteSeconds(pwszText, 4272, ptSkillTxt->Param[0], FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteFeralRage(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nHits;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nHits = SkillsCalcMaulValue(nLevel);
	UISkillDescWriteMinMaxUnit(pwszText, 22287, 4275, SkillsGetTypeParamTwo(232), SkillsGetTypeParamTwo(232) * nHits, FALSE);
	UISkillDescWriteMinMaxUnit(pwszText, 4343, 4275, SkillsCalcCurveParamThree(1, 232), SkillsCalcCurveParamThree(nHits, 232), TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteMaulExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, ptSkillTxt->Param[3], FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteMaul(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	int nHits;

	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nHits = SkillsCalcMaulValue(nLevel);
	UISkillDescWriteMinMaxUnit(pwszText, 4256, 4275, ptSkillTxt->Param[2], ptSkillTxt->Param[2] * nHits, TRUE);
	UISkillDescWriteSecondsRange(pwszText, 4302, SkillsCalcCurveParamFive(1, 233), SkillsCalcCurveParamFive(nHits, 233));
	return 1;
}

static int __fastcall UISkillDescWriteSecondsRange(WORD *pwszText, DWORD dwString, int nMin, int nMax)
{
	char szNumber[32];
	int nMinWhole;
	int nMinTenth;
	int nMaxWhole;
	int nMaxTenth;

	Unicode wszNumber[32];
	nMinWhole = nMin / 25;
	nMinTenth = nMin % 25 * 10 / 25;
	nMaxWhole = nMax / 25;
	nMaxTenth = nMax % 25 * 10 / 25;
	if (!nMinWhole && !nMinTenth && !nMaxWhole)
		return 0;
	if (nMinTenth || nMaxTenth)
		wsprintfA(szNumber, "%d.%d-%d.%d", nMinWhole, nMinTenth, nMaxWhole, nMaxTenth);
	else
		wsprintfA(szNumber, "%d-%d", nMinWhole, nMaxWhole);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4268));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static int __fastcall UISkillDescWriteWerebearExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	UISkillDescWriteSeconds(pwszText, 4272, SkillsGetFormLength(ptPlayer), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteWerebear(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	UNIT *ptPlayer;
	int nValue;

	ptPlayer = UnitGetPlayer();
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel) + SkillsGetFormLifePercent(ptPlayer);
	UISkillDescWriteLabelNumberUnit(pwszText, 4294, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteFissure(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const MISSILESTXT *ptStats;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptStats = (const MISSILESTXT *)MissileTblsGetMissile(461);
#line 5728
	D2ASSERT(ptStats);
	UISkillDescWriteSeconds(pwszText, 4272, ptStats->LevRange * nLevel + ptStats->Range, FALSE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteCycloneArmor(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4292, nValue, 10002, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteHeartOfWolverine(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteYards(pwszText, 4270, SkillsCalcParamOneByLevel(297, nLevel));
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamFiveByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	UISkillDescWriteMonsterLife(pwszText, 423, 0, ptSkillTxt->Param[0] * (nLevel - 1));
	return 1;
}

static int __fastcall UISkillDescWriteFireBlastExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteYards(pwszText, 4310, ((const MISSILESTXT *)MissileTblsGetMissile(386))->Param1);
	return 1;
}

static int __fastcall UISkillDescWriteFireBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 0;
}

static int __fastcall UISkillDescWriteClawMastery(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteShockWeb(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	char szNumber[32];
	const MISSILESTXT *ptMissile;
	int nBonus;
	int nMin, nMax;
	int nLength;
	int nValue;

	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(389);
	Unicode wszNumber[32];
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = ptSkillTxt->EMin + nBonus;
	nMax = ptSkillTxt->EMax + nBonus;
	nLength = ptMissile->LevRange * (nLevel - 1) + ptMissile->Range;
#line 5890
	D2ASSERTMSG(ptSkillTxt->Param[1], "ptSkill->nParam2");
	nValue = (nLevel - 1) / ptSkillTxt->Param[1] + ptSkillTxt->Param[0];
	nMin = (nMin << ptSkillTxt->HitShift) >> 8;
	nMax = (nMax << ptSkillTxt->HitShift) >> 8;
	if (nMin == nMax)
		wsprintfA(szNumber, "%d", nMin);
	else
		wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4259));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4286));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	UISkillDescWriteSeconds(pwszText, 4272, nLength, FALSE);
	UISkillDescWriteLabelNumber(pwszText, 22279, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBladeSentinelExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBladeSentinel(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteCloakOfShadowsExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamThreeByLevel(nSkill, nLevel), FALSE);
	UISkillDescWriteYards(pwszText, 4310, SkillsCalcCurveParamOne(nLevel, nSkill));
	return 1;
}

static int __fastcall UISkillDescWriteCloakOfShadows(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = -SkillsCalcCurveParamFive(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4273, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteTigerStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;
	int nPercent;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	nPercent = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22292, nPercent * 3, 22298, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22291, nPercent * 2, 22298, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22290, nPercent, 22298, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteCobraStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;
	int nPercent;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	nPercent = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22292, nPercent * 2, 22296, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22291, nPercent, 22296, TRUE);
	UISkillDescWriteLabelNumberUnit(pwszText, 22290, nPercent, 22295, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteRoyalStrike(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteChargeMissile(pwszText, 569, nLevel);
	UISkillDescWriteChargeMissile(pwszText, 568, nLevel);
	UISkillDescWriteChargeMissile(pwszText, 563, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteChargeMissile(WORD *pwszText, int nMissile, int nLevel)
{
	char szNumber[32];
	const MISSILESTXT *ptMissile;
	int nBonus;
	int nMin, nMax;
	DWORD dwCharge;
	DWORD dwString;

	Unicode wszNumber[32];
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(nMissile);
	if (!ptMissile)
		return 1;
	nBonus = MissileCalcELevDamage(nMissile, nLevel);
	nMin = ((ptMissile->EMin + nBonus) << ptMissile->HitShift) >> 8;
	nMax = ((ptMissile->EMax + nBonus) << ptMissile->HitShift) >> 8;
	if (ptMissile->EType == 2)
		nMin = 1;
	wsprintfA(szNumber, "%d-%d", nMin, nMax);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
	switch (nMissile)
	{
	case 563:
		dwCharge = 22290;
		dwString = 22308;
		break;
	case 568:
		dwCharge = 22291;
		dwString = 22309;
		break;
	case 569:
		dwCharge = 22292;
		dwString = 22310;
		break;
	case 559:
		dwCharge = 22291;
		dwString = 22312;
		break;
	case 558:
		dwCharge = 22292;
		dwString = 22313;
		break;
	default:
		return 1;
	}
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwCharge));
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(dwString));
	D2LangUnicodestrcat(pwszText, wszNumber);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	return 1;
}

static void __fastcall UISkillDescDrawChargeSkill(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	UISkillDescDrawWeaponPair(hSkill, ptSkillTxt, nLevel, UISkillDescCalcWeaponTotal, 0, 0, nLeft, nY, nRight, FALSE);
}

static int __fastcall UISkillDescWriteFistsOfFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;
	const MISSILESTXT *ptMissile;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	ptMissile = (const MISSILESTXT *)MissileTblsGetMissile(557);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22292));
	UISkillDescWriteSeconds(pwszText, 22316, ptMissile->Range, FALSE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22291));
	UISkillDescWriteYards(pwszText, 22315, ptSkillTxt->Param[0]);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22290));
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 22314);
	return 1;
}

static int __fastcall UISkillDescWriteBladesOfIce(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;
	int nLength;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	nLength = SkillsGetELevLen(nSkill, nLevel) * (nLevel - 1) + ptSkillTxt->ELen;
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22292));
	UISkillDescWriteSeconds(pwszText, 22319, nLength, FALSE);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22291));
	UISkillDescWriteYards(pwszText, 22318, ptSkillTxt->Param[0]);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22290));
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 22317);
	return 1;
}

static int __fastcall UISkillDescWriteDragonFlight(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 21781, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteClawsOfThunder(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nToHit;

	nToHit = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	UISkillDescWriteChargeMissile(pwszText, 558, nLevel);
	UISkillDescWriteChargeMissile(pwszText, 559, nLevel);
	D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22290));
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 22311);
	return 1;
}

static void __fastcall UISkillDescDrawKickSkill(DWORD hSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nLeft, int nY, int nRight)
{
	int nSkill;
	UNIT *ptUnit;
	DWORD dwColor;
	int nMin, nMax;
	int nPercent;
	int nMinPercent;
	int nMaxPercent;
	int nAddedMin;
	int nAddedMax;

	nSkill = ptSkillTxt->dwSkillId;
	ptUnit = UnitGetPlayer();
	dwColor = 0;
	nMin = SkillsCalcValueA(nSkill, ptUnit, nLevel);
	nMax = SkillsCalcValueB(nSkill, ptUnit, nLevel);
	nPercent = UISkillDescCalcChargePercent();
	if (nPercent)
		dwColor = 3;
	nPercent += StatsUnitGetValue(ptUnit, 25);
	nMinPercent = StatsUnitGetValue(ptUnit, 18);
	nMaxPercent = StatsUnitGetValue(ptUnit, 17);
	nPercent += SkillsCalcParamOneByLevel(D2CommonSkillsGetNodeType(hSkill), nLevel);
	nMin += nMin * (nPercent + nMinPercent) / 100;
	nMax += nMax * (nPercent + nMaxPercent) / 100;
	nAddedMin = 0;
	nAddedMax = 0;
	UISkillDescAddChargeDamage(&nAddedMin, &nAddedMax, &dwColor);
	UISkillDescDrawMinMax(nMin + nAddedMin, nMax + nAddedMax, dwColor, nLeft, nY, nRight);
}

static int __fastcall UISkillDescWriteDragonTalon(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 21781, nValue, 4275, TRUE);
	if (nLevel >= 12)
		nValue = 3;
	else if (nLevel >= 6)
		nValue = 2;
	else
		nValue = 1;
	if (nValue == 1)
		UISkillDescWriteNumberLabel(pwszText, 21769, nValue, FALSE);
	else
		UISkillDescWriteNumberLabel(pwszText, 21770, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteDragonTailExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteYards(pwszText, 4270, ptSkillTxt->Param[2]);
	return 1;
}

static int __fastcall UISkillDescWriteDragonTail(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 22314, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteDragonClaw(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcToHitByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4274, nValue, 4275, TRUE);
	nValue = SkillsCalcParamOneByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4256, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteInfernoMinMana(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = ptSkillTxt->Param[2];
	UISkillDescWriteLabelNumber(pwszText, 4368, nValue, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBladeFury(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = (((ptSkillTxt->lvlmana * (nLevel - 1) + ptSkillTxt->mana) * 25 / 2) << ptSkillTxt->manashift) >> 8;
	UISkillDescWriteLabelNumberUnit(pwszText, 4255, nValue, 21873, FALSE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = ptSkillTxt->Param[0];
	UISkillDescWriteLabelNumberUnit(pwszText, 22283, nValue, 22284, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteChargedBoltSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nValue = SkillsCalcParamThreeByLevel(nSkill, nLevel);
	UISkillDescWriteLabelNumberUnit(pwszText, 4326, nValue, 4327, FALSE);
	nValue = ptSkillTxt->Param[0];
	UISkillDescWriteLabelNumberUnit(pwszText, 22283, nValue, 22284, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteChargedBoltSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteWakeOfFire(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteLightningSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteWakeOfInferno(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	nBonus = SkillsCalcELevDamage(nSkill, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * 7) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * 7) >> 8;
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, ptSkillTxt->EType, 4257);
	return 1;
}

static int __fastcall UISkillDescWriteDeathSentryExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;
	const SKILLSTXT *ptBlastTxt;

	nValue = ptSkillTxt->Param[0];
	UISkillDescWriteLabelNumberUnit(pwszText, 22283, nValue, 22284, FALSE);
	ptBlastTxt = (const SKILLSTXT *)DataTblsGetSkill(312);
	{
		char szNumber[32];

		Unicode wszNumber[32];
		wsprintfA(szNumber, "%d-%d", ptBlastTxt->Param[0], ptBlastTxt->Param[1]);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 32);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4256));
		D2LangUnicodestrcat(pwszText, wszNumber);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4300));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	return 1;
}

static int __fastcall UISkillDescWriteDeathSentry(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	const SKILLSTXT *ptBlastTxt;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	ptBlastTxt = (const SKILLSTXT *)DataTblsGetSkill(312);
	UISkillDescWriteManaCost(pwszText, 312, ptBlastTxt, nLevel, nCharges);
	UISkillDescWriteRadius(pwszText, SkillsCalcParamThreeByLevel(312, nLevel));
	UISkillDescWriteElementLine(pwszText, nSkill, ptSkillTxt, nLevel, 0);
	return 1;
}

static int __fastcall UISkillDescWriteMindBlastExtra(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSecondsRange(pwszText, 4272, ptSkillTxt->Param[2], ptSkillTxt->Param[3] + ptSkillTxt->Param[2]);
	return 1;
}

static int __fastcall UISkillDescWriteMindBlast(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	nValue = SkillsCalcCurveValue(nLevel, ptSkillTxt->Param[4], ptSkillTxt->Param[5]);
	UISkillDescWriteLabelNumberUnit(pwszText, 4352, nValue, 4275, FALSE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteBladeShield(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	UISkillDescWriteDamageLine(pwszText, nSkill, ptSkillTxt, nLevel);
	return 1;
}

static int __fastcall UISkillDescWriteVenom(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLength;
	int nBonus;
	int nMin, nMax;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamOneByLevel(nSkill, nLevel), FALSE);
	nLength = SkillsGetELevLen(ptSkillTxt->dwSkillId, nLevel) * nLevel + ptSkillTxt->ELen;
	nBonus = SkillsCalcELevDamage(ptSkillTxt->dwSkillId, nLevel);
	nMin = (((ptSkillTxt->EMin + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	nMax = (((ptSkillTxt->EMax + nBonus) << ptSkillTxt->HitShift) * nLength) >> 8;
	UISkillDescWriteSeconds(pwszText, 10819, nLength, FALSE);
	UISkillDescWriteRangeLine(pwszText, nMin, nMax, 5, 0);
	return 1;
}

static int __fastcall UISkillDescWriteFade(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamFiveByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcCurveParamOne(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4308, nValue, 4275, FALSE);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4339, nValue, 4275, FALSE);
	return 1;
}

static int __fastcall UISkillDescWriteBurstOfSpeed(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nValue;

	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	UISkillDescWriteSeconds(pwszText, 4272, SkillsCalcParamFiveByLevel(nSkill, nLevel), FALSE);
	nValue = SkillsCalcCurveParamOne(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4343, nValue, 4275, TRUE);
	nValue = SkillsCalcCurveParamThree(nLevel, nSkill);
	UISkillDescWriteLabelNumberUnit(pwszText, 4359, nValue, 4275, TRUE);
	return 1;
}

static int __fastcall UISkillDescWriteShadowWarrior(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLife;
	int nToHit;
	int nDefense;

	nLife = 0;
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel > 1)
	{
		nLevel--;
		nLife = ptSkillTxt->Param[0] * nLevel;
		nToHit = ptSkillTxt->Param[1] * nLevel;
		nDefense = ptSkillTxt->Param[2] * nLevel;
		UISkillDescWriteLabelNumberUnit(pwszText, 4283, nDefense, 4275, TRUE);
		UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	}
	UISkillDescWriteMonsterLife(pwszText, 417, 0, nLife);
	return 1;
}

static int __fastcall UISkillDescWriteShadowMaster(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, int nLevel, int nCharges)
{
	int nLife;
	int nToHit;
	int nResist;

	nLife = 0;
	UISkillDescWriteManaCost(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
	if (nLevel > 1)
	{
		nLevel--;
		nLife = ptSkillTxt->Param[0] * nLevel;
		nToHit = ptSkillTxt->Param[1] * nLevel;
		nResist = SkillsCalcCurveParamThree(nLevel, nSkill);
		UISkillDescWriteLabelNumberUnit(pwszText, 4308, nResist, 4275, TRUE);
		UISkillDescWriteLabelNumberUnit(pwszText, 4274, nToHit, 4275, TRUE);
	}
	UISkillDescWriteMonsterLife(pwszText, 418, 0, nLife);
	return 1;
}

static inline BOOL UISkillDescTestBonus(UNIT *ptPlayer, int nSkill)
{
	DWORD dwSkill;

	dwSkill = SkillsFindByKey(ptPlayer, nSkill);
	return dwSkill && SkillsCalcNodeLevel(ptPlayer, dwSkill, 1) && !SkillsCalcNodeLevel(ptPlayer, dwSkill, 0);
}

void __fastcall UISkillDescDrawTreeHint(int nSkill, int nLevel, int nCharges, int nX, int nY)
{
	char szLevel[32];
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESC *ptDesc;
	BOOL fBonus;
	UNIT *ptPlayer;
	DWORD dwSkill;

	ptDesc = UISkillDescGetRecord(nSkill);
	if (!ptDesc)
		return;
	ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
	Unicode wszText[660];
	Unicode wszLevel[32];
	fBonus = FALSE;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		dwSkill = SkillsFindByKey(ptPlayer, nSkill);
		if (dwSkill && SkillsCalcNodeLevel(ptPlayer, dwSkill, 1) && !SkillsCalcNodeLevel(ptPlayer, dwSkill, 0))
			fBonus = TRUE;
	}
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4252));
	if (ptDesc->pfnWriteLevelText)
	{
		ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel + 1, nCharges);
		if (nLevel)
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4253));
		else
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4269));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		if (nLevel)
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel, nCharges);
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
		ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, nLevel, nCharges);
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 2)));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0)));
	if (fBonus)
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4371));
	}
	if (!UISkillDescHasClassSkill())
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4372));
	}
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX - 24, nHeight + nY + 3, 0, 0);
}

static inline void __fastcall UISkillDescDrawCountHint(DWORD dwCount, const WORD *pwszName)
{
	Unicode wszCount[100];

	D2LangUnicodesprintf(100, wszCount, (DWORD)D2LangStrGetStringByIndex(4184), dwCount);
	D2LangUnicodestrcat(wszCount, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszCount, pwszName);
	D2WinFontSetHoverText(wszCount, gnScreenWidth - 128, gnScreenHeight - 52, 0, 1);
}

extern void UISkillDescWriteButtonText(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, const SKILLDESC *ptDesc, int nLevel, int nCharges);   __inline void UISkillDescWriteButtonText(WORD *pwszText, int nSkill, const SKILLSTXT *ptSkillTxt, const SKILLDESC *ptDesc, int nLevel, int nCharges)
{
	char szLevel[32];
	UNIT *ptPlayer;

	Unicode wszLevel[32];
	ptPlayer = UnitGetPlayer();
	D2LangUnicodestrcpy(pwszText, (const WORD *)D2LangStrGetStringByIndex(4252));
	if (ptDesc->pfnWriteLevelText)
	{
		ptDesc->pfnWriteLevelText(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
		if (ptDesc->pfnWriteExtraText)
			ptDesc->pfnWriteExtraText(pwszText, nSkill, ptSkillTxt, nLevel, nCharges);
		wsprintfA(szLevel, "%d", nLevel);
		D2LangUnicodetoUnicode(wszLevel, szLevel, 32);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(4254));
		D2LangUnicodestrcat(pwszText, wszLevel);
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	}
	if (!nSkill && ptPlayer->eType == UNIT_PLAYER && ptPlayer->dwClassId == 6)
		D2LangUnicodestrcat(pwszText, (const WORD *)D2LangStrGetStringByIndex(22306));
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
		for (i = 221; i < 281; i++)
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

void __fastcall UISkillDescDrawButtonHint(int nSkill, DWORD dwColor, int nLevel, int nCharges, int nX, int nY)
{
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	const SKILLDESC *ptDesc;
	const WORD *pwszName;

	ptDesc = UISkillDescGetRecord(nSkill);
	if (ptDesc)
	{
		ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
		Unicode wszText[660];
		UISkillDescWriteButtonText((WORD *)wszText, nSkill, ptSkillTxt, ptDesc, nLevel, nCharges);
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 1)));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0)));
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
		UISkillDescDrawCountHint(UISpellselGetNumScrollIdentify(), pwszName);
		return;
	case 2:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2200);
		UISkillDescDrawCountHint(UISpellselGetNumScrollTownportal(), pwszName);
		return;
	case 1:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2201);
		UISkillDescDrawCountHint(UISpellselGetNumBookIdentify(), pwszName);
		return;
	case 3:
		pwszName = (const WORD *)D2LangStrGetStringByIndex(2199);
		UISkillDescDrawCountHint(UISpellselGetNumBookTownportal(), pwszName);
		return;
	}
}

static void UISkillDescDrawRequiredText(int nSkill, int nLevel, int nCharges, int nX, int nY, const SKILLDESC *ptDesc)
{
	char szLevel[32];
	int nWidth, nHeight;
	const SKILLSTXT *ptSkillTxt;
	UNIT *ptPlayer;
	DWORD dwSkill;
	int nReq;

	ptSkillTxt = (const SKILLSTXT *)DataTblsGetSkill(nSkill);
	Unicode wszText[660];
	Unicode wszLevel[32];
	D2LangUnicodestrcpy(wszText, (const WORD *)D2LangStrGetStringByIndex(4252));
	if (ptDesc->pfnWriteLevelText)
	{
		if (!nLevel)
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, 1, nCharges);
			if (ptDesc->pfnWriteExtraText)
				ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, 0, nCharges);
			D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4269));
		}
		else
		{
			ptDesc->pfnWriteLevelText((WORD *)wszText, nSkill, ptSkillTxt, nLevel, nCharges);
			if (ptDesc->pfnWriteExtraText)
				ptDesc->pfnWriteExtraText((WORD *)wszText, nSkill, ptSkillTxt, nLevel, nCharges);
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
		UISkillDescWriteLabelNumber((WORD *)wszText, 4187, nReq, FALSE);
	}
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 1)));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
	D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill, 0)));
	if (!UISkillDescHasClassSkill())
	{
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(3998));
		D2LangUnicodestrcat(wszText, (const WORD *)D2LangStrGetStringByIndex(4372));
	}
	D2WinFontGetTextSize(wszText, &nWidth, &nHeight);
	D2WinFontSetHoverText(wszText, nX, nHeight + nY + 3, 1, 0);
}

void __fastcall UISkillDescDrawRequiredHint(int nSkill, int nLevel, int nCharges, int nX, int nY)
{
	const SKILLDESC *ptDesc;

	ptDesc = UISkillDescGetRecord(nSkill);
	if (!ptDesc)
		return;
	UISkillDescDrawRequiredText(nSkill, nLevel, nCharges, nX, nY, ptDesc);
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
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(nY), UIPANELX(nRight), (const WORD *)wszNumber, dwColor);
}

static inline void UISkillDescDrawPanelText(int nLeft, int nY, int nRight, const WORD *pwszText, DWORD dwColor)
{
	UICharDrawTextCentered(UIPANELX(nLeft), UIPANELY(nY), UIPANELX(nRight), pwszText, dwColor);
}

void __fastcall UISkillDescDrawSheetSkills(void)
{
	WORD *pwszSecond;
	const WORD *pwszName;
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
		nKind = (int)D2CommonSkillsGetNodeType(dwSkill);
		D2WinFontSet(6);
		Unicode wszName[16];
		nString = (int)D2CommonSkillsGetNodeType(dwSkill);
		pwszName = (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nString, 3));
		D2LangUnicodestrcpy((WORD *)wszName, pwszName);
		UIUpperCaseText((WORD *)wszName);
		UISkillDescDrawPanelText(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszName, 0);
		ptDesc = UISkillDescGetRecord(nKind);
		nUsable = SkillsTestUsable(ptUnit, dwSkill);
		fDraw = FALSE;
		fNumbers = FALSE;
		Unicode wszText[200];
		switch (nUsable)
		{
		case 0:
		case 1:
		case 6:
		case 8:
			fDraw = TRUE;
			fNumbers = TRUE;
			break;
		}
		if (!ptDesc || !ptDesc->pfnDrawSheetRow)
			fDraw = FALSE;
		if (!ptDesc || !ptDesc->pfnCalcSheetRating)
			fNumbers = FALSE;
		if (fDraw)
		{
			nPlace++;
			UICharDrawTextCentered(UIPANELX(sgatSkillDescSheet[nPlace].nLeft), UIPANELY(sgatSkillDescSheet[nPlace].nY), UIPANELX(sgatSkillDescSheet[nPlace].nRight), (const WORD *)D2LangStrGetStringByIndex(4061), 0);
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
					UISkillDescDrawPanelText(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY - 4, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszText, 0);
					UISkillDescDrawPanelText(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY + 4, sgatSkillDescSheet[nPlace].nRight, pwszSecond, 0);
				}
				else
					UISkillDescDrawPanelText(sgatSkillDescSheet[nPlace].nLeft, sgatSkillDescSheet[nPlace].nY, sgatSkillDescSheet[nPlace].nRight, (WORD *)wszName, 0);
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
	nKind = (int)D2CommonSkillsGetNodeType(dwSkill);
	ptDesc = UISkillDescGetRecord(nKind);
	nFirst = 0;
	nSecond = 0;
	if (ptDesc && ptDesc->pfnCalcSheetRating)
		ptDesc->pfnCalcSheetRating(dwSkill, dwSkillTxt, nLevel, &nFirst, &dwFirstColor, &nSecond, &dwSecondColor);
	return nFirst;
}
