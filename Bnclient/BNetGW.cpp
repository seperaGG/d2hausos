#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2BNClient\\BNetGW.cpp"
#define BNGATEWAYACCESS_API __declspec(dllexport)
#include "Bnclient.h"
#include "Macros.h"
#include "Storm.h"
#include <stdlib.h>

#define ENTRIES_PER_GATEWAY		3

BNGatewayAccess gtGateways;

void __stdcall BNGatewayAccess::Load()
{
	char *p;
	char *pszEnd;
	int count;
	int nBytes;
	int nLength;

	if (regionList)
		return;
	nGateways = 0;
	nGateway = 0;
	realmsList = NULL;
	regionList = NULL;
	regionListSize = 0;
	regionListVersion = 0;
	cNone = 0;
	GetBattlenetRealmsList();
	GetBattlenetGatewayList();
	if (regionList && regionListVersion < BASE_REGIONLIST_VERSION)
	{
		BnclientLogPrintf("Obsolete gateway list (%d) - autodeleting", regionListVersion);
		fChosen = FALSE;
		Unload();
		SRegDeleteValue("Configuration", "Diablo II Battle.net gateways", 2);
	}
	if (!regionList)
		WriteDefaultGatewayList();
#line 77
	D2ASSERT(regionListVersion >= BASE_REGIONLIST_VERSION);

	p = regionList;
	count = -2;
	for (nBytes = 0; nBytes < regionListSize; nBytes += nLength)
	{
		nLength = SStrLen(p) + 1;
		p += nLength;
		count++;
	}
	count--;
#line 94
	D2ASSERT((count % ENTRIES_PER_GATEWAY) == 0);
	nGateways = count / ENTRIES_PER_GATEWAY;
	p = regionList;
	p += SStrLen(p) + 1;
	nGateway = (int)strtoul(p, &pszEnd, 10);
	fChosen = FALSE;
	if (nGateway < 1 || nGateway > nGateways)
	{
		BnclientLogPrintf("Auto-picking gateway based on GMT");
		PickClosestZone(GetSystemTimeZone());
	}
}

int BNGatewayAccess::GetSystemTimeZone()
{
	TIME_ZONE_INFORMATION tZone;
	LANGID wLangId;

	SMemZero(&tZone, sizeof(tZone));
	GetTimeZoneInformation(&tZone);
	wLangId = GetUserDefaultLangID();
	if (PRIMARYLANGID(wLangId) == LANG_ENGLISH && SUBLANGID(wLangId) == SUBLANG_ENGLISH_AUS)
		tZone.Bias = 480;
	return tZone.Bias;
}

void BNGatewayAccess::PickClosestZone(int nBias)
{
	int nHours;
	int nMinutes;
	int nBest;
	int nBestDistance;
	int nDistance;
	int nZone;
	int i;

	BnclientLogControl(2, 4);
	nMinutes = nBias % 60;
	nHours = nBias / 60;
	BnclientLogPrintf("Find gateway closest to %02d.%02d", nHours, nMinutes);
	nBest = 1;
	nBestDistance = 23 * 60;
	for (i = 1; i <= nGateways; i++)
	{
		nDistance = abs(GMT(i) * 60 - nBias);
		if (nDistance < nBestDistance)
		{
			nBestDistance = nDistance;
			nBest = i;
		}
	}
	nZone = GMT(nBest);
	BnclientLogPrintf("Gateway %d (%s at GMT %02d) is closest to %02d.%02d", nBest, DNS(nBest), nZone, nHours, nMinutes);
	BnclientLogControl(2, -4);
	SetCurGateway(nBest);
}

void __stdcall BNGatewayAccess::Unload()
{
	char *p, *pList;
	const char *pszValue;

	if (fChosen && regionList)
	{
		BnclientLogPrintf("Recording gateway list selection");
		pList = regionList; p = pList; p += SStrLen(p) + 1;
		p[0] = (char)('0' + nGateway / 10);
		p[1] = (char)('0' + nGateway % 10);
		pszValue = fOverride ? "Override Battle.net gateways" : "Diablo II Battle.net gateways";
#line 171
		D2ASSERT(regionList[regionListSize-1] == 0 && regionList[regionListSize-2] == 0);
		SRegSaveData("Configuration", pszValue, 130, regionList, regionListSize);
	}
	if (regionList)
	{
#line 184
		SMemFree(regionList, D2_THIS_FILE, __LINE__, 0);
		regionList = NULL;
		regionListSize = 0;
	}
	if (realmsList)
	{
#line 190
		SMemFree(realmsList, D2_THIS_FILE, __LINE__, 0);
		realmsList = NULL;
	}
}

char * BNGatewayAccess::Nth(int nGateway)
{
	char *p;
	int nText;
	int nBytes;
	int nLength;

	if (!regionList || nGateway < 1 || nGateway > nGateways)
		return &cNone;
	p = regionList;
	nBytes = 0;
	for (nText = 1; nText < ENTRIES_PER_GATEWAY * nGateway && nBytes < regionListSize; nText++)
	{
		nLength = SStrLen(p) + 1;
		p += nLength;
		nBytes += nLength;
	}
	if (nBytes >= regionListSize || nText > ENTRIES_PER_GATEWAY * nGateway)
		return &cNone;
	return p;
}

char * __stdcall BNGatewayAccess::DNS(int nGateway)
{
	return Nth(nGateway);
}

int __stdcall BNGatewayAccess::GMT(int nGateway)
{
	char *p;
	char *pszEnd;

	p = Nth(nGateway);
	if (*p)
		p += SStrLen(p) + 1;
	return strtol(p, &pszEnd, 10);
}

char * __stdcall BNGatewayAccess::Name(int nGateway)
{
	char *p;

	p = Nth(nGateway);
	if (*p)
		p += SStrLen(p) + 1;
	if (*p)
		p += SStrLen(p) + 1;
	return p;
}

char * __stdcall BNGatewayAccess::Realm(int nGateway)
{
	char *pszDns;
	char *p;

	pszDns = DNS(nGateway);
	p = realmsList;
	while (*p)
	{
		if (!SStrCmpI(p, pszDns, 0x7fffffff))
			return p + SStrLen(p) + 1;
		p += SStrLen(p) + 1;
		if (*p)
			p += SStrLen(p) + 1;
	}
	return "";
}

void __stdcall BNGatewayAccess::SetCurGateway(int nGateway)
{
	if (!regionList || nGateway < 1 || nGateway > nGateways)
		return;
	if (nGateway > 99)
		nGateway = 99;
	this->nGateway = nGateway;
	fChosen = TRUE;
}

void BNGatewayAccess::GetGatewayList(const char *pszValue)
{
	DWORD dwBytes;
	char *pszEnd;

#line 312
	D2ASSERT(regionList == NULL);
	dwBytes = 0;
	if (!SRegLoadData("Configuration", pszValue, 130, 0, 0, &dwBytes) || !dwBytes)
		return;
	regionListSize = dwBytes;
#line 328
	regionList = (char *)SMemAlloc(dwBytes, D2_THIS_FILE, __LINE__, 0);
	if (!SRegLoadData("Configuration", pszValue, 130, regionList, regionListSize, 0))
	{
#line 336
		SMemFree(regionList, D2_THIS_FILE, __LINE__, 0);
		regionList = NULL;
		regionListSize = 0;
	}
	regionListVersion = 0;
	if (regionList)
	{
		pszEnd = regionList;
		regionListVersion = strtoul(regionList, &pszEnd, 10);
		if (regionList == pszEnd)
			regionListVersion = 0;
	}
}

void BNGatewayAccess::GetBattlenetGatewayList()
{
	fOverride = FALSE;
	GetGatewayList("Override Battle.net gateways");
	if (regionList)
	{
		fOverride = TRUE;
		return;
	}
	GetGatewayList("Diablo II Battle.net gateways");
}

void BNGatewayAccess::GetBattlenetRealmsList()
{
	DWORD dwSize;
	BOOL loaded;

	dwSize = 0;
	loaded = SFileLoadFile("Data\\Global\\Realms.bin", (void **)&realmsList, &dwSize, 0, NULL);
#line 378
	D2ASSERT(loaded);
}

void BNGatewayAccess::WriteDefaultGatewayList()
{
	char *pszIni;
	DWORD dwSize;
	BOOL loaded;

	BnclientLogPrintf("Writing default gateway list");
	dwSize = 0;
	loaded = SFileLoadFile("DATA\\GLOBAL\\gateways.txt", (void **)&pszIni, &dwSize, 0, NULL);
#line 440
	D2ASSERT(loaded);
	if (pszIni)
		UpdateGatewaysFromIni(pszIni);
}

char * BNGatewayAccess::SkipToEOL(char *p, char *pEnd)
{
	while (p < pEnd && *p && *p != '\r' && *p != '\n')
		p++;
	return p;
}

char * BNGatewayAccess::SkipEOL(char *p, char *pEnd)
{
	while (p < pEnd && *p && (*p == '\r' || *p == '\n'))
		p++;
	return p;
}

char * BNGatewayAccess::FindSection(char *pszText, char *pszName)
{
	char *p;
	int nText;
	int nName;

	nText = strlen(pszText);
	nName = strlen(pszName);
	p = pszText;
	while (*p)
	{
		while (*p && *p != '[')
			p++;
#line 517
		D2ASSERT(*p != 0);
		if (_strnicmp(p + 1, pszName, nName))
			p += nName;
		else
			return SkipEOL(SkipToEOL(p + nName + 2, pszText + nText), pszText + nText);
	}
	return NULL;
}

char * BNGatewayAccess::FindKey(char *pszText, char *pszKey)
{
	char *p;
	int nText;
	int nKey;

	nText = strlen(pszText);
	nKey = strlen(pszKey);
	p = pszText;
	while (*p)
	{
		if (*p == ']')
			break;
		if (!_strnicmp(p, pszKey, nKey))
			return p + nKey + 1;
		p = SkipEOL(SkipToEOL(p, pszText + nText), pszText + nText);
	}
	return NULL;
}

void __stdcall BNGatewayAccess::UpdateGatewaysFromIni(char *pszIni)
{
	char *pszEnd;
	char *versHdr;
	char *vers;
	char *pszNumberEnd;
	char *buffer;
	char *curr;
	char *pszSection;
	char *pszLine;
	char *pszHost;
	char *pszServer;
	char *pszValue;
	char szKey[16];
	DWORD dwVersion;
	int bufferlength;
	int nBias;
	int nLength;
	int i;

	pszEnd = pszIni + strlen(pszIni);
	versHdr = FindSection(pszIni, "Server List Version");
#line 566
	D2ASSERT(versHdr);
	vers = FindKey(versHdr, "VER");
#line 571
	D2ASSERT(vers);
	pszNumberEnd = vers;
	dwVersion = strtoul(vers, &pszNumberEnd, 10);
	if (dwVersion > regionListVersion)
	{
		BnclientLogPrintf("Parsing new gateway list (version %d)", dwVersion);
		nBias = regionList ? GMT(CurGateway()) * 60 : GetSystemTimeZone();
		fChosen = FALSE;
		Unload();
		fOverride = FALSE;
		fChosen = TRUE;
		regionListVersion = dwVersion;
		bufferlength = 2 * strlen(pszIni);
#line 598
		buffer = (char *)SMemAlloc(bufferlength, D2_THIS_FILE, __LINE__, 0);
		sprintf(buffer, "%d", dwVersion);
		curr = buffer + SStrLen(buffer) + 1;
		*curr++ = '0';
		*curr++ = '0';
		*curr++ = 0;
		pszSection = FindSection(pszIni, "Server Gateways");
		for (i = 1; ; i++)
		{
			sprintf(szKey, "%d", i);
			pszLine = FindKey(pszSection, szKey);
			if (!pszLine)
				break;
			nLength = SkipToEOL(pszLine, pszEnd) - pszLine;
			SStrCopy(curr, pszLine, nLength + 1);
			pszHost = curr;
			pszServer = FindSection(pszIni, pszHost);
			if (!pszServer)
				continue;
			curr += nLength + 1;
			pszValue = FindKey(pszServer, "ZONE");
			if (pszValue)
			{
				nLength = SkipToEOL(pszValue, pszEnd) - pszValue;
				SStrCopy(curr, pszValue, nLength + 1);
			}
			else
			{
				nLength = 1;
				SStrCopy(curr, "0", 2);
			}
			curr += nLength + 1;
			pszValue = FindKey(pszServer, "ENU");
			if (pszValue)
			{
				nLength = SkipToEOL(pszValue, pszEnd) - pszValue;
				SStrCopy(curr, pszValue, nLength + 1);
			}
			else
			{
				nLength = strlen(pszHost);
				SStrCopy(curr, pszHost, nLength + 1);
			}
			curr += nLength + 1;
		}
		*curr++ = 0;
#line 677
		D2ASSERT(curr - buffer < bufferlength);
		bufferlength = curr - buffer;
#line 679
		D2ASSERT(buffer[bufferlength-1] == 0 && buffer[bufferlength-2] == 0);
		regionList = buffer;
		regionListSize = bufferlength;
		PickClosestZone(nBias);
		Unload();
		Load();
	}
}
