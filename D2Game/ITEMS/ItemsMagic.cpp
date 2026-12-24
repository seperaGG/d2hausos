#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\ITEMS\\ItemsMagic.cpp"
#include <string.h>
#include "../D2game.h"
#include "D2Macros.h"
#include "Items.h"

#define MAX_CHOOSE_LIST		512
#define MAX_SET_CHOICES		256


struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};
typedef struct ITEMCHOOSENODE ITEMCHOOSENODE;

struct SETCHOICE
{
 	int			nSet;
 	int			nItem;
 	int			nRarity;
};
typedef struct SETCHOICE SETCHOICE;

static __inline DWORD ITEMSRandom(D2SEED *ptSeed, DWORD dwMax)
{
	if (dwMax)
		return SeedRand(ptSeed, dwMax);
	return 0;
}

static __inline int ITEMSMagicMax(int nA, int nB)
{
	return nA > nB ? nA : nB;
}

static __inline int ITEMSMagicMin(int nA, int nB)
{
	return nA < nB ? nA : nB;
}

static __inline void ITEMSMagicListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
	ITEMCHOOSENODE *ptNode;
	int nNext;

	if (*pnCount < MAX_CHOOSE_LIST)
	{
		ptNode = &ptChooseList[*pnCount];
		nNext = *pnCount + 1;
		ptNode->ptStat = ptStat;
		ptNode->nIndex = nIndex;
		*pnCount = nNext;
	}
}

static __inline ITEMCHOOSENODE *ITEMSMagicListAt(ITEMCHOOSENODE *ptChooseList, int nCount, int nFindIndex)
{
	if (nFindIndex < nCount)
		return &ptChooseList[nFindIndex];
	return NULL;
}

static void __fastcall ITEMSAddRandomSkillStatsClassic(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills)
{
	int nCount;
	int nTier;
	int nSkillTier;
	int nFirst;
	int nSkill;
	int nSkillLevel;
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
	if (nRand > 90)
		nCount = 3;
	else if (nRand > 70)
		nCount = 2;
	else if (nRand > 30)
		nCount = 1;
	else
		return;
	nTier = 1;
	if (nLevel > 24)
		nTier = 4;
	else if (nLevel > 18)
		nTier = 3;
	else if (nLevel > 11)
		nTier = 2;
	for (i = 0; i < nCount; i++)
	{
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
		if (nRand > 80)
			nSkillTier = nTier + 1;
		else if (nRand > 30)
			nSkillTier = nTier;
		else if (nRand > 10)
			nSkillTier = nTier - 1;
		else
			nSkillTier = nTier - 2;
		if (nSkillTier < 1)
			nSkillTier = 1;
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		do
		{
			nSkill = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
		if (nRand >= 90)
			nSkillLevel = 3;
		else if (nRand >= 60)
			nSkillLevel = 2;
		ITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
	}
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus);

void __fastcall ITEMSAddRandomSkillStats(UNIT *hItem, ITEMCREATE *ptCreate)
{
	int eClass;
	int nSkills;
	int nFirstSkill;
	int nLevel;

	eClass = ITEMSGetStaffMods(hItem);
	if (eClass == 7)
		return;
	nFirstSkill = SkillsGetFirstByClass(eClass);
	nSkills = SkillsGetCountByClass(eClass);
	nLevel = ptCreate->nLevel;
	if (ITEMSDataGetVersion(hItem) <= 0)
		ITEMSAddRandomSkillStatsClassic(hItem, nLevel, nFirstSkill, nSkills);
	else
		ITEMSAddRandomSkillStatsEx(hItem, nLevel, nFirstSkill, nSkills, (ptCreate->dwRollFlags & 32) ? ptCreate->nLevel : 0);
}

static void __fastcall ITEMSAddRandomSkillStatsEx(UNIT *hItem, int nLevel, int nFirstSkill, int nSkills, int nBonus)
{
	int nCount;
	int nTier;
	int nSkillTier;
	int nFirst;
	int nSkill;
	int nSkillLevel;
	int anUsed[3];
	int nRand;
	int i;

	anUsed[0] = -1;
	anUsed[1] = -1;
	anUsed[2] = -1;
	nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100) + nBonus;
	if (nRand > 90)
	{
		nCount = 3;
	}
	else if (nRand > 70)
	{
		nCount = 2;
	}
	else if (nRand > 30 || nBonus)
	{
		nCount = 1;
	}
	else
	{
		return;
	}
	nTier = 1;
	if (nLevel > 36 && ITEMSDataGetVersion(hItem) >= 100)
	{
		nTier = 5;
	}
	else if (nLevel > 24)
	{
		nTier = 4;
	}
	else if (nLevel > 18)
	{
		nTier = 3;
	}
	else if (nLevel > 11)
	{
		nTier = 2;
	}
	for (i = 0; i < nCount; i++)
	{
		nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100);
		if (nRand > 80)
		{
			nSkillTier = nTier + 1;
		}
		else if (nRand > 30)
		{
			nSkillTier = nTier;
		}
		else if (nRand > 10)
		{
			nSkillTier = nTier - 1;
		}
		else
		{
			nSkillTier = nTier - 2;
		}
		if (nSkillTier < 1)
		{
			nSkillTier = 1;
		}
		if (ITEMSDataGetModType(hItem) == 1 && nSkillTier >= 4)
		{
			nSkillTier = 4;
		}
		nFirst = nFirstSkill + nSkillTier * 5 - 5;
		do
		{
			nSkill = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 5) + nFirst;
		}
		while (nSkill == 73 || nSkill == anUsed[0] || nSkill == anUsed[1] || nSkill == anUsed[2]);
		anUsed[i] = nSkill;
		nSkillLevel = 1;
		if (ITEMSDataGetVersion(hItem) < 100 || ITEMSDataGetModType(hItem) != 1)
		{
			nRand = (int)SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), 100) + nBonus / 2;
			if (nRand >= 90)
			{
				nSkillLevel = 3;
			}
			else if (nRand >= 60)
			{
				nSkillLevel = 2;
			}
		}
		ITEMSModsAddSkillStat(NULL, hItem, nSkill, nSkillLevel, 0, 64);
	}
}

int __fastcall ITEMSChooseMagicAffixClassic(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix);
int __fastcall ITEMSChooseMagicAffixEx(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup);

int __fastcall ITEMSChooseNormalMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseMagicAffixEx(hItem, fSpawnable, fForce, fApply, fPrefix, 0);
	return ITEMSChooseMagicAffixClassic(hItem, fSpawnable, fForce, fApply, fPrefix);
}

int __fastcall ITEMSChooseMagicAffixClassic(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMCHOOSENODE *ptNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	MAGICAFFIXTXT *ptModData;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, nForced, nRoll, i;
	WORD wVersion;
	BOOL fFound;

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (!ptItemModsDataTblDesc)
		return -1;
	if (fPrefix)
	{
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
		nNum = ptItemModsDataTblDesc->ptAutoMagic - ptModData;
	}
	else
	{
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptModData;
	}
	if (!ptModData)
		return -1;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nIndex = -1;
	nCount = 0;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSMagicMin(ITEMSMagicMax(ITEMSGetLevelId(hItem) + 2, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version > wVersion)
				continue;
			if (ptMod->level > nLevel)
				continue;
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return -1;
		{
			D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
			int nFindIndex = SeedRand(ptSeed, nCount);

			ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
		}
		if (!ptChooseNode)
			return -1;
		nIndex = ptChooseNode->nIndex;
		nForced = fPrefix ? ITEMSDataGetMagicPrefix(hItem) : ITEMSDataGetMagicSuffix(hItem);
		if (nForced != -1)
			nForced += nBase;
		if (nForced != -1)
		{
			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					ptChooseNode = ptNode;
					nIndex = ptChooseNode->nIndex;
					if (fPrefix)
						ITEMSDataSetMagicPrefix(hItem, nIndex);
					else
						ITEMSDataSetMagicSuffix(hItem, nIndex);
					break;
				}
			}
			if (!fFound)
				nIndex = -1;
		}
		if (fApply)
			ITEMSModsApply(0, NULL, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

int __fastcall ITEMSChooseMagicAffixEx(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	ITEMCHOOSENODE *ptNode;
	MAGICITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	MAGICAFFIXTXT *ptModData;
	MAGICAFFIXTXT *ptMod;
	ITEMSTXT *ptStats;
	int nBase, nNum, nCount, nLevel, nTypeLevel, nMagicLevel, nTotal, nIndex, nForced, nRoll, i;
	WORD wVersion;
	BOOL fFound;

	ptItemModsDataTblDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc();
	if (!ptItemModsDataTblDesc)
		return -1;
	if (nAutoGroup)
	{
		ptModData = ptItemModsDataTblDesc->ptAutoMagic;
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptModData;
	}
	else if (fPrefix)
	{
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
		nNum = ptItemModsDataTblDesc->ptAutoMagic - ptModData;
	}
	else
	{
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptModData;
	}
	if (!ptModData)
		return -1;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	nIndex = -1;
	nCount = 0;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), 2);
	wVersion = ITEMSDataGetVersion(hItem);
	nTotal = 0;
	nTypeLevel = ITEMSGetTypeLevel(hItem);
	if (nRoll || fForce)
	{
		nLevel = ITEMSGetLevelId(hItem);
		ptStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 436
		D2ASSERT(ptStats);
		nLevel = ITEMSMagicMax(nLevel, nTypeLevel);
		nMagicLevel = ptStats->magic_lvl;
		if (nMagicLevel)
			nLevel += nMagicLevel;
		else
			nLevel += ITEMSMagicMax(0, nTypeLevel - 45) - nTypeLevel / 2;
		nLevel = ITEMSMagicMin(ITEMSMagicMax(nLevel, 1), 99);
		for (i = 0; i < nNum; i++)
		{
			ptMod = &ptModData[i];
			if (fSpawnable && !ptMod->spawnable)
				continue;
			if (ptMod->version > wVersion)
				continue;
			if (ptMod->level > nLevel)
				continue;
			if (ptMod->maxlevel && ptMod->maxlevel < nLevel)
				continue;
			if (!ptMod->rare && ITEMSDataGetModType(hItem) == 6)
				continue;
			if (!ptMod->rare && ITEMSDataGetModType(hItem) == 8)
				continue;
			if (!ITEMSModsTestMagicFits(hItem, ptMod))
				continue;
			if (nAutoGroup && nAutoGroup != ptMod->group)
				continue;
			if (wVersion >= 1 && !ptMod->frequency)
				continue;
			if (ptMod->classspecific != 255 && ITEMSGetClassSpecific(hItem) != 7 && ptMod->classspecific != ITEMSGetClassSpecific(hItem))
				continue;
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
			if (nMagicLevel)
				nTotal += ptMod->frequency * ptMod->level;
			else
				nTotal += ptMod->frequency;
		}
		if (nCount <= 0)
			return -1;
		nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nTotal + 1);
		ptChooseNode = NULL;
		for (i = 0; i < nCount; i++)
		{
			ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, i);
			if (!ptChooseNode)
				break;
			ptMod = (MAGICAFFIXTXT *)ptChooseNode->ptStat;
			if (nMagicLevel)
				nRoll -= ptMod->frequency * ptMod->level;
			else
				nRoll -= ptMod->frequency;
			if (nRoll < 0)
				break;
		}
		if (!ptChooseNode)
			return -1;
		nIndex = ptChooseNode->nIndex;
		nForced = fPrefix ? ITEMSDataGetMagicPrefix(hItem) : ITEMSDataGetMagicSuffix(hItem);
		if (nForced != -1)
			nForced += nBase;
		if (nForced != -1)
		{
			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					ptChooseNode = ptNode;
					nIndex = ptChooseNode->nIndex;
					if (fPrefix)
						ITEMSDataSetMagicPrefix(hItem, nIndex);
					else
						ITEMSDataSetMagicSuffix(hItem, nIndex);
					break;
				}
			}
			if (!fFound)
				nIndex = -1;
		}
		if (fApply)
			ITEMSModsApply(0, NULL, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

int __fastcall ITEMSChooseMagicAffix(UNIT *hItem, BOOL fSpawnable, BOOL fForce, BOOL fApply, BOOL fPrefix, int nAutoGroup)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseMagicAffixEx(hItem, fSpawnable, fForce, fApply, fPrefix, nAutoGroup);
	return ITEMSChooseMagicAffixClassic(hItem, fSpawnable, fForce, fApply, fPrefix);
}

BOOL __fastcall ITEMSMakeRareEx(UNIT *hItem, ITEMCREATE *ptCreate);
int __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix);
int __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix);

int __fastcall ITEMSChooseRareAffixClassic(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (!ptItemModsDataTblDesc)
		return -1;
	if (!ptModData)
		return -1;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nCount = 0;
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptModData[i];
		if (ITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return -1;
	{
		D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
		return -1;
	return ptChooseNode->nIndex;
}

BOOL __fastcall ITEMSMakeRare(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeRareEx(hItem, ptCreate);
	return ITEMSMakeRareEx(hItem, ptCreate);
}

static __inline int ITEMSChooseRareAffix(UNIT *hItem, BOOL fPrefix)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSChooseRareAffixEx(hItem, fPrefix);
	return ITEMSChooseRareAffixClassic(hItem, fPrefix);
}

BOOL __fastcall ITEMSMakeRareEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	void *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMod, nOld, j;

	nPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	nSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	for (nMods = SeedRand(ptSeed, 3) + 4; nMods; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE);
				if (nMod < 0)
					break;
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld;
						MAGICAFFIXTXT *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE);
				if (nMod < 0)
					break;
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld;
						MAGICAFFIXTXT *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	if (!nPrefixes && !nSuffixes)
		return FALSE;
	ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

int __fastcall ITEMSChooseRareAffixEx(UNIT *hItem, BOOL fPrefix)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptItemModsDataTblDesc;
	RAREAFFIXTXT *ptModData;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptItemModsDataTblDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc();
	if (fPrefix)
		ptModData = ptItemModsDataTblDesc->ptPrefixes;
	else
		ptModData = ptItemModsDataTblDesc->ptSuffixes;
	if (!ptItemModsDataTblDesc)
		return -1;
	if (!ptModData)
		return -1;
	nBase = ptModData - ptItemModsDataTblDesc->ptItemMods;
	if (fPrefix)
		nNum = &ptItemModsDataTblDesc->ptItemMods[ptItemModsDataTblDesc->nSize] - ptItemModsDataTblDesc->ptPrefixes;
	else
		nNum = ptItemModsDataTblDesc->ptPrefixes - ptItemModsDataTblDesc->ptSuffixes;
	nCount = 0;
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptModData[i];
		if (ITEMSModsTestRareFits(hItem, ptMod))
			ITEMSMagicListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (!nCount)
		return -1;
	{
		D2SEED *ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
		int nFindIndex = SeedRand(ptSeed, nCount);

		ptChooseNode = ITEMSMagicListAt(atChooseList, nCount, nFindIndex);
	}
	if (!ptChooseNode)
		return -1;
	return ptChooseNode->nIndex;
}

BOOL __fastcall ITEMSMakeCrafted(UNIT *hItem, ITEMCREATE *ptCreate)
{
	void *ptSeed;
	DWORD dwSide;
	DWORD nMods;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMod, nOld, j;
	int nMin;

	nPrefix = ITEMSChooseRareAffix(hItem, TRUE);
	nSuffix = ITEMSChooseRareAffix(hItem, FALSE);
	if (nPrefix == -1 || nSuffix == -1)
		return FALSE;
	ITEMSDataSetRarePrefix(hItem, nPrefix);
	ITEMSDataSetRareSuffix(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	ptSeed = (D2SEED *)ITEMSGetItemSeed(hItem);
	nMin = 1;
	if (ptCreate->nLevel > 30)
		nMin = 2;
	if (ptCreate->nLevel > 50)
		nMin = 3;
	if (ptCreate->nLevel > 70)
		nMin = 4;
	nMods = SeedRand(ptSeed, 5);
	nMods = ITEMSMagicMax(nMin, (int)nMods);
	for (; nMods > 0; nMods--)
	{
		dwSide = SeedNext(ptSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, TRUE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld;
						MAGICAFFIXTXT *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, FALSE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld;
						MAGICAFFIXTXT *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
						{
							fSame = TRUE;
							break;
						}
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	ITEMSDataSetFlags(hItem, 16, 0);
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix(nOld);
			ITEMSModsApply(0, NULL, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

int __fastcall ITEMSFindBook(UNIT *hItem, BOOL fScroll)
{
	BOOKITEMMODSDATATBLDESC *ptBookModsDataTblDesc;
	ITEMSTXT *ptItemStats;
	BOOKSTXT *ptMod;
	int nIndex;
	int i;

	ptBookModsDataTblDesc = (BOOKITEMMODSDATATBLDESC *)ItemTblsGetBookDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptBookModsDataTblDesc)
		return -1;
	if (!ptItemStats)
		return ptBookModsDataTblDesc->nSize;
	if (!ptBookModsDataTblDesc->ptItemMods)
		return ptBookModsDataTblDesc->nSize;
	nIndex = -1;
	for (i = 0, ptMod = ptBookModsDataTblDesc->ptItemMods; i < (int)ptBookModsDataTblDesc->nSize; i++, ptMod++)
	{
		if (fScroll)
		{
			if (ptItemStats->code == ptMod->scrollspellcode)
			{
				nIndex = i;
				break;
			}
		}
		else
		{
			if (ptItemStats->code == ptMod->bookspellcode)
			{
				nIndex = i;
				break;
			}
		}
	}
	if (nIndex < 0)
		nIndex = ptBookModsDataTblDesc->nSize;
	return nIndex;
}

static __inline BOOL ITEMSMakeSetByRarity(UNIT *hItem, DWORD dwFlags)
{
	SETCHOICE atChoices[MAX_SET_CHOICES];
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	DWORD dwCode;
	int nLevel, nTotal, nCount, nRoll, i, j;
	WORD wVersion;

	nCount = 0;
	nTotal = 0;
	wVersion = ITEMSDataGetVersion(hItem);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1034
	D2ASSERT(ptItemStats);
	dwCode = ptItemStats->code;
	nLevel = ITEMSGetLevelId(hItem);
	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc();
#line 1039
	D2ASSERT(ptDataTblDesc);
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(i);
		if (ptSetMods->version > wVersion || ptSetMods->level > nLevel)
			continue;
		if (i == 29 && !(dwFlags & 1))
			continue;
		for (j = 0; j < 6; j++)
		{
			if (dwCode == ptSetMods->atItems[j].code)
			{
				atChoices[nCount].nSet = i;
				atChoices[nCount].nItem = j;
				atChoices[nCount].nRarity = ptSetMods->atItems[j].rarity;
				if (!atChoices[nCount].nRarity)
					atChoices[nCount].nRarity = 1;
				nTotal += atChoices[nCount].nRarity;
				nCount++;
			}
		}
	}
	if (!nTotal)
		return FALSE;
	nRoll = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nTotal);
	for (i = 0; i < nCount; i++)
	{
		if (nRoll < atChoices[i].nRarity)
			break;
		nRoll -= atChoices[i].nRarity;
	}
	if (i >= nCount)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, atChoices[i].nSet);
	ITEMSDataSetFlags(hItem, 16, 0);
	ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(atChoices[i].nSet);
	ITEMSModsApply(4, NULL, hItem, ptSetMods, atChoices[i].nItem, 0);
	return TRUE;
}

BOOL __fastcall ITEMSMakeSetClassic(UNIT *hItem);

BOOL __fastcall ITEMSMakeSet(UNIT *hItem, DWORD dwFlags)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeSetByRarity(hItem, dwFlags);
	return ITEMSMakeSetClassic(hItem);
}

BOOL __fastcall ITEMSMakeSetClassic(UNIT *hItem)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptSetInfo;
	DWORD dwSeed, dwStart, j;
	int nDurability, nMaxDurability, nSets, nSet, nItem, nIndex, i;
	WORD wVersion;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc();
#line 1101
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 1104
	D2ASSERT(ptItemStats);
	dwSeed = SeedGetLow((D2SEED *)ITEMSGetItemSeed(hItem));
	wVersion = ITEMSDataGetVersion(hItem);
	nDurability = StatsUnitGetValue(hItem, 72);
	nMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	StatsUnitSetValue(hItem, 72, ITEMSMagicMin(nDurability * 2, 255));
	StatsUnitSetValue(hItem, 73, ITEMSMagicMin(nMaxDurability * 2, 255));
	nItem = -1;
	nSet = -1;
	for (i = 0; i < (int)ptDataTblDesc->nSize; i++)
	{
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(i);
		if (ptSetMods->version >= 100)
			break;
	}
	nSets = i;
	dwStart = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nSets);
	for (i = 0; i < nSets; i++)
	{
		nIndex = (i + dwStart) % nSets;
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nIndex);
		if (ptSetMods->version > wVersion)
			continue;
#line 1140
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = ptSetMods->atItems; j < 6; j++, ptSetInfo++)
		{
#line 1144
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->code)
			{
				nItem = j;
				nSet = nIndex;
				break;
			}
		}
	}
	if (nItem != -1)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, nSet);
		ITEMSDataSetFlags(hItem, 16, 0);
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem(nSet);
		ITEMSModsApply(4, NULL, hItem, ptSetMods, nItem, 0);
		return TRUE;
	}
	SeedSet((D2SEED *)ITEMSGetItemSeed(hItem), dwSeed);
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQualityEx(UNIT *hItem, ITEMCREATE *ptCreate);

BOOL __fastcall ITEMSMakeHiQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeHiQualityEx(hItem, ptCreate);
	return ITEMSMakeHiQualityEx(hItem, ptCreate);
}

static __inline BOOL ITEMSAnyUntried(BYTE *abTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
		if (!abTried[j])
			return TRUE;
	return FALSE;
}

BOOL __fastcall ITEMSMakeHiQualityEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	HIQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	struct QUALITYITEMSTXT *ptHiqualityMods;
	BYTE abTried[10];
	BYTE *pbTried;
	int nCount, nIndex;

	ptDataTblDesc = (HIQUALITYITEMMODSDATATBLDESC *)ItemTblsGetQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc || !ptItemStats)
		return FALSE;
	nCount = ptDataTblDesc->nSize;
	memset(abTried, 0, sizeof(abTried));
	if (ITEMSGetTypeThrowable(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		nIndex = ITEMSRandom((D2SEED *)ITEMSGetItemSeed(hItem), nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (struct QUALITYITEMSTXT *)ItemTblsGetQualityItem(nIndex);
		if (!ptHiqualityMods)
			return FALSE;
		if (ITEMSModsTestQualityFits(hItem, (ITEMMODSREC3 *)ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ITEMSAnyUntried(abTried, nCount))
			return FALSE;
	}
	ITEMSDataSetUniqueOrSetRow(hItem, nIndex);
	ITEMSModsApply(1, NULL, hItem, ptHiqualityMods, 0, 0);
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return TRUE;
}

static __inline int ITEMSPercent(int nValue, int nPercent, int nMin)
{
	nValue = nValue * nPercent / 100;
	if (nValue < nMin)
		nValue = nMin;
	return nValue;
}

BOOL __fastcall ITEMSMakeLowQualityClassic(UNIT *hItem, ITEMCREATE *ptCreate)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)ItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ptItemStats->durability / 3;
			if (!dwMaxDurability)
				dwMaxDurability = 1;
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (ITEMSIsA(hItem, 45))
	{
		StatsUnitSetValue(hItem, 22, ITEMSPercent(StatsUnitGetBaseValue(hItem, 22), 75, 1));
		StatsUnitSetValue(hItem, 21, ITEMSPercent(StatsUnitGetBaseValue(hItem, 21), 75, 0));
		StatsUnitSetValue(hItem, 24, ITEMSPercent(StatsUnitGetBaseValue(hItem, 24), 75, 1));
		StatsUnitSetValue(hItem, 23, ITEMSPercent(StatsUnitGetBaseValue(hItem, 23), 75, 0));
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsUnitSetValue(hItem, 159, ITEMSPercent(StatsGetTotalValue(hItem, 159), 75, 0));
			StatsUnitSetValue(hItem, 160, ITEMSPercent(StatsGetTotalValue(hItem, 160), 75, 0));
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, 50))
	{
		nDefense = StatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		StatsUnitSetValue(hItem, 31, nDefense);
		fResult = TRUE;
	}
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQualityEx(UNIT *hItem, ITEMCREATE *ptCreate)
{
	LOWQUALITYITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwMaxDurability, dwDurability;
	int nDefense;
	BOOL fResult;

	ptDataTblDesc = (LOWQUALITYITEMMODSDATATBLDESC *)ItemTblsGetLowQualityItemDesc();
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	if (!ptDataTblDesc)
		return FALSE;
	if (!ptItemStats)
		return FALSE;
	ITEMSDataSetUniqueOrSetRow(hItem, SeedRand((D2SEED *)ITEMSGetItemSeed(hItem), ptDataTblDesc->nSize));
	fResult = FALSE;
	if (ITEMSTestTypeHasDurability(hItem))
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwMaxDurability = ITEMSPercent(ptItemStats->durability, 33, 1);
			dwDurability = ITEMSRandom(&hItem->tSeed, dwMaxDurability / 2) + dwMaxDurability / 2;
			if (dwDurability <= 0)
				dwDurability = 1;
			StatsUnitSetValue(hItem, 72, dwDurability);
			StatsUnitSetValue(hItem, 73, dwMaxDurability);
		}
	}
	if (ITEMSIsA(hItem, 45))
	{
		StatsUnitSetValue(hItem, 22, ITEMSPercent(StatsUnitGetBaseValue(hItem, 22), 75, 1));
		StatsUnitSetValue(hItem, 21, ITEMSPercent(StatsUnitGetBaseValue(hItem, 21), 75, 0));
		StatsUnitSetValue(hItem, 24, ITEMSPercent(StatsUnitGetBaseValue(hItem, 24), 75, 1));
		StatsUnitSetValue(hItem, 23, ITEMSPercent(StatsUnitGetBaseValue(hItem, 23), 75, 0));
		if (ITEMSGetTypeThrowable(hItem))
		{
			StatsUnitSetValue(hItem, 159, ITEMSPercent(StatsGetTotalValue(hItem, 159), 75, 0));
			StatsUnitSetValue(hItem, 160, ITEMSPercent(StatsGetTotalValue(hItem, 160), 75, 0));
		}
		fResult = TRUE;
	}
	else if (ITEMSIsA(hItem, 50))
	{
		nDefense = StatsUnitGetBaseValue(hItem, 31) * 75 / 100;
		if (nDefense <= 0)
			nDefense = 1;
		StatsUnitSetValue(hItem, 31, nDefense);
		fResult = TRUE;
	}
	ITEMSAddRandomSkillStats(hItem, ptCreate);
	return fResult;
}

BOOL __fastcall ITEMSMakeLowQuality(UNIT *hItem, ITEMCREATE *ptCreate)
{
	if (ITEMSDataGetVersion(hItem) >= 1)
		return ITEMSMakeLowQualityEx(hItem, ptCreate);
	return ITEMSMakeLowQualityClassic(hItem, ptCreate);
}

#define UNIT_ITEM			4
UNIT *__fastcall SUnitGetNextInList(UNIT *ptUnit);
void __fastcall SUnitFree(GAME *ptGame, UNIT *ptUnit);
void __fastcall ITEMSFreeAll(GAME *ptGame)
{
	UNIT *hUnit, *hNext;
	int i;

	for (i = 0; i < 128; i++)
	{
		for (hNext = ptGame->pUnitList[UNIT_ITEM][i]; hNext; )
		{
			hUnit = hNext;
			hNext = SUnitGetNextInList(hUnit);
			SUnitFree(ptGame, hUnit);
		}
	}
}
