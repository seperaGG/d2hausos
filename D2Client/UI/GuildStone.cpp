#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UI\\GuildStone.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"
#include "D2Lang.imports.h"
#include "D2Common.imports.h"

static DWORD sgdwGuildStoneFont1 = 1;
static DWORD sgdwGuildStoneFont4 = 4;
static DWORD sgdwGuildStoneColor = 4;
static int sgnGuildStoneListY = 126;
static int sgnGuildStoneListX = 339;
static int sgnGuildStoneRowY = 27;
static int sgnGuildStoneRowH = 21;
static int sgnGuildStone100fa7f8 = 140;
static int sgnGuildStoneLeftX = 35;
static int sgnGuildStoneRightX = 152;
static int sgnGuildStoneThumbEnd;
static int sgnGuildStoneUnused1013d864 = 0;
static int sgnGuildStoneSelected = 0;
static int sgnGuildStoneThumbStart = 0;
DWORD sgdwGuildStone1013d870 = 0;
static HCELFILE sghGuildStoneBckg = { 0 };
static HCELFILE sghGuildStoneButton = { 0 };
static HCELFILE sghGuildStoneClickBox = { 0 };
static HCELFILE sghGuildStoneScrollBar = { 0 };
static HCELFILE sghGuildStoneIcon = { 0 };
static DWORD sgdwGuildStone1013d888 = 0;
static DWORD sgdwGuildStone1013d88c = 0;
static DWORD sgdwGuildStone1013d890 = 0;
static DWORD sgdwGuildStone1013d894 = 0;
static DWORD sgdwGuildStone1013d898 = 0;
static DWORD sgdwGuildStone1013d89c = 0;
static DWORD sgdwGuildStoneUpHeld = 0;
static DWORD sgdwGuildStoneDownHeld = 0;
static DWORD sgdwGuildStone1013d8a8 = 0;
static BOOL sgfGuildStoneLeader = 0;
static DWORD sgdwGuildStoneBusy = 0;
static int sgnGuildStoneMembers = 0;
static int sgnGuildStoneTop = 0;
static int sgnGuildStoneThumb = 0;
static DWORD sgdwGuildStoneFrames = 0;
static DWORD sgdwGuildStoneSent = 0;
static EditBoxWrapper *sgpGuildStoneEdit1 = 0;
static EditBoxWrapper *sgpGuildStoneEdit2 = 0;

static void UIGuildStoneFree(void);
static void UIGuildStoneCommitEditText(void);
static BOOL __fastcall UIGuildStoneOnEditEnd(void);
static void __fastcall UIGuildStoneDrawMember(DWORD dwMember, int nRow, BOOL fSelected);

struct GUILDMEMBERCOPY
{
 	const char	*pszName;
 	BYTE		field_04;
 	BYTE		field_05;
 	WORD		field_06;
 	DWORD		field_08;
 	DWORD		field_0c;
};

#define GUILDSTONE_THUMB(nStep)	((int)((DWORD)((nStep) * 22) >> 7))

#define GUILDSTONE_HOVER(dwString, nX, nY) \
	D2WinFontSetHoverText(D2LangStrGetStringByIndex(dwString), nX, nY, 0, 1)

int __fastcall UIGuildStoneFindMemberRow(int nX, int nY, BYTE *pbBox)
{
	int nTop;
	int i;

	*pbBox = 0;
	if (nX > 354 && nX < 597 && nY > 140 && nY < 410)
	{
		nTop = sgnGuildStone100fa7f8;
		for (i = 0; i < 11; i++, nTop += sgnGuildStoneRowH)
		{
			if (nY >= nTop && nY <= nTop + 13)
			{
				if (nX >= 355 && nX <= 368)
					*pbBox = 1;
				return i;
			}
		}
	}
	return -1;
}

static __inline void UIGuildStoneDrawText(const void *pwszText, int nX, int nY, DWORD dwColor, BOOL fLeader)
{
	if (fLeader)
		nY = 88;
	D2WinFontDrawText(pwszText, nX, nY, dwColor, 0);
}

static __inline void UIGuildStoneSetHover(const void *pwszText, int nX, int nY)
{
	D2WinFontSetHoverText(pwszText, nX, nY, 0, 1);
}

static __inline void UIGuildStoneDrawNumber(unsigned __int64 qwValue, int nX, int nY)
{
	char szNumber[1024];
	Unicode wszNumber[1024];

	_i64toa((__int64)qwValue, szNumber, 10);
	D2LangUnicodetoUnicode(wszNumber, szNumber, 1024);
	D2WinFontDrawText(wszNumber, nX, nY, 0, 0);
}

static __inline int UIGuildStoneThumbRange(int nTop, int nStep, int *pnStart)
{
	int nLast;

	if (nTop == 0)
	{
		*pnStart = 0;
		return GUILDSTONE_THUMB(nStep);
	}
	if (nTop >= sgnGuildStoneMembers - 11)
	{
		*pnStart = 22 - GUILDSTONE_THUMB(nStep);
		if ((DWORD)*pnStart > 22)
			*pnStart = 22;
		return 22;
	}
	nLast = GUILDSTONE_THUMB(nStep);
	nStep = nTop * 22 / sgnGuildStoneMembers;
	*pnStart = nStep < 0 ? 0 : nStep;
	nLast += *pnStart;
	if (nLast > 22)
		return 22;
	return nLast;
}

void __fastcall UIGuildStoneDrawPanel(void)
{

	unsigned __int64 qwGold;
	D2CELCONTEXT tCelContext;
	D2CELCONTEXT tIconContext;
	BYTE abColors[256];

	DWORD dwGuild;
	DWORD dwMember;
	const char *pszText;
	const WORD *pwszText;
	TEXTLINE *ptLine;
	TEXTLINE *ptNext;
	WORD *pwszEnd;
	DWORD dwString;
	DWORD dwFrames;
	int nLeader;
	int nIndex;
	int nRow;
	int nMember;
	int nStep;
	int nStart, nEnd;
	int nCount;
	int nX, nY;
	int nTop, nLast;
	int nWidth;
	int nLength;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	if (!sghGuildStoneBckg)
		return;
	tCelContext.hCelFile = sghGuildStoneBckg;
	tCelContext.dwFrame = 0;
	D2GfxScaleDrawCel(&tCelContext, 0, 258, -1, 5, 0);
	tCelContext.dwFrame = 1;
	D2GfxScaleDrawCel(&tCelContext, 256, 258, -1, 5, 0);
	tCelContext.dwFrame = 2;
	D2GfxScaleDrawCel(&tCelContext, 512, 258, -1, 5, 0);
	tCelContext.dwFrame = 3;
	D2GfxScaleDrawCel(&tCelContext, 0, 434, -1, 5, 0);
	tCelContext.dwFrame = 4;
	D2GfxScaleDrawCel(&tCelContext, 256, 434, -1, 5, 0);
	tCelContext.dwFrame = 5;
	D2GfxScaleDrawCel(&tCelContext, 512, 434, -1, 5, 0);
	dwGuild = GuildGetData();
	if (dwGuild)
	{
		Unicode wszText[512];
		pszText = (const char *)GuildGetName_0qt(dwGuild);
		if (pszText)
		{
			D2LangUnicodetoUnicode(wszText, pszText, 512);
			D2WinFontSet(2);
			nX = 340 - D2WinFontGetTextWidth(wszText) / 2;
			D2WinFontDrawText(wszText, nX, 30, 0, 0);
		}
		D2WinFontSet(sgdwGuildStoneFont4);
		if (GuildEmblemIsChosen())
			GuildEmblemDrawChosen();
		else
		{
			memset(&tIconContext, 0, sizeof(tIconContext));
			abColors[1] = 10;
			abColors[2] = 5;
			tIconContext.hCelFile = sghGuildStoneIcon;
			tIconContext.dwDirection = 0;
			tIconContext.dwFrame = 0;
			D2GfxScaleDrawCel(&tIconContext, 26, 127, -1, 1, abColors);
		}
		D2WinFontSet(sgdwGuildStoneFont1);
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1661), sgnGuildStoneLeftX - 7, 340, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont4);
		if (sgpGuildStoneEdit2)
			sgpGuildStoneEdit2->Draw();
		else
		{
			pszText = (const char *)GuildGetWebLink_0j1(dwGuild);
			if (pszText)
			{
				D2LangUnicodetoUnicode(wszText, pszText, 512);
				nLength = D2LangUnicodestrlen(wszText);
				if (D2WinFontGetTextWidth(wszText) > 260)
				{
					pwszEnd = (WORD *)&wszText[nLength];
					do
					{
						*pwszEnd = 0;
						pwszEnd--;
					}
					while (D2WinFontGetTextWidth(wszText) > 260);
				}
				D2WinFontDrawText(wszText, sgnGuildStoneLeftX, 363, 0, 0);
			}
		}
		D2WinFontSet(sgdwGuildStoneFont1);
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1662), sgnGuildStoneLeftX - 7, 205, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont4);
		if (sgpGuildStoneEdit1)
			sgpGuildStoneEdit1->Draw();
		else
		{
			pszText = (const char *)GuildGetCharter_37z(dwGuild);
			if (pszText)
			{ DWORD dwLines;
				D2LangUnicodetoUnicode(wszText, pszText, 512);
				D2WinFontSet(sgdwGuildStoneFont4);
				ptLine = UITextCreateLines((const WCHAR *)wszText, &dwLines, 260);
				if (ptLine)
				{
					nY = 232;
					do
					{
						D2WinFontDrawText(ptLine->pwszText, sgnGuildStoneLeftX, nY, 0, 0);
						ptNext = ptLine->ptNext;
#line 628
						D2FREE2(ptLine->pwszText);
#line 629
						D2FREE2(ptLine);
						nY += 20;
						ptLine = ptNext;
					}
					while (ptNext);
				}
			}
		}
		D2WinFontSet(sgdwGuildStoneFont1);
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1663), sgnGuildStoneRightX, 64, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont4);
		qwGold = GuildsGetCounterB_jxu(dwGuild);
		UIGuildStoneDrawNumber(qwGold, sgnGuildStoneRightX, 85);
		D2WinFontSet(sgdwGuildStoneFont1);
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1664), sgnGuildStoneRightX, 109, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont4);
		if (GuildsGetNextRankThreshold_hdh(dwGuild) != 1600000 && GuildsGetNextRankThreshold_hdh(dwGuild) != 0)
			UIGuildStoneDrawNumber(GuildsGetNextRankThreshold_hdh(dwGuild), sgnGuildStoneRightX, 128);
		if (qwGold < 35000)
			dwString = 1692;
		else if (qwGold < 100000)
			dwString = 1693;
		else if (qwGold < 200000)
			dwString = 1694;
		else if (qwGold < 400000)
			dwString = 1695;
		else if (qwGold < 800000)
			dwString = 1696;
		else
			dwString = 1697;
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(dwString), sgnGuildStoneRightX, 149, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont1);
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1665), 339, 64, sgdwGuildStoneColor, FALSE);
		D2WinFontSet(sgdwGuildStoneFont4);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(1666);
		D2WinFontDrawText(pwszText, sgnGuildStoneListX, sgnGuildStoneListY, 7, 0);
		nY = sgnGuildStoneListY;
		nX = D2WinFontGetTextWidth(pwszText) + sgnGuildStoneListX + 8;
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1667), nX, nY, 7, FALSE);
		nY = sgnGuildStoneListY;
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1668), 510, nY, 7, FALSE);
		nY = sgnGuildStoneListY;
		UIGuildStoneDrawText(D2LangStrGetStringByIndex(1669), 565, nY, 7, FALSE);
		sgnGuildStoneMembers = (int)GuildsGetMembers_ne(dwGuild);
		dwMember = GuildsListGetNext_jz(dwGuild, 0);
		nLeader = 0;
		if (dwMember)
		{
			while (1)
			{
				if (GuildsGetMemberRank_hu(dwMember) - 2 == 0)
				{
					UIGuildStoneDrawMember(dwMember, 0, FALSE);
					break;
				}
				dwMember = GuildsListGetNext_jz(dwGuild, dwMember);
				nLeader++;
				if (!dwMember)
					break;
			}
		}
		nMember = 0;
		nRow = 0;
		nIndex = 0;
		dwMember = GuildsListGetNext_jz(dwGuild, 0);
		while (dwMember)
		{
			if (nIndex != nLeader)
			{
				if (nMember >= sgnGuildStoneTop && nMember < sgnGuildStoneTop + 11)
				{
					UIGuildStoneDrawMember(dwMember, nRow, nMember == sgnGuildStoneSelected);
					nRow++;
				}
				nMember++;
			}
			nIndex++;
			dwMember = GuildsListGetNext_jz(dwGuild, dwMember);
			if (nRow >= 11)
				break;
		}
		GuildsListGetNext_jz(dwGuild, 0);
		tCelContext.hCelFile = sghGuildStoneScrollBar;
		tCelContext.dwFrame = sgdwGuildStoneUpHeld ? 2 : 0;
		D2GfxScaleDrawCel(&tCelContext, 601, 121, -1, 5, 0);
		tCelContext.dwFrame = (sgdwGuildStoneDownHeld ? 2 : 0) + 1;
		D2GfxScaleDrawCel(&tCelContext, 601, 369, -1, 5, 0);
		if (sgnGuildStoneMembers > 11)
		{
			sgnGuildStoneThumbStart = 0;
			memset(&tIconContext, 0, sizeof(tIconContext));
			tIconContext.dwDirection = 0;
			tIconContext.hCelFile = sghGuildStoneScrollBar;
			nStep = 1408 / sgnGuildStoneMembers;
			nTop = sgnGuildStoneTop;
			tIconContext.dwFrame = 4;
			sgnGuildStoneThumbEnd = 0;
			nEnd = UIGuildStoneThumbRange(nTop, nStep, &nStart);
			D2GfxScaleDrawCel(&tIconContext, 601, (nStart * 5 + 65) * 2, -1, 5, 0);
			nLast = nStart;
			if (nStart < nEnd)
			{
				nY = (nStart * 5 + 70) * 2;
				nCount = nEnd - nStart;
				nLast = nStart + nCount;
				do
				{
					D2GfxScaleDrawCel(&tIconContext, 601, nY, -1, 5, 0);
					nY += 10;
				}
				while (--nCount);
			}
			D2GfxScaleDrawCel(&tIconContext, 601, (nLast * 5 + 70) * 2, -1, 5, 0);
			sgnGuildStoneThumbStart = nStart;
			sgnGuildStoneThumbEnd = nEnd;
		}
		UIInvDrawGoldButton(3);
	}
	tCelContext.hCelFile = UILoadBuySellFile();
	tCelContext.dwFrame = sgdwGuildStone1013d888 + 10;
	D2GfxScaleDrawCel(&tCelContext, 270, 419, -1, 5, 0);
	if (sgfGuildStoneLeader)
	{
		D2WinFontSet(10);
		pwszText = (const WORD *)D2LangStrGetStringByIndex(1671);
		tCelContext.hCelFile = sghGuildStoneButton;
		tCelContext.dwFrame = sgdwGuildStone1013d89c;
		D2GfxScaleDrawCel(&tCelContext, 330, 420, -1, 5, 0);
		nWidth = D2WinFontGetTextWidth(pwszText);
		if (sgdwGuildStone1013d89c)
			D2WinFontDrawTextWithMode(pwszText, 393 - nWidth / 2, 408, 0, 0, 4);
		else
			D2WinFontDrawTextWithMode(pwszText, 393 - nWidth / 2, 407, 0, 0, 4);
		D2WinFontSet(sgdwGuildStoneFont4);
	}
	if (sgdwGuildStoneBusy)
		return;
	if (UIDialogGetCount())
		return;
	nX = (int)CursorGetX();
	nY = (int)CursorGetY();
	sgdwGuildStoneFrames++;
	dwFrames = sgdwGuildStoneFrames;
	if (sgdwGuildStoneUpHeld && nX > 600 && nX < 615 && nY > 111 && nY < 121 && !(dwFrames & 7) && sgnGuildStoneMembers > 11)
	{
		sgnGuildStoneTop--;
		if (sgnGuildStoneSelected < sgnGuildStoneTop || sgnGuildStoneSelected > sgnGuildStoneTop + 11)
			sgnGuildStoneSelected = -1;
		if (sgnGuildStoneTop < 0)
			sgnGuildStoneTop = 0;
		nLast = sgnGuildStoneMembers - 1;
		if (sgnGuildStoneTop >= nLast)
			sgnGuildStoneTop = sgnGuildStoneMembers - 2;
		if (sgnGuildStoneTop <= 0)
			sgnGuildStoneThumb = 0;
		else
		{
			if (nLast != 0)
				sgnGuildStoneThumb = sgnGuildStoneTop * 248 / nLast;
			else
				sgnGuildStoneThumb = 0;
		}
	}
	if (sgdwGuildStoneDownHeld && nX > 600 && nX < 615 && nY > 359 && nY < 369 && !(dwFrames & 7) && sgnGuildStoneMembers > 11)
	{
		sgnGuildStoneTop++;
		if (sgnGuildStoneSelected < sgnGuildStoneTop || sgnGuildStoneSelected > sgnGuildStoneTop + 11)
			sgnGuildStoneSelected = -1;
		if (sgnGuildStoneTop < 0)
			sgnGuildStoneTop = 0;
		nLast = sgnGuildStoneMembers - 1;
		if (sgnGuildStoneTop >= nLast)
			sgnGuildStoneTop = sgnGuildStoneMembers - 2;
		if (sgnGuildStoneTop <= 0)
			sgnGuildStoneThumb = 0;
		else
		{
			if (nLast != 0)
				sgnGuildStoneThumb = sgnGuildStoneTop * 248 / nLast;
			else
				sgnGuildStoneThumb = 0;
		}
	}
	if (nX > 270 && nX < 310 && nY > 384 && nY < 424)
	{
		pwszText = (const WORD *)D2LangStrGetStringByIndex(4144);

		D2WinFontSetHoverText(pwszText, 280 - D2WinFontGetTextWidth(pwszText) / 2, 384, 0, 0);
	}
	if (nX > 26 && nX < 300 && nY > 347 && nY < 369 && sgfGuildStoneLeader)
		GUILDSTONE_HOVER(1679, 169, 363);
	if (sgfGuildStoneLeader && nX > 26 && nX < 75 && nY > 65 && nY < 135)
		GUILDSTONE_HOVER(1677, 50, 102);
	if (sgfGuildStoneLeader && nX > 26 && nX < 300 && nY > 226 && nY < 320)
		GUILDSTONE_HOVER(1678, 164, 255);
	if (nX >= 149 && nX < 301 && nY >= 73 && nY < 90)
	{
		UIGuildStoneSetHover(D2LangStrGetStringByIndex(1700), 225, 82);
		return;
	}
	if (nX >= 149 && nX < 301 && nY >= 119 && nY < 155)
	{
		UIGuildStoneSetHover(D2LangStrGetStringByIndex(1701), 225, 130);
		return;
	}
	if (nX >= 215 && nX < 302 && nY >= 172 && nY < 186)
		UIGuildStoneSetHover(D2LangStrGetStringByIndex(1702), 260, 183);
}

static void __fastcall UIGuildStoneDrawMember(DWORD dwMember, int nRow, BOOL fSelected)
{
	GUILDMEMBERCOPY tCopy;
	D2CELCONTEXT tCelContext;

	char szNumber[1024];

	BOOL fRank1;
	BOOL fLeader;
	DWORD dwString;
	const WORD *pwszKind;
	int nKindWidth;
	DWORD dwColor;
	__int64 nValue;
	int nX, nY;

	GuildsMemberSnapshot_c3w(dwMember, &tCopy);
	fLeader = FALSE;
	fRank1 = FALSE;
	switch (GuildsGetMemberRank_hu(dwMember))
	{
	case 1:
		fRank1 = TRUE;
		break;
	case 2:
		fLeader = TRUE;
		break;
	}
	switch (GuildsGetMemberClass_2fn(dwMember))
	{
	case 1:
		dwString = 1673;
		break;
	case 2:
		dwString = 1675;
		break;
	case 3:
		dwString = 1672;
		break;
	case 4:
		dwString = 1676;
		break;
	default:
		dwString = 1674;
		break;
	}
	Unicode wszName[32];
	D2LangUnicodetoUnicode(wszName, tCopy.pszName, 32);
	pwszKind = (const WORD *)D2LangStrGetStringByIndex(dwString);
	nKindWidth = D2WinFontGetTextWidth(pwszKind);
	if (!fLeader)
	{
		dwColor = fSelected ? 3 : 0;
		UIGuildStoneDrawText(wszName, sgnGuildStoneListX + 56, sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY, dwColor, fLeader);
		UIGuildStoneDrawText(pwszKind, sgnGuildStoneListX - nKindWidth / 2 + 189, sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY, dwColor, fLeader);
		nY = sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY;
		nX = sgnGuildStoneListX + 230;
		nValue = (__int64)(int)tCopy.field_05;
		Unicode wszNumber[1024];
		_i64toa(nValue, szNumber, 10);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 1024);
		UIGuildStoneDrawText(wszNumber, nX, nY, dwColor, fLeader);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghGuildStoneClickBox;
		tCelContext.dwFrame = fRank1 != 0;
		nY = sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY;
		tCelContext.dwDirection = 0;
		D2GfxScaleDrawCel(&tCelContext, sgnGuildStoneListX + 15, nY, -1, 5, 0);
	}
	else
	{
		UIGuildStoneDrawText(wszName, sgnGuildStoneListX + 56, sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY, 7, fLeader);
		UIGuildStoneDrawText(pwszKind, sgnGuildStoneListX - nKindWidth / 2 + 189, sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY, 7, fLeader);
		nX = sgnGuildStoneListX + 230;
		nValue = (__int64)(int)tCopy.field_05;
		Unicode wszNumber[1024];
		_i64toa(nValue, szNumber, 10);
		D2LangUnicodetoUnicode(wszNumber, szNumber, 1024);
		UIGuildStoneDrawText(wszNumber, nX, sgnGuildStoneRowH * nRow + sgnGuildStoneListY + sgnGuildStoneRowY, 7, fLeader);
	}
}

void __fastcall UIGuildStoneOnOpenRequest(void)
{
	if (!UIChangeState(27, 0, 0))
		return;
	if (!GuildGetData())
	{
		UIChangeState(27, 1, 0);
		MsgSendCommandThreeWords(79, 25, 0, 0);
		sgdwGuildStoneSent = 1;
		return;
	}
	sgdwGuildStone1013d8a8 = 0;
	sgdwGuildStone1013d89c = 0;
	sgdwGuildStone1013d888 = 0;
	sgdwGuildStone1013d88c = 0;
	sgdwGuildStone1013d890 = 0;
	sgdwGuildStone1013d894 = 0;
	sgdwGuildStone1013d898 = 0;
	sgdwGuildStoneUpHeld = 0;
	sgdwGuildStoneDownHeld = 0;
	sgdwGuildStone1013d870 = 0;
	sgdwGuildStoneBusy = 0;
	GameButtonsRelease();
	if (UIGetState(10))
		UIChangeState(10, 1, 0);
}

void __fastcall UIGuildStoneInitPanel(void)
{
	char szPath[260];
	DWORD dwGuild;
	DWORD dwMember;

	sgdwGuildStoneSent = 0;
	dwGuild = GuildGetData();
	if (!dwGuild)
		return;
	if (!sghGuildStoneBckg)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\steegstonebckg", "DATA\\GLOBAL");
		sghGuildStoneBckg = ArchiveLoadCel(szPath, 0);
	}
	if (!sghGuildStoneButton)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\mediumbuttonblank", "DATA\\GLOBAL");
		sghGuildStoneButton = ArchiveLoadCel(szPath, 0);
	}
	if (!sghGuildStoneClickBox)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\clickbox", "DATA\\GLOBAL");
		sghGuildStoneClickBox = ArchiveLoadCel(szPath, 0);
	}
	if (!sghGuildStoneScrollBar)
	{
		wsprintfA(szPath, "%s\\ui\\panel\\scrollbar", "DATA\\GLOBAL");
		sghGuildStoneScrollBar = ArchiveLoadCel(szPath, 0);
	}
	if (!sghGuildStoneIcon)
		sghGuildStoneIcon = UILoadCel("Panel\\icon01");
	sgnGuildStoneSelected = -1;
	sgnGuildStoneTop = 0;
	sgnGuildStoneThumb = 0;
	dwMember = GuildsListFindByName_ba8(dwGuild, UnitGetPlrInfo_n3(UnitGetPlayer()));
	if (dwMember)
		sgfGuildStoneLeader = GuildsGetMemberRank_hu(dwMember) == 2;
	else
		sgfGuildStoneLeader = FALSE;
}

void __fastcall UIGuildStoneShutdownPanel(void)
{
	if (!sgdwGuildStoneSent)
	{
		MsgSendCommandThreeWords(79, 25, 0, 0);
		sgdwGuildStoneSent = 1;
	}
	UIGuildStoneFree();
}

static void UIGuildStoneFree(void)
{
	if (sghGuildStoneBckg)
	{
		ArchiveFreeCel(sghGuildStoneBckg);
		sghGuildStoneBckg = NULL;
	}
	if (sghGuildStoneButton)
	{
		ArchiveFreeCel(sghGuildStoneButton);
		sghGuildStoneButton = NULL;
	}
	if (sghGuildStoneClickBox)
	{
		ArchiveFreeCel(sghGuildStoneClickBox);
		sghGuildStoneClickBox = NULL;
	}
	if (sghGuildStoneScrollBar)
	{
		ArchiveFreeCel(sghGuildStoneScrollBar);
		sghGuildStoneScrollBar = NULL;
	}
	if (sghGuildStoneIcon)
	{
		ArchiveFreeCel(sghGuildStoneIcon);
		sghGuildStoneIcon = NULL;
	}
	if (sgpGuildStoneEdit1)
	{
		delete sgpGuildStoneEdit1;
		sgpGuildStoneEdit1 = NULL;
	}
	if (sgpGuildStoneEdit2)
	{
		delete sgpGuildStoneEdit2;
		sgpGuildStoneEdit2 = NULL;
	}
	sgdwGuildStoneBusy = 0;
}

void __stdcall UIGuildStoneOnMouseDown(_PARAMS *ptMsg)
{
	GUILDMEMBERCOPY tCopy;
	DWORD dwGuild;
	DWORD dwMember;
	DWORD dwRank;
	BOOL fLeader;
	BYTE bBox;
	int nX, nY;
	WORD wX;
	BOOL fSend;
	int n;

	wX = (WORD)ptMsg->dwLParam;
	nX = wX;
	nY = (int)(ptMsg->dwLParam >> 16);
	sgdwGuildStone1013d8a8 = 0;
	sgdwGuildStone1013d89c = 0;
	sgdwGuildStone1013d888 = 0;
	sgdwGuildStone1013d88c = 0;
	sgdwGuildStone1013d890 = 0;
	sgdwGuildStone1013d894 = 0;
	sgdwGuildStone1013d898 = 0;
	sgdwGuildStoneUpHeld = 0;
	sgdwGuildStoneDownHeld = 0;
	sgdwGuildStone1013d870 = 0;
	if (sgdwGuildStoneBusy)
	{
		UIGuildStoneCommitEditText();
		sgdwGuildStoneBusy = 0;
	}
	else
	{
		fLeader = sgfGuildStoneLeader;
		if (nX > 270 && nX < 310 && nY > 384 && nY < 424)
			sgdwGuildStone1013d888 = 1;
		else if (nX > 213 && nX < 290 && nY > 166 && nY < 183)
			sgdwGuildStone1013d870 = 1;
		else if (nX > 26 && nX < 300 && nY > 347 && nY < 369)
			sgdwGuildStone1013d890 = 1;
		else if (fLeader && nX > 26 && nX < 75 && nY > 65 && nY < 135)
			sgdwGuildStone1013d898 = 1;
		else if (fLeader && nX > 26 && nX < 300 && nY > 226 && nY < 320)
			sgdwGuildStone1013d894 = 1;
		else if (nX > 600 && nX < 615 && nY > 111 && nY < 121)
		{
			sgdwGuildStoneUpHeld = 1;
			sgdwGuildStoneFrames = 0;
		}
		else if (nX > 600 && nX < 615 && nY > 359 && nY < 369)
		{
			sgdwGuildStoneDownHeld = 1;
			sgdwGuildStoneFrames = 0;
		}
		else if (fLeader && nX > 340 && nX < 465 && nY > 385 && nY < 424)
			sgdwGuildStone1013d89c = 1;
		else if (nX > 600 && nX < 615 && nY > 127 && nY < 359)
			sgdwGuildStone1013d8a8 = 1;
		if (nY >= 432)
			return;
		if (!(fLeader && nX > 340 && nX < 465 && nY > 385 && nY < 424))
		{
			dwGuild = GuildGetData();
			sgnGuildStoneSelected = UIGuildStoneFindMemberRow(nX, nY, &bBox);
			if (sgnGuildStoneSelected != -1)
			{
				sgnGuildStoneSelected += sgnGuildStoneTop;
				if (sgnGuildStoneSelected != -1 && dwGuild && bBox && sgfGuildStoneLeader)
				{
					dwGuild = GuildGetData();
					if (dwGuild)
					{
						n = 0;
						for (dwMember = GuildsListGetNext_jz(dwGuild, 0); dwMember; dwMember = GuildsListGetNext_jz(dwGuild, dwMember))
						{
							if (GuildsGetMemberRank_hu(dwMember) == 2)
								continue;
							if (n == sgnGuildStoneSelected)
								break;
							n++;
						}
						if (dwMember)
						{
							GuildsMemberSnapshot_c3w(dwMember, &tCopy);
							dwRank = GuildsUnpackField_75ed(tCopy.field_08);
							fSend = TRUE;
							if (dwRank == 1)
								dwRank = 0;
							else if (dwRank == 0)
								dwRank = 1;
							else
								fSend = FALSE;
							if (fSend)
							{
								MsgSendGuildMember(0, tCopy.pszName, dwRank);
								GuildsSetMemberRank_16(dwMember, dwRank);
							}
						}
					}
				}
			}
		}
		else
		{
			ptMsg->dwHandled = 1;
			ptMsg->dwResult = 0;
			SMsgBreakHandlerChain(ptMsg);
			return;
		}
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static void UIGuildStoneCommitEditText(void)
{
	char szText[260];
	DWORD dwGuild;

	dwGuild = GuildGetData();
	if (sgpGuildStoneEdit1)
	{
		sgpGuildStoneEdit1->GetText((DWORD)szText);
		if (strlen(szText))
			szText[256] = '\0';
		else
			szText[0] = '\0';
		MsgSendGuildSetText(1, szText);
		GuildSetCharter_15x(dwGuild, szText);
		if (sgpGuildStoneEdit1)
			delete sgpGuildStoneEdit1;
		sgpGuildStoneEdit1 = NULL;
		return;
	}
	if (sgpGuildStoneEdit2)
	{
		sgpGuildStoneEdit2->GetText((DWORD)szText);
		if (strlen(szText))
			szText[218] = '\0';
		else
			szText[0] = '\0';
		MsgSendGuildSetText(0, szText);
		GuildSetWebLink_198(dwGuild, szText);
		if (sgpGuildStoneEdit2)
			delete sgpGuildStoneEdit2;
		sgpGuildStoneEdit2 = NULL;
	}
}

static inline DWORD UIGuildStoneGetSelectedGuild(void)
{
	DWORD dwGuild;

	dwGuild = GuildGetData();
	if (!dwGuild || sgnGuildStoneSelected == -1)
		return 0;
	return dwGuild;
}

void __stdcall UIGuildStoneOnMouseUp(_PARAMS *ptMsg)
{
	DWORD dwGuild;
	DWORD dwMember;
	const char *pszText;
	const char *pszAddress;
	int nX, nY;
	int nLast;
	int n;

	dwGuild = GuildGetData();
	if (!dwGuild)
		return;
	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgdwGuildStone1013d888 && nX > 270 && nX < 310 && nY > 384 && nY < 424)
	{
		UIChangeState(27, 1, 0);
		if (!sgdwGuildStoneSent)
		{
			MsgSendCommandThreeWords(79, 25, 0, 0);
			sgdwGuildStoneSent = 1;
		}
		UIGuildStoneFree();
	}
	else if (sgdwGuildStone1013d870 && nX > 213 && nX < 290 && nY > 166 && nY < 183)
		UICreateNumberBox(5);
	else if (sgdwGuildStone1013d890 && nX > 26 && nX < 300 && nY > 347 && nY < 369)
	{
		DWORD cbData;
		DWORD dwType;

		if (sgfGuildStoneLeader)
		{
			sgpGuildStoneEdit2 = new EditBoxWrapper(34, 363, 260, 1, 0, 218, UIGuildStoneOnEditEnd, sgdwGuildStoneFont4);
			pszText = (const char *)GuildGetWebLink_0j1(dwGuild);
			if (strlen(pszText))
				sgpGuildStoneEdit2->SetText((DWORD)pszText);
			sgpGuildStoneEdit2->SetDigitsOnly(0);
			sgpGuildStoneEdit2->SetKeyRepeat(1);
			sgdwGuildStoneBusy = 1;
		}
		else
		{
			pszAddress = (const char *)GuildGetWebLink_0j1(dwGuild);
			if (pszAddress)
			{
				HKEY hKey;
				PROCESS_INFORMATION tProcess;
				STARTUPINFOA tStartup;
				char szKey[1024];
				char szCommandKey[1024];

				SetForegroundWindow(GetDesktopWindow());
				char szClass[2048] = "";
				sprintf(szKey, "%s\\.html", "SOFTWARE\\Classes");
				cbData = 0;
				if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, szKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
				{
					cbData = 1024;
					if (RegQueryValueExA(hKey, NULL, NULL, &dwType, (BYTE *)szClass, &cbData) != ERROR_SUCCESS)
						RegCloseKey(hKey);
					else if (RegCloseKey(hKey) == ERROR_SUCCESS)
					{
						sprintf(szCommandKey, "%s\\%s\\shell\\open\\command", "SOFTWARE\\Classes", szClass);
						char szCommand[1024] = "";
						cbData = 0;
						if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, szCommandKey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
						{
							cbData = 1024;
							if (RegQueryValueExA(hKey, NULL, NULL, &dwType, (BYTE *)szCommand, &cbData) != ERROR_SUCCESS)
								RegCloseKey(hKey);
							else if (RegCloseKey(hKey) == ERROR_SUCCESS)
							{
								strcat(szCommand, " ");
								strcat(szCommand, pszAddress);
								SMemZero(&tStartup, sizeof(STARTUPINFOA));
								tStartup.cb = sizeof(STARTUPINFOA);
								if (CreateProcessA(NULL, szCommand, NULL, NULL, FALSE, NORMAL_PRIORITY_CLASS, NULL, NULL, &tStartup, &tProcess))
								{
									CloseHandle(tProcess.hThread);
									CloseHandle(tProcess.hProcess);
								}
							}
						}
					}
				}
			}
		}
	}
	else if (sgdwGuildStone1013d898 && sgfGuildStoneLeader && nX > 26 && nX < 75 && nY > 65 && nY < 135)
	{
		UIChangeState(27, 1, 0);
		UIGuildStoneFree();
		UIChangeState(32, 0, 0);
	}
	else if (sgdwGuildStone1013d894 && sgfGuildStoneLeader && nX > 26 && nX < 300 && nY > 226 && nY < 320)
	{
		sgpGuildStoneEdit1 = new EditBoxWrapper(34, 232, 260, 5, 0, 256, UIGuildStoneOnEditEnd, sgdwGuildStoneFont4);
		pszText = (const char *)GuildGetCharter_37z(dwGuild);
		if (strlen(pszText))
			sgpGuildStoneEdit1->SetText((DWORD)pszText);
		sgpGuildStoneEdit1->SetDigitsOnly(0);
		sgpGuildStoneEdit1->SetKeyRepeat(1);
		sgdwGuildStoneBusy = 1;
	}
	else if (sgfGuildStoneLeader && nX > 340 && nX < 465 && nY > 385 && nY < 424 && sgdwGuildStone1013d89c)
	{
		if (UIGuildStoneGetSelectedGuild())
		{
			dwGuild = GuildGetData();
			if (dwGuild)
			{
				n = 0;
				for (dwMember = GuildsListGetNext_jz(dwGuild, 0); dwMember; dwMember = GuildsListGetNext_jz(dwGuild, dwMember))
				{
					if (GuildsGetMemberRank_hu(dwMember) == 2)
						continue;
					if (n == sgnGuildStoneSelected)
						break;
					n++;
				}
				if (dwMember)
				{
					GUILDMEMBERCOPY tCopy;
					GuildsMemberSnapshot_c3w(dwMember, &tCopy);
					MsgSendGuildMember(1, tCopy.pszName, 0);
				}
			}
		}
	}
	else if (sgdwGuildStoneUpHeld && nX > 600 && nX < 615 && nY > 111 && nY < 121)
		;
	else if (sgdwGuildStoneDownHeld && nX > 600 && nX < 615 && nY > 359 && nY < 369)
		;
	else if (sgdwGuildStone1013d8a8 && nX > 600 && nX < 615 && nY > 127 && nY < 359 && sgnGuildStoneMembers > 11)
	{
		if (nY > sgnGuildStoneThumb + 129)
		{
			sgnGuildStoneTop += 11;
			if (sgnGuildStoneSelected < sgnGuildStoneTop || sgnGuildStoneSelected > sgnGuildStoneTop + 11)
				sgnGuildStoneSelected = -1;
			if (sgnGuildStoneTop < 0)
				sgnGuildStoneTop = 0;
			nLast = sgnGuildStoneMembers - 1;
			if (sgnGuildStoneTop >= nLast)
				sgnGuildStoneTop = sgnGuildStoneMembers - 2;
			if (sgnGuildStoneTop <= 0 || nLast == 0)
				sgnGuildStoneThumb = 0;
			else
				sgnGuildStoneThumb = sgnGuildStoneTop * 248 / nLast;
		}
		else if (nY < sgnGuildStoneThumb + 121)
		{
			sgnGuildStoneTop -= 11;
			if (sgnGuildStoneSelected < sgnGuildStoneTop || sgnGuildStoneSelected > sgnGuildStoneTop + 11)
				sgnGuildStoneSelected = -1;
			if (sgnGuildStoneTop < 0)
				sgnGuildStoneTop = 0;
			nLast = sgnGuildStoneMembers - 1;
			if (sgnGuildStoneTop >= nLast)
				sgnGuildStoneTop = sgnGuildStoneMembers - 2;
			if (sgnGuildStoneTop <= 0 || nLast == 0)
				sgnGuildStoneThumb = 0;
			else
				sgnGuildStoneThumb = sgnGuildStoneTop * 248 / nLast;
		}
	}
	sgdwGuildStone1013d8a8 = 0;
	sgdwGuildStone1013d89c = 0;
	sgdwGuildStone1013d888 = 0;
	sgdwGuildStone1013d88c = 0;
	sgdwGuildStone1013d890 = 0;
	sgdwGuildStone1013d894 = 0;
	sgdwGuildStone1013d898 = 0;
	sgdwGuildStoneUpHeld = 0;
	sgdwGuildStoneDownHeld = 0;
	sgdwGuildStone1013d870 = 0;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

static BOOL __fastcall UIGuildStoneOnEditEnd(void)
{
	UIGuildStoneCommitEditText();
	sgdwGuildStoneBusy = 0;
	return FALSE;
}

void __stdcall UIGuildStoneOnKeyClose(_PARAMS *ptMsg)
{
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (sgdwGuildStoneBusy)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
		return;
	}
	UIChangeState(27, 1, 0);
	if (!sgdwGuildStoneSent)
	{
		MsgSendCommandThreeWords(79, 25, 0, 0);
		sgdwGuildStoneSent = 1;
	}
	UIGuildStoneFree();
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIGuildStoneOnRightKey(_PARAMS *ptMsg)
{
	if (sgdwGuildStoneBusy)
	{
		if (sgpGuildStoneEdit1)
		{
			if (sgpGuildStoneEdit1->OnArrowRight(ptMsg))
				return;
		}
		else if (sgpGuildStoneEdit2 && sgpGuildStoneEdit2->OnArrowRight(ptMsg))
			return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIGuildStoneOnLeftKey(_PARAMS *ptMsg)
{
	if (sgdwGuildStoneBusy)
	{
		if (sgpGuildStoneEdit1)
		{
			if (sgpGuildStoneEdit1->OnArrowLeft(ptMsg))
				return;
		}
		else if (sgpGuildStoneEdit2 && sgpGuildStoneEdit2->OnArrowLeft(ptMsg))
			return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __stdcall UIGuildStoneOnChar(_PARAMS *ptMsg)
{
	if (sgdwGuildStoneBusy)
	{
		if (sgpGuildStoneEdit1)
		{
			if (sgpGuildStoneEdit1->OnChar(ptMsg))
				return;
		}
		else if (sgpGuildStoneEdit2 && sgpGuildStoneEdit2->OnChar(ptMsg))
			return;
	}
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

DWORD __fastcall UIGuildStoneDrawEmblem(BYTE nIcon, BYTE bColor1, BYTE bColor2)
{
	D2CELCONTEXT tCelContext;
	BYTE abColors[256];
	HCELFILE hCelFile;

	hCelFile = GuildEmblemGetPicture(nIcon);
	abColors[2] = bColor2;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = hCelFile;
	abColors[1] = bColor1;
	tCelContext.dwDirection = 0;
	tCelContext.dwFrame = 0;
	return D2GfxScaleDrawCel(&tCelContext, 26, 127, -1, 1, abColors);
}

void __fastcall UIGuildStoneOnGoldBoxEnd(void)
{
}
