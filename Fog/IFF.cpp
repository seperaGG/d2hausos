#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\IFF.cpp"
#include "FogLocal.h"
#include "Storm.h"
#include <string.h>

#define IFF_MAGIC 1145982786
#define IFF_MAX_SIZE 1024

struct IFFENTRY
{
	DWORD dwKey;
	DWORD dwValue1;
	DWORD dwValue2;
};

struct IFFBLOCK
{
	DWORD dwMagic;
	DWORD dwEntries;
	IFFENTRY atEntry[1];
};

#define IFF_SIZE(dwEntries) ((dwEntries) * sizeof(IFFENTRY) + 8)

IFFBLOCK *__fastcall IffParse(BYTE **ppData, DWORD *pdwSize)
{
	IFFBLOCK *ptBlock;
	DWORD dwSize;

	if (*pdwSize < 8)
		return NULL;
	ptBlock = (IFFBLOCK *)*ppData;
	if (ptBlock->dwMagic != IFF_MAGIC)
		return NULL;
	dwSize = IFF_SIZE(ptBlock->dwEntries);
	if (dwSize > IFF_MAX_SIZE)
		return NULL;
	if (dwSize > *pdwSize)
		return NULL;
	*ppData += dwSize;
	*pdwSize -= dwSize;
	return ptBlock;
}

IFFBLOCK *__fastcall IffCreate(void)
{
	IFFBLOCK *ptBlock;

#line 90
	ptBlock = (IFFBLOCK *)SMemAlloc(IFF_MAX_SIZE, D2_THIS_FILE, __LINE__, 8);
	ptBlock->dwMagic = IFF_MAGIC;
	return ptBlock;
}

int __fastcall IffWrite(IFFBLOCK *ptBlock, void *pBuffer, int *pnWritten, int *pnSpace)
{
	int nSize;

	*pnWritten = 0;
	nSize = IFF_SIZE(ptBlock->dwEntries);
	if (nSize > *pnSpace)
		return ERROR_OUTOFMEMORY;
	*pnWritten = nSize;
	*pnSpace -= nSize;
	memcpy(pBuffer, ptBlock, nSize);
	return 0;
}

void __fastcall IffFree(IFFBLOCK *ptBlock)
{
#line 124
	SMemFree(ptBlock, D2_THIS_FILE, __LINE__, 0);
}

int __fastcall IffAddValue(DWORD dwKey, DWORD dwValue1, DWORD dwValue2, IFFBLOCK *ptBlock)
{
	IFFENTRY *ptEntry;
	DWORD dwEntries;

	dwEntries = ptBlock->dwEntries;
	if (IFF_SIZE(dwEntries + 1) > IFF_MAX_SIZE)
		return ERROR_OUTOFMEMORY;
	ptEntry = &ptBlock->atEntry[dwEntries];
	ptEntry->dwKey = dwKey;
	ptEntry->dwValue1 = dwValue1;
	ptEntry->dwValue2 = dwValue2;
	dwEntries++;
	ptBlock->dwEntries = dwEntries;
	return 0;
}

int __fastcall IffAddString(const char *pszKey, DWORD dwValue1, DWORD dwValue2, IFFBLOCK *ptBlock)
{
	return IffAddValue(SStrHash(pszKey, 0, 0), dwValue1, dwValue2, ptBlock);
}

int __fastcall IffGetValue(DWORD dwKey, IFFBLOCK *ptBlock, DWORD *pdwValue1, DWORD *pdwValue2)
{
	IFFENTRY *ptEntry;
	DWORD i;

	for (i = 0; i < ptBlock->dwEntries; i++)
	{
		ptEntry = &ptBlock->atEntry[i];
		if (ptEntry->dwKey == dwKey)
		{
			*pdwValue1 = ptEntry->dwValue1;
			*pdwValue2 = ptEntry->dwValue2;
			return 0;
		}
	}
	return ERROR_BAD_COMMAND;
}

int __fastcall IffGetString(const char *pszKey, IFFBLOCK *ptBlock, DWORD *pdwValue1, DWORD *pdwValue2)
{
	return IffGetValue(SStrHash(pszKey, 0, 0), ptBlock, pdwValue1, pdwValue2);
}
