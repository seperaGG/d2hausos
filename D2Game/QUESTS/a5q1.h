#ifndef D2RE_D2GAME_A5Q1_H
#define D2RE_D2GAME_A5Q1_H

#include "../D2game.h"

struct A5QPATHINFO
{
	DWORD field_00;
	DWORD field_04;
};
typedef struct A5QPATHINFO A5QPATHINFO;

void __fastcall A5Q0Init(QUEST *pQuest);
BYTE __fastcall QuestsIntroStatusFilter(QUEST *pQuest, UNIT *hPlayer, void *pGameRecord, void *pPlayerRecord, BYTE *pbStatus);
void __fastcall A5Q1Init(QUEST *pQuest);
void __fastcall A5Q1SetDone(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q1ObjInitNpc(OBJINIT *ptInit);
void __fastcall A5Q1MonsterSeen(GAME *ptGame, UNIT *hUnit);
void __fastcall A5Q1ObjectPreset(GAME *ptGame, UNIT *hObject, PRESETFILELIST *pSource);

#endif
