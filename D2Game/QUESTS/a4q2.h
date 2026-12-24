#ifndef D2RE_D2GAME_A4Q2_H
#define D2RE_D2GAME_A4Q2_H

#include "../D2game.h"

BOOL __fastcall A4Q2MonstersReleased(GAME *ptGame);
void __fastcall A4Q2Init(QUEST *pQuest);

BYTE __fastcall A4Q2Timer(GAME *ptGame, QUEST *pQuest);
#endif
