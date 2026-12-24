#include "Bnclient.h"
#include "Storm.h"

#define BNETLOG_FILE		"BnetLog.txt"

INIT_PARAMS *gptInitParams = NULL;

void __fastcall BnclientSetParams(INIT_PARAMS *ptParams)
{
	gptInitParams = ptParams;
}

class BNLOG
{
public:
	DWORD	m_dwLog;
	BNLOG() { SLogCreate(BNETLOG_FILE, 0, &m_dwLog); }
	~BNLOG() { SLogClose(m_dwLog); }
};
static BNLOG sgtLog;
static BNLOCK sgtLogLock;
static HINSTANCE sghInstance = 0;

static BNCLIENTINTERFACE sgtInterface =
{
	BnclientSetParams,
	BnConnectConnect,
	BnConnectLogin,
	BnConnectLoginResult,
	BnConnectDisconnect,
	BnSendChatLine,
	BnConnectGetName,
	BnSendJoinChannel,
	BnSendRequestChannelList,
	BnMessQueuePop,
	BnMessQueueGetError,
	BnDownloadRequestFile,
	BnSendAdvertisementRequest,
	BnSendCreateGame,
	BnSendRequestGameList,
	BnSendProductAndTwoTexts,
	BnSendRequestRealmList,
	BnSendRequestRealmLogon,
	BnDownloadApplyPatch,
	BnDownloadGetProgress,
	BnDownloadPatch,
	BnConnectEnterChat,
	BnConnectLeaveChannel,
	BnConnectZero,
	BnConnectCreateAccount,
	BnConnectCreateAccountResult,
	BnSendRequestCharacterList,
	BnSendCreateCharacter,
	BnSendSelectCharacter,
	BnConnectIsConnected,
	BnSendDwordAndFlag,
	BnDownloadCancel,
	BnSendWriteUserData,
	BnSendReadUserData,
	BattleReadUserData,
	BnConnectGetStage,
	BnclientLogPrintf,
	BnclientLogControl,
	BnSendGetCreateGameResult,
	BnSendBareMessage,
	BnMessQueueCheckCDKey,
	BnConnectGetGateways,
	BnConnectChangePassword,
	BnConnectChangePasswordResult,
	BnSendQueryAdUrl,
};

BOOL __cdecl BnclientLogControl(int nWhat, ...)
{
	BOOL fResult;
	va_list pArgs;

	fResult = FALSE;
	sgtLogLock.Enter();
	if (nWhat == 1)
	{
		SLogClose(sgtLog.m_dwLog);
		if (&sgtLog.m_dwLog)
			SLogCreate(BNETLOG_FILE, 0, &sgtLog.m_dwLog);
		fResult = TRUE;
	}
	else if (nWhat == 2)
	{
		va_start(pArgs, nWhat);
		SLogAddIndent(sgtLog.m_dwLog, va_arg(pArgs, int));
		va_end(pArgs);
	}
	sgtLogLock.Leave();
	return fResult;
}

void __cdecl BnclientLogPrintf(const char *pszFormat, ...)
{
	char szLine[512];
	va_list pArgs;

	sgtLogLock.Enter();
	va_start(pArgs, pszFormat);
	_vsnprintf(szLine, sizeof(szLine), pszFormat, pArgs);
	va_end(pArgs);
	szLine[sizeof(szLine) - 1] = 0;
	SLogWrite(sgtLog.m_dwLog, szLine);
	sgtLogLock.Leave();
}

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);

BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
		BnMessQueueInit();
		break;
	case DLL_PROCESS_DETACH:
		BnMessQueueDestroy();
		break;
	}
	sghInstance = hInstance;
	return TRUE;

}

BNCLIENTINTERFACE * __cdecl QueryInterface(void)
{
	return &sgtInterface;
}
