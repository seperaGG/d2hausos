#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\Fog\\Src\\String\\FogString.cpp"
#include "../FogLocal.h"
#include <ctype.h>
#include "D2Macros.h"
#include "Storm.h"
#include "../FogLocalSafesock.h"

void __stdcall FogStringCapitalize(char *pszString)
{
	BOOL fWordStart;
	int nLength;
	int nCount;

	fWordStart = TRUE;
	if (!pszString)
		return;
	nLength = strlen(pszString);
	for (nCount = 0; nCount < nLength; nCount++)
	{
#line 120
		D2ASSERT(nCount < 1024);
		if (pszString[nCount] == ' ')
			fWordStart = TRUE;
		else if (fWordStart)
		{
			fWordStart = FALSE;
			pszString[nCount] = (char)toupper(pszString[nCount]);
		}
		else
			pszString[nCount] = (char)tolower(pszString[nCount]);
	}
}

static const char sgszLowerCase[256] = {
	0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
	33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 97,
	98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 91, 92, 93, 94, 95, 96, 97, 98,
	99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127,
	128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251, 252, 253, 254, 255
};

void __fastcall FogStringLower(char *pszString, int nLength)
{
	char *pszEnd;

	pszEnd = pszString + nLength;
	for (; *pszString && pszString < pszEnd; pszString++)
		*pszString = sgszLowerCase[*pszString];
}

char * __fastcall ErrorManagerEscapeString(char *destbuf, const char *src, int destsize, char bCQuote)
{
	char *dst;
	const char *srcp;
	int bytesleft;
	char c;

	srcp = src;
	dst = destbuf;
#line 192
	D2ASSERT(destbuf != NULL);
	if (!src)
	{
		SStrPrintf(destbuf, destsize, "<NULL>");
		return destbuf;
	}
	bytesleft = destsize - 1;
	if (!destsize)
		return destbuf;
	if (bCQuote && bytesleft > 0)
	{
		*dst++ = bCQuote;
		bytesleft--;
	}
	while (bytesleft > 0 && *srcp)
	{
		c = *srcp++;
		bytesleft--;
		if (c >= ' ')
		{
			*dst++ = c;
			continue;
		}
		*dst++ = '\\';
		if (!bytesleft)
			break;
		bytesleft--;
		if (c == '\r')
			*dst++ = 'r';
		else if (c == '\n')
			*dst++ = 'n';
		else if (c == '\t')
			*dst++ = 't';
		else
		{
			if (bytesleft < 2)
				break;
			*dst++ = 'x';
			*dst++ = (char)(((c >> 4) & 15) < 10 ? ((c >> 4) & 15) + '0' : ((c >> 4) & 15) + 'A' - 10);
			*dst++ = (char)((c & 15) < 10 ? (c & 15) + '0' : (c & 15) + 'A' - 10);
			bytesleft -= 2;
		}
	}
	if (bCQuote && bytesleft > 0)
	{
		*dst++ = bCQuote;
		bytesleft--;
	}
	*dst++ = 0;
#line 256
	D2ASSERT(bytesleft >= 0);
#line 257
	D2ASSERT(dst - destbuf <= (int) destsize);
	return destbuf;
}

char * __fastcall FogStringFormatNumber(__int64 nValue, char *pszBuffer, DWORD dwSize)
{
	char szDigits[32];
	char *pszDigit;
	char *pszOut;
	int nGroup;

	if (dwSize > sizeof(szDigits))
		dwSize = sizeof(szDigits);
	pszDigit = szDigits;
	nGroup = 0;
	while (nValue)
	{
		if (pszDigit >= szDigits + dwSize - 1)
		{
			memset(pszBuffer, '*', dwSize - 1);
			pszBuffer[dwSize - 1] = 0;
			return pszBuffer;
		}
		*pszDigit++ = (char)(nValue % 10) + '0';
		nValue /= 10;
		if (++nGroup == 3 && nValue)
		{
			*pszDigit++ = ',';
			nGroup = 0;
		}
	}
	pszOut = pszBuffer;
	while (pszDigit >= szDigits)
		*pszOut++ = *--pszDigit;
	*pszOut = 0;
	return pszBuffer;
}
