/* For lib.exe only, never linked: D2Common 1.06 exports these functions by their plain names (no ordinal, no decoration).
   lib /def gives such a name to a C++ function only when it sees the function's decorated name in an object. */
#include <windows.h>

void * __stdcall DataTablesGetItemTypeStatsByIndex(int nIndex) { return 0; }
void *DataTablesGetItemTypeStatsTblDesc(void) { return 0; }
void __stdcall INVENTORYCheckDebug(void *ptInventory, const char *pszFile, int nLine) { }
void __stdcall INVENTORYClearGridLocationSafe(void *ptInventory, void *hUnit, void *hItem, int nX, int nY, int nRecord, DWORD dwClient, BYTE bPage, const char *pszFile, int nLine) { }
void __stdcall ITEMMODSCalcEtherealMods(void *hItem) { }
BOOL __stdcall ITEMSAutoStacks(void *hItem) { return 0; }
BOOL __stdcall ITEMSAutoStacksByIndex(int eType) { return 0; }
DWORD __stdcall ITEMSCalculateRuneItemMods(void *hOwner, void *hItem, DWORD dwArg3) { return 0; }
BYTE __stdcall ITEMSCurGemSockets(void *hItem) { return 0; }
int __stdcall ITEMSGemApplyType(void *hItem) { return 0; }
int __stdcall ITEMSGemApplyTypeByIndex(DWORD nIndex) { return 0; }
int __stdcall ITEMSGetIndexInSet(void *hItem) { return 0; }
void __stdcall ITEMSGetItemSkillAndLevelAndChance(int nPacked, int *pnSkill, int *pnLevel, int *pnChance) { }
int __stdcall ITEMSGetQuiver(void *hItem) { return 0; }
int __stdcall ITEMSGetQuiverByIndex(int eType) { return 0; }
DWORD __stdcall ITEMSGetRuneWord(void *hItem) { return 0; }
DWORD __stdcall ITEMSGetSetCompletionRecord(void *hOwner, void *hItem, DWORD dwArg3) { return 0; }
void * __stdcall ITEMSGetSetItemInfo(void *hItem) { return 0; }
int __stdcall ITEMSGetShoots(void *hItem) { return 0; }
int __stdcall ITEMSGetShootsByIndex(int eType) { return 0; }
int __stdcall ITEMSGetStaffMods(void *hItem) { return 0; }
BYTE __stdcall ITEMSGetStorePage(void *hItem) { return 0; }
BYTE __stdcall ITEMSGetVarInvGfx(void *hItem) { return 0; }
const char * __stdcall ITEMSGetVarInvGfxFile(void *hItem, int nVariant) { return 0; }
BOOL __stdcall ITEMSIsA(void *hItem, int nType) { return 0; }
BOOL __stdcall ITEMSIsAByIndex(DWORD dwItemClassIndex, int nType) { return 0; }
BOOL __stdcall ITEMSIsGem(void *hItem) { return 0; }
BOOL __stdcall ITEMSIsMagicOnly(void *hItem) { return 0; }
BOOL __stdcall ITEMSIsNormalOnly(void *hItem) { return 0; }
BOOL __stdcall ITEMSIsReEquip(void *hItem) { return 0; }
BOOL __stdcall ITEMSIsReload(void *hItem) { return 0; }
DWORD __stdcall ITEMSRecalculateSetItemMods(void *hOwner, void *hItem, DWORD dwArg3) { return 0; }
void __stdcall ITEMSSetGemSockets(void *hItem, int nSockets) { }
int SkillGetClass(void) { return 0; }
void __stdcall SkillsAdjustAttackRateToForm(void *hUnit) { }
int __stdcall SkillsGetCountByClass(int eClass) { return 0; }
int __stdcall SkillsGetFirstByClass(int eClass) { return 0; }
BOOL __stdcall StatsChangeSetInactiveFlag(void *hUnit, DWORD dwState, BOOL fSet) { return 0; }
int __stdcall StatsGetCurrentStamina(void *hUnit) { return 0; }
void * __stdcall StatsGetListWithStateAndFlag(void *hUnit, DWORD dwState, DWORD dwFlag) { return 0; }
void * __stdcall StatsGetListWithStateOrFlag(void *hUnit, DWORD dwState, DWORD dwFlag) { return 0; }
void * __stdcall StatsGetNextListWithFlag(void *ptList, DWORD dwFlag) { return 0; }
void __stdcall StatsListAddToList(void *ptList, void *ptAddList) { }
void * __stdcall UnitGetMonsterAttackingWeapon(void *hUnit) { return 0; }
