#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\PlrSkills.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static void __fastcall PlrSkillsOnStateStartNoVelocity(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndNoVelocity(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsSetLightColor(UNIT *ptUnit, DWORD dwValue);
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
static void __fastcall PlrSkillsOnStateStartPassives(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndPassives(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateEndTeleport(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartMaul(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndMaul(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartHunger(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndHunger(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartCharges(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndCharges(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartWerewolf(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndWerewolf(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartWerebear(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndWerebear(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartChangeClass(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartParticle(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndParticle(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartSound2335(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndSound2335(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartHidden(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndHidden(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartNotMonster422(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartLife(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndLife(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartWithFlag(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateStartCyclone(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsOnStateEndCyclone(UNIT *ptUnit, DWORD nState);
static void __fastcall PlrSkillsOnStateStartLight(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState);
static void __fastcall PlrSkillsCreateCyclone(UNIT *ptUnit, int nValue, int nMax);
static void __fastcall PlrSkillsSetChargeOverlays(UNIT *ptUnit, int nCharges, int nLevel, int nSkill);
void __fastcall ParticleSetFlag16(UNIT *ptUnit, BOOL fSet);
void __fastcall MonsterChangeClass(UNIT *ptUnit, DWORD dwClass);
void __fastcall QuestsFXStartLight(int nFadeOut, int nHold, int nFadeIn, int nLevel, BOOL fForce);

#define MAX_SKILL_LEVEL		32
#define MAX_SKILL_BASE_LEVEL	20
#define SKILL_WEREWOLF		223
#define SKILL_LYCANTHROPY	224
#define SKILL_WEREBEAR		228
#define SKILL_HUNGER		232
#define SKILL_MAUL		233
#define SkillGetSkillParam1(nSkillId)	SkillsGetTypeParamOne(nSkillId)

static const PLRSTATE sgatPlrState[NUM_PLRSTATES] =
	{
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 365 },
		{ -1, -1, 274, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 104, 376 },
		{ 3, -1, 2, 39, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2367 },
		{ 5, -1, 4, 43, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2366 },
		{ 7, -1, 6, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2368 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 9, 10, 8, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2369 },
		{ 128, -1, 69, 36, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2445 },
		{ 38, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, 67, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 365 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartBlaze, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartThirds, PlrSkillsOnStateEndThirds, 0, 0 },
		{ -1, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, 153, 165, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 48, -1, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 130, -1, 69, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2482 },
		{ 40, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 148, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 129, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2469 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartNoVelocity, PlrSkillsOnStateEndNoVelocity, 0, 0 },
		{ 83, -1, -1, 68, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 76, -1, 75, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 77, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2486 },
		{ 120, 121, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2364 },
		{ 120, 121, -1, 167, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 86, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, 57, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 155, -1, 154, 9, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 11, 12, -1, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2362 },
		{ 13, 14, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2363 },
		{ 15, 16, -1, -1, PlrSkillsOnStateStartNoFireGolem, PlrSkillsOnStateEnd, 0, 2358 },
		{ 19, 20, -1, -1, PlrSkillsOnStateStartNoIronGolem, PlrSkillsOnStateEnd, 0, 2372 },
		{ 23, 24, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2356 },
		{ -1, 97, 98, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartThunder, NULL, 0, 0 },
		{ 99, 100, -1, 119, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2353 },
		{ 101, 102, -1, 11, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2371 },
		{ 103, 104, -1, 25, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2355 },
		{ 105, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2360 },
		{ 0, -1, 36, 67, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 365 },
		{ 106, 107, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2354 },
		{ 108, 109, -1, 51, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2359 },
		{ 111, 112, -1, 162, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2370 },
		{ 114, 115, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2361 },
		{ 116, 117, -1, 68, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2357 },
		{ 118, 119, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2365 },
		{ 160, -1, 159, -1, PlrSkillsOnStateStartPassives, PlrSkillsOnStateEndPassives, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 124, -1, -1, -1, PlrSkillsOnStateStartCopy, PlrSkillsOnStateEndCopy, 0, 2377 },
		{ -1, -1, -1, -1, NULL, PlrSkillsOnStateEndNest, 0, 0 },
		{ 131, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2471 },
		{ 132, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2477 },
		{ 133, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2446 },
		{ 134, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2474 },
		{ 135, -1, 69, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2456 },
		{ 136, -1, 69, 170, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2468 },
		{ 137, -1, 69, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartNewLook, PlrSkillsOnStateEndNewLook, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, 67, PlrSkillsOnStateStartNotOwn, PlrSkillsOnStateEndNotOwn, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 127, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 48, -1, -1, 161, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 39, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 149, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 2486 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 108, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWithLight, PlrSkillsOnStateEndWithLight, 100, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 166, -1, 165, -1, PlrSkillsOnStateStartLookA, PlrSkillsOnStateEndLookA, 0, 0 },
		{ -1, 163, -1, 169, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 161, 162, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartMonster, PlrSkillsOnStateEndWithLight, 73, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartItemBonus, PlrSkillsOnStateEndItemBonus, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartTwoValues, PlrSkillsOnStateEndEmpty, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartRedemption, NULL, 0, 2388 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, 171, PlrSkillsOnStateStartLookB, PlrSkillsOnStateEndLookB, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, 183, -1, 169, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartAlignment, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 256, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEndTeleport, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 219, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 222, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 223, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 224, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, 25, PlrSkillsOnStateStartMaul, PlrSkillsOnStateEndMaul, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartLookA, PlrSkillsOnStateEndLookA, 0, 0 },
		{ -1, -1, -1, 68, PlrSkillsOnStateStartHunger, PlrSkillsOnStateEndHunger, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, 318, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ -1, -1, -1, 319, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ -1, -1, -1, 320, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ -1, -1, -1, 321, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ -1, -1, -1, 322, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ -1, -1, -1, 323, PlrSkillsOnStateStartCharges, PlrSkillsOnStateEndCharges, 0, 0 },
		{ 59, 57, -1, 31, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 60, 57, -1, 19, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 61, 58, -1, 41, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 62, 57, -1, 39, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 63, 58, -1, 43, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 64, 58, -1, 45, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 65, 57, -1, -1, PlrSkillsOnStateStartPassives, PlrSkillsOnStateEndPassives, 0, 0 },
		{ 66, 58, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 67, 58, -1, 10, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 68, 57, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 273, 273, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWerewolf, PlrSkillsOnStateEndWerewolf, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWerebear, PlrSkillsOnStateEndWerebear, 0, 0 },
		{ 203, 203, -1, -1, PlrSkillsOnStateStart, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartChangeClass, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartParticle, PlrSkillsOnStateEndParticle, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartSound2335, PlrSkillsOnStateEndSound2335, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartHidden, PlrSkillsOnStateEndHidden, 0, 0 },
		{ -1, 254, -1, -1, PlrSkillsOnStateStartNotMonster422, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, 255, -1, 119, PlrSkillsOnStateStartNotMonster422, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, 205, -1, -1, PlrSkillsOnStateStartLife, PlrSkillsOnStateEndLife, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartWithFlag, PlrSkillsOnStateEnd, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartCyclone, PlrSkillsOnStateEndCyclone, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, PlrSkillsOnStateStartLight, PlrSkillsOnStateEndItemBonus, 0, 2300 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ -1, -1, -1, -1, NULL, NULL, 0, 0 },
		{ 213, -1, -1, 171, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 257, -1, -1, 68, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 218, -1, -1, -1, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
		{ 272, -1, -1, 45, PlrSkillsOnStateStart, PlrSkillsOnStateEnd, 0, 0 },
};

#define NUM_CHARGE_STATES	6

struct PLRCHARGESTATE
{
	DWORD nState;
	int anOverlay[3];
};

static const PLRCHARGESTATE sgatPlrChargeStates[NUM_CHARGE_STATES] =
{
	{ 122, { 230, 231, 232 } },
	{ 123, { 233, 234, 235 } },
	{ 124, { 236, 237, 238 } },
	{ 125, { 239, 240, 241 } },
	{ 126, { 244, 245, 246 } },
	{ 127, { 249, 250, 251 } },
};

static int sgaanMaulOverlays[5][2] = { { 260, 277 }, { 261, 278 }, { 262, 279 }, { 263, 280 }, { 264, 281 } };
static int sgaanHungerOverlays[5][2] = { { 265, 282 }, { 266, 283 }, { 267, 284 }, { 268, 285 }, { 269, 286 } };

static __inline BOOL PlrSkillsTestInSequence(UNIT *ptUnit)
{
	switch (ptUnit->eType)
	{
	case UNIT_PLAYER:
		return ptUnit->dwMode == 18;
	case UNIT_MONSTER:
		return ptUnit->dwMode == 14;
	}
	return FALSE;
}

void __fastcall PlrSkillsOnDrawBeforePlayer(UNIT *ptUnit, DWORD dwLight)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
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
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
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

void __fastcall PlrSkillsOnDrawAfterPlayer(UNIT *ptUnit, DWORD dwLight)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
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

void __fastcall PlrSkillsOnDrawAfterMonster(UNIT *ptUnit, DWORD dwLight)
{
	DWORD hSkill;

	hSkill = UnitGetSkillThirdCached(ptUnit);
	if (!hSkill || !PlrSkillsTestInSequence(ptUnit))
		return;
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

static void __fastcall PlrSkillsOnStateStartWerewolf(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nWolfLevel = dwValue & 65535;
	int nWolfBonus = (int)dwValue >> 16;
	int nLycLevel = dwValue2 & 65535;
	int nLycBonus = (int)dwValue2 >> 16;
	UNITMODEARGS tArgs;
	DWORD hList;
	BOOL fSequence;

#line 276
	D2ASSERT(nWolfLevel >= 0 && nWolfLevel <= MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nLycLevel >= 0 && nLycLevel <= MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nWolfBonus >= 0 && nWolfBonus <= MAX_SKILL_LEVEL - MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nLycBonus >= 0 && nLycBonus <= MAX_SKILL_LEVEL - MAX_SKILL_BASE_LEVEL);
	SkillsSetSkillLevel(ptUnit, SKILL_WEREWOLF, nWolfLevel, 0);
	SkillsSetSkillBonus(ptUnit, SKILL_WEREWOLF, nWolfBonus);
	if (nLycLevel)
	{
		SkillsSetSkillLevel(ptUnit, SKILL_LYCANTHROPY, nLycLevel, 0);
		SkillsSetSkillBonus(ptUnit, SKILL_LYCANTHROPY, nLycBonus);
	}
	hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
#line 293
	D2ASSERT(hList);
	SkillsSetWolfForm(ptUnit, hList, SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, SKILL_WEREWOLF), 1));
	fSequence = ptUnit->dwMode == 10;
	PlrSkillsNewLook(ptUnit);
	if (fSequence)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.field_00 = D2CommonUnitGetX(ptUnit);
		tArgs.field_04 = D2CommonUnitGetY(ptUnit);
		UnitModeDispatchByType(25, ptUnit, &tArgs, 0);
		PathSetFacingSmoothed(ptUnit->ptPath, 0);
	}
}

static void __fastcall PlrSkillsOnStateEndWerewolf(UNIT *ptUnit, DWORD nState)
{
	SkillsEndWolfForm(ptUnit);
	PlrSkillsNewLook(ptUnit);
}

static void __fastcall PlrSkillsOnStateStartWerebear(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nBearLevel = dwValue & 65535;
	int nBearBonus = (int)dwValue >> 16;
	int nLycLevel = dwValue2 & 65535;
	int nLycBonus = (int)dwValue2 >> 16;
	UNITMODEARGS tArgs;
	DWORD hList;
	BOOL fSequence;

#line 329
	D2ASSERT(nBearLevel >= 0 && nBearLevel <= MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nLycLevel >= 0 && nLycLevel <= MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nBearBonus >= 0 && nBearBonus <= MAX_SKILL_LEVEL - MAX_SKILL_BASE_LEVEL);
	D2ASSERT(nLycBonus >= 0 && nLycBonus <= MAX_SKILL_LEVEL - MAX_SKILL_BASE_LEVEL);
	SkillsSetSkillLevel(ptUnit, SKILL_WEREBEAR, nBearLevel, 0);
	SkillsSetSkillBonus(ptUnit, SKILL_WEREBEAR, nBearBonus);
	if (nLycLevel)
	{
		SkillsSetSkillLevel(ptUnit, SKILL_LYCANTHROPY, nLycLevel, 0);
		SkillsSetSkillBonus(ptUnit, SKILL_LYCANTHROPY, nLycBonus);
	}
	hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
#line 346
	D2ASSERT(hList);
	SkillsSetBearForm(ptUnit, hList, SkillsCalcNodeLevel(ptUnit, SkillsFindByKey(ptUnit, SKILL_WEREBEAR), 1));
	fSequence = ptUnit->dwMode == 10;
	PlrSkillsNewLook(ptUnit);
	if (fSequence)
	{
		memset(&tArgs, 0, sizeof(tArgs));
		tArgs.field_00 = D2CommonUnitGetX(ptUnit);
		tArgs.field_04 = D2CommonUnitGetY(ptUnit);
		UnitModeDispatchByType(25, ptUnit, &tArgs, 0);
		PathSetFacingSmoothed(ptUnit->ptPath, 0);
	}
}

static void __fastcall PlrSkillsOnStateEndWerebear(UNIT *ptUnit, DWORD nState)
{
	SkillsEndBearForm(ptUnit);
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

static void __fastcall PlrSkillsOnStateStartChangeClass(UNIT *hUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD dwClass;
	DWORD dwMode;
	DWORD dwNewMode;
	void *ptPath;

#line 691
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	switch (MonsterUnitGetTypeLocalIndex(hUnit))
	{
	case 453:
		dwClass = hUnit->dwClassId - MonsterUnitGetTypeLocalIndex(hUnit) + 461;
		dwMode = hUnit->dwMode;
		MonsterChangeClass(hUnit, dwClass);
		if (dwMode != 8)
			UnitSndChangeMode(hUnit, 1);
		else
			UnitSndChangeMode(hUnit, 8);
		break;
	case 543:
		MonsterChangeClass(hUnit, 559);
		ptPath = hUnit->ptPath;
		PathTurnToSquare(ptPath, D2CommonUnitGetX(hUnit), D2CommonUnitGetY(hUnit) + 10, 1);
		break;
	}
}

static void __fastcall PlrSkillsOnStateStartParticle(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	ParticleCreateOnUnit(ptUnit);
	ParticleSetFlag16(ptUnit, TRUE);
}

static void __fastcall PlrSkillsOnStateEndParticle(UNIT *ptUnit, DWORD nState)
{
	ParticleSetFlag16(ptUnit, FALSE);
	ParticleSetPlace(ptUnit, 0, 0, 0);
}

static void __fastcall PlrSkillsOnStateStartSound2335(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	SoundInstCreateOrReuse(2335, ptUnit, 0, 0, 0);
}

static void __fastcall PlrSkillsOnStateEndSound2335(UNIT *ptUnit, DWORD nState)
{
	DWORD hInst;

	hInst = UnitSndFindInstanceInGroup(ptUnit, 2335);
	if (hInst)
		SoundInstRemoveUnitMaybeStop(hInst, ptUnit, TRUE);
}

static void __fastcall PlrSkillsOnStateStartNotMonster422(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (ptUnit->eType == UNIT_MONSTER && MonsterUnitGetTypeLocalIndex(ptUnit) == 422)
		return;
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateStartWithFlag(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	ptUnit->dwFlags |= 262144;
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateStartHidden(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	ptUnit->dwFlags |= 262144;
	ptUnit->dwFlags0 |= CUNITFLAG_20;
}

static void __fastcall PlrSkillsOnStateEndHidden(UNIT *ptUnit, DWORD nState)
{
	ptUnit->dwFlags &= ~262144;
	ptUnit->dwFlags0 &= ~CUNITFLAG_20;
}

static int PlrSkillsFindChargeState(DWORD nState)
{
	int i;

	for (i = 0; i < NUM_CHARGE_STATES; i++)
	{
		if (sgatPlrChargeStates[i].nState == nState)
			return i;
	}
#line 835
	D2WARN(0);
	return 0;
}

static void __fastcall PlrSkillsOnStateStartCharges(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nCharges = (int)dwValue;
	int nIndex;
	int i;

	nIndex = PlrSkillsFindChargeState(nState);
	for (i = 0; i < 3; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgatPlrChargeStates[nIndex].anOverlay[i]);
	if (nCharges > 0 && nCharges <= 3)
		GfxUnitAddOverlay(ptUnit, sgatPlrChargeStates[nIndex].anOverlay[nCharges - 1], 3, 0, 0, 0, 0, 0);
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
	StatsUnitSetValue(ptUnit, 325, dwValue2);
}

static void __fastcall PlrSkillsOnStateEndCharges(UNIT *ptUnit, DWORD nState)
{
	int nIndex;
	int i;

	nIndex = PlrSkillsFindChargeState(nState);
	StatsUnitSetValue(ptUnit, 325, 0);
	for (i = 0; i < 3; i++)
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgatPlrChargeStates[nIndex].anOverlay[i]);
	PlrSkillsOnStateEnd(ptUnit, nState);
	D2CommonStatsUnitSetActiveStateBit(ptUnit, nState, 0);
}

static void __fastcall PlrSkillsOnStateStartLight(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nLevel;

	nLevel = D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(ptUnit));
	QuestsFXStartLight(5, (int)dwValue * 3 / 5, (int)dwValue * 2 / 5, nLevel, FALSE);
}

static void __fastcall PlrSkillsOnStateEndTeleport(UNIT *ptUnit, DWORD nState)
{
	MonUniqueSpawnTeleportFx(ptUnit);
	PlrSkillsOnStateEnd(ptUnit, nState);
}

DWORD PlrSkillsGetListType(DWORD nState)
{
	if (StatsTestStateSharedList(nState))
		return 32;
	if (StatsTestStateLastSix(nState))
		return 16;
	return 0;
}

static DWORD PlrSkillsFindStateList(UNIT *ptUnit, DWORD nState, DWORD *pdwType)
{
	*pdwType = PlrSkillsGetListType(nState);
	if (*pdwType)
		return StatsFindListByMask(ptUnit, *pdwType);
	return StatsFindListByState(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateEnd(UNIT *ptUnit, DWORD nState)
{
	DWORD hList;
	DWORD dwType;

	PlrSkillsRemoveOverlay(ptUnit, sgatPlrState[nState].nOverlay1);
	PlrSkillsRemoveOverlay(ptUnit, sgatPlrState[nState].nOverlay2);
	hList = PlrSkillsFindStateList(ptUnit, nState, &dwType);
	if (hList && StatsGetListState(hList) == nState)
	{
		StatsUnitUnlinkList(ptUnit, hList);
		StatsListFree(hList);
		UnitUpdateAnimRate(ptUnit);
	}
}

static void __fastcall PlrSkillsOnStateStartWithLight(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	if (nState != 2 || ptUnit->eType != UNIT_MONSTER || ptUnit->dwClassId < 422 || ptUnit->dwClassId > 424)
	{
		PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
		PlrSkillsSetLightColor(ptUnit, sgatPlrState[nState].field_18);
	}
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
	SKILLSTXT *ptSkill;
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
	hList = PlrSkillsFindStateList(ptUnit, nState, &dwType);
	if (!hList)
	{
		hList = StatsAllocList(0, dwType, 0, ptUnit->eType, ptUnit->dwId);
		StatsUnitLinkList(ptUnit, hList);
	}
	else if (!(dwType & 16))
		StatsListReset(hList);
	StatsSetListState(hList, nState);
	switch (nState)
	{
	case 159:
		StatsListSetValueA(hList, 45, dwValue);
	case 8:
		StatsListSetValueA(hList, 39, dwValue);
		StatsListSetValueA(hList, 43, dwValue);
		StatsListSetValueA(hList, 41, dwValue);
		break;
	case 129:
		StatsListSetValueA(hList, 19, dwValue2);
		StatsListSetValueA(hList, 25, dwValue);
		break;
	case 25:
		StatsListSetValueA(hList, 67, dwValue);
		StatsListSetValueA(hList, 68, dwValue);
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
		nResist = SkillsCalcCurveParamFive(dwValue, SKILL_FRENZY);
		StatsListSetValueB(hList, 67, nValue);
		StatsListSetValueB(hList, 68, nResist);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 49:
		StatsListSetValueB(hList, 68, dwValue);
		StatsListSetValueB(hList, 119, (int)dwValue2 >> 16);
		StatsListSetValueB(hList, 25, dwValue2 & 65535);
		break;
	case 46:
		if (!StatsUnitGetValue(ptUnit, 50))
			StatsListSetValueB(hList, 50, 1);
		StatsListSetValueB(hList, 51, dwValue);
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
		if (ptUnit != UnitGetPlayer())
			PlrSkillsSetSkillLevel(ptUnit, SKILL_SANCTUARY, (int)dwValue);
		if (dwValue2)
			StatsListSetValueA(hList, 122, dwValue2);
		break;
	case 11:
	case 44:
	case 141:
		StatsListSetValueA(hList, 67, dwValue);
		StatsListSetValueA(hList, 68, dwValue);
		StatsListSetValueA(hList, 69, dwValue);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 157:
		StatsListSetValueA(hList, 67, dwValue);
		StatsListSetValueA(hList, 68, dwValue);
		UnitUpdateAnimRate(ptUnit);
		break;
	case 31:
		ptSkill = (SKILLSTXT *)DataTblsGetSkill(278);
		StatsListSetValueB(hList, 57, SkillsCalcEMinByLevel(278, dwValue) << ptSkill->HitShift);
		StatsListSetValueB(hList, 58, SkillsCalcEMaxByLevel(278, dwValue) << ptSkill->HitShift);
		StatsListSetValueB(hList, 59, SkillsCalcELenByLevel(278, dwValue));
		break;
	case 117:
		StatsListSetValueB(hList, 25, SkillsGetTypeParamThree(SKILL_MAUL) * dwValue);
		break;
	case 120:
		StatsListSetValueB(hList, 67, SkillsCalcCurveParamThree(dwValue, SKILL_HUNGER));
		break;
	case 148:
		StatsListSetValueB(hList, 119, dwValue);
		StatsListSetValueB(hList, 25, dwValue2);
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

static void __fastcall PlrSkillsOnStateEndCyclone(UNIT *ptUnit, DWORD nState)
{
	PlrSkillsOnStateEndFreeList(ptUnit, 151);
	PlrSkillsRemoveOverlay(ptUnit, 207);
	PlrSkillsRemoveOverlay(ptUnit, 209);
	PlrSkillsRemoveOverlay(ptUnit, 211);
	PlrSkillsRemoveOverlay(ptUnit, 208);
	PlrSkillsRemoveOverlay(ptUnit, 210);
	PlrSkillsRemoveOverlay(ptUnit, 212);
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
#line 1456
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

static void __fastcall PlrSkillsOnStateStartCyclone(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	int nValue = (int)dwValue;
	int nMax = (int)dwValue2;
	DWORD hList;
	int nOldValue;
	int nOldMax;
	int nOldParts;
	int nParts;

	hList = StatsFindListByState(ptUnit, 151);
	if (hList)
	{
		nOldValue = StatsListGetValueA(hList, 132);
		nOldMax = StatsListGetValueA(hList, 133);
		if (nValue > nOldValue || nMax != nOldMax)
		{
			PlrSkillsOnStateEndCyclone(ptUnit, nState);
			PlrSkillsCreateCyclone(ptUnit, nValue, nMax);
			return;
		}
		StatsListSetValueB(hList, 132, nValue);
		nOldParts = PlrSkillsThirds(nOldValue, nOldMax);
		nParts = PlrSkillsThirds(nValue, nMax);
		if (nParts >= nOldParts)
			return;
		if (nOldParts == 2)
		{
			if (nParts == 1)
			{
				PlrSkillsRemoveOverlay(ptUnit, 209);
				PlrSkillsRemoveOverlay(ptUnit, 210);
				PlrSkillsRemoveOverlay(ptUnit, -1);
				PlrSkillsRemoveOverlay(ptUnit, -1);
			}
		}
		else if (nOldParts == 3)
		{
			if (nParts == 2)
			{
				PlrSkillsRemoveOverlay(ptUnit, 211);
				PlrSkillsRemoveOverlay(ptUnit, 212);
				PlrSkillsRemoveOverlay(ptUnit, -1);
				PlrSkillsRemoveOverlay(ptUnit, -1);
			}
			else if (nParts == 1)
			{
				PlrSkillsRemoveOverlay(ptUnit, 209);
				PlrSkillsRemoveOverlay(ptUnit, 210);
				PlrSkillsRemoveOverlay(ptUnit, 211);
				PlrSkillsRemoveOverlay(ptUnit, 212);
			}
		}
		return;
	}
	PlrSkillsCreateCyclone(ptUnit, nValue, nMax);
}

static void __fastcall PlrSkillsCreateCyclone(UNIT *ptUnit, int nValue, int nMax)
{
	DWORD hList;

	hList = StatsAllocList(0, 8, 0, ptUnit->eType, ptUnit->dwId);
#line 1536
	D2ASSERT(hList);
	StatsSetListState(hList, 151);
	StatsListSetValueB(hList, 132, nValue);
	StatsListSetValueB(hList, 133, nMax);
	StatsUnitLinkList(ptUnit, hList);
	switch (PlrSkillsThirds(nValue, nMax))
	{
	case 3:
		GfxUnitAddOverlay(ptUnit, 207, 3, 0, 0, 0, 0, 0);
		GfxUnitAddOverlay(ptUnit, 208, 3, 0, 0, 0, 0, 0);
	case 2:
		GfxUnitAddOverlay(ptUnit, 209, 3, 0, 0, 0, 0, 0);
		GfxUnitAddOverlay(ptUnit, 210, 3, 0, 0, 0, 0, 0);
	case 1:
		GfxUnitAddOverlay(ptUnit, 211, 3, 0, 0, 0, 0, 0);
		GfxUnitAddOverlay(ptUnit, 212, 3, 0, 0, 0, 0, 0);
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

static void __fastcall PlrSkillsOnStateStartMaul(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsSetChargeOverlays(ptUnit, (int)dwValue, (int)dwValue2, SKILL_MAUL);
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsSetChargeOverlays(UNIT *ptUnit, int nCharges, int nLevel, int nSkill)
{
	int nMaxCharges;
	int nOverlay;
	int i;

	nMaxCharges = SkillsCalcMaulValue(nLevel);
#line 1784
	D2ASSERT(SkillGetSkillParam1 (SKILL_MAUL));
	D2ASSERT(nCharges <= nMaxCharges);
	nOverlay = (nCharges - 1) * 5 / nMaxCharges;
#line 1789
	D2ASSERT(nOverlay >= 0 && nOverlay <= 4);
	for (i = 0; i < 5; i++)
	{
		if (i == nOverlay)
			continue;
		switch (nSkill)
		{
		case SKILL_HUNGER:
			GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanHungerOverlays[i][0]);
			GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanHungerOverlays[i][1]);
			break;
		case SKILL_MAUL:
			GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanMaulOverlays[i][0]);
			GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanMaulOverlays[i][1]);
			break;
		}
	}
	for (i = 0; i < 2; i++)
	{
		switch (nSkill)
		{
		case SKILL_HUNGER:
			if (!GfxUnitHasOverlay(ptUnit, sgaanHungerOverlays[nOverlay][i]))
				GfxUnitAddOverlay(ptUnit, sgaanHungerOverlays[nOverlay][i], 3, 0, 0, 0, 0, 0);
			break;
		case SKILL_MAUL:
			if (!GfxUnitHasOverlay(ptUnit, sgaanMaulOverlays[nOverlay][i]))
				GfxUnitAddOverlay(ptUnit, sgaanMaulOverlays[nOverlay][i], 3, 0, 0, 0, 0, 0);
			break;
		}
	}
}

static void __fastcall PlrSkillsOnStateEndMaul(UNIT *ptUnit, DWORD nState)
{
	int i;

	for (i = 0; i < 5; i++)
	{
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanMaulOverlays[i][0]);
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanMaulOverlays[i][1]);
	}
	PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateStartHunger(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	PlrSkillsSetChargeOverlays(ptUnit, (int)dwValue, (int)dwValue2, SKILL_HUNGER);
	PlrSkillsOnStateStart(ptUnit, dwValue, dwValue2, nState);
}

static void __fastcall PlrSkillsOnStateEndHunger(UNIT *ptUnit, DWORD nState)
{
	int i;

	for (i = 0; i < 5; i++)
	{
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanHungerOverlays[i][0]);
		GfxUnitRemoveOverlayClass(ptUnit, 0, sgaanHungerOverlays[i][1]);
	}
	PlrSkillsOnStateEnd(ptUnit, nState);
}

static void __fastcall PlrSkillsOnStateStartLife(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;

	if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 424)
		return;
	PlrSkillsOnStateEndFreeList(ptUnit, 149);
	hList = StatsAllocList(0, 0, 0, ptUnit->eType, ptUnit->dwId);
#line 1920
	D2ASSERT(hList);
	SkillsSetLifeState(ptUnit, hList, dwValue);
	PlrSkillsOnStateStart(ptUnit, 0, 0, 149);
}

static void __fastcall PlrSkillsOnStateEndLife(UNIT *ptUnit, DWORD nState)
{
	SkillsEndLifeState(ptUnit);
	PlrSkillsOnStateEnd(ptUnit, 149);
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

#line 1997
	D2ASSERT(nFlagBlock < UNIT_STATE_BLOCKS);
	return pcdwStates[nFlagBlock] & (1u << (nState % 32));
}

static void __fastcall PlrSkillsOnStateStartItemBonus(UNIT *ptUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
}

static void __fastcall PlrSkillsOnStateEndItemBonus(UNIT *ptUnit, DWORD nState)
{
}

static void __fastcall PlrSkillsOnStateStartMonster(UNIT *hUnit, DWORD dwValue, DWORD dwValue2, DWORD nState)
{
	DWORD hList;

#line 2076
	D2ASSERT(UnitGetType (hUnit) == UNIT_MONSTER);
	UnitSndChangeMode(hUnit, 1);
	if (nState != 2 || hUnit->eType != UNIT_MONSTER || hUnit->dwClassId < 422 || hUnit->dwClassId > 424)
	{
		PlrSkillsOnStateStart(hUnit, dwValue, dwValue2, nState);
		PlrSkillsSetLightColor(hUnit, sgatPlrState[nState].field_18);
	}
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
#line 2094
	D2ASSERT(pcdwCurrentStates);
	for (nState = 0; nState < NUM_PLRSTATES; nState++)
	{
		nFlagBlock = nState / 32;
		dwMask = 1u << (nState % 32);
#line 1997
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
#line 2170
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
