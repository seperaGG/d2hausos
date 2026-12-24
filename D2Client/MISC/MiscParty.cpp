#include "D2Client.h"

static HCELFILE sgahPetIcons[NUM_PETICONS] = {0};
static int sgnPetIconMode = 0;
static BYTE sgabPetColors[3] = {0};
static void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType);
static void __fastcall PartyDrawLabel(WORD *pwszText, int nX, int nY, DWORD dwArg);
static void __fastcall PartyDrawCount(int nCount, int nX);
void __stdcall PartyOnKeySelectUnit(_PARAMS *ptMsg);

void __fastcall PartyLoadIcons(void)
{
	char aszIcons[NUM_PETICONS][32] = {
		"Hireables\\AmazonIcon", "Hireables\\SorceressIcon", "Hireables\\BarbarianIcon",
		"Hireables\\PaladinIcon", "Hireables\\NecromancerIcon", "Hireables\\RogueIcon",
		"Hireables\\Act2HireableIcon", "Hireables\\Act3HireableIcon", "Hireables\\SkeletonIcon",
		"Hireables\\SkeletonMageIcon", "Hireables\\RevivedIcon", "Hireables\\earthgolumicon",
		"Hireables\\bloodgolumicon", "Hireables\\metalgolumicon", "Hireables\\firegolumicon",
		"Hireables\\ValkarieIcon"};
	int i;

	for (i = 0; i < NUM_PETICONS; i++)
		sgahPetIcons[i] = UILoadCel(aszIcons[i]);
}

void __fastcall PartyFreeIcons(void)
{
	int i;

	for (i = 0; i < NUM_PETICONS; i++)
	{
		ArchiveFreeCel(sgahPetIcons[i]);
		sgahPetIcons[i] = NULL;
	}
}

static __inline void PartyDrawMembers(D2CELCONTEXT *ptCelContext, WORD wParty, DWORD dwPlayerId, int *pnX, int *pnY, int *pnStep, BOOL *pfDrawn)
{
	ROSTERINFO *ptRoster;
	HCELFILE hCel;
	DWORD dwId;
	const char *pszName;

	for (ptRoster = RosterGetNext(NULL); ptRoster; ptRoster = RosterGetNext(ptRoster))
	{
		if (wParty != RosterGetSharedParty(ptRoster))
			continue;
		dwId = RosterGetUnitId(ptRoster);
		if (dwId == dwPlayerId)
			continue;
		switch (RosterGetClass(ptRoster))
		{
		case 0:
			hCel = sgahPetIcons[0];
			break;
		case 1:
			hCel = sgahPetIcons[1];
			break;
		case 4:
			hCel = sgahPetIcons[2];
			break;
		case 3:
			hCel = sgahPetIcons[3];
			break;
		case 2:
			hCel = sgahPetIcons[4];
			break;
		default:
			continue;
		}
		if (!hCel)
			continue;
		PartyDrawLifeBar(dwId, *pnX, 0);
		pszName = RosterGetName(ptRoster);
		Unicode wszText[60];
		Unicode::toUnicode(wszText, pszName, 60);
		PartyDrawLabel((WORD *)wszText, *pnX, *pnY, 0);
		if (*pnStep)
		{
			*pnY -= *pnStep;
			*pnStep = 0;
		}
		else
		{
			*pnStep = 10;
			*pnY += 10;
		}
		ptCelContext->hCelFile = hCel;
		ptCelContext->dwFrame = 0;
		D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
		*pnX += 56;
		*pfDrawn = TRUE;
	}
}

static __inline void PartyDrawHireling(D2CELCONTEXT *ptCelContext, UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep, BOOL *pfDrawn)
{
	UNIT *ptUnit;
	HCELFILE hCel;
	DWORD dwPet;
	int i;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 7);
	if (dwPet != (DWORD)-1)
	{
		switch (RosterPetsGetClass(dwPet))
		{
		case 271:
			hCel = sgahPetIcons[5];
			break;
		case 338:
			hCel = sgahPetIcons[6];
			break;
		case 359:
			hCel = sgahPetIcons[7];
			break;
		default:
			hCel = NULL;
			break;
		}
		if (hCel)
		{
			PartyDrawLifeBar(dwPet, *pnX, 7);
			ptUnit = UnitGetFromId(dwPet, 1);
			if (ptUnit)
			{
				Unicode wszText[60];
				for (i = 0; i < 30; i++)
					((DWORD *)wszText)[i] = 0;
				D2LangUnicodestrncpy(wszText, UnitGetName(ptUnit), 60);
				wszText[59] = 0;
				PartyDrawLabel((WORD *)wszText, *pnX, *pnY, 0);
			}
			if (*pnStep)
			{
				*pnY -= *pnStep;
				*pnStep = 0;
			}
			else
			{
				*pnStep = 10;
				*pnY += 10;
			}
			ptCelContext->hCelFile = hCel;
			ptCelContext->dwFrame = 0;
			D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
			*pnX += 56;
			*pfDrawn = TRUE;
		}
	}
}

static __inline void PartyDrawGolem(D2CELCONTEXT *ptCelContext, UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep, BOOL *pfDrawn)
{
	HCELFILE hCel;
	DWORD dwPet;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 3);
	if (dwPet != (DWORD)-1)
	{
		switch (RosterPetsGetClass(dwPet))
		{
		case 289:
			hCel = sgahPetIcons[11];
			break;
		case 290:
			hCel = sgahPetIcons[12];
			break;
		case 291:
			hCel = sgahPetIcons[13];
			break;
		case 292:
			hCel = sgahPetIcons[14];
			break;
		default:
			hCel = NULL;
			break;
		}
		if (hCel)
		{
			PartyDrawLifeBar(dwPet, *pnX, 3);
			Unicode wszText[60];
			D2LangUnicodestrcpy(wszText, D2LangStrGetStringByIndex(4052));
			PartyDrawLabel((WORD *)wszText, *pnX, *pnY, 0);
			if (*pnStep)
			{
				*pnY -= *pnStep;
				*pnStep = 0;
			}
			else
			{
				*pnStep = 10;
				*pnY += 10;
			}
			ptCelContext->hCelFile = hCel;
			ptCelContext->dwFrame = 0;
			D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
			*pnX += 56;
			*pfDrawn = TRUE;
		}
	}
}

void __fastcall PartyDrawIcons(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	DWORD dwPet;
	int nY;
	int nStep;
	int nX;
	int nCount;
	const WORD *pwszName;
	int nState;
	BOOL fDrawn;
	WORD wParty;
	DWORD dwPlayerId;

	ptPlayer = UnitGetPlayer();
	nY = 72;
	nStep = 0;
	fDrawn = FALSE;
	nX = 15;
	nState = ScrollGetSplit();
	if (nState == 1 || nState == 160)
		return;
	if (UIGetState(9))
		return;
	if (UIGetState(11))
		return;
	if (sgnPetIconMode == 2)
		return;
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwDirection = 0;
	wParty = FriendlyGetUnitParty(ptPlayer);
	dwPlayerId = ptPlayer->dwId;
	if (wParty != 65535 && !sgnPetIconMode)
		PartyDrawMembers(&tCelContext, wParty, dwPlayerId, &nX, &nY, &nStep, &fDrawn);
	PartyDrawHireling(&tCelContext, ptPlayer, &nX, &nY, &nStep, &fDrawn);
	PartyDrawGolem(&tCelContext, ptPlayer, &nX, &nY, &nStep, &fDrawn);
	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 2);
	if (dwPet != (DWORD)-1)
	{
		PartyDrawLifeBar(dwPet, nX, 2);
		Unicode wszText[60];
		pwszName = (const WORD *)D2LangStrGetStringByIndex(4056);
		D2LangUnicodestrcpy(wszText, pwszName);
		PartyDrawLabel((WORD *)wszText, nX, nY, 0);
		if (nStep)
		{
			nY -= nStep;
			nStep = 0;
		}
		else
		{
			nY += 10;
			nStep = 10;
		}
		tCelContext.hCelFile = sgahPetIcons[15];
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nX, 60, -1, 1, 0);
		nX += 56;
		fDrawn = TRUE;
	}
	nCount = (int)RosterPetsCalcKindCount(ptPlayer, 4);
	if (nCount)
	{
		PartyDrawCount(nCount, nX);
		Unicode wszText[60];
		pwszName = (const WORD *)D2LangStrGetStringByIndex(4053);
		D2LangUnicodestrcpy(wszText, pwszName);
		PartyDrawLabel((WORD *)wszText, nX, nY, 0);
		if (nStep)
		{
			nY -= nStep;
			nStep = 0;
		}
		else
		{
			nY += 10;
			nStep = 10;
		}
		tCelContext.hCelFile = sgahPetIcons[8];
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nX, 60, -1, 1, 0);
		nX += 56;
		fDrawn = TRUE;
	}
	nCount = (int)RosterPetsCalcKindCount(ptPlayer, 5);
	if (nCount)
	{
		PartyDrawCount(nCount, nX);
		Unicode wszText[60];
		pwszName = (const WORD *)D2LangStrGetStringByIndex(4054);
		D2LangUnicodestrcpy(wszText, pwszName);
		PartyDrawLabel((WORD *)wszText, nX, nY, 0);
		if (nStep)
		{
			nY -= nStep;
			nStep = 0;
		}
		else
		{
			nY += 10;
			nStep = 10;
		}
		tCelContext.hCelFile = sgahPetIcons[9];
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nX, 60, -1, 1, 0);
		nX += 56;
		fDrawn = TRUE;
	}
	nCount = (int)RosterPetsCalcKindCount(ptPlayer, 6);
	if (nCount)
	{
		PartyDrawCount(nCount, nX);
		Unicode wszText[60];
		pwszName = (const WORD *)D2LangStrGetStringByIndex(4055);
		D2LangUnicodestrcpy(wszText, pwszName);
		PartyDrawLabel((WORD *)wszText, nX, nY, 0);
		if (nStep)
		{
			nY -= nStep;
			nStep = 0;
		}
		else
		{
			nY += 10;
			nStep = 10;
		}
		tCelContext.hCelFile = sgahPetIcons[10];
		tCelContext.dwFrame = 0;
		D2GfxScaleDrawCel(&tCelContext, nX, 60, -1, 1, 0);
		nX += 56;
		fDrawn = TRUE;
	}
	if (!fDrawn)
		UIChangeState(19, 1, 0);
}

static void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType)
{
	int nLife;
	int nRight;
	int nEnd;
	BYTE bColor;

	if (dwPetType)
		nLife = (int)RosterPetsGetLife(dwId);
	else
		nLife = (int)RosterGetLife(dwId);
	if (!nLife)
		return;
	nRight = nLife * 46 / 100 + nX;
	nEnd = nX + 46;
	if (!sgabPetColors[0])
		sgabPetColors[0] = (BYTE)D2WinPaletteGetColor(0, 128, 0);
	if (!sgabPetColors[1])
		sgabPetColors[1] = (BYTE)D2WinPaletteGetColor(192, 192, 0);
	if (!sgabPetColors[2])
		sgabPetColors[2] = (BYTE)D2WinPaletteGetColor(255, 0, 0);
	bColor = sgabPetColors[0];
	if (nLife < 50)
		bColor = sgabPetColors[1];
	if (nLife < 25)
		bColor = sgabPetColors[2];
	D2GfxScaleFillSpan(nX, 14, nRight, 19, (dwPetType & 0xFFFFFF00) | bColor, 5);
	D2GfxScaleFillSpan(nRight, 14, nEnd, 19, 0, 5);
}

static void __fastcall PartyDrawLabel(WORD *pwszText, int nX, int nY, DWORD dwArg)
{
	DWORD dwFont;
	WORD *pwszEnd;

	dwFont = D2WinFontSet(6);
	pwszEnd = &pwszText[59];
	while (D2WinFontGetTextWidth(pwszText) > 66)
		*--pwszEnd = 0;
	nX += 22 - D2WinFontGetTextWidth(pwszText) / 2;
	if (nX < 0)
		nX = 0;
	D2WinFontDrawText(pwszText, nX, nY, dwArg, 0);
	D2WinFontSet(dwFont);
}

static void __fastcall PartyDrawCount(int nCount, int nX)
{
	Unicode wszNumber[60];
	Unicode wszText[60];
	char szNumber[60];
	Unicode *pwszEnd;
	DWORD dwFont;
	int i;

	sprintf(szNumber, "%d", nCount);
	for (i = 0; i < 30; i++)
		((DWORD *)wszText)[i] = 0;
	Unicode::toUnicode(wszNumber, szNumber, 60);
	Unicode::strncpy(wszText, wszNumber, 60);
	wszText[59] = 0;
	pwszEnd = &wszText[Unicode::strlen(wszText)];
	while (D2WinFontGetTextWidth(wszText) > 46)
		*--pwszEnd = 0;
	dwFont = D2WinFontSet(6);
	D2WinFontDrawText(wszText, nX + 8, 55, 0, 0);
	D2WinFontSet(dwFont);
}

void __fastcall PartyUpdatePanel(void)
{
	UNIT *ptPlayer;
	BOOL fPet;
	BOOL fShow;

	if (sgnPetIconMode == 2)
		return;
	ptPlayer = UnitGetPlayer();
	fPet = FALSE;
	if (RosterPetsTestHasPet(ptPlayer))
		fPet = TRUE;
	fShow = RosterTestPartyMate(ptPlayer) && sgnPetIconMode != 1 || fPet;
	if (fShow)
	{
		if (!UIGetState(19))
			UIChangeState(19, 0, 0);
	}
	else if (UIGetState(19))
		UIChangeState(19, 1, 0);
}

void __stdcall PartyOnKeySelectUnit(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	UNIT *ptUnit;

	if (sgnPetIconMode == 2)
	{
		ptMsg->dwHandled = 1;
		ptMsg->dwResult = 0;
		SMsgBreakHandlerChain(ptMsg);
	}
	ptPlayer = UnitGetPlayer();
	if (RosterPetsFindFirstOfKind(ptPlayer, 7) != (DWORD)-1)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	ptUnit = UnitGetFromId((DWORD)-1, 1);
	if (!ptUnit)
	{
		ptMsg->dwHandled = 0;
		return;
	}
	SelectSetPetInfoValue(ptPlayer, ptUnit, 1);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

void __cdecl PartyToggleIcons(void)
{
	switch (sgnPetIconMode)
	{
	case 0:
		sgnPetIconMode = 1;
		break;
	case 1:
		sgnPetIconMode = 2;
		break;
	default:
		sgnPetIconMode = 0;
		break;
	}
}

void __fastcall PartySetIconsShown(void)
{
	sgnPetIconMode = 0;
}
