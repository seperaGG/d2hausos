#include "D2Client.h"

BOOL __fastcall GuildReceiveSavePiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5)
{
	if (!wTotalSize || !wChunkSize)
		return FALSE;
	if (!sgtGame.dwGuildData)
		sgtGame.dwGuildData = GuildsDataNew_7x(0);
	GuildsReceiveSave_h8(sgtGame.dwGuildData, pbArg1, wChunkSize, wOffset, wTotalSize, pbArg5);
	return TRUE;
}
BOOL __fastcall GuildReceiveRosterPiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5)
{
	if (!wTotalSize || !wChunkSize)
		return FALSE;
	if (!sgtGame.dwGuildData)
		sgtGame.dwGuildData = GuildsDataNew_7x(0);
	GuildsReceiveRoster_clw(sgtGame.dwGuildData, pbArg1, wChunkSize, wOffset, wTotalSize, pbArg5);
	return TRUE;
}
DWORD __fastcall GuildGetData(void)
{
	return sgtGame.dwGuildData;
}

BOOL __fastcall GuildReceiveCounter(BYTE bCounter, BYTE *pbArg2)
{
	DWORD dwGuild = sgtGame.dwGuildData;

	if (!dwGuild)
		return FALSE;
	switch (bCounter)
	{
	case 0:
		GuildsSetCounterA_l1Raw(dwGuild, ((DWORD *)pbArg2)[0], ((DWORD *)pbArg2)[1]);
		return TRUE;
	case 1:
		GuildsSetCounterB_kzRaw(dwGuild, ((DWORD *)pbArg2)[0], ((DWORD *)pbArg2)[1]);
		return TRUE;
	default:
		return FALSE;
	}
}

BOOL __fastcall GuildReceivePostPiece(WORD wSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg4)
{
	if (!wTotalSize || !wSize || !sgtGame.dwGuildData)
		return FALSE;
	GuildsPostReceive_suf(sgtGame.dwGuildData, wSize, wOffset, wTotalSize, pbArg4);
	return TRUE;
}

BOOL __fastcall GuildReceivePost(BYTE *pbArg1)
{
	if (!sgtGame.dwGuildData)
		return FALSE;
	GuildsPostAppend_r6h(sgtGame.dwGuildData, "", pbArg1);
	return TRUE;
}
