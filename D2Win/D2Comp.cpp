#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2Comp.cpp"
#include "D2Win.h"
#include "D2CMP.h"
#include "Macros.h"
#include "Archive.h"
#include "D2CompTbls.h"


struct D2COMPCODE
{
	DWORD		field_00;
	DWORD		field_04;
	DWORD		field_08;
};

struct D2COMPRGB
{
	BYTE		field_00;
	BYTE		field_01;
	BYTE		field_02;
};

struct D2COMPEXTRASTRING
{
	Unicode		wszText[256];
	int			nWidth;
	int			nHeight;
};

static DWORD sgadwClassTokens[23] =
{
	538987841, 538988371, 538985806, 538984784, 538984770, 538991172, 538986817, 538988370, 538986578, 538986578,
	538980687, 538980943, 538981199, 538981455, 538985549, 538982735, 538981711, 538982223,
	538982479, 538981967, 538980431, 538985300, 538988370
};
static DWORD sgdwClassTokens = 23;

static DWORD sgadwModeTokens[20] =
{
	538989636, 538989902, 538987607, 538988114, 538986567, 538988116, 538990420, 538980673,
	538980929, 538987586, 538985299, 538986580, 538987339, 538980691, 538980947, 538981203,
	538981459, 538985540, 538986567, 538986567
};
static DWORD sgdwModeTokens = 20;

static DWORD sgadwComponentTokens[NUM_COMPONENTS] =
{
	538985544, 538989140, 538986316, 538984786, 538984780, 538986578, 538986572, 538986579,
	538980691, 538980947, 538981203, 538981459, 538981715, 538981971, 538982227, 538982483
};
static DWORD sgdwComponentTokens = NUM_COMPONENTS;
static DWORD sgadwArmorClassTokens[3] =
{
	544500076, 543450477, 544831080
};
static DWORD sgdwArmorClassTokens = 3;

static DWORD sgadwWClassTokens[15] =
{
	0, 543716456, 544499761, 544499762, 544434225, 544434226, 544698210, 544694904,
	543585395, 544434737, 544500273, 544437041, 544502577,
	540111976, 540177512
};
static DWORD sgdwWClassTokens = 15;

static D2COMPRGB sgatEmblemColorsA[10] =
{
	{ 188, 0, 0 }, { 224, 112, 32 }, { 252, 212, 92 }, { 252, 228, 164 },
	{ 244, 244, 244 }, { 184, 184, 184 }, { 116, 116, 116 }, { 76, 108, 172 },
	{ 88, 144, 76 }, { 178, 124, 88 }
};
static D2COMPRGB sgatEmblemColorsB[10] =
{
	{ 92, 0, 0 }, { 144, 0, 0 }, { 48, 28, 16 }, { 92, 36, 8 },
	{ 4, 36, 16 }, { 36, 92, 36 }, { 0, 0, 88 }, { 40, 40, 120 },
	{ 64, 64, 64 }, { 0, 0, 0 }
};

static D2COMPCODE sgatCodes[283] =
{
	{ 0,  0,  1 },     { 544500076,  0,  1 },
	{ 543450477,  0,  1 },     { 544831080,  0,  1 },
	{ 544235875,  0, 37 },     { 544238451,  0, 37 },
	{ 544042088,  0, 37 },     { 543975526,  0, 37 },
	{ 544041063,  0, 37 },     { 544109155,  0, 37 },
	{ 543912813,  0, 37 },     { 543518819,  0,  3 },
	{ 543911011,  0,  3 },     { 543321970,  0,  3 },
	{ 543782257,  0,  3 },     { 543253868,  0,  3 },
	{ 543255656,  0,  3 },     { 544568435,  0,  3 },
	{ 543649394,  0,  3 },     { 543974259,  0,  3 },
	{ 544106595,  0,  3 },     { 544436834,  0,  3 },
	{ 543977587,  0,  3 },     { 544500848,  0,  3 },
	{ 543452262,  0,  3 },     { 543716455,  0,  3 },
	{ 543978854,  0,  3 },     { 543389026,  0,  2 },
	{ 543650412,  0,  2 },     { 544500075,  0,  2 },
	{ 544698228,  0,  2 },     { 543975276,  0, 16 },
	{ 543975277,  0, 16 },     { 543975272,  0, 16 },
	{ 544498284,  0, 15 },     { 544498285,  0, 15 },
	{ 544498280,  0, 15 },     { 543973996,  0, 19 },
	{ 543973997,  0, 19 },     { 543973992,  0, 19 },
	{ 544041058,  0, 37 },     { 543716194,  0,  2 },
	{ 543912051,  0,  2 },     { 543452791,  4, 25 },
	{ 544110457,  4, 25 },     { 544110434,  4, 25 },
	{ 543321187,  4, 29 },     { 544760168,  4, 43 },
	{ 543454067,  4, 30 },     { 544039795,  4, 30 },
	{ 543383917,  4, 36 },     { 543520865,  4, 28 },
	{ 543386726,  4, 30 },     { 543454060,  4, 30 },
	{ 543255654,  4, 36 },     { 544040040,  4, 31 },
	{ 544041079,  4, 31 },     { 544436835,  4, 30 },
	{ 544435302,  4, 30 },     { 543977575,  2, 38 },
	{ 544436327,  2, 38 },     { 543977583,  2, 38 },
	{ 544436335,  2, 38 },     { 544368484,  2, 32 },
	{ 540226404,  2, 32 },     { 540226407,  2, 32 },
	{ 544368996,  2, 32 },     { 544629098,  2, 33 },
	{ 544631911,  2, 33 },     { 543975792,  2, 33 },
	{ 544042083,  5, 30 },     { 543454055,  5, 30 },
	{ 544370803,  3, 33 },     { 543781492,  3, 33 },
	{ 543910256,  3, 33 },     { 544370803,  3, 33 },
	{ 544694899,  6, 27 },     { 544694892,  6, 27 },
	{ 543318643,  6, 27 },     { 543318636,  6, 27 },
	{ 544502643,  8, 26 },     { 544502636,  8, 26 },
	{ 544502627,  8, 26 },     { 544502626,  8, 26 },
	{ 544760172,  8, 28 },     { 544826227,  8, 34 },
	{ 544762215,  8, 28 },     { 544765026,  8, 28 },
	{ 543973736,  8, 34 },     { 544563565,  8, 31 },
	{ 544760176,  8, 34 },     { 543973736,  8, 34 },
	{ 543324264,  7, 35 },     { 543324268,  7, 35 },
	{ 544760180,  4, 43 },     { 543387763,  4, 29 },
	{ 544367219,  4, 30 },     { 544502637,  4, 36 },
	{ 544236403,  4, 24 },     { 544043111,  2, 38 },
	{ 544043119,  2, 38 },     { 543583092,  2, 42 },
	{ 543452258,  2, 32 },     { 543454050,  4, 30 },
	{ 544699234,  4, 30 },     { 544434226,  5, 30 },
	{ 544109154,  3, 33 },     { 544694888,  6, 27 },
	{ 544694883,  6, 27 },     { 543324019,  6, 27 },
	{ 543324012,  6, 27 },     { 544502647,  8, 26 },
	{ 544760162,  8, 28 },     { 544366946,  8, 34 },
	{ 544760167,  8, 28 },     { 543324274,  7, 35 },
	{ 543324269,  7, 35 },     { 544498298,  0,  1 },
	{ 544366945,  0,  3 },     { 544240748,  0,  3 },
	{ 543976819,  0,  2 },     { 544437351,  0,  3 },
	{ 544633185,  0, 40 },     { 544633187,  0, 40 },
	{ 543974006,  0, 19 },     { 543974004,  0, 19 },
	{ 543975286,  0, 16 },     { 543975284,  0, 16 },
	{ 544498294,  0, 15 },     { 544498292,  0, 15 },
	{ 543321190,  5, 30 },     { 543780973,  4, 28 },
	{ 543973730,  4, 43 },     { 543647084,  4, 29 },
	{ 544500849,  0,  3 },     { 544760114,  4, 28 },
	{ 544760183,  4, 28 },     { 544110439,  4, 36 },
	{ 543255911,  8, 36 },     { 543454071,  4, 30 },
	{ 544434535,  5, 30 },     { 543452258,  2, 32 },
	{ 543583074,  2, 32 },     { 544240499,  2, 33 },
	{ 544240500,  2, 33 },     { 543518835,  3, 33 },
	{ 544567158,  8, 34 },     { 543388535,  8, 34 },
	{ 543781483,  2, 32 },     { 544501875,  2, 33 },
	{ 543388519,  2, 24 },     { 544240503,  2, 24 },
	{ 544502632,  3, 26 },     { 543585133,  3, 26 },
	{ 543712872,  4, 36 },     { 543254585,  4, 28 },
	{ 544760121,  4, 28 },     { 543240761,  4, 28 },
	{ 544238905,  4, 28 },     { 543258425,  4, 28 },
	{ 543255609,  8, 28 },     { 543253049,  8, 28 },
	{ 544498233,  8, 28 },     { 543254329,  8, 28 },
	{ 543778617,  8, 28 },     { 544110393,  4, 25 },
	{ 544700729,  4, 25 },     { 544694841,  4, 25 },
	{ 544696121,  4, 25 },     { 543974201,  4, 36 },
	{ 543388473,  4, 24 },     { 544436537,  4, 24 },
	{ 544438073,  4, 24 },     { 544240441,  4, 36 },
	{ 543255865,  4, 36 },     { 544501049,  4, 36 },
	{ 543974969,  4, 36 },     { 543717177,  4, 36 },
	{ 540634425,  8, 36 },     { 544040761,  8, 36 },
	{ 544437049,  4, 30 },     { 544043833,  4, 30 },
	{ 543322937,  4, 30 },     { 543385145,  4, 30 },
	{ 544367417,  4, 30 },     { 544432697,  4, 30 },
	{ 544435257,  4, 30 },     { 543455033,  4, 30 },
	{ 543699513,  4, 30 },     { 544039737,  4, 30 },
	{ 544433977,  4, 30 },     { 540631609,  4, 30 },
	{ 543319609,  4, 30 },     { 543450937,  4, 30 },
	{ 543646777,  2, 32 },     { 543777849,  2, 32 },
	{ 544369465,  2, 32 },     { 543973945,  2, 32 },
	{ 543913017,  2, 42 },     { 543257657,  4, 43 },
	{ 543908409,  2, 42 },     { 540566073,  4, 43 },
	{ 543255097,  2, 33 },     { 543780921,  2, 33 },
	{ 540635961,  2, 33 },     { 543975225,  2, 33 },
	{ 544437305,  2, 33 },     { 544371513,  3, 33 },
	{ 544371769,  3, 33 },     { 544367161,  3, 33 },
	{ 544502585,  3, 33 },     { 540635193,  3, 33 },
	{ 540500537,  8, 34 },     { 544175673,  8, 34 },
	{ 540570425,  8, 34 },     { 543256633,  8, 34 },
	{ 540633145,  8, 34 },     { 543389497,  8, 34 },
	{ 544437048,  8, 26 },     { 544435256,  8, 26 },
	{ 544432952,  8, 26 },     { 544432696,  8, 26 },
	{ 544438072,  8, 26 },     { 543322936,  6, 27 },
	{ 543320120,  6, 27 },     { 543321144,  6, 27 },
	{ 543318840,  6, 27 },     { 540570424,  6, 27 },
	{ 540568632,  6, 27 },     { 544699192,  6, 27 },
	{ 544697400,  6, 27 },     { 544762936,  7, 35 },
	{ 544763192,  7, 35 },     { 544761912,  7, 35 },
	{ 544764472,  7, 35 },     { 544235896,  0, 37 },
	{ 544238456,  0, 37 },     { 544042104,  0, 37 },
	{ 543975544,  0, 37 },     { 544041080,  0, 37 },
	{ 544109176,  0, 37 },     { 543912824,  0, 37 },
	{ 543782264,  0,  3 },     { 543253880,  0,  3 },
	{ 543255672,  0,  3 },     { 544568440,  0,  3 },
	{ 543649400,  0,  3 },     { 543974264,  0,  3 },
	{ 544106616,  0,  3 },     { 544436856,  0,  3 },
	{ 543977592,  0,  3 },     { 544500856,  0,  3 },
	{ 543452280,  0,  3 },     { 543716472,  0,  3 },
	{ 543978872,  0,  3 },     { 544366968,  0,  3 },
	{ 544240760,  0,  3 },     { 543389048,  0,  2 },
	{ 543976824,  0,  2 },     { 543650424,  0,  2 },
	{ 544500088,  0,  2 },     { 544698232,  0,  2 },
	{ 544437368,  0,  2 },     { 543648888,  0, 16 },
	{ 543651448,  0, 16 },     { 543649144,  0, 16 },
	{ 543650936,  0, 16 },     { 543647864,  0, 16 },
	{ 543321208,  0, 15 },     { 543323768,  0, 15 },
	{ 543321464,  0, 15 },     { 543323256,  0, 15 },
	{ 543320184,  0, 15 },     { 543321210,  0, 19 },
	{ 543323770,  0, 19 },     { 543321466,  0, 19 },
	{ 543323258,  0, 19 },     { 543320186,  0, 19 },
	{ 540633208,  0, 37 },     { 543716216,  0,  2 },
	{ 543912056,  0,  2 },     { 540108401,  4, 36 },
	{ 540173937,  4, 36 }
};
static DWORD sgdwCodes = 283;	/* unread; 1.14d has it at the same place, unread, too */
static DWORD sgdwCompUnread = 1;

struct D2COMPWCLASS
{
	DWORD		dwCode;
	DWORD		dwIndex;
};

static D2COMPWCLASS sgatWClassCodes[13] =
{
	{ 544698210, 1 }, { 544434225, 2 }, { 544499761, 3 }, { 543585395, 4 },
	{ 544434226, 5 }, { 544499762, 6 }, { 544694904, 7 }, { 544434737, 8 },
	{ 544500273, 9 }, { 544437041, 10 }, { 544502577, 11 }, { 540111976, 12 },
	{ 540177512, 13 }
};
static DWORD sgdwWClassCodes = 13;
static BOOL sgfReadBinTables = TRUE;
static DWORD sgadwCompWClass[14] = { 1, 6, 4, 2, 8, 5, 3, 7, 9, 10, 11, 12, 13, 14 };

static const BYTE sgabGameDirections[7][CELFILE_NUMGAMEDIRECTIONS] =
{
	{ 0 },
	{ 0 },
	{ 0, 32 },
	{ 0, 16, 32, 48 },
	{ 0, 8, 16, 24, 32, 40, 48, 56 },
	{ 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60 },
	{ 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30,
	  32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62 }
};

typedef D2COMPPALETTE D2COMPPALETTES[9];
typedef BYTE D2COMPEMBLEMCOLORS[10];
static ITEMSTATSDATATBLDESC sgtItemStats = { 0 };
static D2COMPCODE sgatNewCodes[255] = { 0 };
static D2COMPPALETTES sgatPalettes = { 0 };
static D2COMPEMBLEMCOLORS sgabEmblemColorsB = { 0 };
static DWORD sgdwCompUnread2 = 0;
static D2COMPEMBLEMCOLORS sgabEmblemColorsA = { 0 };
static int sgnNewCodes = 0;
static PTHITCLASSTXT sgptHitClass = 0;
static EXCELINDEX *sgptHitClassIndex = 0;
static EXCELINDEX *sgptItemsIndex = 0;
static void *sgptItemTypesIndex = 0;   /* FIT: void * for the inline size; its content is an EXCELINDEX */
static DWORD sgadwCompTablesUnread[6] = { 0 };
static ITEMTYPESTATSTBLDESC sgtItemTypes = { 0 };
static D2COMPOSITEUNIT *sgptUnits = 0;
static TCOFNODE *sgptCofNodes = 0;
static DWORD sgdwNextFrameTick = 0;
static HCELFILE sghSquelchCelFile = { 0 };
static int sgnSquelchFrames = 0;
static int sgnSquelchFrame = 0;
static HCELFILE sghSelectedCelFile = { 0 };
static int sgnSelectedFrames = 0;
static int sgnSelectedFrame = 0;
static BOOL sgfCodesLoaded = FALSE;

static BYTE * __fastcall D2CompGetCofData(TGFXINFO *ptGfxInfo, DWORD eClass, DWORD eMode, DWORD *pdwArg4, DWORD *pdwArg5, DWORD dwWClassToken);
static BOOL __fastcall D2CompLoadCof(D2COMPOSITEUNIT *ptCompositeUnit);
static DWORD __fastcall D2CompGetWeaponClass(const BYTE *pbCodes, DWORD eClass);
static void __cdecl D2CompLoadCodes(void);
static void __fastcall D2CompFixCode(int nComponent, BYTE *pbCode);
static void __fastcall D2CompLoadPalette(const char *pszName, int nPalette);
const char * __stdcall D2CompGetTitle(int eClass, int nRank, BOOL fExpansion);

static BYTE *D2CompCofNodeGetData(TCOFNODE *ptCofNode)
{
	BYTE *lpbCofData;

	lpbCofData = ptCofNode->lpbCofFile;
#line 974
	D2ASSERT(lpbCofData);
	return lpbCofData;
}

static BYTE *D2CompReadCof(const char *pszPath, DWORD *pdwSize)
{
	BYTE *lpbCofData;

#line 988
	lpbCofData = (BYTE *)ArchiveAllocBufferAndRead(D2WinArchiveGetArchive(), pszPath, pdwSize, D2_THIS_FILE, __LINE__);
#line 989
	D2ASSERT(lpbCofData);
#line 998
	D2ASSERT(((PTCOFHEADER)lpbCofData)->bVersion == COF_VERSION);
	return lpbCofData;
}

static BYTE *D2CompGetDrawOrder(BYTE *lpbCofData, int nDirection, int nFrame)
{
	BYTE *lpbFirstByte;
	PTCOFHEADER ptHeader;

	D2ASSERT(lpbCofData);
	ptHeader = (PTCOFHEADER)lpbCofData;
	lpbFirstByte = lpbCofData + sizeof(TCOFHEADER)
		+ (ptHeader->bNumFrames * nDirection + nFrame + (int)sizeof(TCOFLAYER)) * ptHeader->bNumLayers
		+ ptHeader->bNumFrames;
#line 1017
	D2ASSERT(lpbFirstByte);
	return lpbFirstByte;
}

static TCOFNODE *D2CompAddCofNode(DWORD eClass, DWORD eMode, DWORD dwWClassToken, const char *pszPath)
{
	TCOFNODE *ptCofNode;
	TCOFNODE *ptNode;

	for (ptNode = sgptCofNodes; ptNode; ptNode = ptNode->ptNext)
	{
		if (ptNode->dwMode == eMode && ptNode->dwClassId == eClass && ptNode->dwWClassToken == dwWClassToken)
		{
			ptNode->nRefCount++;
			break;
		}
	}
	if (ptNode)
		return ptNode;
#line 1064
	ptCofNode = (TCOFNODE *)D2ALLOC2(sizeof(TCOFNODE));
	memset(ptCofNode, 0, sizeof(TCOFNODE));
	ptCofNode->dwMode = eMode;
	ptCofNode->dwClassId = eClass;
	ptCofNode->nRefCount++;
	ptCofNode->dwWClassToken = dwWClassToken;
	ptCofNode->ptNext = sgptCofNodes;
	ptCofNode->ptPrev = NULL;
	if (sgptCofNodes)
		sgptCofNodes->ptPrev = ptCofNode;
	sgptCofNodes = ptCofNode;
	ptCofNode->lpbCofFile = D2CompReadCof(pszPath, &ptCofNode->dwFileSize);
	return ptCofNode;
}

static void D2CompRemoveCofNode(TCOFNODE *ptRemCofNode)
{
	TCOFNODE *ptNext;
	TCOFNODE *ptPrev;

#line 1094
	D2ASSERT(ptRemCofNode);
	if (!sgptCofNodes)
		return;
	if (--ptRemCofNode->nRefCount > 0)
		return;
	ptPrev = ptRemCofNode->ptPrev;
	ptNext = ptRemCofNode->ptNext;
#line 1106
	D2FREE2(ptRemCofNode->lpbCofFile);
	ptRemCofNode->lpbCofFile = NULL;
	if (!ptPrev)
	{
		sgptCofNodes = ptNext;
		if (ptNext)
			ptNext->ptPrev = NULL;
	}
	else if (!ptNext)
		ptPrev->ptNext = NULL;
	else
	{
		ptPrev->ptNext = ptNext;
		ptNext->ptPrev = ptPrev;
	}
#line 1131
	D2FREE2(ptRemCofNode);
}

static BYTE D2CompGetGameDirection(BYTE bDirection, DWORD dwDirections)
{
	BYTE bDir;

#line 1374
	D2ASSERT(bDirection < CELFILE_NUMGAMEDIRECTIONS);
	bDir = sgabGameDirections[ArchiveBitFindFirstSet(dwDirections)][bDirection];
#line 1376
	D2ASSERT(bDir <= CELFILE_NUMGAMEDIRECTIONS);
	return bDir;
}

void __fastcall sGetCelContextInfo(D2COMPOSITEUNIT *hCompositeUnit, D2CELCONTEXT *ptCelContext);

static int D2CompCountCels(D2COMPOSITEUNIT *hCompositeUnit, BYTE *lpbCofData, BYTE *lpbFirstByte, int *pnMax, BYTE bDirection, int nFrame)
{
	D2CELCONTEXT tCelContext;
	int eComponent;
	int nCels;
	int nValue;
	int i;

	nCels = 0;
	for (i = 0; i < (int)((PTCOFHEADER)lpbCofData)->bNumLayers; i++)
	{
		eComponent = lpbFirstByte[i];
#line 1398
		D2ASSERT(eComponent < NUM_COMPONENTS);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = NULL;
		tCelContext.dwDirection = bDirection;
		tCelContext.bComponent = (BYTE)eComponent;
		tCelContext.dwFrame = nFrame;
		sGetCelContextInfo(hCompositeUnit, &tCelContext);
		tCelContext.dwFlags |= 2;
		if (D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
		{
			nValue = D2CMPCelGetOffsetY(tCelContext.hCel) + hCompositeUnit->nX;
			if (nValue > *pnMax)
				*pnMax = nValue;
			nCels++;
		}
	}
	return nCels;
}

static void D2CompAddExtraString(D2COMPEXTRASTRING *ptStrings, int *nStrCount, const Unicode *pwszText, int *pnMaxWidth, int *pnTotalHeight)
{
	D2COMPEXTRASTRING *ptString;
	int nWidth;

	ptString = &ptStrings[*nStrCount];
#line 1823
	D2ASSERT(*nStrCount < MAXIMUM_NUMBER_OF_EXTRA_DATA_STRINGS);
	Unicode::strcpy(ptString->wszText, pwszText);
	D2WinFontGetTextSize(ptString->wszText, &ptString->nWidth, &ptString->nHeight);
	nWidth = ptString->nWidth + 6;
	if (*pnMaxWidth <= nWidth)
		*pnMaxWidth = nWidth;
	*pnTotalHeight += ptString->nHeight;
	(*nStrCount)++;
}

static void D2CompUnlinkAndFree(D2COMPOSITEUNIT *hCompositeUnit)
{
	D2COMPOSITEUNIT *ptPrev = hCompositeUnit->ptPrev;
	D2COMPOSITEUNIT *ptNext = hCompositeUnit->ptNext;

	if (!ptPrev)
	{
		sgptUnits = ptNext;
		if (ptNext)
			ptNext->ptPrev = NULL;
	}
	else
	{
		ptPrev->ptNext = ptNext;
		if (ptNext)
			ptNext->ptPrev = ptPrev;
	}
#line 2098
	D2FREE2(hCompositeUnit);
}

static void D2CompAllocGfxInfo(D2COMPOSITEUNIT *ptUnit)
{
	TGFXINFO *ptGfxInfo;

#line 2110
	ptGfxInfo = (TGFXINFO *)D2ALLOC2(sizeof(TGFXINFO));
#line 2111
	D2ASSERT(ptGfxInfo);
	ptGfxInfo->ptCofNode = NULL;
	ptUnit->ptGfxInfo = ptGfxInfo;
}

void __cdecl operator delete(void *p)
{
	if (p)
		SMemFree(p, "delete", -1, 0);
}

void * __cdecl operator new(unsigned int nBytes)
{
	return SMemAlloc(nBytes, "new", -1, 0);
}

void __fastcall sGetCelContextInfo(D2COMPOSITEUNIT *hCompositeUnit, D2CELCONTEXT *ptCelContext)
{
	TGFXINFO *ptGfxInfo;
	BYTE *lpbCofData;
	TCOFLAYER *ptLayer;
	int eComponent;
	DWORD dwArg4;
	DWORD dwArg5;
	DWORD i;
	char szToken[4];

	eComponent = ptCelContext->bComponent;
	ptCelContext->dwClassId = hCompositeUnit->dwClassId;
	ptCelContext->dwMode = hCompositeUnit->dwMode;
	ptCelContext->tUnitInfo.dwComponentToken = sgadwComponentTokens[eComponent];
	ptCelContext->tUnitInfo.dwWClassToken = sgadwWClassTokens[hCompositeUnit->dwWeaponClass];
	ptCelContext->tUnitInfo.dwUnitToken = sgadwClassTokens[hCompositeUnit->dwClassId];
	ptCelContext->tUnitInfo.dwVariantToken = 544500076;
	if (hCompositeUnit->adwGearTokens[eComponent])
		ptCelContext->tUnitInfo.dwVariantToken = hCompositeUnit->adwGearTokens[eComponent];
	ptGfxInfo = hCompositeUnit->ptGfxInfo;
#line 1263
	D2ASSERT(ptGfxInfo);
	dwArg5 = 0;
	dwArg4 = 0;
	lpbCofData = D2CompGetCofData(ptGfxInfo, hCompositeUnit->dwClassId, hCompositeUnit->dwMode, &dwArg4, &dwArg5, sgadwWClassTokens[hCompositeUnit->dwWeaponClass]);
#line 1267
	D2ASSERT(lpbCofData);
	ptLayer = (TCOFLAYER *)(lpbCofData + sizeof(TCOFHEADER));
	for (i = 0; i < ((PTCOFHEADER)lpbCofData)->bNumLayers; ptLayer++, i++)
	{
#line 1275
		D2ASSERT(eComponent < NUM_COMPONENTS);
		if (ptLayer->bComponent == eComponent)
		{
			if ((int)ptCelContext->dwClassId < 7)
				ptCelContext->dwUnitType = 0;
			else
				ptCelContext->dwUnitType = 1;
			ptCelContext->tUnitInfo.dwModeToken = sgadwModeTokens[ptCelContext->dwMode];
			if (!ptCelContext->tUnitInfo.dwVariantToken)
#line 1292
				D2FATAL("[sGetCelContextInfo] This should not happen.\n");
			*(DWORD *)szToken = 0;
			szToken[0] = ptLayer->szWClass[0] ? ptLayer->szWClass[0] : ' ';

			szToken[1] = ptLayer->szWClass[1] ? ptLayer->szWClass[1] : ' ';

			szToken[2] = ptLayer->szWClass[2] ? ptLayer->szWClass[2] : ' ';

			szToken[3] = ptLayer->szWClass[3] ? ptLayer->szWClass[3] : ' ';

			ptCelContext->tUnitInfo.dwWClassToken = *(DWORD *)szToken;
			break;
		}
	}
#line 1304
	D2ASSERT(ptCelContext->tUnitInfo.dwComponentToken);
	D2ASSERT(ptCelContext->tUnitInfo.dwUnitToken);
	D2ASSERT(ptCelContext->tUnitInfo.dwWClassToken);
	if (!ptCelContext->tUnitInfo.dwVariantToken)
		ptCelContext->tUnitInfo.dwVariantToken = 544766072;
	if (!ptCelContext->tUnitInfo.dwModeToken)
		ptCelContext->tUnitInfo.dwModeToken = 544766072;
}

static inline TUNITCOFNODE *D2CompFindUnitCofNode(TGFXINFO *ptGfxInfo, DWORD eMode, DWORD dwWClassToken)
{
	TUNITCOFNODE *ptUnitCofNode;

#line 1207
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->ptCofNode->dwMode == eMode && ptUnitCofNode->ptCofNode->dwWClassToken == dwWClassToken)
			return ptUnitCofNode;
	}
	return NULL;
}

static inline void D2CompGetCofPath(DWORD nClass, DWORD nMode, DWORD dwWClassToken, char *pszPath)
{
	char szWClass[4];
	char szMode[4];
	char szClass[4];
	const char *pszToken;
	DWORD dwClassToken;
	DWORD dwModeToken;
	HANDLE hFile;

	dwClassToken = sgadwClassTokens[nClass];
	dwModeToken = sgadwModeTokens[nMode];
	pszToken = (const char *)&dwWClassToken;
	szWClass[0] = pszToken[0] == ' ' ? 0 : pszToken[0];
	szWClass[1] = pszToken[1] == ' ' ? 0 : pszToken[1];
	szWClass[2] = pszToken[2] == ' ' ? 0 : pszToken[2];
	szWClass[3] = 0;
	pszToken = (const char *)&dwClassToken;
	szClass[0] = pszToken[0] == ' ' ? 0 : pszToken[0];
	szClass[1] = pszToken[1] == ' ' ? 0 : pszToken[1];
	szClass[2] = pszToken[2] == ' ' ? 0 : pszToken[2];
	szClass[3] = 0;
	pszToken = (const char *)&dwModeToken;
	szMode[0] = pszToken[0] == ' ' ? 0 : pszToken[0];
	szMode[1] = pszToken[1] == ' ' ? 0 : pszToken[1];
	szMode[2] = pszToken[2] == ' ' ? 0 : pszToken[2];
	szMode[3] = 0;
	wsprintfA(pszPath, "%s\\%s\\COF\\%s%s%s.COF", nClass < 7 ? "DATA\\GLOBAL\\CHARS" : "DATA\\GLOBAL\\MONSTERS", szClass, szClass, szMode, szWClass);
	if (SafesockOpenStormFile(pszPath, &hFile))
	{
		SafesockCloseStormFile(hFile);
		return;
	}
	*pszPath = 0;
}

static BYTE * __fastcall D2CompGetCofData(TGFXINFO *ptGfxInfo, DWORD eClass, DWORD eMode, DWORD *pdwArg4, DWORD *pdwArg5, DWORD dwWClassToken)
{
	TUNITCOFNODE *ptUnitCofNode;
	TCOFNODE *ptCofNode;

	ptUnitCofNode = D2CompFindUnitCofNode(ptGfxInfo, eMode, dwWClassToken);
	if (!ptUnitCofNode)
	{
		char szPath[MAX_PATH] = { 0 };

		D2CompGetCofPath(eClass, eMode, dwWClassToken, szPath);
		if (!szPath[0])
			return NULL;
#line 1221
		ptUnitCofNode = (TUNITCOFNODE *)D2ALLOC2(sizeof(TUNITCOFNODE));
		D2ASSERT(ptUnitCofNode);
		memset(ptUnitCofNode, 0, sizeof(TUNITCOFNODE));
		ptCofNode = D2CompAddCofNode(eClass, eMode, dwWClassToken, szPath);
#line 1225
		D2ASSERT(ptCofNode);
		ptUnitCofNode->ptCofNode = ptCofNode;
		ptUnitCofNode->ptNext = ptGfxInfo->ptCofNode;
		ptGfxInfo->ptCofNode = ptUnitCofNode;
	}
#line 1231
	D2ASSERT(ptUnitCofNode->ptCofNode->lpbCofFile);
	return ptUnitCofNode->ptCofNode->lpbCofFile;
}

void __fastcall D2CompUnitDrawUnder(D2COMPOSITEUNIT *hCompositeUnit)
{
	TGFXINFO *ptGfxInfo;
	TUNITCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	BYTE *lpbFirstByte;
	int eComponent;
	int nFrame;
	int nX;
	int nY;
	DWORD dwToken;
	DWORD eMode;
	DWORD j;
	int nMax;

#line 1435
	D2ASSERT(hCompositeUnit);
	if (!(hCompositeUnit->dwFlags & gdwBitMasks[0]) || !(hCompositeUnit->dwFlags & gdwBitMasks[2]))
		return;
	nX = hCompositeUnit->nX - 2;
	nY = hCompositeUnit->nY;
	ptGfxInfo = hCompositeUnit->ptGfxInfo;
#line 1451
	D2ASSERT(ptGfxInfo);
	eMode = hCompositeUnit->dwMode;
	dwToken = sgadwWClassTokens[hCompositeUnit->dwWeaponClass];
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->ptCofNode->dwMode == eMode && ptUnitCofNode->ptCofNode->dwWClassToken == dwToken)
			break;
	}
	if (!ptUnitCofNode)
		return;
	lpbCofData = ptUnitCofNode->ptCofNode->lpbCofFile;
#line 1459
	D2ASSERT(lpbCofData);
	nFrame = hCompositeUnit->nAnimPos >> 8;
	lpbFirstByte = D2CompGetDrawOrder(lpbCofData, hCompositeUnit->bDirection, nFrame);
	nMax = 0;
	if (D2CompCountCels(hCompositeUnit, lpbCofData, lpbFirstByte, &nMax, hCompositeUnit->bDirection, nFrame) <= 0)
		return;
	j = 0;
	for (; j < ((PTCOFHEADER)lpbCofData)->bNumLayers; j++)
	{
		D2CELCONTEXT tCelContext;

		eComponent = lpbFirstByte[j];
#line 1474
		D2ASSERT(eComponent < NUM_COMPONENTS);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.bComponent = (BYTE)eComponent;
		tCelContext.dwDirection = hCompositeUnit->bDirection;
		tCelContext.hCelFile = NULL;
		tCelContext.dwFrame = nFrame;
		sGetCelContextInfo(hCompositeUnit, &tCelContext);
		tCelContext.dwFlags |= 2;
		D2GfxScaleDrawSpriteShadow(&tCelContext, nX, nY);
	}
}

static inline BYTE *D2CompGetColorShift(int nColor)
{
	int nPalette;
	int nShade;

	nPalette = nColor >> 5;
	nShade = nColor & 31;
	if (nShade >= 0 && nShade < 21 && nPalette >= 0 && nPalette < 9 && nPalette != 0 && (nPalette <= 2 || nPalette > 4))
		return sgatPalettes[nPalette].aabShifts[nShade];
	return NULL;
}

BOOL __fastcall D2CompUnitDraw(D2COMPOSITEUNIT *hCompositeUnit, DWORD dwColor)
{
	TGFXINFO *ptGfxInfo;
	TUNITCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	BYTE *lpbFirstByte;
	D2CELCONTEXT tCelContext;
	BYTE abEmblemShift[256];
	BYTE *pbShift;
	DWORD dwDrawMode;
	DWORD dwTick;
	int eComponent;
	int nFrame;
	int nColor;
	BYTE bDir;
	DWORD dwToken;
	DWORD eMode;
	int i;

#line 1499
	D2ASSERT(hCompositeUnit);
	if (!(hCompositeUnit->dwFlags & gdwBitMasks[0]))
		return FALSE;
	if (hCompositeUnit->dwFlags & gdwBitMasks[10])
	{
#line 1510
		D2ASSERT(sghSelectedCelFile);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghSelectedCelFile;
		tCelContext.dwFrame = sgnSelectedFrame;
		tCelContext.dwDirection = 0;
		D2GfxScaleDrawCel(&tCelContext, hCompositeUnit->nX + 5, hCompositeUnit->nY - 5, -1, 3, 0);
	}
	if (hCompositeUnit->hEmblemCelFile)
	{
		abEmblemShift[1] = hCompositeUnit->bEmblemColorA;
		abEmblemShift[2] = hCompositeUnit->bEmblemColorB;
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = hCompositeUnit->hEmblemCelFile;
		tCelContext.dwDirection = 0;
		tCelContext.dwFrame = 0;
		tCelContext.field_10 = 1;
		D2GfxScaleDrawCel(&tCelContext, hCompositeUnit->nX - 20, hCompositeUnit->nY - 60, -1, 5, abEmblemShift);
	}
	ptGfxInfo = hCompositeUnit->ptGfxInfo;
#line 1546
	D2ASSERT(ptGfxInfo);
	eMode = hCompositeUnit->dwMode;
	dwToken = sgadwWClassTokens[hCompositeUnit->dwWeaponClass];
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		if (ptUnitCofNode->ptCofNode->dwMode == eMode && ptUnitCofNode->ptCofNode->dwWClassToken == dwToken)
			break;
	}
	if (!ptUnitCofNode)
		return FALSE;
	lpbCofData = ptUnitCofNode->ptCofNode->lpbCofFile;
#line 1555
	D2ASSERT(lpbCofData);
	nFrame = hCompositeUnit->nAnimPos >> 8;
	lpbFirstByte = D2CompGetDrawOrder(lpbCofData, hCompositeUnit->bDirection, nFrame);
	if ((hCompositeUnit->dwFlags & gdwBitMasks[5]) && (hCompositeUnit->dwFlags & gdwBitMasks[4]))
		dwDrawMode = 1;
	else
		dwDrawMode = 5;
	for (i = 0; i < (int)((PTCOFHEADER)lpbCofData)->bNumLayers; i++)
	{
		eComponent = lpbFirstByte[i];
		memset(&tCelContext, 0, sizeof(tCelContext));
		bDir = D2CompGetGameDirection(hCompositeUnit->bDirection, hCompositeUnit->bNumDirections);
		tCelContext.hCelFile = NULL;
		tCelContext.dwDirection = bDir;
		tCelContext.dwFrame = nFrame;
		tCelContext.bComponent = (BYTE)eComponent;
		sGetCelContextInfo(hCompositeUnit, &tCelContext);
		tCelContext.dwFlags |= 2;
		nColor = hCompositeUnit->abColors[eComponent];
		pbShift = NULL;
		if (nColor != 255)
			pbShift = D2CompGetColorShift(nColor);
		D2GfxScaleDrawCel(&tCelContext, hCompositeUnit->nX, hCompositeUnit->nY, dwColor, dwDrawMode, pbShift);
	}
	hCompositeUnit->nAnimPos += hCompositeUnit->nAnimRate;
	if ((hCompositeUnit->nAnimPos >> 8) >= hCompositeUnit->nFrames - 1)
		hCompositeUnit->nAnimPos = 0;
	dwTick = GetTickCount();
	if (dwTick > sgdwNextFrameTick)
	{
		sgdwNextFrameTick = dwTick + 66;
		if (++sgnSquelchFrame >= sgnSquelchFrames)
			sgnSquelchFrame = 0;
		if (++sgnSelectedFrame >= sgnSelectedFrames)
			sgnSelectedFrame = 0;
	}
	if (hCompositeUnit->dwFlags & gdwBitMasks[9])
	{
#line 1624
		D2ASSERT(sghSquelchCelFile);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = sghSquelchCelFile;
		tCelContext.dwFrame = sgnSquelchFrame;
		tCelContext.dwDirection = 0;
		D2GfxScaleDrawCel(&tCelContext, hCompositeUnit->nX, hCompositeUnit->nY + 10, -1, 3, 0);
	}
	return TRUE;
}

static void D2CompDrawCutName(D2COMPOSITEUNIT *hCompositeUnit, Unicode *pwszName, int nY, DWORD dwColor, BOOL fShadow)
{
	char szName[512];
	BOOL fCut;
	int nLength;
	int nWidth;
	int nHeight;
	int i;

	D2WinFontSet(12);
	i = 0;
	Unicode::unicode2Win(szName, pwszName, 300);
	nLength = strlen(szName);
	fCut = FALSE;
	for (; i < nLength; i++)
	{
		if (D2WinFontGetTextWidthN(pwszName, i + 1) >= 120)
		{
			fCut = TRUE;
			break;
		}
	}
	szName[i] = 0;
	if (fCut)
		strcat(szName, "...");
	Unicode::win2Unicode(pwszName, szName, 299);
	D2WinFontGetTextSize(pwszName, &nWidth, &nHeight);
	if (fShadow)
		D2WinFontDrawText(pwszName, hCompositeUnit->nX - (nWidth >> 1) - 1, nY - 1, 6, 0);
	D2WinFontDrawText(pwszName, hCompositeUnit->nX - (nWidth >> 1), nY, dwColor, 0);
}

BOOL __fastcall D2CompUnitDrawName(D2COMPOSITEUNIT *hCompositeUnit)
{
	const char *pszTitle;
	DWORD dwColor;
	BOOL fShadow;
	int nY;

#line 1698
	D2ASSERT(hCompositeUnit);
	if (!(hCompositeUnit->dwFlags & gdwBitMasks[1]))
		return FALSE;
	nY = hCompositeUnit->nY + 6;
	Unicode wszName[256];
	dwColor = 0;
	fShadow = FALSE;
	if (hCompositeUnit->dwClassId == 18)
	{
		fShadow = TRUE;
		dwColor = 3;
	}
	else if (hCompositeUnit->dwClassId == 16)
	{
		dwColor = 3;
		fShadow = TRUE;
	}
	else if (hCompositeUnit->dwFlags & gdwBitMasks[5])
		dwColor = 1;
	if (hCompositeUnit->dwFlags & gdwBitMasks[8])
		nY += 15;
	if (!(hCompositeUnit->dwFlags & gdwBitMasks[6]) && !(hCompositeUnit->dwFlags & gdwBitMasks[7]))
	{
		if (hCompositeUnit->dwProduct == 1144144982 || hCompositeUnit->dwProduct == 1144148820 || hCompositeUnit->dwProduct == 1144150096)
			Unicode::strcpy(wszName, hCompositeUnit->wszCharacterName);
		else
			Unicode::strcpy(wszName, hCompositeUnit->wszAccountName);
	}
	else
	{
		pszTitle = D2CompGetTitle(hCompositeUnit->dwClassId, ((hCompositeUnit->dwFlags >> 5) & 1) * 3 + ((hCompositeUnit->dwFlags >> 7) & 1) * 2 + ((hCompositeUnit->dwFlags >> 6) & 1), (hCompositeUnit->dwFlags >> 12) & 1);
		Unicode wszTitle[256];
		Unicode::win2Unicode(wszTitle, pszTitle, 255);
		memset(wszName, 0, sizeof(wszName));
		Unicode::strcpy(wszName, wszTitle);
		Unicode::strcat(wszName, hCompositeUnit->wszCharacterName);
	}
	Unicode wszBrace[256];
	if (Unicode::strlen(hCompositeUnit->wszBracedText))
	{
		Unicode::toUnicode(wszBrace, " {", 256);
		Unicode::strcat(wszName, wszBrace);
		Unicode::strcat(wszName, hCompositeUnit->wszBracedText);
		Unicode::toUnicode(wszBrace, "}", 256);
		Unicode::strcat(wszName, wszBrace);
	}
	D2CompDrawCutName(hCompositeUnit, wszName, nY, dwColor, fShadow);
	return TRUE;
}

BOOL __fastcall D2CompUnitDrawInfo(D2COMPOSITEUNIT *hCompositeUnit)
{
	RECT tRect;
	BOOL fDiablo2;
	int nValidStrings;
	int nMaxWidth;
	int nTotalHeight;
	int nBoxX;
	int nBoxY;
	int nLeft;
	int nTop;
	int nShift;
	int nTextY;
	int nFirstColor;
	int i;
	int nColor;
	D2COMPEXTRASTRING *ptString;

#line 1839
	D2ASSERT(hCompositeUnit);
	Unicode wszText[256];
	if (!(hCompositeUnit->dwFlags & gdwBitMasks[3]))
		return FALSE;
	SetRect(&tRect, hCompositeUnit->nX - 30, hCompositeUnit->nY - 80, hCompositeUnit->nX + 30, hCompositeUnit->nY + 20);
	if (!D2WinMouseInRect(&tRect))
		return FALSE;
	nBoxY = hCompositeUnit->nY - 80;
	nBoxX = hCompositeUnit->nX;
	nMaxWidth = 0;
	nTotalHeight = 0;
	D2COMPEXTRASTRING atStrings[MAXIMUM_NUMBER_OF_EXTRA_DATA_STRINGS];
	nValidStrings = 0;
	nFirstColor = 0;
	D2WinFontSet(1);
	fDiablo2 = FALSE;
	if (hCompositeUnit->dwClassId == 17)
	{
		Unicode::toUnicode(wszText, "Moderator", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
		fDiablo2 = TRUE;
	}
	else if (hCompositeUnit->dwClassId == 18)
	{
		Unicode::toUnicode(wszText, "Sysop", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
		nFirstColor = 3;
	}
	else if (hCompositeUnit->dwClassId == 16)
	{
		Unicode::toUnicode(wszText, "Blizzard Rep", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
		nFirstColor = 3;
	}
	else if (hCompositeUnit->dwClassId == 21)
	{
		Unicode::toUnicode(wszText, "Speaker", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	else if (hCompositeUnit->dwClassId == 19)
	{
		Unicode::toUnicode(wszText, "Referee", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	else if (hCompositeUnit->dwClassId == 20)
	{
		Unicode::toUnicode(wszText, "Chat", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	else if (hCompositeUnit->dwClassId == 22)
	{
		Unicode::toUnicode(wszText, "Open Character", 256);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	else if (hCompositeUnit->dwProduct == 1144144982 || hCompositeUnit->dwProduct == 1144150096 || hCompositeUnit->dwProduct == 1144148820)
		fDiablo2 = TRUE;
	else
	{
		switch (hCompositeUnit->dwProduct)
		{
		case 1397053520:
			Unicode::toUnicode(wszText, "Brood War", 256);
			break;
		case 1146246220:
		case 1146377044:
			Unicode::toUnicode(wszText, "Diablo", 256);
			break;
		case 1146308690:
			Unicode::toUnicode(wszText, "Diablo Shareware", 256);
			break;
		case 1397966930:
			Unicode::toUnicode(wszText, "Starcraft Shareware", 256);
			break;
		case 1398030674:
		case 1246975058:
			Unicode::toUnicode(wszText, "Starcraft", 256);
			break;
		case 1462911566:
			Unicode::toUnicode(wszText, "Warcraft II", 256);
			break;
		default:
			Unicode::toUnicode(wszText, "Unknown", 256);
			break;
		}
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	if (fDiablo2 && hCompositeUnit->nLevel > 0)
	{
		memset(wszText, 0, sizeof(wszText));
		Unicode::sprintf(256, wszText, StrGetStringByIndex(5017), hCompositeUnit->nLevel);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
		if (hCompositeUnit->dwFlags & gdwBitMasks[5])
			D2CompAddExtraString(atStrings, &nValidStrings, StrGetStringByIndex(5016), &nMaxWidth, &nTotalHeight);
		Unicode::toUnicode(wszText, "Realm: ", 256);
		Unicode::strcat(wszText, hCompositeUnit->wszRealmName);
		D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	}
	Unicode::toUnicode(wszText, "Account Name: ", 256);
	Unicode::strcat(wszText, hCompositeUnit->wszAccountName);
	D2CompAddExtraString(atStrings, &nValidStrings, wszText, &nMaxWidth, &nTotalHeight);
	nTotalHeight += 6;
	nLeft = nBoxX - (nMaxWidth >> 1);
	nShift = 0;
	if (nLeft < 0)
	{
		nShift = -nLeft;
		nLeft = 0;
	}
	else if (nLeft + nMaxWidth > 800)
	{
		nShift = 800 - nLeft - nMaxWidth;
		nLeft = 800 - nMaxWidth;
	}
	nTop = nBoxY - nTotalHeight;
	D2GfxScaleFillSpan(nLeft, nTop, nLeft + nMaxWidth, nBoxY, 0, 2);
	nBoxX += nShift;
	nTextY = nTop + 3;
#line 2012
	D2ASSERT(nValidStrings <= MAXIMUM_NUMBER_OF_EXTRA_DATA_STRINGS);
	for (i = 0; i < nValidStrings; i++)
	{
		ptString = &atStrings[i];
		nTextY += ptString->nHeight;
		nColor = 0;
		if (i == 0)
			nColor = nFirstColor;
		D2WinFontDrawText(ptString->wszText, nBoxX - (ptString->nWidth >> 1), nTextY, nColor, 0);
	}
	return TRUE;
}

void __stdcall D2CompFree(D2COMPOSITEUNIT *hCompositeUnit, BOOL fFreeUnit)
{
	TGFXINFO *ptGfxInfo;
	TUNITCOFNODE *ptUnitCofNode;
	TUNITCOFNODE *ptNext;

#line 2127
	D2ASSERT(hCompositeUnit);
	ptGfxInfo = hCompositeUnit->ptGfxInfo;
#line 2131
	D2ASSERT(ptGfxInfo);
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptNext)
	{
		ptNext = ptUnitCofNode->ptNext;
		D2CompRemoveCofNode(ptUnitCofNode->ptCofNode);
#line 2139
		D2FREE2(ptUnitCofNode);
	}
	ptGfxInfo->ptCofNode = NULL;
#line 2145
	D2FREE2(ptGfxInfo);
	if (hCompositeUnit->hEmblemCelFile)
	{
		D2WinArchiveFreeCel(hCompositeUnit->hEmblemCelFile);
		hCompositeUnit->hEmblemCelFile = NULL;
	}
	if (fFreeUnit)
		D2CompUnlinkAndFree(hCompositeUnit);
}

void __stdcall D2CompSetUserData(D2COMPOSITEUNIT *hCompositeUnit, const Unicode *pwszAccount, const Unicode *pwszCharacter, const Unicode *pwszBraced, const Unicode *pwszRealm, int nLevel, DWORD dwProduct)
{
#line 2176
	D2ASSERT(hCompositeUnit);
	Unicode::strcpy(hCompositeUnit->wszAccountName, pwszAccount);
	Unicode::strcpy(hCompositeUnit->wszCharacterName, pwszCharacter);
	Unicode::strcpy(hCompositeUnit->wszBracedText, pwszBraced);
	Unicode::strcpy(hCompositeUnit->wszRealmName, pwszRealm);
	hCompositeUnit->nLevel = nLevel;
	hCompositeUnit->dwProduct = dwProduct;
}

BOOL __fastcall D2CompSetMode(D2COMPOSITEUNIT *hCompositeUnit, DWORD eMode)
{
	TGFXINFO *ptGfxInfo;
	TUNITCOFNODE *ptUnitCofNode;
	DWORD dwNodeMode;
	BYTE *lpbCofData;
	PTCOFHEADER ptHeader;

#line 2199
	D2ASSERT(hCompositeUnit);
	ptGfxInfo = hCompositeUnit->ptGfxInfo;
	for (ptUnitCofNode = ptGfxInfo->ptCofNode; ptUnitCofNode; ptUnitCofNode = ptUnitCofNode->ptNext)
	{
		dwNodeMode = ptUnitCofNode->ptCofNode->dwMode;
		if (dwNodeMode == eMode)
		{
			lpbCofData = D2CompCofNodeGetData(ptUnitCofNode->ptCofNode);
			ptHeader = (PTCOFHEADER)lpbCofData;
			hCompositeUnit->dwMode = eMode;
			hCompositeUnit->nFrames = ptHeader->bNumFrames;
			hCompositeUnit->nAnimPos = 0;
			hCompositeUnit->nAnimRate = ptHeader->dwAnimRate;
			hCompositeUnit->bNumDirections = ptHeader->bNumDirections;
			return TRUE;
		}
	}
	return FALSE;
}

void * __stdcall D2CompLoadExcelFile(HD2ARCHIVE hArchive, const char *pszName, const char *pszExt, DWORD *pdwSize)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", pszName, pszExt);
#line 2356
	return ArchiveAllocBufferAndRead(hArchive, szPath, pdwSize, D2_THIS_FILE, __LINE__);
}

/* no caller, dropped by the link: 1.14d has it here, unreferenced too */
void __stdcall D2CompFreeExcelFile(EXCELFILE *hExcel, void *pbData)
{
	ExcelClose(hExcel);
#line 2362
	D2FREEPOOL(NULL, pbData);
}

void * __stdcall D2CompLoadTable(HD2ARCHIVE hArchive, char *pszName, EXCELFIELD *ptFields, int *pnRows, int nStride)
{
	DWORD dwSize = 0;
	char *pbData;
	EXCELFILE *ptExcel;
	int nRows;
	int nByteSize;
	BYTE *pbRecords;

	if (sgfReadBinTables)
		pbData = (char *)D2CompLoadExcelFile(hArchive, pszName, ".bin", &dwSize);
	else if (_stricmp(pszName, "leveldefs") == 0)
		pbData = (char *)D2CompLoadExcelFile(hArchive, "levels", ".txt", &dwSize);
	else
		pbData = (char *)D2CompLoadExcelFile(hArchive, pszName, ".txt", &dwSize);
#line 2491
	D2ASSERT(pbData);
	if (sgfReadBinTables)
	{
		nRows = *(int *)pbData;
		pbRecords = (BYTE *)pbData + 4;
	}
	else
	{
		ptExcel = ExcelOpen(pbData, dwSize);
		nRows = ExcelGetRowCount(ptExcel);
		nByteSize = nRows * nStride;
#line 2516
		pbRecords = (BYTE *)D2ALLOCPOOL(NULL, nByteSize);
		memset(pbRecords, 0, nByteSize);
		ExcelReadRecords(ptExcel, ptFields, pbRecords, nRows, nStride);
		ExcelClose(ptExcel);
	}
	if (pnRows)
		*pnRows = nRows;
	return pbRecords;
}

static __inline void D2CompSetItemName(int nItem)
{
	char szCode[4];

	memset(sgtItemStats.ptItemStats[nItem].wszName, 0, 64);
	szCode[0] = ((char *)&sgtItemStats.ptItemStats[nItem].code)[0] == ' ' ? 0 : ((char *)&sgtItemStats.ptItemStats[nItem].code)[0];
	szCode[1] = ((char *)&sgtItemStats.ptItemStats[nItem].code)[1] == ' ' ? 0 : ((char *)&sgtItemStats.ptItemStats[nItem].code)[1];
	szCode[2] = ((char *)&sgtItemStats.ptItemStats[nItem].code)[2] == ' ' ? 0 : ((char *)&sgtItemStats.ptItemStats[nItem].code)[2];
	szCode[3] = 0;
	Unicode::strncpy(sgtItemStats.ptItemStats[nItem].wszName, StrGetStringByKey(szCode), 64);
}

void __fastcall D2CompLoadItems(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, version), NULL },
		{ "compactsave", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, compactsave), NULL },
		{ "type", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMSTXT, type), &sgptItemTypesIndex },
		{ "hit class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMSTXT, bHitClass), &sgptHitClassIndex },
		{ "gemapplytype", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, gemapplytype), NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, levelreq), NULL },
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, code), NULL },
		{ "alternategfx", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, alternategfx), NULL },
		{ "spawnable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, spawnable), NULL },
		{ "rarity", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, rarity), NULL },
		{ "level", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, level), NULL },
		{ "mindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, mindam), NULL },
		{ "maxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, maxdam), NULL },
		{ "2handmindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMinDam), NULL },
		{ "2handmaxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMaxDam), NULL },
		{ "minmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, minmisdam), NULL },
		{ "maxmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, maxmisdam), NULL },
		{ "minac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minac), NULL },
		{ "maxac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxac), NULL },
		{ "block", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, block), NULL },
		{ "absorbs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, absorbs), NULL },
		{ "rangeadder", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rangeadder), NULL },
		{ "speed", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, speed), NULL },
		{ "strbonus", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, strbonus), NULL },
		{ "dexbonus", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, dexbonus), NULL },
		{ "reqstr", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, reqstr), NULL },
		{ "reqdex", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, reqdex), NULL },
		{ "invwidth", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invwidth), NULL },
		{ "invheight", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invheight), NULL },
		{ "stackable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, stackable), NULL },
		{ "minstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minstack), NULL },
		{ "maxstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxstack), NULL },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, invfile), NULL },
		{ "uniqueinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, uniqueinvfile), NULL },
		{ "setinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, setinvfile), NULL },
		{ "durability", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, durability), NULL },
		{ "nodurability", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, nodurability), NULL },
		{ "missile", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, missile), NULL },
		{ "component", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, component), NULL },
		{ "cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, cost), NULL },
		{ "ubercode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ubercode), NULL },
		{ "wclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, wclass), NULL },
		{ "2handedwclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, dwTwoHandedWClass), NULL },
		{ "1or2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bOneOrTwoHanded), NULL },
		{ "name", EXCEL_TYPE_STRING, 63, offsetof(ITEMSTXT, name), NULL },
		{ "BetterGem", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, BetterGem), NULL },
		{ "rArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rArm), NULL },
		{ "lArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lArm), NULL },
		{ "torso", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, torso), NULL },
		{ "legs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, legs), NULL },
		{ "rspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rspad), NULL },
		{ "lspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lspad), NULL },
		{ "2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHanded), NULL },
		{ "useable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, useable), NULL },
		{ "subtype", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, subtype), NULL },
		{ "sound", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, sound), NULL },
		{ "unique", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, unique), NULL },
		{ "quest", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, quest), NULL },
		{ "transparent", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transparent), NULL },
		{ "transtbl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transtbl), NULL },
		{ "lightradius", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, lightradius), NULL },
		{ "belt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, belt), NULL },
		{ "autobelt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, autobelt), NULL },
		{ "missiletype", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, missiletype), NULL },
		{ "spellicon", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, spellicon), NULL },
		{ "durwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, durwarning), NULL },
		{ "qntwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, qntwarning), NULL },
		{ "hasinv", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, hasinv), NULL },
		{ "gemsockets", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, gemsockets), NULL },
		{ "gemoffset", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, gemoffset), NULL },
		{ "SkipName", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, SkipName), NULL },
		{ "bitfield1", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, bitfield1), NULL },
		{ "CharsiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[2]), NULL },
		{ "CharsiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[2]), NULL },
		{ "CharsiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[2]), NULL },
		{ "CharsiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[2]), NULL },
		{ "CharsiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[2]), NULL },
		{ "GheedMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[1]), NULL },
		{ "GheedMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[1]), NULL },
		{ "GheedMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[1]), NULL },
		{ "GheedMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[1]), NULL },
		{ "GheedMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[1]), NULL },
		{ "AkaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[0]), NULL },
		{ "AkaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[0]), NULL },
		{ "AkaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[0]), NULL },
		{ "AkaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[0]), NULL },
		{ "AkaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[0]), NULL },
		{ "FaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[3]), NULL },
		{ "FaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[3]), NULL },
		{ "FaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[3]), NULL },
		{ "FaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[3]), NULL },
		{ "FaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[3]), NULL },
		{ "LysanderMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[4]), NULL },
		{ "LysanderMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[4]), NULL },
		{ "LysanderMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[4]), NULL },
		{ "LysanderMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[4]), NULL },
		{ "LysanderMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[4]), NULL },
		{ "DrognanMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[5]), NULL },
		{ "DrognanMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[5]), NULL },
		{ "DrognanMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[5]), NULL },
		{ "DrognanMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[5]), NULL },
		{ "DrognanMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[5]), NULL },
		{ "HraltiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[6]), NULL },
		{ "HraltiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[6]), NULL },
		{ "HraltiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[6]), NULL },
		{ "HraltiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[6]), NULL },
		{ "HraltiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[6]), NULL },
		{ "AlkorMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[7]), NULL },
		{ "AlkorMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[7]), NULL },
		{ "AlkorMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[7]), NULL },
		{ "AlkorMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[7]), NULL },
		{ "AlkorMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[7]), NULL },
		{ "OrmusMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[8]), NULL },
		{ "OrmusMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[8]), NULL },
		{ "OrmusMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[8]), NULL },
		{ "OrmusMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[8]), NULL },
		{ "OrmusMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[8]), NULL },
		{ "ElzixMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[9]), NULL },
		{ "ElzixMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[9]), NULL },
		{ "ElzixMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[9]), NULL },
		{ "ElzixMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[9]), NULL },
		{ "ElzixMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[9]), NULL },
		{ "AshearaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[10]), NULL },
		{ "AshearaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[10]), NULL },
		{ "AshearaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[10]), NULL },
		{ "AshearaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[10]), NULL },
		{ "AshearaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[10]), NULL },
		{ "CainMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[11]), NULL },
		{ "CainMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[11]), NULL },
		{ "CainMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[11]), NULL },
		{ "CainMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[11]), NULL },
		{ "CainMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[11]), NULL },
		{ "HalbuMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[12]), NULL },
		{ "HalbuMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[12]), NULL },
		{ "HalbuMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[12]), NULL },
		{ "HalbuMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[12]), NULL },
		{ "HalbuMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[12]), NULL },
		{ "JamellaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[13]), NULL },
		{ "JamellaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[13]), NULL },
		{ "JamellaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[13]), NULL },
		{ "JamellaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[13]), NULL },
		{ "JamellaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[13]), NULL },
		{ "MalahMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[14]), NULL },
		{ "MalahMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[14]), NULL },
		{ "MalahMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[14]), NULL },
		{ "MalahMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[14]), NULL },
		{ "MalahMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[14]), NULL },
		{ "LarzukMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[15]), NULL },
		{ "LarzukMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[15]), NULL },
		{ "LarzukMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[15]), NULL },
		{ "LarzukMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[15]), NULL },
		{ "LarzukMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[15]), NULL },
		{ "DrehyaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[16]), NULL },
		{ "DrehyaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[16]), NULL },
		{ "DrehyaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[16]), NULL },
		{ "DrehyaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[16]), NULL },
		{ "DrehyaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[16]), NULL },
		{ "Transmogrify", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, Transmogrify), NULL },
		{ "TMogType", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, TMogType), NULL },
		{ "TMogMin", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMin), NULL },
		{ "TMogMax", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMax), NULL },
		{ "Transform", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Transform), NULL },
		{ "InvTrans", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, InvTrans), NULL },
		{ "PermStoreItem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, PermStoreItem), NULL },
		{ "NightmareUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, NightmareUpgrade), NULL },
		{ "HellUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, HellUpgrade), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTITEMSTXT ptWeapons;
	PTITEMSTXT ptArmor;
	PTITEMSTXT ptMisc;
	PTITEMSTXT ptStats;
	int nOld;
	int i;

	ptWeapons = (PTITEMSTXT)D2CompLoadTable(hArchive, "weapons", tDesc, &sgtItemStats.nWeapons, sizeof(ITEMSTXT));
	ptArmor = (PTITEMSTXT)D2CompLoadTable(hArchive, "armor", tDesc, &sgtItemStats.nArmor, sizeof(ITEMSTXT));
	ptMisc = (PTITEMSTXT)D2CompLoadTable(hArchive, "misc", tDesc, &sgtItemStats.nMisc, sizeof(ITEMSTXT));
	sgtItemStats.nSize = sgtItemStats.nWeapons + sgtItemStats.nArmor + sgtItemStats.nMisc;
#line 2756
	sgtItemStats.ptItemStats = (PTITEMSTXT)D2ALLOCPOOL(NULL, sgtItemStats.nSize * sizeof(ITEMSTXT));
	ptStats = sgtItemStats.ptItemStats;
	sgtItemStats.ptWeaponsStart = ptStats;
	memcpy(ptStats, ptWeapons, sgtItemStats.nWeapons * sizeof(ITEMSTXT));
	ptStats += sgtItemStats.nWeapons;
	sgtItemStats.ptArmorStart = ptStats;
	memcpy(ptStats, ptArmor, sgtItemStats.nArmor * sizeof(ITEMSTXT));
	ptStats += sgtItemStats.nArmor;
	sgtItemStats.ptMiscStart = ptStats;
	memcpy(ptStats, ptMisc, sgtItemStats.nMisc * sizeof(ITEMSTXT));
#line 2779
	sgtItemStats.pwIndexOldToCurrent = (WORD *)D2ALLOCPOOL(NULL, sgtItemStats.nSize * sizeof(WORD));
	memset(sgtItemStats.pwIndexOldToCurrent, 0, sgtItemStats.nSize * sizeof(WORD));
	nOld = 0;
	for (i = 0, ptStats = sgtItemStats.ptItemStats; i < sgtItemStats.nSize; ptStats++, i++)
	{
		if (ptStats->version == 0)
			sgtItemStats.pwIndexOldToCurrent[nOld++] = (WORD)i;
	}
	for (i = 0; i < sgtItemStats.nSize; i++)
		D2CompSetItemName(i);
	sgptItemsIndex = ExcelIndexCreate();
	for (i = 0; i < sgtItemStats.nSize; i++)
		ExcelIndexAddCode(sgptItemsIndex, sgtItemStats.ptItemStats[i].code);
}

void __fastcall D2CompLoadItemTypeCodes(HD2ARCHIVE hArchive)
{
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(ITEMTYPESTXT, code), &sgptItemTypesIndex },
		{ "equiv1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv1), &sgptItemTypesIndex },
		{ "equiv2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv2), &sgptItemTypesIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgptItemTypesIndex = ExcelIndexCreate();
	sgtItemTypes.ptItemTypeStats = (PTITEMTYPESTXT)D2CompLoadTable(hArchive, "itemtypes", tDesc, &sgtItemTypes.nSize, sizeof(ITEMTYPESTXT));
}

static inline ITEMTYPESTATSTBLDESC *D2CompGetItemTypeDesc(void)
{
	return &sgtItemTypes;
}

BOOL __stdcall D2CompTypeIsA(int eType, int nType)
{
	ITEMTYPESTATSTBLDESC *ptItemTypesTbl;
	PTITEMTYPESTXT ptItemTypes;
	int anTypeStack[16];
	int nStackIndex;

	if (!nType)
		return TRUE;
	if (!eType)
		return FALSE;
	nStackIndex = 0;
	anTypeStack[0] = eType;
	ptItemTypesTbl = D2CompGetItemTypeDesc();
	ptItemTypes = ptItemTypesTbl->ptItemTypeStats;
	for (;;)
	{
		if (nType == eType)
			return TRUE;
#line 3058
		D2ASSERT(eType <= ptItemTypesTbl->nSize);
		if (ptItemTypes[eType].equiv1)
		{
			anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv1;
			if (ptItemTypes[eType].equiv2)
				anTypeStack[nStackIndex++] = ptItemTypes[eType].equiv2;
		}
#line 3066
		D2ASSERT(nStackIndex < 14);
		if (nStackIndex == 0)
			return FALSE;
		eType = anTypeStack[--nStackIndex];
	}
}

int __stdcall D2CompSetMarkerCels(HCELFILE hSquelchCelFile, HCELFILE hSelectedCelFile)
{
	sghSquelchCelFile = hSquelchCelFile;
	sgnSquelchFrames = (int)D2CMPCelFileGetNumFrames(hSquelchCelFile);
	sghSelectedCelFile = hSelectedCelFile;
	return sgnSelectedFrames = (int)D2CMPCelFileGetNumFrames(hSelectedCelFile);
}

D2COMPOSITEUNIT * __stdcall D2CompCreate(DWORD eClass, DWORD eMode, BYTE *pbCodes, const BYTE *pbColors)
{
	D2COMPOSITEUNIT *ptNewUnit;
	DWORD i;

#line 3345
	ptNewUnit = (D2COMPOSITEUNIT *)D2ALLOC2(sizeof(D2COMPOSITEUNIT));
	D2ASSERT(ptNewUnit);
	memset(ptNewUnit, 0, sizeof(D2COMPOSITEUNIT));
	D2CompAllocGfxInfo(ptNewUnit);
	D2CompLoadCodes();
	ptNewUnit->dwClassId = eClass;
	if (eClass >= 7)
		ptNewUnit->dwWeaponClass = 1;
	else
	{
		ptNewUnit->dwWeaponClass = D2CompGetWeaponClass(pbCodes, eClass);
		if (!ptNewUnit->dwWeaponClass)
			return NULL;
	}
	ptNewUnit->dwMode = eMode;
	ptNewUnit->dwFlags |= gdwBitMasks[0];
	ptNewUnit->dwFlags |= gdwBitMasks[1];
	ptNewUnit->dwFlags |= gdwBitMasks[2];
	for (i = 0; i < NUM_COMPONENTS; pbCodes++, i++)
	{
		ptNewUnit->field_78[i] = 1;
		if (*pbCodes > 0 && *pbCodes < sgnNewCodes && *pbCodes != 255)
		{
			D2CompFixCode(i, pbCodes);
			ptNewUnit->adwGearTokens[i] = sgatNewCodes[*pbCodes].field_00;
			ptNewUnit->field_78[i] = sgatNewCodes[*pbCodes].field_08;
		}
		else
			ptNewUnit->adwGearTokens[i] = 0;
	}
	for (i = 0; i < NUM_COMPONENTS; i++)
	{
		ptNewUnit->abColors[i] = *pbColors++;
		if (ptNewUnit->abColors[i] != 255)
			ptNewUnit->abColors[i]--;
	}
	if (D2CompLoadCof(ptNewUnit) && !D2CompSetMode(ptNewUnit, eMode))
		return NULL;
	ptNewUnit->ptPrev = NULL;
	ptNewUnit->ptNext = sgptUnits;
	if (sgptUnits)
		sgptUnits->ptPrev = ptNewUnit;
	sgptUnits = ptNewUnit;
	return ptNewUnit;
}

static BOOL __fastcall D2CompLoadCof(D2COMPOSITEUNIT *ptCompositeUnit)
{
	TGFXINFO *ptGfxInfo;
	BYTE *lpbCurrCofData;
	DWORD dwArg4;
	DWORD dwArg5;

#line 2034
	D2ASSERT(ptCompositeUnit);
	if (ptCompositeUnit->dwClassId >= sgdwClassTokens || ptCompositeUnit->dwMode >= sgdwModeTokens || ptCompositeUnit->dwWeaponClass >= sgdwWClassTokens)
	{
		ptCompositeUnit->dwClassId = 7;
		ptCompositeUnit->dwMode = 5;
		ptCompositeUnit->dwWeaponClass = 1;
	}
	ptGfxInfo = ptCompositeUnit->ptGfxInfo;
#line 2047
	D2ASSERT(ptGfxInfo);
	dwArg5 = 0;
	dwArg4 = 0;
	lpbCurrCofData = D2CompGetCofData(ptGfxInfo, ptCompositeUnit->dwClassId, ptCompositeUnit->dwMode, &dwArg4, &dwArg5, sgadwWClassTokens[ptCompositeUnit->dwWeaponClass]);
	if (!lpbCurrCofData)
	{
		ptCompositeUnit->dwClassId = 7;
		ptCompositeUnit->dwMode = 5;
		ptCompositeUnit->dwWeaponClass = 1;
		dwArg5 = 0;
		dwArg4 = 0;
		lpbCurrCofData = D2CompGetCofData(ptGfxInfo, 7, 5, &dwArg4, &dwArg5, sgadwWClassTokens[1]);
#line 2062
		D2ASSERT(lpbCurrCofData);
	}
	return TRUE;
}

static inline DWORD D2CompFindWClass(DWORD dwCode)
{
	DWORD i;

	for (i = 0; i < sgdwWClassCodes; i++)
	{
		if (dwCode == sgatWClassCodes[i].dwCode)
			return sgatWClassCodes[i].dwIndex;
	}
	return 0;
}

static void __cdecl D2CompLoadCodes(void)
{
	PTITEMSTXT ptItem;
	DWORD dwCode;
	BOOL fAdd;
	int nNext;
	int nCode;
	int i;

	if (sgfCodesLoaded)
		return;
	sgfCodesLoaded = TRUE;
	D2CompLoadItemTypeCodes(D2WinArchiveGetArchive());
	memset(sgatNewCodes, 0, sizeof(sgatNewCodes));
	EXCELFIELD tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(ITEMTYPESTXT, code), &sgptItemTypesIndex },
		{ "equiv1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv1), &sgptItemTypesIndex },
		{ "equiv2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv2), &sgptItemTypesIndex },
		{ "order", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, order), NULL },
		{ "repair", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, repair), NULL },
		{ "identify", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, identify), NULL },
		{ "mods", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, mods), NULL },
		{ "body", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, body), NULL },
		{ "shoots", EXCEL_TYPE_CODETODWORD, 0, offsetof(ITEMTYPESTXT, shoots), &sgptItemTypesIndex },
		{ "quiver", EXCEL_TYPE_CODETODWORD, 0, offsetof(ITEMTYPESTXT, quiver), &sgptItemTypesIndex },
		{ "throwable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, throwable), NULL },
		{ "reload", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reload), NULL },
		{ "reequip", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reequip), NULL },
		{ "autostack", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, autostack), NULL },
		{ "magic", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, magic), NULL },
		{ "normal", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, normal), NULL },
		{ "charm", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, charm), NULL },
		{ "gem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, gem), NULL },
		{ "beltable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, beltable), NULL },
		{ "costformula", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, costformula), NULL },
		{ "varinvgfx", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, bVarInvGfx), NULL },
		{ "invgfx1", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[0]), NULL },
		{ "invgfx2", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[1]), NULL },
		{ "invgfx3", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[2]), NULL },
		{ "invgfx4", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[3]), NULL },
		{ "invgfx5", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[4]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgptItemTypesIndex = ExcelIndexCreate();
	sgtItemTypes.ptItemTypeStats = (PTITEMTYPESTXT)D2CompLoadTable(D2WinArchiveGetArchive(), "itemtypes", tDesc, &sgtItemTypes.nSize, sizeof(ITEMTYPESTXT));
	EXCELFIELD tHitClassDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(HITCLASSTXT, code), &sgptHitClassIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgptHitClassIndex = ExcelIndexCreate();
	sgptHitClass = (PTHITCLASSTXT)D2CompLoadTable(D2WinArchiveGetArchive(), "hitclass", tHitClassDesc, NULL, sizeof(HITCLASSTXT));
	D2CompLoadItems(D2WinArchiveGetArchive());
	sgatNewCodes[1].field_00 = 544500076;
	sgatNewCodes[1].field_04 = sgadwCompWClass[0];
	sgatNewCodes[1].field_08 = 3;
	sgatNewCodes[2].field_00 = 543450477;
	sgatNewCodes[2].field_04 = sgadwCompWClass[0];
	sgatNewCodes[2].field_08 = 3;
	sgatNewCodes[3].field_00 = 544831080;
	sgatNewCodes[3].field_04 = sgadwCompWClass[0];
	sgatNewCodes[3].field_08 = 3;
	nNext = 4;
	for (i = 0; i < sgtItemStats.nSize; i++)
	{
		ptItem = &sgtItemStats.ptItemStats[i];
		dwCode = ptItem->alternategfx ? ptItem->alternategfx : ptItem->code;
		fAdd = TRUE;
		if (!D2CompTypeIsA(ptItem->type, 45) && !D2CompTypeIsA(ptItem->type, 3) && !D2CompTypeIsA(ptItem->type, 51) && !D2CompTypeIsA(ptItem->type, 37) || D2CompTypeIsA(ptItem->type, 75))
			fAdd = FALSE;
		for (nCode = 0; nCode < nNext; nCode++)
		{
			if (sgatNewCodes[nCode].field_00 == dwCode)
			{
				fAdd = FALSE;
				break;
			}
		}
		if (fAdd == TRUE)
		{
			for (nCode = nNext; ; nCode++)
			{
				if (D2CompTypeIsA(sgatCodes[nCode].field_08, 45) && D2CompTypeIsA(ptItem->type, 45))
					continue;
				if (D2CompTypeIsA(sgatCodes[nCode].field_08, 50) && D2CompTypeIsA(ptItem->type, 50))
					continue;
				if (!sgatNewCodes[nCode].field_00)
					break;
			}
			if (nCode >= 255)
				nCode = nNext;
			sgatNewCodes[nCode].field_00 = dwCode;
			sgatNewCodes[nCode].field_08 = ptItem->type;
			sgatNewCodes[nCode].field_04 = sgadwCompWClass[D2CompFindWClass(ptItem->wclass)];
			if (nNext == nCode)
				nNext++;
		}
	}
	sgnNewCodes = 255;
}

static DWORD __fastcall D2CompGetWeaponClass(const BYTE *pbCodes, DWORD eClass)
{
	DWORD dwRight;
	DWORD dwLeft;
	int eType;

	dwRight = 0;
	if (pbCodes[5] != 255)
	{
		dwRight = sgatNewCodes[pbCodes[5]].field_04;
		eType = sgatNewCodes[pbCodes[5]].field_08;
		if ((dwRight == 13 || dwRight == 14) && eClass != 6 || D2CompTypeIsA(eType, 50))
			dwRight = sgatCodes[pbCodes[5]].field_04;
	}
	dwLeft = 0;
	if (pbCodes[6] != 255)
	{
		dwLeft = sgatNewCodes[pbCodes[6]].field_04;
		eType = sgatNewCodes[pbCodes[6]].field_08;
		if ((dwLeft == 13 || dwLeft == 14) && eClass != 6 || D2CompTypeIsA(eType, 50))
			dwLeft = sgatCodes[pbCodes[6]].field_04;
	}
	if ((dwRight == 13 || dwRight == 14) && eClass != 6)
		dwRight = 0;
	if ((dwLeft == 13 || dwLeft == 14) && eClass != 6)
		dwLeft = 0;
	if (!dwRight && !dwLeft)
		return 1;
	if (dwRight == dwLeft && (dwRight == 6 || dwRight == 7))
		return dwRight;
	if (dwRight == 8)
		return dwRight;
	if (!dwRight)
		return dwLeft;
	if (!dwLeft)
		return dwRight;
	if (dwRight == 4 && dwLeft == 4)
		return 11;
	if (dwRight == 4 && dwLeft == 2 || dwRight == 5 && dwLeft == 2 || dwLeft == 4 && dwRight == 2 || dwLeft == 5 && dwRight == 2)
		return 11;
	if (dwRight == 2 && dwLeft == 2)
		return 10;
	if (dwRight == 5 && dwLeft == 4 || dwRight == 4 && dwLeft == 5 || dwRight == 5 && dwLeft == 5)
		return 11;
	if (dwRight == 13 && dwLeft == 13 || dwRight == 14 && dwLeft == 14)
		return 13;
	if (dwRight == 1 && dwLeft == 1)
		return 1;
	return 0;
}

BOOL __fastcall D2CompFindCode(BYTE *pbCode)
{
	int i;

	for (i = 0; i < sgnNewCodes; i++)
	{
		if (sgatNewCodes[i].field_00 == sgatCodes[*pbCode].field_00)
		{
			*pbCode = (BYTE)i;
			break;
		}
	}
	return i < sgnNewCodes;
}

static void __fastcall D2CompFixCode(int nComponent, BYTE *pbCode)
{
	if ((nComponent == 1 || nComponent == 2 || nComponent == 3 || nComponent == 4) && *pbCode > 3)
	{
		if (D2CompTypeIsA(sgatCodes[*pbCode].field_08, 3))
		{
			if (!D2CompFindCode(pbCode))
				*pbCode = (BYTE)(*pbCode % 3 + 1);
		}
		if (D2CompTypeIsA(sgatCodes[*pbCode].field_08, 16))
		{
			if (!D2CompFindCode(pbCode))
				*pbCode = (BYTE)(*pbCode % 3 + 1);
		}
		if (D2CompTypeIsA(sgatCodes[*pbCode].field_08, 15))
		{
			if (!D2CompFindCode(pbCode))
				*pbCode = (BYTE)(*pbCode % 3 + 1);
		}
		if (!D2CompTypeIsA(sgatCodes[*pbCode].field_08, 51) || !D2CompFindCode(pbCode))
			*pbCode = (BYTE)(*pbCode % 3 + 1);
	}
	if (nComponent == 0)
	{
		if (!D2CompTypeIsA(sgatNewCodes[*pbCode].field_08, 37))
		{
			if (!D2CompTypeIsA(sgatCodes[*pbCode].field_08, 37) || !D2CompFindCode(pbCode))
				*pbCode = 1;
		}
	}
}

void __stdcall D2CompReset(D2COMPOSITEUNIT *ptUnit, DWORD eClass, DWORD eMode, BYTE *pbCodes, const BYTE *pbColors)
{
	DWORD i;

#line 3454
	D2ASSERT(ptUnit);
	D2CompAllocGfxInfo(ptUnit);
	ptUnit->dwClassId = eClass;
	if (eClass >= 7)
		ptUnit->dwWeaponClass = 1;
	else
	{
		ptUnit->dwWeaponClass = D2CompGetWeaponClass(pbCodes, eClass);
		if (!ptUnit->dwWeaponClass)
			return;
	}
	ptUnit->dwMode = eMode;
	ptUnit->dwFlags |= gdwBitMasks[0];
	ptUnit->dwFlags |= gdwBitMasks[1];
	ptUnit->dwFlags |= gdwBitMasks[2];
	for (i = 0; i < NUM_COMPONENTS; pbCodes++, i++)
	{
		ptUnit->field_78[i] = 1;
		if (*pbCodes > 0 && *pbCodes < 255)
		{
			D2CompFixCode(i, pbCodes);
			ptUnit->adwGearTokens[i] = sgatNewCodes[*pbCodes].field_00;
			ptUnit->field_78[i] = sgatNewCodes[*pbCodes].field_08;
		}
		else
			ptUnit->adwGearTokens[i] = 0;
	}
	for (i = 0; i < NUM_COMPONENTS; i++)
	{
		ptUnit->abColors[i] = *pbColors++;
		if (ptUnit->abColors[i] != 255)
			ptUnit->abColors[i]--;
	}
	if (D2CompLoadCof(ptUnit))
		D2CompSetMode(ptUnit, eMode);
}

void __cdecl D2CompFreeAll(void)
{
	D2COMPOSITEUNIT *ptUnit;
	D2COMPOSITEUNIT *ptNext;

	for (ptUnit = sgptUnits; ptUnit; ptUnit = ptNext)
	{
		ptNext = ptUnit->ptNext;
		D2CompFree(ptUnit, FALSE);
#line 3545
		D2FREE2(ptUnit);
	}
	sgptUnits = NULL;
}

D2COMPOSITEUNIT * __fastcall D2CompGetFirst(void)
{
	return sgptUnits;
}

D2COMPOSITEUNIT * __stdcall D2CompGetNext(D2COMPOSITEUNIT *ptUnit)
{
#line 3565
	D2ASSERT(ptUnit);
	return ptUnit->ptNext;
}

void __stdcall D2CompSetDirection(D2COMPOSITEUNIT *ptUnit, BYTE bDirection)
{
	int nMax;
	int nDirection;

#line 3576
	D2ASSERT(ptUnit);
	nMax = ptUnit->bNumDirections;
	nDirection = bDirection;
	nDirection = nDirection <= 0 ? 0 : nDirection;
	ptUnit->bDirection = (BYTE)(nDirection >= nMax ? nMax : nDirection);
}

BYTE __stdcall D2CompGetDirections(D2COMPOSITEUNIT *ptUnit)
{
#line 3586
	D2ASSERT(ptUnit);
	return ptUnit->bNumDirections;
}

int __stdcall D2CompGetFrames(D2COMPOSITEUNIT *ptUnit)
{
#line 3596
	D2ASSERT(ptUnit);
	return ptUnit->nFrames;
}

void __stdcall D2CompSetFrame(D2COMPOSITEUNIT *ptUnit, int nFrame)
{
	int nMax;

#line 3607
	D2ASSERT(ptUnit);
	nMax = ptUnit->nFrames << 8;
	nFrame = nFrame > 0 ? nFrame : 0;
	if (nFrame < nMax)
		nMax = nFrame;
	ptUnit->nAnimPos = nMax;
}

void __stdcall D2CompSetX(D2COMPOSITEUNIT *ptUnit, int nX)
{
#line 3618
	D2ASSERT(ptUnit);
	ptUnit->nX = nX;
}

void __stdcall D2CompSetY(D2COMPOSITEUNIT *ptUnit, int nY)
{
#line 3629
	D2ASSERT(ptUnit);
	ptUnit->nY = nY;
}

DWORD __stdcall D2CompGetFlags(D2COMPOSITEUNIT *hCompositeUnit)
{
#line 3638
	D2ASSERT(hCompositeUnit);
	return hCompositeUnit->dwFlags;
}

void __stdcall D2CompSetFlags(D2COMPOSITEUNIT *hCompositeUnit, DWORD dwFlags)
{
#line 3651
	D2ASSERT(hCompositeUnit);
	hCompositeUnit->dwFlags = dwFlags;
}

void __stdcall D2CompSetEmblem(D2COMPOSITEUNIT *hCompositeUnit, BYTE bIcon, BYTE bColorA, BYTE bColorB)
{
	char szPath[512];

#line 3665
	D2ASSERT(hCompositeUnit);
	if (bIcon < 1 || bIcon > 32)
		return;
	wsprintfA(szPath, "%s\\ui\\emblems\\icon%02dc", "DATA\\GLOBAL", bIcon - 1);
	hCompositeUnit->hEmblemCelFile = D2WinArchiveLoadCel(szPath, 0);
	if (bColorA >= 1 && bColorA <= 10)
		hCompositeUnit->bEmblemColorA = sgabEmblemColorsA[bColorA - 1];
	else
		hCompositeUnit->bEmblemColorA = 0;
	if (bColorB >= 1 && bColorB <= 10)
		hCompositeUnit->bEmblemColorB = sgabEmblemColorsB[bColorB - 1];
	else
		hCompositeUnit->bEmblemColorB = 0;
}

void __fastcall D2CompLoadPalettes(void)
{
	D2CompLoadPalette("grey", 1);
	D2CompLoadPalette("grey2", 2);
	D2CompLoadPalette("gold", 3);
	D2CompLoadPalette("brown", 4);
	D2CompLoadPalette("greybrown", 5);
	D2CompLoadPalette("invgrey", 6);
	D2CompLoadPalette("invgrey2", 7);
	D2CompLoadPalette("invgreybrown", 8);
}

static void __fastcall D2CompLoadPalette(const char *pszName, int nPalette)
{
	char szPath[256];
	HANDLE hFile;

	strcpy(szPath, "Data\\Global\\Items\\Palette\\");
	strcat(szPath, pszName);
	strcat(szPath, ".dat");
	if (ArchiveOpenFile(NULL, szPath, &hFile, TRUE) == FALSE)
	{
#line 3705
		D2WARN(0);
		memset(sgatPalettes[nPalette].aabShifts, 0, sizeof(sgatPalettes[nPalette].aabShifts));
	}
	else
	{
		ArchiveReadFile(NULL, hFile, sgatPalettes[nPalette].aabShifts, sizeof(sgatPalettes[nPalette].aabShifts));
		ArchiveCloseFile(NULL, hFile);
	}
}

void __fastcall D2CompSetEmblemColors(void)
{
	int i;

	for (i = 0; i < 10; i++)
		sgabEmblemColorsA[i] = (BYTE)D2WinPaletteGetColor(sgatEmblemColorsA[i].field_00, sgatEmblemColorsA[i].field_01, sgatEmblemColorsA[i].field_02);
	for (i = 0; i < 10; i++)
		sgabEmblemColorsB[i] = (BYTE)D2WinPaletteGetColor(sgatEmblemColorsB[i].field_00, sgatEmblemColorsB[i].field_01, sgatEmblemColorsB[i].field_02);
}

const char * __stdcall D2CompGetTitleOf(int eClass, int nNumber, BOOL fHigher, BOOL fExpansion)
{
	int nRank;

	if (fExpansion)
	{
		if (nNumber < 5)
			nRank = 0;
		else if (nNumber < 10)
			nRank = 1;
		else
			nRank = (nNumber >= 15) + 2;
	}
	else
	{
		if (nNumber < 4)
			nRank = 0;
		else if (nNumber < 8)
			nRank = 1;
		else
			nRank = (nNumber >= 12) + 2;
	}
	if (fHigher && nRank)
		nRank += 3;
	return D2CompGetTitle(eClass, nRank, fExpansion);
}

static inline BOOL D2CompIsManClass(int eClass)
{
	switch (eClass)
	{
	case 0:
	case 1:
	case 6:
	case 9:
		return FALSE;
	}
	return TRUE;
}

const char * __stdcall D2CompGetTitle(int eClass, int nRank, BOOL fExpansion)
{
	if (fExpansion)
	{
		if (D2CompIsManClass(eClass))
		{
			switch (nRank)
			{
			case 1:
				return "Slayer ";
			case 2:
				return "Champion ";
			case 3:
				return "Patriarch ";
			case 4:
				return "Destroyer ";
			case 5:
				return "Conqueror ";
			case 6:
				return "Guardian ";
			}
			return "";
		}
		else
		{
			switch (nRank)
			{
			case 1:
				return "Slayer ";
			case 2:
				return "Champion ";
			case 3:
				return "Matriarch ";
			case 4:
				return "Destroyer ";
			case 5:
				return "Conqueror ";
			case 6:
				return "Guardian ";
			}
			return "";
		}
	}
	else
	{
		if (D2CompIsManClass(eClass))
		{
			switch (nRank)
			{
			case 1:
				return "Sir ";
			case 2:
				return "Lord ";
			case 3:
				return "Baron ";
			case 4:
				return "Count ";
			case 5:
				return "Duke ";
			case 6:
				return "King ";
			}
			return "";
		}
		else
		{
			switch (nRank)
			{
			case 1:
				return "Dame ";
			case 2:
				return "Lady ";
			case 3:
				return "Baroness ";
			case 4:
				return "Countess ";
			case 5:
				return "Duchess ";
			case 6:
				return "Queen ";
			}
			return "";
		}
	}
}
