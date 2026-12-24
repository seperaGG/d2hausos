#include "Bnclient.h"
#include "StormImports.h"

static DWORD sgdwCdKeyToken;
static const signed char sgacKeyDigits[256] =
{
#include "BnCDKeyDigits.inc"
};
#line 24

struct BNMSG36
{
 	DWORD		dwCDKeyLoadState;
 	DWORD		dwKeyLength;
 	DWORD		dwProduct;
 	DWORD		dwValue1;
 	DWORD		dwNonce;
 	DWORD		dwToken;
 	BYTE		abHash[20];
 	char		szName[128];
};

struct BNHASH36
{
 	DWORD		dwToken;
 	DWORD		dwNonce;
 	DWORD		dwProduct;
 	DWORD		dwValue1;
 	DWORD		dwValue2;
};

static BOOL __fastcall BnCDKeyDecode(const char *pszKey, DWORD *pdwProduct, DWORD *pdwValue1, DWORD *pdwValue2);

BOOL __fastcall BnMessQueueSendCDKey(void)
{
	BNHASH36 tHashed;
	BNMSG36 tMessage;
	const char *pszName;
	const char *pszKey;
	DWORD dwLoadState;
	BOOL fSent;

	GridLoadCDKey();
	pszName = GridGetOwner();
	pszKey = GridGetCDKey();
	dwLoadState = GridGetCDKeyLoadState();
	sgdwCdKeyToken += time(NULL);
	sgdwCdKeyToken += GetTickCount();
	tHashed.dwToken = sgdwCdKeyToken;
	tHashed.dwNonce = BnMessQueueGetNonce();
	if (!BnCDKeyDecode(pszKey, &tHashed.dwProduct, &tHashed.dwValue1, &tHashed.dwValue2))
		fSent = FALSE;
	else
	{
		tMessage.dwCDKeyLoadState = dwLoadState;
		tMessage.dwKeyLength = SStrLen(pszKey);
		tMessage.dwProduct = tHashed.dwProduct;
		tMessage.dwValue1 = tHashed.dwValue1;
		tMessage.dwNonce = tHashed.dwNonce;
		tMessage.dwToken = tHashed.dwToken;
		GridHash(tMessage.abHash, &tHashed, sizeof(tHashed));
		fSent = BnConnectSend(54, &tMessage, SStrCopy(tMessage.szName, pszName, sizeof(tMessage.szName)) + offsetof(BNMSG36, szName) + 1) != 0;
	}
	GridFreeCDKey();
	if (!fSent)
		BnMessQueueForceReason(3);
	return fSent;
}

static BOOL __fastcall BnCDKeyDecode(const char *pszKey, DWORD *pdwProduct, DWORD *pdwValue1, DWORD *pdwValue2)
{
	char szKey[32];
	DWORD dwChecksum;
	DWORD dwBit;
	DWORD dwFold;
	DWORD dwPair;
	DWORD dwDigit;
	DWORD dwMask;
	DWORD i;
	int n;
	int j;
	char c;

	*pdwProduct = 0;
	*pdwValue1 = 0;
	*pdwValue2 = 0;
	if (!pszKey)
		return FALSE;
	SStrCopy(szKey, pszKey, sizeof(szKey));
	dwChecksum = 0;
	dwBit = 1;
	for (i = 0; i < 16; i += 2)
	{
		dwPair = sgacKeyDigits[(BYTE)szKey[i]] * 24 + sgacKeyDigits[(BYTE)szKey[i + 1]];
		if (dwPair >= 256)
		{
			dwPair -= 256;
			dwChecksum |= dwBit;
		}
		dwDigit = dwPair >> 4 & 15;
		szKey[i] = (char)(dwDigit >= 10 ? dwDigit + 'A' - 10 : dwDigit + '0');
		dwDigit = dwPair & 15;
		szKey[i + 1] = (char)(dwDigit >= 10 ? dwDigit + 'A' - 10 : dwDigit + '0');
		dwBit <<= 1;
	}
	dwFold = 3;
	for (i = 0; i < 16; i++)
	{
		c = (char)tolower(szKey[i]);
		dwFold += dwFold * 2 ^ (c >= 'a' ? c - 'a' + 10 : c - '0');
	}
	if ((dwFold & 255) != dwChecksum)
		return FALSE;
	for (n = 15; n >= 0; n--)
	{
		j = (n + 7) & 15;
		c = szKey[n];
		szKey[n] = szKey[j];
		szKey[j] = c;
	}
	dwMask = 330078017;
	for (n = 15; n >= 0; n--)
	{
		szKey[n] = (char)toupper(szKey[n]);
		if (szKey[n] <= '7')
		{
			szKey[n] = (char)((dwMask & 7) ^ szKey[n]);
			dwMask >>= 3;
		}
		else if (szKey[n] < 'A')
			szKey[n] = (char)((n & 1) ^ szKey[n]);
	}
	{
		char szProduct[3];
		char szValue1[7];
		char szValue2[9];

		SStrCopy(szProduct, szKey, sizeof(szProduct));
		SStrCopy(szValue1, szKey + 2, sizeof(szValue1));
		SStrCopy(szValue2, szKey + 8, sizeof(szValue2));
		*pdwProduct = strtoul(szProduct, NULL, 16);
		*pdwValue1 = strtoul(szValue1, NULL, 16);
		*pdwValue2 = strtoul(szValue2, NULL, 16);
	}
	return TRUE;
}

BOOL __fastcall BnMessQueueCheckCDKey(void)
{
	DWORD dwProduct;
	DWORD dwValue1;
	DWORD dwValue2;
	const char *pszKey;
	BOOL fValid;

	GridLoadCDKey();
	pszKey = GridGetCDKey();
	fValid = BnCDKeyDecode(pszKey, &dwProduct, &dwValue1, &dwValue2);
	GridFreeCDKey();
	return fValid;
}
