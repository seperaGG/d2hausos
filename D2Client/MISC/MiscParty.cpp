#include "D2Client.h"

static HCELFILE sgahPetIcons[NUM_PETICONS] = {0};
static int sgnPetIconMode = 0;
static BYTE sgabPetColors[3] = {0};
static int sgnPartyHirelingX = 0;
static int sgnPartyHirelingY = 0;
static void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType);
static void __fastcall PartyDrawLabel(WORD *pwszText, int nX, int nY, DWORD dwArg);
static void __fastcall PartyDrawCount(int nCount, int nX);
static void __fastcall PartyDrawUnitName(UNIT *ptUnit, int nX, int nY);
static void __fastcall PartyDrawPetLabel(int nKind, int nX, int nY);
static void __fastcall PartyStepY(int *pnY, int *pnStep);
static BOOL __fastcall PartyDrawPetCount(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep);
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

static __inline void PartyDrawRosterName(ROSTERINFO *ptRoster, int nX, int nY)
{
	const char *pszName;

	pszName = RosterGetName(ptRoster);
	Unicode wszText[60];
	Unicode::toUnicode(wszText, pszName, 60);
	PartyDrawLabel((WORD *)wszText, nX, nY, 0);
}

static __inline BOOL PartyDrawMembers(D2CELCONTEXT *ptCelContext, WORD wParty, DWORD dwPlayerId, int *pnX, int *pnY, int *pnStep)
{
	ROSTERINFO *ptRoster;
	HCELFILE hCel;
	DWORD dwId;
	BOOL fDrawn;
	int i;

	fDrawn = FALSE;
	if (wParty != 65535 && !sgnPetIconMode)
	{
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
			PartyDrawRosterName(ptRoster, *pnX, *pnY);
			PartyStepY(pnY, pnStep);
			for (i = 0; i < 18; i++)
				((DWORD *)ptCelContext)[i] = 0;
			ptCelContext->hCelFile = hCel;
			D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
			fDrawn = TRUE;
			*pnX += 56;
		}
	}
	if (fDrawn)
		return TRUE;
	return FALSE;
}

static __inline BOOL PartyDrawHireling(D2CELCONTEXT *ptCelContext, UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep)
{
	DWORD dwPet;
	int nIcon;
	int i;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 7);
	if (dwPet == (DWORD)-1)
		return FALSE;
	switch (RosterPetsGetClass(dwPet))
	{
	case 271:
		nIcon = 5;
		break;
	case 338:
		nIcon = 6;
		break;
	case 359:
		nIcon = 7;
		break;
	default:
		return FALSE;
	}
	PartyDrawLifeBar(dwPet, *pnX, 7);
	PartyDrawUnitName(UnitGetFromId(dwPet, 1), *pnX, *pnY);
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
	sgnPartyHirelingX = *pnX;
	sgnPartyHirelingY = *pnY;
	for (i = 0; i < 18; i++)
		((DWORD *)ptCelContext)[i] = 0;
	ptCelContext->hCelFile = sgahPetIcons[nIcon];
	D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static __inline BOOL PartyDrawGolem(D2CELCONTEXT *ptCelContext, UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep)
{
	DWORD dwPet;
	int nIcon;
	int i;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 3);
	if (dwPet == (DWORD)-1)
		return FALSE;
	switch (RosterPetsGetClass(dwPet))
	{
	case 289:
		nIcon = 11;
		break;
	case 290:
		nIcon = 12;
		break;
	case 291:
		nIcon = 13;
		break;
	case 292:
		nIcon = 14;
		break;
	default:
		return FALSE;
	}
	PartyDrawLifeBar(dwPet, *pnX, 3);
	PartyDrawPetLabel(3, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	for (i = 0; i < 18; i++)
		((DWORD *)ptCelContext)[i] = 0;
	ptCelContext->hCelFile = sgahPetIcons[nIcon];
	D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static __inline BOOL PartyDrawValkyrie(D2CELCONTEXT *ptCelContext, UNIT *ptPlayer, int *pnX, int *pnY, int *pnStep)
{
	DWORD dwPet;
	int i;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 2);
	if (dwPet == (DWORD)-1)
		return FALSE;
	PartyDrawLifeBar(dwPet, *pnX, 2);
	PartyDrawPetLabel(2, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	for (i = 0; i < 18; i++)
		((DWORD *)ptCelContext)[i] = 0;
	ptCelContext->hCelFile = sgahPetIcons[15];
	D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

void __fastcall PartyDrawIcons(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nY;
	int nStep;
	int nX;
	int nState;
	BOOL fDrawn;
	WORD wParty;
	DWORD dwPlayerId;

	ptPlayer = UnitGetPlayer();
	nY = 72;
	nStep = 0;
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
	wParty = FriendlyGetUnitParty(ptPlayer);
	dwPlayerId = ptPlayer->dwId;
	fDrawn = FALSE;
	fDrawn |= PartyDrawMembers(&tCelContext, wParty, dwPlayerId, &nX, &nY, &nStep);
	fDrawn |= PartyDrawHireling(&tCelContext, ptPlayer, &nX, &nY, &nStep);
	fDrawn |= PartyDrawGolem(&tCelContext, ptPlayer, &nX, &nY, &nStep);
	fDrawn |= PartyDrawValkyrie(&tCelContext, ptPlayer, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 4, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 5, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 6, &nX, &nY, &nStep);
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

static void __fastcall PartyDrawUnitName(UNIT *ptUnit, int nX, int nY)
{
	int i;

	if (ptUnit)
	{
		Unicode wszText[60];
		for (i = 0; i < 30; i++)
			((DWORD *)wszText)[i] = 0;
		D2LangUnicodestrncpy(wszText, UnitGetName(ptUnit), 60);
		wszText[59] = 0;
		PartyDrawLabel((WORD *)wszText, nX, nY, 0);
	}
}

static void __fastcall PartyDrawPetLabel(int nKind, int nX, int nY)
{
	Unicode wszText[60];
	int nString;

	switch (nKind)
	{
	case 3:
		nString = 4052;
		break;
	case 4:
		nString = 4053;
		break;
	case 5:
		nString = 4054;
		break;
	case 6:
		nString = 4055;
		break;
	case 2:
		nString = 4056;
		break;
	default:
		return;
	}
	D2LangUnicodestrcpy(wszText, D2LangStrGetStringByIndex(nString));
	PartyDrawLabel((WORD *)wszText, nX, nY, 0);
}

static void __fastcall PartyStepY(int *pnY, int *pnStep)
{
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
}

static __inline BOOL __fastcall PartyDrawPetCount(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	int nCount;
	int nIcon;

	nCount = (int)RosterPetsCalcKindCount(ptPlayer, nKind);
	if (!nCount)
		return FALSE;
	switch (nKind)
	{
	case 4:
		nIcon = 8;
		break;
	case 5:
		nIcon = 9;
		break;
	case 6:
		nIcon = 10;
		break;
	default:
		return FALSE;
	}
	PartyDrawCount(nCount, *pnX);
	PartyDrawPetLabel(nKind, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sgahPetIcons[nIcon];
	D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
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
