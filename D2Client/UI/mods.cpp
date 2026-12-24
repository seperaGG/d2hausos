#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\mods.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

#define ITEMSGetType(hItem)	ITEMSGetType_4qvRaw((DWORD)(hItem))
#define ITEMTYPE_GEM		20
struct MODSTAT
{
 	int			nStat;
 	DWORD		nType;
 	WORD		wPositive;
 	WORD		wNegative;
 	DWORD		nOrder;
};

struct MODSKILL
{
 	int			nStat;
 	DWORD		nType;
 	DWORD		nOrder;
};

struct MODRANGE
{
 	int			nMin;
 	int			nMax;
 	int			nLength;
 	BOOL		fBoth;
};

static struct
{
	MODSTAT atModStats[118];
	DWORD nModStats;
	BYTE field_764[4];
	MODSTAT atModWeaponClasses[6];
	DWORD nModWeaponClasses;
	BYTE field_7cc[4];
	MODSKILL atModSkills[3];
	DWORD nModSkills;
} sgtModsBlock =
{
	{
		{ -1, 2 },
		{ 79, 1, 3495, 3495, 1 },
		{ 80, 1, 3496, 3496, 1 },
		{ 82, 2, 3504, 3504, 1 },
		{ 81, 2, 3497, 3497 },
		{ 78, 2, 3494, 3494, 2 },
		{ 92, 2, 3560, 3560 },
		{ 93, 2, 3561, 3561 },
		{ 94, 2, 3562, 3562 },
		{ 0, 0, 3473, 3473, 1 },
		{ 2, 0, 3474, 3474, 1 },
		{ 3, 0, 3475, 3475, 1 },
		{ 1, 0, 3476, 3476, 1 },
		{ 22, 0, 3478, 3478, 1 },
		{ 21, 0, 3479, 3479, 1 },
		{ 7, 0, 3493, 3493, 1 },
		{ 11, 0, 3578, 3578, 1 },
		{ 9, 0, 3477, 3477, 1 },
		{ 19, 0, 3480, 3480, 1 },
		{ 31, 0, 3481, 3481, 1 },
		{ 32, 0, 3601, 3601, 1 },
		{ 33, 0, 3602, 3602, 1 },
		{ 49, 0, 3487, 3487, 1 },
		{ 48, 0, 3488, 3488, 1 },
		{ 39, 1, 3482, 3482, 2 },
		{ 40, 1, 3595, 3595, 1 },
		{ 142, 1, 3581, 3581, 2 },
		{ 143, 0, 3582, 3582, 1 },
		{ 51, 0, 3489, 3489, 1 },
		{ 50, 0, 3490, 3490, 1 },
		{ 41, 1, 3484, 3484, 2 },
		{ 42, 1, 3597, 3597, 1 },
		{ 144, 1, 3583, 3583, 2 },
		{ 145, 0, 3584, 3584, 1 },
		{ 55, 0, 3491, 3491, 1 },
		{ 54, 0, 3492, 3492, 1 },
		{ 43, 1, 3483, 3483, 2 },
		{ 44, 1, 3596, 3596, 1 },
		{ 148, 1, 3587, 3587, 2 },
		{ 149, 0, 3588, 3588, 1 },
		{ 37, 1, 3485, 3485, 2 },
		{ 38, 1, 3598, 3598, 1 },
		{ 146, 1, 3585, 3585, 2 },
		{ 147, 0, 3586, 3586, 1 },
		{ 58, 0, 3556, 3556, 1 },
		{ 57, 0, 3557, 3557, 1 },
		{ 59, 0, 3557, 3557, 1 },
		{ 45, 1, 3486, 3486, 2 },
		{ 46, 1, 3599, 3599, 1 },
		{ 28, 1, 3544, 3544, 2 },
		{ 27, 1, 3555, 3555, 2 },
		{ 76, 1, 3505, 3505, 2 },
		{ 77, 1, 3506, 3506, 2 },
		{ 75, 1, 3507, 3507, 2 },
		{ 17, 2, 3508, 3508 },
		{ 18, 2, 3509, 3509 },
		{ 35, 2, 3518, 3518, 2 },
		{ 34, 2, 3519, 3519, 2 },
		{ 36, 1, 3519, 3519, 2 },
		{ 74, 0, 3510, 3521, 2 },
		{ 16, 2, 3520, 3520 },
		{ 62, 1, 3523, 3523, 1 },
		{ 60, 1, 3524, 3524, 1 },
		{ 83, 0, 3525, 3525, 1 },
		{ 84, 0, 3526, 3526, 1 },
		{ 85, 0, 3527, 3527, 1 },
		{ 86, 0, 3528, 3528, 1 },
		{ 87, 0, 3529, 3529, 1 },
		{ 89, 0, 3530, 3530, 1 },
		{ 20, 2, 3531, 3531 },
		{ 91, 1, 3532, 3532, 2 },
		{ 95, 2, 3566, 3566 },
		{ 96, 2, 3567, 3567 },
		{ 97, 2, 3568, 3568 },
		{ 98, 2, 3563, 3563 },
		{ 99, 2, 3564, 3564 },
		{ 100, 2, 3565, 3565 },
		{ 101, 2, 3572, 3572 },
		{ 102, 2, 3573, 3573 },
		{ 103, 2, 3574, 3574 },
		{ 104, 2, 3569, 3569 },
		{ 105, 2, 3570, 3570 },
		{ 106, 2, 3571, 3571 },
		{ 110, 1, 3542, 3542, 2 },
		{ 111, 0, 3576, 3576, 2 },
		{ 118, 2, 3550, 3550 },
		{ 112, 2, 3543, 3543 },
		{ 113, 2, 3604, 3604 },
		{ 114, 1, 3545, 3545, 1 },
		{ 115, 2, 3547, 3547 },
		{ 116, 1, 3589, 3589, 1 },
		{ 117, 2, 3549, 3549 },
		{ 119, 1, 3551, 3551, 1 },
		{ 120, 0, 3552, 3552, 1 },
		{ 121, 1, 3553, 3553, 1 },
		{ 122, 1, 3554, 3554, 1 },
		{ 123, 0, 3558, 3558, 1 },
		{ 124, 0, 3559, 3559, 1 },
		{ 125, 2, 3575, 3575 },
		{ 126, 0, 3533, 3533, 1 },
		{ 127, 0, 3535, 3535, 1 },
		{ 128, 2, 3534, 3534, 2 },
		{ 134, 2, 3536, 3536 },
		{ 135, 1, 3537, 3537, 1 },
		{ 136, 1, 3577, 3577, 1 },
		{ 137, 0, 3579, 3579, 1 },
		{ 138, 0, 3580, 3580, 1 },
		{ 139, 0, 3603, 3603, 1 },
		{ 141, 1, 3591, 3591, 1 },
		{ 150, 1, 3592, 3592, 2 },
		{ 151, 2, 3593, 3593 },
		{ 152, 2, 3594, 3594 },
		{ 153, 2, 3600, 3600 },
		{ 154, 1, 3605, 3605, 1 },
		{ 155, 1, 3606, 3606, 1 },
		{ 156, 2, 3607, 3607 },
		{ 157, 2, 3608, 3608 },
		{ 158, 2, 3609, 3609 },
	},
	118,
	{ 0 },
	{
		{ 0, 0, 3498, 3498, 2 },
		{ 1, 0, 3500, 3500, 2 },
		{ 2, 0, 3499, 3499, 2 },
		{ 3, 0, 3501, 3501, 2 },
		{ 9, 0, 3502, 3502, 2 },
		{ 7, 0, 3503, 3503, 2 },
	},
	6,
	{ 0 },
	{ { 107, 0, 1 }, { 108, 0, 1 }, { 109, 0, 1 } },
	3,
};
#define sgatModStats	sgtModsBlock.atModStats
#define sgnModStats	sgtModsBlock.nModStats
#define sgatModWeaponClasses	sgtModsBlock.atModWeaponClasses
#define sgnModWeaponClasses	sgtModsBlock.nModWeaponClasses
#define sgatModSkills	sgtModsBlock.atModSkills
#define sgnModSkills	sgtModsBlock.nModSkills

void __fastcall UIModsWriteSkillLines(UNIT *ptItem, WORD *pwszText, int nMax);
WORD * __fastcall UIModsWriteUndeadDamageLine(UNIT *ptItem, WORD *pwszText, int nMax);
static int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, WORD *pwszText);

void __fastcall UIModsWriteSkillLines(UNIT *ptItem, WORD *pwszText, int nMax)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	char szNumber[12];
	const WORD *pwszEnd, *pwszPlus, *pwszTo, *pwszSpace;
	const WORD *pwszSkill;
	DWORD dwValue;
	DWORD nSkill;
	int nLevels;
	DWORD i;

	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszPlus = (const WORD *)D2LangStrGetStringByIndex(4002);
	pwszTo = (const WORD *)D2LangStrGetStringByIndex(4003);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	for (i = 0; i < sgnModSkills; i++)
	{
		if (sgatModSkills[i].nStat == -1)
			continue;
		wszValue[0] = wszLine[0] = 0;
		dwValue = StatsGetTotalValue_xbn(ptItem, sgatModSkills[i].nStat);
		if (!dwValue)
			continue;
		if ((int)dwValue > 0)
		{
			nSkill = dwValue & 65535;
			nLevels = (int)dwValue >> 16;
		}
		else
		{
			nSkill = dwValue & 65535;
			nLevels = (int)dwValue >> 16;
		}
#line 291
		D2ASSERT(nSkill != -1);
		pwszSkill = (const WORD *)D2LangStrGetStringByIndex(UISkillDescGetNameStringIndex(nSkill));
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nLevels);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		switch (sgatModSkills[i].nType)
		{
		case 0:
			if (nLevels > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else
				Unicode::strcpy(wszValue, wszNumber);
			if (sgatModSkills[i].nOrder == 1)
			{
				Unicode::strcpy(wszLine, wszValue);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, pwszTo);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, pwszSkill);
			}
			else
			{
#line 318
				D2ASSERT(0);
			}
			break;
		case 2:
			if (sgatModSkills[i].nOrder == 1)
			{
				Unicode::strcat(wszLine, wszNumber);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, pwszSkill);
			}
			else if (sgatModSkills[i].nOrder == 2)
			{
				Unicode::strcat(wszLine, pwszSkill);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, wszNumber);
			}
			else
#line 331
				D2ASSERT(0);
			break;
		}
		Unicode::strcat(wszLine, pwszSpace);
		switch (ITEMSGetType(ptItem))
		{
		case 24:
			D2LangUnicodestrcat(wszLine, (const WORD *)D2LangStrGetStringByIndex(4096));
			break;
		case 25:
			D2LangUnicodestrcat(wszLine, (const WORD *)D2LangStrGetStringByIndex(4095));
			break;
		case 26:
			D2LangUnicodestrcat(wszLine, (const WORD *)D2LangStrGetStringByIndex(4097));
			break;
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat(pwszText, wszLine);
	}
}

WORD * __fastcall UIModsWriteUndeadDamageLine(UNIT *ptItem, WORD *pwszText, int nMax)
{
	Unicode wszLine[128];
	char szNumber[11];
	const WORD *pwszEnd, *pwszSpace, *pwszPercent;

	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszPercent = (const WORD *)D2LangStrGetStringByIndex(4001);
	Unicode wszNumber[10];
	SStrPrintf(szNumber, 10, "%i", 150);
	Unicode::toUnicode(wszNumber, szNumber, 9);
	Unicode::strcat(wszLine, wszNumber);
	Unicode::strcat(wszLine, pwszPercent);
	Unicode::strcat(wszLine, pwszSpace);
	D2LangUnicodestrcat(wszLine, (const WORD *)D2LangStrGetStringByIndex(4098));
	Unicode::strcat(wszLine, pwszEnd);
	return Unicode::strcat(pwszText, wszLine);
}

void __fastcall UIModsWriteGemEffectText(UNIT *hItem, WORD *pwszText, int nMax)
{
	const ITEMSTXT *ptItemStats;
	DWORD dwClassId;

#line 404
	D2ASSERT(ITEMSGetType(hItem) == ITEMTYPE_GEM);
	dwClassId = hItem->dwClassId;
	ptItemStats = (const ITEMSTXT *)ItemTblsGetItemStats_wb2(dwClassId);
#line 406
	D2ASSERT(ptItemStats);
	switch (ptItemStats->gemoffset)
	{
	case 0: case 1: case 2: case 3: case 4:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3632));
		return;
	case 5: case 6: case 7: case 8: case 9:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3633));
		return;
	case 10: case 11: case 12: case 13: case 14:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3634));
		return;
	case 15: case 16: case 17: case 18: case 19:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3635));
		return;
	case 20: case 21: case 22: case 23: case 24:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3636));
		return;
	case 25: case 26: case 27: case 28: case 29:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3637));
		return;
	case 30: case 31: case 32: case 33: case 34:
		D2LangUnicodestrcpy(pwszText, D2LangStrGetStringByIndex(3638));
		return;
	default:
		pwszText[0] = 0;
		return;
	}
}

static inline void UIModsWeaponClass(UNIT *ptItem, WORD *pwszText)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	char szNumber[12];
	const WORD *pwszEnd, *pwszSpace, *pwszPlus;
	const WORD *pwszName;
	const MODSTAT *ptMod;
	DWORD dwClass;
	int nValue;
	DWORD i;

	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszPlus = (const WORD *)D2LangStrGetStringByIndex(4002);
	dwClass = ITEMSDataGetUniqueOrSetRow_0xv(ptItem);
	for (i = 0; i < sgnModWeaponClasses; i++)
	{
		ptMod = &sgatModWeaponClasses[i];
		if ((DWORD)ptMod->nStat != dwClass)
			continue;
		wszLine[0] = 0;
		wszValue[0] = 0;
		nValue = StatsUnitGetValue_8t(ptItem, 71);
		if (ptMod->nStat == 8 || ptMod->nStat == 9)
			nValue >>= 8;
		if (ptMod->nStat == 6 || ptMod->nStat == 7)
			nValue >>= 8;
		if (ptMod->nStat == 10 || ptMod->nStat == 11)
			nValue >>= 8;
		pwszName = NULL;
		if (nValue > 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wPositive);
		else if (nValue < 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wNegative);
		if (!nValue)
			continue;
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nValue);
		Unicode::toUnicode(wszNumber, szNumber, 9);
		switch (ptMod->nType)
		{
		case 0:
			if (nValue > 0)
			{
				Unicode::strcpy(wszValue, pwszPlus);
				Unicode::strcat(wszValue, wszNumber);
			}
			else
			{
				if (*(WORD *)wszValue > (WORD)nValue)
					Unicode::strcpy(wszValue, wszNumber);
				else if (*(WORD *)szNumber > 9)
					Unicode::strcpy(wszValue, wszNumber);
				else
					Unicode::strcpy(wszValue, wszNumber);
			}
			if (ptMod->nOrder == 2)
			{
				Unicode::strcpy(wszLine, pwszName);
				Unicode::strcat(wszLine, pwszSpace);
				Unicode::strcat(wszLine, wszValue);
			}
			else
			{
#line 255
				D2ASSERT(0);
			}
			break;
		default:
#line 259
			D2ASSERT(0);
		}
		Unicode::strcat(wszLine, pwszEnd);
		Unicode::strcat(pwszText, wszLine);
	}
}

void __fastcall UIModsWriteItemStatLines(UNIT *ptItem, WORD *pwszOut, DWORD dwMax)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	MODRANGE atRange[7];
	const WORD *pwszEnd, *pwszPercent, *pwszSpace, *pwszPlus;
	const WORD *pwszName;
	const MODSTAT *ptMod;
	BOOL fResistAll, fSkillsAll;
	int nType;
	int nValue;
	DWORD dwValue;
	DWORD i;

	if (ITEMSGetType(ptItem) == 11)
	{
		UIModsWeaponClass(ptItem, pwszOut);
		return;
	}
	nType = (int)ITEMSGetType(ptItem);
	if (nType >= 24 && (nType <= 26 || nType == 36))
		UIModsWriteSkillLines(ptItem, pwszOut, (int)dwMax);
	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszPercent = (const WORD *)D2LangStrGetStringByIndex(4001);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszPlus = (const WORD *)D2LangStrGetStringByIndex(4002);
	if (!ITEMSGetWeaponGroupEnum_vb1(ptItem) && !StatsGetTotalValue_xbn(ptItem, 122))
	{
		UIModsWriteUndeadDamageLine(ptItem, (WORD *)wszValue, (int)dwMax);
		D2LangUnicodestrcat(pwszOut, wszValue);
	}
	for (i = 0; i < 28; i++)
		((DWORD *)atRange)[i] = 0;
	for (i = 0; i < sgnModStats; i++)
	{
		ptMod = &sgatModStats[i];
		if (ptMod->nStat == -1)
			continue;
		switch (ptMod->nStat)
		{
		case 48: atRange[4].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 49: atRange[4].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 50: atRange[3].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 51: atRange[3].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 52: atRange[6].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 53: atRange[6].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 54: atRange[2].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 55: atRange[2].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 57: atRange[5].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 58: atRange[5].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 59: atRange[5].nLength = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 21: atRange[0].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 22: atRange[0].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 18: atRange[1].nMin = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		case 17: atRange[1].nMax = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat); break;
		}
	}
	for (i = 0; i < 7; i++)
	{
		if (atRange[i].nMin > 0 && atRange[i].nMax > 0)
		{
			if (i == 1 || atRange[i].nMin <= atRange[i].nMax)
				atRange[i].fBoth = TRUE;
			else
				atRange[i].fBoth = FALSE;
		}
	}
	fResistAll = FALSE;
	dwValue = StatsGetTotalValue_xbn(ptItem, 39);
	if (dwValue && dwValue == StatsGetTotalValue_xbn(ptItem, 41) && dwValue == StatsGetTotalValue_xbn(ptItem, 43) && dwValue == StatsGetTotalValue_xbn(ptItem, 45))
		fResistAll = TRUE;
	fSkillsAll = FALSE;
	dwValue = StatsGetTotalValue_xbn(ptItem, 83);
	if (dwValue && dwValue == StatsGetTotalValue_xbn(ptItem, 84) && dwValue == StatsGetTotalValue_xbn(ptItem, 85) && dwValue == StatsGetTotalValue_xbn(ptItem, 86) && dwValue == StatsGetTotalValue_xbn(ptItem, 87))
		fSkillsAll = TRUE;
	for (i = 0; i < sgnModStats; i++)
	{
		if (sgatModStats[i].nStat == -1)
			continue;
		ptMod = &sgatModStats[i];
		nValue = StatsUnitGetBonusValue_mvw(ptItem, ptMod->nStat);
		if (!nValue)
			continue;
		switch (ptMod->nStat)
		{
		case 122:
			if (!ITEMSGetWeaponGroupEnum_vb1(ptItem))
				nValue += 50;
			nValue += 100;
			break;
		case 39:
			if (fResistAll)
			{
				Unicode wszResist[256];
				{
					DWORD j;

					for (j = 0; j < 128; j++)
						((DWORD *)wszResist)[j] = 0;
				}
				D2LangUnicodesprintf(256, wszResist, (DWORD)D2LangStrGetStringByIndex(3610), nValue);
				D2LangUnicodestrcat(pwszOut, wszResist);
				continue;
			}
			break;
		case 41: case 43: case 45:
			if (fResistAll)
				continue;
			break;
		case 83:
			if (fSkillsAll)
			{
				Unicode wszSkills[256];
				{
					DWORD j;

					for (j = 0; j < 128; j++)
						((DWORD *)wszSkills)[j] = 0;
				}
				D2LangUnicodesprintf(256, wszSkills, (DWORD)D2LangStrGetStringByIndex(3611), nValue);
				D2LangUnicodestrcat(pwszOut, wszSkills);
				continue;
			}
			break;
		case 84: case 85: case 86: case 87:
			if (fSkillsAll)
				continue;
			break;
		case 6: case 7: case 8: case 9: case 10: case 11:
			nValue >>= 8;
			break;
		}
		if (UIModsWriteRangeLine(atRange, ptMod->nStat, pwszOut))
			continue;
		wszLine[0] = 0;
		wszValue[0] = 0;
		pwszName = NULL;
		if (nValue > 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wPositive);
		else if (nValue < 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wNegative);
		char szNumber[12];
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nValue);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 9);
		switch (ptMod->nType)
		{
		case 0:
			if (nValue > 0)
			{
				D2LangUnicodestrcpy(wszValue, pwszPlus);
				D2LangUnicodestrcat(wszValue, wszNumber);
			}
			else
				D2LangUnicodestrcpy(wszValue, wszNumber);
			if (ptMod->nOrder == 1)
			{
				D2LangUnicodestrcpy(wszLine, wszValue);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszEnd);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszValue);
				D2LangUnicodestrcat(wszLine, pwszEnd);
			}
			else
			{
#line 775
				D2FATAL(NULL);
			}
			break;
		case 1:
			if (ptMod->nOrder == 1)
			{
				if ((int)pwszName > nValue)
					D2LangUnicodestrcpy(wszLine, wszNumber);
				else if ((int)pwszName < nValue)
					D2LangUnicodestrcpy(wszLine, wszNumber);
				else
					D2LangUnicodestrcpy(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszPercent);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszPercent);
			}
			else
				D2LangUnicodestrcpy(wszLine, pwszName);
			D2LangUnicodestrcat(wszLine, pwszEnd);
			break;
		case 2:
			if (ptMod->nOrder == 1)
			{
				D2LangUnicodestrcpy(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszNumber);
			}
			else
				D2LangUnicodestrcpy(wszLine, pwszName);
			D2LangUnicodestrcat(wszLine, pwszEnd);
			break;
		}
		D2LangUnicodestrcat(pwszOut, wszLine);
	}
}

void __fastcall UIModsWriteSetBonusLines(UNIT *ptPlayer, WORD *pwszText, int nMax)
{
	Unicode wszLine[128];
	Unicode wszValue[128];
	MODRANGE atRange[7];
	char szNumber[12];
	const WORD *pwszEnd, *pwszPercent, *pwszSpace, *pwszPlus;
	const WORD *pwszName;
	const MODSTAT *ptMod;
	DWORD dwList;
	BOOL fResistAll, fSkillsAll;
	int nStat;
	int nValue;
	DWORD dwValue;
	DWORD i;

	dwList = StatsFindListByMask_t0r(ptPlayer, 4096);
	if (!dwList)
		return;
	pwszEnd = (const WORD *)D2LangStrGetStringByIndex(3998);
	pwszPercent = (const WORD *)D2LangStrGetStringByIndex(4001);
	pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3995);
	pwszPlus = (const WORD *)D2LangStrGetStringByIndex(4002);
	for (i = 0; i < 28; i++)
		((DWORD *)atRange)[i] = 0;
	for (i = 0; i < sgnModStats; i++)
	{
		ptMod = &sgatModStats[i];
		if (ptMod->nStat == -1)
			continue;
		switch (ptMod->nStat)
		{
		case 48: atRange[4].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 49: atRange[4].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 50: atRange[3].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 51: atRange[3].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 52: atRange[6].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 53: atRange[6].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 54: atRange[2].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 55: atRange[2].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 57: atRange[5].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 58: atRange[5].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 59: atRange[5].nLength = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 21: atRange[0].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 22: atRange[0].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 18: atRange[1].nMin = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		case 17: atRange[1].nMax = (int)StatsListGetValueA_ax(dwList, ptMod->nStat); break;
		}
	}
	for (i = 0; i < 7; i++)
	{
		if (atRange[i].nMin > 0 && atRange[i].nMax > 0)
			atRange[i].fBoth = TRUE;
	}
	fResistAll = FALSE;
	dwValue = StatsListGetValueA_ax(dwList, 39);
	if (dwValue && dwValue == StatsListGetValueA_ax(dwList, 41) && dwValue == StatsListGetValueA_ax(dwList, 43) && dwValue == StatsListGetValueA_ax(dwList, 45))
		fResistAll = TRUE;
	fSkillsAll = FALSE;
	dwValue = StatsListGetValueA_ax(dwList, 83);
	if (dwValue && dwValue == StatsListGetValueA_ax(dwList, 84) && dwValue == StatsListGetValueA_ax(dwList, 85) && dwValue == StatsListGetValueA_ax(dwList, 86) && dwValue == StatsListGetValueA_ax(dwList, 87))
		fSkillsAll = TRUE;
	for (i = 0; i < sgnModStats; i++)
	{
		ptMod = &sgatModStats[i];
		if (ptMod->nStat == -1)
			continue;
		nValue = (int)StatsListGetValueA_ax(dwList, ptMod->nStat);
		if (!nValue)
			continue;
		wszLine[0] = 0;
		nStat = ptMod->nStat;
		wszValue[0] = 0;
		if (nStat == 8 || nStat == 9)
			nValue >>= 8;
		if (nStat == 6 || nStat == 7)
			nValue >>= 8;
		if (nStat == 10 || nStat == 11)
			nValue >>= 8;
		switch (nStat)
		{
		case 39:
			if (fResistAll)
			{
				Unicode wszResist[256];
				{
					DWORD j;

					for (j = 0; j < 128; j++)
						((DWORD *)wszResist)[j] = 0;
				}
				D2LangUnicodesprintf(256, wszResist, (DWORD)D2LangStrGetStringByIndex(3610), nValue);
				D2LangUnicodestrcat(pwszText, wszResist);
				continue;
			}
			break;
		case 41: case 43: case 45:
			if (fResistAll)
				continue;
			break;
		case 83:
			if (fSkillsAll)
			{
				Unicode wszSkills[256];
				{
					DWORD j;

					for (j = 0; j < 128; j++)
						((DWORD *)wszSkills)[j] = 0;
				}
				D2LangUnicodesprintf(256, wszSkills, (DWORD)D2LangStrGetStringByIndex(3611), nValue);
				D2LangUnicodestrcat(pwszText, wszSkills);
				continue;
			}
			break;
		case 84: case 85: case 86: case 87:
			if (fSkillsAll)
				continue;
			break;
		}
		if (UIModsWriteRangeLine(atRange, nStat, pwszText))
			continue;
		pwszName = NULL;
		if (nValue > 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wPositive);
		else if (nValue < 0)
			pwszName = (const WORD *)D2LangStrGetStringByIndex(ptMod->wNegative);
		Unicode wszNumber[10];
		SStrPrintf(szNumber, 10, "%i", nValue);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 9);
		switch (ptMod->nType)
		{
		case 0:
			if (nValue > 0)
			{
				D2LangUnicodestrcpy(wszValue, pwszPlus);
				D2LangUnicodestrcat(wszValue, wszNumber);
			}
			else
				D2LangUnicodestrcpy(wszValue, wszNumber);
			if (ptMod->nOrder == 1)
			{
				D2LangUnicodestrcpy(wszLine, wszValue);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszEnd);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszValue);
				D2LangUnicodestrcat(wszLine, pwszEnd);
			}
			else
			{
#line 1069
				D2FATAL(NULL);
			}
			break;
		case 1:
			if (ptMod->nOrder == 1)
			{
				D2LangUnicodestrcpy(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszPercent);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszPercent);
			}
			else
				D2LangUnicodestrcpy(wszLine, pwszName);
			D2LangUnicodestrcat(wszLine, pwszEnd);
			break;
		case 2:
			if (ptMod->nOrder == 1)
			{
				D2LangUnicodestrcpy(wszLine, wszNumber);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, pwszName);
			}
			else if (ptMod->nOrder == 2)
			{
				D2LangUnicodestrcpy(wszLine, pwszName);
				D2LangUnicodestrcat(wszLine, pwszSpace);
				D2LangUnicodestrcat(wszLine, wszNumber);
			}
			else
				D2LangUnicodestrcpy(wszLine, pwszName);
			D2LangUnicodestrcat(wszLine, pwszEnd);
			break;
		}
		D2LangUnicodestrcat(pwszText, wszLine);
	}
}

static int __fastcall UIModsWriteRangeLine(MODRANGE *ptRange, int nStat, WORD *pwszText)
{
	Unicode wszLine[256];
	int nMin, nMax;
	int nResult;

	nResult = 0;
	memset(wszLine, 0, sizeof(wszLine));
	switch (nStat)
	{
	case 49:
		return ptRange[4].fBoth;
	case 55:
		return ptRange[2].fBoth;
	case 51:
		return ptRange[3].fBoth;
	case 53:
		return ptRange[6].fBoth;
	case 58:
	case 59:
		return ptRange[5].fBoth;
	case 22:
		return ptRange[0].fBoth;
	case 17:
		return ptRange[1].fBoth;
	case 48:
		if (!ptRange[4].fBoth)
			return 0;
		nMin = ptRange[4].nMin;
		nMax = ptRange[4].nMax;
		if (nMin == nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3612), nMin);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3613), nMin, nMax);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 54:
		if (!ptRange[2].fBoth)
			return 0;
		nMin = ptRange[2].nMin;
		nMax = ptRange[2].nMax;
		if (nMin == nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3614), nMin);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3615), nMin, nMax);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 50:
		if (!ptRange[3].fBoth)
			return 0;
		nMin = ptRange[3].nMin;
		nMax = ptRange[3].nMax;
		if (nMin == nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3616), nMin);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3617), nMin, nMax);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 52:
		if (!ptRange[6].fBoth)
			return 0;
		nMin = ptRange[6].nMin;
		nMax = ptRange[6].nMax;
		if (nMin == nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3618), nMin);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3619), nMin, nMax);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 57:
		if (!ptRange[5].fBoth)
			return 0;
		ptRange[5].nMin = ptRange[5].nMin * ptRange[5].nLength >> 8;
		ptRange[5].nMax = ptRange[5].nMax * ptRange[5].nLength >> 8;
		if (ptRange[5].nMin == ptRange[5].nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3620), ptRange[5].nMin, ptRange[5].nLength / 25);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3621), ptRange[5].nMin, ptRange[5].nMax, ptRange[5].nLength / 25);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 21:
		if (!ptRange[0].fBoth)
			return 0;
		nMin = ptRange[0].nMin;
		nMax = ptRange[0].nMax;
		if (nMin == nMax)
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3622), nMin);
		else
			D2LangUnicodesprintf(256, wszLine, (DWORD)D2LangStrGetStringByIndex(3623), nMin, nMax);
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	case 18:
		if (!ptRange[1].fBoth)
			return 0;
		D2LangUnicodestrcpy(wszLine, (const WORD *)D2LangStrGetStringByIndex(3624));
		nResult = 1;
		Unicode::strcat(pwszText, wszLine);
		break;
	}
	return nResult;
}
