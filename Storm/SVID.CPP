#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SVID.CPP"
#include "Storm.h"
#include "StormTpl.h"

#define SMEM_ZERO			8

#define VID_INTERLACE		1
#define VID_BLEND			2
#define VID_ALTERNATE		4
#define VID_MODE_LOW		8
#define VID_CENTER			256
#define VID_DOUBLE_WIDE		512
#define VID_MODE_HIGH		2048
#define VID_HANDLE			65536
#define VID_PRELOAD			131072
#define VID_LOOP			262144
#define VID_CENTER_TALL		524288
#define VID_KEEP_PALETTE	1048576
#define VID_CLEAR			2097152
#define VID_SMACK_400		4194304
#define VID_PALETTE_HALVES	8388608
#define VID_SMACK_ALLTRACKS	16777216
#define VID_SMACK_20		33554432
#define VID_SMACK_40		67108864
#define VID_SCREEN			268435456
#define VID_BUFFER			536870912

#define VID_SMACKOPEN		4096
#define VID_SMACKPRELOAD	512
#define VID_SMACKTRACKS		1040384

struct SMACK
{
	DWORD		unobserved_000;
	DWORD		dwWidth;
	DWORD		dwHeight;
	DWORD		dwNumFrames;
	BYTE		unobserved_010[104 - 16];
	DWORD		dwNewPalette;
	BYTE		abPalette[768];
	BYTE		unobserved_36C[884 - 876];
	DWORD		dwFrameNum;
	BYTE		unobserved_378[896 - 888];
	DWORD		dwRectLeft;
	DWORD		dwRectTop;
	DWORD		dwRectWidth;
	DWORD		dwRectHeight;
};

struct SMACKBUF
{
	BYTE		unobserved_000[16];
	int			nPitch;
	int			nRows;
	BYTE		unobserved_018[1096 - 24];
	BYTE		*pbBits;
};

typedef DWORD (__stdcall *PFNSMACKBUFFERCLOSE)(SMACKBUF *ptBuffer);
typedef DWORD (__stdcall *PFNSMACKBUFFERNEWPALETTE)(SMACKBUF *ptBuffer, BYTE *pbPalette, DWORD dwFlags);
typedef SMACKBUF *(__stdcall *PFNSMACKBUFFEROPEN)(HWND hWnd, DWORD dwMode, DWORD dwWidth, DWORD dwHeight, DWORD dwZoomWidth, DWORD dwZoomHeight);
typedef DWORD (__stdcall *PFNSMACKCLOSE)(SMACK *ptSmack);
typedef DWORD (__stdcall *PFNSMACKDOFRAME)(SMACK *ptSmack);
typedef DWORD (__stdcall *PFNSMACKGOTO)(SMACK *ptSmack, DWORD dwFrame);
typedef DWORD (__stdcall *PFNSMACKNEXTFRAME)(SMACK *ptSmack);
typedef SMACK *(__stdcall *PFNSMACKOPEN)(HANDLE hFile, DWORD dwFlags, DWORD dwExtra);
typedef DWORD (__stdcall *PFNSMACKSOUNDUSEDIRECTSOUND)(void *pDirectSound);
typedef DWORD (__stdcall *PFNSMACKTOBUFFER)(SMACK *ptSmack, DWORD dwLeft, DWORD dwTop, DWORD dwPitch, DWORD dwHeight, BYTE *pbBuffer, DWORD dwFlags);
typedef DWORD (__stdcall *PFNSMACKTOBUFFERRECT)(SMACK *ptSmack, DWORD dwDepth);
typedef DWORD (__stdcall *PFNSMACKVOLUMEPAN)(SMACK *ptSmack, DWORD dwTrack, DWORD dwVolume, DWORD dwPan);
typedef DWORD (__stdcall *PFNSMACKWAIT)(SMACK *ptSmack);

struct VIDSMACKFNS
{
	PFNSMACKBUFFERCLOSE			pfnSmackBufferClose;
	PFNSMACKBUFFERNEWPALETTE	pfnSmackBufferNewPalette;
	PFNSMACKBUFFEROPEN			pfnSmackBufferOpen;
	PFNSMACKCLOSE				pfnSmackClose;
	PFNSMACKDOFRAME				pfnSmackDoFrame;
	PFNSMACKGOTO				pfnSmackGoto;
	PFNSMACKNEXTFRAME			pfnSmackNextFrame;
	PFNSMACKOPEN				pfnSmackOpen;
	PFNSMACKSOUNDUSEDIRECTSOUND	pfnSmackSoundUseDirectSound;
	PFNSMACKTOBUFFER			pfnSmackToBuffer;
	PFNSMACKTOBUFFERRECT		pfnSmackToBufferRect;
	PFNSMACKVOLUMEPAN			pfnSmackVolumePan;
	PFNSMACKWAIT				pfnSmackWait;
};

struct VIDCODES
{
	HANDLE		hBlendCode;
	HANDLE		hWideCode;
	HANDLE		hCopyCode;
};

struct VIDSMACK
{
	SMACKBUF	*ptBuffer;
	SMACK		*ptSmack;
	DWORD		dwTopRows;
};

struct VIDREGION
{
	HANDLE		hRgn;

	VIDREGION() { SRgnCreate(&hRgn, 0); }
	~VIDREGION() { SRgnDelete(hRgn); }
};

struct VIDEOREC : TSLinkedNode<VIDEOREC>
{
	HANDLE			hFile;
	SCODEPARAM	tCodeParam;
	BYTE			*pbBlendTable;
	DWORD			dwFirstPalEntry;
	DWORD			dwNumPalEntries;
	VIDSMACK		*ptVidSmack;
	BYTE			*pbBuffer;
	RECT			tFrameRect;
	RECT			*ptFrameRect;
	SIZE			tBufferSize;
	BYTE			*pbSurface;
	DWORD			dwFlags;
	BOOL			fDoubleHeight;
	BOOL			fWideBuffer;
	int				nRegionIndex;
	VIDREGION		ahRegions[2];
	DWORD			dwMaxRects;
	DWORD			dwNumRects;
	RECT			*ptRects;
};

struct VIDPALETTE
{
	DWORD		dwSize;
	DWORD		dwFirstEntry;
	DWORD		dwNumEntries;
};

static VIDCODES *sgptVidBlitCodes;
static VIDSMACKFNS *sgptVidSmackFns;
static HMODULE sghVidSmackLib = NULL;

struct VIDCUBENODE
{
	VIDCUBENODE	*ptNext;
	BYTE		bEntry;
};

BOOL __fastcall SVidIsValid(VIDEOREC *ptVideo);
BOOL __fastcall SVidBuildBlendTable(VIDEOREC *ptVideo, PALETTEENTRY *ptEntries, DWORD dwFirst, DWORD dwLast);
void __fastcall SVidGammaPalette(PALETTEENTRY *ptEntries, double dGamma);
void __fastcall SVidFixPaletteEnds(PALETTEENTRY *ptEntries);
BOOL __fastcall SVidDecodeFrame(VIDEOREC *ptVideo);
BOOL __fastcall SVidGetDest(VIDEOREC *ptVideo, BYTE **ppbDest, SIZE *ptSize);
void __fastcall SVidDrawRects(VIDEOREC *ptVideo);
void __fastcall SVidReleaseDest(VIDEOREC *ptVideo);
BOOL __stdcall SVidPlayEnd(VIDEOREC *ptVideo);
BOOL __stdcall SVidPlayContinueSingle(VIDEOREC *ptVideo, BOOL fForce, BOOL *pfEnd);

static inline VIDEOREC *SVidListNext(VIDEOREC *ptVideo)
{
	return ptVideo->m_link.Next();
}

static inline BOOL SVidLoadSmack(void)
{
	BOOL fOk;

	if (!sghVidSmackLib)
	{
		sghVidSmackLib = LoadLibraryA("smackw32.dll");
		if (!sghVidSmackLib)
			return FALSE;
	}
	if (!sgptVidSmackFns)
	{
#line 110
		sgptVidSmackFns = (VIDSMACKFNS *)SMemAlloc(sizeof(VIDSMACKFNS), D2_THIS_FILE, __LINE__, 0);
	}
	fOk = TRUE;
	sgptVidSmackFns->pfnSmackBufferClose = (PFNSMACKBUFFERCLOSE)GetProcAddress(sghVidSmackLib, "_SmackBufferClose@4");
	if (!sgptVidSmackFns->pfnSmackBufferClose)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackBufferNewPalette = (PFNSMACKBUFFERNEWPALETTE)GetProcAddress(sghVidSmackLib, "_SmackBufferNewPalette@12");
	if (!sgptVidSmackFns->pfnSmackBufferNewPalette)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackBufferOpen = (PFNSMACKBUFFEROPEN)GetProcAddress(sghVidSmackLib, "_SmackBufferOpen@24");
	if (!sgptVidSmackFns->pfnSmackBufferOpen)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackClose = (PFNSMACKCLOSE)GetProcAddress(sghVidSmackLib, "_SmackClose@4");
	if (!sgptVidSmackFns->pfnSmackClose)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackDoFrame = (PFNSMACKDOFRAME)GetProcAddress(sghVidSmackLib, "_SmackDoFrame@4");
	if (!sgptVidSmackFns->pfnSmackDoFrame)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackGoto = (PFNSMACKGOTO)GetProcAddress(sghVidSmackLib, "_SmackGoto@8");
	if (!sgptVidSmackFns->pfnSmackGoto)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackNextFrame = (PFNSMACKNEXTFRAME)GetProcAddress(sghVidSmackLib, "_SmackNextFrame@4");
	if (!sgptVidSmackFns->pfnSmackNextFrame)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackOpen = (PFNSMACKOPEN)GetProcAddress(sghVidSmackLib, "_SmackOpen@12");
	if (!sgptVidSmackFns->pfnSmackOpen)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackSoundUseDirectSound = (PFNSMACKSOUNDUSEDIRECTSOUND)GetProcAddress(sghVidSmackLib, "_SmackSoundUseDirectSound@4");
	if (!sgptVidSmackFns->pfnSmackSoundUseDirectSound)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackToBuffer = (PFNSMACKTOBUFFER)GetProcAddress(sghVidSmackLib, "_SmackToBuffer@28");
	if (!sgptVidSmackFns->pfnSmackToBuffer)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackToBufferRect = (PFNSMACKTOBUFFERRECT)GetProcAddress(sghVidSmackLib, "_SmackToBufferRect@8");
	if (!sgptVidSmackFns->pfnSmackToBufferRect)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackVolumePan = (PFNSMACKVOLUMEPAN)GetProcAddress(sghVidSmackLib, "_SmackVolumePan@16");
	if (!sgptVidSmackFns->pfnSmackVolumePan)
		fOk = FALSE;
	sgptVidSmackFns->pfnSmackWait = (PFNSMACKWAIT)GetProcAddress(sghVidSmackLib, "_SmackWait@4");
	if (!sgptVidSmackFns->pfnSmackWait)
		fOk = FALSE;
	return fOk;
}
static inline void SVidGetRects(VIDEOREC *ptVideo, HANDLE *phRgn)
{
	SRgnGetRects(*phRgn, &ptVideo->dwNumRects, NULL);
	if (ptVideo->dwNumRects > ptVideo->dwMaxRects)
	{
		if (ptVideo->ptRects)
		{
#line 269
			SMemFree(ptVideo->ptRects, D2_THIS_FILE, __LINE__, 0);
		}
		ptVideo->dwMaxRects = ptVideo->dwNumRects;
#line 271
		ptVideo->ptRects = (RECT *)SMemAlloc(ptVideo->dwNumRects * sizeof(RECT), D2_THIS_FILE, __LINE__, 0);
	}
	SRgnGetRects(*phRgn, &ptVideo->dwNumRects, ptVideo->ptRects);
}

static TSList<VIDEOREC, TSGetLink<VIDEOREC> > sgtVidList;

BOOL __cdecl SVidDestroy(void)
{
	VIDEOREC *ptVideo;

	while ((ptVideo = sgtVidList.Head()) != NULL)
	{
		SErrReportUnreleasedHandle("HSVIDEO");
		SVidPlayEnd(ptVideo);
	}
	if (sgptVidBlitCodes)
	{
		SCodeDelete(sgptVidBlitCodes->hBlendCode);
		SCodeDelete(sgptVidBlitCodes->hWideCode);
		SCodeDelete(sgptVidBlitCodes->hCopyCode);
#line 518
		SMemFree(sgptVidBlitCodes, D2_THIS_FILE, __LINE__, 0);
		sgptVidBlitCodes = NULL;
	}
	if (sgptVidSmackFns)
	{
#line 524
		SMemFree(sgptVidSmackFns, D2_THIS_FILE, __LINE__, 0);
		sgptVidSmackFns = NULL;
	}
	if (sghVidSmackLib)
	{
		FreeLibrary(sghVidSmackLib);
		sghVidSmackLib = NULL;
	}
	return TRUE;
}

BOOL __stdcall SVidGetSize(VIDEOREC *ptVideo, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	if (pdwWidth)
		*pdwWidth = 0;
	if (pdwHeight)
		*pdwHeight = 0;
	if (pdwBitDepth)
		*pdwBitDepth = 8;
	VALIDATEBEGIN;
	VALIDATE(ptVideo);
	VALIDATEEND;
	if (!SVidIsValid(ptVideo))
		return FALSE;
	if (pdwWidth)
		*pdwWidth = ptVideo->ptVidSmack->ptSmack->dwWidth;
	if (pdwHeight)
		*pdwHeight = ptVideo->ptVidSmack->ptSmack->dwHeight;
	if (!pdwWidth && !pdwHeight && !pdwBitDepth)
		return FALSE;
	return TRUE;
}

BOOL __fastcall SVidIsValid(VIDEOREC *ptVideo)
{
	VIDEOREC *ptScan;
	int nFirst;

	nFirst = StormMax((int)sgtVidList.m_terminator.m_next, 0);
	for (ptScan = (VIDEOREC *)nFirst; (INT_PTR)ptScan > 0; ptScan = sgtVidList.LinkNext(ptScan))
	{
		if (ptScan == ptVideo)
			return TRUE;
	}
	return FALSE;
}

BOOL __stdcall SVidInitialize(void *pDirectSound)
{
	if (!SVidLoadSmack())
		return FALSE;
	if (!sgptVidBlitCodes)
	{
#line 570
		sgptVidBlitCodes = (VIDCODES *)SMemAlloc(sizeof(VIDCODES), D2_THIS_FILE, __LINE__, 0);
		SCodeCompile("1 W2=S W1=W2 2 D=W", "1 W1=W2 W2=S W1=TW 2 D=W", NULL, 320, 0, &sgptVidBlitCodes->hBlendCode);
		SCodeCompile(NULL, "1 W1=S W2=SC D=TW", NULL, 320, 0, &sgptVidBlitCodes->hWideCode);
		SCodeCompile(NULL, "1 W1=S W2=W1 2 D=W", NULL, 320, 67108864, &sgptVidBlitCodes->hCopyCode);
	}
	if (!sgptVidBlitCodes->hBlendCode || !sgptVidBlitCodes->hWideCode || !sgptVidBlitCodes->hCopyCode)
		return FALSE;
	sgptVidSmackFns->pfnSmackSoundUseDirectSound(pDirectSound);
	return TRUE;
}

BOOL __stdcall SVidPlayBegin(const char *pszName, void *pvBuffer, RECT *prc, SIZE *ptSize, VIDPALETTE *ptPal, DWORD dwFlags, VIDEOREC **phVideo)
{
	int nHeight;
	int nWidth;
	PALETTEENTRY atEntries[256];
	VIDEOREC *ptVideo;
	DWORD dwSmackFlags;
	VIDSMACK *ptVidSmack;
	SMACKBUF *ptBuffer;
	HDC hDC;
	int i;

	if (phVideo)
		*phVideo = NULL;
	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(phVideo != NULL);
	VALIDATE(pvBuffer || !(dwFlags & VID_BUFFER));
	VALIDATE(ptSize || !pvBuffer);
	VALIDATE(!ptPal || ptPal->dwSize == sizeof(VIDPALETTE));
	VALIDATEEND;
	SDrawGetScreenSize(&nWidth, &nHeight, NULL);
	if (dwFlags & (VID_MODE_LOW | VID_MODE_HIGH))
	{
		DWORD dwMode;

		dwMode = 0;
		SRegLoadValue("Video Player", "Mode", 0, &dwMode);
		if (!(dwMode & 256))
			dwMode = 515;
		if (dwFlags & VID_MODE_HIGH)
			dwFlags ^= (dwMode ^ dwFlags) & 768;
		if (dwFlags & VID_MODE_LOW)
			dwFlags ^= (dwMode ^ dwFlags) & 7;
	}
	if (!sghVidSmackLib || !sgptVidSmackFns || !sgptVidBlitCodes)
	{
		if (!SVidInitialize(NULL))
			return FALSE;
	}
	ptVideo = sgtVidList.NewNode(LINK_BEFORE, 0, 0);
	dwFlags = (dwFlags & ~VID_SCREEN) | ((~dwFlags >> 1) & VID_SCREEN);
	ptVideo->hFile = INVALID_HANDLE_VALUE;
	if (dwFlags & VID_BUFFER)
		dwFlags &= ~VID_CENTER_TALL;
	if (dwFlags & VID_SCREEN)
		pvBuffer = NULL;
	ptVideo->pbBuffer = (BYTE *)pvBuffer;
	if (prc)
	{
		SMemCopy(&ptVideo->tFrameRect, prc, sizeof(RECT));
		ptVideo->ptFrameRect = &ptVideo->tFrameRect;
	}
	if (ptSize)
		SMemCopy(&ptVideo->tBufferSize, ptSize, sizeof(SIZE));
	if (ptPal)
	{
		ptVideo->dwFirstPalEntry = ptPal->dwFirstEntry;
		ptVideo->dwNumPalEntries = ptPal->dwNumEntries;
	}
	else
	{
		ptVideo->dwFirstPalEntry = 1;
		ptVideo->dwNumPalEntries = 254;
	}
#line 680
	ptVideo->ptVidSmack = (VIDSMACK *)SMemAlloc(sizeof(VIDSMACK), D2_THIS_FILE, __LINE__, SMEM_ZERO);
	while (1)
	{
		{
			HANDLE hFile;

			dwSmackFlags = VID_SMACKOPEN;
			hFile = INVALID_HANDLE_VALUE;
			if (dwFlags & VID_PRELOAD)
				dwSmackFlags = VID_SMACKOPEN | VID_SMACKPRELOAD;
			if (dwFlags & VID_SMACK_400)
				dwSmackFlags |= 1024;
			if (!(dwFlags & VID_SMACK_ALLTRACKS))
				dwSmackFlags |= VID_SMACKTRACKS;
			if (dwFlags & VID_SMACK_20)
				dwSmackFlags |= 32;
			if (dwFlags & VID_SMACK_40)
				dwSmackFlags |= 64;
			if (dwFlags & VID_HANDLE)
				hFile = (HANDLE)pszName;
			else
			{
				if (!SFileOpenFileEx(NULL, pszName, 5, &hFile))
					break;
				ptVideo->hFile = hFile;
			}
			if (!(ptVideo->ptVidSmack->ptSmack = sgptVidSmackFns->pfnSmackOpen(hFile, dwSmackFlags, (DWORD)-1)))
				break;
		}
		ptVidSmack = ptVideo->ptVidSmack;
		if ((int)(ptVidSmack->ptSmack->dwWidth * 2) > nWidth)
			dwFlags &= ~VID_DOUBLE_WIDE;
		ptVideo->fDoubleHeight = (dwFlags >> 9) & 1;
		if ((int)(ptVidSmack->ptSmack->dwHeight * 2) > nHeight)
			ptVideo->fDoubleHeight = FALSE;
		if (dwFlags & VID_CENTER_TALL)
			ptVidSmack->dwTopRows = (DWORD)(nHeight - ptVideo->ptVidSmack->ptSmack->dwHeight * (ptVideo->fDoubleHeight + 1)) >> 1;
		else
			ptVidSmack->dwTopRows = 0;
		if (dwFlags & VID_DOUBLE_WIDE)
		{
			ptVideo->fWideBuffer = ptVideo->fDoubleHeight && (dwFlags & VID_INTERLACE) && (dwFlags & VID_BLEND);
			ptVideo->ptVidSmack->ptBuffer = sgptVidSmackFns->pfnSmackBufferOpen(NULL, 4, ptVideo->ptVidSmack->ptSmack->dwWidth * (ptVideo->fWideBuffer + 1), ptVideo->ptVidSmack->ptSmack->dwHeight, ptVideo->ptVidSmack->ptSmack->dwWidth * (ptVideo->fWideBuffer + 1), ptVideo->ptVidSmack->ptSmack->dwHeight);
			ptVidSmack = ptVideo->ptVidSmack;
			ptBuffer = ptVidSmack->ptBuffer;
			if (!ptBuffer)
				break;
			sgptVidSmackFns->pfnSmackToBuffer(ptVidSmack->ptSmack, 0, 0, ptVidSmack->ptSmack->dwWidth * (ptVideo->fWideBuffer + 1), ptVidSmack->ptSmack->dwHeight, ptBuffer->pbBits, 0);
		}
		else
			ptVideo->fWideBuffer = FALSE;
		dwFlags = (dwFlags & ~VID_CENTER) | ((~dwFlags >> 1) & VID_CENTER);
		if (dwFlags & VID_CENTER)
			dwFlags &= ~7;
		ptVideo->dwFlags = dwFlags;
		if ((dwFlags & (VID_KEEP_PALETTE | VID_BLEND)) == (VID_KEEP_PALETTE | VID_BLEND) && SDrawGetFrameWindow(NULL))
		{
			hDC = GetDC(SDrawGetFrameWindow(NULL));
			GetSystemPaletteEntries(hDC, 0, 256, atEntries);
			ReleaseDC(SDrawGetFrameWindow(NULL), hDC);
			if (dwFlags & VID_PALETTE_HALVES)
			{
				SVidBuildBlendTable(ptVideo, atEntries, 0, 127);
				SVidBuildBlendTable(ptVideo, atEntries, 128, 255);
			}
			else
				SVidBuildBlendTable(ptVideo, atEntries, 0, 255);
		}
		ptVideo->tCodeParam.field_00 = sizeof(SCODEPARAM);
		*phVideo = ptVideo;
		if (dwFlags & VID_CLEAR)
			SDrawClearSurface(0);
		if (!ptPal && !(dwFlags & VID_KEEP_PALETTE))
		{
			PALETTEENTRY tBlack;
			PALETTEENTRY tWhite;

			tBlack.peRed = 0;
			tBlack.peGreen = 0;
			tBlack.peBlue = 0;
			tBlack.peFlags = 0;
			tWhite.peRed = 255;
			tWhite.peGreen = 255;
			tWhite.peBlue = 255;
			tWhite.peFlags = 0;
			SDrawUpdatePalette(0, 1, &tBlack, TRUE);
			SDrawUpdatePalette(255, 1, &tWhite, TRUE);
		}
		return TRUE;
	}
	SVidPlayEnd(ptVideo);
	return FALSE;
}

BOOL __fastcall SVidBuildBlendTable(VIDEOREC *ptVideo, PALETTEENTRY *ptEntries, DWORD dwFirst, DWORD dwLast)
{
	BYTE *apbSquares[3][256];
	DWORD i;
	VIDCUBENODE *aptCells[18][18][18];
	VIDCUBENODE atNodes[256];

	if (!ptVideo->pbBlendTable)
	{
#line 143
		ptVideo->pbBlendTable = (BYTE *)SMemAlloc(65536, D2_THIS_FILE, __LINE__, SMEM_ZERO);
		ptVideo->tCodeParam.pbTable = ptVideo->pbBlendTable;
	}
	static DWORD sadwSquareTable[511];
	static BOOL sfSquares = FALSE;
	if (!sfSquares)
	{
		sfSquares = TRUE;
		for (int n = -255; n <= 255; n++)
			sadwSquareTable[n + 255] = (DWORD)(n * n);
	}

	for (i = dwFirst; i <= dwLast; i++)
	{
		apbSquares[0][i] = (BYTE *)&sadwSquareTable[255 + ptEntries[i].peRed];
		apbSquares[1][i] = (BYTE *)&sadwSquareTable[255 + ptEntries[i].peGreen];
		apbSquares[2][i] = (BYTE *)&sadwSquareTable[255 + ptEntries[i].peBlue];
	}

	SMemZero(aptCells, sizeof(aptCells));
	for (i = dwFirst; i <= dwLast; i++)
	{
		if (i && ptEntries[i].peRed == ptEntries[i - 1].peRed && ptEntries[i].peGreen == ptEntries[i - 1].peGreen && ptEntries[i].peBlue == ptEntries[i - 1].peBlue)
			continue;
		DWORD dwCellRed = ((DWORD)ptEntries[i].peRed >> 4) + 1;
		DWORD dwCellGreen = ((DWORD)ptEntries[i].peGreen >> 4) + 1;
		DWORD dwCellBlue = ((DWORD)ptEntries[i].peBlue >> 4) + 1;
		atNodes[i].bEntry = (BYTE)i;
		atNodes[i].ptNext = aptCells[dwCellRed][dwCellGreen][dwCellBlue];
		aptCells[dwCellRed][dwCellGreen][dwCellBlue] = &atNodes[i];
	}

	for (DWORD dwI = dwFirst; dwI <= dwLast; dwI++)
	{
		for (DWORD dwJ = dwFirst; dwJ < dwI; dwJ++)
		{
			BYTE bBest = (BYTE)max(dwI, dwJ);
			DWORD dwBest = 0xFFFFFFFF;

			DWORD dwRed = ((DWORD)ptEntries[dwI].peRed + (DWORD)ptEntries[dwJ].peRed) >> 1;
			DWORD dwGreen = ((DWORD)ptEntries[dwI].peGreen + (DWORD)ptEntries[dwJ].peGreen) >> 1;
			DWORD dwBlue = ((DWORD)ptEntries[dwI].peBlue + (DWORD)ptEntries[dwJ].peBlue) >> 1;

			DWORD dwCellRed = (dwRed >> 4) + 1;
			DWORD dwCellGreen = (dwGreen >> 4) + 1;
			DWORD dwCellBlue = (dwBlue >> 4) + 1;

			dwRed <<= 2;
			dwGreen <<= 2;
			dwBlue <<= 2;

			VIDCUBENODE *ptNode = aptCells[dwCellRed][dwCellGreen][dwCellBlue];
			if (ptNode)
				if (ptNode->ptNext)
					while (ptNode)
					{
						DWORD dwDistance = *(DWORD *)(apbSquares[2][ptNode->bEntry] - dwBlue)
							+ *(DWORD *)(apbSquares[1][ptNode->bEntry] - dwGreen)
							+ *(DWORD *)(apbSquares[0][ptNode->bEntry] - dwRed);
						if (dwDistance < dwBest)
						{
							dwBest = dwDistance;
							bBest = ptNode->bEntry;
						}
						ptNode = ptNode->ptNext;
					}
				else
					bBest = ptNode->bEntry;
			else
			{
				static const int saanNeighbours[26][3] =
				{
					{ -1, 0, 0 }, { 0, -1, 0 }, { 0, 0, -1 }, { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 },
					{ -1, 1, 0 }, { -1, 0, 1 }, { 1, -1, 0 }, { 0, -1, 1 }, { 1, 0, -1 }, { 0, 1, -1 },
					{ -1, -1, 0 }, { -1, 0, -1 }, { 0, -1, -1 }, { 1, 1, 0 }, { 1, 0, 1 }, { 0, 1, 1 },
					{ -1, -1, 1 }, { -1, 1, -1 }, { 1, -1, -1 }, { 1, 1, -1 }, { 1, -1, 1 }, { -1, 1, 1 },
					{ -1, -1, -1 }, { 1, 1, 1 },
				};
				for (BYTE bNeighbour = 0; bNeighbour < 26 && dwBest > 768; bNeighbour++)
				{
					ptNode = aptCells[dwCellRed + saanNeighbours[bNeighbour][0]]
						[dwCellGreen + saanNeighbours[bNeighbour][1]]
						[dwCellBlue + saanNeighbours[bNeighbour][2]];
					while (ptNode)
					{
						DWORD dwDistance = *(DWORD *)(apbSquares[2][ptNode->bEntry] - dwBlue)
							+ *(DWORD *)(apbSquares[1][ptNode->bEntry] - dwGreen)
							+ *(DWORD *)(apbSquares[0][ptNode->bEntry] - dwRed);
						if (dwDistance < dwBest)
						{
							dwBest = dwDistance;
							bBest = ptNode->bEntry;
						}
						ptNode = ptNode->ptNext;
					}
				}
			}

			*(ptVideo->pbBlendTable + (dwI << 8) + dwJ) = bBest;
			*(ptVideo->pbBlendTable + (dwJ << 8) + dwI) = bBest;
		}
		*(ptVideo->pbBlendTable + (dwI << 8) + dwI) = (BYTE)dwI;
	}
	return TRUE;
}

BOOL __stdcall SVidPlayBeginFromMemory(const BYTE *pbData, DWORD dwSize, void *pvBuffer, RECT *prc, SIZE *ptSize, VIDPALETTE *ptPal, DWORD dwFlags, VIDEOREC **phVideo)
{
	DWORD dwWritten;
	char szFile[MAX_PATH];
	char szPath[MAX_PATH];
	HANDLE hFile;
	BOOL fResult;

	if (phVideo)
		*phVideo = NULL;
	VALIDATEBEGIN;
	VALIDATE(pbData != NULL);
	VALIDATE(dwSize != 0);
	VALIDATE(pvBuffer || !(dwFlags & VID_BUFFER));
	VALIDATE(ptSize || !pvBuffer);
	if (!(__nValid & (!ptPal || ptPal->dwSize == sizeof(VIDPALETTE) ? -1 : 0)))
	{ SErrSetLastError(ERROR_INVALID_PARAMETER); return 0; } }
	SStrCopy(szPath, ".", 2147483647);
	szFile[0] = 0;
	GetTempPathA(MAX_PATH, szPath);
	GetTempFileNameA(szPath, "Vid", 0, szFile);
	hFile = CreateFileA(szFile, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;
	WriteFile(hFile, pbData, dwSize, &dwWritten, NULL);
	SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
	fResult = SVidPlayBegin((const char *)hFile, pvBuffer, prc, ptSize, ptPal, dwFlags | VID_HANDLE | VID_PRELOAD, phVideo);
	CloseHandle(hFile);
	DeleteFileA(szFile);
	return fResult;
}

BOOL __cdecl SVidPlayContinue(void)
{
	VIDEOREC *ptVideo;
	VIDEOREC *ptNext;
	BOOL fResult;

	fResult = FALSE;
	ptVideo = sgtVidList.m_terminator.m_next;
	if ((INT_PTR)ptVideo > 0)
	{
		for (; ptVideo; ptVideo = ptNext)
		{
			ptNext = SVidListNext(ptVideo);
			if (SVidPlayContinueSingle(ptVideo, FALSE, NULL))
				fResult = TRUE;
		}
	}
	return fResult;
}

static PALETTEENTRY sgatVidColors[256];

BOOL __stdcall SVidPlayContinueSingle(VIDEOREC *ptVideo, BOOL fForce, BOOL *pfEnd)
{
	DWORD dwFirst;
	DWORD dwCount;
	DWORD dwEnd;
	BOOL afUsed[2];
	PALETTEENTRY *ptPalette;
	DWORD dwResult;
	SMACK *ptSmack;
	DWORD i;
	DWORD j;
	DWORD dwBase;
	int nByte;

	if (pfEnd)
		*pfEnd = FALSE;
	VALIDATEBEGIN;
	VALIDATE(ptVideo);
	VALIDATEEND;
	if (!SVidIsValid(ptVideo) || !ptVideo->ptVidSmack || !ptVideo->ptVidSmack->ptSmack)
		return FALSE;
	if (!fForce && sgptVidSmackFns->pfnSmackWait(ptVideo->ptVidSmack->ptSmack))
		return TRUE;
	dwFirst = ptVideo->dwFirstPalEntry;
	dwCount = ptVideo->dwNumPalEntries;
	ptPalette = NULL;
	ptSmack = ptVideo->ptVidSmack->ptSmack;
	if (ptSmack->dwNewPalette && !(ptVideo->dwFlags & VID_KEEP_PALETTE))
	{
		if (ptVideo->ptVidSmack->ptBuffer)
			sgptVidSmackFns->pfnSmackBufferNewPalette(ptVideo->ptVidSmack->ptBuffer, ptSmack->abPalette, 0);
		for (i = 0, nByte = 0; i < 256; i++)
		{
			sgatVidColors[i].peRed = ptVideo->ptVidSmack->ptSmack->abPalette[nByte++];
			sgatVidColors[i].peGreen = ptVideo->ptVidSmack->ptSmack->abPalette[nByte++];
			sgatVidColors[i].peBlue = ptVideo->ptVidSmack->ptSmack->abPalette[nByte++];
		}
		ptPalette = sgatVidColors;
		afUsed[0] = FALSE;
		afUsed[1] = FALSE;
		for (i = 2; i < 127; i++)
		{
			for (j = 0; j < 2; j++)
			{
				dwBase = j ? 128 : 0;
				afUsed[j] |= sgatVidColors[dwBase + i].peRed != sgatVidColors[dwBase + 1].peRed
					|| sgatVidColors[dwBase + i].peGreen != sgatVidColors[dwBase + 1].peGreen
					|| sgatVidColors[dwBase + i].peBlue != sgatVidColors[dwBase + 1].peBlue;
			}
		}
		dwEnd = dwCount + dwFirst;
		if (!afUsed[0] && dwFirst <= 128)
			dwFirst = 128;
		if (!afUsed[1] && dwEnd >= 128)
			dwEnd = 128;
		dwCount = dwEnd > dwFirst ? dwEnd - dwFirst : 0;
		if ((ptVideo->dwFlags & VID_CLEAR) && !(ptVideo->dwFlags & VID_PALETTE_HALVES))
			SDrawClearSurface(0);
		if ((ptVideo->dwFlags & (VID_DOUBLE_WIDE | VID_INTERLACE)) == VID_DOUBLE_WIDE)
			SVidGammaPalette(sgatVidColors, 0.8);
		if (ptVideo->dwFlags & VID_BLEND)
		{
			SVidFixPaletteEnds(sgatVidColors);
			if (ptVideo->dwFlags & VID_PALETTE_HALVES)
			{
				if (afUsed[0])
					SVidBuildBlendTable(ptVideo, sgatVidColors, 0, 127);
				if (afUsed[1])
					SVidBuildBlendTable(ptVideo, sgatVidColors, 128, 255);
			}
			else
				SVidBuildBlendTable(ptVideo, sgatVidColors, 0, 255);
		}
	}
	if (ptVideo->dwFlags & VID_DOUBLE_WIDE)
	{
		dwResult = sgptVidSmackFns->pfnSmackDoFrame(ptVideo->ptVidSmack->ptSmack);
		if (ptPalette && dwCount)
		{
			SDrawUpdatePalette(dwFirst, dwCount, &ptPalette[dwFirst], TRUE);
			SDrawWaitVerticalBlank();
		}
	}
	else
	{
		if (ptPalette && dwCount)
		{
			SDrawUpdatePalette(dwFirst, dwCount, &ptPalette[dwFirst], TRUE);
			SDrawWaitVerticalBlank();
		}
		dwResult = SVidDecodeFrame(ptVideo);
	}
	if (pfEnd && !dwResult)
		*pfEnd = TRUE;
	else if (dwResult)
	{
		if (ptVideo->dwFlags & VID_BLEND)
		{
			ptVideo->dwFlags &= ~VID_BLEND;
			ptVideo->fWideBuffer = FALSE;
		}
		else
			ptVideo->dwFlags |= VID_ALTERNATE;
	}
	if ((ptVideo->dwFlags & VID_DOUBLE_WIDE) && !dwResult)
		SVidDrawRects(ptVideo);
	ptSmack = ptVideo->ptVidSmack->ptSmack;
	if (ptSmack->dwFrameNum + 1 >= ptSmack->dwNumFrames && !(ptVideo->dwFlags & VID_LOOP))
	{
		SVidPlayEnd(ptVideo);
		return FALSE;
	}
	sgptVidSmackFns->pfnSmackNextFrame(ptSmack);
	return TRUE;
}

void __fastcall SVidGammaPalette(PALETTEENTRY *ptEntries, double dGamma)
{
	double dRed;
	double dGreen;
	long double ldBlue;
	int i;

	for (i = 0; i < 256; i++)
	{
		dRed = pow((double)(int)ptEntries[i].peRed * (1.0 / 256.0), dGamma) * 256.0;
		dGreen = pow((double)(int)ptEntries[i].peGreen * (1.0 / 256.0), dGamma) * 256.0;
		ldBlue = pow((double)(int)ptEntries[i].peBlue * (1.0 / 256.0), dGamma) * 256.0;
		ptEntries[i].peRed = dRed > 255.0 ? 255 : (BYTE)(__int64)(dRed);
		ptEntries[i].peGreen = dGreen > 255.0 ? 255 : (BYTE)(__int64)(dGreen);
		ptEntries[i].peBlue = ldBlue > 255.0 ? 255 : (BYTE)(__int64)(ldBlue);
	}
}

void __fastcall SVidFixPaletteEnds(PALETTEENTRY *ptEntries)
{
	ptEntries[0].peBlue = 0;
	ptEntries[0].peGreen = 0;
	ptEntries[0].peRed = 0;
	ptEntries[255].peBlue = 255;
	ptEntries[255].peGreen = 255;
	ptEntries[255].peRed = 255;
}

BOOL __fastcall SVidDecodeFrame(VIDEOREC *ptVideo)
{
	BYTE *pbDest;
	SIZE tSize;
	BOOL fResult;

	fResult = TRUE;
	if (SVidGetDest(ptVideo, &pbDest, &tSize))
	{
		sgptVidSmackFns->pfnSmackToBuffer(ptVideo->ptVidSmack->ptSmack, 0, 0, tSize.cx, tSize.cy, pbDest, 0);
		fResult = sgptVidSmackFns->pfnSmackDoFrame(ptVideo->ptVidSmack->ptSmack);
		SVidReleaseDest(ptVideo);
	}
	return fResult;
}

BOOL __fastcall SVidGetDest(VIDEOREC *ptVideo, BYTE **ppbDest, SIZE *ptSize)
{
	BOOL fResult;
	int nPitch;

	if (ptVideo->dwFlags & VID_SCREEN)
	{
		ptSize->cx = 640;
		ptSize->cy = 480;
		SDrawGetScreenSize((int *)&ptSize->cx, (int *)&ptSize->cy, NULL);
		fResult = SDrawLockSurface(0, ptVideo->ptFrameRect, &ptVideo->pbSurface, (int *)&ptSize->cx, 0);
		*ppbDest = ptVideo->pbSurface + ptVideo->ptVidSmack->dwTopRows * ptSize->cx;
		if (!ptVideo->ptFrameRect && (ptVideo->dwFlags & VID_CENTER))
		{
			nPitch = ptSize->cx > 640 ? 640 : ptSize->cx;
			*ppbDest += (DWORD)(nPitch - ptVideo->ptVidSmack->ptSmack->dwWidth) >> 1;
		}
		return fResult;
	}
	*ppbDest = ptVideo->pbBuffer + ptVideo->tFrameRect.left
		+ ptVideo->tFrameRect.top * ptVideo->tBufferSize.cx;
	ptSize->cx = ptVideo->tBufferSize.cx;
	ptSize->cy = ptVideo->tBufferSize.cy;
	return TRUE;
}
void __fastcall SVidDrawRects(VIDEOREC *ptVideo)
{
	SCODEPARAM *ptParam = &ptVideo->tCodeParam;
	BYTE *pbBufBits = ptVideo->ptVidSmack->ptBuffer->pbBits;
	SIZE tBufSize = { ptVideo->ptVidSmack->ptBuffer->nPitch, ptVideo->ptVidSmack->ptBuffer->nRows };
	BOOL fTall = ptVideo->fDoubleHeight;
	BOOL fWide = ptVideo->fWideBuffer;
	BOOL fBlend = (ptVideo->dwFlags & VID_BLEND) != 0;
	BOOL fHalf = fTall && !(ptVideo->dwFlags & VID_INTERLACE);
	BOOL fAlternate = (ptVideo->dwFlags & VID_ALTERNATE) && !fHalf;

	if (fAlternate)
		ptVideo->nRegionIndex = !ptVideo->nRegionIndex;
	int nIndex = ptVideo->nRegionIndex;

	SRgnClear(ptVideo->ahRegions[nIndex].hRgn);
	while (sgptVidSmackFns->pfnSmackToBufferRect(ptVideo->ptVidSmack->ptSmack, 0))
	{
		RECT rc = { ptVideo->ptVidSmack->ptSmack->dwRectLeft,
			ptVideo->ptVidSmack->ptSmack->dwRectTop,
			ptVideo->ptVidSmack->ptSmack->dwRectLeft + ptVideo->ptVidSmack->ptSmack->dwRectWidth,
			ptVideo->ptVidSmack->ptSmack->dwRectTop + ptVideo->ptVidSmack->ptSmack->dwRectHeight };
		SRgnCombineRect(ptVideo->ahRegions[nIndex].hRgn, &rc, 0, 2);
	}

	HANDLE *phRgn;
	if (fAlternate)
	{
		HANDLE *phNew = new HANDLE;
		if (phNew)
		{
			SRgnDuplicate(ptVideo->ahRegions[nIndex].hRgn, phNew, 0);
			phRgn = phNew;
		}
		else
			phRgn = NULL;
		SVidGetRects(ptVideo, &ptVideo->ahRegions[!nIndex].hRgn);
		for (DWORD i = 0; i < ptVideo->dwNumRects; i++)
			SRgnCombineRect(*phRgn, &ptVideo->ptRects[i], 0, 2);
	}
	else
		phRgn = &ptVideo->ahRegions[nIndex].hRgn;

	SVidGetRects(ptVideo, phRgn);
	if (fAlternate && phRgn)
	{
		SRgnDelete(*phRgn);
		delete phRgn;
	}

	BYTE *pbDest;
	SIZE tDestSize;
	if (!SVidGetDest(ptVideo, &pbDest, &tDestSize))
		return;

	for (DWORD i = 0; i < ptVideo->dwNumRects; i++)
	{
		POINT tPos = { ptVideo->ptRects[i].left, ptVideo->ptRects[i].top };
		SIZE tSize = { ptVideo->ptRects[i].right - ptVideo->ptRects[i].left,
			ptVideo->ptRects[i].bottom - ptVideo->ptRects[i].top };
		if (tSize.cx < 2 || tSize.cy < 2)
			continue;

		if (fWide)
		{
			ptParam->nColumns = tSize.cx;
			ptParam->nRows = tSize.cy - 1;
			ptParam->pbSource = pbBufBits + tPos.y * tBufSize.cx + tPos.x;
			ptParam->pbDest = pbBufBits + tPos.y * tBufSize.cx + tPos.x + tBufSize.cx / 2;
			ptParam->nSourceStep = tBufSize.cx - tSize.cx;
			ptParam->nDestStep = tBufSize.cx - tSize.cx;
			ptParam->dwRegC = tBufSize.cx;
			if (tPos.y)
			{
				ptParam->nRows++;
				ptParam->pbSource = ptParam->pbSource - tBufSize.cx;
				ptParam->pbDest = ptParam->pbDest - tBufSize.cx;
			}
			SCodeExecute(sgptVidBlitCodes->hWideCode, ptParam);
		}

		ptParam->nColumns = tSize.cx;
		ptParam->nRows = tSize.cy;
		ptParam->pbSource = pbBufBits + tPos.y * tBufSize.cx + tPos.x;
		ptParam->pbDest = pbDest + tPos.y * tDestSize.cx + tPos.x * 2;
		ptParam->nSourceStep = tBufSize.cx - tSize.cx;
		ptParam->nDestStep = tDestSize.cx - tSize.cx * 2;
		ptParam->nColumns -= fBlend;

		if (fTall)
		{
			ptParam->pbDest = ptParam->pbDest + tPos.y * tDestSize.cx;
			ptParam->nRows *= 2;
		}

		if (fWide)
		{
			ptParam->nSourceStep -= tBufSize.cx / 2;
			if (fAlternate && nIndex && tPos.y >= 2)
			{
				ptParam->nRows += 2;
				ptParam->pbSource = ptParam->pbSource - tBufSize.cx;
				ptParam->pbDest = ptParam->pbDest - tDestSize.cx * 2;
			}
			else if (!fAlternate && tPos.y)
			{
				ptParam->nRows++;
				ptParam->pbSource = ptParam->pbSource - tBufSize.cx / 2;
				ptParam->pbDest = ptParam->pbDest - tDestSize.cx;
			}
		}

		if (fHalf)
		{
			ptParam->nRows /= 2;
			ptParam->nDestStep += tDestSize.cx;
		}

		if (fAlternate)
		{
			ptParam->nRows /= 2;
			ptParam->nDestStep += tDestSize.cx;
			if (nIndex && (fWide || !fTall))
				ptParam->pbSource = ptParam->pbSource + (tBufSize.cx >> fWide);
			if (nIndex)
				ptParam->pbDest = ptParam->pbDest + tDestSize.cx;
			if (fWide)
				ptParam->nSourceStep += tBufSize.cx / 2;
			else if (!fTall)
				ptParam->nSourceStep += tBufSize.cx;
		}

		ptParam->nAltSourceStep = ptParam->nSourceStep;
		ptParam->nAltDestStep = ptParam->nDestStep;
		if (fTall && !(fWide || fHalf || fAlternate))
			ptParam->nSourceStep = -tSize.cx;

		SCodeExecute(fBlend ? sgptVidBlitCodes->hBlendCode : sgptVidBlitCodes->hCopyCode, ptParam);
	}
	SVidReleaseDest(ptVideo);
}

void __fastcall SVidReleaseDest(VIDEOREC *ptVideo)
{
	if (ptVideo->dwFlags & VID_SCREEN)
	{
		SDrawUnlockSurface(0, ptVideo->pbSurface, 0, NULL);
		ptVideo->pbSurface = NULL;
	}
}

BOOL __stdcall SVidPlayEnd(VIDEOREC *ptVideo)
{
	int i;

	VALIDATEBEGIN;
	VALIDATE(ptVideo);
	VALIDATEEND;
	if (!SVidIsValid(ptVideo))
		return FALSE;
	if (!ptVideo->ptVidSmack)
		return FALSE;
	if (ptVideo->ptVidSmack->ptBuffer)
		sgptVidSmackFns->pfnSmackBufferClose(ptVideo->ptVidSmack->ptBuffer);
	if (ptVideo->ptVidSmack->ptSmack)
		sgptVidSmackFns->pfnSmackClose(ptVideo->ptVidSmack->ptSmack);
#line 1030
	SMemFree(ptVideo->ptVidSmack, D2_THIS_FILE, __LINE__, 0);
	ptVideo->ptVidSmack = NULL;
	if (ptVideo->hFile != INVALID_HANDLE_VALUE)
	{
		CloseHandle(ptVideo->hFile);
		ptVideo->hFile = INVALID_HANDLE_VALUE;
	}
	if (ptVideo->pbBlendTable)
	{
#line 1039
		SMemFree(ptVideo->pbBlendTable, D2_THIS_FILE, __LINE__, 0);
		ptVideo->pbBlendTable = NULL;
		ptVideo->tCodeParam.pbTable = NULL;
	}
	if (ptVideo->ptRects)
	{
#line 1045
		SMemFree(ptVideo->ptRects, D2_THIS_FILE, __LINE__, 0);
	}
	sgtVidList.DeleteElement(ptVideo);
	return TRUE;
}

BOOL __stdcall SVidSetVolume(VIDEOREC *ptVideo, int nVolume, int nPan, DWORD dwTrack)
{
	DWORD dwVolume;
	DWORD dwPan;
	DWORD dwTracks;

	VALIDATEBEGIN;
	VALIDATE(ptVideo);
	VALIDATEEND;
	if (!SVidIsValid(ptVideo))
		return FALSE;
	if (!ptVideo->ptVidSmack)
		return FALSE;
	dwVolume = ((DWORD)(nVolume + 10000) << 16) / 20000;
	dwPan = ((DWORD)(nPan + 10000) << 16) / 20000;
	switch (dwTrack)
	{
	case 1:
		dwTracks = 8192;
		break;
	case 2:
		dwTracks = 16384;
		break;
	case 3:
		dwTracks = 32768;
		break;
	case 4:
		dwTracks = 65536;
		break;
	case 5:
		dwTracks = 131072;
		break;
	case 6:
		dwTracks = 262144;
		break;
	case 7:
		dwTracks = 524288;
		break;
	default:
		dwTracks = VID_SMACKTRACKS;
		break;
	}
	sgptVidSmackFns->pfnSmackVolumePan(ptVideo->ptVidSmack->ptSmack, dwTracks, dwVolume, dwPan);
	return TRUE;
}
