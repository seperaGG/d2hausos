#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\QUEST\\Quests.cpp"
#include "D2Client.h"
#include "D2Macros.h"

static BYTE sgabQuestState[QUEST_NUMCLASS];
static DWORD sgbInit;

void __fastcall QuestsClearInit(void)
{
	sgbInit = 0;
}

void __fastcall UIQuestLogSetQuestUnitPending(DWORD dwArg);

void __fastcall QuestsOnMessageByKind(SCMD_49 *ptCmd)
{
	switch (ptCmd->wKind)
	{
	case 36:
		UIQuestLogSetQuestUnitPending(ptCmd->awArg[0]);
		break;
	case 2:
		UINPCMenuOnQuestRowShowParty(ptCmd->awArg[0]);
		break;
	case 1:
		UIQuestLogOnQuestCommandCounts(ptCmd);
		break;
	case 3:
	case 6:
		UINPCMenuOnQuestMessage(ptCmd);
		break;
	case 4:
	case 13:
		UITextSetScrollRunes(ptCmd);
		break;
	case 23:
		MsgSendEndGameAndLeave();
		ClientSetExitOnReturn(FALSE);
		GameSetLeaveSent(TRUE);
		GameSetLeave();
		break;
	default:
		ErrorManagerLog("Invalid %d Quest data\n", ptCmd->wKind);
		break;
	}
}

void __fastcall QuestsOnStateBytes(BYTE *pbCmd)
{
	memcpy(sgabQuestState, pbCmd + 1, QUEST_NUMCLASS);
	sgbInit = 1;
}

DWORD __stdcall QuestsIsInit(DWORD dwArg)
{
	return sgbInit;
}

DWORD __stdcall QuestsGetState(DWORD dwArg, int idx)
{
#line 101
	D2ASSERT(sgbInit);
#line 106
	D2ASSERT(idx < QUEST_NUMCLASS);
	return sgabQuestState[idx];
}

void __fastcall QuestsOnVideo(BYTE *pbCmd)
{
	VideoPlay(pbCmd[1]);
}

void __fastcall QuestsOnEffect(BYTE *pbCmd)
{
	QuestsFX10022e20(pbCmd[1]);
}
