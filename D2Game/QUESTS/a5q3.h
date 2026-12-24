#ifndef D2RE_D2GAME_A5Q3_H
#define D2RE_D2GAME_A5Q3_H

#include "../D2game.h"

void __fastcall A5Q3AddResistBonus(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q3Init(QUEST *pQuest);
void __fastcall A5Q3ObjInitTownSpot(OBJINIT *ptInit);
void __fastcall A5Q3MakeEntrance(GAME *ptGame, UNIT *hObject);
void __fastcall A5Q3ObjInitEntrance(OBJINIT *ptInit);
void __fastcall A5Q3ObjInitNpc(OBJINIT *ptInit);
void __fastcall A5Q3ObjInitMonster(OBJINIT *ptInit);
void __fastcall A5Q3PortalStep(QUEST *pQuest, UNIT *hPortal);
BOOL __fastcall A5Q3CreateObject(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q3GetObjectSpot(GAME *ptGame, UNIT *hUnit, GAMECOORD *ptCoord);
BOOL __fastcall A5Q3SetSpot(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q3UnitArrived(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q3TestWaiting(GAME *ptGame);
void __fastcall A5Q3NpcSeen(GAME *ptGame);
void __fastcall A5Q3ObjInitFrozenNpc(OBJINIT *ptInit);
BOOL __fastcall A5Q3OperateFrozenNpc(OBJOPERATE *pObjectParam);
void __fastcall A5Q3ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource);
void __fastcall A5Q3ObjectPresetB(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource);

#endif
