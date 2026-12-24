#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SBLT.CPP"
#include "Storm.h"

static const char sgcszBltOps[] = "~^|&";

static const char sgcaszBltSources[8][16] =
{
	"SCDDDDDD",
	"SCDSCDSC",
	"SDCSDCSD",
	"DDDDDDDD",
	"DDDDDDDD",
	"SASCADSS",
	"SASCACDS",
	"SASDACDS",
};

#define SBLT_ROP_PN			983041

#define SMEM_ZERO			8

struct BLTTEMPLATE
{
	HANDLE		hCode;
	BYTE		**ppbEntries;
	DWORD		*pdwBodyJump;
};

struct BLTCACHE
{
	BOOL		fCompiled;
	DWORD		dwWidth;
	HANDLE		hCode;
};

struct CStormCrit : CRITICAL_SECTION
{
	CStormCrit() { InitializeCriticalSection(this); }
	~CStormCrit() { DeleteCriticalSection(this); }
};

struct BLTSTATE
{
	CStormCrit	tBltCrit;
	BLTTEMPLATE	atTemplates[2];
	BLTCACHE	*ptCache;
	void SBltStateDestroy();
	void SBltStateInit();
	void SBltCompileTemplate(const char *pszCode, BLTTEMPLATE *ptTemplate);
};

BOOL __stdcall SBltROP3Pattern(DWORD dwRop, char *pszBuffer, DWORD dwBufferSize, BOOL fSolid);

void BLTSTATE::SBltStateDestroy()
{
	BLTTEMPLATE *ptTemplate;
	int nTemplate;
	int nIndex;

	nTemplate = 2;
	if (nTemplate)
	{
		ptTemplate = this->atTemplates;
		while (1)
		{
			if (ptTemplate->hCode)
				SCodeDelete(ptTemplate->hCode);
			SMemZero(ptTemplate, sizeof(BLTTEMPLATE));
			ptTemplate++;
			nTemplate--;
			if (!nTemplate)
				break;
		}
	}
	if (this->ptCache)
	{
		for (nIndex = 0; nIndex < 256; nIndex++)
		{
			if (this->ptCache[nIndex].hCode)
				SCodeDelete(this->ptCache[nIndex].hCode);
		}
#line 114
		SMemFree(this->ptCache, D2_THIS_FILE, __LINE__, 0);
		this->ptCache = NULL;
	}
}

void BLTSTATE::SBltStateInit()
{
	if (!this->ptCache)
	{
#line 126
		this->ptCache = (BLTCACHE *)SMemAlloc(256 * sizeof(BLTCACHE), D2_THIS_FILE, __LINE__,
			SMEM_ZERO);
		SBltCompileTemplate("4 D=S", &this->atTemplates[0]);
		SBltCompileTemplate("4 D=A", &this->atTemplates[1]);
	}
}

void BLTSTATE::SBltCompileTemplate(const char *pszCode, BLTTEMPLATE *ptTemplate)
{
	SCodeCompile(NULL, pszCode, NULL, 160, 0, &ptTemplate->hCode);
	SCodeGetJumps(ptTemplate->hCode, &ptTemplate->ppbEntries, NULL, &ptTemplate->pdwBodyJump, NULL);
}

static BLTSTATE sgtBlt;

BOOL __fastcall SBltDestroy(void)
{
	sgtBlt.SBltStateDestroy();
	return TRUE;
}

BOOL __stdcall SBltROP3Pattern(DWORD dwRop, char *pszBuffer, DWORD dwBufferSize, BOOL fSolid)
{
	char szOps[16];
	char szSources[16];
	DWORD dwOps;
	int nOp;
	int nSources;
	int nScan;
	BOOL fStored;
	const char *pchOp;
	char *pchOut;

	VALIDATEBEGIN;
	VALIDATE(dwRop != 0);
	VALIDATE(pszBuffer != NULL);
	VALIDATE(dwBufferSize != 0);
	VALIDATEEND;
	if (fSolid && (dwRop == BLACKNESS || dwRop == SBLT_ROP_PN || dwRop == WHITENESS))
		dwRop = PATCOPY;
	SStrCopy(szSources, &sgcaszBltSources[(dwRop >> 2) & 7][dwRop & 3], 16);
	dwOps = dwRop >> 6;
	for (nOp = 0; nOp < 5; nOp++)
	{
		szOps[nOp] = sgcszBltOps[dwOps & 3];
		dwOps >>= 2;
	}
	szOps[nOp] = 0;
	if (dwRop & 32)
		SStrAppend(szOps, "~", 16);
	while (SStrLen(szOps) >= 2 && !memcmp(szOps + SStrLen(szOps) - 2, "~~", 3))
		szOps[SStrLen(szOps) - 2] = 0;

	nSources = 0;
	for (pchOp = szOps; *pchOp; pchOp++)
	{
		if (*pchOp != '~')
			nSources++;
	}
	nSources++;
	nScan = 0;
	while (nScan < nSources)
	{
		if (szSources[nScan++] == 'A')
			nSources++;
	}

	char szPattern[32] = "# D=";
	pchOut = szPattern + SStrLen(szPattern);
	fStored = FALSE;
	nSources--;
	*pchOut++ = szSources[nSources];
	pchOp = szOps;
	while (*pchOp)
	{
		if (*pchOp == '~')
		{
			*pchOut++ = '^';
			*pchOut++ = '1';
			pchOp++;
		}
		else if (szSources[nSources - 1] == 'A' && !fStored)
		{
			szPattern[2] = 'A';
			*pchOut++ = ' ';
			nSources -= 2;
			*pchOut++ = 'D';
			*pchOut++ = '=';
			*pchOut++ = szSources[nSources];
			fStored = TRUE;
		}
		else
		{
			*pchOut++ = *pchOp++;
			*pchOut++ = szSources[--nSources];
		}
	}
	*pchOut = 0;
	SStrCopy(pszBuffer, szPattern, dwBufferSize);
	return dwBufferSize >= (DWORD)(pchOut - szPattern + 1);
}

void __fastcall SBltInit(void)
{
	sgtBlt.SBltStateInit();
}

static inline HANDLE SBltROP3Code(DWORD dwRop, DWORD dwWidth)
{
	DWORD dwSlot;
	char szPattern[64];

	dwSlot = (dwRop >> 16) & 255;
	if (sgtBlt.ptCache[dwSlot].fCompiled && dwWidth <= sgtBlt.ptCache[dwSlot].dwWidth)
		return sgtBlt.ptCache[dwSlot].hCode;
	EnterCriticalSection(&sgtBlt.tBltCrit);
	if (sgtBlt.ptCache[dwSlot].fCompiled)
		SCodeDelete(sgtBlt.ptCache[dwSlot].hCode);
	dwWidth = dwWidth > 640 ? dwWidth : 640;
	szPattern[0] = 0;
	SBltROP3Pattern(dwRop, szPattern, sizeof(szPattern), FALSE);
	SCodeCompile(szPattern, szPattern, NULL, dwWidth >> 2, SCODE_PREFIX, &sgtBlt.ptCache[dwSlot].hCode);
	sgtBlt.ptCache[dwSlot].dwWidth = dwWidth;
	sgtBlt.ptCache[dwSlot].fCompiled = TRUE;
	LeaveCriticalSection(&sgtBlt.tBltCrit);
	return sgtBlt.ptCache[dwSlot].hCode;
}

static inline void SBltROP3Simplify(DWORD *pdwRop, DWORD *pdwPattern)
{
	switch (*pdwRop)
	{
	case BLACKNESS:
		*pdwRop = PATCOPY;
		*pdwPattern = 0;
		break;
	case WHITENESS:
		*pdwRop = PATCOPY;
		*pdwPattern = 0xFFFFFFFF;
		break;
	case SBLT_ROP_PN:
		*pdwRop = PATCOPY;
		*pdwPattern = (*pdwPattern == 0);
		break;
	}
}

BOOL __stdcall SBltROP3Block(BYTE *pbDest, BYTE *pbSource, int nWidth, int nHeight, int nDestPitch, int nSourcePitch, DWORD dwPattern, DWORD dwRop)
{
	HANDLE hLoop;
	SCODEPARAM tParam;

	if (nWidth <= 0 || nHeight <= 0)
		return TRUE;
	if ((dwRop == SRCCOPY || dwRop == PATCOPY) && !(((DWORD)pbDest | (DWORD)nWidth) & 3) && (DWORD)nWidth <= 640)
	{
		int nDestAdjust;
		int nSourceAdjust;
		DWORD dwRowStep;
		BLTTEMPLATE *ptTemplate;
		BYTE *pbCode;

		nDestAdjust = nDestPitch - nWidth;
		nSourceAdjust = nSourcePitch - nWidth;
		__asm mov dwRowStep, offset BltTemplateStep
		ptTemplate = &sgtBlt.atTemplates[dwRop == PATCOPY];
		pbCode = ptTemplate->ppbEntries[nWidth >> 2];
		*ptTemplate->pdwBodyJump = dwRowStep - (DWORD)(ptTemplate->pdwBodyJump + 1);
		__asm
		{
			push edi
			push esi
			mov edi, pbDest
			mov esi, pbSource
			mov ebx, pbCode
			mov ecx, dwPattern
			mov edx, nHeight
			jmp ebx
			ALIGN 16
BltTemplateStep:
			dec edx
			je BltTemplateDone
			add edi, nDestAdjust
			add esi, nSourceAdjust
			jmp ebx
BltTemplateDone:
			pop esi
			pop edi
		}
		return TRUE;
	}
	if (dwRop != SRCCOPY && dwRop != PATCOPY)
		SBltROP3Simplify(&dwRop, &dwPattern);
	hLoop = SBltROP3Code(dwRop, (DWORD)nWidth);
	tParam.field_00 = sizeof(SCODEPARAM);
	tParam.field_04 = 0;
	tParam.nColumns = nWidth;
	tParam.nRows = nHeight;
	tParam.pbDest = pbDest;
	tParam.pbSource = pbSource;
	tParam.nDestStep = nDestPitch - nWidth;
	tParam.nSourceStep = nSourcePitch - nWidth;
	tParam.dwRegC = dwPattern;
	return SCodeExecute(hLoop, &tParam);
}

BOOL __stdcall SBltROP3Clipped(BYTE *pbDest, RECT *prcDest, SIZE *ptDestSize, int nDestPitch, BYTE *pbSource, RECT *prcSource, SIZE *ptSourceSize, int nSourcePitch, DWORD dwPattern, DWORD dwRop)
{
	int nDestX;
	int nDestY;
	int nWidth;
	int nHeight;
	int nSourceX;
	int nSourceY;
	int nSourceWidth;
	int nSourceHeight;

	nDestX = 0;
	nDestY = 0;
	nWidth = 2147483647;
	nHeight = 2147483647;
	nSourceX = 0;
	nSourceY = 0;
	nSourceWidth = 2147483647;
	nSourceHeight = 2147483647;
	if (prcDest)
	{
		nDestX = max(0, prcDest->left);
		nDestY = max(0, prcDest->top);
		nWidth = prcDest->right - prcDest->left;
		nHeight = prcDest->bottom - prcDest->top;
	}
	if (ptDestSize)
	{
		nWidth = min(nWidth, max(0, ptDestSize->cx - nDestX));
		nHeight = min(nHeight, max(0, ptDestSize->cy - nDestY));
	}
	if (prcSource)
	{
		nSourceX = max(0, prcSource->left);
		nSourceY = max(0, prcSource->top);
		nSourceWidth = prcSource->right - prcSource->left;
		nSourceHeight = prcSource->bottom - prcSource->top;
	}
	if (ptSourceSize)
	{
		nSourceWidth = min(nSourceWidth, max(0, ptSourceSize->cx - nSourceX));
		nSourceHeight = min(nSourceHeight, max(0, ptSourceSize->cy - nSourceY));
	}
	nWidth = min(nWidth, nSourceWidth);
	nHeight = min(nHeight, nSourceHeight);
	if (nWidth < 1 || nHeight < 1)
		return TRUE;
	return SBltROP3Block(pbDest + nDestY * nDestPitch + nDestX, pbSource ? pbSource + nSourceY * nSourcePitch + nSourceX : NULL, nWidth, nHeight, nDestPitch, nSourcePitch, dwPattern, dwRop);
}

BOOL __stdcall SBltROP3Tiled(BYTE *pbDest, RECT *prcDest, int nDestPitch, BYTE *pbSource, RECT *prcSource, int nSourcePitch, int nX, int nY, DWORD dwPattern, DWORD dwRop)
{
	int nTileWidth;
	int nTileHeight;
	int nDestX;
	int nDestY;
	int nSourceX;
	int nSourceY;
	int nColumns;
	int nRows;
	BYTE *pbDestRow;
	BYTE *pbSourceRow;

	nTileWidth = prcSource->right - prcSource->left;
	nTileHeight = prcSource->bottom - prcSource->top;
	nSourceY = prcSource->top;
	for (nDestY = prcDest->top; nDestY < prcDest->bottom; nDestY += nRows)
	{
		nSourceY = prcSource->top;
		if (nDestY == prcDest->top)
			nSourceY += (nY + nTileHeight) % nTileHeight;
		nRows = min(prcSource->bottom - nSourceY, prcDest->bottom - nDestY);
		pbDestRow = pbDest + nDestY * nDestPitch;
		pbSourceRow = pbSource + nSourceY * nSourcePitch;
		for (nDestX = prcDest->left; nDestX < prcDest->right; nDestX += nColumns)
		{
			nSourceX = prcSource->left;
			if (nDestX == prcDest->left)
				nSourceX += (nX + nTileWidth) % nTileWidth;
			nColumns = min(prcSource->right - nSourceX, prcDest->right - nDestX);
			if (!SBltROP3Block(pbDestRow + nDestX, pbSourceRow + nSourceX, nColumns, nRows, nDestPitch, nSourcePitch, dwPattern, dwRop))
				return FALSE;
		}
	}
	return TRUE;
}
