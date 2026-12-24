#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SCMD.CPP"
#include "Storm.h"
#include "StormTpl.h"

#define CMD_KIND 196608
#define CMD_KIND_FLAG 0
#define CMD_KIND_NUMBER 65536
#define CMD_KIND_STRING 131072
#define CMD_ARG 50331648
#define CMD_ARG_OPTIONAL 16777216
#define CMD_ARG_REQUIRED 33554432
#define CMD_FLAG_INVERT 1
#define CMD_FLAG_CASE 256

#define CMD_ERROR_INVALID 0x85100065
#define CMD_ERROR_SYNTAX 0x8510006D

struct CMDDEF;

struct CMDPARAMS
{
	DWORD dwFlags;
	DWORD dwId;
	const char *pszName;
	void *pVariable;
	DWORD dwBits;
	DWORD dwMask;
	DWORD dwValue;
};

typedef BOOL(__stdcall *PFNCMDCALLBACK)(CMDPARAMS *ptParams, const char *pszValue);

struct CMDDEF : TSLinkedNode<CMDDEF>
{
	DWORD dwFlags;
	DWORD dwId;
	char szName[16];
	int nNameLength;
	DWORD dwBits;
	DWORD dwMask;
	void *pVariable;
	DWORD dwVariableSize;
	PFNCMDCALLBACK pfnCallback;
	BOOL fSet;
	DWORD dwValue;
};

struct CMDPARSE
{
	CMDDEF *ptDef;
	char szName[16];
	int nNameLength;
};

struct CMDERROR
{
	DWORD dwError;
	const char *pszArgument;
	const char *pszText;
};

typedef BOOL(__stdcall *PFNCMDEXTRA)(const char *pszArgument);
typedef BOOL(__stdcall *PFNCMDERROR)(CMDERROR *ptError);

struct CMDARG
{
	DWORD dwFlags;
	DWORD dwId;
	const char *pszName;
	PFNCMDCALLBACK pfnCallback;
};

typedef char CMDEMPTY[4];

static BOOL sgfCmdOptionalArg = FALSE;
static CMDEMPTY sgszCmdNoArgument = {0};
static char sgszCmdNoName[4] = {0};

#define SMEM_ZERO 8

static const char *const sgapszCmdErrors[3] =
	{
		"Invalid argument: %s",
		"The syntax of the command is incorrect.",
		"Unable to open response file: %s",
};

BOOL __stdcall SCmdProcess(const char *pszCommandLine, BOOL fSkipFirst, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError);
static void __fastcall SCmdError(PFNCMDERROR pfnError, DWORD dwError, const char *pszArgument);
static BOOL __fastcall SCmdParseString(const char **ppszString, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError);
static BOOL __fastcall SCmdProcessToken(const char *pszToken, BOOL fQuoted, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError);
static BOOL __fastcall SCmdSetValue(CMDDEF *ptDef, const char *pszValue, int *pnUsed);
static void __fastcall SCmdSetFlag(CMDDEF *ptDef, const char *pszValue, int *pnUsed);
static void __fastcall SCmdSetNumber(CMDDEF *ptDef, const char *pszValue, int *pnUsed);
static void __fastcall SCmdSetString(CMDDEF *ptDef, const char *pszValue, int *pnUsed);
static BOOL __fastcall SCmdApplyValue(const char *pszValue, CMDPARSE *ptParse, int *pnUsed);
static CMDDEF *__fastcall SCmdFindOption(const char *pszName, CMDDEF *ptDef, int nMinLength);
static BOOL __fastcall SCmdResponseFile(const char *pszFile, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError);
static BOOL __fastcall SCmdParseOption(const char *pszOption, CMDPARSE *ptParse, PFNCMDERROR pfnError);

typedef TSList<CMDDEF, TSGetLink<CMDDEF> > CMDLIST;

static inline CMDDEF *SCmdHead(CMDLIST *ptList)
{
	return ptList->Head();
}

static inline CMDDEF *SCmdNextOf(CMDDEF *ptDef)
{
	return ptDef->m_link.Next();
}

static CMDLIST sgtCmdArgList;

static CMDLIST sgtCmdOptions;

static inline CMDLIST *SCmdList(int nList)
{
	return nList ? &sgtCmdOptions : &sgtCmdArgList;
}

BOOL __stdcall SCmdIsArgumentSet(DWORD dwId)
{
	CMDDEF *ptDef;
	CMDLIST *ptList;
	int nList;
	int nFirst;

	for (nList = 0; nList <= 1; nList++)
	{
		ptList = nList ? &sgtCmdOptions : &sgtCmdArgList;
		nFirst = StormMax((int)ptList->m_terminator.m_next, 0);
		for (ptDef = (CMDDEF *)nFirst; (INT_PTR)ptDef > 0; ptDef = (nList ? &sgtCmdOptions : &sgtCmdArgList)->LinkNext(ptDef))
			if (ptDef->dwId == dwId)
				return ptDef->fSet;
	}
	return FALSE;
}

BOOL __fastcall SCmdDestroy(void)
{
	CMDDEF *ptDef;
	CMDLIST *ptList;
	int nList;
	int nFirst;

	for (nList = 0; nList <= 1; nList++)
	{
		ptList = SCmdList(nList);
		nFirst = StormMax((int)ptList->m_terminator.m_next, 0);
		for (ptDef = (CMDDEF *)nFirst; (INT_PTR)ptDef > 0; ptDef = (SCmdList(nList))->LinkNext(ptDef))
			if ((ptDef->dwFlags & CMD_KIND) == CMD_KIND_STRING && ptDef->dwValue)
			{
#line 530
				SMemFree((void *)ptDef->dwValue, D2_THIS_FILE, __LINE__, 0);
				ptDef->dwValue = 0;
			}
	}
	sgtCmdArgList.DeleteAll();
	sgtCmdOptions.DeleteAll();
	sgfCmdOptionalArg = FALSE;
	return TRUE;
}

BOOL __stdcall SCmdGetBool(DWORD dwId)
{
	return SCmdGetNum(dwId) != 0;
}

DWORD __stdcall SCmdGetNum(DWORD dwId)
{
	CMDDEF *ptDef;
	CMDLIST *ptList;
	int nList;
	int nFirst;

	for (nList = 0; nList <= 1; nList++)
	{
		ptList = nList ? &sgtCmdOptions : &sgtCmdArgList;
		nFirst = StormMax((int)ptList->m_terminator.m_next, 0);
		for (ptDef = (CMDDEF *)nFirst; (INT_PTR)ptDef > 0; ptDef = (nList ? &sgtCmdOptions : &sgtCmdArgList)->LinkNext(ptDef))
			if (ptDef->dwId == dwId)
				return ptDef->dwValue;
	}
	return 0;
}

BOOL __stdcall SCmdGetString(DWORD dwId, char *pszBuffer, DWORD dwBufferChars)
{
	CMDDEF *ptDef;
	CMDLIST *ptList;
	int nList;
	int nFirst;

	if (pszBuffer)
		*pszBuffer = 0;
	VALIDATEBEGIN;
	VALIDATE(pszBuffer);
	VALIDATE(dwBufferChars);
	VALIDATEEND;
	for (nList = 0; nList <= 1; nList++)
	{
		ptList = nList ? &sgtCmdOptions : &sgtCmdArgList;
		nFirst = StormMax((int)ptList->m_terminator.m_next, 0);
		for (ptDef = (CMDDEF *)nFirst; (INT_PTR)ptDef > 0; ptDef = (nList ? &sgtCmdOptions : &sgtCmdArgList)->LinkNext(ptDef))
			if (ptDef->dwId == dwId)
			{
				if (ptDef->dwValue)
					SStrCopy(pszBuffer, (const char *)ptDef->dwValue, dwBufferChars);
				return TRUE;
			}
	}
	return FALSE;
}

BOOL __stdcall SCmdProcess(const char *pszCommandLine, BOOL fSkipFirst, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError)
{
	CMDPARSE tParse;
	CMDDEF *ptArg;
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pszCommandLine);
	VALIDATEEND;
	if (fSkipFirst)
		SStrTokenize(&pszCommandLine, NULL, 0, " ,;\"\t\n\r\x1A", NULL);
	SMemZero(&tParse, sizeof(tParse));
	ptArg = SCmdHead(&sgtCmdArgList);
	if (!SCmdParseString(&pszCommandLine, &tParse, &ptArg, pfnExtra, pfnError))
		return FALSE;
	fResult = TRUE;
	while (ptArg && fResult)
	{
		if ((ptArg->dwFlags & CMD_ARG) == CMD_ARG_REQUIRED)
			fResult = FALSE;
		else
			ptArg = SCmdNextOf(ptArg);
	}
	if (pfnError && !fResult)
		SCmdError(pfnError, CMD_ERROR_SYNTAX, sgszCmdNoArgument);
	return fResult;
}

static void __fastcall SCmdError(PFNCMDERROR pfnError, DWORD dwError, const char *pszArgument)
{
	CMDERROR tError;
	char szFormat[256];
	char szText[256];
	int nIndex;
	UINT uId;

	switch (dwError)
	{
	case ERROR_OPEN_FAILED:
		nIndex = 2;
		uId = 20995;
		break;
	case CMD_ERROR_INVALID:
		nIndex = 0;
		uId = 20993;
		break;
	case CMD_ERROR_SYNTAX:
		nIndex = 1;
		uId = 20994;
		break;
	default:
		return;
	}
	szFormat[0] = 0;
	LoadStringA(StormGetInstance(), uId, szFormat, sizeof(szFormat));
	if (!szFormat[0])
		SStrCopy(szFormat, sgapszCmdErrors[nIndex], sizeof(szFormat));
	if (strstr(szFormat, "%s"))
		wsprintfA(szText, szFormat, pszArgument);
	else
		SStrCopy(szText, szFormat, sizeof(szText));
	if (szText[0])
		SStrAppend(szText, "\n", sizeof(szText));
	SErrSetLastError(dwError);
	tError.dwError = dwError;
	tError.pszArgument = pszArgument;
	tError.pszText = szText;
	pfnError(&tError);
}

static BOOL __fastcall SCmdParseString(const char **ppszString, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError)
{
	const char *pszScan;
	BOOL fQuoted;
	char szToken[256];

	if (**ppszString)
	{
		do
		{
			pszScan = *ppszString;
			fQuoted = FALSE;
			SStrTokenize(&pszScan, szToken, sizeof(szToken), " ,;\"\t\n\r\x1A", &fQuoted);
			if (szToken[0] && !SCmdProcessToken(szToken, fQuoted, ptParse, pptArg, pfnExtra, pfnError))
				break;
			*ppszString = pszScan;
		} while (*pszScan);
	}
	return **ppszString == 0;
}

static BOOL __fastcall SCmdProcessToken(const char *pszToken, BOOL fQuoted, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError)
{
	if (*pszToken == '@' && !fQuoted)
		return SCmdResponseFile(pszToken + 1, ptParse, pptArg, pfnExtra, pfnError);
	if (SStrChr("-/", *pszToken) && !fQuoted)
	{
		ptParse->ptDef = NULL;
		return SCmdParseOption(pszToken + 1, ptParse, pfnError);
	}
	if (ptParse->ptDef)
	{
		int nUsed;
		return SCmdApplyValue(pszToken, ptParse, &nUsed);
	}
	if (*pptArg)
	{
		int nUsed;

		if (!SCmdSetValue(*pptArg, pszToken, &nUsed))
			return FALSE;
		*pptArg = SCmdNextOf(*pptArg);
		return TRUE;
	}
	if (pfnExtra)
		return pfnExtra(pszToken);
	if (pfnError)
		SCmdError(pfnError, CMD_ERROR_INVALID, pszToken);
	return FALSE;
}

static BOOL __fastcall SCmdSetValue(CMDDEF *ptDef, const char *pszValue, int *pnUsed)
{
	CMDPARAMS tParams;
	CMDDEF *ptOther;
	CMDLIST *ptList;
	int nList;
	int nFirst;

	*pnUsed = 0;
	switch (ptDef->dwFlags & CMD_KIND)
	{
	case CMD_KIND_FLAG:
		SCmdSetFlag(ptDef, pszValue, pnUsed);
		break;
	case CMD_KIND_NUMBER:
		SCmdSetNumber(ptDef, pszValue, pnUsed);
		break;
	case CMD_KIND_STRING:
		SCmdSetString(ptDef, pszValue, pnUsed);
		break;
	default:
		return FALSE;
	}
	ptDef->fSet = TRUE;
	if (ptDef->pfnCallback)
	{
		tParams.dwFlags = ptDef->dwFlags;
		tParams.dwId = ptDef->dwId;
		tParams.pszName = ptDef->szName;
		tParams.pVariable = ptDef->pVariable;
		tParams.dwBits = ptDef->dwBits;
		tParams.dwMask = ptDef->dwMask;
		tParams.dwValue = ptDef->dwValue;
		if (!ptDef->pfnCallback(&tParams, pszValue))
			return FALSE;
	}
	for (nList = 0; nList <= 1; nList++)
	{
		ptList = SCmdList(nList);
		nFirst = StormMax((int)ptList->m_terminator.m_next, 0);
		for (ptOther = (CMDDEF *)nFirst; (INT_PTR)ptOther > 0; ptOther = (SCmdList(nList))->LinkNext(ptOther))
			if (ptOther->dwId == ptDef->dwId && !((ptOther->dwFlags ^ ptDef->dwFlags) & CMD_KIND) && ptOther != ptDef)
			{
				ptOther->fSet = TRUE;
				if ((ptOther->dwFlags & CMD_KIND) == CMD_KIND_STRING)
				{
					if (ptOther->dwValue)
					{
#line 288
						SMemFree((void *)ptOther->dwValue, D2_THIS_FILE, __LINE__, 0);
					}
					ptOther->dwValue = (DWORD)SMemAlloc(SStrLen((const char *)ptDef->dwValue) + 1,
#line 289
						D2_THIS_FILE, __LINE__, 0);
					SStrCopy((char *)ptOther->dwValue, (const char *)ptDef->dwValue, 2147483647);
				}
				else
					ptOther->dwValue = ptDef->dwValue;
			}
	}
	return TRUE;
}

static void __fastcall SCmdSetFlag(CMDDEF *ptDef, const char *pszValue, int *pnUsed)
{
	BOOL fOn;

	if (*pszValue == '-')
	{
		*pnUsed = 1;
		fOn = FALSE;
	}
	else if (*pszValue == '+')
	{
		fOn = TRUE;
		*pnUsed = 1;
	}
	else if ((ptDef->dwFlags & CMD_FLAG_INVERT) == 1)
		fOn = FALSE;
	else
		fOn = TRUE;
	ptDef->dwValue &= ~ptDef->dwMask;
	if (fOn)
		ptDef->dwValue |= ptDef->dwBits;
	if (ptDef->pVariable)
	{
		*(DWORD *)ptDef->pVariable &= ~ptDef->dwMask;
		if (fOn)
			*(DWORD *)ptDef->pVariable |= ptDef->dwBits;
	}
}

static void __fastcall SCmdSetNumber(CMDDEF *ptDef, const char *pszValue, int *pnUsed)
{
	char *pszEnd;

	pszEnd = NULL;
	if ((ptDef->dwFlags & CMD_FLAG_INVERT) == 1)
		ptDef->dwValue = (DWORD)strtol(pszValue, &pszEnd, 0);
	else
		ptDef->dwValue = strtoul(pszValue, &pszEnd, 0);
	if (pszEnd)
		*pnUsed = (int)(pszEnd - pszValue);
	else
		*pnUsed = (int)SStrLen(pszValue);
	if (ptDef->pVariable)
		SMemCopy(ptDef->pVariable, &ptDef->dwValue, ptDef->dwVariableSize > 4 ? 4 : ptDef->dwVariableSize);
}

static void __fastcall SCmdSetString(CMDDEF *ptDef, const char *pszValue, int *pnUsed)
{
	*pnUsed = (int)SStrLen(pszValue);
	if (ptDef->dwValue)
	{
#line 139
		SMemFree((void *)ptDef->dwValue, D2_THIS_FILE, __LINE__, 0);
	}
#line 140
	ptDef->dwValue = (DWORD)SMemAlloc(SStrLen(pszValue) + 1, D2_THIS_FILE, __LINE__, 0);
	SStrCopy((char *)ptDef->dwValue, pszValue, 2147483647);
	if (ptDef->pVariable)
		SStrCopy((char *)ptDef->pVariable, pszValue, ptDef->dwVariableSize);
}

static BOOL __fastcall SCmdApplyValue(const char *pszValue, CMDPARSE *ptParse, int *pnUsed)
{
	CMDDEF *ptDef;
	int nUsed;

	*pnUsed = 0;
	ptDef = ptParse->ptDef;
	ptParse->ptDef = NULL;
	while (ptDef)
	{
		if (!SCmdSetValue(ptDef, pszValue, &nUsed))
			return FALSE;
		*pnUsed = StormMax(*pnUsed, nUsed);
		ptDef = SCmdFindOption(ptParse->szName, SCmdNextOf(ptDef), ptParse->nNameLength);
	}
	return TRUE;
}

static CMDDEF *__fastcall SCmdFindOption(const char *pszName, CMDDEF *ptDef, int nMinLength)
{
	CMDDEF *ptBest;
	int nLength;
	int nBest;

	nLength = (int)SStrLen(pszName);
	ptBest = NULL;
	nBest = nMinLength - 1;
	while (ptDef)
	{
		if (ptDef->nNameLength > nBest && ptDef->nNameLength <= nLength)
		{
			if ((ptDef->dwFlags & CMD_FLAG_CASE) ? !strncmp(ptDef->szName, pszName, ptDef->nNameLength) : !_strnicmp(ptDef->szName, pszName, ptDef->nNameLength))
			{
				nBest = ptDef->nNameLength;
				ptBest = ptDef;
			}
		}
		ptDef = SCmdNextOf(ptDef);
	}
	return ptBest;
}

static BOOL __fastcall SCmdResponseFile(const char *pszFile, CMDPARSE *ptParse, CMDDEF **pptArg, PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError)
{
	HANDLE hFile;
	DWORD dwSize;
	DWORD dwRead;
	char *pszBuffer;
	const char *pszScan;
	BOOL fResult;

	hFile = CreateFileA(pszFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		if (pfnError)
			SCmdError(pfnError, ERROR_OPEN_FAILED, pszFile);
		return FALSE;
	}
	dwSize = GetFileSize(hFile, NULL);
#line 339
	pszBuffer = (char *)SMemAlloc(dwSize + 1, D2_THIS_FILE, __LINE__, 0);
	ReadFile(hFile, pszBuffer, dwSize, &dwRead, NULL);
	CloseHandle(hFile);
	pszBuffer[dwRead] = 0;
	pszScan = pszBuffer;
	fResult = SCmdParseString(&pszScan, ptParse, pptArg, pfnExtra, pfnError);
#line 356
	SMemFree(pszBuffer, D2_THIS_FILE, __LINE__, 0);
	return fResult;
}

static BOOL __fastcall SCmdParseOption(const char *pszOption, CMDPARSE *ptParse, PFNCMDERROR pfnError)
{
	CMDDEF *ptDef;
	int nLength;
	int nPrefix;
	int nUsed;
	char szName[256];

	szName[0] = 0;
	while (*pszOption)
	{

		nLength = (int)SStrLen(pszOption);
		nPrefix = SStrLen(szName) < 1 ? 1 : (int)SStrLen(szName);
		ptDef = NULL;
		while (nPrefix--)
		{
			if (nLength + nPrefix < 256)
			{
				SStrCopy(&szName[nPrefix], pszOption, sizeof(szName));
				ptDef = SCmdFindOption(szName, SCmdHead(&sgtCmdOptions), 0);
				if (ptDef)
				{
					nPrefix = ptDef->nNameLength;
					szName[nPrefix] = 0;
					break;
				}
			}
		}
		if (!ptDef)
		{
			if (pfnError)
				SCmdError(pfnError, CMD_ERROR_INVALID, pszOption);
			return FALSE;
		}
		pszOption += nPrefix;
		while (SStrChr("=:", *pszOption))
			pszOption++;
		ptParse->ptDef = ptDef;
		ptParse->nNameLength = nPrefix;
		SStrCopy(ptParse->szName, szName, 2147483647);
		if (!*pszOption && (ptDef->dwFlags & CMD_KIND))
			break;
		if (!SCmdApplyValue(pszOption, ptParse, &nUsed))
			return FALSE;
		pszOption += nUsed;
	}
	return TRUE;
}

BOOL __stdcall SCmdProcessCommandLine(PFNCMDEXTRA pfnExtra, PFNCMDERROR pfnError)
{
	return SCmdProcess(GetCommandLineA(), TRUE, pfnExtra, pfnError);
}

BOOL __stdcall SCmdRegisterArgument(DWORD dwFlags, DWORD dwId, const char *pszName, void *pVariable, DWORD dwVariableSize, DWORD dwBits, DWORD dwMask, PFNCMDCALLBACK pfnCallback);

BOOL __stdcall SCmdRegisterArgList(const CMDARG *ptArgs, DWORD dwCount)
{
	DWORD i;

	VALIDATEBEGIN;
	VALIDATE(ptArgs);
	VALIDATEEND;
	for (i = 0; i < dwCount; ptArgs++, i++)
		if (!SCmdRegisterArgument(ptArgs->dwFlags, ptArgs->dwId, ptArgs->pszName, NULL, 0, 1, 0xFFFFFFFF, ptArgs->pfnCallback))
			return FALSE;
	return TRUE;
}

BOOL __stdcall SCmdRegisterArgument(DWORD dwFlags, DWORD dwId, const char *pszName, void *pVariable, DWORD dwVariableSize, DWORD dwBits, DWORD dwMask, PFNCMDCALLBACK pfnCallback)
{
	CMDDEF *ptDef;
	int nLength;

	if (!pszName)
		pszName = sgszCmdNoName;
	nLength = (int)SStrLen(pszName);
	VALIDATEBEGIN;
	VALIDATE(nLength < (int)sizeof(ptDef->szName));
	VALIDATE(!dwVariableSize || pVariable);
	VALIDATE((dwFlags & CMD_ARG) != CMD_ARG_REQUIRED || !sgfCmdOptionalArg);
	VALIDATE((dwFlags & CMD_ARG) || nLength > 0);
	VALIDATE((dwFlags & CMD_KIND) || !pVariable || dwVariableSize == sizeof(DWORD));
	VALIDATEEND;
	if (!(dwFlags & CMD_ARG))
		ptDef = sgtCmdOptions.NewNode(LINK_BEFORE, 0, 0);
	else
		ptDef = sgtCmdArgList.NewNode(LINK_BEFORE, 0, 0);
	SStrCopy(ptDef->szName, pszName, sizeof(ptDef->szName));
	ptDef->nNameLength = nLength;
	ptDef->dwFlags = dwFlags;
	ptDef->dwId = dwId;
	ptDef->pVariable = pVariable;
	ptDef->dwVariableSize = dwVariableSize;
	ptDef->dwBits = dwBits;
	ptDef->dwMask = dwMask;
	ptDef->pfnCallback = pfnCallback;
	if (!(dwFlags & CMD_KIND) && (dwFlags & CMD_FLAG_INVERT) == 1)
		ptDef->dwValue = dwBits;
	else
		ptDef->dwValue = 0;
	if ((dwFlags & CMD_ARG) == CMD_ARG_OPTIONAL)
		sgfCmdOptionalArg = TRUE;
	return TRUE;
}
