#include "D2Client.h"

BOOL __fastcall GuildReceiveSavePiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5)
{
	if (!wTotalSize || !wChunkSize)
		return FALSE;
	if (!sgtGame.dwGuildData)
		sgtGame.dwGuildData = GuildsDataNew(0);
	D2CommonGuildsReceiveSave(sgtGame.dwGuildData, pbArg1, wChunkSize, wOffset, wTotalSize, pbArg5);
	return TRUE;
}
BOOL __fastcall GuildReceiveRosterPiece(BYTE *pbArg1, WORD wChunkSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg5)
{
	if (!wTotalSize || !wChunkSize)
		return FALSE;
	if (!sgtGame.dwGuildData)
		sgtGame.dwGuildData = GuildsDataNew(0);
	D2CommonGuildsReceiveRoster(sgtGame.dwGuildData, pbArg1, wChunkSize, wOffset, wTotalSize, pbArg5);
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
		GuildsSetCounterARaw(dwGuild, ((DWORD *)pbArg2)[0], ((DWORD *)pbArg2)[1]);
		return TRUE;
	case 1:
		GuildsSetCounterBRaw(dwGuild, ((DWORD *)pbArg2)[0], ((DWORD *)pbArg2)[1]);
		return TRUE;
	default:
		return FALSE;
	}
}

BOOL __fastcall GuildReceivePostPiece(WORD wSize, WORD wOffset, WORD wTotalSize, BYTE *pbArg4)
{
	if (!wTotalSize || !wSize || !sgtGame.dwGuildData)
		return FALSE;
	GuildsPostReceive(sgtGame.dwGuildData, wSize, wOffset, wTotalSize, pbArg4);
	return TRUE;
}

BOOL __fastcall GuildReceivePost(BYTE *pbArg1)
{
	if (!sgtGame.dwGuildData)
		return FALSE;
	GuildsPostAppend(sgtGame.dwGuildData, "", pbArg1);
	return TRUE;
}
