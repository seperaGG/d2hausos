#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Ui\\Hireables.cpp"
#include "D2Client.h"

#define NUM_PETICONS_EXP 29
static HCELFILE sgahPetIcons[NUM_PETICONS_EXP] = {0};
static int sgnPetIconMode = 0;
static BYTE sgabPetColors[3] = {0};
static BYTE sgbPetColorsSet = 0;
static int sgnPartyHirelingX = 0;
static int sgnPartyHirelingY = 0;
static BOOL sgfPartyHirelingDropOk = 0;
static BOOL sgfPartyHirelingHover = 0;
static BYTE sgbPartyPopupHireling = 0;
static void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType);
static void __fastcall PartyDrawLabel(WORD *pwszText, int nX, int nY, DWORD dwArg);
static void __fastcall PartyDrawCount(int nCount, int nX);
extern void __fastcall PartyDrawUnitName(UNIT *ptUnit, int nX, int nY);
static void __fastcall PartyDrawPetLabel(int nKind, int nX, int nY);
void __fastcall PartyDrawRosterName(const char *pszName, int nX, int nY);
static void __fastcall PartyStepY(int *pnY, int *pnStep);
static BOOL __fastcall PartyDrawSinglePet(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep);
static BOOL __fastcall PartyDrawPetCount(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep);
static BOOL __fastcall PartyDrawSummon(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep);
void __stdcall PartyOnKeySelectUnit(_PARAMS *ptMsg);

BOOL __fastcall PartyTestHirelingItem(BOOL fSound);

static __inline UNIT *PartyGetCursorItem(void)
{
	UNIT *ptPlayer;

	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
		return (UNIT *)INVENTORYGetCursorItem(ptPlayer->ptInventory);
	return NULL;
}

BOOL __fastcall PartyTestIconsShown(void)
{
	return sgnPetIconMode != 2;
}

void __fastcall PartyLoadIcons(void)
{
	char aszIcons[NUM_PETICONS][32] = {
		"Hireables\\AmazonIcon", "Hireables\\SorceressIcon", "Hireables\\BarbarianIcon",
		"Hireables\\PaladinIcon", "Hireables\\NecromancerIcon", "Hireables\\RogueIcon",
		"Hireables\\Act2HireableIcon", "Hireables\\Act3HireableIcon", "Hireables\\SkeletonIcon",
		"Hireables\\SkeletonMageIcon", "Hireables\\RevivedIcon", "Hireables\\earthgolumicon",
		"Hireables\\bloodgolumicon", "Hireables\\metalgolumicon", "Hireables\\firegolumicon",
		"Hireables\\ValkarieIcon"};
	char aszExpIcons[NUM_PETICONS_EXP][32] = {
		"Hireables\\AssassinIcon", "Hireables\\DruidIcon",
		"Hireables\\Raven", "Hireables\\Wolf", "Hireables\\Bear",
		"Hireables\\PlaguePoppy", "Hireables\\CycleOfLife", "Hireables\\Vines",
		"Hireables\\SpiritOfBarbs", "Hireables\\HeartOfWolverine", "Hireables\\OakSage",
		"Hireables\\ShadowAssassin", "Hireables\\barbhirable_icon"};
	HCELFILE *phIcon;
	char *pszIcon;
	int i;

	memset(sgahPetIcons, 0, sizeof(sgahPetIcons));
	phIcon = sgahPetIcons;
	pszIcon = aszIcons[0];
	for (i = 0; i < NUM_PETICONS; i++)
	{
		*phIcon = UILoadCel(pszIcon);
		pszIcon += 32;
		phIcon++;
	}
	if (!FogIsExpansion())
		return;
	for (i = 0, phIcon = &sgahPetIcons[NUM_PETICONS], pszIcon = aszExpIcons[0]; i < NUM_PETICONS_EXP; i++, pszIcon += 32, phIcon++)
	{
		if (!strlen(pszIcon))
			return;
		*phIcon = UILoadCel(pszIcon);
	}
}

void __fastcall PartyFreeIcons(void)
{
	int i;

	for (i = 0; i < NUM_PETICONS_EXP; i++)
	{
		if (sgahPetIcons[i])
		{
			ArchiveFreeCel(sgahPetIcons[i]);
			sgahPetIcons[i] = NULL;
		}
	}
}

static __inline BOOL PartyDrawMembers(D2CELCONTEXT *ptCelContext, WORD wParty, DWORD dwPlayerId, int *pnX, int *pnY, int *pnStep)
{
	ROSTERINFO *ptRoster;
	HCELFILE hCel;
	DWORD dwId;
	BOOL fDrawn;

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
			case 6:
				hCel = sgahPetIcons[16];
				break;
			case 5:
				hCel = sgahPetIcons[17];
				break;
			default:
				continue;
			}
			if (!hCel)
				continue;
			PartyDrawLifeBar(dwId, *pnX, 0);
			PartyDrawRosterName(RosterGetName(ptRoster), *pnX, *pnY);
			PartyStepY(pnY, pnStep);
			memset(ptCelContext, 0, sizeof(D2CELCONTEXT));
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
	int nClass;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE);
	if (dwPet == (DWORD)-1)
		return FALSE;
	nClass = RosterPetsGetClass(dwPet);
	switch (nClass)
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
	case 560:
		nIcon = 2;
		break;
	case 561:
		nIcon = 2;
		break;
	default:
		return FALSE;
	}
	PartyDrawLifeBar(dwPet, *pnX, 7);
	PartyDrawUnitName(UnitGetFromId(dwPet, 1), *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	sgnPartyHirelingX = *pnX;
	sgnPartyHirelingY = *pnY;
	memset(ptCelContext, 0, sizeof(D2CELCONTEXT));
	ptCelContext->hCelFile = sgahPetIcons[nIcon];
	if (sgfPartyHirelingDropOk)
		D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 7, 0);
	else
		D2GfxScaleDrawCel(ptCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

void __fastcall PartyInitColors(BOOL fForce)
{
	if (!fForce)
	{
		if (sgbPetColorsSet)
			return;
		sgbPetColorsSet = 1;
	}
	sgabPetColors[0] = (BYTE)D2WinPaletteGetColor(0, 128, 0);
	sgabPetColors[1] = (BYTE)D2WinPaletteGetColor(192, 192, 0);
	sgabPetColors[2] = (BYTE)D2WinPaletteGetColor(255, 0, 0);
}

void __fastcall PartyResetColors(void)
{
	sgbPetColorsSet = 0;
}

void __fastcall PartyDrawIcons(void)
{
	D2CELCONTEXT tCelContext;
	UNIT *ptPlayer;
	int nY;
	int nStep;
	int nX;
	int nSplit;
	BOOL fDrawn;
	WORD wParty;
	DWORD dwPlayerId;

	ptPlayer = UnitGetPlayer();
	nY = 72;
	nStep = 0;
	nX = 15;
	nSplit = ScrollGetSplit();
	if (nSplit == 3 || nSplit == 2)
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
	fDrawn |= PartyDrawSummon(ptPlayer, 3, &nX, &nY, &nStep);
	fDrawn |= PartyDrawSinglePet(ptPlayer, 2, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 4, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 5, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 6, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 10, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 11, &nX, &nY, &nStep);
	fDrawn |= PartyDrawPetCount(ptPlayer, 12, &nX, &nY, &nStep);
	fDrawn |= PartyDrawSinglePet(ptPlayer, 15, &nX, &nY, &nStep);
	fDrawn |= PartyDrawSummon(ptPlayer, 13, &nX, &nY, &nStep);
	fDrawn |= PartyDrawSummon(ptPlayer, 14, &nX, &nY, &nStep);
	fDrawn |= PartyDrawSinglePet(ptPlayer, 16, &nX, &nY, &nStep);
	if (!fDrawn)
		UIChangeState(19, 1, 0);
	if (sgbPartyPopupHireling && !UIGetState(36) && UIChangeState(36, 0, 0))
	{
		SRegSaveValue("Diablo II", "PopupHireling", 0, 1);
		sgbPartyPopupHireling = 0;
	}
	if (sgfPartyHirelingHover)
	{
		const WORD *pwszClick;
		const WORD *pwszFormat;
		const WORD *pwszSpace;
		Unicode wszText[256];

		wszText[0] = 0;
		pwszClick = (const WORD *)D2LangStrGetStringByIndex(22690);
		pwszFormat = (const WORD *)D2LangStrGetStringByIndex(22691);
		pwszSpace = (const WORD *)D2LangStrGetStringByIndex(3998);
		D2LangUnicodesprintf(256, wszText, pwszFormat, UICmdTblFormatKeyShortName(54, 1));
		D2LangUnicodestrcat(wszText, pwszSpace);
		D2LangUnicodestrcat(wszText, pwszClick);
		D2WinFontSetHoverText(wszText, sgnPartyHirelingX, sgnPartyHirelingY + 36, 0, 0);
	}
}

static __inline void __fastcall PartyDrawLifeBar(DWORD dwId, int nX, DWORD dwPetType)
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
	nEnd = nX + 46;
	nRight = nLife * 46 / 100 + nX;
	PartyInitColors(FALSE);
	bColor = sgabPetColors[0];
	if (nLife < 50)
		bColor = sgabPetColors[1];
	if (nLife < 25)
		bColor = sgabPetColors[2];
	D2GfxScaleFillSpan(nX, 14, nRight, 19, (dwPetType & 0xFFFFFF00) | bColor, 5);
	D2GfxScaleFillSpan(nRight, 14, nEnd, 19, 0, 5);
}

static __inline void __fastcall PartyDrawLabel(WORD *pwszText, int nX, int nY, DWORD dwArg)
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

static __inline void __fastcall PartyDrawCount(int nCount, int nX)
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

void __fastcall PartyDrawUnitName(UNIT *ptUnit, int nX, int nY)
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

static __inline void __fastcall PartyDrawPetLabel(int nKind, int nX, int nY)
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
	case 10:
		nString = 22320;
		break;
	case 11:
		nString = 22321;
		break;
	case 12:
		nString = 22330;
		break;
	case 15:
		nString = 22322;
		break;
	case 14:
		nString = 22328;
		break;
	case 13:
		nString = 22329;
		break;
	case 16:
		nString = 22332;
		break;
	default:
		return;
	}
	D2LangUnicodestrcpy(wszText, D2LangStrGetStringByIndex(nString));
	PartyDrawLabel((WORD *)wszText, nX, nY, 0);
}

void __fastcall PartyDrawRosterName(const char *pszName, int nX, int nY)
{
	Unicode wszText[60];

	Unicode::toUnicode(wszText, pszName, 60);
	PartyDrawLabel((WORD *)wszText, nX, nY, 0);
}

static __inline void __fastcall PartyStepY(int *pnY, int *pnStep)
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

static BOOL __fastcall PartyDrawSinglePet(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;
	int nIcon;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, nKind, FALSE);
	if (dwPet == (DWORD)-1)
		return FALSE;
	switch (nKind)
	{
	case 2:
		nIcon = 15;
		break;
	case 15:
		nIcon = 20;
		break;
	case 16:
		nIcon = 27;
		break;
	default:
		return FALSE;
	}
	PartyDrawLifeBar(dwPet, *pnX, nKind);
	PartyDrawPetLabel(nKind, *pnX, *pnY);
	PartyStepY(pnY, pnStep);
	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = sgahPetIcons[nIcon];
	D2GfxScaleDrawCel(&tCelContext, *pnX, 60, -1, 1, 0);
	*pnX += 56;
	return TRUE;
}

static BOOL __fastcall PartyDrawPetCount(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;
	BOOL fLife;
	int nCount;
	int nIcon;

	nCount = (int)RosterPetsCalcKindCount(ptPlayer, nKind);
	if (!nCount)
		return FALSE;
	switch (nKind)
	{
	case 4:
		nIcon = 8;
		fLife = TRUE;
		break;
	case 5:
		nIcon = 9;
		fLife = TRUE;
		break;
	case 6:
		nIcon = 10;
		fLife = TRUE;
		break;
	case 10:
		nIcon = 18;
		fLife = FALSE;
		break;
	case 11:
		nIcon = 19;
		fLife = TRUE;
		break;
	case 12:
		nIcon = 19;
		fLife = TRUE;
		break;
	default:
		return FALSE;
	}
	if (nCount == 1 && fLife)
	{
		dwPet = RosterPetsFindFirstOfKind(ptPlayer, nKind, FALSE);
		PartyDrawLifeBar(dwPet, *pnX, nKind);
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

static BOOL __fastcall PartyDrawSummon(UNIT *ptPlayer, int nKind, int *pnX, int *pnY, int *pnStep)
{
	D2CELCONTEXT tCelContext;
	DWORD dwPet;
	int nIcon;

	dwPet = RosterPetsFindFirstOfKind(ptPlayer, nKind, FALSE);
	if (dwPet == (DWORD)-1)
		return FALSE;
	switch (nKind)
	{
	case 3:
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
		break;
	case 13:
		switch (RosterPetsGetClass(dwPet))
		{
		case 422:
			nIcon = 24;
			break;
		case 423:
			nIcon = 25;
			break;
		case 424:
			nIcon = 26;
			break;
		default:
			return FALSE;
		}
		break;
	case 14:
		switch (RosterPetsGetClass(dwPet))
		{
		case 425:
			nIcon = 21;
			break;
		case 426:
			nIcon = 22;
			break;
		case 427:
			nIcon = 23;
			break;
		default:
			return FALSE;
		}
		break;
	default:
		return FALSE;
	}
	PartyDrawLifeBar(dwPet, *pnX, nKind);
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
	if (RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE) != (DWORD)-1)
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

void __stdcall PartyOnHirelingButtonUp(_PARAMS *ptMsg)
{
	int nX, nY;

	if (!GameIsExpansion())
		return;
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (WORD)ptMsg->dwLParam;
	ptMsg->dwHandled = 0;
	if (sgnPetIconMode == 2)
		return;
	if (nX < sgnPartyHirelingX || nX > sgnPartyHirelingX + 46 || nY < 24 || nY > 60)
		return;
	if (!PartyTestHirelingItem(TRUE))
		return;
	MsgSendCommandWord(97, 0);
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
}

BOOL __fastcall PartyTestHirelingItem(BOOL fSound)
{
	UNIT *ptPlayer;
	UNIT *hItem;
	UNIT *ptHireling;
	DWORD dwId;
	BOOL fOk;

	if (!GameIsExpansion())
		return FALSE;
	fOk = FALSE;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return FALSE;
	hItem = PartyGetCursorItem();
	if (!hItem)
		return FALSE;
	dwId = RosterPetsFindFirstOfKind(ptPlayer, 7, FALSE);
	if (dwId == (DWORD)-1)
		return FALSE;
#line 1005
	if (!ITEMSDataTestFlagsDebug(hItem, 16) || ITEMSDataTestFlagsDebug(hItem, 256) || ITEMSTestEthereal(hItem))
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 85);
		return FALSE;
	}
	if (D2CommonITEMSIsA(hItem, 76) || D2CommonITEMSIsA(hItem, 80) || D2CommonITEMSIsA(hItem, 81))
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 83);
		return TRUE;
	}
	if (D2CommonITEMSIsA(hItem, 3) || D2CommonITEMSIsA(hItem, 37))
		fOk = TRUE;
	ptHireling = UnitGetFromId(dwId, UNIT_MONSTER);
	if (!ptHireling)
		return FALSE;
	switch ((int)RosterPetsGetClass(dwId))
	{
	case 271:
		if (D2CommonITEMSIsA(hItem, 27))
			fOk = TRUE;
		break;
	case 338:
		if (D2CommonITEMSIsA(hItem, 33) || D2CommonITEMSIsA(hItem, 34))
			fOk = TRUE;
		break;
	case 359:
		if (D2CommonITEMSIsA(hItem, 2))
			fOk = TRUE;
		if (D2CommonITEMSIsA(hItem, 30) && !D2CommonITEMSGetTypeTwoHanded(hItem))
			fOk = TRUE;
		break;
	case 560:
		if (D2CommonITEMSIsA(hItem, 28) && !D2CommonITEMSGetTypeTwoHanded(hItem))
			fOk = TRUE;
		break;
	case 561:
		if (D2CommonITEMSIsA(hItem, 30))
			fOk = TRUE;
		break;
	}
	if (!fOk)
	{
		if (fSound)
			UnitSndPlayEventById(dwId, 1, 84);
	}
	else if (!D2CommonITEMSTestFitsInventorySpace(hItem, ptHireling, NULL, NULL, NULL))
		fOk = FALSE;
	return fOk;
}

void __stdcall PartyOnHirelingMouseMove(_PARAMS *ptMsg)
{
	UNIT *ptPlayer;
	int nX, nY;

	if (!GameIsExpansion())
		return;
	ptMsg->dwHandled = 0;
	sgfPartyHirelingDropOk = FALSE;
	sgfPartyHirelingHover = FALSE;
	nX = (WORD)ptMsg->dwLParam;
	nY = (int)(ptMsg->dwLParam >> 16);
	if (sgnPetIconMode == 2)
		return;
	if (nX < sgnPartyHirelingX || nX > sgnPartyHirelingX + 46 || nY < 24 || nY > 60)
		return;
	ptPlayer = UnitGetPlayer();
	if (!ptPlayer || !INVENTORYGetCursorItem(ptPlayer->ptInventory))
	{
		if (RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE) != (DWORD)-1)
			sgfPartyHirelingHover = TRUE;
	}
	if (PartyTestHirelingItem(FALSE))
		sgfPartyHirelingDropOk = TRUE;
}

void __cdecl PartyToggleIcons(void)
{
	switch (sgnPetIconMode)
	{
	case 0:
		if (!GameGetGameType())
		{
			sgnPetIconMode = 2;
			UIChangeState(35, 1, 0);
		}
		else
		{
			sgnPetIconMode = 1;
			UIChangeState(35, 0, 0);
		}
		break;
	case 1:
		if (!GameGetGameType())
		{
			sgnPetIconMode = 0;
			UIChangeState(35, 0, 0);
		}
		else
		{
			sgnPetIconMode = 2;
			UIChangeState(35, 1, 0);
		}
		break;
	default:
		sgnPetIconMode = 0;
		UIChangeState(35, 0, 0);
		break;
	}
}

void __stdcall PartyOnHirelingButtonDown(_PARAMS *ptMsg)
{
	int nX, nY;

	if (!GameIsExpansion())
		return;
	nY = (int)(ptMsg->dwLParam >> 16);
	nX = (WORD)ptMsg->dwLParam;
	ptMsg->dwHandled = 0;
	if (sgnPetIconMode == 2)
		return;
	if (nX < sgnPartyHirelingX || nX > sgnPartyHirelingX + 46 || nY < 24 || nY > 60)
		return;
	ptMsg->dwHandled = 1;
	ptMsg->dwResult = 0;
	SMsgBreakHandlerChain(ptMsg);
	if (!UIGetState(35))
		return;
	if (UIGetState(36))
		return;
	if (RosterPetsFindFirstOfKind(UnitGetPlayer(), 7, FALSE) == (DWORD)-1)
		return;
	UIChangeState(36, 0, 0);
}

void __fastcall PartySetIconsShown(void)
{
	DWORD dwValue;

	sgnPetIconMode = 0;
	UIChangeState(35, 0, 0);
	dwValue = 0;
	SRegLoadValue("Diablo II", "PopupHireling", 0, &dwValue);
	if (!dwValue)
		sgbPartyPopupHireling = 1;
}
