#ifndef D2RE_D2GAME_A5Q5_H
#define D2RE_D2GAME_A5Q5_H

#include "../D2game.h"

#define A5Q5_STATUES 3

struct A5Q5RECORD
{
	BYTE bDone;
	BYTE bNpcMessageDone;
	BYTE unobserved_02[2];
	BYTE bTimerSet;
	BYTE unobserved_05[3];
	DWORD field_08;
	int nPortals;
	BYTE bStarted;
	BYTE bActivatable;
	BYTE unobserved_12[2];
	DWORD adwStatueIds[A5Q5_STATUES];
	DWORD adwAncientIds[A5Q5_STATUES];
	BYTE abAncientAlive[A5Q5_STATUES];
	BYTE unobserved_2f;
	int anStatueModes[A5Q5_STATUES];
	BYTE abStatueWaking[A5Q5_STATUES];
	BYTE unobserved_3f;
	int nSpawned;
	int nLeft;
	BYTE bAncientsUp;
	BYTE unobserved_49;
	BYTE bDoorOpen;
	BYTE unobserved_4b;
	int nAltarMode;
	DWORD dwAltarId;
	int nPlayers;
	BYTE bDoorPending;
	BYTE unobserved_59[3];
	DWORD dwDoorId;
	int nDoorMode;
};
typedef struct A5Q5RECORD A5Q5RECORD;

void __fastcall A5Q5Init(QUEST *pQuest);
void __fastcall A5Q5SpawnAncient(QUEST *pQuest, UNIT *hObject);
void __fastcall A5Q5PortalOpened(GAME *ptGame, UNIT *hPortal);
void __fastcall A5Q5PortalClosed(GAME *ptGame, UNIT *hPortal);
BOOL __fastcall A5Q5NotActivatable(GAME *ptGame);
int __fastcall A5Q5GetPortals(GAME *ptGame);
void __fastcall QuestsFXOnAncientDeath(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q5IsActivatable(GAME *ptGame);
BOOL __fastcall A5Q5SummitClosed(GAME *ptGame, UNIT *hPlayer, int nLevelId);
void __fastcall A5Q5ObjInitStatueA(OBJINIT *ptInit);
void __fastcall A5Q5ObjInitStatueB(OBJINIT *ptInit);
void __fastcall A5Q5ObjInitStatueC(OBJINIT *ptInit);
BOOL __fastcall A5Q5OperateStatueA(OBJOPERATE *pObjectParam);
void __fastcall A5Q5ObjInitAltar(OBJINIT *ptInit);
void __fastcall A5Q5ObjInitDoor(OBJINIT *ptInit);
BOOL __fastcall A5Q5OperateAltar(OBJOPERATE *pObjectParam);
BOOL __fastcall A5Q5OperateDoor(OBJOPERATE *pObjectParam);
void __fastcall A5Q5PlayerDied(GAME *ptGame, UNIT *hUnit);
BOOL __fastcall A5Q5OperateSign(OBJOPERATE *pObjectParam);
void __fastcall A5Q5ObjInitGate(OBJINIT *ptInit);
BOOL __fastcall A5Q5OperateGate(OBJOPERATE *pObjectParam);

#endif
