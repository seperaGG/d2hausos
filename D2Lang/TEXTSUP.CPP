#include "D2Lang.h"
#include "Storm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int Unicode::isLeftToRight(void) const
{
	if (wUnit < 1424 || wUnit > 1535)
	{
		if (wUnit < 1536 || wUnit > 1791)
			return 1;
	}
	return 0;
}
int __fastcall Unicode::isLineBreak(const Unicode *pszStr, unsigned int nIndex)
{
	unsigned short wChar;
	const Unicode *pChar;

	if (nIndex)
	{
		if (StrGetUseLanguage() == LANGUAGE_JAPANESE)
		{
			wChar = pszStr[nIndex];
			if (wChar == 8230 || wChar == 12289 || wChar == 12290 || wChar == 65281 || wChar == 65292 || wChar == 65294 || wChar == 65311 || wChar == 65377 || wChar == 65380 || wChar >= 'a' && wChar <= 'z' || wChar >= 65345 && wChar <= 65370 || wChar >= 'A' && wChar <= 'Z' || wChar >= 65313 && wChar <= 65338 || wChar >= '0' && wChar <= '9' || wChar >= 65296 && wChar <= 65305)
				return 0;
		}
		else
		{
			pChar = pszStr + nIndex;
			return !pszStr[nIndex].isWhitespace() && pChar[-1].isWhitespace();
		}
	}
	return 1;
}
Unicode * __fastcall Unicode::win2Unicode(Unicode *pszDst, const char *pszSrc, int nCount)
{
	int i;

	for (i = 0; i < nCount && pszSrc[i]; i++)
		pszDst[i] = (unsigned char)pszSrc[i];
	if (pszSrc[i])
		pszDst[i - 1].wUnit = 0;
	else
		pszDst[i].wUnit = 0;
	return pszDst;
}
char * __fastcall Unicode::unicode2Win(char *pszDst, const Unicode *pszSrc, int nCount)
{
	char *pszCur = pszDst;

	while (nCount > 1 && pszSrc->wUnit)
	{
		*pszCur++ = (char)*pszSrc++;
		nCount--;
	}
	*pszCur = 0;
	return pszDst;
}
Unicode::Direction Unicode::directionality(void)
{
	if (wUnit >= 1424 && wUnit <= 2303)
		return DIRECTION_F1;
	if (wUnit >= 97 && wUnit <= 122)
		return DIRECTION_F0;
	if (wUnit >= 64 && wUnit <= 90)
		return DIRECTION_F0;
	if (wUnit >= 48 && wUnit <= 57)
		return DIRECTION_F0;
	if (wUnit <= 63)
		return wUnit == 38 ? DIRECTION_F0 : DIRECTION_F2;
	if (wUnit >= 12352 && wUnit <= 35839)
		return DIRECTION_F0;
	if (wUnit >= 192 && wUnit <= 1423 && wUnit != 215 && wUnit != 247)
		return DIRECTION_F0;
	if (wUnit >= 2304 && wUnit <= 4351)
		return DIRECTION_F0;
	if ((wUnit & 65024) == 8192)
	{
		if (wUnit >= 8544 && wUnit <= 8578)
			return DIRECTION_F0;
		if (wUnit >= 8400 && wUnit <= 8447)
			return DIRECTION_F0;
		if (wUnit == 8206)
			return DIRECTION_F0;
		if (wUnit == 8207)
			return DIRECTION_F1;
	}
	return DIRECTION_F2;
}

static __inline BOOL UnicodeEndsWithAny(const Unicode *pszString, const char *pszSet)
{
	Unicode tSet[20];
	int nSet;
	int nLength;
	int i;

	Unicode::win2Unicode(tSet, pszSet, 20);
	nSet = Unicode::strlen(tSet);
	nLength = Unicode::strlen(pszString);
	for (i = 0; i < nSet; i++)
	{
		if (pszString[nLength - 1] == tSet[i])
			return TRUE;
	}
	return FALSE;
}

static __inline BOOL UnicodeStartsWithAny(const Unicode *pszString, const char *pszSet)
{
	Unicode tSet[20];
	int nSet;
	int i;

	Unicode::win2Unicode(tSet, pszSet, 20);
	nSet = Unicode::strlen(tSet);
	for (i = 0; i < nSet; i++)
	{
		if (pszString[0] == tSet[i])
			return TRUE;
	}
	return FALSE;
}

void __fastcall Unicode::Personalize(Unicode *pszDst, const Unicode *pszName, const Unicode *pszItem, int nMax, ELANGUAGE eLanguage)
{
	int nNameLength = strlen(pszName);
	int nItemLength = strlen(pszItem);

	if (nNameLength + nItemLength + 5 > nMax)
	{
		if (nItemLength < nMax)
			strcpy(pszDst, pszItem);
		return;
	}

	Unicode tText[10];
	char szText[10];

	switch (eLanguage)
	{
	case LANGUAGE_ENGLISH:
	case LANGUAGE_ENGLISH_KOREAN:
		strcpy(pszDst, pszName);
		if (UnicodeEndsWithAny(pszName, "s"))
			::strcpy(szText, "' ");
		else
			::strcpy(szText, "'s ");
		win2Unicode(tText, szText, ::strlen(szText));
		strcat(pszDst, tText);
		strcat(pszDst, pszItem);
		break;
	case LANGUAGE_SPANISH:
		strcpy(pszDst, pszItem);
		::strcpy(szText, " de ");
		win2Unicode(tText, szText, ::strlen(szText));
		strcat(pszDst, tText);
		strcat(pszDst, pszName);
		break;
	case LANGUAGE_GERMAN:
		strcpy(pszDst, pszName);
		if (UnicodeEndsWithAny(pszName, "sz"))
			::strcpy(szText, "' ");
		else
			::strcpy(szText, "s ");
		win2Unicode(tText, szText, ::strlen(szText));
		strcat(pszDst, tText);
		strcat(pszDst, pszItem);
		break;
	case LANGUAGE_FRENCH:
		strcpy(pszDst, pszItem);
		if (UnicodeStartsWithAny(pszName, "aeiou"))
			::strcpy(szText, " d'");
		else
			::strcpy(szText, " de ");
		win2Unicode(tText, szText, ::strlen(szText));
		strcat(pszDst, tText);
		strcat(pszDst, pszName);
		break;
	case LANGUAGE_ITALIAN:
		strcpy(pszDst, pszItem);
		::strcpy(szText, " di ");
		win2Unicode(tText, szText, ::strlen(szText));
		strcat(pszDst, tText);
		strcat(pszDst, pszName);
		break;
	case LANGUAGE_POLISH:
	{
		Unicode tMark[2];
		char szMark[2];

		strcpy(pszDst, pszItem);
		::strcpy(szMark, "(");
		win2Unicode(tMark, szMark, 2);
		strcat(pszDst, tMark);
		strcat(pszDst, pszName);
		::strcpy(szMark, ")");
		win2Unicode(tMark, szMark, 2);
		strcat(pszDst, tMark);
		::strcpy(szMark, " ");
		win2Unicode(tMark, szMark, 2);
		strcat(pszDst, tMark);
		break;
	}
	default:
	{
		Unicode tMark[2];
		char szMark[2];

		::strcpy(szMark, "(");
		win2Unicode(tMark, szMark, 2);
		strcpy(pszDst, tMark);
		strcat(pszDst, pszName);
		::strcpy(szMark, ")");
		win2Unicode(tMark, szMark, 2);
		strcat(pszDst, tMark);
		::strcpy(szMark, " ");
		win2Unicode(tMark, szMark, 2);
		strcat(pszDst, tMark);
		strcat(pszDst, pszItem);
		break;
	}
	}
}
