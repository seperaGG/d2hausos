#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SNET.CPP"
#include "Storm.h"
#include "StormTpl.h"

#define SNETTRACE
#define SNETTRACELOG	0

extern "C" int __cdecl memcmp(const void *, const void *, size_t); extern "C" int __cdecl strcmp(const char *, const char *);

#define SMEM_ZERO			8
#define SMEM_INPLACE		16

#define SNET_NOPLAYER		255
#define SNET_ERR_NOGAME		0x85100070
#define SNET_ERR_NOPLAYER	0x8510006A
#define SNET_KEY			1397638484
#define SNET_ERR_LEFT		0x85100069
#define SNET_ERR_NODATA		0x8510006B
#define SNET_ERR_NOHANDLER	0x85100073
#define SNET_ALLPLAYERS		0xFFFFFFFF
#define SNET_ALLOTHERS		0xFFFFFFFE
#define SNET_TURN_ACTIVE	65536
#define SNET_TURN_HERE		131072
#define SNET_TURN_ALIVE		262144

struct SNETDEVICE;
struct SNETGAME;

typedef BOOL (__stdcall *PFNSPIDESTROY)(void);
typedef BOOL (__stdcall *PFNSPIFREE)(void *pAddr, void *pData, DWORD dwBytes);
typedef BOOL (__stdcall *PFNSPILOCKDEVICES)(SNETDEVICE **pptList);
typedef BOOL (__stdcall *PFNSPILOCKGAMES)(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETGAME **pptList);
typedef BOOL (__stdcall *PFNSPISEND)(DWORD dwCount, BYTE **ppbAddrs, void *pData, DWORD dwBytes);
typedef BOOL (__stdcall *PFNSPIADVERTISE)(const char *pszName, const char *pszPassword, const char *pszDescription, DWORD dwFlags, DWORD dwElapsed, DWORD dwCategory, DWORD dwParam, DWORD dwLadder, void *pStats, DWORD dwStatsBytes);
typedef BOOL (__stdcall *PFNSPIUNLOCKDEVICES)(SNETDEVICE *ptList);
typedef BOOL (__stdcall *PFNSPIUNLOCKGAMES)(SNETGAME *ptList, DWORD *pdwHintNextCall);
typedef BOOL (__stdcall *PFNSPIPLAYERNAME)(char *pszName, DWORD dwNameChars, char *pszDescription, DWORD dwDescriptionChars);
typedef BOOL (__stdcall *PFNSPICHECKFILE)(const char *pszFile, const BYTE *pbData, DWORD dwBytes, DWORD *pdwResult);
typedef BOOL (__stdcall *PFNSPIGETPERFDATA)(DWORD dwCounter, DWORD *pdwValue, FILETIME *ptTime, LARGE_INTEGER *ptFrequency);
typedef BOOL (__stdcall *PFNSPICHATCOMMAND)(const char *pszGame, const char *pszPlayer, DWORD *pdw1, DWORD *pdw2, const char *pszCommand);
typedef BOOL (__stdcall *PFNSPISTOPADVERTISE)(void);
typedef BOOL (__stdcall *PFNSPIREPORTRESULT)(DWORD dwLadder, DWORD dwNumPlayers, const char **ppszNames, DWORD *pdwResults, const char *pszText1, const char *pszText2);

struct SNETAPPINFO;
struct SNETUSERINFO;
struct SNETUIINFO;
struct SNETVERINFO;

typedef BOOL (__stdcall *PFNSPIINITIALIZE)(SNETAPPINFO *ptApp, SNETUSERINFO *ptUser, SNETUIINFO *ptUi, SNETVERINFO *ptVer, HANDLE hEvent);
typedef BOOL (__stdcall *PFNSPIINITIALIZEDEVICE)(DWORD dwDeviceId, SNETAPPINFO *ptApp, SNETUSERINFO *ptUser, SNETUIINFO *ptUi, SNETVERINFO *ptVer);
typedef BOOL (__stdcall *PFNSPISELECTGAME)(DWORD dwFlags, SNETAPPINFO *ptApp, SNETUSERINFO *ptUser, SNETUIINFO *ptUi, SNETVERINFO *ptVer, DWORD *pdwPlayerId);
typedef BOOL (__stdcall *PFNSPIGETGAMEINFO)(DWORD dwGameId, const char *pszName, const char *pszPassword, SNETGAME *ptGame);
typedef BOOL (__stdcall *PFNSPIRECEIVEEXTERNAL)(char **ppszSenderPath, char **ppszSenderName, char **ppszMessage);
typedef BOOL (__stdcall *PFNSPIFREEEXTERNAL)(char *pszSenderPath, char *pszSenderName, char *pszMessage);
struct MSGHEADER;
typedef BOOL (__stdcall *PFNSPIRECEIVE)(BYTE **ppbAddr, MSGHEADER **pptData, DWORD *pdwBytes);

struct SNETSPI
{
	DWORD				dwSize;
	void				*field_04;
	PFNSPIDESTROY		spiDestroy;
	PFNSPIFREE			spiFree;
	PFNSPIFREEEXTERNAL	spiFreeExternalMessage;
	PFNSPIGETGAMEINFO	spiGetGameInfo;
	PFNSPIGETPERFDATA	spiGetPerformanceData;
	PFNSPIINITIALIZE	spiInitialize;
	PFNSPIINITIALIZEDEVICE	pfnInitializeDevice;
	PFNSPILOCKDEVICES	spiLockDeviceList;
	PFNSPILOCKGAMES		spiLockGameList;
	PFNSPIRECEIVE		spiReceive;
	PFNSPIRECEIVEEXTERNAL	spiReceiveExternalMessage;
	PFNSPISELECTGAME	spiSelectGame;
	PFNSPISEND			pfnSend;
	PFNSPICHATCOMMAND	pfnChatCommand;
	PFNSPIADVERTISE		spiStartAdvertisingGame;
	PFNSPISTOPADVERTISE	spiStopAdvertisingGame;
	PFNSPIUNLOCKDEVICES	spiUnlockDeviceList;
	PFNSPIUNLOCKGAMES	spiUnlockGameList;
	PFNSPIPLAYERNAME	pfnGetDefaultPlayerName;
	PFNSPIREPORTRESULT	pfnReportGameResult;
	PFNSPICHECKFILE		pfnCheckDataFile;
};

struct PROVIDERINFO : TSLinkedNode<PROVIDERINFO>
{
	char		szFileName[260];
	DWORD		dwIndex;
	DWORD		dwId;
	char		szName[128];
	char		szDescription[128];
	DWORD		dwCapsSize;
	DWORD		dwCapsFlags;
	DWORD		field_21C;
	DWORD		field_220;
	DWORD		dwCapsMaxPlayers;
	DWORD		dwCapsBytesPerSec;
	DWORD		dwCapsLatency;
	DWORD		field_230;
	DWORD		field_234;
};

struct SNETCAPS
{
	DWORD		dwSize;
	DWORD		dwFlags;
	DWORD		field_08;
	DWORD		field_0C;
	DWORD		dwMaxPlayers;
	DWORD		dwBytesPerSec;
	DWORD		dwLatency;
	DWORD		field_1C;
	DWORD		field_20;
};

struct SNETDEVICE
{
	DWORD		dwId;
	BYTE		field_004[36];
	char		szName[128];
	char		szDescription[128];
	BYTE		field_128[4];
	SNETDEVICE	*ptNext;
};

struct SNETGAME
{
	DWORD		dwId;
	DWORD		dwFlags;
	DWORD		field_008;
	BYTE		abHostAddr[16];
	BYTE		field_01C[8];
	DWORD		dwCategory;
	char		szName[128];
	char		szDescription[128];
	SNETGAME	*ptNext;
	DWORD		*pdwData;
	DWORD		dwDataBytes;
	DWORD		dwJoinKey1;
	DWORD		dwJoinKey2;
};

struct SNETGAMEINFO
{
	DWORD		field_00;
	DWORD		dwId;
	char		*pszName;
	char		*pszDescription;
	DWORD		dwCategory;
	DWORD		field_14;
	DWORD		field_18;
};

struct MSGHEADER
{
	WORD		wChecksum;
	WORD		wBytes;
	WORD		wSeq;
	WORD		wAckSeq;
	BYTE		bType;
	BYTE		bSubtype;
	BYTE		bPlayerId;
	BYTE		bFlags;
};

struct MESSAGE : TSLinkedNode<MESSAGE>
{
	BYTE		*pbAddr;
	MSGHEADER	*ptHeader;
	DWORD		dwBytes;
	BOOL		fOwnBuffers;
	DWORD		dwCreatedTick;
	DWORD		dwResendTick;
};

typedef TSList<MESSAGE, TSGetLink<MESSAGE> > MESSAGELIST;
struct CONNREC;
typedef TSList<CONNREC, TSGetLink<CONNREC> > CONNLIST;
struct CONNREC : TSLinkedNode<CONNREC>
{
	char		szName[128];
	char		szDescription[128];
	BYTE		abAddr[16];
	DWORD		dwFlags;
	DWORD		dwLastHeardTick;
	DWORD		dwTurnRequestTick;
	DWORD		dwPingTick;
	DWORD		dwLatency;
	DWORD		dwMaxLatency;
	MESSAGELIST	atSentMessages[4];
	MESSAGELIST	atReceivedMessages[4];
	MESSAGELIST	atTakenMessages[4];
	MESSAGELIST	tTakenTurns;
	WORD		awSendSeqs[4];
	WORD		awReceiveSeqs[4];
	WORD		wTurnAckSeq;
	WORD		awAckSeqs[4];
	WORD		awAckSentSeqs[4];
	WORD		field_1EE;
	DWORD		adwAckDueTicks[4];
	DWORD		dwOwnerFlag;
	DWORD		dwJoinPending;
	DWORD		dwContactTick;
	DWORD		dwDropFlags;
	WORD		wDropTurn;
	BYTE		bPlayerId;
	BYTE		bDroppedPlayerId;
};

struct _PLAYERNAME
{
	char		szName[128];
};

typedef TSGrowableArray<_PLAYERNAME> PLAYERNAMEARRAY;

struct USEREVENT : TSLinkedNode<USEREVENT>
{
	DWORD		dwType;
	DWORD		dwPlayerId;
	void		*pData;
	DWORD		dwBytes;
};

struct SNETCOUNTER
{
	DWORD		dwValue;
	DWORD		dwType;
	int			nScale;
	DWORD		dwFromProvider;
};

struct SNETGAMESTATS
{
	DWORD		dwSize;
	DWORD		dwActivePlayers;
	DWORD		dwMaxPlayers;
};

struct SNETAPPINFO
{
	DWORD		dwSize;
	const char	*pszAppName;
	const char	*pszVersionText;
	DWORD		dwJoinKey1;
	DWORD		dwJoinKey2;
	BYTE		field_14[4];
	DWORD		dwMaxPlayers;
	BYTE		field_1C[12];
	DWORD		field_28;
	const char	*field_2C;
	BYTE		field_30[12];
};

struct SNETUSERINFO
{
	DWORD		dwSize;
	const char	*field_04;
	const char	*field_08;
	DWORD		field_0C;
};

typedef int (WINAPI *PFNSNETMESSAGEBOX)(HWND hWnd, LPCSTR pszText, LPCSTR pszCaption, UINT uType);
typedef BOOL (__stdcall *PFNSNETGETART)(DWORD dwId, DWORD dwType, PALETTEENTRY *ptPalette, BYTE *pbBuffer, DWORD dwBufferBytes, int *pnWidth, int *pnHeight, int *pnBitsPerPixel);
typedef BOOL (__stdcall *PFNSNETSELECTED)(DWORD dwProviderId, SNETCAPS *ptCaps, SNETUIINFO *ptUi, SNETVERINFO *ptVer);

struct SNETUIINFO
{
	DWORD		dwSize;
	DWORD		field_04;
	HWND		hWnd;
	PFNSNETGETART		pfnGetArt;
	BYTE		field_10[12];
	PFNSNETSELECTED		pfnProviderSelected;
	PFNSNETMESSAGEBOX	pfnMessageBox;
	BYTE		field_24[44];
};

struct SNETVERINFO
{
	DWORD		dwSize;
	const char	*pszVersion;
	BYTE		field_08[12];
};

typedef BOOL (__stdcall *PFNSNPQUERY)(DWORD dwIndex, DWORD *pdwId, char **ppszName, char **ppszDescription, SNETCAPS **pptCaps);
typedef BOOL (__stdcall *PFNSNPBIND)(DWORD dwIndex, SNETSPI **pptTable);

struct SNETSYSMSG
{
	BYTE		*pbAddr;
	void		*pData;
	DWORD		dwBytes;
	BYTE		bPlayerId;
	BYTE		bSubtype;
	BYTE		field_0E[2];
};

struct SNETPLAYERREC
{
	DWORD		dwBytes;
	DWORD		dwPlayerId;
	DWORD		dwOwnerFlag;
	DWORD		dwFlags;
	DWORD		dwTurn;
	BYTE		abAddr[16];
	char		szNameDescription[256];
};

struct SNETJOINREPLY
{
	DWORD		dwPlayerId;
	DWORD		dwMaxPlayers;
	DWORD		dwTurn;
	DWORD		dwGameFlags;
	DWORD		dwElapsedSeconds;
	char		szNameDescriptionPassword[384];
};

struct SNETSELECTDLG
{
	const SNETCAPS	*ptMinCaps;
	SNETAPPINFO		*ptApp;
	SNETUSERINFO	*ptUser;
	SNETUIINFO		*ptUi;
	SNETVERINFO		*ptVer;
};

typedef SNETCOUNTER SNETCOUNTERS[16];
typedef BOOL SNETSYSSEEN[16];
typedef char SNETNAME[128];
typedef char SNETEMPTY[4];
typedef char SNETVERSION[256];

static SNETCOUNTERS sgaSNetCounters =
{
	{ 0, 0, 0, 0 },
	{ 0, 65536, -1, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },
	{ 0, 272696320, -1, 0 },
	{ 0, 272696320, -1, 0 },
	{ 0, 272696320, -1, 0 },
	{ 0, 272696320, -1, 0 },
	{ 0, 272696320, -4, 0 },
	{ 0, 272696320, -4, 0 },
	{ 0, 272696320, -4, 0 },
	{ 0, 272696320, -4, 0 },
	{ 0, 272696320, -1, 1 },
	{ 0, 272696320, -1, 1 },
	{ 0, 272696320, -4, 1 },
	{ 0, 272696320, -4, 1 },
};
static DWORD sgdwSNetTurnAckDelay = 250;
static DWORD sgdwSNetJoinTimeout = 5000;
static DWORD sgdwSNetTimeout = 1000;
static DWORD sgdwSNetAckDelay = 25;
static DWORD sgdwSNetDelay = 50;
static BYTE sgbSNetPlayerId = 255;

static CCritSect s_api_critsect;
static TSList<PROVIDERINFO, TSGetLink<PROVIDERINFO> > s_spi_available;
static CONNLIST sgtPeers;
static CONNLIST s_conn_local;
static PLAYERNAMEARRAY sgtSNetPlayerTags;
static TSList<USEREVENT, TSGetLink<USEREVENT> > sgtSNetNotifications;
static DWORD s_game_gamemode;
static DWORD s_spi_programid;
static DWORD s_game_initdatabytes;
static DWORD s_api_ladderinfo;
static SNETNAME s_game_gamename;
static DWORD s_conn_gametick;
static BOOL s_game_joining;
static SNETVERSION sgszSNetVer;
static SNETNAME sgszSNetGamePassword;
static DWORD sgdwSNetInit2 = 0;
static SNETSYSSEEN sgadwSNetSysSeen = { 0 };
static DWORD sgdwSNetGameCategory = 0;
static SNETNAME sgszSNetGameDescription = { 0 };
static void *sgpSNetGameData = NULL;
static DWORD sgdwSNetInit1 = 0;
static DWORD sgdwSNetMaxPlayers = 0;
static DWORD sgdwSNetBasePlayer = 0;
static SNETSPI *sgptSNetSpi = NULL;
static HMODULE sghSNetProvider = NULL;
static DWORD sgdwSNetSendClock = 0;
static PROVIDERINFO *sgptSNetProvider = NULL;
static DWORD sgdwSNetProviderCount = 0;
static BYTE *sgpbSNetSendBuffer = NULL;
static HANDLE sghSNetEvent = NULL;
static BOOL sgfSNetThreadStop = 0;
static HANDLE sghSNetThread = NULL;
static BYTE *sgpbSNetDlgBack = NULL;
static BYTE *sgpbSNetDlgButtons = NULL;
static SNETSELECTDLG *sgptSNetDlg = NULL;
static SNETEMPTY sgszSNetNoPassword = { 0 };
static SNETEMPTY sgszSNetNoDescription = { 0 };
static SNETEMPTY sgszSNetNoPlayerName = { 0 };
static SNETEMPTY sgszSNetNoPlayerDescription = { 0 };
static SNETEMPTY sgszSNetNoAppName = { 0 };
static SNETEMPTY sgszSNetNoApp2C = { 0 };
static SNETEMPTY sgszSNetNoUser04 = { 0 };
static SNETEMPTY sgszSNetNoUser08 = { 0 };
static SNETEMPTY sgszSNetJoinNoName = { 0 };
static SNETEMPTY sgszSNetJoinNoPassword = { 0 };
static SNETEMPTY sgszSNetJoinNoPlayerName = { 0 };
static SNETEMPTY sgszSNetJoinNoPlayerDesc = { 0 };
static SNETEMPTY sgszSNetDlgClass = { 0 };
static DWORD sgdwSNetChat2 = 0;
static DWORD sgdwSNetChat1 = 0;

typedef BOOL (__stdcall *SNETENUMDEVICESPROC)(DWORD dwId, const char *pszName, const char *pszDescription);
typedef BOOL (__stdcall *SNETENUMGAMESPROC)(DWORD dwId, const char *pszName, const char *pszDescription);
typedef BOOL (__stdcall *SNETENUMGAMESEXPROC)(SNETGAMEINFO *ptInfo);

BOOL __stdcall SNetCheckDataFile(const char *pszFile, const BYTE *pbData, DWORD dwDataBytes, DWORD *pdwResult);
BOOL __stdcall SNetCreateGame(const char *pszGameName, const char *pszGamePassword, const char *pszGameDescription, DWORD dwGameCategory, void *pGameData, DWORD dwGameDataBytes, DWORD dwMaxPlayers, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId);
BOOL __stdcall SNetCreateLadderGame(const char *pszGameName, const char *pszGamePassword, const char *pszGameDescription, DWORD dwGameCategory, DWORD dwGameLadder, DWORD dwGameFlags, void *pGameData, DWORD dwGameDataBytes, DWORD dwMaxPlayers, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId);
BOOL __stdcall SNetDisconnectAll(DWORD dwFlags);
BOOL __stdcall SNetDropPlayer(DWORD dwPlayer, DWORD dwFlags);
BOOL __stdcall SNetEnumDevices(SNETENUMDEVICESPROC pfnCallback);
BOOL __stdcall SNetEnumGames(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETENUMGAMESPROC pfnCallback, DWORD *pdwHintNextCall);
BOOL __stdcall SNetEnumGamesEx(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETENUMGAMESEXPROC pfnCallback, DWORD *pdwHintNextCall);
BOOL __stdcall SNetGetGameInfo(DWORD dwType, void *pBuffer, DWORD dwBufferBytes, DWORD *pdwBytesWritten);
BOOL __stdcall SNetGetNetworkLatency(DWORD dwType, DWORD *pdwResult);
BOOL __stdcall SNetGetNumPlayers(DWORD *pdwFirstPlayer, DWORD *pdwLastPlayer, DWORD *pdwActivePlayers);
BOOL __stdcall SNetLeaveGame(DWORD dwExitCode);

static CONNREC *__fastcall ConnAddRec(CONNLIST *ptList, const BYTE *pbAddr);
static void __fastcall ConnSetId(CONNREC *ptConn, BYTE bId);
static void __fastcall ConnFreeAll(void);
static void __fastcall ConnFree(CONNREC *ptConn);
static void __fastcall SNetMsgListFree(MESSAGELIST *ptList);
static void __fastcall SNetMsgFreeBuffers(BYTE *pbAddr, MSGHEADER *ptHeader);
static void __fastcall SNetGetGameStats(SNETGAMESTATS *ptStats, DWORD *pdwBytes);
static void __fastcall SNetPlayerNameSet(DWORD dwId, const char *pszName);
static BOOL __fastcall SNetStartAdvertising(void);
static void __fastcall SNetProviderUnload(BOOL fProviders);
static void __fastcall SNetUserEventFreeAll(void);
static void __fastcall SNetCloseEvent(void);
static void __fastcall SNetStopThread(void);
static MESSAGE *__fastcall SNetMsgSend(CONNREC *ptConn, BYTE bType, BYTE bSubtype, const void *pData, DWORD dwBytes);
static void __fastcall SNetMsgAllocBuffers(BYTE **ppbAddr, MSGHEADER **pptHeader, DWORD dwBytes);
static WORD __fastcall SNetMsgChecksum(MSGHEADER *ptHeader);
static WORD __fastcall SNetMsgFletcher(const BYTE *pbData, DWORD dwBytes);
static void __fastcall ConnSendHeader(CONNREC *ptConn, MSGHEADER *ptHeader);
static BOOL __fastcall SNetSpiSend(DWORD dwCount, BYTE **ppbAddrs, void *pData, DWORD dwBytes);
static BOOL __fastcall SNetGameListCopy(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETGAME **pptCopy, DWORD *pdwCount, DWORD *pdwHintNextCall);
static void __fastcall SNetGameInfoFill(SNETGAMEINFO *ptInfo, SNETGAME *ptGame);
static void __fastcall ConnTurnsRelease(CONNREC *ptOnly);
static void __fastcall ConnKeepMessage(CONNREC *ptConn, BYTE bType, MESSAGE *ptMsg);
static void __fastcall ConnRemoveDropped(void);
static void __fastcall SNetUserEventAdd(DWORD dwType, DWORD dwPlayer, const void *pData, DWORD dwBytes);
static BOOL __fastcall ConnSendCopy(CONNREC *ptConn, const MSGHEADER *ptSource, DWORD dwBytes);
static void __fastcall SNetUserEventDispatchAll(void);
static void __fastcall SNetGameClear(void);

typedef BOOL (__stdcall *SNETENUMPROVIDERSPROC)(DWORD dwId, const char *pszName, const char *pszDescription, SNETCAPS *ptCaps);

BOOL __stdcall SNetEnumProviders(SNETCAPS *ptMinCaps, SNETENUMPROVIDERSPROC pfnCallback);
BOOL __stdcall SNetInitializeDevice(DWORD dwDeviceId, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer);
BOOL __stdcall SNetInitializeProvider(DWORD dwProviderId, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer);

static void __fastcall SNetProviderSearch(void);
static BYTE *__fastcall SNetProviderLoadCaps(const char *pszPath);
static BOOL __fastcall SNetProviderCapsMatch(const SNETCAPS *ptCaps, const SNETCAPS *ptMinCaps);
static BOOL __fastcall SNetCopyInit(const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, SNETAPPINFO *ptAppOut, SNETUSERINFO *ptUserOut, SNETUIINFO *ptUiOut, SNETVERINFO *ptVerOut);
static void __fastcall SNetVersionString(const char *pszApp, const SNETVERINFO *ptVer, char *pszBuffer, DWORD dwChars);
static BOOL __fastcall SNetProviderBind(DWORD dwProviderId, SNETAPPINFO *ptApp, SNETUSERINFO *ptUser, SNETUIINFO *ptUi, SNETVERINFO *ptVer, HANDLE hEvent);
static void __stdcall SNetSysAnswerContact(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysDropPlayer(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysSetGameFlags(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysSetOwner(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysSetLadder(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysPing(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysPingReply(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysPlayerInfo(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysJoinRequest(SNETSYSMSG *ptMsg);
static DWORD __fastcall SNetPlayerInfoMake(SNETPLAYERREC *ptRec, CONNREC *ptConn, DWORD dwTurn);
static void __stdcall SNetSysJoinAccepted(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysGameData(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysJoinRefused(SNETSYSMSG *ptMsg);
static void __stdcall SNetSysPlayerLeft(SNETSYSMSG *ptMsg);
static BOOL __fastcall SNetStartThread(HANDLE *phEvent);
static DWORD __stdcall SNetThread(void *pParam);
static DWORD __fastcall ConnMaintain(void);
static void __fastcall SNetReceiveExternal(void);
static void __fastcall SNetReceiveAll(void);
static void __fastcall ConnAcknowledge(CONNREC *ptConn, BYTE bType, WORD wSeq);
static void __fastcall SNetSysDispatchAll(CONNREC *ptConn);
static BOOL __fastcall SNetSysWait(DWORD dwCount, const DWORD *pdwSubtypes, BOOL fAll, DWORD dwTimeout);
static BOOL __stdcall SNetSelectProviderDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);
static PROVIDERINFO *__fastcall SNetProviderFindName(const char *pszName);
static BOOL __fastcall SNetSelectProviderLoadArt(PFNSNETGETART pfnGetArt, DWORD dwId, DWORD dwType, BOOL fPalette, BYTE **ppbBits, SIZE *ptSize);

BOOL __stdcall SNetJoinGame(DWORD dwGameId, const char *pszGameName, const char *pszGamePassword, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId);
BOOL __stdcall SNetPerformUpgrade(DWORD *pdwStatus);
BOOL __stdcall SNetSelectGame(DWORD dwFlags, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, DWORD *pdwPlayerId);
BOOL __stdcall SNetSelectProvider(const SNETCAPS *ptMinCaps, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, DWORD *pdwProviderId);

static inline CONNREC *ConnLocal(void)
{
	if (!s_conn_local.IsEmpty())
		return s_conn_local.Head();
	else
	{
		BYTE abAddr[16];

		SMemZero(abAddr, sizeof(abAddr));
		return ConnAddRec(&s_conn_local, abAddr);
	}
}

static inline CONNREC *ConnFind(DWORD dwId)
{
	int i;
	CONNLIST *ptList;
	CONNREC *ptConn;

	if (dwId == SNET_NOPLAYER)
		return NULL;
	for (i = 1; i >= 0; i--)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		for (ptConn = ptList->Head(); ptConn; ptConn = ptConn->Next())

		{
			if (ptConn->bPlayerId == (BYTE)dwId)
				return ptConn;
		}
	}
	return NULL;
}

static inline CONNREC *ConnFindDropped(DWORD dwId)
{
	int i;
	CONNLIST *ptList;
	CONNREC *ptConn;

	if (dwId == SNET_NOPLAYER)
		return NULL;
	for (i = 1; i >= 0; i--)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		for (ptConn = ptList->Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bDroppedPlayerId == (BYTE)dwId && ptConn->bPlayerId == SNET_NOPLAYER)
				return ptConn;
		}
	}
	return NULL;
}

static inline BOOL ConnAddrEqual(const BYTE *pbAddr1, const BYTE *pbAddr2)
{
	return memcmp(pbAddr1, pbAddr2, 16) == 0;
}

static inline CONNREC *ConnFindAddr(const BYTE *pbAddr)
{
	CONNREC *ptConn;

	for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
	{
		if (ConnAddrEqual(ptConn->abAddr, pbAddr))
			break;
	}
	if (!ptConn)
		ptConn = ConnAddRec(&sgtPeers, pbAddr);
	return ptConn;
}

static inline MESSAGE *SNetMsgListUnlinkHead(MESSAGELIST *ptList)
{
	MESSAGE *ptMsg;

	ptMsg = ptList->Head();
	ptList->UnlinkNode(ptMsg);
	return ptMsg;
}

static __inline void SNetCounterAdd(DWORD dwCounter, DWORD dwValue)
{
	VALIDATEBEGIN;
	VALIDATE(dwCounter < 16);
	VALIDATEENDVOID;
	sgaSNetCounters[dwCounter].dwValue += dwValue;
}

static inline MESSAGE *SNetMsgListFind(MESSAGELIST *ptList, WORD wSeq)
{
	MESSAGE *ptMsg;

	ptMsg = ptList->Head();
	while (ptMsg && ptMsg->ptHeader->wSeq != wSeq)
		ptMsg = ptMsg->Next();
	return ptMsg;
}

BOOL __stdcall SNetCheckDataFile(const char *pszFile, const BYTE *pbData, DWORD dwDataBytes, DWORD *pdwResult)
{
	if (pdwResult)
		*pdwResult = 0;
	VALIDATEBEGIN;
	VALIDATE(pszFile);
	VALIDATE(*pszFile);
	VALIDATE(pbData);
	VALIDATE(pdwResult);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetCheckDataFile(\"%s\",0x%08x,%u,*extendedresult)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgptSNetSpi->pfnCheckDataFile)
		sgptSNetSpi->pfnCheckDataFile(pszFile, pbData, dwDataBytes, pdwResult);
	s_api_critsect.Leave(TRUE);
	return *pdwResult != 0;
}

BOOL __stdcall SNetCreateGame(const char *pszGameName, const char *pszGamePassword, const char *pszGameDescription, DWORD dwGameCategory, void *pGameData, DWORD dwGameDataBytes, DWORD dwMaxPlayers, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId)
{
	return SNetCreateLadderGame(pszGameName, pszGamePassword, pszGameDescription, dwGameCategory, 0, 0, pGameData, dwGameDataBytes, dwMaxPlayers, pszPlayerName, pszPlayerDescription, pdwPlayerId);
}

BOOL __stdcall SNetCreateLadderGame(const char *pszGameName, const char *pszGamePassword, const char *pszGameDescription, DWORD dwGameCategory, DWORD dwGameLadder, DWORD dwGameFlags, void *pGameData, DWORD dwGameDataBytes, DWORD dwMaxPlayers, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId)
{
	char szDefaultName[128];
	char szDefaultDescription[128];
	DWORD dwStatsBytes;
	BYTE abStats[256];
	SNETGAMESTATS &tStats = *(SNETGAMESTATS *)abStats;

	CONNREC *ptConn;
	DWORD dwError;

	if (pdwPlayerId)
		*pdwPlayerId = sgdwSNetBasePlayer - 1;
	VALIDATEBEGIN;
	VALIDATE(pszGameName);
	VALIDATE(*pszGameName);
	VALIDATE(dwMaxPlayers);
	VALIDATE(pdwPlayerId);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	SNETTRACE(SNETTRACELOG, "SNetCreateLadderGame(\"%s\",\"%s\",\"%s\",0x%08x,%u,0x%08x,0x%08x,%u,%u,\"%s\",\"%s\",*playerid)");
	}
	if (!pszGamePassword)
		pszGamePassword = sgszSNetNoPassword;
	if (!pszGameDescription)
		pszGameDescription = sgszSNetNoDescription;
	if (!pszPlayerName)
		pszPlayerName = sgszSNetNoPlayerName;
	if (!pszPlayerDescription)
		pszPlayerDescription = sgszSNetNoPlayerDescription;
	szDefaultName[0] = 0;
	szDefaultDescription[0] = 0;
	if (!*pszPlayerName && sgptSNetSpi->pfnGetDefaultPlayerName)
	{
		sgptSNetSpi->pfnGetDefaultPlayerName(szDefaultName, sizeof(szDefaultName), szDefaultDescription, sizeof(szDefaultDescription));
		pszPlayerName = szDefaultName;
		pszPlayerDescription = szDefaultDescription;
	}
	if (!*pszPlayerName)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}

	if (sgbSNetPlayerId != SNET_NOPLAYER)
		SNetLeaveGame(2);
	ConnFreeAll();
	sgdwSNetMaxPlayers = dwMaxPlayers;
	SStrCopy(s_game_gamename, pszGameName, sizeof(SNETNAME));
	SStrCopy(sgszSNetGameDescription, pszGameDescription, sizeof(SNETNAME));
	SStrCopy(sgszSNetGamePassword, pszGamePassword, sizeof(SNETNAME));
	s_conn_gametick = GetTickCount();
	sgdwSNetGameCategory = dwGameCategory;
	s_game_gamemode = dwGameFlags;
	if (*pszGamePassword)
		s_game_gamemode |= 1;
	if (sgdwSNetMaxPlayers <= 1)
		s_game_gamemode |= 2;
	s_api_ladderinfo = dwGameLadder;
	if (sgpSNetGameData)
#line 3312
		SMemFree(sgpSNetGameData, D2_THIS_FILE, __LINE__, 0);
	sgpSNetGameData = SMemAlloc(dwGameDataBytes, D2_THIS_FILE, __LINE__, 0);
	s_game_initdatabytes = dwGameDataBytes;
	SMemCopy(sgpSNetGameData, pGameData, dwGameDataBytes);

	sgbSNetPlayerId = 0;
	ptConn = ConnLocal();
	if (ptConn)
	{
		ConnSetId(ptConn, sgbSNetPlayerId);
		ptConn->dwFlags = 0;
		ptConn->dwOwnerFlag = 1;
		SStrCopy(ptConn->szName, pszPlayerName, sizeof(ptConn->szName));
		SStrCopy(ptConn->szDescription, pszPlayerDescription, sizeof(ptConn->szDescription));
	}
	*pdwPlayerId = sgbSNetPlayerId + sgdwSNetBasePlayer;
	sgtSNetPlayerTags.m_count = 0;
	SNetPlayerNameSet(sgbSNetPlayerId, pszPlayerName);
	SNetGetGameStats(&tStats, &dwStatsBytes);
	if (!SNetStartAdvertising())
	{
		dwError = SErrGetLastError();
		SNetLeaveGame(1);
		SErrSetLastError(dwError);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_game_gamemode |= 4;
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static CONNREC *__fastcall ConnAddRec(CONNLIST *ptList, const BYTE *pbAddr)
{
	CONNREC *ptConn;

	SNETTRACE(SNETTRACELOG, "  ConnAddRec() addr");
	ptConn = ptList->NewNode(LINK_BEFORE, 0, 0);

	SMemCopy(ptConn->abAddr, pbAddr, sizeof(ptConn->abAddr));
	ptConn->bPlayerId = SNET_NOPLAYER;
	ptConn->bDroppedPlayerId = SNET_NOPLAYER;
	ptConn->dwLastHeardTick = GetTickCount();
	return ptConn;
}

static void __fastcall ConnSetId(CONNREC *ptConn, BYTE bId)
{
	int i;
	CONNLIST *ptList;

	ptConn->bDroppedPlayerId = SNET_NOPLAYER;
	ptConn->bPlayerId = bId;
	for (i = 1; i >= 0; i--)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		STORM_ITERATE(CONNREC, *ptList, ptOther)
		{
			if (ptOther->bDroppedPlayerId == bId)
				ptOther->bDroppedPlayerId = SNET_NOPLAYER;
		}
	}
}

static void __fastcall ConnFreeAll(void)
{
	int i;
	CONNLIST *ptList;
	CONNREC *ptConn;

	for (i = 0; i <= 1; i++)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		while ((ptConn = ptList->Head()) != NULL)
			ConnFree(ptConn);
	}
}

static void __fastcall ConnFree(CONNREC *ptConn)
{
	int i;

	SNETTRACE(SNETTRACELOG, "  ConnFree() addr");
	for (i = 0; i < 4; i++)
	{
		SNetMsgListFree(&ptConn->atSentMessages[i]);
		SNetMsgListFree(&ptConn->atReceivedMessages[i]);
		SNetMsgListFree(&ptConn->atTakenMessages[i]);
	}
	SNetMsgListFree(&ptConn->tTakenTurns);
	if (ptConn == s_conn_local.Head())
		s_conn_local.DeleteElement(ptConn);
	else
		sgtPeers.DeleteElement(ptConn);
}

static void __fastcall SNetMsgListFree(MESSAGELIST *ptList)
{
	MESSAGE *ptMsg;

	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [closing connection]");
	while ((ptMsg = ptList->Head()) != NULL)
	{
		if (ptMsg->fOwnBuffers)
			SNetMsgFreeBuffers(ptMsg->pbAddr, ptMsg->ptHeader);
		else if (sgptSNetSpi)
			sgptSNetSpi->spiFree(ptMsg->pbAddr, ptMsg->ptHeader, ptMsg->dwBytes);
		ptList->DeleteElement(ptMsg);
	}
}

static void __fastcall SNetMsgFreeBuffers(BYTE *pbAddr, MSGHEADER *ptHeader)
{
	delete pbAddr;
	if (ptHeader)
#line 950
		SMemFree(ptHeader, D2_THIS_FILE, __LINE__, 0);
}

static void __fastcall SNetGetGameStats(SNETGAMESTATS *ptStats, DWORD *pdwBytes)
{
	ptStats->dwSize = sizeof(SNETGAMESTATS);
	SNetGetNumPlayers(NULL, NULL, &ptStats->dwActivePlayers);
	ptStats->dwMaxPlayers = sgdwSNetMaxPlayers;
	*pdwBytes = ptStats->dwSize;
}

template <class T> inline DWORD SNetPlayerNamesGrow(TSGrowableArray<T> *ptArray, DWORD dwNew)
{
	DWORD dwCount;

	dwCount = ptArray->Count();
	ptArray->GrowBy(dwNew - ptArray->Count(), TRUE);
	ptArray->m_count = dwNew;
	return dwCount;
}

static inline DWORD SNetPlayerNamesSetCount(DWORD dwNew)
{
	DWORD dwCount;

	for (dwCount = SNetPlayerNamesGrow(&sgtSNetPlayerTags, dwNew); dwCount < dwNew; dwCount++)
		sgtSNetPlayerTags[dwCount].szName[0] = 0;
	return sgtSNetPlayerTags.Count();
}

static void __fastcall SNetPlayerNameSet(DWORD dwId, const char *pszName)
{
	VALIDATEBEGIN;
	VALIDATE(dwId < 256);
	VALIDATEENDVOID;
	if (dwId + 1 > sgtSNetPlayerTags.Count())
		SNetPlayerNamesSetCount(dwId + 1);
	SStrCopy(sgtSNetPlayerTags[dwId].szName, pszName, sizeof(_PLAYERNAME));
}

static BOOL __fastcall SNetStartAdvertising(void)
{
	DWORD dwStatsBytes;
	BYTE abStats[256];
	SNETTRACE(SNETTRACELOG, "  spiStartAdvertisingGame(\"%s\",\"%s\",\"%s\",%u,%u,0x%08x,0x%08x,%u,0x%08x,%u)");
	SNETGAMESTATS &tStats = *(SNETGAMESTATS *)abStats;

	DWORD dwSeconds;

	SNetGetGameStats(&tStats, &dwStatsBytes);
	dwSeconds = (GetTickCount() - s_conn_gametick) / 1000;
	return sgptSNetSpi->spiStartAdvertisingGame(s_game_gamename, sgszSNetGamePassword, sgszSNetGameDescription, s_game_gamemode, dwSeconds, sgdwSNetGameCategory, sgdwSNetInit1, s_api_ladderinfo, &tStats, dwStatsBytes);
}

BOOL __cdecl SNetDestroy(void)
{
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetDestroy()");
	if (sgbSNetPlayerId != SNET_NOPLAYER)
		SNetLeaveGame(3);
	s_api_critsect.Leave(TRUE);
	SNetStopThread();
	s_api_critsect.Enter(TRUE);
	SNetUserEventFreeAll();
	SEvtUnregisterType(SNET_KEY, 1);
	SEvtUnregisterType(SNET_KEY, 2);
	ConnFreeAll();
	sgtSNetPlayerTags.m_count = 0;
	SNetProviderUnload(TRUE);
	SNetCloseEvent();
	sgdwSNetInit2 = 0;
	s_spi_programid = 0;
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static void __fastcall SNetProviderUnload(BOOL fProviders)
{
	PROVIDERINFO *ptInfo;

	SNETTRACE(SNETTRACELOG, "  spiDestroy()");
	if (sghSNetProvider)
	{
		if (sgptSNetSpi)
			sgptSNetSpi->spiDestroy();
		if (sghSNetProvider)
		{
			FreeLibrary(sghSNetProvider);
			sghSNetProvider = NULL;
		}
	}
	if (sgptSNetSpi)
	{
		delete sgptSNetSpi;
		sgptSNetSpi = NULL;
	}
	if (sgpbSNetSendBuffer)
	{
		VirtualUnlock(sgpbSNetSendBuffer, 8192);
		VirtualFree(sgpbSNetSendBuffer, 0, MEM_RELEASE);
		sgpbSNetSendBuffer = NULL;
	}
	if (fProviders)
	{
		while ((ptInfo = s_spi_available.Head()) != NULL)
			s_spi_available.DeleteElement(ptInfo);
		sgdwSNetProviderCount = 0;
	}
}

static void __fastcall SNetUserEventFreeAll(void)
{
	USEREVENT *ptEvent;

	while ((ptEvent = sgtSNetNotifications.Head()) != NULL)
	{
		if (ptEvent->pData)
#line 1827
			SMemFree(ptEvent->pData, D2_THIS_FILE, __LINE__, 0);
		sgtSNetNotifications.DeleteElement(ptEvent);
	}
}

static void __fastcall SNetCloseEvent(void)
{
	if (sghSNetEvent)
	{
		CloseHandle(sghSNetEvent);
		sghSNetEvent = NULL;
	}
}

static void __fastcall SNetStopThread(void)
{
	if (sghSNetThread)
	{
		sgfSNetThreadStop = TRUE;
		SetEvent(sghSNetEvent);
		WaitForSingleObject(sghSNetThread, INFINITE);
		sgfSNetThreadStop = FALSE;
		CloseHandle(sghSNetThread);
		sghSNetThread = NULL;
	}
}

BOOL __stdcall SNetDisconnectAll(DWORD dwFlags)
{

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetDisconnectAll(0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	STORM_ITERATE(CONNREC, sgtPeers, ptConn)
	{
		ptConn->dwDropFlags = dwFlags;
		ptConn->dwFlags |= 8;
		ptConn->wDropTurn = ptConn->awReceiveSeqs[2];
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetDropPlayer(DWORD dwPlayer, DWORD dwFlags)
{
	int i;
	CONNLIST *ptList;
	CONNREC *ptConn;
	CONNREC *ptOther;
	BOOL fFound;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetDropPlayer(%u,0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (dwPlayer == SNET_NOPLAYER || dwPlayer == sgbSNetPlayerId)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	fFound = FALSE;
	for (i = 1; i >= 0; i--)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		for (ptConn = ptList->Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId == (BYTE)dwPlayer)
			{
				fFound = TRUE;
				break;
			}
		}
		if (fFound)
			break;
	}
	if (!fFound)
	{
		SErrSetLastError(SNET_ERR_NOPLAYER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!ptConn)
	{
		SErrSetLastError(SNET_ERR_NOPLAYER);
		SErrGetLastError();
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptConn->dwFlags |= 8;
	ptConn->wDropTurn = ptConn->awReceiveSeqs[2];
	ptConn->dwDropFlags = dwFlags;
	for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
	{
		if (ptOther != ptConn && ptOther->bPlayerId != SNET_NOPLAYER)
		{
			DWORD adwDrop[3] = { dwPlayer, ptConn->awReceiveSeqs[2], dwFlags };
			SNetMsgSend(ptOther, 0, 12, adwDrop, sizeof(adwDrop));
		}
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static MESSAGE *__fastcall SNetMsgSend(CONNREC *ptConn, BYTE bType, BYTE bSubtype, const void *pData, DWORD dwBytes)
{
	CONNREC *ptLocal;
	BYTE *pbAddr;
	MSGHEADER *ptHeader;
	MSGHEADER *ptBuffer;
	MESSAGE *ptMsg;
	DWORD dwSize;

	ptLocal = ConnLocal();
	if (!ptLocal)
		return NULL;

	pbAddr = NULL;
	ptBuffer = NULL;
	dwSize = dwBytes + sizeof(MSGHEADER);
	SNetMsgAllocBuffers(&pbAddr, &ptBuffer, dwSize);
	SMemCopy(pbAddr, ptConn->abAddr, sizeof(ptConn->abAddr));
	ptHeader = ptBuffer;
	ptHeader->wBytes = (WORD)dwSize;
	ptHeader->wAckSeq = ptConn->awAckSeqs[bType];
	ptHeader->bType = bType;
	ptHeader->bSubtype = bSubtype;
	ptHeader->bPlayerId = ptLocal->bPlayerId;
	ptHeader->bFlags = 0;
	if (!bType && bSubtype == 1)
		ptHeader->wSeq = 0;
	else
		ptHeader->wSeq = ptConn->awSendSeqs[bType]++;
	if (pData && dwBytes)
		SMemCopy(ptBuffer + 1, pData, dwBytes);
	ptHeader->wChecksum = SNetMsgChecksum(ptHeader);

	ptMsg = NULL;
	if (ptConn == ptLocal)
		ptMsg = ptConn->atReceivedMessages[bType].NewNode(LINK_BEFORE, 0, 0);
	else if (bType != 3)
		ptMsg = ptConn->atSentMessages[bType].NewNode(LINK_BEFORE, 0, 0);
	if (ptMsg)
	{
		ptMsg->pbAddr = pbAddr;
		ptMsg->ptHeader = ptBuffer;
		ptMsg->dwBytes = dwSize;
		ptMsg->fOwnBuffers = TRUE;
		ptMsg->dwCreatedTick = GetTickCount();
	}
	if (ptConn != ptLocal)
	{
		ConnSendHeader(ptConn, ptHeader);
		SNetCounterAdd(8, dwBytes);
	}
	if (ptMsg)
		ptMsg->dwResendTick = sgdwSNetSendClock;
	else
		SNetMsgFreeBuffers(pbAddr, ptBuffer);
	return ptMsg;
}

static void __fastcall SNetMsgAllocBuffers(BYTE **ppbAddr, MSGHEADER **pptHeader, DWORD dwBytes)
{
#line 923
	*ppbAddr = (BYTE *)SMemAlloc(16, D2_THIS_FILE, __LINE__, 0);
	dwBytes += 4 - (dwBytes & 3);
	if (dwBytes < 4)
		dwBytes = 4;
#line 925
	*pptHeader = (MSGHEADER *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
}

static WORD __fastcall SNetMsgChecksum(MSGHEADER *ptHeader)
{
	DWORD dwSum;
	DWORD dwHigh;
	BYTE bCheck1;
	BYTE bCheck2;

	dwSum = SNetMsgFletcher((const BYTE *)&ptHeader->wBytes, (DWORD)ptHeader->wBytes - 2);
	dwHigh = dwSum >> 8;
	bCheck1 = (BYTE)(255 - (int)((dwSum & 255) + dwHigh) % 255);
	bCheck2 = (BYTE)(255 - (int)(bCheck1 + dwHigh) % 255);
	return (WORD)((bCheck1 << 8) | bCheck2);
}

static WORD __fastcall SNetMsgFletcher(const BYTE *pbData, DWORD dwBytes)
{
	DWORD dwSum1;
	DWORD dwSum2;
	const BYTE *pb;

	dwSum1 = 0;
	dwSum2 = 0;
	pb = pbData + dwBytes - 1;
	while (dwBytes--)
	{
		dwSum1 += *pb--;
		if (dwSum1 >= 255)
			dwSum1 -= 255;
		dwSum2 += dwSum1;
	}
	return (WORD)(((BYTE)dwSum1 << 8) | (BYTE)(dwSum2 % 255));
}

static void __fastcall ConnSendHeader(CONNREC *ptConn, MSGHEADER *ptHeader)
{
	BYTE *apbAddr[1];

	apbAddr[0] = ptConn->abAddr;
	SNetSpiSend(1, apbAddr, ptHeader, ptHeader->wBytes);
	ptConn->awAckSentSeqs[ptHeader->bType] = ptHeader->wAckSeq;
	ptConn->adwAckDueTicks[ptHeader->bType] = 0;
}

static BOOL __fastcall SNetSpiSend(DWORD dwCount, BYTE **ppbAddrs, void *pData, DWORD dwBytes)
{
	DWORD dwNow;
	DWORD i;
	DWORD dwAddrSize;
	void *pSend;

	if (!sgptSNetSpi)
		return FALSE;
	dwNow = GetTickCount();
	if (dwNow - sgdwSNetSendClock < 2147483647)
		sgdwSNetSendClock = dwNow;
	sgdwSNetSendClock += (dwBytes + 64) * dwCount * 1000 / sgptSNetProvider->dwCapsBytesPerSec;
	if (sgpbSNetSendBuffer)
	{
		if (dwCount > 16 || dwBytes > 7936)
			return FALSE;
		dwAddrSize = 16;
		for (i = 0; i < dwCount; i++)
			((BYTE **)sgpbSNetSendBuffer)[i] = sgpbSNetSendBuffer + 64 + i * dwAddrSize;
		for (i = 0; i < dwCount; i++)
			SMemCopy(sgpbSNetSendBuffer + 64 + i * dwAddrSize, ppbAddrs[i], dwAddrSize);
		SMemCopy(sgpbSNetSendBuffer + 320, pData, dwBytes);
		pSend = sgpbSNetSendBuffer + 320;
	}
	else
		pSend = pData;
	sgaSNetCounters[10].dwValue += dwBytes;
	return sgptSNetSpi->pfnSend(dwCount, ppbAddrs, pSend, dwBytes);
}

BOOL __stdcall SNetEnumDevices(SNETENUMDEVICESPROC pfnCallback)
{
	SNETDEVICE *ptList;
	SNETDEVICE *ptDevice;
	SNETDEVICE *ptCopy;
	SNETDEVICE *ptDest;
	DWORD dwCount;

	VALIDATEBEGIN;
	VALIDATE(pfnCallback);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetEnumDevices(0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  spiLockDeviceList(*devicelist)");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptCopy = NULL;
	dwCount = 0;
	if (!sgptSNetSpi->spiLockDeviceList(&ptList))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	for (ptDevice = ptList; ptDevice; ptDevice = ptDevice->ptNext)
		dwCount++;
	if (dwCount)
	{
#line 3530
		ptCopy = (SNETDEVICE *)SMemAlloc(dwCount * sizeof(SNETDEVICE), D2_THIS_FILE, __LINE__, 0);
		ptDevice = ptList;
		ptDest = ptCopy;
		while (ptDevice)
		{
			SMemCopy(ptDest, ptDevice, sizeof(SNETDEVICE));
			ptDest->ptNext = ptDest + 1;
			ptDest = ptDest->ptNext;
			ptDevice = ptDevice->ptNext;
		}
	}
	SNETTRACE(SNETTRACELOG, "  spiUnlockDeviceList(0x%08x)");
	sgptSNetSpi->spiUnlockDeviceList(ptList);
	s_api_critsect.Leave(TRUE);
	if (!dwCount || !ptCopy)
		return TRUE;
	ptDevice = ptCopy;
	while (dwCount--)
	{
		SNETTRACE(SNETTRACELOG, "  callback(0x%08x,\"%s\",\"%s\")");
		if (pfnCallback(ptDevice->dwId, ptDevice->szName, ptDevice->szDescription))
			ptDevice = ptDevice->ptNext;
		else
			dwCount = 0;
	}
#line 3574
	SMemFree(ptCopy, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

BOOL __stdcall SNetEnumGames(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETENUMGAMESPROC pfnCallback, DWORD *pdwHintNextCall)
{
	SNETGAME *ptCopy;
	SNETGAME *ptGame;
	DWORD dwCount;

	VALIDATEBEGIN;
	VALIDATE(pfnCallback);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetEnumGames(0x%08x,0x%08x,0x%08x,*hintnextcall)");
	if (pdwHintNextCall)
		*pdwHintNextCall = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptCopy = NULL;
	dwCount = 0;
	if (!SNetGameListCopy(dwCategoryBits, dwCategoryMask, &ptCopy, &dwCount, pdwHintNextCall))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  callback(0x%08x,\"%s\",\"%s\")");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_api_critsect.Leave(TRUE);
	ptGame = ptCopy;
	while (dwCount--)
	{
		if (pfnCallback(ptGame->dwId, ptGame->szName, ptGame->szDescription))
			ptGame = ptGame->ptNext;
		else
			dwCount = 0;
	}
	if (ptCopy)
#line 3632
		SMemFree(ptCopy, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

static BOOL __fastcall SNetGameListCopy(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETGAME **pptCopy, DWORD *pdwCount, DWORD *pdwHintNextCall)
{
	SNETGAME *ptList;
	SNETGAME *ptGame;
	SNETGAME *ptPrev;
	BYTE *pbDest;

	SNETTRACE(SNETTRACELOG, "  spiLockGameList(0x%08x,0x%08x,*gamelist)");
	*pdwCount = 0;
	if (!sgptSNetSpi->spiLockGameList(dwCategoryBits, dwCategoryMask, &ptList))
		return FALSE;
	*pdwCount = 0;
	for (ptGame = ptList; ptGame; ptGame = ptGame->ptNext)
		if (!((BYTE)ptGame->dwFlags & 11))
			(*pdwCount)++;
	if (*pdwCount)
	{
#line 1585
		ptGame = (SNETGAME *)SMemAlloc(*pdwCount * (sizeof(SNETGAME) + 256), D2_THIS_FILE, __LINE__, 0);
		ptPrev = NULL;
		*pptCopy = ptGame;
		pbDest = (BYTE *)ptGame;
		for (ptGame = ptList; ptGame; ptGame = ptGame->ptNext)
		{
			if ((BYTE)ptGame->dwFlags & 11)
				continue;
			if (ptPrev)
				ptPrev->ptNext = (SNETGAME *)pbDest;
			ptPrev = (SNETGAME *)pbDest;
			SMemCopy(pbDest, ptGame, sizeof(SNETGAME));
			pbDest += sizeof(SNETGAME);
			if (ptGame->pdwData)
			{
				SMemCopy(pbDest, ptGame->pdwData, ptGame->dwDataBytes);
				ptPrev->pdwData = (DWORD *)pbDest;
				pbDest += ptGame->dwDataBytes;
			}
		}
	}
	SNETTRACE(SNETTRACELOG, "  spiUnlockGameList(0x%08x,*hintnextcall)");
	sgptSNetSpi->spiUnlockGameList(ptList, pdwHintNextCall);
	return TRUE;
}

BOOL __stdcall SNetEnumGamesEx(DWORD dwCategoryBits, DWORD dwCategoryMask, SNETENUMGAMESEXPROC pfnCallback, DWORD *pdwHintNextCall)
{
	SNETGAME *ptCopy;
	SNETGAME *ptGame;
	DWORD dwCount;
	SNETGAMEINFO tInfo;

	VALIDATEBEGIN;
	VALIDATE(pfnCallback);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetEnumGamesEx(0x%08x,0x%08x,0x%08x,*hintnextcall)");
	if (pdwHintNextCall)
		*pdwHintNextCall = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptCopy = NULL;
	dwCount = 0;
	if (!SNetGameListCopy(dwCategoryBits, dwCategoryMask, &ptCopy, &dwCount, pdwHintNextCall))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  callback(0x%08x)");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_api_critsect.Leave(TRUE);
	ptGame = ptCopy;
	while (dwCount--)
	{
		SNetGameInfoFill(&tInfo, ptGame);
		if (pfnCallback(&tInfo))
			ptGame = ptGame->ptNext;
		else
			dwCount = 0;
	}
	if (ptCopy)
#line 3692
		SMemFree(ptCopy, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

static void __fastcall SNetGameInfoFill(SNETGAMEINFO *ptInfo, SNETGAME *ptGame)
{
	DWORD *pdwData;

	SMemZero(ptInfo, sizeof(SNETGAMEINFO));
	ptInfo->field_00 = 4;
	ptInfo->dwId = ptGame->dwId;
	ptInfo->pszName = ptGame->szName;
	ptInfo->pszDescription = ptGame->szDescription;
	ptInfo->dwCategory = ptGame->dwCategory;
	pdwData = ptGame->pdwData;
	if (pdwData)
	{
		ptInfo->field_14 = pdwData[1];
		ptInfo->field_18 = pdwData[2];
	}
}

BOOL __stdcall SNetEnumProviders(SNETCAPS *ptMinCaps, SNETENUMPROVIDERSPROC pfnCallback)
{
	PROVIDERINFO *ptInfo;

	VALIDATEBEGIN;
	VALIDATE(pfnCallback);
	if (!(__nValid & ((!ptMinCaps || ptMinCaps->dwSize == sizeof(SNETCAPS)) ? -1 : 0))) { SErrSetLastError(ERROR_INVALID_PARAMETER); return 0; } }
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetEnumProviders(mincaps,0x%08x)");
	SNETTRACE(SNETTRACELOG, "  callback(0x%08x,\"%s\",\"%s\",caps)");
	SNetProviderSearch();
	for (ptInfo = s_spi_available.Head(); ptInfo; )
	{
		if (ptInfo->dwId && ptInfo->szName && ptInfo->szName[0] && SNetProviderCapsMatch((SNETCAPS *)&ptInfo->dwCapsSize, ptMinCaps) && !pfnCallback(ptInfo->dwId, ptInfo->szName, ptInfo->szDescription, (SNETCAPS *)&ptInfo->dwCapsSize))
			ptInfo = NULL;
		if (!sgdwSNetProviderCount || !s_spi_available.Head() || !ptInfo)
			break;
		ptInfo = ptInfo->Next();
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static const DWORD sgadwSNetProviderOrder[6] =
{
	1112425812, 1230002254, 1230002263, 1297040461, 1396916812, 1297302608
};

static __inline BYTE *SNetProviderRecordRead(BYTE *pbRecord, DWORD *pdwId, const char **ppszName, const char **ppszDescription, SNETCAPS **pptCaps)
{
	DWORD dwRecordBytes;
	const char *pszFirst;
	const char *pszField;

	VALIDATEBEGIN;
	VALIDATE(pbRecord);
	VALIDATEEND;
	dwRecordBytes = *(DWORD *)pbRecord;
	pszFirst = (const char *)pbRecord + sizeof(DWORD);
	pszField = pszFirst;
	*pdwId = *(DWORD *)pszField;
	pszField += sizeof(DWORD);
	*ppszName = pszField;
	pszField += SStrLen(pszField) + 1;
	*ppszDescription = pszField;
	pszField += SStrLen(pszField) + 1;
	*pptCaps = (SNETCAPS *)pszField;
	pszField += ((SNETCAPS *)pszField)->dwSize;
	if ((DWORD)(pszField - pszFirst) != dwRecordBytes)
		return NULL;
	return (BYTE *)pszField;
}

static void __fastcall SNetProviderSearch(void)
{
	char szDir[MAX_PATH];
	char szPath[MAX_PATH];
	char szPattern[MAX_PATH];
	WIN32_FIND_DATAA tFind;
	HANDLE hFind;
	char *pszEnd;
	BYTE *pbCaps;
	HMODULE hLib;
	PFNSNPQUERY pfnQuery;
	DWORD dwIndex;
	BYTE *pbRecord;
	DWORD dwId;
	const char *pszName;
	const char *pszDescription;
	SNETCAPS *ptCaps;
	PROVIDERINFO *ptInfo;
	PROVIDERINFO *ptPos;
	DWORD dwPosId;
	int nPos;
	int nNewPos;
	int nCompare;
	int i;

	if (sgdwSNetProviderCount)
		return;
	sgdwSNetProviderCount = 1;
	szDir[0] = 0;
	GetModuleFileNameA(StormGetInstance(), szDir, MAX_PATH);
	pszEnd = szDir;
	while (SStrChr(pszEnd, '\\'))
		pszEnd = SStrChr(pszEnd, '\\') + 1;
	*pszEnd = 0;
	szPattern[0] = 0;
	wsprintfA(szPattern, "%s*.snp", szDir);
	hFind = FindFirstFileA(szPattern, &tFind);
	if (hFind == INVALID_HANDLE_VALUE)
		return;
	do
	{
		wsprintfA(szPath, "%s%s", szDir, tFind.cFileName);
		pbCaps = SNetProviderLoadCaps(szPath);
		if (!pbCaps)
			continue;
		hLib = LoadLibraryA(szPath);
		if (!hLib)
		{
#line 557
			SMemFree(pbCaps, D2_THIS_FILE, __LINE__, 0);
			continue;
		}
		pfnQuery = (PFNSNPQUERY)GetProcAddress(hLib, "SnpQuery");
		if (!pfnQuery)
		{
#line 565
			SMemFree(pbCaps, D2_THIS_FILE, __LINE__, 0);
			FreeLibrary(hLib);
			continue;
		}

		pbRecord = pbCaps;
		dwIndex = 0;
		for (;;)
		{
			{
				DWORD dwQueryId;
				char *pszQueryName;
				char *pszQueryDescription;
				SNETCAPS *ptQueryCaps;

				dwQueryId = 0;
				pszQueryName = NULL;
				pszQueryDescription = NULL;
				ptQueryCaps = NULL;
				if (!pfnQuery(dwIndex, &dwQueryId, &pszQueryName, &pszQueryDescription, &ptQueryCaps))
					break;
				if (!(ptQueryCaps && ptQueryCaps->dwSize >= sizeof(SNETCAPS)))
					break;
				if (ptQueryCaps->dwFlags & 268435456)
					break;
			}

			ptCaps = NULL;
			pbRecord = SNetProviderRecordRead(pbRecord, &dwId, &pszName, &pszDescription, &ptCaps);
			if (!pbRecord)
				break;
			if (!ptCaps || ptCaps->dwSize < sizeof(SNETCAPS))
				break;

			ptInfo = s_spi_available.NewNode(0, 0, 0);
			SStrCopy(ptInfo->szFileName, szPath, sizeof(ptInfo->szFileName));
			ptInfo->dwIndex = dwIndex;
			ptInfo->dwId = dwId;
			if (pszName)
				SStrCopy(ptInfo->szName, pszName, sizeof(ptInfo->szName));
			if (pszDescription)
				SStrCopy(ptInfo->szDescription, pszDescription, sizeof(ptInfo->szDescription));
			SMemCopy(&ptInfo->dwCapsSize, ptCaps, sizeof(SNETCAPS));
			ptInfo->field_21C -= 16;

			for (ptPos = s_spi_available.Head(); ptPos; )
			{
				dwPosId = ptPos->dwId;
				nPos = 2147483647;
				nNewPos = 2147483647;
				for (i = 0; i < 6; i++)
				{
					if (dwPosId == sgadwSNetProviderOrder[i])
						nPos = i;
					if (ptInfo->dwId == sgadwSNetProviderOrder[i])
						nNewPos = i;
				}
				if (nPos == 2147483647 && nNewPos == nPos)
					nCompare = _stricmp(ptPos->szName, ptInfo->szName);
				else
					nCompare = nNewPos - nPos;
				if (nCompare > 0)
					break;
				ptPos = ptPos->Next();
			}

			s_spi_available.LinkNode(ptInfo, LINK_BEFORE, ptPos);
			dwIndex++;
		}
		FreeLibrary(hLib);
#line 641
		SMemFree(pbCaps, D2_THIS_FILE, __LINE__, 0);
	} while (FindNextFileA(hFind, &tFind));
	FindClose(hFind);
}

static BYTE *__fastcall SNetProviderLoadCaps(const char *pszPath)
{
	HANDLE hArchive;
	HANDLE hFile;
	DWORD dwResult;
	DWORD dwBytes;
	BYTE *pbData;

	hArchive = NULL;
	pbData = NULL;
	hFile = NULL;
	if (SFileOpenArchive(pszPath, 0, 0, &hArchive))
	{
		SFileAuthenticateArchive(hArchive, &dwResult);
		if ((!dwResult || dwResult >= 5) && SFileOpenFileEx(hArchive, "caps.dat", 0, &hFile))
		{
			dwBytes = SFileGetFileSize(hFile, NULL);
#line 767
			pbData = (BYTE *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
			SFileReadFile(hFile, pbData, dwBytes, &dwResult, NULL);
		}
	}
	if (hFile)
		SFileCloseFile(hFile);
	if (hArchive)
		SFileCloseArchive(hArchive);
	return pbData;
}

static BOOL __fastcall SNetProviderCapsMatch(const SNETCAPS *ptCaps, const SNETCAPS *ptMinCaps)
{
	if (!ptCaps || !ptMinCaps)
		return TRUE;
	return (ptCaps->dwFlags & ptMinCaps->dwFlags) == ptMinCaps->dwFlags
		&& ptMinCaps->field_08 <= ptCaps->field_08
		&& ptMinCaps->field_0C <= ptCaps->field_0C
		&& ptMinCaps->dwMaxPlayers <= ptCaps->dwMaxPlayers
		&& ptMinCaps->dwBytesPerSec <= ptCaps->dwBytesPerSec
		&& (!ptMinCaps->dwLatency || ptMinCaps->dwLatency >= ptCaps->dwLatency);
}

BOOL __stdcall SNetGetGameInfo(DWORD dwType, void *pBuffer, DWORD dwBufferBytes, DWORD *pdwBytesWritten)
{
	BOOL fString;
	const void *pSource;
	DWORD dwBytes;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetGameInfo(%u,0x%08x,%u,*byteswritten)");
	if (pBuffer && dwBufferBytes)
		SMemZero(pBuffer, dwBufferBytes);
	if (pdwBytesWritten)
		*pdwBytesWritten = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	fString = FALSE;
	switch (dwType)
	{
	case 1:
		pSource = s_game_gamename;
		dwBytes = SStrLen(s_game_gamename) + 1;
		fString = TRUE;
		break;
	case 2:
		pSource = sgszSNetGamePassword;
		dwBytes = SStrLen(sgszSNetGamePassword) + 1;
		fString = TRUE;
		break;
	case 3:
		pSource = sgszSNetGameDescription;
		dwBytes = SStrLen(sgszSNetGameDescription) + 1;
		fString = TRUE;
		break;
	case 4:
		pSource = &s_game_gamemode;
		dwBytes = sizeof(DWORD);
		break;
	case 5:
		pSource = sgpSNetGameData;
		dwBytes = s_game_initdatabytes;
		break;
	case 6:
		pSource = &sgdwSNetMaxPlayers;
		dwBytes = sizeof(DWORD);
		break;
	default:
		pSource = NULL;
		break;
	}
	if (!pSource)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (pBuffer && dwBufferBytes)
	{
		SMemCopy(pBuffer, pSource, dwBufferBytes < dwBytes ? dwBufferBytes : dwBytes);
		if (pdwBytesWritten)
			*pdwBytesWritten = dwBufferBytes < dwBytes ? dwBufferBytes : dwBytes;
		if (fString)
			((BYTE *)pBuffer)[dwBufferBytes - 1] = 0;
	}
	else if (pdwBytesWritten)
		*pdwBytesWritten = dwBytes;
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

BOOL __stdcall SNetGetNetworkLatency(DWORD dwType, DWORD *pdwResult)
{
	CONNREC *ptConn;
	DWORD dwLatency;

	VALIDATEBEGIN;
	VALIDATE(pdwResult);
	VALIDATE(dwType >= 1);
	VALIDATE(dwType <= 4);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetNetworkLatency(%u,*result)");
	*pdwResult = 0;
	if (!sgptSNetSpi || !sgptSNetProvider)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	switch (dwType)
	{
	case 1:
		*pdwResult = sgptSNetProvider->dwCapsLatency;
		break;
	case 2:
	case 4:
		for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId == SNET_NOPLAYER)
				continue;
			dwLatency = 0;
			if (dwType == 2)
				dwLatency = ptConn->dwMaxLatency;
			if (dwLatency < ptConn->dwLatency)
				dwLatency = ptConn->dwLatency;
			if (dwLatency > *pdwResult)
				*pdwResult = dwLatency;
		}
		break;
	default:
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetGetNumPlayers(DWORD *pdwFirstPlayer, DWORD *pdwLastPlayer, DWORD *pdwActivePlayers)
{
	CONNREC *ptConn;
	DWORD dwId;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetNumPlayers(*firstplayerid,*lastplayerid,*activeplayers)");
	if (pdwFirstPlayer)
		*pdwFirstPlayer = sgdwSNetBasePlayer - 1;
	if (pdwLastPlayer)
		*pdwLastPlayer = sgdwSNetBasePlayer - 1;
	if (pdwActivePlayers)
		*pdwActivePlayers = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  firstplayerid=%u");
		SNETTRACE(SNETTRACELOG, "  lastplayerid=%u");
		SNETTRACE(SNETTRACELOG, "  activeplayers=%u");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (pdwFirstPlayer)
		*pdwFirstPlayer = sgbSNetPlayerId + sgdwSNetBasePlayer;
	if (pdwLastPlayer)
		*pdwLastPlayer = sgbSNetPlayerId + sgdwSNetBasePlayer;
	if (pdwActivePlayers)
		*pdwActivePlayers = 1;
	for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
	{
		if (ptConn->bPlayerId == SNET_NOPLAYER)
			continue;
		if (pdwFirstPlayer)
		{
			dwId = ptConn->bPlayerId + sgdwSNetBasePlayer;
			*pdwFirstPlayer = dwId < *pdwFirstPlayer ? dwId : *pdwFirstPlayer;
		}
		if (pdwLastPlayer)
		{
			dwId = ptConn->bPlayerId + sgdwSNetBasePlayer;
			*pdwLastPlayer = dwId > *pdwLastPlayer ? dwId : *pdwLastPlayer;
		}
		if (pdwActivePlayers)
			(*pdwActivePlayers)++;
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

BOOL __stdcall SNetGetOwnerTurnsWaiting(DWORD *pdwTurns)
{
	CONNREC *ptLocal;
	CONNREC *ptOwner;
	MESSAGE *ptMsg;

	VALIDATEBEGIN;
	VALIDATE(pdwTurns);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetOwnerTurnsWaiting(*turns)");
	*pdwTurns = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
		{
			SErrSetLastError(SNET_ERR_NOGAME);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	ConnRemoveDropped();
	ptLocal = ConnLocal();
	if (!ptLocal)
		{
			SErrSetLastError(SNET_ERR_NOGAME);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	ptOwner = ptLocal;
	if (!ptLocal->dwOwnerFlag)
	{
		for (ptOwner = sgtPeers.Head(); ptOwner; ptOwner = ptOwner->Next())
		{
			if (ptOwner->dwOwnerFlag)
				break;
		}
	}
	if (!ptOwner || !ptOwner->dwOwnerFlag)
		{
			SErrSetLastError(SNET_ERR_NOGAME);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	ConnTurnsRelease(ptOwner);
	for (ptMsg = ptOwner->atReceivedMessages[2].Head(); ptMsg; ptMsg = ptMsg->Next())
		(*pdwTurns)++;
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

static void __fastcall ConnTurnsRelease(CONNREC *ptOnly)
{
	CONNREC *ptLocal;
	CONNREC *ptConn;
	MESSAGE *ptMsg;
	WORD wTurn;
	WORD wOldest;
	int i;

	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [all acks above turn sequence (%u>%u)]");
	ptLocal = ConnLocal();
	if (!ptLocal)
		return;
	wTurn = ptLocal->awReceiveSeqs[2];
	wOldest = wTurn;
	for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
	{
		if ((WORD)(wOldest - ptConn->wTurnAckSeq) < 32767)
			wOldest = ptConn->wTurnAckSeq;
	}
	for (i = 0; i <= 1; i++)
	{
		ptConn = i ? ptLocal : sgtPeers.Head();
		while (ptConn)
		{
			if (!ptOnly || ptConn == ptOnly)
			{
				while (1)
				{
					if (!ptConn->atReceivedMessages[2].Head())
						break;
					if (!(WORD)(wTurn - ptConn->atReceivedMessages[2].Head()->ptHeader->wSeq) || (WORD)(wTurn - ptConn->atReceivedMessages[2].Head()->ptHeader->wSeq) > 32767)
						break;
					ptMsg = ptConn->atReceivedMessages[2].Head();
					ptConn->atReceivedMessages[2].UnlinkNode(ptMsg);
					ConnKeepMessage(ptConn, 2, ptMsg);
				}
				while (1)
				{
					if (ptConn->tTakenTurns.IsEmpty())
						break;
					if (!(WORD)(wOldest - ptConn->tTakenTurns.Head()->ptHeader->wSeq) || (WORD)(wOldest - ptConn->tTakenTurns.Head()->ptHeader->wSeq) > 32767)
						break;
					ptMsg
						= ptConn->tTakenTurns.Head();
					if (i)
						SNetMsgFreeBuffers(ptMsg->pbAddr, ptMsg->ptHeader);
					else
						sgptSNetSpi->spiFree(ptMsg->pbAddr, ptMsg->ptHeader, ptMsg->dwBytes);
					ptConn->tTakenTurns.DeleteElement(ptMsg);
				}
			}
			ptConn = ptConn->Next();
		}
	}
}

static void __fastcall ConnKeepMessage(CONNREC *ptConn, BYTE bType, MESSAGE *ptMsg)
{
	MESSAGE *ptOld;

	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [processed]");
	if (bType == 2)
	{
		ptConn->tTakenTurns.LinkNode(ptMsg, LINK_BEFORE, NULL);
		return;
	}
	if (ptConn->atTakenMessages[bType].Head())
	{
		ptOld = ptConn->atTakenMessages[bType].Head();
		if (ptOld->fOwnBuffers)
			SNetMsgFreeBuffers(ptOld->pbAddr, ptOld->ptHeader);
		else
			sgptSNetSpi->spiFree(ptOld->pbAddr, ptOld->ptHeader, ptOld->dwBytes);
		ptConn->atTakenMessages[bType].DeleteElement(ptOld);
	}
	ptConn->atTakenMessages[bType].LinkNode(ptMsg, LINK_BEFORE, NULL);
}

static void __fastcall ConnRemoveDropped(void)
{
	CONNREC *ptConn;
	CONNREC *ptLocal;
	CONNREC *ptOther;
	DWORD dwLowest;

	SNETTRACE(SNETTRACELOG, "  taking ownership");
	ptConn = sgtPeers.Head();
	ptLocal = ConnLocal();
	if (!ptLocal || !ptConn)
		return;
	do
	{
		if ((ptConn->dwFlags & 8) && ptConn->bPlayerId != SNET_NOPLAYER && (WORD)(ptConn->awReceiveSeqs[2] - ptConn->wDropTurn) <= 32767)
		{
			SNetUserEventAdd(3, ptConn->bPlayerId, &ptConn->dwDropFlags, sizeof(ptConn->dwDropFlags));
			ptConn->dwFlags = 0;
			ptConn->bDroppedPlayerId = ptConn->bPlayerId;
			ptConn->bPlayerId = SNET_NOPLAYER;
			if (sgbSNetPlayerId != SNET_NOPLAYER && !ptLocal->dwOwnerFlag)
			{
				dwLowest = 0xFFFFFFFF;
				for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
				{
					if (ptOther->bPlayerId == SNET_NOPLAYER)
						continue;
					if (ptOther->dwOwnerFlag)
						dwLowest = 0;
					else if (ptOther->bPlayerId < dwLowest)
						dwLowest = ptOther->bPlayerId;
				}
				if (sgbSNetPlayerId < dwLowest)
				{
					ptLocal->dwOwnerFlag = 1;
					for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
					{
						DWORD dwPlayerId;

						if (ptOther->bPlayerId == SNET_NOPLAYER)
							continue;
						dwPlayerId = sgbSNetPlayerId;
						SNetMsgSend(ptOther, 0, 13, &dwPlayerId, sizeof(dwPlayerId));
					}
				}
			}
			ptOther = ConnLocal();
			if (ptOther && ptOther->dwOwnerFlag)
			{
				DWORD dwPlayers;

				dwPlayers = 0;
				SNetGetNumPlayers(NULL, NULL, &dwPlayers);
				if (dwPlayers < sgdwSNetMaxPlayers)
					s_game_gamemode &= ~2;
				SNetStartAdvertising();
			}
		}
		ptConn = ptConn->Next();
	} while (ptConn);
}

static void __fastcall SNetUserEventAdd(DWORD dwType, DWORD dwPlayer, const void *pData, DWORD dwBytes)
{
	USEREVENT *ptEvent;

	ptEvent = sgtSNetNotifications.NewNode(LINK_BEFORE, 0, 0);
	ptEvent->dwPlayerId = dwPlayer;
	ptEvent->dwType = dwType;
	if (!pData || !dwBytes)
		return;
#line 2291
	ptEvent->pData = SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(ptEvent->pData, pData, dwBytes);
	ptEvent->dwBytes = dwBytes;
}

BOOL __stdcall SNetGetPerformanceData(DWORD dwCounter, DWORD *pdwValue, DWORD *pdwType, DWORD *pdwScale, FILETIME *ptTime, LARGE_INTEGER *ptFrequency)
{
	VALIDATEBEGIN;
	VALIDATE(dwCounter != 0);
	VALIDATE(dwCounter < 16);
	VALIDATE(pdwValue != NULL);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetPerformanceData(%u,*countervalue,*countertype,*counterscale,*measurementtime,*measurementfreq)");
	SNETTRACE(SNETTRACELOG, "  spiGetPerformanceData(%u,*countervalue,*measurementtime,*measurementfreq)");
	*pdwValue = sgaSNetCounters[dwCounter].dwValue;
	if (pdwType)
		*pdwType = sgaSNetCounters[dwCounter].dwType;
	if (pdwScale)
		*pdwScale = sgaSNetCounters[dwCounter].nScale;
	if (ptTime)
	{
		SYSTEMTIME tSystem;

		GetSystemTime(&tSystem);
		SystemTimeToFileTime(&tSystem, ptTime);
	}
	if (ptFrequency)
	{
		ptFrequency->LowPart = 10000000;
		ptFrequency->HighPart = 0;
	}
	if (sgaSNetCounters[dwCounter].dwFromProvider && sgptSNetSpi)
	{
		FILETIME tTime;
		LARGE_INTEGER tFrequency;

		if (!ptTime)
			ptTime = &tTime;
		if (!ptFrequency)
			ptFrequency = &tFrequency;
		sgptSNetSpi->spiGetPerformanceData(dwCounter, pdwValue, ptTime, ptFrequency);
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetGetPlayerCaps(DWORD dwPlayer, SNETCAPS *ptCaps)
{
	CONNREC *ptConn;

	VALIDATEBEGIN;
	VALIDATE(ptCaps != NULL);
	VALIDATE(ptCaps->dwSize == sizeof(SNETCAPS));
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetPlayerCaps(%u,*caps)");
	SMemZero(&ptCaps->dwFlags, sizeof(SNETCAPS) - sizeof(ptCaps->dwSize));
	if (!sgptSNetSpi || !sgptSNetProvider)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptConn = ConnFind(dwPlayer - sgdwSNetBasePlayer);
	if (!ptConn)
	{
		SErrSetLastError(SNET_ERR_NOPLAYER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	SMemCopy(ptCaps, &sgptSNetProvider->dwCapsSize, sizeof(SNETCAPS));
	if (ptConn->dwLatency)
		ptCaps->dwLatency = ptConn->dwLatency;
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

BOOL __stdcall SNetGetPlayerName(DWORD dwPlayer, char *pszName, DWORD dwNameChars)
{
	CONNREC *ptConn;

	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(dwNameChars != 0);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetPlayerName(%u,0x%08x,%u)");
	*pszName = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptConn = ConnFind(dwPlayer - sgdwSNetBasePlayer);
	if (!ptConn || (ptConn->dwFlags & 4))
	{
		SErrSetLastError(SNET_ERR_NOPLAYER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	SStrCopy(pszName, ptConn->szName, dwNameChars);
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetGetProviderCaps(SNETCAPS *ptCaps)
{
	VALIDATEBEGIN;
	VALIDATE(ptCaps != NULL);
	VALIDATE(ptCaps->dwSize == sizeof(SNETCAPS));
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetProviderCaps(*caps)");
	SMemZero(&ptCaps->dwFlags, sizeof(SNETCAPS) - sizeof(ptCaps->dwSize));
	if (!sgptSNetSpi || !sgptSNetProvider)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	SMemCopy(ptCaps, &sgptSNetProvider->dwCapsSize, sizeof(SNETCAPS));
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetGetTurnsInTransit(DWORD *pdwTurns)
{
	CONNREC *ptLocal;

	VALIDATEBEGIN;
	VALIDATE(pdwTurns);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetGetTurnsInTransit(*turns)");
	*pdwTurns = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptLocal = ConnLocal();
	if (!ptLocal)
	{
		SErrSetLastError(ERROR_NOT_ENOUGH_MEMORY);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	*pdwTurns = (WORD)(ptLocal->awSendSeqs[2] - ptLocal->awReceiveSeqs[2]);
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

BOOL __stdcall SNetInitializeDevice(DWORD dwDeviceId, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer)
{
	SNETAPPINFO tApp;
	SNETUSERINFO tUser;
	SNETUIINFO tUi;
	SNETVERINFO tVer;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetInitializeDevice(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!SNetCopyInit(ptApp, ptUser, ptUi, ptVer, &tApp, &tUser, &tUi, &tVer))
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!sgptSNetSpi->pfnInitializeDevice(dwDeviceId, &tApp, &tUser, &tUi, &tVer))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static BOOL __fastcall SNetCopyInit(const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, SNETAPPINFO *ptAppOut, SNETUSERINFO *ptUserOut, SNETUIINFO *ptUiOut, SNETVERINFO *ptVerOut)
{
	SMemZero(ptAppOut, sizeof(SNETAPPINFO));
	if (ptApp)
		SMemCopy(ptAppOut, ptApp, ptApp->dwSize > sizeof(SNETAPPINFO) ? sizeof(SNETAPPINFO) : ptApp->dwSize);
	ptAppOut->dwSize = sizeof(SNETAPPINFO);
	if (!ptAppOut->pszAppName)
		ptAppOut->pszAppName = sgszSNetNoAppName;
	if (!ptAppOut->pszVersionText)
	{
		SNetVersionString(ptAppOut->pszAppName, ptVer, sgszSNetVer, sizeof(SNETVERSION));
		ptAppOut->pszVersionText = sgszSNetVer;
	}
	if (!ptAppOut->field_2C)
		ptAppOut->field_2C = sgszSNetNoApp2C;

	SMemZero(ptUserOut, sizeof(SNETUSERINFO));
	if (ptUser)
		SMemCopy(ptUserOut, ptUser, ptUser->dwSize > sizeof(SNETUSERINFO) ? sizeof(SNETUSERINFO) : ptUser->dwSize);
	ptUserOut->dwSize = sizeof(SNETUSERINFO);
	if (!ptUserOut->field_04)
		ptUserOut->field_04 = sgszSNetNoUser04;
	if (!ptUserOut->field_08)
		ptUserOut->field_08 = sgszSNetNoUser08;

	SMemZero(ptUiOut, sizeof(SNETUIINFO));
	if (ptUi)
		SMemCopy(ptUiOut, ptUi, ptUi->dwSize > sizeof(SNETUIINFO) ? sizeof(SNETUIINFO) : ptUi->dwSize);
	ptUiOut->dwSize = sizeof(SNETUIINFO);
	if (!ptUiOut->hWnd)
		ptUiOut->hWnd = SDrawGetFrameWindow(NULL);
	if (!ptUiOut->pfnMessageBox)
		ptUiOut->pfnMessageBox = MessageBoxA;

	SMemZero(ptVerOut, sizeof(SNETVERINFO));
	if (ptVer)
		SMemCopy(ptVerOut, ptVer, ptVer->dwSize > sizeof(SNETVERINFO) ? sizeof(SNETVERINFO) : ptVer->dwSize);
	ptVerOut->dwSize = sizeof(SNETVERINFO);
	return TRUE;
}

static void __fastcall SNetVersionString(const char *pszApp, const SNETVERINFO *ptVer, char *pszBuffer, DWORD dwChars)
{
	char szExe[MAX_PATH];
	DWORD dwHandle;
	DWORD dwBytes;
	void *pInfo;
	char *pszValue;
	UINT uLength;

	SStrCopy(pszBuffer, pszApp, dwChars - 2);
	strcat(pszBuffer, " ");
	szExe[0] = 0;
	GetModuleFileNameA(NULL, szExe, MAX_PATH);
	if (ptVer && ptVer->pszVersion && *ptVer->pszVersion)
	{
		SStrAppend(pszBuffer, ptVer->pszVersion, dwChars);
		return;
	}
	if (!szExe[0])
		return;
	dwBytes = GetFileVersionInfoSizeA(szExe, &dwHandle);
#line 2851
	pInfo = SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
	if (GetFileVersionInfoA(szExe, dwHandle, dwBytes, pInfo))
	{
		pszValue = NULL;
		uLength = 0;
		if (VerQueryValueA(pInfo, "\\StringFileInfo\\040904b0\\ProductVersion", (void **)&pszValue, &uLength) && pszValue && *pszValue)
			SStrAppend(pszBuffer, pszValue, dwChars);
	}
#line 2862
	SMemFree(pInfo, D2_THIS_FILE, __LINE__, 0);
}

BOOL __stdcall SNetInitializeProvider(DWORD dwProviderId, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer)
{
	HANDLE hEvent;
	SNETUSERINFO tUser;
	SNETVERINFO tVer;
	SNETAPPINFO tApp;
	SNETUIINFO tUi;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "(using Storm build " __DATE__ " " __TIME__ ")");
	SNETTRACE(SNETTRACELOG, "SNetInitializeProvider(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x)");
	if (!SNetCopyInit(ptApp, ptUser, ptUi, ptVer, &tApp, &tUser, &tUi, &tVer))
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	SEvtUnregisterType(SNET_KEY, 1);
	SEvtUnregisterType(SNET_KEY, 2);
	SEvtRegisterHandler(SNET_KEY, 2, 2, 0, (PFNEVTHANDLER)SNetSysAnswerContact);
	SEvtRegisterHandler(SNET_KEY, 2, 12, 0, (PFNEVTHANDLER)SNetSysDropPlayer);
	SEvtRegisterHandler(SNET_KEY, 2, 14, 0, (PFNEVTHANDLER)SNetSysSetGameFlags);
	SEvtRegisterHandler(SNET_KEY, 2, 13, 0, (PFNEVTHANDLER)SNetSysSetOwner);
	SEvtRegisterHandler(SNET_KEY, 2, 15, 0, (PFNEVTHANDLER)SNetSysSetLadder);
	SEvtRegisterHandler(SNET_KEY, 2, 4, 0, (PFNEVTHANDLER)SNetSysPing);
	SEvtRegisterHandler(SNET_KEY, 2, 5, 0, (PFNEVTHANDLER)SNetSysPingReply);
	SEvtRegisterHandler(SNET_KEY, 2, 6, 0, (PFNEVTHANDLER)SNetSysPlayerInfo);
	SEvtRegisterHandler(SNET_KEY, 2, 7, 0, (PFNEVTHANDLER)SNetSysJoinRequest);
	SEvtRegisterHandler(SNET_KEY, 2, 8, 0, (PFNEVTHANDLER)SNetSysJoinAccepted);
	SEvtRegisterHandler(SNET_KEY, 2, 9, 0, (PFNEVTHANDLER)SNetSysGameData);
	SEvtRegisterHandler(SNET_KEY, 2, 10, 0, (PFNEVTHANDLER)SNetSysJoinRefused);
	SEvtRegisterHandler(SNET_KEY, 2, 11, 0, (PFNEVTHANDLER)SNetSysPlayerLeft);
	hEvent = NULL;
	if (!SNetStartThread(&hEvent))
	{
		SErrSetLastError(ERROR_MAX_THRDS_REACHED);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!SNetProviderBind(dwProviderId, &tApp, &tUser, &tUi, &tVer, hEvent))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	sgdwSNetInit1 = tApp.field_28;
	sgdwSNetInit2 = tApp.dwJoinKey1;
	s_spi_programid = tApp.dwJoinKey2;
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static BOOL __fastcall SNetProviderBind(DWORD dwProviderId, SNETAPPINFO *ptApp, SNETUSERINFO *ptUser, SNETUIINFO *ptUi, SNETVERINFO *ptVer, HANDLE hEvent)
{
	SNETSPI *ptTable;
	PFNSNPBIND pfnBind;
	DWORD dwError;

	SNetProviderUnload(FALSE);
	SNetProviderSearch();
	sgptSNetProvider = s_spi_available.Head();
	while (sgptSNetProvider)
	{
		if (sgptSNetProvider->dwId == dwProviderId)
			break;
		sgptSNetProvider = sgptSNetProvider->Next();
	}
	if (!sgptSNetProvider)
	{
		SNetProviderUnload(FALSE);
		SErrSetLastError(ERROR_BAD_PROVIDER);
		return FALSE;
	}

	sgdwSNetTurnAckDelay = 250 > sgptSNetProvider->dwCapsLatency * 5 ? 250 : sgptSNetProvider->dwCapsLatency * 5;
	sgdwSNetJoinTimeout = 5000 > sgptSNetProvider->dwCapsLatency * 12 ? 5000 : sgptSNetProvider->dwCapsLatency * 12;
	sgdwSNetTimeout = 1000 > sgptSNetProvider->dwCapsLatency * 4 ? 1000 : sgptSNetProvider->dwCapsLatency * 4;
	if (sgptSNetProvider->dwCapsLatency / 2 < 25)
		sgdwSNetAckDelay = 25;
	else
		sgdwSNetAckDelay = sgptSNetProvider->dwCapsLatency / 2;
	sgdwSNetDelay = 50 > sgptSNetProvider->dwCapsLatency ? 50 : sgptSNetProvider->dwCapsLatency;

	if (sgptSNetProvider->dwCapsFlags & 1)
	{
		sgpbSNetSendBuffer = (BYTE *)VirtualAlloc(NULL, 8192, MEM_COMMIT, PAGE_READWRITE);
		if (sgpbSNetSendBuffer)
			VirtualLock(sgpbSNetSendBuffer, 8192);
		else
		{
			SNetProviderUnload(FALSE);
			SErrSetLastError(ERROR_NOT_ENOUGH_MEMORY);
			return FALSE;
		}
	}
	sghSNetProvider = LoadLibraryA(sgptSNetProvider->szFileName);
	if (!sghSNetProvider)
	{
		SNetProviderUnload(FALSE);
		SErrSetLastError(ERROR_BAD_PROVIDER);
		return FALSE;
	}
	pfnBind = (PFNSNPBIND)GetProcAddress(sghSNetProvider, "SnpBind");
	if (!pfnBind)
	{
		SNetProviderUnload(FALSE);
		SErrSetLastError(ERROR_BAD_PROVIDER);
		return FALSE;
	}
	ptTable = NULL;
	pfnBind(sgptSNetProvider->dwIndex, &ptTable);
	if (!ptTable || ptTable->dwSize < 80)
	{
		SNetProviderUnload(FALSE);
		SErrSetLastError(ERROR_BAD_PROVIDER);
		return FALSE;
	}
	if (!sgptSNetSpi)
#line 718
		sgptSNetSpi = (SNETSPI *)SMemAlloc(sizeof(SNETSPI), D2_THIS_FILE, __LINE__, 0);
	SMemZero(sgptSNetSpi, sizeof(SNETSPI));
	SMemCopy(sgptSNetSpi, ptTable, ptTable->dwSize < sizeof(SNETSPI) ? ptTable->dwSize : sizeof(SNETSPI));
	SNETTRACE(SNETTRACELOG, "  spiInitialize(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x)");
	if (!sgptSNetSpi->spiInitialize(ptApp, ptUser, ptUi, ptVer, hEvent))
	{
		dwError = SErrGetLastError();
		SNetProviderUnload(FALSE);
		SErrSetLastError(dwError);
		return FALSE;
	}
	return TRUE;
}

static void __stdcall SNetSysAnswerContact(SNETSYSMSG *ptMsg)
{
	CONNREC *ptConn;

	if (ptMsg->dwBytes != 4 || *(DWORD *)ptMsg->pData != 1)
		return;
	ptConn = ConnFindAddr(ptMsg->pbAddr);
	SNetMsgSend(ptConn, 0, 3, ptMsg->pData, ptMsg->dwBytes);
}

static void __stdcall SNetSysDropPlayer(SNETSYSMSG *ptMsg)
{
	DWORD *pdwData;
	CONNREC *ptConn;

	pdwData = (DWORD *)ptMsg->pData;
	ptConn = ConnFind(pdwData[0]);
	if (ptConn && ptConn->bPlayerId != SNET_NOPLAYER)
	{
		ptConn->dwFlags |= 8;
		ptConn->wDropTurn = (WORD)pdwData[1];
		ptConn->dwDropFlags = pdwData[2];
	}
}

static void __stdcall SNetSysSetGameFlags(SNETSYSMSG *ptMsg)
{
	s_game_gamemode = *(DWORD *)ptMsg->pData;
}

static void __stdcall SNetSysSetOwner(SNETSYSMSG *ptMsg)
{
	CONNREC *ptConn;
	int i;
	CONNLIST *ptList;

	for (i = 1; i >= 0; i--)
	{
		ptList = i ? &s_conn_local : &sgtPeers;
		STORM_ITERATE(CONNREC, *ptList, ptOther)
			ptOther->dwOwnerFlag = 0;
	}
	ptConn = ConnFind(*(DWORD *)ptMsg->pData);
	if (ptConn)
		ptConn->dwOwnerFlag = 1;
}

static void __stdcall SNetSysSetLadder(SNETSYSMSG *ptMsg)
{
	s_api_ladderinfo = *(DWORD *)ptMsg->pData;
}

static void __stdcall SNetSysPing(SNETSYSMSG *ptMsg)
{
	CONNREC *ptConn;

	ptConn = ConnFindAddr(ptMsg->pbAddr);
	SNetMsgSend(ptConn, 0, 5, ptMsg->pData, ptMsg->dwBytes);
}

static void __stdcall SNetSysPingReply(SNETSYSMSG *ptMsg)
{
	CONNREC *ptConn;
	DWORD dwNow;

	ptConn = ConnFindAddr(ptMsg->pbAddr);
	dwNow = GetTickCount();
	if (ptConn)
	{
		ptConn->dwLatency = dwNow - ptConn->dwPingTick;
		ptConn->dwMaxLatency = ptConn->dwMaxLatency > ptConn->dwLatency
			? ptConn->dwMaxLatency : ptConn->dwLatency;
	}
}

static void __stdcall SNetSysPlayerInfo(SNETSYSMSG *ptMsg)
{
	SNETPLAYERREC *ptRec;
	BYTE *pbAddr;
	CONNREC *ptConn;
	CONNREC *ptLocal;
	MESSAGE *ptKept;

	ptRec = (SNETPLAYERREC *)ptMsg->pData;
	pbAddr = ptRec->abAddr;
	if (ptRec->dwPlayerId == ptMsg->bPlayerId)
		pbAddr = ptMsg->pbAddr;
	else
		ConnFree(ConnFindAddr(ptRec->abAddr));
	ptConn = ConnFindAddr(pbAddr);
	ptLocal = ConnLocal();
	if (ptConn && ptLocal)
	{
		ConnSetId(ptConn, (BYTE)ptRec->dwPlayerId);
		ptConn->dwFlags = ptRec->dwFlags;
		ptConn->dwOwnerFlag = ptRec->dwOwnerFlag;
		ptConn->awReceiveSeqs[2] = (WORD)ptRec->dwTurn;
		ptConn->awAckSeqs[2] = (WORD)ptRec->dwTurn;
		ptConn->awSendSeqs[2] = ptLocal->awSendSeqs[2];
		if (ptConn->awReceiveSeqs[2] != ptLocal->awReceiveSeqs[2] && (WORD)(ptConn->awReceiveSeqs[2] - ptLocal->awReceiveSeqs[2]) < 32767)
			ptConn->dwFlags |= 4;
		SMemCopy(ptConn->abAddr, pbAddr, sizeof(ptConn->abAddr));
		SStrCopy(ptConn->szName, ptRec->szNameDescription, sizeof(ptConn->szName));
		SStrCopy(ptConn->szDescription, ptRec->szNameDescription + SStrLen(ptRec->szNameDescription) + 1, sizeof(ptConn->szDescription));
	}
	SNetPlayerNameSet(ptRec->dwPlayerId, ptRec->szNameDescription);
	for (ptKept = ptLocal->tTakenTurns.Head(); ptKept; ptKept = ptKept->Next())
	{
		if ((WORD)(ptKept->ptHeader->wSeq - (WORD)ptRec->dwTurn) <= 32767)
			ConnSendCopy(ptConn, ptKept->ptHeader, ptKept->dwBytes);
	}
	for (ptKept = ptLocal->atReceivedMessages[2].Head(); ptKept; ptKept = ptKept->Next())
	{
		if ((WORD)(ptKept->ptHeader->wSeq - (WORD)ptRec->dwTurn) <= 32767)
			ConnSendCopy(ptConn, ptKept->ptHeader, ptKept->dwBytes);
	}
	if (sgbSNetPlayerId != SNET_NOPLAYER && ptConn && !(ptConn->dwFlags & 4))
		SNetUserEventAdd(2, ptRec->dwPlayerId, NULL, 0);
}

static BOOL __fastcall ConnSendCopy(CONNREC *ptConn, const MSGHEADER *ptSource, DWORD dwBytes)
{
	MSGHEADER *ptHeader;

#line 1369
	ptHeader = (MSGHEADER *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(ptHeader, ptSource, dwBytes);
	ptHeader->wAckSeq = ptConn->awAckSeqs[ptHeader->bType];
	ptHeader->wChecksum = SNetMsgChecksum(ptHeader);
	ConnSendHeader(ptConn, ptHeader);
#line 1382
	SMemFree(ptHeader, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

static __inline DWORD SNetActivePlayers(void)
{
	DWORD dwActive;

	dwActive = 0;
	SNetGetNumPlayers(NULL, NULL, &dwActive);
	return dwActive;
}

static void __stdcall SNetSysJoinRequest(SNETSYSMSG *ptMsg)
{
	const char *pszName;
	const char *pszDescription;
	const char *pszPassword;
	BYTE bId;
	DWORD dwTurn;
	CONNREC *ptLocal;
	CONNREC *ptConn;
	CONNREC *ptOther;
	MESSAGE *ptKept;
	char *psz;
	union
	{
		SNETJOINREPLY tReply;
		SNETPLAYERREC tRec;
	} uData;

	pszName = (const char *)ptMsg->pData;
	if (SNetActivePlayers() >= sgdwSNetMaxPlayers || (s_game_gamemode & 8))
	{
		SNetMsgSend(ConnFindAddr(ptMsg->pbAddr), 0, 10, NULL, 0);
		return;
	}
	pszDescription = pszName + SStrLen(pszName) + 1;
	pszPassword = pszDescription + SStrLen(pszDescription) + 1;
	if (sgszSNetGamePassword[0] && _stricmp(sgszSNetGamePassword, pszPassword))
	{
		SNetMsgSend(ConnFindAddr(ptMsg->pbAddr), 0, 10, NULL, 0);
		return;
	}
	bId = 0;
	while (ConnFind(bId))
	{
		if (++bId == SNET_NOPLAYER)
			break;
	}
	if (bId == SNET_NOPLAYER || bId >= sgdwSNetMaxPlayers)
	{
		SNetMsgSend(ConnFindAddr(ptMsg->pbAddr), 0, 10, NULL, 0);
		return;
	}
	ptLocal = ConnLocal();
	ptConn = ConnFindAddr(ptMsg->pbAddr);
	if (!ptConn || !ptLocal)
		return;
	ConnSetId(ptConn, bId);
	ptConn->dwFlags = 0;
	ptConn->dwJoinPending = 0;
	SStrCopy(ptConn->szName, pszName, sizeof(ptConn->szName));
	SStrCopy(ptConn->szDescription, pszDescription, sizeof(ptConn->szDescription));
	ptConn->awReceiveSeqs[2] = ptLocal->awSendSeqs[2];
	ptConn->awAckSeqs[2] = ptLocal->awSendSeqs[2];
	ptConn->awSendSeqs[2] = ptLocal->awSendSeqs[2];
	if (ptConn->awReceiveSeqs[2] != ptLocal->awReceiveSeqs[2] && (WORD)(ptConn->awReceiveSeqs[2] - ptLocal->awReceiveSeqs[2]) < 32767)
		ptConn->dwFlags |= 4;
	SNetPlayerNameSet(bId, pszName);
	if (SNetActivePlayers() >= sgdwSNetMaxPlayers)
		s_game_gamemode |= 2;
	SNetStartAdvertising();

	dwTurn = ptLocal->awSendSeqs[2];
	uData.tReply.dwPlayerId = bId;
	uData.tReply.dwMaxPlayers = sgdwSNetMaxPlayers;
	uData.tReply.dwTurn = dwTurn;
	uData.tReply.dwGameFlags = s_game_gamemode;
	uData.tReply.dwElapsedSeconds = (GetTickCount() - s_conn_gametick) / 1000;
	psz = uData.tReply.szNameDescriptionPassword;
	psz += SStrCopy(psz, s_game_gamename, sizeof(SNETNAME)) + 1;
	psz += SStrCopy(psz, sgszSNetGameDescription, sizeof(SNETNAME)) + 1;
	psz += SStrCopy(psz, sgszSNetGamePassword, sizeof(SNETNAME)) + 1;
	SNetMsgSend(ptConn, 0, 8, &uData.tReply, psz - (char *)&uData.tReply);

	SNetMsgSend(ptConn, 0, 6, &uData.tRec, SNetPlayerInfoMake(&uData.tRec, ptLocal, dwTurn));
	for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
	{
		if (ptOther != ptConn && ptOther->bPlayerId != SNET_NOPLAYER)
			SNetMsgSend(ptConn, 0, 6, &uData.tRec, SNetPlayerInfoMake(&uData.tRec, ptOther, dwTurn));
	}
	SNetMsgSend(ptConn, 0, 15, &s_api_ladderinfo, sizeof(DWORD));
	SNetMsgSend(ptConn, 0, 9, sgpSNetGameData, s_game_initdatabytes);
	for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
	{
		if (ptOther != ptConn && ptOther->bPlayerId != SNET_NOPLAYER)
			SNetMsgSend(ptOther, 0, 6, &uData.tRec, SNetPlayerInfoMake(&uData.tRec, ptConn, dwTurn));
	}
	for (ptKept = ptLocal->atReceivedMessages[2].Head(); ptKept; ptKept = ptKept->Next())
		ConnSendCopy(ptConn, ptKept->ptHeader, ptKept->dwBytes);
	if (!(ptConn->dwFlags & 4))
		SNetUserEventAdd(2, bId, NULL, 0);
}

static DWORD __fastcall SNetPlayerInfoMake(SNETPLAYERREC *ptRec, CONNREC *ptConn, DWORD dwTurn)
{
	char *psz;
	int nLen;

	ptRec->dwPlayerId = ptConn->bPlayerId;
	ptRec->dwOwnerFlag = ptConn->dwOwnerFlag;
	ptRec->dwFlags = ptConn->dwFlags;
	ptRec->dwTurn = dwTurn;
	SMemCopy(ptRec->abAddr, ptConn->abAddr, sizeof(ptRec->abAddr));
	psz = ptRec->szNameDescription;
	nLen = SStrCopy(psz, ptConn->szName, sizeof(ptConn->szName));
	psz += nLen + 1;
	ptRec->dwBytes = (psz - (char *)ptRec) + SStrCopy(psz, ptConn->szDescription, sizeof(ptConn->szDescription)) + 1;
	return ptRec->dwBytes;
}

static __inline void SNetCounterSet(DWORD dwCounter, DWORD dwValue)
{
	VALIDATEBEGIN;
	VALIDATE(dwCounter < 16);
	VALIDATEENDVOID;
	sgaSNetCounters[dwCounter].dwValue = dwValue;
}

static void __stdcall SNetSysJoinAccepted(SNETSYSMSG *ptMsg)
{
	SNETJOINREPLY *ptReply;
	CONNREC *ptLocal;
	const char *psz;

	ptReply = (SNETJOINREPLY *)ptMsg->pData;
	ptLocal = ConnLocal();
	if (ptLocal)
	{
		ConnSetId(ptLocal, (BYTE)ptReply->dwPlayerId);
		ptLocal->awReceiveSeqs[2] = (WORD)ptReply->dwTurn;
		ptLocal->awAckSeqs[2] = (WORD)ptReply->dwTurn;
		ptLocal->awSendSeqs[2] = (WORD)ptReply->dwTurn;
		SNetCounterSet(1, ptReply->dwTurn);
	}
	sgdwSNetMaxPlayers = ptReply->dwMaxPlayers;
	s_game_gamemode = ptReply->dwGameFlags;
	s_conn_gametick = GetTickCount() - ptReply->dwElapsedSeconds * 1000;
	psz = ptReply->szNameDescriptionPassword;
	psz += SStrCopy(s_game_gamename, psz, sizeof(SNETNAME)) + 1;
	psz += SStrCopy(sgszSNetGameDescription, psz, sizeof(SNETNAME)) + 1;
	SStrCopy(sgszSNetGamePassword, psz, sizeof(SNETNAME));
}

static void __stdcall SNetSysGameData(SNETSYSMSG *ptMsg)
{
	CONNREC *ptLocal;

	ptLocal = ConnLocal();
	if (ptLocal)
		sgbSNetPlayerId = ptLocal->bPlayerId;
	if (sgpSNetGameData)
	{
#line 2201
		SMemFree(sgpSNetGameData, D2_THIS_FILE, __LINE__, 0);
		sgpSNetGameData = NULL;
	}
	s_game_initdatabytes = 0;
	if (ptMsg->pData && ptMsg->dwBytes)
	{
#line 2206
		sgpSNetGameData = SMemAlloc(ptMsg->dwBytes, D2_THIS_FILE, __LINE__, 0);
		s_game_initdatabytes = ptMsg->dwBytes;
		SMemCopy(sgpSNetGameData, ptMsg->pData, s_game_initdatabytes);
		SNetUserEventAdd(1, sgbSNetPlayerId, sgpSNetGameData, s_game_initdatabytes);
	}
}

static void __stdcall SNetSysJoinRefused(SNETSYSMSG *ptMsg)
{
}

static void __stdcall SNetSysPlayerLeft(SNETSYSMSG *ptMsg)
{
	DWORD *pdwData;
	CONNREC *ptConn;

	pdwData = (DWORD *)ptMsg->pData;
	ptConn = ConnFindAddr(ptMsg->pbAddr);
	if (ptConn && ptConn->bPlayerId != SNET_NOPLAYER)
	{
		ptConn->dwFlags |= 8;
		ptConn->wDropTurn = *(WORD *)pdwData;
		ptConn->dwDropFlags = pdwData[1];
	}
}

static BOOL __fastcall SNetStartThread(HANDLE *phEvent)
{
	DWORD dwThreadId;

	if (!sghSNetEvent)
		sghSNetEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
	if (!sghSNetThread)
	{
		sgfSNetThreadStop = FALSE;
		sghSNetThread = CreateThread(NULL, 0, SNetThread, NULL, 0, &dwThreadId);
		SetThreadPriority(sghSNetThread, THREAD_PRIORITY_HIGHEST);
	}
	if (phEvent)
		*phEvent = sghSNetEvent;
	return sghSNetEvent && sghSNetThread;
}

static DWORD __stdcall SNetThread(void *pParam)
{
	DWORD dwTimeout;
	BOOL fSignaled;

	SNETTRACE(SNETTRACELOG, "Background thread processing incoming packets:");
	SNETTRACE(SNETTRACELOG, "Background thread maintaining connections:");
	SNETTRACE(SNETTRACELOG, "  done");
	dwTimeout = INFINITE;
	while (!sgfSNetThreadStop)
	{
		fSignaled = WaitForSingleObject(sghSNetEvent, dwTimeout) == WAIT_OBJECT_0;
		if (sgfSNetThreadStop)
			break;
		s_api_critsect.Enter(TRUE);
		if (!sgptSNetSpi)
		{
			s_api_critsect.Leave(TRUE);
			break;
		}
		if (fSignaled)
		{
			SNetReceiveExternal();
			SNetReceiveAll();
		}
		dwTimeout = ConnMaintain();
		s_api_critsect.Leave(TRUE);
	}
	return 0;
}

static DWORD __fastcall ConnMaintain(void)
{
	DWORD dwNow;
	DWORD dwWait;
	CONNREC *ptLocal;
	CONNREC *ptConn;
	CONNREC *ptNext;

	SNETTRACE(SNETTRACELOG, "  deleting unresponsive connection: player=%x");
	SNETTRACE(SNETTRACELOG, "  pinging: player=%x");
	SNETTRACE(SNETTRACELOG, "  requesting resend: type=%u sequence=%04x player=%x");
	SNETTRACE(SNETTRACELOG, "  auto-resending: type=%u sequence=%04x player=%x");
	SNETTRACE(SNETTRACELOG, "  sending explicit ack: type=%u sequence=%04x player=%x");
	dwNow = GetTickCount();
	dwWait = 0xFFFFFFFF;
	ptLocal = ConnLocal();
	ptConn = sgtPeers.Head();
	if (!(ptConn && ptLocal))
		return dwWait;
	do
	{
		ptNext = ptConn->Next();
		if (ptConn->bPlayerId == SNET_NOPLAYER && dwNow - ptConn->dwLastHeardTick >= 50000)
		{
			ConnFree(ptConn);
			continue;
		}
		if (ptConn->bPlayerId == SNET_NOPLAYER && !ptConn->dwJoinPending)
			continue;
		if (dwNow - ptConn->dwPingTick >= 20000 && !ptConn->dwJoinPending)
		{
			ptConn->dwPingTick = dwNow;
			SNetMsgSend(ptConn, 0, 4, NULL, 0);
		}

		{
			for (int i = 0; i < 4; i++)
			{
				if (i == 3)
					continue;
				WORD wPrev = (WORD)(ptConn->awReceiveSeqs[i] - 1);
				MESSAGE *ptMsg = ptConn->atReceivedMessages[i].Head();
				while (ptMsg)
				{
					if ((int)ptMsg->ptHeader->wSeq - (int)wPrev > 1)
					{
						if (ptMsg->dwResendTick && (int)(ptMsg->dwResendTick - dwNow + sgdwSNetDelay) > 0)
							dwWait = min(dwWait, ptMsg->dwResendTick - dwNow + sgdwSNetDelay);
						else
						{
							ptMsg->dwResendTick = dwNow;
							MSGHEADER tRequest;
							tRequest.wChecksum = 0;
							tRequest.wBytes = sizeof(MSGHEADER);
							tRequest.wSeq = (WORD)(wPrev + 1);
							tRequest.wAckSeq = ptConn->awAckSeqs[i];
							tRequest.bType = (BYTE)i;
							tRequest.bSubtype = 0;
							tRequest.bPlayerId = ptLocal->bPlayerId;
							tRequest.bFlags = 2;
							tRequest.wChecksum = SNetMsgChecksum(&tRequest);
							ConnSendHeader(ptConn, &tRequest);
						}
						break;
					}
					wPrev = ptMsg->ptHeader->wSeq;
					ptMsg = ptMsg->Next();
				}
			}
		}

		{
			for (int i = 0; i < 4; i++)
			{
				if (!ptConn->atSentMessages[i].IsEmpty() && i != 2 && i != 3)
				{
					MESSAGE *ptMsg = ptConn->atSentMessages[i].Head();
					DWORD dwResend = (sgptSNetProvider->field_21C + ptMsg->dwBytes + 128) * 1000
						/ sgptSNetProvider->dwCapsBytesPerSec + sgdwSNetDelay * 2 + 200;
					if (ptMsg->dwResendTick && (int)(ptMsg->dwResendTick - dwNow + dwResend) > 0)
						dwWait = min(dwWait, ptMsg->dwResendTick - dwNow + dwResend);
					else
					{
						ptMsg->dwResendTick = dwNow;
						ConnSendCopy(ptConn, ptMsg->ptHeader, ptMsg->dwBytes);
					}
				}
			}
		}

		{
			for (int i = 0; i < 4; i++)
			{
				if (i == 3)
					continue;
				DWORD dwDelay = i == 2 ? sgdwSNetTurnAckDelay : sgdwSNetAckDelay;
				if (ptConn->awAckSentSeqs[i] != ptConn->awAckSeqs[i] && ptConn->adwAckDueTicks[i])
				{
					if ((int)(ptConn->adwAckDueTicks[i] - dwNow + dwDelay) > 0)
						dwWait = min(dwWait, ptConn->adwAckDueTicks[i] - dwNow + dwDelay);
					else
					{
						MSGHEADER tAck;
						tAck.wChecksum = 0;
						tAck.wBytes = sizeof(MSGHEADER);
						tAck.wSeq = ptConn->awAckSeqs[i];
						tAck.wAckSeq = ptConn->awAckSeqs[i];
						tAck.bType = (BYTE)i;
						tAck.bSubtype = 0;
						tAck.bPlayerId = ptLocal->bPlayerId;
						tAck.bFlags = 1;
						tAck.wChecksum = SNetMsgChecksum(&tAck);
						ConnSendHeader(ptConn, &tAck);
					}
				}
			}
		}
	} while ((ptConn = ptNext) != NULL);
	return dwWait;
}

static void __fastcall SNetReceiveExternal(void)
{
	char *pszSenderPath;
	char *pszSenderName;
	char *pszMessage;

	SNETTRACE(SNETTRACELOG, "  spiReceiveExternalMessage(*senderpath,*sendername,*message)");
	SNETTRACE(SNETTRACELOG, "  spiFreeExternalMessage(0x%08x,0x%08x,0x%08x)");
	for (;;)
	{
		pszSenderPath = NULL;
		pszSenderName = NULL;
		pszMessage = NULL;
		if (!sgptSNetSpi->spiReceiveExternalMessage(&pszSenderPath, &pszSenderName, &pszMessage))
			return;
		if (!pszSenderPath || !pszSenderName || !pszMessage)
			return;
		if (!*pszSenderPath && !*pszSenderName)
			SNetUserEventAdd(4, 0xFFFFFFFF, pszMessage, SStrLen(pszMessage) + 1);
		sgptSNetSpi->spiFreeExternalMessage(pszSenderPath, pszSenderName, pszMessage);
	}
}

static void __fastcall SNetReceiveAll(void)
{
	BYTE *pbAddr;
	MSGHEADER *ptBuffer;
	MSGHEADER *ptHeader;
	DWORD dwBytes;
	CONNREC *ptLocal;
	CONNREC *ptConn;
	CONNREC *ptOther;
	MESSAGE *ptMsg;
	MESSAGE *ptBefore;
	DWORD dwNow;
	BOOL fRecent;
	BOOL fAny;
	BOOL fEvery;
	WORD wSeq;
	WORD wOld;

	SNETTRACE(SNETTRACELOG, "  spiReceive(*addr,*data,*databytes)");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [no connection]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [invalid message: corrupt]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [invalid message: bad sender]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [initial contact]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [ack only]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [resend request]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [already processed]");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [already received]");
	for (;;)
	{
		pbAddr = NULL;
		ptBuffer = NULL;
		dwBytes = 0;
		if (!sgptSNetSpi->spiReceive(&pbAddr, &ptBuffer, &dwBytes))
			return;
		if (!(pbAddr && ptBuffer))
			return;
		ptHeader = ptBuffer;
		sgaSNetCounters[11].dwValue += dwBytes;
		ptLocal = ConnLocal();
		ptConn = (ptHeader->bFlags & 4) ? ConnFind(ptHeader->bPlayerId) : ConnFindAddr(pbAddr);
		if (!(ptConn && ptLocal))
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		if (dwBytes < sizeof(MSGHEADER) || dwBytes < ptHeader->wBytes || ptHeader->wBytes < sizeof(MSGHEADER) || ptHeader->bType >= 4 || SNetMsgFletcher((const BYTE *)ptBuffer, ptHeader->wBytes))
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		if (!s_game_joining && ptHeader->bPlayerId != SNET_NOPLAYER && !(ptHeader->bFlags & 4) && ConnFind(ptHeader->bPlayerId) != ptConn)
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }

		if (!ptHeader->bType && ptHeader->bSubtype == 1)
		{
			ptOther = ConnFindAddr(pbAddr);
			dwNow = GetTickCount();
			if (ptOther && dwNow - ptOther->dwContactTick < sgdwSNetTimeout)
				fRecent = TRUE;
			else
			{
				fRecent = FALSE;
				ConnFree(ptOther);
			}
			if (ptHeader->wBytes == sizeof(MSGHEADER) + sizeof(DWORD) && *(DWORD *)(ptHeader + 1) == 1 && !fRecent)
			{
				ptOther = ConnFindAddr(pbAddr);
				if (ptOther)
				{
					ptOther->dwJoinPending = 1;
					ptOther->awReceiveSeqs[0] = 1;
					ptOther->awAckSeqs[0] = 1;
					ptOther->awSendSeqs[0] = 1;
					{
						DWORD dwFirst = 1;

						ptOther->dwContactTick = dwNow;
						SNetMsgSend(ptOther, 0, 2, &dwFirst, sizeof(dwFirst));
					}
				}
			}
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		}

		if (!(ptHeader->bFlags & 4))
			ptConn->dwLastHeardTick = GetTickCount();
		if (!(ptHeader->bFlags & 4))
			ConnAcknowledge(ptConn, ptHeader->bType, ptHeader->wAckSeq);
		if (ptHeader->bFlags & 1)
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }

		if (ptHeader->bFlags & 2)
		{
			ptMsg = NULL;
			if (ptHeader->wBytes != sizeof(MSGHEADER) && *(BYTE *)(ptHeader + 1) != sgbSNetPlayerId)
			{
				if (ptHeader->bType == 2)
				{
					ptOther = ConnFind(*(BYTE *)(ptHeader + 1));
					if (!ptOther)
						ptOther = ConnFindDropped(*(BYTE *)(ptHeader + 1));
					if (ptOther && ptOther->bPlayerId == SNET_NOPLAYER && ptOther->bDroppedPlayerId == *(BYTE *)(ptHeader + 1))
					{
						DWORD adwDrop[3];

						adwDrop[0] = ptOther->bDroppedPlayerId;
						adwDrop[1] = ptOther->wDropTurn;
						adwDrop[2] = ptOther->dwDropFlags;
						SNetMsgSend(ptConn, 0, 12, adwDrop, sizeof(adwDrop));
					}
					if (ptOther)
					{
						ptMsg = ptOther->atReceivedMessages[2].Head();
						while (ptMsg && ptMsg->ptHeader->wSeq != ptHeader->wSeq)
							ptMsg = ptMsg->Next();
						if (!ptMsg)
						{
							ptMsg = ptOther->tTakenTurns.Head();
							while (ptMsg && ptMsg->ptHeader->wSeq != ptHeader->wSeq)
								ptMsg = ptMsg->Next();
						}
					}
					if (ptMsg)
					{
						ptMsg->ptHeader->wChecksum = 0;
						ptMsg->ptHeader->bFlags |= 4;
						ptMsg->ptHeader->wChecksum = SNetMsgChecksum(ptMsg->ptHeader);
					}
				}
			}
			else
			{
				if (ptHeader->bType == 2)
				{
					ptMsg = ptLocal->atReceivedMessages[2].Head();
					while (ptMsg && ptMsg->ptHeader->wSeq != ptHeader->wSeq)
						ptMsg = ptMsg->Next();
					if (!ptMsg)
					{
						ptMsg = ptLocal->tTakenTurns.Head();
						while (ptMsg && ptMsg->ptHeader->wSeq != ptHeader->wSeq)
							ptMsg = ptMsg->Next();
					}
				}
				if (!ptMsg)
				{
					ptMsg = ptConn->atSentMessages[ptHeader->bType].Head();
					while (ptMsg && ptMsg->ptHeader->wSeq != ptHeader->wSeq)
						ptMsg = ptMsg->Next();
				}
			}
			if (ptMsg)
				ConnSendCopy(ptConn, ptMsg->ptHeader, ptMsg->dwBytes);
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		}

		if ((WORD)(ptConn->awReceiveSeqs[ptHeader->bType] - ptHeader->wSeq) > 0 && (WORD)(ptConn->awReceiveSeqs[ptHeader->bType] - ptHeader->wSeq) < 32767)
		{
			if (ptHeader->bType != 2)
			{
				ptConn->awAckSentSeqs[ptHeader->bType] = (WORD)(ptConn->awAckSeqs[ptHeader->bType] - 1);
				ptConn->adwAckDueTicks[ptHeader->bType] = GetTickCount();
			}
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		}

		ptMsg = new (0, 0) MESSAGE;
		ptMsg->pbAddr = pbAddr;
		ptMsg->ptHeader = ptBuffer;
		ptMsg->dwBytes = dwBytes;
		ptMsg->dwCreatedTick = GetTickCount();
		ptMsg->dwResendTick = ptMsg->dwCreatedTick - sgdwSNetDelay + sgdwSNetAckDelay;
		SNetCounterAdd(9, dwBytes - sizeof(MSGHEADER));
		ptBefore = ptConn->atReceivedMessages[ptHeader->bType].Head();
		while (ptBefore && (WORD)(ptHeader->wSeq - ptBefore->ptHeader->wSeq) > 0 && (WORD)(ptHeader->wSeq - ptBefore->ptHeader->wSeq) < 32767)
			ptBefore = ptBefore->Next();
		if (ptBefore && ptHeader->wSeq == ptBefore->ptHeader->wSeq)
		{
			ptConn->atReceivedMessages[ptHeader->bType].DeleteElement(ptMsg);
			{ sgptSNetSpi->spiFree(pbAddr, ptBuffer, dwBytes); continue; }
		}
		ptConn->atReceivedMessages[ptHeader->bType].LinkNode(ptMsg, LINK_BEFORE, ptBefore);

		if (ptHeader->bType != 2)
		{
			wOld = ptConn->awAckSeqs[ptHeader->bType];
			ptConn->awAckSeqs[ptHeader->bType] = ptConn->awReceiveSeqs[ptHeader->bType];
			ptBefore = ptConn->atReceivedMessages[ptHeader->bType].Head();
			while (ptBefore && ptBefore->ptHeader->wSeq == ptConn->awAckSeqs[ptHeader->bType])
			{
				ptConn->awAckSeqs[ptHeader->bType]++;
				ptBefore = ptBefore->Next();
			}
			if (ptConn->awAckSeqs[ptHeader->bType] != wOld && !ptConn->adwAckDueTicks[ptHeader->bType])
				ptConn->adwAckDueTicks[ptHeader->bType] = GetTickCount();
		}
		else
		{
			wSeq = ptConn->awAckSeqs[2];
			if ((WORD)(ptConn->awReceiveSeqs[2] - wSeq) < 32767)
				wSeq = ptConn->awReceiveSeqs[2];
			do
			{
				fAny = FALSE;
				fEvery = TRUE;
				for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
				{
					if (ptOther->bPlayerId == SNET_NOPLAYER || ((ptOther->dwFlags & 4) && wSeq - ptOther->awReceiveSeqs[2] < 0))
						continue;
					if (SNetMsgListFind(&ptOther->atReceivedMessages[2], wSeq))
						fAny = TRUE;
					else
						fEvery = FALSE;
				}
				if (fAny && fEvery)
					wSeq++;
			} while (fAny && fEvery);
			for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
			{
				if (wSeq == ptOther->awAckSeqs[2] || ptOther->bPlayerId == SNET_NOPLAYER || ((ptOther->dwFlags & 4) && wSeq - ptOther->awReceiveSeqs[2] < 0))
					continue;
				ptOther->awAckSeqs[2] = wSeq;
				if (!ptOther->adwAckDueTicks[2])
					ptOther->adwAckDueTicks[2] = GetTickCount();
			}
		}
		if (!ptHeader->bType)
			SNetSysDispatchAll(ptConn);
		continue;
		;
	}
}

static void __fastcall ConnAcknowledge(CONNREC *ptConn, BYTE bType, WORD wSeq)
{
	BOOL fFreed;

	fFreed = FALSE;
	while (!ptConn->atSentMessages[bType].IsEmpty() && (WORD)(wSeq - ptConn->atSentMessages[bType].Head()->ptHeader->wSeq) > 0 && (WORD)(wSeq - ptConn->atSentMessages[bType].Head()->ptHeader->wSeq) <= 32767)
	{
		fFreed = TRUE;
		MESSAGE *ptMsg = ptConn->atSentMessages[bType].Head();
		if (ptMsg->fOwnBuffers)
			SNetMsgFreeBuffers(ptMsg->pbAddr, ptMsg->ptHeader);
		else
		{
			SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [acknowledged]");
			sgptSNetSpi->spiFree(ptMsg->pbAddr, ptMsg->ptHeader, ptMsg->dwBytes);
		}
		ptConn->atSentMessages[bType].DeleteElement(ptMsg);
	}
	if (bType == 2)
		ptConn->wTurnAckSeq = wSeq;
	if (fFreed && !ptConn->atSentMessages[bType].IsEmpty())
	{
		DWORD dwNow = GetTickCount();
		if (dwNow - ptConn->atSentMessages[bType].Head()->dwResendTick < 2147483647)
			ptConn->atSentMessages[bType].Head()->dwResendTick = dwNow;
	}
}

static void __fastcall SNetSysDispatchAll(CONNREC *ptConn)
{
	MESSAGE *ptMsg;
	MSGHEADER *ptHeader;

	SNETTRACE(SNETTRACELOG, "  processing system message: sequence=%04x event=%u player=%x");
	SNETTRACE(SNETTRACELOG, "  spiFree(0x%08x,0x%08x,%u) [system message]");
	while (1)
	{
		if (ptConn->atReceivedMessages[0].IsEmpty())
			break;
		if (ptConn->atReceivedMessages[0].Head()->ptHeader->wSeq != ptConn->awReceiveSeqs[0])
			break;
		ptMsg = ptConn->atReceivedMessages[0].Head();
		ptHeader = ptMsg->ptHeader;
		if (ptHeader->bSubtype < 16)
			sgadwSNetSysSeen[ptHeader->bSubtype] = TRUE;
		{
			SNETSYSMSG tSys;

			tSys.bPlayerId = ptHeader->bPlayerId;
			tSys.pbAddr = ptMsg->pbAddr;
			tSys.bSubtype = ptHeader->bSubtype;
			tSys.pData = ptHeader + 1;
			tSys.dwBytes = ptHeader->wBytes - sizeof(MSGHEADER);
			SEvtDispatch(SNET_KEY, 2, tSys.bSubtype, &tSys);
		}
		ptConn->awReceiveSeqs[0]++;
		sgptSNetSpi->spiFree(ptMsg->pbAddr, ptMsg->ptHeader, ptMsg->dwBytes);
		ptConn->atReceivedMessages[0].DeleteElement(ptMsg);
	}
}

BOOL __stdcall SNetJoinGame(DWORD dwGameId, const char *pszGameName, const char *pszGamePassword, const char *pszPlayerName, const char *pszPlayerDescription, DWORD *pdwPlayerId)
{
	char szDefaultName[128];
	char szDefaultDescription[128];
	char szRequest[384];
	SNETGAME tGame;
	char *pszEnd;
	CONNREC *ptHost;
	CONNREC *ptLocal;
	MESSAGE *ptMsg;

	if (pdwPlayerId)
		*pdwPlayerId = sgdwSNetBasePlayer - 1;
	VALIDATEBEGIN;
	VALIDATE(pdwPlayerId);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetJoinGame(0x%08x,\"%s\",\"%s\",\"%s\",\"%s\",*playerid)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  spiGetGameInfo(0x%08x,\"%s\",\"%s\",*gameinfo)");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!pszGameName)
		pszGameName = sgszSNetJoinNoName;
	if (!pszGamePassword)
		pszGamePassword = sgszSNetJoinNoPassword;
	if (!pszPlayerName)
		pszPlayerName = sgszSNetJoinNoPlayerName;
	if (!pszPlayerDescription)
		pszPlayerDescription = sgszSNetJoinNoPlayerDesc;
	szDefaultName[0] = 0;
	szDefaultDescription[0] = 0;
	if (!*pszPlayerName && sgptSNetSpi->pfnGetDefaultPlayerName)
	{
		sgptSNetSpi->pfnGetDefaultPlayerName(szDefaultName, sizeof(szDefaultName), szDefaultDescription, sizeof(szDefaultDescription));
		pszPlayerName = szDefaultName;
		pszPlayerDescription = szDefaultDescription;
	}
	if (!*pszPlayerName)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}

	if (sgbSNetPlayerId != SNET_NOPLAYER)
		SNetLeaveGame(2);
	ConnFreeAll();
	sgtSNetPlayerTags.RemoveAll();
	SMemZero(&tGame, sizeof(tGame));
	tGame.dwJoinKey1 = sgdwSNetInit2;
	tGame.dwJoinKey2 = s_spi_programid;
	if (!sgptSNetSpi->spiGetGameInfo(dwGameId, pszGameName, pszGamePassword, &tGame))
	{
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (tGame.dwJoinKey1 != sgdwSNetInit2 || tGame.dwJoinKey2 != s_spi_programid)
	{
		SErrSetLastError(0x85100079);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  out of memory");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}

	s_game_joining = TRUE;
	ptHost = ConnFindAddr(tGame.abHostAddr);
	if (!ptHost)
	{
		s_game_joining = FALSE;
		SNetLeaveGame(1);
		SErrSetLastError(ERROR_NOT_ENOUGH_MEMORY);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  host unreachable");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptHost->dwJoinPending = 1;
	ptHost->awReceiveSeqs[0] = 1;
	ptHost->awAckSeqs[0] = 1;
	ptHost->awSendSeqs[0] = 1;
	{
		DWORD dwFirst;

		dwFirst = 1;
		ptMsg = SNetMsgSend(ptHost, 0, 1, &dwFirst, sizeof(dwFirst));
	}
	if (ptMsg)
	{
		ConnSendCopy(ptHost, ptMsg->ptHeader, ptMsg->dwBytes);
		ConnSendCopy(ptHost, ptMsg->ptHeader, ptMsg->dwBytes);
	}
	ConnAcknowledge(ptHost, 0, 1);
	{
		DWORD adwWait[2];

		adwWait[0] = 2;
		if (!SNetSysWait(1, adwWait, FALSE, sgdwSNetJoinTimeout))
		{
			s_game_joining = FALSE;
			SNetLeaveGame(1);
			SErrSetLastError(ERROR_HOST_UNREACHABLE);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			SNETTRACE(SNETTRACELOG, "  host unreachable");
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}

		pszEnd = szRequest;
		pszEnd += SStrCopy(pszEnd, pszPlayerName, 128) + 1;
		pszEnd += SStrCopy(pszEnd, pszPlayerDescription, 128) + 1;
		pszEnd += SStrCopy(pszEnd, pszGamePassword, 128) + 1;
		SNetMsgSend(ConnFindAddr(tGame.abHostAddr), 0, 7, szRequest, pszEnd - szRequest);
		adwWait[0] = 9;
		adwWait[1] = 10;
		if (!SNetSysWait(2, adwWait, FALSE, sgdwSNetJoinTimeout))
		{
			ptHost->dwJoinPending = 0;
			s_game_joining = FALSE;
			SNetLeaveGame(1);
			SErrSetLastError(ERROR_HOST_UNREACHABLE);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			SNETTRACE(SNETTRACELOG, "  rejected");
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		ptHost->dwJoinPending = 0;
		s_game_joining = FALSE;
		SNetLeaveGame(1);
		SErrSetLastError(0x85100067);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  joined as player %u");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}

	sgdwSNetGameCategory = tGame.dwCategory;
	ptLocal = ConnLocal();
	if (ptLocal)
	{
		ptLocal->bPlayerId = sgbSNetPlayerId;
		SStrCopy(ptLocal->szName, pszPlayerName, sizeof(ptLocal->szName));
		SStrCopy(ptLocal->szDescription, pszPlayerDescription, sizeof(ptLocal->szDescription));
		SNetPlayerNameSet(sgbSNetPlayerId, pszPlayerName);
	}
	*pdwPlayerId = sgbSNetPlayerId + sgdwSNetBasePlayer;
	s_api_critsect.Leave(TRUE);
	SNetUserEventDispatchAll();
	s_api_critsect.Enter(TRUE);
	ptHost->dwJoinPending = 0;
	s_game_joining = FALSE;
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_LEFT);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

static void __fastcall SNetUserEventDispatchAll(void)
{
	USEREVENT *ptEvent;

	SNETTRACE(SNETTRACELOG, "  dispatch event=%u player=%u data=0x%08x databytes=%u");
	while ((ptEvent = sgtSNetNotifications.Head()) != NULL)
	{
		sgtSNetNotifications.UnlinkNode(ptEvent);
		ptEvent->dwPlayerId += sgdwSNetBasePlayer;
		SEvtDispatch(SNET_KEY, 1, ptEvent->dwType, &ptEvent->dwType);
		if (ptEvent->pData)
#line 1845
			SMemFree(ptEvent->pData, D2_THIS_FILE, __LINE__, 0);
		delete ptEvent;
	}
}

static BOOL __fastcall SNetSysWait(DWORD dwCount, const DWORD *pdwSubtypes, BOOL fAll, DWORD dwTimeout)
{
	DWORD dwStart;
	DWORD dwSeen;
	DWORD i;
	BOOL fFirst;

	SMemZero(sgadwSNetSysSeen, sizeof(SNETSYSSEEN));
	dwStart = GetTickCount();
	fFirst = TRUE;
	for (;;)
	{
		if (!fFirst)
			Sleep(10);
		fFirst = FALSE;
		SNetReceiveExternal();
		SNetReceiveAll();
		ConnMaintain();
		dwSeen = 0;
		for (i = 0; i < dwCount; i++)
		{
			if (pdwSubtypes[i] < 16 && sgadwSNetSysSeen[pdwSubtypes[i]])
				dwSeen++;
		}
		if (dwSeen >= dwCount || (dwSeen && !fAll))
			return TRUE;
		if (dwTimeout != INFINITE && GetTickCount() - dwStart >= dwTimeout)
			return FALSE;
	}
}

DWORD __fastcall SNetSysCountSeen(const DWORD *pdwSeen, const DWORD *pdwSubtypes, DWORD dwCount)
{
	DWORD dwSeen;
	DWORD i;

	dwSeen = 0;
	for (i = 0; i < dwCount; i++)
	{
		if (pdwSeen[pdwSubtypes[i]])
			dwSeen++;
	}
	return dwSeen;
}

BOOL __stdcall SNetLeaveGame(DWORD dwExitCode)
{
	CONNREC *ptLocal;
	MESSAGE *ptMsg;
	DWORD adwLeave[2];
	int i;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetLeaveGame(0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptLocal = ConnLocal();
	if (!ptLocal)
	{
		SErrSetLastError(ERROR_NOT_ENOUGH_MEMORY);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  spiStopAdvertisingGame()");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (ptLocal->dwOwnerFlag)
		sgptSNetSpi->spiStopAdvertisingGame();
	STORM_ITERATE(CONNREC, sgtPeers, ptConn)
	{
		if (ptConn->bPlayerId == SNET_NOPLAYER)
			continue;
		adwLeave[0] = ptConn->awSendSeqs[2];
		adwLeave[1] = dwExitCode;
		ptMsg = SNetMsgSend(ptConn, 0, 11, adwLeave, sizeof(adwLeave));
		if (ptMsg)
		{
			ConnSendCopy(ptConn, ptMsg->ptHeader, ptMsg->dwBytes);
			ConnSendCopy(ptConn, ptMsg->ptHeader, ptMsg->dwBytes);
		}
	}
	{
		STORM_ITERATE(CONNREC, sgtPeers, ptConn)
		{
			if (ptLocal->bPlayerId == SNET_NOPLAYER)
				continue;
			for (i = 0; i < 4; i++)
			{
				STORM_ITERATE(MESSAGE, ptLocal->atSentMessages[i], ptSent)
				{
					ConnSendCopy(ptLocal, ptSent->ptHeader, ptSent->dwBytes);
				}
			}
		}
	}
	SNetGameClear();
	s_api_critsect.Leave(TRUE);
	Sleep(sgdwSNetDelay);
	return TRUE;

}

static void __fastcall SNetGameClear(void)
{
	if (sgpSNetGameData)
	{
#line 1630
		SMemFree(sgpSNetGameData, D2_THIS_FILE, __LINE__, 0);
		sgpSNetGameData = NULL;
		s_game_initdatabytes = 0;
	}
	s_game_gamename[0] = 0;
	sgszSNetGameDescription[0] = 0;
	sgszSNetGamePassword[0] = 0;
	s_game_gamemode = 0;
	s_api_ladderinfo = 0;
	sgdwSNetMaxPlayers = 0;
	sgbSNetPlayerId = SNET_NOPLAYER;
	ConnFreeAll();
}

BOOL __stdcall SNetPerformUpgrade(DWORD *pdwStatus)
{
	char szPatches[1024];
	char szCommands[1024];
	char szDir[MAX_PATH];
	char szName[MAX_PATH];
	char szPath[MAX_PATH];
	char szLine[256];
	char *pszPatch;
	char *pszCommand;
	char *psz;
	HANDLE hArchive;
	HANDLE hList;
	HANDLE hFile;
	HANDLE hOut;
	DWORD dwAuth;
	DWORD dwListBytes;
	DWORD dwBytes;
	DWORD dwWritten;
	BYTE *pbList;
	BYTE *pbFile;
	BYTE *pb;
	STARTUPINFOA tStartup;
	PROCESS_INFORMATION tProcess;

	VALIDATEBEGIN;
	VALIDATE(pdwStatus);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetPerformUpgrade(*upgradestatus)");
	szPatches[0] = 0;
	if (!SRegLoadData("Patch", "Patches", 2, szPatches, sizeof(szPatches) - 1, NULL))
	{
		*pdwStatus = 0;
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	szPatches[sizeof(szPatches) - 2] = 0;
	szPatches[sizeof(szPatches) - 1] = 0;
	szDir[0] = 0;
	GetModuleFileNameA(NULL, szDir, MAX_PATH);
	szDir[MAX_PATH - 1] = 0;
	psz = szDir;
	while (*psz && SStrChr(psz + 1, '\\'))
		psz = SStrChr(psz + 1, '\\');
	*psz = 0;

	szCommands[0] = 0;
	pszCommand = szCommands;
	for (pszPatch = szPatches; *pszPatch; pszPatch += SStrLen(pszPatch) + 1)
	{
		if (!SFileOpenArchive(pszPatch, 0, 0, &hArchive))
		{
			*pdwStatus = 0xFFFFFFFF;
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
		SFileAuthenticateArchive(hArchive, &dwAuth);
		if (dwAuth && dwAuth < 5)
		{
			SFileCloseArchive(hArchive);
			*pdwStatus = 0xFFFFFFFF;
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
		if (SFileOpenFileEx(hArchive, "Prepatch.lst", 0, &hList))
		{
			dwListBytes = SFileGetFileSize(hList, NULL);
#line 4648
			pbList = (BYTE *)SMemAlloc(dwListBytes, D2_THIS_FILE, __LINE__, 0);
			if (SFileReadFile(hList, pbList, dwListBytes, NULL, NULL))
			{
				pb = pbList;
				while ((DWORD)(pb - pbList) < dwListBytes)
				{
					szLine[0] = 0;
					for (psz = szLine; (DWORD)(pb - pbList) < dwListBytes && psz - szLine < 255 && *pb && *pb != '\r' && *pb != '\n'; )
					{
						*psz++ = *pb++;
						*psz = 0;
					}
					while ((DWORD)(pb - pbList) < dwListBytes && (*pb == '\r' || *pb == '\n'))
						pb++;
					szName[0] = 0;
					szPath[0] = 0;
					if (SStrChr(szLine, ' '))
					{
						psz = SStrChr(szLine, ' ');
						while (*++psz == ' ')
							;
						SStrCopy(szName, psz, MAX_PATH);
						wsprintfA(szPath, "%s\\%s", szDir, psz);
					}
					if (!_strnicmp(szLine, "delete ", 7))
						DeleteFileA(szPath);
					if (!_strnicmp(szLine, "extract ", 8) && SFileOpenFileEx(hArchive, szName, 0, &hFile))
					{
						dwBytes = SFileGetFileSize(hFile, NULL);
#line 4692
						pbFile = (BYTE *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
						if (SFileReadFile(hFile, pbFile, dwBytes, NULL, NULL))
						{
							hOut = CreateFileA(szPath, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
							if (hOut != INVALID_HANDLE_VALUE)
							{
								WriteFile(hOut, pbFile, dwBytes, &dwWritten, NULL);
								CloseHandle(hOut);
							}
						}
#line 4707
						SMemFree(pbFile, D2_THIS_FILE, __LINE__, 0);
						SFileCloseFile(hFile);
					}
					if (!_strnicmp(szLine, "execute ", 8))
						pszCommand += SStrCopy(pszCommand, szPath, 2147483647) + 1;
				}
			}
#line 4720
			SMemFree(pbList, D2_THIS_FILE, __LINE__, 0);
			SFileCloseFile(hList);
		}
		SFileCloseArchive(hArchive);
	}

	if (pszCommand == szCommands)
	{
		wsprintfA(pszCommand, "%s\\bnupdate.exe", szDir);
		pszCommand += SStrLen(pszCommand) + 1;
	}
	*pszCommand = 0;
	for (pszCommand = szCommands; *pszCommand; pszCommand += SStrLen(pszCommand) + 1)
	{
		SMemZero(&tStartup, sizeof(tStartup));
		tStartup.cb = sizeof(tStartup);
		if (!CreateProcessA(NULL, pszCommand, NULL, NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, szDir, &tStartup, &tProcess))
		{
			*pdwStatus = 0xFFFFFFFF;
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
		CloseHandle(tProcess.hThread);
		CloseHandle(tProcess.hProcess);
	}
	s_api_critsect.Leave(TRUE);
	*pdwStatus = 2;
	return TRUE;
}

BOOL __stdcall SNetReceiveDatagram(DWORD *pdwPlayer, void **ppData, DWORD *pdwBytes)
{
	CONNREC *ptConn;
	CONNREC *ptBest;
	MESSAGE *ptMsg;
	DWORD dwNow;
	DWORD dwTick;
	DWORD dwBest;
	int i;

	if (pdwPlayer)
		*pdwPlayer = sgdwSNetBasePlayer - 1;
	if (ppData)
		*ppData = NULL;
	if (pdwBytes)
		*pdwBytes = 0;
	VALIDATEBEGIN;
	VALIDATE(ppData != NULL);
	VALIDATE(pdwBytes != NULL);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetReceiveDatagram(*senderplayerid,*data,*databytes)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ConnRemoveDropped();
	s_api_critsect.Leave(TRUE);
	SNetUserEventDispatchAll();
	s_api_critsect.Enter(TRUE);
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_LEFT);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	dwNow = GetTickCount();
	dwBest = 0;
	ptBest = NULL;
	for (i = 0; i <= 1; i++)
	{
		for (ptConn = i ? ConnLocal() : sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId == SNET_NOPLAYER || ptConn->atReceivedMessages[3].IsEmpty())
				continue;
			ptMsg = ptConn->atReceivedMessages[3].Head();
			dwTick = ptMsg->dwCreatedTick;
			while (1)
			{
				ptMsg = ptMsg->Next();
				if (!ptMsg)
					break;
				if (dwTick - ptMsg->dwCreatedTick < 2147483647)
					dwTick = ptMsg->dwCreatedTick - 1;
			}
			if (dwNow - dwTick >= dwBest)
			{
				dwBest = dwNow - dwTick;
				ptBest = ptConn;
			}
		}
	}
	if (ptBest)
	{
		ptMsg = SNetMsgListUnlinkHead(&ptBest->atReceivedMessages[3]);
		ptBest->awReceiveSeqs[3]++;
		ConnKeepMessage(ptBest, 3, ptMsg);
		if (pdwPlayer)
			*pdwPlayer = ptBest->bPlayerId + sgdwSNetBasePlayer;
		*ppData = ptMsg->ptHeader + 1;
		*pdwBytes = ptMsg->ptHeader->wBytes - sizeof(MSGHEADER);
		InterlockedIncrement((LONG *)&sgaSNetCounters[7].dwValue);
		s_api_critsect.Leave(TRUE);
		return TRUE;
	}
	s_api_critsect.Leave(TRUE);
	SErrSetLastError(SNET_ERR_NODATA);
	return FALSE;

}

BOOL __stdcall SNetReceiveMessage(DWORD *pdwPlayer, void **ppData, DWORD *pdwBytes)
{
	CONNREC *ptConn;
	CONNREC *ptBest;
	MESSAGE *ptMsg;
	DWORD dwNow;
	DWORD dwTick;
	DWORD dwBest;
	int i;

	if (pdwPlayer)
		*pdwPlayer = sgdwSNetBasePlayer - 1;
	if (ppData)
		*ppData = NULL;
	if (pdwBytes)
		*pdwBytes = 0;
	VALIDATEBEGIN;
	VALIDATE(ppData != NULL);
	VALIDATE(pdwBytes != NULL);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetReceiveMessage(*senderplayerid,*data,*databytes)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ConnRemoveDropped();
	s_api_critsect.Leave(TRUE);
	SNetUserEventDispatchAll();
	s_api_critsect.Enter(TRUE);
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_LEFT);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	dwNow = GetTickCount();
	dwBest = 0;
	ptBest = NULL;
	for (i = 0; i <= 1; i++)
	{
		for (ptConn = i ? ConnLocal() : sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId == SNET_NOPLAYER || (ptConn->dwFlags & 4) || (INT_PTR)ptConn->atReceivedMessages[1].LinkNext(NULL) <= 0)
				continue;
			if (ptConn->atReceivedMessages[1].Head()->ptHeader->wSeq != ptConn->awReceiveSeqs[1])
				continue;
			ptMsg = ptConn->atReceivedMessages[1].Head();
			dwTick = ptMsg->dwCreatedTick;
			while (1)
			{
				if (!ptMsg->Next())
					break;
				ptMsg = ptMsg->Next();
				if (dwTick - ptMsg->dwCreatedTick < 2147483647)
					dwTick = ptMsg->dwCreatedTick - 1;
			}
			if (dwNow - dwTick >= dwBest)
			{
				dwBest = dwNow - dwTick;
				ptBest = ptConn;
			}
		}
	}
	if (ptBest)
	{
		ptMsg = SNetMsgListUnlinkHead(&ptBest->atReceivedMessages[1]);
		ptBest->awReceiveSeqs[1]++;
		ConnKeepMessage(ptBest, 1, ptMsg);
		if (pdwPlayer)
			*pdwPlayer = ptBest->bPlayerId + sgdwSNetBasePlayer;
		*ppData = ptMsg->ptHeader + 1;
		*pdwBytes = ptMsg->ptHeader->wBytes - sizeof(MSGHEADER);
		InterlockedIncrement((LONG *)&sgaSNetCounters[7].dwValue);
		s_api_critsect.Leave(TRUE);
		return TRUE;
	}
	s_api_critsect.Leave(TRUE);
	SErrSetLastError(SNET_ERR_NODATA);
	return FALSE;

}

BOOL __stdcall SNetReceiveTurns(DWORD dwFirstPlayer, DWORD dwNumPlayers, void **ppData, DWORD *pdwBytes, DWORD *pdwStatus)
{
	CONNREC *ptLocal;
	CONNREC *ptConn;
	CONNREC *ptOther;
	MSGHEADER *ptHeader;
	MESSAGE *ptMsg;
	WORD wTurn;
	DWORD dwNow;
	DWORD dwPlayer;
	DWORD dwTaker;
	DWORD dwStatus;
	BOOL fAll;

	if (dwNumPlayers)
	{
		if (ppData)
			SMemZero(ppData, dwNumPlayers * sizeof(void *));
		if (pdwBytes)
			SMemZero(pdwBytes, dwNumPlayers * sizeof(DWORD));
		if (pdwStatus)
			SMemZero(pdwStatus, dwNumPlayers * sizeof(DWORD));
	}
	VALIDATEBEGIN;
	VALIDATE(dwNumPlayers != 0);
	VALIDATE(ppData != NULL);
	VALIDATE(pdwBytes != NULL);
	VALIDATE(pdwStatus != NULL);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetReceiveTurns(%u,%u,*arraydata,*arraydatabytes,*arrayplayerstatus)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	dwFirstPlayer -= sgdwSNetBasePlayer;
	ConnRemoveDropped();
	ptLocal = ConnLocal();
	if (!ptLocal)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	wTurn = ptLocal->awReceiveSeqs[2];
	for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
	{
		if ((ptConn->dwFlags & 4) && ptConn->awReceiveSeqs[2] == wTurn)
		{
			ptConn->dwFlags &= ~4;
			SNetUserEventAdd(2, ptConn->bPlayerId, NULL, 0);
		}
	}
	s_api_critsect.Leave(TRUE);
	SNetUserEventDispatchAll();
	s_api_critsect.Enter(TRUE);
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_LEFT);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ConnTurnsRelease(NULL);
	dwNow = GetTickCount();
	fAll = TRUE;

	for (dwPlayer = dwFirstPlayer; dwPlayer < dwFirstPlayer + dwNumPlayers; dwPlayer++)
	{
		ptConn = dwPlayer == sgbSNetPlayerId ? ptLocal : ConnFind((BYTE)dwPlayer);
		dwStatus = 0;
		if (ptConn && !(ptConn->dwFlags & 4))
		{
			dwStatus = SNET_TURN_ACTIVE;
			if (!ptConn->atReceivedMessages[2].IsEmpty() && ptConn->atReceivedMessages[2].Head()->ptHeader->wSeq == wTurn)
				dwStatus = SNET_TURN_ACTIVE | SNET_TURN_HERE;
			else
				fAll = FALSE;
			if (dwPlayer == sgbSNetPlayerId || dwNow - ptConn->dwLastHeardTick < sgdwSNetTimeout || ((ptConn->dwFlags & 8) && (dwStatus & SNET_TURN_HERE)))
				dwStatus |= SNET_TURN_ALIVE;
		}
		pdwStatus[dwPlayer - dwFirstPlayer] = dwStatus;
	}

	for (dwPlayer = dwFirstPlayer; dwPlayer < dwFirstPlayer + dwNumPlayers; dwPlayer++)
	{
		if (!(pdwStatus[dwPlayer - dwFirstPlayer] & SNET_TURN_ACTIVE) || dwPlayer == sgbSNetPlayerId)
			continue;
		ptConn = ConnFind((BYTE)dwPlayer);
		if (!ptConn)
			continue;
		if (!(pdwStatus[dwPlayer - dwFirstPlayer] & SNET_TURN_HERE) && (!ptConn->dwTurnRequestTick || (dwNow - ptConn->dwTurnRequestTick >= sgdwSNetDelay && dwNow - ptConn->dwTurnRequestTick <= 2147483647)))
		{
#line 5148
			ptHeader = (MSGHEADER *)SMemAlloc(sizeof(MSGHEADER) + 1, D2_THIS_FILE, __LINE__, 0);
			ptConn->dwTurnRequestTick = dwNow;
			for (ptOther = sgtPeers.Head(); ptOther; ptOther = ptOther->Next())
			{
				if (ptOther->bPlayerId == SNET_NOPLAYER)
					continue;
				if (ptConn->bPlayerId == SNET_NOPLAYER && ptOther != ptConn)
					continue;
				ptHeader->wChecksum = 0;
				ptHeader->wBytes = sizeof(MSGHEADER);
				ptHeader->wSeq = ptConn->awReceiveSeqs[2];
				ptHeader->wAckSeq = ptOther->awAckSeqs[2];
				ptHeader->bType = 2;
				ptHeader->bSubtype = 0;
				ptHeader->bPlayerId = ptLocal->bPlayerId;
				ptHeader->bFlags = 2;
				if (ptOther != ptConn)
				{
					ptHeader->wBytes = sizeof(MSGHEADER) + 1;
					*(BYTE *)(ptHeader + 1) = ptConn->bPlayerId;
				}
				ptHeader->wChecksum = SNetMsgChecksum(ptHeader);
				SNETTRACE(SNETTRACELOG, "  requesting resend: type=%u sequence=%04x player=%x");
				ConnSendHeader(ptOther, ptHeader);
			}
#line 5174
			SMemFree(ptHeader, D2_THIS_FILE, __LINE__, 0);
		}
		if (!ptConn->atSentMessages[0].Head() && dwNow - ptConn->dwLastHeardTick >= sgdwSNetTimeout >> 1 && dwNow - ptConn->dwPingTick >= sgdwSNetTimeout >> 1)
		{
			ptConn->dwPingTick = dwNow;
			SNetMsgSend(ptConn, 0, 4, NULL, 0);
		}
	}
	if (!fAll)
	{
		SErrSetLastError(SNET_ERR_NODATA);
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	for (dwTaker = dwFirstPlayer; dwTaker < dwFirstPlayer + dwNumPlayers; dwTaker++)
	{
		if (dwTaker == sgbSNetPlayerId)
			ptConn = ptLocal;
		else
			ptConn = ConnFind((BYTE)dwTaker);
		if (ptConn && (pdwStatus[dwTaker - dwFirstPlayer] & SNET_TURN_HERE))
		{
			ptMsg = SNetMsgListUnlinkHead(&ptConn->atReceivedMessages[2]);
			ptConn->awReceiveSeqs[2] = wTurn + 1;
			ConnKeepMessage(ptConn, 2, ptMsg);
			ppData[dwTaker - dwFirstPlayer] = ptMsg->ptHeader + 1;
			pdwBytes[dwTaker - dwFirstPlayer] = ptMsg->ptHeader->wBytes - sizeof(MSGHEADER);
		}
		else
		{
			ppData[dwTaker - dwFirstPlayer] = NULL;
			pdwBytes[dwTaker - dwFirstPlayer] = 0;
		}
	}
	ptLocal->awReceiveSeqs[2] = wTurn + 1;
	sgaSNetCounters[1].dwValue = (WORD)(wTurn + 1);
	InterlockedIncrement((LONG *)&sgaSNetCounters[5].dwValue);
	s_api_critsect.Leave(TRUE);
	return TRUE;

}

BOOL __stdcall SNetRegisterEventHandler(DWORD dwEvent, PFNEVTHANDLER pfnHandler)
{
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pfnHandler);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetRegisterEventHandler(%u,0x%08x)");
	fResult = SEvtRegisterHandler(SNET_KEY, 1, dwEvent, 0, pfnHandler);
	s_api_critsect.Leave(TRUE);
	if (!fResult)
		SErrSetLastError(ERROR_NOT_ENOUGH_MEMORY);
	return fResult;
}

BOOL __stdcall SNetResetLatencyMeasurements(void)
{
	CONNREC *ptConn;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetResetLatencyMeasurements()");
	ptConn = sgtPeers.Head();
	while (ptConn)
	{
		ptConn->dwLatency = 0;
		ptConn->dwMaxLatency = 0;
		ptConn->dwPingTick = 0;
		ptConn = ptConn->Next();
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetReportGameResult(DWORD dwFirstPlayer, DWORD dwNumPlayers, DWORD *pdwResults, const char *pszText1, const char *pszText2)
{
	const char **ppszNames;
	DWORD dwPlayer;

	VALIDATEBEGIN;
	VALIDATE(dwNumPlayers);
	VALIDATE(pdwResults);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetReportGameResult(%u,%u,%x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
#line 5303
	ppszNames = (const char **)SMemAlloc(dwNumPlayers * sizeof(char *), D2_THIS_FILE, __LINE__, SMEM_ZERO);
	for (dwPlayer = dwFirstPlayer; dwPlayer < dwFirstPlayer + dwNumPlayers; dwPlayer++)
	{
		if (dwPlayer < sgtSNetPlayerTags.Count())
			ppszNames[dwPlayer - dwFirstPlayer] = sgtSNetPlayerTags[dwPlayer].szName;
	}
	if (sgptSNetSpi->pfnReportGameResult)
		sgptSNetSpi->pfnReportGameResult(s_api_ladderinfo, dwNumPlayers, ppszNames, pdwResults, pszText1, pszText2);
#line 5320
	SMemFree(ppszNames, D2_THIS_FILE, __LINE__, 0);
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetSelectGame(DWORD dwFlags, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, DWORD *pdwPlayerId)
{
	SNETAPPINFO tApp;
	SNETUSERINFO tUser;
	SNETUIINFO tUi;
	SNETVERINFO tVer;
	PFNSPISELECTGAME pfnSelect;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSelectGame(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x,*playerid)");
	if (pdwPlayerId)
		*pdwPlayerId = 0;
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (!SNetCopyInit(ptApp, ptUser, ptUi, ptVer, &tApp, &tUser, &tUi, &tVer))
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		SNETTRACE(SNETTRACELOG, "  spiSelectGame(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x,*playerid)");
		SNETTRACE(SNETTRACELOG, "  spiSelectGame() returns %u");
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	pfnSelect = sgptSNetSpi->spiSelectGame;
	s_api_critsect.Leave(TRUE);
	return pfnSelect(dwFlags, &tApp, &tUser, &tUi, &tVer, pdwPlayerId);
}

BOOL __stdcall SNetSelectProvider(const SNETCAPS *ptMinCaps, const SNETAPPINFO *ptApp, const SNETUSERINFO *ptUser, const SNETUIINFO *ptUi, const SNETVERINFO *ptVer, DWORD *pdwProviderId)
{
	SNETAPPINFO tApp;
	SNETUSERINFO tUser;
	SNETUIINFO tUi;
	SNETVERINFO tVer;
	SNETSELECTDLG tDlg;
	INT_PTR nResult;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSelectProvider(0x%08x,0x%08x,0x%08x,0x%08x,0x%08x,*providerid)");
	if (pdwProviderId)
		*pdwProviderId = 0;
	if (!SNetCopyInit(ptApp, ptUser, ptUi, ptVer, &tApp, &tUser, &tUi, &tVer))
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	SNetProviderSearch();
	SMemZero(&tDlg, sizeof(tDlg));
	tDlg.ptMinCaps = ptMinCaps;
	tDlg.ptApp = &tApp;
	tDlg.ptUser = &tUser;
	tDlg.ptUi = &tUi;
	tDlg.ptVer = &tVer;
	nResult = SDlgDialogBoxParam(StormGetInstance(), "SELECTPROVIDER_DIALOG", SDrawGetFrameWindow(NULL), SNetSelectProviderDlgProc, (LPARAM)&tDlg);
	if (pdwProviderId)
		*pdwProviderId = nResult;
	s_api_critsect.Leave(TRUE);
	return nResult && nResult != -1;
}

static BOOL __stdcall SNetSelectProviderDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	PROVIDERINFO *ptInfo;
	LRESULT nIndex;

	switch (uMsg)
	{
	case WM_COMMAND:
		if (LOWORD(wParam) == IDCANCEL)
			SDlgEndDialog(hDlg, 0);
		else if (LOWORD(wParam) == IDOK)
		{
			char szName[256];
			SNETUIINFO tUi;

			szName[0] = 0;
			nIndex = SendDlgItemMessageA(hDlg, 20865, LB_GETCURSEL, 0, 0);
			SendDlgItemMessageA(hDlg, 20865, LB_GETTEXT, nIndex, (LPARAM)szName);
			ptInfo = SNetProviderFindName(szName);
			if (ptInfo)
			{
				SRegSaveValue("Network Providers", "Preferred Provider", 0, ptInfo->dwId);
				SMemZero(&tUi, sizeof(tUi));
				if (sgptSNetDlg->ptUi)
					SMemCopy(&tUi, sgptSNetDlg->ptUi, sizeof(tUi));
				tUi.dwSize = sizeof(tUi);
				tUi.hWnd = hDlg;
				if ((!sgptSNetDlg->ptUi || !sgptSNetDlg->ptUi->pfnProviderSelected || sgptSNetDlg->ptUi->pfnProviderSelected(ptInfo->dwId, (SNETCAPS *)&ptInfo->dwCapsSize, &tUi, sgptSNetDlg->ptVer)) && SNetInitializeProvider(ptInfo->dwId, sgptSNetDlg->ptApp, sgptSNetDlg->ptUser, &tUi, sgptSNetDlg->ptVer))
					SDlgEndDialog(hDlg, ptInfo->dwId);
			}
		}
		else if (LOWORD(wParam) == 20865)
		{
			if (HIWORD(wParam) == LBN_SELCHANGE)
				PostMessageA(hDlg, WM_USER, 0, 0);
			else if (HIWORD(wParam) == LBN_DBLCLK)
				PostMessageA(hDlg, WM_COMMAND, IDOK, (LPARAM)GetDlgItem(hDlg, IDOK));
		}
		break;
	case WM_DESTROY:
		if (sgpbSNetDlgBack)
		{
#line 2996
			SMemFree(sgpbSNetDlgBack, D2_THIS_FILE, __LINE__, 0);
			sgpbSNetDlgBack = NULL;
		}
		if (sgpbSNetDlgButtons)
		{
#line 3000
			SMemFree(sgpbSNetDlgButtons, D2_THIS_FILE, __LINE__, 0);
			sgpbSNetDlgButtons = NULL;
		}
		break;
	case WM_INITDIALOG:
	{
		DWORD dwPreferred;
		PROVIDERINFO *ptSelected;

		sgptSNetDlg = (SNETSELECTDLG *)lParam;
		{
			SIZE tSize;
			int anIds[3];

			if (SNetSelectProviderLoadArt(sgptSNetDlg->ptUi->pfnGetArt, 0, 0, TRUE, &sgpbSNetDlgBack, &tSize))
			{
				SDlgSetBitmap(hDlg, NULL, sgszSNetDlgClass, -1, 1, sgpbSNetDlgBack, NULL, tSize.cx, tSize.cy, -1);
				anIds[0] = 20866;
				anIds[1] = 20867;
				anIds[2] = 0;
				SDlgSetControlBitmaps(hDlg, anIds, NULL, sgpbSNetDlgBack, &tSize, 2, -1);
			}
			if (SNetSelectProviderLoadArt(sgptSNetDlg->ptUi->pfnGetArt, 0, 1, FALSE, &sgpbSNetDlgButtons, &tSize))
			{
				anIds[0] = IDOK;
				anIds[1] = IDCANCEL;
				anIds[2] = 0;
				SDlgSetControlBitmaps(hDlg, anIds, NULL, sgpbSNetDlgButtons, &tSize, 1, -1);
			}
		}
		ptInfo = s_spi_available.Head();
		dwPreferred = 0;
		ptSelected = NULL;
		SRegLoadValue("Network Providers", "Preferred Provider", 0, &dwPreferred);
		for (; ptInfo; ptInfo = ptInfo->Next())
		{
			if (!ptInfo->dwId || !SNetProviderCapsMatch((const SNETCAPS *)&ptInfo->dwCapsSize, sgptSNetDlg->ptMinCaps))
				continue;
			SendDlgItemMessageA(hDlg, 20865, LB_ADDSTRING, 0, (LPARAM)ptInfo->szName);
			if (ptInfo->dwId == dwPreferred)
				ptSelected = ptInfo;
		}
		nIndex = 0;
		if (ptSelected)
			nIndex = SendDlgItemMessageA(hDlg, 20865, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)ptSelected->szName);
		SendDlgItemMessageA(hDlg, 20865, LB_SETCURSEL, nIndex, 0);
		{
			char szName[256];

			szName[0] = 0;
			SNetVersionString(sgptSNetDlg->ptApp->pszAppName, sgptSNetDlg->ptVer, szName, sizeof(szName));
			SetDlgItemTextA(hDlg, 20868, szName);
		}
		PostMessageA(hDlg, WM_USER, 0, 0);
		return TRUE;
	}
	case WM_USER:
	{
		char szText[80];
		char szDescription[256];
		char szName[256];
		DWORD dwPlayers;

		szName[0] = 0;
		nIndex = SendDlgItemMessageA(hDlg, 20865, LB_GETCURSEL, 0, 0);
		SendDlgItemMessageA(hDlg, 20865, LB_GETTEXT, nIndex, (LPARAM)szName);
		ptInfo = SNetProviderFindName(szName);
		if (ptInfo)
		{
			GetDlgItemTextA(hDlg, 20866, szText, 63);
			if (SStrChr(szText, ':'))
			{
				dwPlayers = sgptSNetDlg->ptApp->dwMaxPlayers;
				if (dwPlayers >= ptInfo->dwCapsMaxPlayers)
					dwPlayers = ptInfo->dwCapsMaxPlayers;
				wsprintfA(SStrChr(szText, ':') + 1, " %u", dwPlayers);
			}
			SetDlgItemTextA(hDlg, 20866, szText);
			GetDlgItemTextA(hDlg, 20867, szDescription, 255);
			if (SStrChr(szDescription, ':'))
				wsprintfA(SStrChr(szDescription, ':') + 1, "\n%s", ptInfo->szDescription);
			SetDlgItemTextA(hDlg, 20867, szDescription);
		}
		break;
	}
	}
	return SDlgDefDialogProc(hDlg, uMsg, wParam, lParam);
}

static PROVIDERINFO *__fastcall SNetProviderFindName(const char *pszName)
{
	PROVIDERINFO *ptInfo;

	for (ptInfo = s_spi_available.Head(); ptInfo; ptInfo = ptInfo->Next())
	{
		if (!strcmp(ptInfo->szName, pszName))
			return ptInfo;
	}
	return NULL;
}

static BOOL __fastcall SNetSelectProviderLoadArt(PFNSNETGETART pfnGetArt, DWORD dwId, DWORD dwType, BOOL fPalette, BYTE **ppbBits, SIZE *ptSize)
{
	PALETTEENTRY atPalette[256];
	int nWidth;
	int nHeight;
	int nBits;
	int nBytes;

	*ppbBits = NULL;
	ptSize->cx = 0;
	ptSize->cy = 0;
	if (!pfnGetArt)
		return FALSE;
	if (!pfnGetArt(dwId, dwType, NULL, NULL, 0, &nWidth, &nHeight, &nBits))
		return FALSE;
	if (ptSize)
	{
		ptSize->cx = nWidth;
		ptSize->cy = nHeight;
	}
	nBytes = nWidth * nHeight * nBits / 8;
#line 2902
	*ppbBits = (BYTE *)SMemAlloc(nBytes, D2_THIS_FILE, __LINE__, 0);
	if (!pfnGetArt(dwId, dwType, atPalette, *ppbBits, nBytes, &nWidth, &nHeight, &nBits))
	{
#line 2914
		SMemFree(*ppbBits, D2_THIS_FILE, __LINE__, 0);
		*ppbBits = NULL;
		return FALSE;
	}
	if (fPalette)
		SDrawUpdatePalette(1, 254, &atPalette[1], FALSE);
	return TRUE;
}

BOOL __stdcall SNetSendDatagram(DWORD dwPlayer, void *pData, DWORD dwBytes)
{
	CONNREC *ptConn;

	VALIDATEBEGIN;
	VALIDATE(pData != NULL);
	VALIDATE(dwBytes != 0);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSendDatagram(%u,0x%08x,%u)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (dwPlayer != SNET_ALLOTHERS && dwPlayer != SNET_ALLPLAYERS)
		dwPlayer -= sgdwSNetBasePlayer;
	if (dwPlayer != SNET_ALLOTHERS && dwPlayer != SNET_ALLPLAYERS)
	{
		ptConn = ConnFind(dwPlayer);
		if (ptConn)
			SNetMsgSend(ptConn, 3, 0, pData, dwBytes);
		else
		{
			SErrSetLastError(SNET_ERR_NOPLAYER);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	}
	else
	{
		for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId != SNET_NOPLAYER)
				SNetMsgSend(ptConn, 3, 0, pData, dwBytes);
		}
		if (dwPlayer == SNET_ALLPLAYERS && (ptConn = ConnLocal()) != NULL)
			SNetMsgSend(ptConn, 3, 0, pData, dwBytes);
	}
	InterlockedIncrement((LONG *)&sgaSNetCounters[6].dwValue);
	s_api_critsect.Leave(TRUE);
	SetEvent(sghSNetEvent);
	return TRUE;

}

BOOL __stdcall SNetSendMessage(DWORD dwPlayer, void *pData, DWORD dwBytes)
{
	CONNREC *ptConn;

	VALIDATEBEGIN;
	VALIDATE(pData != NULL);
	VALIDATE(dwBytes != 0);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSendMessage(%u,0x%08x,%u)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (dwPlayer != SNET_ALLOTHERS && dwPlayer != SNET_ALLPLAYERS)
		dwPlayer -= sgdwSNetBasePlayer;
	if (dwPlayer != SNET_ALLOTHERS && dwPlayer != SNET_ALLPLAYERS)
	{
		ptConn = ConnFind(dwPlayer);
		if (ptConn)
			SNetMsgSend(ptConn, 1, 0, pData, dwBytes);
		else
		{
			SErrSetLastError(SNET_ERR_NOPLAYER);
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	}
	else
	{
		for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId != SNET_NOPLAYER)
				SNetMsgSend(ptConn, 1, 0, pData, dwBytes);
		}
		if (dwPlayer == SNET_ALLPLAYERS && (ptConn = ConnLocal()) != NULL)
			SNetMsgSend(ptConn, 1, 0, pData, dwBytes);
	}
	InterlockedIncrement((LONG *)&sgaSNetCounters[6].dwValue);
	s_api_critsect.Leave(TRUE);
	SetEvent(sghSNetEvent);
	return TRUE;

}

BOOL __stdcall SNetSetServerChatCommand(const char *pszCommand)
{
	char szGame[144];
	CONNREC *ptLocal;
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pszCommand != NULL);
	VALIDATE(*pszCommand);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSetServerChatCommand(0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptLocal = ConnLocal();
	if (!ptLocal)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	wsprintfA(szGame, "\\\\.\\game\\%s", s_game_gamename);
	fResult = sgptSNetSpi->pfnChatCommand(szGame, ptLocal->szName, &sgdwSNetChat1, &sgdwSNetChat2, pszCommand);
	s_api_critsect.Leave(TRUE);
	return fResult;
}

BOOL __stdcall SNetSendTurn(void *pData, DWORD dwBytes)
{
	CONNREC *ptLocal;
	CONNREC *ptConn;

	VALIDATEBEGIN;
	VALIDATE(pData != NULL);
	VALIDATE(dwBytes != 0);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSendTurn(0x%08x,%u)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_BAD_PROVIDER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptLocal = ConnLocal();
	if (!ptLocal)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
	{
		if (ptConn->bPlayerId != SNET_NOPLAYER && ptConn->awSendSeqs[2] == ptLocal->awSendSeqs[2])
			SNetMsgSend(ptConn, 2, 0, pData, dwBytes);
	}
	SNetMsgSend(ptLocal, 2, 0, pData, dwBytes);
	InterlockedIncrement((LONG *)&sgaSNetCounters[4].dwValue);
	s_api_critsect.Leave(TRUE);
	SetEvent(sghSNetEvent);
	return TRUE;

}

BOOL __stdcall SNetSetBasePlayer(DWORD dwBasePlayer)
{
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSetBasePlayer(%u)");
	sgdwSNetBasePlayer = dwBasePlayer;
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetSetGameMode(DWORD dwGameMode)
{
	CONNREC *ptLocal;
	CONNREC *ptConn;

	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetSetGameMode(0x%08x)");
	if (!sgptSNetSpi)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (sgbSNetPlayerId == SNET_NOPLAYER)
	{
		SErrSetLastError(SNET_ERR_NOGAME);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	ptLocal = ConnLocal();
	if (!ptLocal || !ptLocal->dwOwnerFlag)
	{
		SErrSetLastError(ERROR_NOT_OWNER);
		SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
		s_api_critsect.Leave(TRUE);
		return FALSE;
	}
	if (dwGameMode != s_game_gamemode)
	{
		s_game_gamemode = dwGameMode;
		for (ptConn = sgtPeers.Head(); ptConn; ptConn = ptConn->Next())
		{
			if (ptConn->bPlayerId != SNET_NOPLAYER)
				SNetMsgSend(ptConn, 0, 14, &s_game_gamemode, sizeof(s_game_gamemode));
		}
		if (!SNetStartAdvertising())
		{
			SNETTRACE(SNETTRACELOG, "  [fail: %08x]", SErrGetLastError());
			s_api_critsect.Leave(TRUE);
			return FALSE;
		}
	}
	s_api_critsect.Leave(TRUE);
	return TRUE;
}

BOOL __stdcall SNetUnregisterEventHandler(DWORD dwEvent, PFNEVTHANDLER pfnHandler)
{
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pfnHandler);
	VALIDATEEND;
	s_api_critsect.Enter(TRUE);
	SNETTRACE(SNETTRACELOG, "SNetUnregisterEventHandler(%u,0x%08x)");
	fResult = SEvtUnregisterHandler(SNET_KEY, 1, dwEvent, pfnHandler);
	s_api_critsect.Leave(TRUE);
	if (!fResult)
		SErrSetLastError(SNET_ERR_NOHANDLER);
	return fResult;
}
