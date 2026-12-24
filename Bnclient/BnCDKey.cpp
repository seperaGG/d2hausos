#include "Bnclient.h"
#include "Storm.h"

static DWORD sgdwCdKeyToken;
static const signed char sgacKeyDigits[256] =
{
#include "BnCDKeyDigits.inc"
};
#line 24

struct BNKEYRECORD
{
 	DWORD		dwKeyLength;
 	DWORD		dwProduct;
 	DWORD		dwValue1;
 	DWORD		dwZero;
 	BYTE		abHash[20];
};

struct BNMSG42
{
 	DWORD		dwToken;
 	DWORD		dwKeys;
 	DWORD		dwCDKeyLoadState;
 	union
 	{
 		struct
 		{
 			BNKEYRECORD	tKey;
 			char		szName[128];
 		} tClassic;
 		struct
 		{
 			BNKEYRECORD	atKeys[2];
 			char		szName[128];
 		} tExpansion;
 	};
};

struct BNHASH42
{
 	DWORD		dwToken;
 	DWORD		dwNonce;
 	DWORD		dwProduct;
 	DWORD		dwValue1;
 	DWORD		dwZero;
 	DWORD		dwValue2;
};

static BOOL __fastcall BnCDKeyDecode(const char *pszKey, DWORD *pdwProduct, DWORD *pdwValue1, DWORD *pdwValue2);

static BOOL __fastcall BnCDKeyFill(const char *pszKey, BNKEYRECORD *ptKey)
{
	BNHASH42 tHashed;
	DWORD dwNonce;
	DWORD dwValue1;

	dwNonce = BnMessQueueGetNonce();
	tHashed.dwToken = sgdwCdKeyToken;
	tHashed.dwNonce = dwNonce;
	if (!BnCDKeyDecode(pszKey, &tHashed.dwProduct, &dwValue1, &tHashed.dwValue2))
		return FALSE;
	tHashed.dwValue1 = dwValue1;
	tHashed.dwZero = 0;
	ptKey->dwKeyLength = SStrLen(pszKey);
	ptKey->dwProduct = tHashed.dwProduct;
	ptKey->dwValue1 = tHashed.dwValue1;
	ptKey->dwZero = tHashed.dwZero;
	GridHash(ptKey->abHash, &tHashed, sizeof(tHashed));
	return TRUE;
}

static BOOL __fastcall BnCDKeySendKeys(const char *pszKey, const char *pszExpansionKey, const char *pszName, DWORD dwLoadState)
{
	BNMSG42 tMessage;

	if (BnIsExpansion())
	{
		if (!BnCDKeyFill(pszKey, &tMessage.tExpansion.atKeys[0]))
			return FALSE;
		if (!BnCDKeyFill(pszExpansionKey, &tMessage.tExpansion.atKeys[1]))
			return FALSE;
		tMessage.dwToken = sgdwCdKeyToken;
		tMessage.dwKeys = 2;
		tMessage.dwCDKeyLoadState = dwLoadState;
		if (!BnConnectSend(66, &tMessage, SStrCopy(tMessage.tExpansion.szName, pszName, sizeof(tMessage.tExpansion.szName)) + offsetof(BNMSG42, tExpansion.szName) + 1))
			return FALSE;
	}
	else
	{
		tMessage.dwToken = sgdwCdKeyToken;
		tMessage.dwKeys = 1;
		tMessage.dwCDKeyLoadState = dwLoadState;
		if (!BnCDKeyFill(pszKey, &tMessage.tClassic.tKey))
			return FALSE;
		if (!BnConnectSend(66, &tMessage, SStrCopy(tMessage.tClassic.szName, pszName, sizeof(tMessage.tClassic.szName)) + offsetof(BNMSG42, tClassic.szName) + 1))
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall BnMessQueueSendCDKey(void)
{
	const char *pszName;
	const char *pszKey;
	const char *pszExpansionKey;
	DWORD dwLoadState;
	BOOL fSent;

	GridLoadCDKey();
	pszName = GridGetOwner();
	pszKey = GridGetCDKey(FALSE);
	pszExpansionKey = GridGetCDKey(TRUE);
	dwLoadState = GridGetCDKeyLoadState();
	sgdwCdKeyToken += time(NULL);
	sgdwCdKeyToken += GetTickCount();
	fSent = BnCDKeySendKeys(pszKey, pszExpansionKey, pszName, dwLoadState);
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
	pszKey = GridGetCDKey(FALSE);
	fValid = BnCDKeyDecode(pszKey, &dwProduct, &dwValue1, &dwValue2);
	if (fValid && BnIsExpansion())
	{
		pszKey = GridGetCDKey(TRUE);
		fValid = BnCDKeyDecode(pszKey, &dwProduct, &dwValue1, &dwValue2);
	}
	GridFreeCDKey();
	return fValid;
}
