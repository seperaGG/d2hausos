#ifndef D2MCPGAME_H
#define D2MCPGAME_H

/* the realm's game records, for the files that call D2MCPClient */
#include "D2MCPClient.h"

struct D2MCPGAMECREATE
{
	char szGameName[16];
	char szPassword[16];
	char szDescription[32];
	DWORD dwFlags;
	BYTE field_44;
	BYTE bLevelDifference;
	BYTE bMaxPlayers;
};

struct D2MCPGAMEINFO
{
	BOOL fTrailingData;
	WORD wToken;
	WORD unobserved_06;
	DWORD dwGameKey;
	DWORD dwElapsedSeconds;
	BYTE bLevel;
	BYTE bLevelDifference;
	BYTE bMaxPlayers;
	BYTE unobserved_13;
	DWORD dwNumPlayers;
	DWORD dwStatus;
	char szGameName[16];
	char szDescription[32];
	WORD awClasses[16];
	WORD awLevels[16];
	char aszPlayerNames[16][16];
};

#endif
