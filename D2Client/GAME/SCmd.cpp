#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\SCmd.cpp"
#include "D2Client.h"
#include "D2Macros.h"

BYTE *sgpbSave = NULL;
DWORD sgdwSaveUsed = 0;
int sgnMaxUnitPacketDataSize = 0;
BYTE sgbLastCmd = 0;
extern DWORD sgdwBytesReceived;
extern DWORD sgdwBuffersReceived;
extern DWORD sgdwBigBuffers;

static void __fastcall SCmdReadPlayerStatsAndPos(BYTE *pbCmd, SCMD_18DATA *ptData);

static void __fastcall SCmdOnDifficultyAndEnv(BYTE *pbCmd);
static void __fastcall SCmdOnActLoad(BYTE *pbCmd);
static void __fastcall SCmdOnNothing(BYTE *pbCmd);
int __fastcall SCmdGetPlayerActNum(void);
static void __fastcall SCmdOnActEnter(BYTE *pbCmd);
static void __fastcall SCmdOnActLeave(BYTE *pbCmd);
static void __fastcall SCmdOnGameLeave(BYTE *pbCmd);
static void __fastcall SCmdOnRoomEnter(BYTE *pbCmd);
static void __fastcall SCmdOnRoomLeave(BYTE *pbCmd);
static void __fastcall SCmdOnUnitSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnObjectSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnUnitRemove(BYTE *pbCmd);
static void __fastcall SCmdOnControlUnit(BYTE *pbCmd);
static void __fastcall SCmdOnUnitMode(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitModeRoster(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitModeValue(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitPosModeWords(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitPosModeValue(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterMode(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterPosMode(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterModeWords(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterModeValue(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterPosModeWords(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterPosModeValue(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnMonsterModeSeven(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitMsg6E(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitMsg6F(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitMsg70(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitMsg71(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitMsg72(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitOverlay(BYTE *pbCmd);
static void __fastcall sSCmd_UnitChangeState(BYTE *pbCmd);
static void __fastcall sSCmd_UnitChangeStateVal(BYTE *pbCmd);
static void __fastcall sSCmd_UnitChangeStateValVal(BYTE *pbCmd);
static void __fastcall SCmdOnUnitPlace(BYTE *pbCmd);
static void __fastcall SCmdOnUnitModeData(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitPositions(BYTE *pbCmd);
static void __fastcall SCmdOnInteractionStart(BYTE *pbCmd);
static void __fastcall SCmdOnInteractionStop(BYTE *pbCmd);
static void __fastcall SCmdOnQuestRecord(BYTE *pbCmd);
static void __fastcall SCmdOnPlayerStatUpdate(BYTE *pbCmd);
static void __fastcall SCmdOnUnitStat(BYTE *pbCmd);
static __inline void __fastcall SCmdReadPlayerLifeAndPos(BYTE *pbCmd, SCMD_18DATA *ptData);
static void __fastcall SCmdOnPlayerLifeAndPos(BYTE *pbCmd);
static __inline void __fastcall SCmdReadPlayerStatsAndPos(BYTE *pbCmd, SCMD_95DATA *ptData);
static void __fastcall SCmdOnPlayerStatsAndPos(BYTE *pbCmd);
static __inline void __fastcall SCmdReadPlayerStaminaAndPos(BYTE *pbCmd, SCMD_96DATA *ptData);
static void __fastcall SCmdOnPlayerStaminaAndPos(BYTE *pbCmd);
static void __fastcall SCmdOnSkillLevelBonus(BYTE *pbCmd);
static void __fastcall SCmdOnSkillBonusByPage(BYTE *pbCmd);
static void __fastcall SCmdOnSkillLevels(BYTE *pbCmd);
static void __fastcall SCmdOnSkillValue(BYTE *pbCmd);
static void __fastcall SCmdOnSkillCache(BYTE *pbCmd);
static void __fastcall SCmdOnItemSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnItemSpawnOnCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemDrop(BYTE *pbCmd);
static void __fastcall SCmdOnItemOnGround(BYTE *pbCmd);
static void __fastcall SCmdOnItemToGrid(BYTE *pbCmd);
static void __fastcall SCmdOnItemGridToCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemToBodyLoc(BYTE *pbCmd);
static void __fastcall SCmdOnItemSwapHands(BYTE *pbCmd);
static void __fastcall SCmdOnItemBodyLocToCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemBodyLocCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemStatEmptyCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemGridCursor(BYTE *pbCmd);
static void __fastcall SCmdOnUnitSkillOnUnit(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnUnitSkill(UNIT *hUnit, BYTE *pbCmd);
static void __fastcall SCmdOnPlayerChat(BYTE *pbCmd);
static void __fastcall SCmdOnUnitChatClear(BYTE *pbCmd);
static void __fastcall SCmdOnEventMessage(BYTE *pbCmd);
static void __fastcall SCmdOnUnitOverheadText(BYTE *pbCmd);
static void __fastcall SCmdOnTradeAnswer(BYTE *pbCmd);
static void __fastcall SCmdOnTradeUnitItem(BYTE *pbCmd);
static void __fastcall SCmdOnItemToBelt(BYTE *pbCmd);
static void __fastcall SCmdOnItemBeltToCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemBeltCursor(BYTE *pbCmd);
static void __fastcall SCmdOnUnitSound(BYTE *pbCmd);
static void __fastcall SCmdOnItemStat(BYTE *pbCmd);
static void __fastcall SCmdOnItemCursorFlag(BYTE *pbCmd);
static void __fastcall SCmdOnItemFlag(BYTE *pbCmd);
static void __fastcall SCmdOnItemBodyLocToGrid(BYTE *pbCmd);
static void __fastcall SCmdOnCursorItemFree(BYTE *pbCmd);
static void __fastcall SCmdOnItemToCursor(BYTE *pbCmd);
static void __fastcall SCmdOnItemToSocket(BYTE *pbCmd);
static void __fastcall SCmdOnNothingFirst(BYTE *pbCmd);
static void __fastcall SCmdOnItemGridToBodyLoc(BYTE *pbCmd);
static void __fastcall SCmdOnWornItemsRecount(BYTE *pbCmd);
static void __fastcall SCmdOnWornItemsRetest(BYTE *pbCmd);
static void __fastcall SCmdOnItemRemake(BYTE *pbCmd);
static void __fastcall SCmdOnEnvCycle(BYTE *pbCmd);
static void __fastcall SCmdOnQuestMessage(BYTE *pbCmd);
static void __fastcall SCmdOnItemListRow(BYTE *pbCmd);
static void __fastcall SCmdOnMonsterSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnMonsterSpawnUnique(BYTE *pbCmd);
static void __fastcall SCmdOnMonsterUniqueMods(BYTE *pbCmd);
static void __fastcall SCmdOnUseItem(BYTE *pbCmd);
static void __fastcall SCmdOnPlayerSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnRosterEntry(BYTE *pbCmd);
static void __fastcall SCmdOnRosterRemove(BYTE *pbCmd);
static void __fastcall SCmdOnQuestLogEvent(BYTE *pbCmd);
static void __fastcall SCmdOnNpcGreeting(BYTE *pbCmd);
static void __fastcall SCmdOnWornItemsRemove(BYTE *pbCmd);
static void __fastcall SCmdOnPlayerInfoValue(BYTE *pbCmd);
static void __fastcall SCmdOnPortalLevel(BYTE *pbCmd);
static void __fastcall SCmdOnWaypointPanel(BYTE *pbCmd);
static void __fastcall SCmdOnRosterSortKey(BYTE *pbCmd);
static void __fastcall SCmdOnNothingSecond(BYTE *pbCmd);
static void __fastcall SCmdOnMissileSpawn(BYTE *pbCmd);
static void __fastcall SCmdOnDeadBodyItems(BYTE *pbCmd);
static void __fastcall SCmdOnRosterPartyButton(BYTE *pbCmd);
static void __fastcall SCmdOnTradeValue(BYTE *pbCmd);
static void __fastcall SCmdOnPetAddOrRemove(BYTE *pbCmd);
static void __fastcall SCmdOnPetInfo(BYTE *pbCmd);
static void __fastcall SCmdOnSkillKey(BYTE *pbCmd);
static void __fastcall SCmdOnItemStatListFree(BYTE *pbCmd);
static void __fastcall SCmdOnItemUsable(BYTE *pbCmd);
static void __fastcall SCmdOnItemRemakeOnCursor(BYTE *pbCmd);
static void __fastcall SCmdOnMonRegionSeed(BYTE *pbCmd);
static void __fastcall SCmdOnRosterOrPetValues(BYTE *pbCmd);
static void __fastcall SCmdOnRosterValuePair(BYTE *pbCmd);
static void __fastcall SCmdOnRosterObjects(BYTE *pbCmd);
static void __fastcall SCmdOnGuildSavePiece(BYTE *pbCmd);
static void __fastcall SCmdOnGuildRosterPiece(BYTE *pbCmd);
static void __fastcall SCmdOnGuildCounter(BYTE *pbCmd);
static void __fastcall SCmdOnNothingThird(BYTE *pbCmd);
static void __fastcall SCmdOnGuildPostPiece(BYTE *pbCmd);
static void __fastcall SCmdOnGuildPost(BYTE *pbCmd);
static void __fastcall SCmdOnNpcHail(BYTE *pbCmd);
static void __fastcall SCmdOnRosterButton(BYTE *pbCmd);
static void __fastcall SCmdOnPlayerListValue(BYTE *pbCmd);
static void __fastcall SCmdOnRosterParty(BYTE *pbCmd);
static void __fastcall SCmdOnRosterOtherUnit(BYTE *pbCmd);
void __stdcall SCmdNothing(DWORD dwUnused1, DWORD dwUnused2);
void __fastcall SCmdFreeUnitPackets(UNIT *ptUnit);
static void __fastcall SCmdOnJoinAct(BYTE *pbCmd);
static void __fastcall SCmdOnQuestLogStates(BYTE *pbCmd);
static void __fastcall SCmdOnCommandIgnored(BYTE *pbCmd);
static void __fastcall SCmdOnHireListClear(BYTE *pbCmd);
static void __fastcall SCmdOnQuestStateBytes(BYTE *pbCmd);
static void __fastcall SCmdOnQuestVideo(BYTE *pbCmd);
static void __fastcall SCmdOnTradeEvent(BYTE *pbCmd);
static void __fastcall SCmdOnTradePartnerName(BYTE *pbCmd);
static void __fastcall SCmdOnQuestEffect(BYTE *pbCmd);
static void __fastcall SCmdOnPingReply(BYTE *pbCmd);

#pragma pack(push, 1)
struct SCMD107_OVERLAY
{
	BYTE bCmd;
	BYTE bType;
	DWORD dwId;
	WORD wOverlay;
	BYTE bFrames;
};

struct SCMD107_LIFE
{
	BYTE bCmd;
	BYTE bIsPlayer;
	WORD wLife;
	DWORD dwId;
	WORD wLevelId;
};

struct SCMD107_SKILLHIT
{
	BYTE bCmd;
	BYTE bCharges;
	WORD wSkill;
	WORD wLevel;
	BYTE bType;
	DWORD dwId;
	BYTE bTargetType;
	DWORD dwTargetId;
	DWORD dwSeed;
	DWORD dwY;
};

struct SCMD107_SKILLEND
{
	BYTE bCmd;
	BYTE bType;
	DWORD dwId;
	WORD wSkill;
};

struct SCMD107_RUNEWORD
{
	BYTE bCmd;
	BYTE bRemove;
	WORD field_02;
	WORD wIndex;
	BYTE abRune[1];
};
#pragma pack(pop)

typedef void (__fastcall *PFNSKILLHIT)(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);

void __fastcall SkillsAssOnFistsOfFireHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnClawsOfThunderHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnBladesOfIceHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnTigerStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnCobraStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsAssOnRoyalStrikeHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsDruidOnArmageddonHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwSeed, DWORD dwY, int nCharges);
void __fastcall SkillsDruidOnVolcanoHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwX, DWORD dwY, int nCharges);
void __fastcall SkillsMonOnTargetMissileHit(UNIT *ptUnit, UNIT *ptTarget, int nLevel, DWORD dwX, DWORD dwY, int nCharges);

static void __fastcall SCmdOnSkillHit(BYTE *pbCmd);
static void __fastcall SCmdOnSkillEnd(BYTE *pbCmd);
static void __fastcall SCmdOnMonsterClassLoad(BYTE *pbCmd);
static void __fastcall SCmdOnRuneWord(BYTE *pbCmd);

PFNSKILLHIT sgapfnSkillHit[9] =
{
	SkillsAssOnFistsOfFireHit,
	SkillsAssOnClawsOfThunderHit,
	SkillsAssOnBladesOfIceHit,
	SkillsAssOnTigerStrikeHit,
	SkillsAssOnCobraStrikeHit,
	SkillsAssOnRoyalStrikeHit,
	SkillsDruidOnArmageddonHit,
	SkillsDruidOnVolcanoHit,
	SkillsMonOnTargetMissileHit,
};

#pragma pack(push, 1)
struct SCMD107_SKILLKEY
{
	BYTE bCmd;
	BYTE bKey;
	BYTE bSkillId;
	BYTE bHand;
	DWORD dwItemId;
};

struct SCMD107_HIRE
{
	BYTE bCmd;
	WORD wName;
	WORD wValue;
};

struct SCMD_ITEMEX
{
	BYTE bCmd;
	BYTE bAction;
	BYTE abData[250];
};

struct SCMD_ITEMUNITEX
{
	BYTE bCmd;
	BYTE bAction;
	BYTE abData[255];
};
#pragma pack(pop)

#define SCMD_WEAPONSWAP 151

void __fastcall ItemRetestWornItems(UNIT *ptUnit);
void __fastcall UIRestartLoadResolution(void);
void __fastcall UINPCMenu2a640(WORD wName, DWORD dwValue);
void __fastcall UIInvToggleWeaponTab(void);
void __fastcall ItemOnSpawnEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnSpawnOnCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnDropEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnGroundEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnToGridEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnStatEmptyCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnTradeUnitItemEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnGridCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnBeltToCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnBeltCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd);
void __fastcall ItemOnGridToCursorEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnToBodyLocEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnSwapHandsEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnBodyLocToCursorEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnBodyLocCursorEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnBodyLocToGridEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnToSocketEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnGridToBodyLocEx(SCMD_ITEMUNITEX *ptCmd);
UNIT *__fastcall ItemOnRemakeEx(SCMD_ITEMUNITEX *ptCmd);
void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd);

static void __fastcall SCmdOnMonsterStat(BYTE *pbCmd);
static void __fastcall SCmdOnHireValue(BYTE *pbCmd);
static void __fastcall SCmdOnWeaponSwap(BYTE *pbCmd);
static void __fastcall SCmdOnItemEx(BYTE *pbCmd);
static void __fastcall SCmdOnItemUnitEx(BYTE *pbCmd);

#pragma pack(push, 1)
struct SCMD107_MONAI
{
	BYTE bCmd;
	DWORD dwId;
	WORD wValue;
};

struct SCMD107_ITEMSKILLUNIT
{
	BYTE bCmd;
	BYTE bType;
	DWORD dwId;
	WORD wSkill;
	BYTE bLevel;
	BYTE bTargetType;
	DWORD dwTargetId;
	WORD wArg;
};

struct SCMD107_ITEMSKILLPOINT
{
	BYTE bCmd;
	BYTE bType;
	DWORD dwId;
	WORD wSkill;
	BYTE bLevel;
	WORD wX;
	WORD wY;
	WORD wArg;
};
#pragma pack(pop)

void __fastcall MonsterOnAiWord(SCMD107_MONAI *ptCmd);
void __fastcall SkillItemUseOnUnit(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, UNIT *ptTarget, WORD wArg);
void __fastcall SkillItemUseAtPoint(UNIT *ptUnit, DWORD dwSkill, DWORD dwLevel, DWORD dwX, DWORD dwY, WORD wArg);
static void __fastcall SCmdOnMonsterAiWord(BYTE *pbCmd);
static void __fastcall SCmdOnItemSkillOnUnit(BYTE *pbCmd);
static void __fastcall SCmdOnItemSkillAtPoint(BYTE *pbCmd);

SCMDSTRUCT sgatSCmds[NUM_SCMDS] =
{
	{ SCmdOnNothing, 1, NULL },
	{ SCmdOnDifficultyAndEnv, 7, NULL },
	{ SCmdOnJoinAct, 1, NULL },
	{ SCmdOnActLoad, 12, NULL },
	{ SCmdOnActEnter, 1, NULL },
	{ SCmdOnActLeave, 1, NULL },
	{ SCmdOnGameLeave, 1, NULL },
	{ SCmdOnRoomEnter, 6, NULL },
	{ SCmdOnRoomLeave, 6, NULL },
	{ SCmdOnUnitSpawn, 11, NULL },
	{ SCmdOnUnitRemove, 6, NULL },
	{ SCmdOnControlUnit, 6, NULL },
	{ SCmdOnNothing, 9, SCmdOnUnitMode },
	{ SCmdOnNothing, 13, SCmdOnUnitModeRoster },
	{ SCmdOnNothing, 12, SCmdOnUnitModeValue },
	{ SCmdOnNothing, 16, SCmdOnUnitPosModeWords },
	{ SCmdOnNothing, 16, SCmdOnUnitPosModeValue },
	{ SCmdOnUnitOverlay, 9, NULL },
	{ sSCmd_UnitChangeState, 26, NULL },
	{ sSCmd_UnitChangeStateVal, 14, NULL },
	{ sSCmd_UnitChangeStateValVal, 18, NULL },
	{ SCmdOnUnitPlace, 11, NULL },
	{ SCmdOnUnitPositions, -1, NULL },
	{ SCmdOnNothing, -1, SCmdOnUnitModeData },
	{ SCmdOnPlayerLifeAndPos, 15, NULL },
	{ SCmdOnPlayerStatUpdate, 2, NULL },
	{ SCmdOnPlayerStatUpdate, 2, NULL },
	{ SCmdOnPlayerStatUpdate, 3, NULL },
	{ SCmdOnPlayerStatUpdate, 5, NULL },
	{ SCmdOnPlayerStatUpdate, 3, NULL },
	{ SCmdOnPlayerStatUpdate, 4, NULL },
	{ SCmdOnPlayerStatUpdate, 6, NULL },
	{ SCmdOnUnitStat, 10, NULL },
	{ SCmdOnSkillLevelBonus, 12, NULL },
	{ SCmdOnSkillValue, 12, NULL },
	{ SCmdOnSkillCache, 13, NULL },
	{ NULL, 90, NULL },
	{ NULL, 90, NULL },
	{ SCmdOnPlayerChat, -1, NULL },
	{ SCmdOnUnitOverheadText, 40, NULL },
	{ SCmdOnInteractionStart, 103, NULL },
	{ SCmdOnQuestRecord, 97, NULL },
	{ SCmdOnTradeAnswer, 15, NULL },
	{ SCmdOnNothing, 0, NULL },
	{ SCmdOnUnitSound, 8, NULL },
	{ SCmdOnItemSpawn, 68, NULL },
	{ SCmdOnItemSpawnOnCursor, 68, NULL },
	{ SCmdOnItemDrop, 68, NULL },
	{ SCmdOnItemOnGround, 68, NULL },
	{ SCmdOnItemToGrid, 68, NULL },
	{ SCmdOnItemGridToCursor, 68, NULL },
	{ SCmdOnItemToBodyLoc, 68, NULL },
	{ SCmdOnItemSwapHands, 68, NULL },
	{ SCmdOnItemBodyLocToCursor, 68, NULL },
	{ SCmdOnItemBodyLocCursor, 68, NULL },
	{ SCmdOnItemStatEmptyCursor, 68, NULL },
	{ SCmdOnTradeUnitItem, 45, NULL },
	{ SCmdOnTradeUnitItem, 45, NULL },
	{ SCmdOnItemGridCursor, 68, NULL },
	{ SCmdOnItemToBelt, 68, NULL },
	{ SCmdOnItemBeltToCursor, 68, NULL },
	{ SCmdOnItemBeltCursor, 68, NULL },
	{ SCmdOnItemStat, 11, NULL },
	{ SCmdOnItemCursorFlag, 8, NULL },
	{ SCmdOnItemFlag, 13, NULL },
	{ SCmdOnItemBodyLocToGrid, 68, NULL },
	{ SCmdOnCursorItemFree, 6, NULL },
	{ SCmdOnItemToCursor, 68, NULL },
	{ SCmdOnItemToSocket, 68, NULL },
	{ SCmdOnNothingFirst, 13, NULL },
	{ SCmdOnItemGridToBodyLoc, 68, NULL },
	{ SCmdOnWornItemsRecount, 11, NULL },
	{ SCmdOnWornItemsRetest, 11, NULL },
	{ SCmdOnItemRemake, 68, NULL },
	{ SCmdOnItemRemakeOnCursor, 68, NULL },
	{ NULL, 0, NULL },
	{ SCmdOnNothing, 16, SCmdOnUnitSkillOnUnit },
	{ SCmdOnNothing, 15, SCmdOnUnitSkill },
	{ SCmdOnItemListRow, 7, NULL },
	{ SCmdOnHireListClear, 1, NULL },
	{ SCmdOnQuestMessage, 15, NULL },
	{ SCmdOnObjectSpawn, 14, NULL },
	{ SCmdOnQuestLogStates, 42, NULL },
	{ SCmdOnEnvCycle, 10, NULL },
	{ SCmdOnCommandIgnored, 3, NULL },
	{ SCmdOnMonsterSpawn, 13, NULL },
	{ SCmdOnMonsterSpawnUnique, 46, NULL },
	{ SCmdOnMonsterUniqueMods, 14, NULL },
	{ SCmdOnUseItem, 7, NULL },
	{ SCmdOnPlayerSpawn, 26, NULL },
	{ SCmdOnEventMessage, 40, NULL },
	{ SCmdOnRosterEntry, -1, NULL },
	{ SCmdOnRosterRemove, 5, NULL },
	{ SCmdOnQuestLogEvent, 5, NULL },
	{ SCmdOnQuestStateBytes, 38, NULL },
	{ SCmdOnPlayerInfoValue, 5, NULL },
	{ SCmdOnPortalLevel, 7, NULL },
	{ SCmdOnQuestVideo, 2, NULL },
	{ SCmdOnInteractionStop, 7, NULL },
	{ SCmdOnWaypointPanel, 21, NULL },
	{ NULL, 0, NULL },
	{ SCmdOnRosterSortKey, 7, NULL },
	{ SCmdOnNothingSecond, 7, NULL },
	{ SCmdOnNothing, 15, SCmdOnMonsterMode },
	{ SCmdOnNothing, 20, SCmdOnMonsterPosMode },
	{ SCmdOnNothing, 12, SCmdOnMonsterModeWords },
	{ SCmdOnNothing, 12, SCmdOnMonsterModeValue },
	{ SCmdOnNothing, 16, SCmdOnMonsterPosModeWords },
	{ SCmdOnNothing, 16, SCmdOnMonsterPosModeValue },
	{ SCmdOnNothing, 10, SCmdOnMonsterModeSeven },
	{ SCmdOnNothing, 1, SCmdOnUnitMsg6E },
	{ SCmdOnNothing, 1, SCmdOnUnitMsg6F },
	{ SCmdOnNothing, 1, SCmdOnUnitMsg70 },
	{ SCmdOnNothing, 1, SCmdOnUnitMsg71 },
	{ SCmdOnNothing, 1, SCmdOnUnitMsg72 },
	{ SCmdOnMissileSpawn, 33, NULL },
	{ SCmdOnDeadBodyItems, 10, NULL },
	{ SCmdOnRosterPartyButton, 13, NULL },
	{ SCmdOnUnitChatClear, 6, NULL },
	{ SCmdOnTradeEvent, 2, NULL },
	{ SCmdOnTradePartnerName, 21, NULL },
	{ SCmdOnTradeValue, 6, NULL },
	{ SCmdOnPetAddOrRemove, 13, NULL },
	{ SCmdOnSkillKey, 8, NULL },
	{ SCmdOnItemStatListFree, 6, NULL },
	{ SCmdOnItemUsable, 18, NULL },
	{ SCmdOnMonRegionSeed, 5, NULL },
	{ SCmdOnRosterOrPetValues, 10, NULL },
	{ NULL, 4, NULL },
	{ SCmdOnPetInfo, 20, NULL },
	{ SCmdOnRosterObjects, 29, NULL },
	{ SCmdOnGuildSavePiece, -1, NULL },
	{ SCmdOnGuildCounter, -1, NULL },
	{ SCmdOnNothingThird, 8, NULL },
	{ SCmdOnGuildPostPiece, -1, NULL },
	{ SCmdOnGuildPost, -1, NULL },
	{ SCmdOnGuildRosterPiece, -1, NULL },
	{ SCmdOnQuestEffect, 2, NULL },
	{ SCmdOnNpcHail, 6, NULL },
	{ SCmdOnRosterButton, 6, NULL },
	{ SCmdOnPlayerListValue, 11, NULL },
	{ SCmdOnRosterParty, 7, NULL },
	{ SCmdOnRosterOtherUnit, 10, NULL },
	{ SCmdOnPingReply, 33, NULL },
	{ SCmdOnRosterValuePair, 13, NULL },
	{ SCmdOnNpcGreeting, 26, NULL },
	{ SCmdOnWornItemsRemove, 6, NULL },
	{ SCmdOnSkillBonusByPage, 8, NULL },
	{ SCmdOnSkillLevels, -1, NULL },
	{ SCmdOnPlayerStatsAndPos, 13, NULL },
	{ SCmdOnPlayerStaminaAndPos, 9, NULL },
	{ SCmdOnWeaponSwap, 1, NULL },
	{ SCmdOnMonsterAiWord, 7, NULL },
	{ SCmdOnItemSkillOnUnit, 16, NULL },
	{ SCmdOnItemSkillAtPoint, 15, NULL },
	{ SCmdOnHireValue, 7, NULL },
	{ SCmdOnItemEx, -1, NULL },
	{ SCmdOnItemUnitEx, -1, NULL },
	{ SCmdOnMonsterStat, 7, NULL },
	{ SCmdOnMonsterStat, 8, NULL },
	{ SCmdOnMonsterStat, 10, NULL },
	{ SCmdOnMonsterStat, 7, NULL },
	{ SCmdOnMonsterStat, 8, NULL },
	{ SCmdOnSkillHit, 24, NULL },
	{ SCmdOnMonsterClassLoad, 3, NULL },
	{ SCmdOnSkillEnd, 8, NULL },
	{ SCmdOnRuneWord, -1, NULL },
};

static inline void SCmdWriteSave(void)
{
	char szDir[1024];
	char szFile[500];
	FILE *pFile;

#line 31
	D2ASSERT(gszPlrName[0] != '\0');
	if (sgdwSaveUsed >= 130)
	{
		sgptInitParams->wCharFlags = *(WORD *)(sgpbSave + 24);
		SafesockGetSavePath(szDir, sizeof(szDir));
		sprintf(szFile, "%s%s.d2s", szDir, gszPlrName);
		pFile = fopen(szFile, "wb");
		if (pFile)
		{
			fwrite(sgpbSave, sgdwSaveUsed, 1, pFile);
			fclose(pFile);
		}
	}
}

void __fastcall SCmdDispatchSysMsg(BYTE *pbBuffer, int nSize)
{
	BYTE *pbDst;
	BYTE *pbSrc;
	int i;
	if (nSize == -1)
		return;
	switch (pbBuffer[0])
	{
	case 167:
		sgfServerSessionOpen = TRUE;
		return;
	case 168:
		sgfServerSessionOpen = FALSE;
		return;
	case 171:
		if (sgpbSave && pbBuffer[2])
		{
#line 63
			D2FREE2(sgpbSave);
			sgpbSave = NULL;
			sgdwSaveUsed = 0;
		}
		if (!sgpbSave)
		{
#line 70
			sgpbSave = (BYTE *)D2ALLOC2(*(DWORD *)(pbBuffer + 3));
		}
		pbDst = sgpbSave + sgdwSaveUsed;
		pbSrc = pbBuffer + 7;
		for (i = 0; i < (int)pbBuffer[1]; i++)
			*pbDst++ = *pbSrc++;
		sgdwSaveUsed += pbBuffer[1];
		if (*(DWORD *)(pbBuffer + 3) != sgdwSaveUsed)
			return;
		SCmdWriteSave();
#line 85
		D2FREE2(sgpbSave);
		sgpbSave = NULL;
		sgdwSaveUsed = 0;
		return;
	case 172:
		switch (*(DWORD *)(pbBuffer + 1))
		{
		case 1:
			GameLeaveWithReason(0);
			return;
		case 2:
			GameLeaveWithReason(1);
			return;
		case 3:
			GameLeaveWithReason(2);
			return;
		case 4:
			GameLeaveWithReason(3);
			return;
		case 5:
			GameLeaveWithReason(4);
			return;
		case 6:
			GameLeaveWithReason(5);
			return;
		case 7:
			GameLeaveWithReason(10);
			return;
		case 8:
			GameLeaveWithReason(11);
			return;
		case 9:
			GameLeaveWithReason(12);
			return;
		case 10:
			GameLeaveWithReason(13);
			return;
		case 11:
			GameLeaveWithReason(14);
			return;
		case 12:
			GameLeaveWithReason(15);
			return;
		case 13:
			GameLeaveWithReason(16);
			return;
		case 14:
			GameLeaveWithReason(17);
			return;
		case 15:
			GameLeaveWithReason(18);
			return;
		case 16:
			GameLeaveWithReason(19);
			return;
		case 17:
			GameLeaveWithReason(20);
			return;
		case 18:
			GameLeaveWithReason(21);
			return;
		case 19:
			GameLeaveWithReason(22);
			return;
		case 20:
			GameLeaveWithReason(23);
			return;
		case 21:
			GameLeaveWithReason(24);
			return;
		case 24:
			GameLeaveWithReason(26);
			return;
		case 23:
			GameLeaveWithReason(25);
			return;
		default:
			GameLeaveWithReason(9);
			return;
		}
	}
}

static void __fastcall SCmdOnDifficultyAndEnv(BYTE *pbCmd)
{
	SCMD_01 *ptCmd = (SCMD_01 *)pbCmd;
	DWORD dwFlags = ptCmd->dwArenaFlags;

	GameSetDifficulty(ptCmd->bDifficulty);
	GameSetExpansion(pbCmd[6]);
	EnvSetFlags(dwFlags);
	UIInit();
}

static void __fastcall SCmdOnActLoad(BYTE *pbCmd)
{
	SCMD_03 *ptCmd = (SCMD_03 *)pbCmd;

	GameCreateAct(ptCmd->bAct, ptCmd->dwSeed, ptCmd->dwObjectSeed, ptCmd->wLevelId);
}

static void __fastcall SCmdOnNothing(BYTE *pbCmd)
{
}

static void __fastcall SCmdOnJoinAct(BYTE *pbCmd)
{
	MsgSendJoinAct(pbCmd);
}

static __inline int SCmdGetUnitActNum(UNIT *ptUnit)
{
	DWORD hRoom;

	hRoom = UnitGetPathRoom(ptUnit);
	if (hRoom)
		return DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
#line 1643
	D2FATAL("Could not get act!");

	return DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
}

static void __fastcall SCmdOnActEnter(BYTE *pbCmd)
{
	sgfInGame = TRUE;
	sgfActLeft = FALSE;
	GfxLoadLevelSets((BYTE)SCmdGetPlayerActNum());
	UnitSndClearKeptCommand(UnitGetPlayer());
}

void __fastcall GameUnloadActEnv(void);

static void __fastcall SCmdOnActLeave(BYTE *pbCmd)
{
	GameUnloadActEnv();
	sgfInGame = FALSE;
	sgfActLeft = TRUE;
	sgdwActLeaveTick = GetTickCount();
}

static void __fastcall SCmdOnGameLeave(BYTE *pbCmd)
{
	if (gnGameType == 7 || gnGameType == 9)
	{
		if (!GameGetLeaveSent())
			GameLeaveWithReason(8);
	}
	if (gnGameType == 2 || gnGameType == 3)
	{
		if (sgfInGame)
			GameLeaveWithReason(7);
	}
	sgfLeave = TRUE;
}

static void __fastcall SCmdOnRoomEnter(BYTE *pbCmd)
{
	SCMD_07 *ptCmd = (SCMD_07 *)pbCmd;
	UNIT *ptPlayer;
	DWORD hRoom; WORD wX = ptCmd->wX; WORD wY = ptCmd->wY;

#line 1706
	D2ASSERT(ghAct);
	ptPlayer = UnitGetPlayer();
	hRoom = ptPlayer ? UnitGetPathRoom(ptPlayer) : 0;
	DungeonActFindRoomA(ghAct, ptCmd->bLevelId, wX, wY, hRoom);
}

static void __fastcall SCmdOnRoomLeave(BYTE *pbCmd)
{
	SCMD_07 *ptCmd = (SCMD_07 *)pbCmd;
	UNIT *ptPlayer;
	DWORD hRoom; WORD wX = ptCmd->wX; WORD wY = ptCmd->wY;

#line 1726
	D2ASSERT(ghAct);
	ptPlayer = UnitGetPlayer();
	hRoom = ptPlayer ? UnitGetPathRoom(ptPlayer) : 0;
	DungeonActFindRoomB(ghAct, ptCmd->bLevelId, wX, wY, hRoom);
}

static void __fastcall SCmdOnUnitSpawn(BYTE *pbCmd)
{
	SCMD_09 *ptCmd = (SCMD_09 *)pbCmd;
	UNIT *ptUnit;
	WORD wX = ptCmd->wX; WORD wY = ptCmd->wY; DWORD dwId = ptCmd->dwId; int bType = ptCmd->bType;

	ptUnit = UnitCreateById(dwId, ptCmd->bClassId, wX, wY, bType, 0);
	if (ptUnit && ptUnit->eType == UNIT_MONSTER)
		GfxUnitLoadAllMonsterSets(ptUnit);
}

static void __fastcall SCmdOnObjectSpawn(BYTE *pbCmd)
{
	SCMD_4A *ptCmd = (SCMD_4A *)pbCmd;

	UnitCreateObject(ptCmd->dwId, ptCmd->wClassId, ptCmd->wX, ptCmd->wY, ptCmd->bType, 0, ptCmd->bMode, ptCmd->field_0d);
}

static void __fastcall SCmdOnQuestLogStates(BYTE *pbCmd)
{
	UIQuestLogOnStates(pbCmd);
}

static void __fastcall SCmdOnUnitRemove(BYTE *pbCmd)
{
	SCMD_0A *ptCmd = (SCMD_0A *)pbCmd;
	DWORD dwId = ptCmd->dwId;

	if (ptCmd->bType == UNIT_MONSTER && dwId == RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, TRUE))
		return;
	UnitDestroyById(dwId, ptCmd->bType);
}

static void __fastcall SCmdOnControlUnit(BYTE *pbCmd)
{
	SCMD_0A *ptCmd = (SCMD_0A *)pbCmd;
	DWORD dwId = ptCmd->dwId;

	UnitChangeControlUnit(UnitGetFromId(dwId, ptCmd->bType));
	GfxLoadPlayerCofTable();
}

static inline void SCmdClearArgs(DWORD *pdwArgs)
{
	int i;

	for (i = 0; i < 7; i++)
		pdwArgs[i] = 0;
}

static void __fastcall SCmdOnUnitMode(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_0C *ptCmd = (SCMD_0C *)pbCmd;
	UNITMODEARGS tArgs;

	SCmdClearArgs((DWORD *)&tArgs);
	tArgs.field_00 = ptCmd->field_07;
	tArgs.field_04 = ptCmd->field_08;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnUnitModeRoster(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_0D *ptCmd = (SCMD_0D *)pbCmd;
	UNITMODEARGS tArgs;
	DWORD dwId;

	tArgs.field_00 = ptCmd->field_07;
	tArgs.field_04 = ptCmd->field_09;
	dwId = ptCmd->dwId;
	tArgs.field_08 = ptCmd->field_0b;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
	if (ptCmd->bType == UNIT_PLAYER)
		RosterSetLife(dwId, ptCmd->bLife);
}

static void __fastcall SCmdOnUnitModeValue(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_0E *ptCmd = (SCMD_0E *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_00 = ptCmd->field_07;
	tArgs.field_04 = ptCmd->field_08;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnUnitPosModeWords(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_0F *ptCmd = (SCMD_0F *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_00 = ptCmd->field_07;
	tArgs.field_04 = ptCmd->field_09;
	tArgs.field_08 = ptCmd->field_0b;
	UnitModeApplyServerPosition(hUnit, ptCmd->wX, ptCmd->wY, 0, 0, 0);
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnUnitPosModeValue(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_10 *ptCmd = (SCMD_10 *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_00 = ptCmd->field_07;
	tArgs.field_04 = ptCmd->field_08;
	UnitModeApplyServerPosition(hUnit, ptCmd->wX, ptCmd->wY, 0, 0, 0);
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterMode(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_60 *ptCmd = (SCMD_60 *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_00 = ptCmd->wX;
	tArgs.field_04 = ptCmd->wY;
	tArgs.field_08 = ptCmd->field_0a;
	tArgs.field_0c = ptCmd->field_0c;
	tArgs.field_10 = ptCmd->field_0d;
	tArgs.field_14 = ptCmd->field_0e;
	tArgs.dwHitClass = ptCmd->bHitClass;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterPosMode(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_61 *ptCmd = (SCMD_61 *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_00 = ptCmd->field_0a;
	tArgs.field_04 = ptCmd->field_0b;
	tArgs.field_08 = ptCmd->field_0f;
	tArgs.field_0c = ptCmd->field_11;
	tArgs.field_10 = ptCmd->field_12;
	tArgs.field_14 = ptCmd->field_13;
	tArgs.dwHitClass = ptCmd->bHitClass;
	UnitModeApplyServerPosition(hUnit, ptCmd->wX, ptCmd->wY, 0, 0, 0);
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterModeWords(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_62 *ptCmd = (SCMD_62 *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_0c = 2;
	tArgs.field_14 = 4;
	tArgs.field_00 = ptCmd->field_06;
	tArgs.field_04 = ptCmd->field_08;
	tArgs.field_08 = ptCmd->field_0a;
	tArgs.field_10 = ptCmd->field_0b;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterModeValue(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_63 *ptCmd = (SCMD_63 *)pbCmd;
	UNITMODEARGS tArgs;

	tArgs.field_0c = 2;
	tArgs.field_10 = 0;
	tArgs.field_00 = ptCmd->field_06;
	tArgs.field_04 = ptCmd->field_07;
	tArgs.field_14 = 4;
	tArgs.field_08 = ptCmd->field_0b;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterPosModeWords(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_64 *ptCmd = (SCMD_64 *)pbCmd;
	UNITMODEARGS tArgs;

	UnitModeApplyServerPosition(hUnit, ptCmd->wX, ptCmd->wY, 0, 0, 0);
	tArgs.field_00 = ptCmd->field_06;
	tArgs.field_04 = ptCmd->field_08;
	tArgs.field_08 = ptCmd->field_0a;
	tArgs.field_10 = ptCmd->field_0b;
	tArgs.field_0c = 2;
	tArgs.field_14 = 4;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterPosModeValue(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_65 *ptCmd = (SCMD_65 *)pbCmd;
	UNITMODEARGS tArgs;

	UnitModeApplyServerPosition(hUnit, ptCmd->wX, ptCmd->wY, 0, 0, 0);
	tArgs.field_00 = ptCmd->field_06;
	tArgs.field_04 = ptCmd->field_07;
	tArgs.field_08 = ptCmd->field_0b;
	tArgs.field_0c = 2;
	tArgs.field_10 = 0;
	tArgs.field_14 = 4;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnMonsterModeSeven(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_MONMODE7 *ptCmd = (SCMD_MONMODE7 *)pbCmd;
	UNITMODEARGS tArgs;
	WORD wX;
	WORD wY;

	if (!hUnit || !ptCmd)
		return;
	wX = ptCmd->wX;
	wY = ptCmd->wY;
	tArgs.field_00 = wX;
	tArgs.field_04 = wY;
	tArgs.field_08 = ptCmd->field_09;
	tArgs.field_0c = 2;
	tArgs.field_10 = 0;
	tArgs.field_14 = 4;
	tArgs.dwHitClass = 0;
	UnitModeApplyServerPosition(hUnit, wX, wY, 0, 0, 0);
	UnitModeDispatchByType(7, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnUnitMsg6E(UNIT *hUnit, BYTE *pbCmd)
{
}

static void __fastcall SCmdOnUnitMsg6F(UNIT *hUnit, BYTE *pbCmd)
{
}

static void __fastcall SCmdOnUnitMsg72(UNIT *hUnit, BYTE *pbCmd)
{
}

static void __fastcall SCmdOnUnitOverlay(BYTE *pbCmd)
{
	SCMD107_OVERLAY *ptCmd = (SCMD107_OVERLAY *)pbCmd;
	DWORD dwId = ptCmd->dwId;
	WORD Overlay = ptCmd->wOverlay;
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
		return;
#line 2298
	D2ASSERT(Overlay < NUM_OVERLAY_CLASSES);
	UnitAddOverlay(ptUnit, Overlay, ptCmd->bFrames);
}

static void __fastcall sSCmd_UnitChangeState(BYTE *pbCmd)
{
	SCMD_12 *ptCmd = (SCMD_12 *)pbCmd;
	BYTE abData[20];
	UNIT *ptUnit; DWORD dwId = ptCmd->dwId;

	memcpy(abData, ptCmd->abStates, sizeof(abData));
	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
	{
		ErrorManagerLog("WARNING: sSCmd_UnitChangeState, Attempt to change state on a unit the client doesn't" " have!  Type: %d, Id: %d\n", ptCmd->bType, dwId);
		return;
	}
	PlrSkillsUpdateStatesFromServer(ptUnit, abData);
}

static void __fastcall sSCmd_UnitChangeStateVal(BYTE *pbCmd)
{
	SCMD_13 *ptCmd = (SCMD_13 *)pbCmd;
	UNIT *ptUnit;
	DWORD dwId = ptCmd->dwId;
	DWORD dwState = ptCmd->dwState;
	DWORD dwValue = ptCmd->field_0a;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
	{
		ErrorManagerLog("WARNING: sSCmd_UnitChangeStateVal, Attempt to change state on a unit the client" " doesn't have!  Type: %d, Id: %d\n", ptCmd->bType, dwId);
		return;
	}
	PlrSkillsAddState(ptUnit, dwState, dwValue);
}

static void __fastcall sSCmd_UnitChangeStateValVal(BYTE *pbCmd)
{
	SCMD_14 *ptCmd = (SCMD_14 *)pbCmd;
	UNIT *ptUnit;
	DWORD dwId = ptCmd->dwId;
	DWORD dwState = ptCmd->dwState;
	DWORD dwValue1 = ptCmd->field_0a;
	DWORD dwValue2 = ptCmd->field_0e;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
	{
		ErrorManagerLog("WARNING: sSCmd_UnitChangeStateValVal, Attempt to change state on a unit the client" " doesn't have!  Type: %d, Id: %d\n", ptCmd->bType, dwId);
		return;
	}
	PlrSkillsAddStateTwoValues(ptUnit, dwState, dwValue1, dwValue2);
}

static void __fastcall SCmdOnUnitPlace(BYTE *pbCmd)
{
	SCMD_15 *ptCmd = (SCMD_15 *)pbCmd;
	UNIT *ptUnit;
	DWORD dwId = ptCmd->dwId;
	WORD wX = ptCmd->wX;
	WORD wY = ptCmd->wY;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
		return;
	UnitWarpToPoint(ptUnit, wX, wY, ptCmd->field_0a);
	ptUnit->bAct = (BYTE)SCmdGetUnitActNum(ptUnit);
	ptUnit->ptAct = (struct ACT *)ghAct;
	if (ptUnit->eType == UNIT_PLAYER && ptUnit->ptPath)
	{
		PathResetCollisionPattern(ptUnit);
		PathSetCollisionTestMask(ptUnit->ptPath, 7177);
	}
	if (ptUnit != UnitGetPlayer())
		return;
	if (DungeonRoomIsNone(UnitGetPathRoom(ptUnit)))
	{
#line 2420
		D2FATAL("Illegal packet in sSCmd_UnitWarpXY");
	}
	GameExtendLatenessGrace(3000);
}

static void __fastcall SCmdOnUnitModeData(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_17 *ptCmd = (SCMD_17 *)pbCmd;
	UNITMODEARGS tArgs;
	WORD awPos[2];

	if (hUnit == UnitGetPlayer())
		return;
#line 2455
	D2ASSERT(hUnit);
	awPos[0] = *(WORD *)ptCmd->wX;
	awPos[1] = *(WORD *)ptCmd->wY;
	tArgs.field_00 = (DWORD)ptCmd->field_06 >> 1;
	tArgs.field_04 = (DWORD)awPos;
	UnitModeDispatchByType(ptCmd->bMode, hUnit, &tArgs, 1);
}

static __inline void SCmdRecountWornItems(UNIT *ptUnit)
{
	SCMD_40 tCmd;

	if (ptUnit)
	{
		tCmd.bCmd = 71;
		tCmd.bType = (BYTE)ptUnit->eType;
		tCmd.dwId = ptUnit->dwId;
		ItemOnWornItemsRecount(&tCmd, FALSE);
	}
}

static __inline void SCmdOnStatChanged(UNIT *ptUnit, int nStat, DWORD dwValue)
{
	switch (nStat)
	{
	case 6:
		if (dwValue && ptUnit->dwMode == 17)
		{
			UnitSndChangeMode(ptUnit, 5);
			UnitSetAlive(ptUnit);
		}
		break;
	case 0:
	case 2:
		if (ptUnit == UnitGetPlayer())
			ItemRetestWornItems(ptUnit);
		break;
	case 12:
		SCmdRecountWornItems(UnitGetPlayer());
		if (ptUnit == UnitGetPlayer())
			ItemRetestWornItems(ptUnit);
		break;
	}
}

static void __fastcall SCmdOnUnitPositions(BYTE *pbCmd)
{
	SCMD_16 *ptCmd = (SCMD_16 *)pbCmd;
	SCMD_16ENTRY *ptEntry;
	UNIT *ptUnit;
	int i;

#line 2475
	D2ASSERT(ptCmd->bNumUpdates != 0);
	ptEntry = ptCmd->atUpdates;
	for (i = 0; i < (int)ptCmd->bNumUpdates; i++)
	{	WORD wX = ptEntry->wX; WORD wY = ptEntry->wY;
		ptUnit = UnitGetFromId(ptEntry->dwId, ptEntry->bType);
		if (ptUnit)
			UnitModeApplyServerPosition(ptUnit, wX, wY, 0, 0, 0);
		ptEntry++;
	}
}

static void __fastcall SCmdOnInteractionStart(BYTE *pbCmd)
{
	SCMD_21 *ptCmd = (SCMD_21 *)pbCmd;

	UINPCMenuOnInteractionStart(ptCmd->bType, ptCmd->dwId, ptCmd->abQuests, ptCmd->field_06);
}

static void __fastcall SCmdOnInteractionStop(BYTE *pbCmd)
{
	SCMD_5B *ptCmd = (SCMD_5B *)pbCmd;

	UINPCMenuOnInteractionStop(ptCmd->bType, ptCmd->dwId);
}

static void __fastcall SCmdOnQuestRecord(BYTE *pbCmd)
{
	SCMD_22 *ptCmd = (SCMD_22 *)pbCmd;

	UINPCMenuCopyQuestRecord(ptCmd->abQuestRecord);
}

static void __fastcall SCmdOnMonsterStat(BYTE *pbCmd)
{
	UNIT *ptUnit;
	DWORD dwId;
	int nStat;
	DWORD dwValue;
	BOOL fAdd;

	fAdd = FALSE;
	switch (pbCmd[0])
	{
	case 158:
		nStat = pbCmd[1];
		dwValue = pbCmd[6];
		dwId = *(DWORD *)(pbCmd + 2);
		break;
	case 159:
		nStat = pbCmd[1];
		dwValue = *(WORD *)(pbCmd + 6);
		dwId = *(DWORD *)(pbCmd + 2);
		break;
	case 160:
		nStat = pbCmd[1];
		dwValue = *(DWORD *)(pbCmd + 6);
		dwId = *(DWORD *)(pbCmd + 2);
		break;
	case 161:
		nStat = pbCmd[1];
		dwValue = pbCmd[6];
		dwId = *(DWORD *)(pbCmd + 2);
		fAdd = TRUE;
		break;
	case 162:
		nStat = pbCmd[1];
		dwValue = *(WORD *)(pbCmd + 6);
		dwId = *(DWORD *)(pbCmd + 2);
		fAdd = TRUE;
		break;
	default:
		return;
	}
	ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
	if (!ptUnit)
		return;
	if (nStat == 12)
		SCmdRecountWornItems(ptUnit);
	if (fAdd)
		StatsUnitAddValue(ptUnit, nStat, dwValue);
	else
		StatsUnitSetValue(ptUnit, nStat, dwValue);
}

static void __fastcall SCmdOnSkillHit(BYTE *pbCmd)
{
	SCMD107_SKILLHIT *ptCmd = (SCMD107_SKILLHIT *)pbCmd;
	WORD wSkill = ptCmd->wSkill;
	WORD wLevel = ptCmd->wLevel;
	DWORD dwId = ptCmd->dwId;
	DWORD dwTargetId = ptCmd->dwTargetId;
	DWORD dwSeed = ptCmd->dwSeed;
	DWORD dwY = ptCmd->dwY;
	UNIT *ptUnit;
	UNIT *ptTarget;
	int nHandler;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	ptTarget = UnitGetFromId(dwTargetId, ptCmd->bTargetType);
	switch (wSkill)
	{
	case 259:
		nHandler = 0;
		break;
	case 269:
		nHandler = 1;
		break;
	case 274:
		nHandler = 2;
		break;
	case 254:
		nHandler = 3;
		break;
	case 265:
		nHandler = 4;
		break;
	case 280:
		nHandler = 5;
		break;
	case 249:
		nHandler = 6;
		break;
	case 244:
		nHandler = 7;
		break;
	case 307:
		nHandler = 8;
		break;
	default:
		return;
	}
	sgapfnSkillHit[nHandler](ptUnit, ptTarget, wLevel, dwSeed, dwY, ptCmd->bCharges);
}

static void __fastcall SCmdOnSkillEnd(BYTE *pbCmd)
{
	SCMD107_SKILLEND *ptCmd = (SCMD107_SKILLEND *)pbCmd;
	DWORD dwId = ptCmd->dwId;
	WORD wSkill = ptCmd->wSkill;
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
		return;
	switch (wSkill)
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
	D2CommonStatsUnitSetActiveStateBit(ptUnit, 18, 0);
}

static void __fastcall SCmdOnMonsterClassLoad(BYTE *pbCmd)
{
	WORD wClass = *(WORD *)(pbCmd + 1);

	if (wClass < 575)
		GfxLoadMonsterClassSets(wClass, FALSE);
}

static void __fastcall SCmdOnPlayerStatUpdate(BYTE *pbCmd)
{
	UNIT *hUnit;
	int nStat;
	DWORD dwValue;
	BYTE bCmd;

	dwValue = 0;
	nStat = -1;
	bCmd = pbCmd[0];
	hUnit = UnitGetControlUnit();
#line 2785
	D2ASSERT(hUnit);
	switch (bCmd)
	{
	case 25:
		nStat = 14;
		dwValue = StatsUnitGetValue(hUnit, nStat) + pbCmd[1];
		break;
	case 26:
		nStat = 13;
		dwValue = StatsUnitGetValue(hUnit, nStat) + pbCmd[1];
		break;
	case 27:
		nStat = 13;
		dwValue = StatsUnitGetValue(hUnit, nStat) + *(WORD *)(pbCmd + 1);
		break;
	case 28:
		dwValue = *(DWORD *)(pbCmd + 1);
		nStat = 13;
		break;
	case 29:
		nStat = pbCmd[1];
		dwValue = pbCmd[2];
		break;
	case 30:
		nStat = pbCmd[1];
		dwValue = *(WORD *)(pbCmd + 2);
		break;
	case 31:
		dwValue = *(DWORD *)(pbCmd + 2);
		nStat = pbCmd[1];
		break;
	}
	StatsUnitSetValue(hUnit, nStat, dwValue);
	SCmdOnStatChanged(hUnit, nStat, dwValue);
}

static void __fastcall SCmdOnUnitStat(BYTE *pbCmd)
{
	SCMD_19 *ptCmd = (SCMD_19 *)pbCmd;
	UNIT *ptPlayer;
	int nStat;
	DWORD dwValue = ptCmd->dwValue;

	ptPlayer = UnitGetFromId(ptCmd->dwId, UNIT_PLAYER);
	nStat = ptCmd->bStat;
	if (ptPlayer)
	{
		StatsUnitSetValue(ptPlayer, nStat, dwValue);
		SCmdOnStatChanged(ptPlayer, nStat, dwValue);
	}
}

static __inline void __fastcall SCmdReadPlayerLifeAndPos(BYTE *pbCmd, SCMD_18DATA *ptData)
{
	BITBUFFER tBits;

	BitManipInitBuffer(&tBits, pbCmd, 15);
	ptData->bCmd = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->wHitpoints = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wMana = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wStamina = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->bHpRegen = (BYTE)BitManipReadUnsigned(&tBits, 7);
	ptData->bManaRecovery = (BYTE)BitManipReadUnsigned(&tBits, 7);
	ptData->wX = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->wY = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->bDeltaX = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->bDeltaY = (BYTE)BitManipReadUnsigned(&tBits, 8);
}

static void __fastcall SCmdOnPlayerLifeAndPos(BYTE *pbCmd)
{
	SCMD_18DATA tData;
	UNIT *hUnit;
	int nDeltaX;
	int nDeltaY;

	SCmdReadPlayerLifeAndPos(pbCmd, &tData);
	hUnit = UnitGetControlUnit();
	if (!hUnit)
		return;
	StatsUnitSetValue(hUnit, 6, tData.wHitpoints << 8);
	StatsUnitSetValue(hUnit, 8, tData.wMana << 8);
	StatsUnitSetValue(hUnit, 10, tData.wStamina << 8);
	StatsUnitSetValue(hUnit, 74, tData.bHpRegen);
	StatsUnitSetValue(hUnit, 26, tData.bManaRecovery);
	nDeltaX = tData.bDeltaX;
	nDeltaY = tData.bDeltaY;
	if (nDeltaX > 128)
		nDeltaX -= 256;
	if (nDeltaY > 128)
		nDeltaY -= 256;
	UnitModeApplyServerPosition(hUnit, tData.wX, tData.wY, 0, (WORD)(tData.wX + nDeltaX), (WORD)(tData.wY + nDeltaY));
	if (tData.wHitpoints << 8 && hUnit->dwMode == 17)
	{
		UnitSndChangeMode(hUnit, 5);
		UnitSetAlive(hUnit);
	}
}

static __inline void __fastcall SCmdReadPlayerStatsAndPos(BYTE *pbCmd, SCMD_95DATA *ptData)
{
	BITBUFFER tBits;

	BitManipInitBuffer(&tBits, pbCmd, 13);
	ptData->bCmd = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->wHitpoints = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wMana = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wStamina = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wX = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->wY = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->bDeltaX = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->bDeltaY = (BYTE)BitManipReadUnsigned(&tBits, 8);
}

static void __fastcall SCmdOnPlayerStatsAndPos(BYTE *pbCmd)
{
	SCMD_95DATA tData;
	UNIT *hUnit;
	int nDeltaX;
	int nDeltaY;

	SCmdReadPlayerStatsAndPos(pbCmd, &tData);
	hUnit = UnitGetControlUnit();
	if (!hUnit)
		return;
	StatsUnitSetValue(hUnit, 6, tData.wHitpoints << 8);
	StatsUnitSetValue(hUnit, 8, tData.wMana << 8);
	StatsUnitSetValue(hUnit, 10, tData.wStamina << 8);
	nDeltaX = tData.bDeltaX;
	nDeltaY = tData.bDeltaY;
	if (nDeltaX > 128)
		nDeltaX -= 256;
	if (nDeltaY > 128)
		nDeltaY -= 256;
	UnitModeApplyServerPosition(hUnit, tData.wX, tData.wY, 0, (WORD)(tData.wX + nDeltaX), (WORD)(tData.wY + nDeltaY));
	if (tData.wHitpoints << 8 && hUnit->dwMode == 17)
	{
		UnitSndChangeMode(hUnit, 5);
		UnitSetAlive(hUnit);
	}
}

static __inline void __fastcall SCmdReadPlayerStaminaAndPos(BYTE *pbCmd, SCMD_96DATA *ptData)
{
	BITBUFFER tBits;

	BitManipInitBuffer(&tBits, pbCmd, 9);
	ptData->bCmd = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->wStamina = (WORD)BitManipReadUnsigned(&tBits, 15);
	ptData->wX = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->wY = (WORD)BitManipReadUnsigned(&tBits, 16);
	ptData->bDeltaX = (BYTE)BitManipReadUnsigned(&tBits, 8);
	ptData->bDeltaY = (BYTE)BitManipReadUnsigned(&tBits, 8);
}

static void __fastcall SCmdOnPlayerStaminaAndPos(BYTE *pbCmd)
{
	SCMD_96DATA tData;
	UNIT *hUnit;
	int nDeltaX;
	int nDeltaY;

	SCmdReadPlayerStaminaAndPos(pbCmd, &tData);
	hUnit = UnitGetControlUnit();
	if (!hUnit)
		return;
	StatsUnitSetValue(hUnit, 10, tData.wStamina << 8);
	nDeltaX = tData.bDeltaX;
	nDeltaY = tData.bDeltaY;
	if (nDeltaX > 128)
		nDeltaX -= 256;
	if (nDeltaY > 128)
		nDeltaY -= 256;
	UnitModeApplyServerPosition(hUnit, tData.wX, tData.wY, 0, (WORD)(tData.wX + nDeltaX), (WORD)(tData.wY + nDeltaY));
}

static void __fastcall SCmdOnSkillLevelBonus(BYTE *pbCmd)
{
	SCMD_1A *ptCmd = (SCMD_1A *)pbCmd;
	UNIT *hUnit;

	WORD wSkill;

	wSkill = ptCmd->wSkillId;
	hUnit = UnitGetFromId(ptCmd->dwId, UNIT_PLAYER);
	SkillsSetSkillLevel(hUnit, wSkill, ptCmd->field_09, ptCmd->bRemove);
	SkillsSetSkillBonus(hUnit, wSkill, ptCmd->bBonus);
	UISkillstreeSetRequestAnswered();
}

static void __fastcall SCmdOnSkillBonusByPage(BYTE *pbCmd)
{
	SCMD_86 *ptCmd = (SCMD_86 *)pbCmd;
	UNIT *hUnit;
	DWORD dwId;
	int nDelta;
	DWORD dwElemType;
	BYTE bSkillPage;

	dwId = ptCmd->dwId;
	nDelta = ptCmd->bDelta;
	if (nDelta > 128)
		nDelta -= 256;
	dwElemType = ptCmd->bElemType;
	bSkillPage = ptCmd->bSkillPage;
	hUnit = UnitGetFromId(dwId, UNIT_PLAYER);
	if (hUnit)
		SkillsAdjustBonusByPage(hUnit, nDelta, dwElemType, bSkillPage);
}

static void __fastcall SCmdOnSkillLevels(BYTE *pbCmd)
{
	SCMD_87 *ptCmd = (SCMD_87 *)pbCmd;
	SCMD_87ENTRY *ptEntry;
	UNIT *hUnit;
	DWORD dwId;
	BYTE bNumSkills;
	int i;

	dwId = ptCmd->dwId;
	bNumSkills = ptCmd->bNumSkills;
	ptEntry = ptCmd->atSkills;
	hUnit = UnitGetFromId(dwId, UNIT_PLAYER);
	if (!hUnit)
		return;
	for (i = 0; i < (int)bNumSkills; i++)
	{
		SkillsSetSkillLevel(hUnit, ptEntry->wSkillId, ptEntry->bLevel, 0);
		ptEntry++;
	}
}

static void __fastcall SCmdOnSkillValue(BYTE *pbCmd)
{
	SCMD_1A *ptCmd = (SCMD_1A *)pbCmd;
	UNIT *hUnit;
	DWORD hSkill;
	WORD wSkill;

	if (ptCmd->field_0b)
		return;
	wSkill = ptCmd->wSkillId;
	hUnit = UnitGetFromId(ptCmd->dwId, UNIT_PLAYER);
#line 3078
	D2ASSERT(hUnit);
	hSkill = SkillsFindByKey(hUnit, wSkill);
#line 3081
	D2ASSERT(hSkill);
	SkillsSetNodeCount(hSkill, ptCmd->field_09);
}

static void __fastcall SCmdOnSkillCache(BYTE *pbCmd)
{
	WORD wSkill;
	DWORD dwItemId;
	SCMD_1C *ptCmd = (SCMD_1C *)pbCmd;
	UNIT *ptUnit;
	DWORD dwCmdUnitId;

	wSkill = ptCmd->wSkillId;
	dwItemId = ptCmd->dwItemId;
	dwCmdUnitId = ptCmd->dwId;
	ptUnit = UnitGetFromId(dwCmdUnitId, UNIT_PLAYER);
	if (ptCmd->bLeft)
		SkillsCacheLeftSkillRaw((DWORD)ptUnit, wSkill, dwItemId);
	else
		SkillsCacheRightSkillRaw((DWORD)ptUnit, wSkill, dwItemId);
}

static void __fastcall SCmdOnItemSpawn(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnSpawn(&tCmd);
}

static void __fastcall SCmdOnItemSpawnOnCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnSpawnOnCursor(&tCmd);
}

static void __fastcall SCmdOnItemDrop(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnDrop(&tCmd);
}

static void __fastcall SCmdOnItemOnGround(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnGround(&tCmd);
}

static void __fastcall SCmdOnItemToGrid(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnToGrid(&tCmd);
}

static void __fastcall SCmdOnItemGridToCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnGridToCursor(&tCmd);
}

static void __fastcall SCmdOnItemToBodyLoc(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnToBodyLoc(&tCmd);
}

int __fastcall SCmdGetPlayerActNum(void)
{
	DWORD hRoom;

	hRoom = UnitGetControlRoom();
	if (hRoom)
		return DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
#line 1626
	D2FATAL("Could not get act!");

	return DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom));
}

static void __fastcall SCmdOnItemSwapHands(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnSwapHands(&tCmd);
}

static void __fastcall SCmdOnItemBodyLocToCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnBodyLocToCursor(&tCmd);
}

static void __fastcall SCmdOnItemBodyLocCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnBodyLocCursor(&tCmd);
}

static void __fastcall SCmdOnMonsterAiWord(BYTE *pbCmd)
{
	SCMD107_MONAI tCmd;

	tCmd = *(SCMD107_MONAI *)pbCmd;
	MonsterOnAiWord(&tCmd);
}

static void __fastcall SCmdOnItemStatEmptyCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnStatEmptyCursor(&tCmd);
}

static void __fastcall SCmdOnItemGridCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnGridCursor(&tCmd);
}

static void __fastcall SCmdOnUnitMsg70(UNIT *hUnit, BYTE *pbCmd)
{
}

static void __fastcall SCmdOnUnitMsg71(UNIT *hUnit, BYTE *pbCmd)
{
}

static void __fastcall SCmdOnItemSkillOnUnit(BYTE *pbCmd)
{
	SCMD107_ITEMSKILLUNIT *ptCmd = (SCMD107_ITEMSKILLUNIT *)pbCmd;
	DWORD dwId = ptCmd->dwId;
	UNIT *ptUnit;
	UNIT *ptTarget;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (!ptUnit)
		return;
	ptTarget = UnitGetFromId(ptCmd->dwTargetId, ptCmd->bTargetType);
	if (ptTarget)
		SkillItemUseOnUnit(ptUnit, ptCmd->wSkill, ptCmd->bLevel, ptTarget, ptCmd->wArg);
}

static void __fastcall SCmdOnItemSkillAtPoint(BYTE *pbCmd)
{
	SCMD107_ITEMSKILLPOINT *ptCmd = (SCMD107_ITEMSKILLPOINT *)pbCmd;
	DWORD dwId = ptCmd->dwId;
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (ptUnit)
		SkillItemUseAtPoint(ptUnit, ptCmd->wSkill, ptCmd->bLevel, ptCmd->wX, ptCmd->wY, ptCmd->wArg);
}

static void __fastcall SCmdOnUnitSkillOnUnit(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_45 *ptCmd = (SCMD_45 *)pbCmd;
	UNITMODEARGS tArgs;

	SCmdClearArgs((DWORD *)&tArgs);
	tArgs.field_00 = ptCmd->wSkillId;
	tArgs.field_04 = -1;
	tArgs.field_08 = ptCmd->bTargetType;
	tArgs.field_0c = ptCmd->dwTargetId;
	tArgs.field_10 = ptCmd->bSkillLevel;
	UnitModeDispatchByType(22, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnUnitSkill(UNIT *hUnit, BYTE *pbCmd)
{
	SCMD_46 *ptCmd = (SCMD_46 *)pbCmd;
	UNITMODEARGS tArgs;

	SCmdClearArgs((DWORD *)&tArgs);
	tArgs.field_00 = ptCmd->field_06;
	tArgs.field_04 = -1;
	tArgs.field_08 = ptCmd->field_09;
	tArgs.field_0c = ptCmd->field_0b;
	tArgs.field_10 = ptCmd->field_08;
	UnitModeDispatchByType(21, hUnit, &tArgs, 1);
}

static void __fastcall SCmdOnPlayerChat(BYTE *pbCmd)
{
	SCMD_1F *ptCmd = (SCMD_1F *)pbCmd;
	SCMD_1F tCmd;
	char *pszText;

	tCmd.bCmd = ptCmd->bCmd;
	tCmd.bKind = ptCmd->bKind;
	tCmd.unobserved_02 = ptCmd->unobserved_02;
	tCmd.bType = ptCmd->bType;
	tCmd.dwId = ptCmd->dwId;
	tCmd.bColor = ptCmd->bColor;
	tCmd.unobserved_09 = ptCmd->unobserved_09;
	pszText = (char *)pbCmd + 10;
	SStrCopy(tCmd.szName, pszText, 16);
	pszText += SStrLen(pszText) + 1;
	SStrCopy(tCmd.szText, pszText, 256);
	UITextShowPlayerChat(&tCmd);
}

static void __fastcall SCmdOnUnitChatClear(BYTE *pbCmd)
{
	SCMD_69 tCmd;

	tCmd = *(SCMD_69 *)pbCmd;
	UITextClearUnitChat(&tCmd);
}

static void __fastcall SCmdOnEventMessage(BYTE *pbCmd)
{
	SCMD_53 tCmd;

	tCmd = *(SCMD_53 *)pbCmd;
	UITextShowEventMessage(&tCmd);
}

static void __fastcall SCmdOnUnitOverheadText(BYTE *pbCmd)
{
	SCMD_20 tCmd;

	tCmd = *(SCMD_20 *)pbCmd;
	UITextShowOverheadMessage(&tCmd);
}

static void __fastcall SCmdOnTradeAnswer(BYTE *pbCmd)
{
	SCMD_23 tCmd;

	tCmd = *(SCMD_23 *)pbCmd;
	UINPCMenuOnTransactionResult(&tCmd);
}

static void __fastcall SCmdOnTradeUnitItem(BYTE *pbCmd)
{
	SCMD_TRADEITEM tCmd;

	tCmd = *(SCMD_TRADEITEM *)pbCmd;
	ItemOnTradeUnitItem(&tCmd);
}

static void __fastcall SCmdOnItemToBelt(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnToBelt(&tCmd);
}

static void __fastcall SCmdOnItemBeltToCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnBeltToCursor(&tCmd);
}

static void __fastcall SCmdOnItemBeltCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnBeltCursor(&tCmd);
}

static void __fastcall SCmdOnUnitSound(BYTE *pbCmd)
{
	SCMD_25 *ptCmd = (SCMD_25 *)pbCmd;

	UnitSndPlayEventById(ptCmd->dwId, ptCmd->bType, ptCmd->wEvent);
}

static void __fastcall SCmdOnItemStat(BYTE *pbCmd)
{
	SCMD_37 tCmd;

	tCmd = *(SCMD_37 *)pbCmd;
	ItemOnStat(&tCmd);
}

static void __fastcall SCmdOnItemCursorFlag(BYTE *pbCmd)
{
	SCMD_38 tCmd;

	tCmd = *(SCMD_38 *)pbCmd;
	ItemOnCursorFlag(&tCmd);
}

static void __fastcall SCmdOnItemFlag(BYTE *pbCmd)
{
	SCMD_39 tCmd;

	tCmd = *(SCMD_39 *)pbCmd;
	ItemOnFlag(&tCmd);
}

static void __fastcall SCmdOnItemBodyLocToGrid(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnBodyLocToGrid(&tCmd);
}

static void __fastcall SCmdOnCursorItemFree(BYTE *pbCmd)
{
	SCMD_3B tCmd;

	tCmd = *(SCMD_3B *)pbCmd;
	ItemOnCursorItemFree(&tCmd);
}

static void __fastcall SCmdOnItemToCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnToCursor(&tCmd);
}

static void __fastcall SCmdOnItemToSocket(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnToSocket(&tCmd);
}

static void __fastcall SCmdOnNothingFirst(BYTE *pbCmd)
{
}

static void __fastcall SCmdOnItemGridToBodyLoc(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnGridToBodyLoc(&tCmd);
}

static void __fastcall SCmdOnWornItemsRecount(BYTE *pbCmd)
{
	SCMD_40 tCmd;

	tCmd = *(SCMD_40 *)pbCmd;
	ItemOnWornItemsRecount(&tCmd, TRUE);
}

static void __fastcall SCmdOnWornItemsRetest(BYTE *pbCmd)
{
	SCMD_40 tCmd;

	tCmd = *(SCMD_40 *)pbCmd;
	ItemOnWornItemsRetest(&tCmd);
}

static void __fastcall SCmdOnItemRemake(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnRemake(&tCmd);
}

static void __fastcall SCmdOnEnvCycle(BYTE *pbCmd)
{
	SCMD_4C *ptCmd = (SCMD_4C *)pbCmd;
	DWORD dwCycle = ptCmd->dwCycle;
	DWORD dwAngle = ptCmd->dwAngle;

#line 3701
	D2ASSERT(ghAct);
	EnvSetCycle(ghAct, UnitGetControlRoom(), dwCycle, dwAngle, ptCmd->bAlt);
	UnitUpdateObjects();
	SCmdRecountWornItems(UnitGetPlayer());
}

static void __fastcall SCmdOnQuestMessage(BYTE *pbCmd)
{
	SCMD_49 tCmd;

	tCmd = *(SCMD_49 *)pbCmd;
	QuestsOnMessageByKind(&tCmd);
}

static void __fastcall SCmdOnCommandIgnored(BYTE *pbCmd)
{
	EnvOnCommandIgnored(pbCmd);
}

static void __fastcall SCmdOnHireListClear(BYTE *pbCmd)
{
	UINPCMenuClearHireListRows();
}

static void __fastcall SCmdOnItemListRow(BYTE *pbCmd)
{
	SCMD_47 tCmd;

	tCmd = *(SCMD_47 *)pbCmd;
	UINPCMenuAddHireListRow(&tCmd);
}

static void __fastcall SCmdOnMonsterSpawn(BYTE *pbCmd)
{
	SCMD_4E *ptCmd = (SCMD_4E *)pbCmd;
	CUNITNEWARGS tArgs;
	UNIT *ptUnit;
	DWORD dwId = ptCmd->dwId;

	SCmdClearArgs((DWORD *)&tArgs);
	tArgs.dwId = dwId;
	tArgs.dwClassId = ptCmd->wClassId;
	tArgs.dwX = ptCmd->wX;
	tArgs.dwY = ptCmd->wY;
	tArgs.dwPlayerId = 0xFFFFFFFF;
	tArgs.dwMode = ptCmd->bMode;
	ptUnit = UnitCreateMonster(&tArgs, NULL, NULL, 0, 0);
	if (ptUnit)
	{
		GfxUnitLoadAllMonsterSets(ptUnit);
		if (!MonsterGetDexDamageKind(ptUnit) || dwId != RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, TRUE))
		{
			StatsUnitSetValue(ptUnit, 7, 32768);
			StatsUnitSetValue(ptUnit, 6, (DWORD)ptCmd->bLife << 8);
		}
	}
}

static void __fastcall SCmdOnMonsterSpawnUnique(BYTE *pbCmd)
{
	SCMD_4F *ptCmd = (SCMD_4F *)pbCmd;
	CUNITNEWARGS tArgs;
	UNIT *ptUnit;
	DWORD dwId = ptCmd->dwId;
	WORD wNameNumber = ptCmd->wNameNumber;

	SCmdClearArgs((DWORD *)&tArgs);
	tArgs.dwId = dwId;
	tArgs.dwClassId = ptCmd->wClassId;
	tArgs.dwX = ptCmd->wX;
	tArgs.dwY = ptCmd->wY;
	tArgs.dwFlags = ptCmd->wFlags;
	tArgs.dwPlayerId = ptCmd->dwPlayerId;
	tArgs.dwMode = ptCmd->bMode;
	ptUnit = UnitCreateMonster(&tArgs, ptCmd->abComponentVariations, ptCmd->abUniqueMods, wNameNumber, 0);
	if (ptUnit)
	{
		if (!MonsterGetDexDamageKind(ptUnit) || dwId != RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, TRUE))
		{
			StatsUnitSetValue(ptUnit, 7, 32768);
			StatsUnitSetValue(ptUnit, 6, (DWORD)ptCmd->bLife << 8);
		}
		if (MonsterGetDexDamageKind(ptUnit) && ptCmd->bMode == 1)
			ptUnit->dwFlags &= ~262144;
	}
}
static void __fastcall SCmdOnMonsterUniqueMods(BYTE *pbCmd)
{
	SCMD_50 *ptCmd = (SCMD_50 *)pbCmd;
	UNIT *ptUnit;
	CMONSTERDATA *ptMonData;
	CMONUNIQUE *ptUnique;
	DWORD *pdwValues;
	DWORD dwId = ptCmd->dwId;
	WORD wMods01 = ptCmd->wUniqueMods01;
	WORD wMod2 = ptCmd->wUniqueMod2;
	WORD wNameNumber = ptCmd->wNameNumber;
	WORD wChampion = ptCmd->wChampion;

	if (ptCmd->bType != UNIT_MONSTER)
		return;
	ptUnit = UnitGetFromId(dwId, UNIT_MONSTER);
	if (!ptUnit)
		return;
	ptMonData = CMonsterData(ptUnit);
	ptUnique = MonsterGetUnique(ptMonData);
	*MonUniqueGetNameNumber(ptUnique) = wNameNumber;
	pdwValues = MonUniqueGetMods(ptUnique);
	pdwValues[0] = (BYTE)wMods01;
	pdwValues[1] = (BYTE)(wMods01 >> 8);
	pdwValues[2] = (BYTE)wMod2;
	if (wChampion != 0)
		MonsterSetDataFlag(ptMonData, 4, 1);
	MonsterSetDataFlag(ptMonData, 1, 1);
	MonUniqueApplyMods(ptUnit);
}

static void __fastcall SCmdOnUseItem(BYTE *pbCmd)
{
	SCMD_51 tCmd;

	tCmd = *(SCMD_51 *)pbCmd;
	UIUseItemOnServerState(&tCmd);
}

static void __fastcall SCmdOnPlayerSpawn(BYTE *pbCmd)
{
	SCMD_52 *ptCmd = (SCMD_52 *)pbCmd;

	UnitCreatePlayer(ptCmd->dwId, ptCmd->bClassId, ptCmd->wX, ptCmd->wY, ptCmd->abName);
}

static void __fastcall SCmdOnRosterEntry(BYTE *pbCmd)
{
	SCMD_54 *ptCmd = (SCMD_54 *)pbCmd;
	char *pszText = ptCmd->szText;

	RosterAddPlayer(ptCmd->dwUnitId, ptCmd->bClassId, (char *)ptCmd->abName, ptCmd->wLevel, ptCmd->wParty, ptCmd->field_1a, ptCmd->wButton, ptCmd->field_1e, pszText, pszText + strlen(pszText) + 1);
}

static void __fastcall SCmdOnRosterRemove(BYTE *pbCmd)
{
	SCMD_55 *ptCmd = (SCMD_55 *)pbCmd;

	RosterRemovePlayer(ptCmd->field_01);
}

static void __fastcall SCmdOnQuestLogEvent(BYTE *pbCmd)
{
	UIQuestLogOnUpdate(1, pbCmd);
}

static void __fastcall SCmdOnQuestStateBytes(BYTE *pbCmd)
{
	QuestsOnStateBytes(pbCmd);
}

static void __fastcall SCmdOnNpcGreeting(BYTE *pbCmd)
{
	SCMD_84 tCmd;

	tCmd = *(SCMD_84 *)pbCmd;
	UINPCMenuOnNpcGreeting(&tCmd);
}

static void __fastcall SCmdOnWornItemsRemove(BYTE *pbCmd)
{
	SCMD_0A *ptCmd = (SCMD_0A *)pbCmd;
	DWORD dwId = ptCmd->dwId;
	UNIT *ptUnit;

	ptUnit = UnitGetFromId(dwId, ptCmd->bType);
	if (ptUnit)
		ItemRemoveWornItems(ptUnit);
}

static void __fastcall SCmdOnPlayerInfoValue(BYTE *pbCmd)
{
	SCMD_55 *ptCmd = (SCMD_55 *)pbCmd;
	UNIT *hUnit;
	DWORD dwBits = ptCmd->field_01;

	hUnit = UnitGetControlUnit();
#line 4023
	D2ASSERT(hUnit);
	UnitSetPlayerLevelBits(hUnit, dwBits);
}

static void __fastcall SCmdOnPortalLevel(BYTE *pbCmd)
{
	SCMD_59 tCmd;

	tCmd = *(SCMD_59 *)pbCmd;
#line 4035
	D2ASSERT(UnitGetControlUnit());
	ObjectSetPortalInfo(&tCmd);
}

static void __fastcall SCmdOnQuestVideo(BYTE *pbCmd)
{
	QuestsOnVideo(pbCmd);
	UIRestartLoadResolution();
}

static void __fastcall SCmdOnWaypointPanel(BYTE *pbCmd)
{
	SCMD_5C tCmd;

	tCmd = *(SCMD_5C *)pbCmd;
	WpOpenPanel(&tCmd);
}

static void __fastcall SCmdOnRosterSortKey(BYTE *pbCmd)
{
	SCMD_5E *ptCmd = (SCMD_5E *)pbCmd;

	RosterSetSortKey(ptCmd->dwUnitId, ptCmd->field_05);
}

static void __fastcall SCmdOnNothingSecond(BYTE *pbCmd)
{
}

static void __fastcall SCmdOnMissileSpawn(BYTE *pbCmd)
{
	SCMD_66 *ptCmd = (SCMD_66 *)pbCmd;
	CMISSILEARGS tArgs;
	UNIT *ptMissile;
	UNIT *ptOwner;
	int nValue;
	int i;
	int nX = ptCmd->dwX;
	int nY = ptCmd->dwY;
	int nTargetY = ptCmd->dwTargetY;
	int nTargetX = ptCmd->dwTargetX;
	WORD wMissile = ptCmd->wMissile;
	WORD wRangeLeft = ptCmd->wRangeLeft;
	DWORD dwLinkedUnitId = ptCmd->dwLinkedUnitId;

	ptOwner = UnitGetControlUnit();
	memset(&tArgs, 0, sizeof(tArgs));
	tArgs.hSource = ptOwner;
	tArgs.dwFlags = 1073741825;
	tArgs.nX = nX;
	tArgs.nY = nY;
	tArgs.nLevel = ptCmd->bLevel;
	tArgs.dwMissile = wMissile;
	if (nTargetX != 0 && nTargetY != 0)
	{
		tArgs.dwFlags = 1073741857;
		tArgs.nDX = nTargetX;
		tArgs.nDY = nTargetY;
	}
	ptMissile = MissileSpawnFromArgs(&tArgs);
	if (!ptMissile)
		return;
	UnitSetLinkedUnitIds(ptMissile, ptCmd->bLinkedUnitType, dwLinkedUnitId);
	for (i = 0; i < 2; i++)
		MissileSetIndexedByte(ptMissile, i, ptCmd->field_1f[i]);
	MissileSetRangeLeft(ptMissile, wRangeLeft);
	nValue = (int)ptMissile->nAnimLength >> 8;
	ptMissile->nAnimPos = (nValue ? SeedRand(&ptMissile->tSeed, nValue) : 0) << 8;
}

static void __fastcall SCmdOnDeadBodyItems(BYTE *pbCmd)
{
	SCMD_67 tCmd;

	tCmd = *(SCMD_67 *)pbCmd;
	PlayerRemoveBodyItems(&tCmd);
}

static void __fastcall SCmdOnRosterPartyButton(BYTE *pbCmd)
{
	SCMD_68 *ptCmd = (SCMD_68 *)pbCmd;

	RosterSetLevelPartyButton(ptCmd->dwUnitId, ptCmd->wParty, ptCmd->wLevel, ptCmd->field_09, ptCmd->wButton);
}

static void __fastcall SCmdOnTradeEvent(BYTE *pbCmd)
{
	UITradeOnServerEvent(pbCmd);
}

static void __fastcall SCmdOnTradePartnerName(BYTE *pbCmd)
{
	UITradeOnPartnerName(pbCmd);
}

static void __fastcall SCmdOnTradeValue(BYTE *pbCmd)
{
	SCMD_6C *ptCmd = (SCMD_6C *)pbCmd;

	UITradeSetGoldOffered(ptCmd->dwGold, ptCmd->bOwnOffer);
}

static void __fastcall SCmdOnPetAddOrRemove(BYTE *pbCmd)
{
	SCMD_6D *ptCmd = (SCMD_6D *)pbCmd;
	DWORD dwId = ptCmd->dwId;

	if (ptCmd->bAdd)
		RosterPetsAddOrUpdate(dwId, ptCmd->dwOwnerId, ptCmd->bPetType, ptCmd->wClassId);
	else
		RosterPetsRemove(dwId);
}

static void __fastcall SCmdOnPetInfo(BYTE *pbCmd)
{
	SCMD_74 *ptCmd = (SCMD_74 *)pbCmd;
	ROSTERPETARGS tArgs;

	tArgs.field_00 = ptCmd->field_0c;
	tArgs.field_04 = ptCmd->field_10;
	tArgs.field_08 = 0;
	RosterPetsAddOrUpdateInfo(ptCmd->dwId, ptCmd->dwOwnerId, ptCmd->bPetType, ptCmd->wClassId, &tArgs);
}

static void __fastcall SCmdOnSkillKey(BYTE *pbCmd)
{
	SCMD107_SKILLKEY *ptCmd = (SCMD107_SKILLKEY *)pbCmd;
	int nSkill;

	nSkill = ptCmd->bSkillId;
	if (ptCmd->bSkillId == 255)
		nSkill = -1;
	else if (nSkill >= 156 && nSkill < 217)
		nSkill += 65;
	UISpellselSetKeyBinding(ptCmd->bKey, nSkill, ptCmd->bHand, ptCmd->dwItemId);
}

static void __fastcall SCmdOnItemStatListFree(BYTE *pbCmd)
{
	SCMD_6F tCmd;

	tCmd = *(SCMD_6F *)pbCmd;
	ItemOnStatListFree(&tCmd);
}

static void __fastcall SCmdOnItemUsable(BYTE *pbCmd)
{
	SCMD_70 tCmd;

	tCmd = *(SCMD_70 *)pbCmd;
	ItemOnUsable(&tCmd);
}

static void __fastcall SCmdOnItemRemakeOnCursor(BYTE *pbCmd)
{
	SCMD_ITEM tCmd;

	tCmd = *(SCMD_ITEM *)pbCmd;
	ItemOnRemakeOnCursor(&tCmd);
}

static void __fastcall SCmdOnMonRegionSeed(BYTE *pbCmd)
{
	SCMD_55 *ptCmd = (SCMD_55 *)pbCmd;

	MonRegionRegenerate(ptCmd->field_01);
	GfxLoadActPaletteShifts(DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(UnitGetPlayer()))));
}

static void __fastcall SCmdOnRosterOrPetValues(BYTE *pbCmd)
{
	SCMD107_LIFE *ptCmd = (SCMD107_LIFE *)pbCmd;
	BYTE bIsPlayer = ptCmd->bIsPlayer;
	DWORD dwId = ptCmd->dwId;
	WORD wLevelId = ptCmd->wLevelId;
	WORD wLife = ptCmd->wLife;

	if (bIsPlayer)
		RosterSetLifeAndLevelId(dwId, wLife, wLevelId);
	else
		RosterPetsSetLifeAndWord(dwId, wLife, wLevelId);
}

static void __fastcall SCmdOnRosterValuePair(BYTE *pbCmd)
{
	SCMD_83 *ptCmd = (SCMD_83 *)pbCmd;

	RosterSetPosition(ptCmd->dwId, ptCmd->dwX, ptCmd->dwY);
}

static void __fastcall SCmdOnRosterObjects(BYTE *pbCmd)
{
	SCMD_75 *ptCmd = (SCMD_75 *)pbCmd;
	UNIT *ptUnit; DWORD dwA = ptCmd->dwObjectIdA; DWORD dwId = ptCmd->dwId; DWORD dwB = ptCmd->dwObjectIdB;

	ptUnit = UnitGetFromId(dwA, UNIT_OBJECT);
	if (ptUnit)
		ObjectSetOwnerName(ptUnit, ptCmd->szName);
	if (dwB == 0xFFFFFFFF)
		return;
	ptUnit = UnitGetFromId(dwB, UNIT_OBJECT);
	if (ptUnit)
		ObjectSetOwnerName(ptUnit, ptCmd->szName);
	RosterSetBoundIds(dwId, dwA, dwB);
}

static void __fastcall SCmdOnGuildSavePiece(BYTE *pbCmd)
{
	SCMD_76 *ptCmd = (SCMD_76 *)pbCmd;

	if (ptCmd->bCmd == 131)
		GuildReceiveSavePiece(ptCmd->field_01, ptCmd->wChunkSize, ptCmd->wOffset, ptCmd->wTotalSize, ptCmd->abChunk);
}

static void __fastcall SCmdOnGuildRosterPiece(BYTE *pbCmd)
{
	SCMD_76 *ptCmd = (SCMD_76 *)pbCmd;

	if (ptCmd->bCmd == 136)
		GuildReceiveRosterPiece(ptCmd->field_01, ptCmd->wChunkSize, ptCmd->wOffset, ptCmd->wTotalSize, ptCmd->abChunk);
}

static void __fastcall SCmdOnGuildCounter(BYTE *pbCmd)
{
	SCMD_77 *ptCmd = (SCMD_77 *)pbCmd;

	if (ptCmd->bCmd == 132)
		GuildReceiveCounter(ptCmd->bCounter, ptCmd->abData);
}

static void __fastcall SCmdOnNothingThird(BYTE *pbCmd)
{
}

static void __fastcall SCmdOnGuildPostPiece(BYTE *pbCmd)
{
	SCMD_79 *ptCmd = (SCMD_79 *)pbCmd;

	if (ptCmd->bCmd == 134)
		GuildReceivePostPiece(ptCmd->wLength, ptCmd->wOffset, ptCmd->wTotal, ptCmd->abData);
}

static void __fastcall SCmdOnGuildPost(BYTE *pbCmd)
{
	SCMD_7A *ptCmd = (SCMD_7A *)pbCmd;

	if (ptCmd->bCmd == 135)
		GuildReceivePost(ptCmd->abText);
}

static void __fastcall SCmdOnQuestEffect(BYTE *pbCmd)
{
	QuestsOnEffect(pbCmd);
}

static void __fastcall SCmdOnNpcHail(BYTE *pbCmd)
{
	SCMD_7D tCmd;

	tCmd = *(SCMD_7D *)pbCmd;
	UINPCMenuOnNpcHail(&tCmd);
}

static void __fastcall SCmdOnRosterButton(BYTE *pbCmd)
{
	SCMD_7E *ptCmd = (SCMD_7E *)pbCmd;

	RosterSetButton(ptCmd->dwUnitId, ptCmd->bButton);
}

static void __fastcall SCmdOnPlayerListValue(BYTE *pbCmd)
{
	SCMD_7F *ptCmd = (SCMD_7F *)pbCmd;

	RosterAddPlayerListEntry(ptCmd->dwId, ptCmd->dwOtherId, ptCmd->wFlags);
}

static void __fastcall SCmdOnRosterParty(BYTE *pbCmd)
{
	SCMD_5E *ptCmd = (SCMD_5E *)pbCmd;

	RosterSetParty(ptCmd->dwUnitId, ptCmd->field_05);
}

static void __fastcall SCmdOnRosterOtherUnit(BYTE *pbCmd)
{
	SCMD_81 *ptCmd = (SCMD_81 *)pbCmd;
	BYTE bAdd = ptCmd->bAdd;
	DWORD dwId = ptCmd->dwId;
	DWORD dwBodyId = ptCmd->dwBodyId;

	if (bAdd)
		RosterAddOtherUnit(dwId, dwBodyId);
	else
		RosterRemoveOtherUnit(dwId, dwBodyId);
}

static void __fastcall SCmdOnHireValue(BYTE *pbCmd)
{
	SCMD107_HIRE *ptCmd = (SCMD107_HIRE *)pbCmd;

	UINPCMenu2a640(ptCmd->wName, ptCmd->wValue);
}

static void __fastcall SCmdOnWeaponSwap(BYTE *pbCmd)
{
	SCMD107_HIRE *ptCmd = (SCMD107_HIRE *)pbCmd;

#line 4618
	D2ASSERT(ptCmd->bCmd == SCMD_WEAPONSWAP);
	UIInvToggleWeaponTab();
}

static void __fastcall SCmdOnPingReply(BYTE *pbCmd)
{
	GameOnPingReply(pbCmd);
}

static void __fastcall SCmdOnItemEx(BYTE *pbCmd)
{
	SCMD_ITEMEX tCmd;

	tCmd = *(SCMD_ITEMEX *)pbCmd;
	switch (tCmd.bAction)
	{
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 17:
	case 19:
	case 20:
	case 21:
	case 22:
	case 23:
#line 4657
		ErrorManagerWarn("These should be scmd_itemunitex messages!", D2_THIS_FILE, __LINE__);
		break;
	case 0:
		ItemOnSpawnEx(&tCmd);
		break;
	case 1:
		ItemOnSpawnOnCursorEx(&tCmd);
		break;
	case 2:
		ItemOnDropEx(&tCmd);
		break;
	case 3:
		ItemOnGroundEx(&tCmd);
		break;
	case 4:
		ItemOnToGridEx(&tCmd);
		break;
	case 10:
		ItemOnStatEmptyCursorEx(&tCmd);
		break;
	case 13:
		ItemOnGridCursorEx(&tCmd);
		break;
	case 14:
		ItemOnToBeltEx(&tCmd);
		break;
	case 15:
		ItemOnBeltToCursorEx(&tCmd);
		break;
	case 16:
		ItemOnBeltCursorEx(&tCmd);
		break;
	case 18:
		ItemOnToCursorEx(&tCmd);
		break;
	case 11:
	case 12:
		ItemOnTradeUnitItemEx(&tCmd);
		break;
	}
}

static void __fastcall SCmdOnItemUnitEx(BYTE *pbCmd)
{
	SCMD_ITEMUNITEX tCmd;

	tCmd = *(SCMD_ITEMUNITEX *)pbCmd;
	switch (tCmd.bAction)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 4:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
	case 18:
#line 4731
		ErrorManagerWarn("These should be scmd_itemex messages!", D2_THIS_FILE, __LINE__);
		break;
	case 5:
		ItemOnGridToCursorEx(&tCmd);
		break;
	case 6:
		ItemOnToBodyLocEx(&tCmd);
		break;
	case 7:
		ItemOnSwapHandsEx(&tCmd);
		break;
	case 8:
		ItemOnBodyLocToCursorEx(&tCmd);
		break;
	case 9:
		ItemOnBodyLocCursorEx(&tCmd);
		break;
	case 23:
		ItemOnBodyLocReplaceEx(&tCmd);
		break;
	case 17:
		ItemOnBodyLocToGridEx(&tCmd);
		break;
	case 19:
		ItemOnToSocketEx(&tCmd);
		break;
	case 20:
		ItemOnGridToBodyLocEx(&tCmd);
		break;
	case 21:
		ItemOnRemakeEx(&tCmd);
		break;
	case 22:
		ItemOnRemakeOnCursorEx(&tCmd);
		break;
	}
}

static void __fastcall SCmdOnRuneWord(BYTE *pbCmd)
{
	SCMD107_RUNEWORD *ptCmd = (SCMD107_RUNEWORD *)pbCmd;

	if (!ptCmd->bRemove)
		ItemTblsSetRuneWord(ptCmd->wIndex, ptCmd->abRune);
}

void __stdcall SCmdNothing(DWORD dwUnused1, DWORD dwUnused2)
{
}

static UNITPACKETS *SCmdGrowUnitPackets(UNIT *ptUnit)
{
	UNITPACKETS *ptGrown;
	SCMDSTRUCT *ptCmd;
	int i;
	BYTE *pbData;
	int nTotal;
	int nMax;

	nMax = sgnMaxUnitPacketDataSize;
	if (!nMax)
	{
		for (i = 0; i < NUM_SCMDS; i++)
		{
			ptCmd = &sgatSCmds[i];
			if (ptCmd->pfProcessUnit && ptCmd->nCmdSize > nMax)
				nMax = ptCmd->nCmdSize;
		}
		sgnMaxUnitPacketDataSize = nMax + 5;
	}
	ptGrown = UnitGetPackets(ptUnit);
	if (!ptGrown)
	{
#line 5151
		ptGrown = (UNITPACKETS *)D2ALLOC2(sizeof(UNITPACKETS));
		memset(ptGrown, 0, sizeof(UNITPACKETS));
		UnitSetPackets(ptUnit, ptGrown);
	}
	nTotal = ptGrown->nTotal + 5;
	pbData = (BYTE *)D2ALLOC2(nTotal * sgnMaxUnitPacketDataSize);
	memset(pbData, 0, nTotal * sgnMaxUnitPacketDataSize);
	if (ptGrown->pbData)
	{
		memcpy(pbData, ptGrown->pbData, ptGrown->nTotal * sgnMaxUnitPacketDataSize);
#line 5160
		D2FREE2(ptGrown->pbData);
	}
	ptGrown->pbData = pbData;
	ptGrown->nTotal = nTotal;
	return ptGrown;
}

static void SCmdQueueUnitPacket(UNIT *ptUnit, BYTE *pbPacket, int nSize)
{
	UNITPACKETS *ptPacket;

	ptPacket = UnitGetPackets(ptUnit);
	if (!ptPacket || ptPacket->nUsed + 1 == ptPacket->nTotal)
		ptPacket = SCmdGrowUnitPackets(ptUnit);
#line 5176
	D2ASSERT(nSize <= sgnMaxUnitPacketDataSize);
	memcpy(ptPacket->pbData + ptPacket->nUsed * sgnMaxUnitPacketDataSize, pbPacket, nSize);
	ptPacket->nUsed++;
}

void __fastcall SCmdDispatch(BYTE *pbData, int nDataSize)
{
	BYTE *pbBuffer;
	int nSize;
	SCMD_18DATA tScratch;
	SCMDSTRUCT *ptMsgStruct;
	UNIT *ptUnit;
	WORD packetSize;
	BYTE bCmd;
	int nCmd;
	int nPacketSize;
	int nMsgSize;
	DWORD dwUnitId;
	int nUnitType;

	if (nDataSize == -1)
		return;
	nSize = nDataSize;
	pbBuffer = pbData;
	GetTickCount();
	if (nSize > 500)
		sgdwBigBuffers++;
	while (nSize > 0)
	{
		bCmd = pbBuffer[0];
		if (!D2NetGetServerMessageSize(pbBuffer, nDataSize, &nMsgSize))
			return;
		packetSize = nMsgSize;
#line 5604
		D2ASSERT(bCmd < NUM_SCMDS);
		nCmd = bCmd;
		ptMsgStruct = &sgatSCmds[nCmd];
#line 5611
		D2ASSERT((ptMsgStruct->nCmdSize == -1) || (packetSize == (ptMsgStruct->nCmdSize)));
		if ((ptMsgStruct->nCmdSize == -1) || (packetSize == ptMsgStruct->nCmdSize))
		{
			if (ptMsgStruct->pfProcessUnit)
			{
				if (bCmd >= 103 && bCmd <= 109)
				{
					dwUnitId = *(DWORD *)(pbBuffer + 1);
					nUnitType = UNIT_MONSTER;
				}
				else
				{
					dwUnitId = *(DWORD *)(pbBuffer + 2);
					nUnitType = pbBuffer[1];
				}
				ptUnit = UnitGetFromId(dwUnitId, nUnitType);
				if (ptUnit)
				{
					nPacketSize = packetSize;
					SCmdQueueUnitPacket(ptUnit, pbBuffer, nPacketSize);
				}
			}
			switch (bCmd)
			{
			case 24:
				SCmdReadPlayerLifeAndPos(pbBuffer, &tScratch);
				break;
			case 149:
				{
					SCMD_95DATA tScratch95;

					SCmdReadPlayerStatsAndPos(pbBuffer, &tScratch95);
				}
				break;
			case 150:
				{
					SCMD_96DATA tScratch96;

					SCmdReadPlayerStaminaAndPos(pbBuffer, &tScratch96);
				}
				break;
			case 13:
				{
					struct { BYTE bType; DWORD dwId; } tWho;

					tWho.bType = pbBuffer[1];
					tWho.dwId = *(DWORD *)(pbBuffer + 2);
					if (tWho.bType == UNIT_MONSTER)
						UnitGetFromId(tWho.dwId, UNIT_MONSTER);
				}
				break;
			}
			if (ptMsgStruct->pfProcess)
				ptMsgStruct->pfProcess(pbBuffer);
		}
		sgdwBytesReceived += packetSize;
		nSize -= packetSize;
		pbBuffer += packetSize;
		sgbLastCmd = bCmd;
	}
	sgdwBuffersReceived++;
}

void __fastcall SCmdFreeUnitPackets(UNIT *ptUnit)
{
	UNITPACKETS *ptPacket;

	ptPacket = UnitGetPackets(ptUnit);
	if (!ptPacket)
		return;
#line 5807
	D2FREE2(ptPacket->pbData);
	D2FREE2(ptPacket);
	UnitSetPackets(ptUnit, NULL);
}

void __fastcall SCmdProcessUnitPackets(UNIT *ptUnit)
{
	UNITPACKETS *ptPacket;
	SCMDSTRUCT *ptMsgStruct;
	BYTE *pbPacket;
	WORD packetSize;
	BYTE bCmd;
	int i;
	int nMsgSize;

	ptPacket = UnitGetPackets(ptUnit);
	if (!ptPacket)
		return;
#line 5822
	D2ASSERT(ptPacket->nUsed <= ptPacket->nTotal);
	for (i = 0; i < ptPacket->nUsed; i++)
	{
		pbPacket = ptPacket->pbData + sgnMaxUnitPacketDataSize * i;
		if (!D2NetGetServerMessageSize(pbPacket, sgnMaxUnitPacketDataSize, &nMsgSize))
			return;
		packetSize = nMsgSize;
		bCmd = pbPacket[0];
#line 5834
		D2ASSERT(bCmd < NUM_SCMDS);
		ptMsgStruct = &sgatSCmds[bCmd];
#line 5837
		D2ASSERT((ptMsgStruct->nCmdSize == -1) || (packetSize == ptMsgStruct->nCmdSize));
#line 5839
		D2ASSERT(ptMsgStruct->pfProcessUnit);
		ptMsgStruct->pfProcessUnit(ptUnit, pbPacket);
	}
	if (ptPacket->nUsed)
		memset(ptPacket->pbData, 0, ptPacket->nUsed * sgnMaxUnitPacketDataSize);
	ptPacket->nUsed = 0;
}
