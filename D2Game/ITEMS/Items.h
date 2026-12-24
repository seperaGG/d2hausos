#ifndef D2RE_D2GAME_ITEMS_H
#define D2RE_D2GAME_ITEMS_H

#include "../D2game.h"

void __fastcall ITEMSInitUnit(UNIT *hItem, GAME *ptGame, DWORD dwUnitId, DWORD dwUnused);
GAMEROOM *__fastcall ITEMSFindDropSpot(GAMEROOM *hRoom, COLPOINT *ptCoord, COLPOINT *ptSpawn, int nSize);
int __fastcall ITEMSChooseArmor(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity);
int __fastcall ITEMSChooseWeapon(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity);
int __fastcall ITEMSChooseOtherItem(D2SEED *ptSeed, int nLevelId, int nType, BOOL fNoRarity, BOOL fType28);
void __fastcall ITEMSRollMagicQuality(UNIT *hUnit, int nLevel, int nDivisor, DWORD dwClassId, DWORD *pdwQuality);
BOOL __fastcall ITEMSApplyQuality(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate);
BOOL __fastcall ITEMSInitStats(GAME *ptGame, UNIT **phItem, ITEMCREATE *ptCreate);
UNIT *__fastcall ITEMSCreateFromRecord(GAME *ptGame, ITEMCREATE *ptCreate, BOOL fSeeds);
UNIT *__fastcall ITEMSDropRandom(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, ITEMCREATE *ptCreateOut);
UNIT *__fastcall ITEMSDropGold(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord);
UNIT *__fastcall ITEMSDropArmor(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropWeapon(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropOtherItem(GAME *ptGame, GAMEROOM *hRoom, COLPOINT *ptCoord, int nType, BOOL fNoRarity, UNIT *hSpawner);
UNIT *__fastcall ITEMSDropFromUnit(GAME *ptGame, UNIT *hUnit, DWORD dwQuality, int *pnLevel, ITEMCREATE *ptCreateOut, int nType, BOOL fNoRarity);
UNIT *__fastcall ITEMSCreate(UNIT *hSpawner, DWORD dwClassId, GAME *ptGame, DWORD dwMode, DWORD dwQuality, DWORD dwNoSockets, int nLevel, BOOL fSeeds, DWORD dwSeed, DWORD dwItemSeed);
BOOL __fastcall ITEMSIsInInventory(UNIT *hUnit, UNIT *hItem, INVENTORY *hOtherInventory);
UNIT *__fastcall ITEMSFindByType(UNIT *hUnit, DWORD dwType);
int __fastcall ITEMSGetUnitLevel(UNIT *hUnit, int eLevelId);
void __fastcall ITEMSFree(GAME *ptGame, UNIT *hItem);
void __fastcall ITEMSFreeUniqueLists(GAME *ptGame);
void __fastcall ITEMSWear(GAME *ptGame, UNIT *hUnit, UNIT *hItem);
void __fastcall ITEMSFillCreate(GAME *ptGame, ITEMCREATE *ptCreate, UNIT *hItem, DWORD dwRecreate);
void __fastcall ITEMSDropGoldPiles(GAME *ptGame, UNIT *hUnit, DWORD dwGold);
void __fastcall ITEMSAddGold(GAME *ptGame, UNIT *hUnit, DWORD dwAmount);
void __fastcall ITEMSDropEar(GAME *ptGame, UNIT *hUnit);
DWORD __fastcall ITEMSGetHealingPotion(UNIT *hUnit);
DWORD __fastcall ITEMSGetManaPotion(UNIT *hUnit);
UNIT *__fastcall ITEMSDuplicate(GAME *ptGame, UNIT *hItem, UNIT *hOwner);
void __fastcall ITEMSFreeAll(GAME *ptGame);

#endif
