#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\STRANS.CPP"
#include "Storm.h"
#include "StormTpl.h"

extern "C" int __cdecl memcmp(const void *, const void *, size_t);
#pragma intrinsic(memcmp)

#define SMEM_ZERO			8

struct TRANS : TSLinkedNode<TRANS>
{
	BYTE		*pbData;
	DWORD		dwBufferSize;
	DWORD		dwUsedSize;
	DWORD		dwRunsOffset;
	DWORD		dwWidth;
	DWORD		dwHeight;
	RECT		tBounds;
};

static int *sgpnTransDirtyRows = NULL;
static BYTE *sgpbTransSpare = NULL;
static DWORD sgdwTransSpareSize = 0;

static SIZE sgtTransCells = { 40, 30 };
static DWORD sgdwTransCellShiftX = 4;
static int sgnTransCellWidth = 16;
static DWORD sgdwTransCellShiftY = 4;
static int sgnTransCellHeight = 16;

void __fastcall STransBuildRuns(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, RECT *prcBounds, BYTE bColorKey, BOOL fRunsOnly, BYTE *pbDest, DWORD *pdwSize, DWORD *pdwRunsOffset);
DWORD __fastcall STransColorKey(DWORD dwColor, DWORD dwBitDepth);
BOOL __fastcall STransCreateRecord(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, BOOL fRunsOnly, TRANS **pptTrans);
TRANS *__fastcall STransNew(const TRANS *ptSource);
BOOL __fastcall STransCalcLogTwo(int nValue, DWORD *pdwLog2);
BOOL __stdcall STransCreate(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans);
BOOL __stdcall STransDelete(TRANS *ptTrans);
BOOL __stdcall STransLoad(const char *pszName, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans);

struct TRANSBUF
{
	BYTE		*pbData;
	DWORD		dwBufferSize;
	DWORD		dwUsedSize;
	DWORD		dwGrowSize;
};

union TRANSCURSOR
{
	BYTE		*pb;
	WORD		*pw;
};

static inline void STransTakeBuffer(TRANSBUF *ptBuf)
{
	ptBuf->dwGrowSize = 4096;
	ptBuf->dwUsedSize = 0;
	if (sgpbTransSpare)
	{
		ptBuf->pbData = sgpbTransSpare;
		ptBuf->dwBufferSize = sgdwTransSpareSize;
		sgpbTransSpare = NULL;
		sgdwTransSpareSize = 0;
	}
	else
	{
		ptBuf->dwBufferSize = 4096;
#line 66
		ptBuf->pbData = (BYTE *)SMemAlloc(ptBuf->dwBufferSize, D2_THIS_FILE, __LINE__, 0);
	}
}

static inline void STransGrowBuffer(TRANSBUF *ptBuf, DWORD dwBytes, BYTE **ppb1, BYTE **ppb2)
{
	DWORD dwNewSize = ptBuf->dwBufferSize;
	BYTE *pbNew;

	while (ptBuf->dwUsedSize + dwBytes > dwNewSize)
		dwNewSize += ptBuf->dwGrowSize;
	if (dwNewSize == ptBuf->dwBufferSize)
		return;
#line 79
	pbNew = (BYTE *)SMemAlloc(dwNewSize, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(pbNew, ptBuf->pbData, ptBuf->dwUsedSize);
#line 81
	SMemFree(ptBuf->pbData, D2_THIS_FILE, __LINE__, 0);
	if (ppb1 && *ppb1)
		*ppb1 += pbNew - ptBuf->pbData;
	if (ppb2 && *ppb2)
		*ppb2 += pbNew - ptBuf->pbData;
	ptBuf->dwBufferSize = dwNewSize;
	ptBuf->pbData = pbNew;
}

static TSList<TRANS, TSGetLink<TRANS> > sgtTransList;

BOOL __stdcall STransBlt(BYTE *pbSurface, int nX, int nY, int nPitch, TRANS *ptTrans)
{
	BYTE *pbDest;
	const BYTE *pbSource;
	const WORD *pwRun;
	DWORD dwRows;
	int nAdvance;

	nAdvance = nPitch - (int)ptTrans->dwWidth;
	pbDest = pbSurface + nY * nPitch + nX;
	pbSource = ptTrans->pbData;
	pwRun = (const WORD *)(ptTrans->dwRunsOffset + ptTrans->pbData);
	dwRows = ptTrans->dwHeight;
	__asm
	{
		mov edx, dwRows
		mov ebx, pwRun
		mov esi, pbSource
		mov edi, pbDest
		xor eax, eax
		xor ecx, ecx
		test edx, edx
		je BltDone
		jmp BltNextRun
BltCopy:
		cmp al, 3
		jbe BltTail
		test edi, 1
		je BltAligned1
		mov cl, [esi]
		inc esi
		mov [edi], cl
		inc edi
		dec al
BltAligned1:
		test edi, 2
		je BltAligned2
		mov cx, [esi]
		add esi, 2
		mov [edi], cx
		add edi, 2
		sub al, 2
BltAligned2:
		mov ecx, eax
		and ecx, 252
		shr ecx, 2
		rep movsd
BltTail:
		test al, 2
		je BltTail1
		mov cx, [esi]
		add esi, 2
		mov [edi], cx
		add edi, 2
BltTail1:
		test al, 1
		je BltSkip
		mov cl, [esi]
		inc esi
		mov [edi], cl
		inc edi
BltSkip:
		xor ecx, ecx
		mov cl, ah
		add edi, ecx
BltNextRun:
		xor eax, eax
		mov ax, [ebx]
		add ebx, 2
		test eax, eax
		jne BltCopy
		add edi, nAdvance
		dec edx
		jne BltNextRun
BltDone:
	}
	return TRUE;
}

BOOL __stdcall STransBltUsingRuns(BYTE *pbDest, const BYTE *pbSource, int nDestPitch, int nSourcePitch, TRANS *ptTrans)
{
	const WORD *pwRun;
	DWORD dwRows;
	int nDestAdvance;
	int nSourceAdvance;

	nDestAdvance = nDestPitch - (int)ptTrans->dwWidth;
	if (nSourcePitch)
		nSourceAdvance = nSourcePitch - (int)ptTrans->dwWidth;
	else
		nSourceAdvance = 0;
	pwRun = (const WORD *)(ptTrans->dwRunsOffset + ptTrans->pbData);
	dwRows = ptTrans->dwHeight;
	__asm
	{
		mov edx, dwRows
		mov ebx, pwRun
		mov esi, pbSource
		mov edi, pbDest
		xor eax, eax
		xor ecx, ecx
		test edx, edx
		je RunsDone
		jmp RunsNextRun
RunsCopy:
		cmp al, 3
		jbe RunsTail
		test edi, 1
		je RunsAligned1
		mov cl, [esi]
		inc esi
		mov [edi], cl
		inc edi
		dec al
RunsAligned1:
		test edi, 2
		je RunsAligned2
		mov cx, [esi]
		add esi, 2
		mov [edi], cx
		add edi, 2
		sub al, 2
RunsAligned2:
		mov ecx, eax
		and ecx, 252
		shr ecx, 2
		rep movsd
RunsTail:
		test al, 2
		je RunsTail1
		mov cx, [esi]
		add esi, 2
		mov [edi], cx
		add edi, 2
RunsTail1:
		test al, 1
		je RunsSkip
		mov cl, [esi]
		inc esi
		mov [edi], cl
		inc edi
RunsSkip:
		xor ecx, ecx
		mov cl, ah
		add esi, ecx
		add edi, ecx
RunsNextRun:
		xor eax, eax
		mov ax, [ebx]
		add ebx, 2
		test eax, eax
		jne RunsCopy
		add edi, nDestAdvance
		add esi, nSourceAdvance
		dec edx
		jne RunsNextRun
RunsDone:
	}
	return TRUE;
}

BOOL __stdcall STransCreate(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(pbBits != NULL);
	VALIDATE(nWidth != 0);
	VALIDATE(nHeight != 0);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	return STransCreateRecord(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, FALSE, pptTrans);
}

BOOL __fastcall STransCreateRecord(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, BOOL fRunsOnly, TRANS **pptTrans)
{
	RECT rcBounds;
	TRANS *ptTrans;
	BYTE *pbData;
	DWORD dwSize;
	DWORD dwRunsOffset;
	BYTE bColorKey;

	if (dwBitDepth != 8)
		return FALSE;
	bColorKey = (BYTE)STransColorKey(dwColorKey, dwBitDepth);
	dwSize = 0;
	dwRunsOffset = 0;
	STransBuildRuns(pbBits, nWidth, nHeight, 8, prcArea, &rcBounds, bColorKey, fRunsOnly, NULL, &dwSize, &dwRunsOffset);
#line 277
	pbData = (BYTE *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
	STransBuildRuns(pbBits, nWidth, nHeight, 8, prcArea, &rcBounds, bColorKey, fRunsOnly, pbData, NULL, NULL);
	ptTrans = STransNew(NULL);
	SMemCopy(&ptTrans->tBounds, &rcBounds, sizeof(RECT));
	ptTrans->pbData = pbData;
	ptTrans->dwBufferSize = dwSize;
	ptTrans->dwUsedSize = dwSize;
	ptTrans->dwRunsOffset = dwRunsOffset;
	ptTrans->dwWidth = prcArea ? prcArea->right - prcArea->left : nWidth;
	ptTrans->dwHeight = prcArea ? prcArea->bottom - prcArea->top : nHeight;
	*pptTrans = ptTrans;
	return TRUE;
}

void __fastcall STransBuildRuns(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, RECT *prcBounds, BYTE bColorKey, BOOL fRunsOnly, BYTE *pbDest, DWORD *pdwSize, DWORD *pdwRunsOffset)
{
	const BYTE *pbStart;
	const BYTE *pbScan;
	DWORD dwSize;
	int nAreaWidth;
	int nAreaHeight;
	int nRowSkip;
	int nX;
	int nY;
	int nLeft;
	int nRows;
	BOOL fRow;
	BOOL fOpaque;
	BOOL fThis;
	BOOL fAgain;
	BYTE bCopy;
	BYTE bSkip;

	dwSize = 0;
	pbStart = pbBits + (prcArea ? prcArea->top * nWidth + prcArea->left : 0);
	nAreaWidth = prcArea ? prcArea->right - prcArea->left : nWidth;
	nAreaHeight = prcArea ? prcArea->bottom - prcArea->top : nHeight;
	nRowSkip = nWidth - nAreaWidth;
	prcBounds->left = 2147483647;
	prcBounds->top = 2147483647;
	prcBounds->right = 0;
	prcBounds->bottom = 0;

	if (!fRunsOnly)
	{
		pbScan = pbStart;
		for (nY = 0; nY < nAreaHeight; nY++)
		{
			fRow = FALSE;
			for (nX = 0; nX < nAreaWidth; nX++)
			{
				if (*pbScan != bColorKey)
				{
					dwSize++;
					if (pbDest)
						*pbDest++ = *pbScan;
					if (nX < prcBounds->left)
						prcBounds->left = nX;
					if (nX >= prcBounds->right)
						prcBounds->right = nX + 1;
					fRow = TRUE;
				}
				pbScan++;
			}
			if (fRow)
			{
				if (nY < prcBounds->top)
					prcBounds->top = nY;
				if (nY >= prcBounds->bottom)
					prcBounds->bottom = nY + 1;
			}
			pbScan += nRowSkip;
		}
	}
	if (prcBounds->left > prcBounds->right)
		prcBounds->left = prcBounds->right;
	if (prcBounds->top > prcBounds->bottom)
		prcBounds->top = prcBounds->bottom;
	if (dwSize & 3)
	{
		if (pbDest)
			pbDest += 4 - (dwSize & 3);
		dwSize += 4 - (dwSize & 3);
	}
	if (pdwRunsOffset)
		*pdwRunsOffset = dwSize;

	pbScan = pbStart;
	for (nRows = nAreaHeight; nRows; nRows--)
	{
		nLeft = nAreaWidth - 1;
		bCopy = 0;
		bSkip = 0;
		fOpaque = TRUE;
		if (nAreaWidth)
		{
			do
			{
				fThis = *pbScan++ != bColorKey;
				fAgain = FALSE;
				if (fThis == fOpaque)
				{
					if (fOpaque)
						bCopy++;
					else
						bSkip++;
				}
				else if (fOpaque)
				{
					fOpaque = FALSE;
					bSkip++;
				}
				else
				{
					pbScan--;
					nLeft++;
					fAgain = TRUE;
				}
				if (fAgain || bCopy == 252 || bSkip == 252 || !nLeft)
				{
					dwSize += 2;
					if (pbDest)
					{
						*pbDest++ = bCopy;
						*pbDest++ = bSkip;
					}
					bCopy = 0;
					bSkip = 0;
					fOpaque = TRUE;
				}
			}
			while (nLeft-- != 0);
		}
		dwSize += 2;
		if (pbDest)
		{
			*pbDest++ = 0;
			*pbDest++ = 0;
		}
		pbScan += nRowSkip;
	}
	if (pdwSize)
		*pdwSize = dwSize;
}

DWORD __fastcall STransColorKey(DWORD dwColor, DWORD dwBitDepth)
{
	if (dwColor & 16777216)
		return dwColor & 16777215;
	return 0;
}

TRANS *__fastcall STransNew(const TRANS *ptSource)
{
	TRANS *ptTrans;

	ptTrans = sgtTransList.NewNode(LINK_BEFORE, 0, 0);
	if (ptSource)
	{
		ptTrans->dwBufferSize = ptSource->dwBufferSize;
		ptTrans->dwUsedSize = ptSource->dwUsedSize;
		ptTrans->dwRunsOffset = ptSource->dwRunsOffset;
		ptTrans->dwWidth = ptSource->dwWidth;
		ptTrans->dwHeight = ptSource->dwHeight;
		ptTrans->tBounds = ptSource->tBounds;
	}
	return ptTrans;
}

BOOL __stdcall STransCreateInclusive(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	RECT rcArea;

	if (prcArea)
	{
		rcArea.left = prcArea->left;
		rcArea.top = prcArea->top;
		rcArea.right = prcArea->right + 1;
		rcArea.bottom = prcArea->bottom + 1;
		prcArea = &rcArea;
	}
	return STransCreate(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans);
}

BOOL __stdcall STransCreateMask(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(pbBits != NULL);
	VALIDATE(nWidth != 0);
	VALIDATE(nHeight != 0);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	return STransCreateRecord(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, TRUE, pptTrans);
}

BOOL __stdcall STransCreateMaskInclusive(const BYTE *pbBits, int nWidth, int nHeight, DWORD dwBitDepth, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	RECT rcArea;

	if (prcArea)
	{
		rcArea.left = prcArea->left;
		rcArea.top = prcArea->top;
		rcArea.right = prcArea->right + 1;
		rcArea.bottom = prcArea->bottom + 1;
		prcArea = &rcArea;
	}
	return STransCreateMaskInclusive(pbBits, nWidth, nHeight, dwBitDepth, prcArea, dwColorKey, pptTrans);
}

BOOL __stdcall STransDelete(TRANS *ptTrans)
{
	if (ptTrans->pbData)
	{
		if (sgpbTransSpare)
		{
#line 748
			SMemFree(sgpbTransSpare, D2_THIS_FILE, __LINE__, 0);
		}
		sgpbTransSpare = ptTrans->pbData;
		sgdwTransSpareSize = ptTrans->dwBufferSize;
		ptTrans->pbData = NULL;
		ptTrans->dwBufferSize = 0;
	}
	sgtTransList.DeleteElement(ptTrans);
	return TRUE;
}

BOOL __fastcall STransDestroy(void)
{
	TRANS *ptTrans;

	while (TRUE)
	{
		ptTrans = sgtTransList.Head();
		if (!ptTrans)
			break;
		SErrReportUnreleasedHandle("HSTRANS");
		STransDelete(ptTrans);
	}
	if (sgpnTransDirtyRows)
	{
#line 766
		SMemFree(sgpnTransDirtyRows, D2_THIS_FILE, __LINE__, 0);
		sgpnTransDirtyRows = NULL;
	}
	if (sgpbTransSpare)
	{
#line 770
		SMemFree(sgpbTransSpare, D2_THIS_FILE, __LINE__, 0);
		sgpbTransSpare = NULL;
		sgdwTransSpareSize = 0;
	}
	return TRUE;
}

BOOL __stdcall STransDuplicate(TRANS *ptSource, TRANS **pptTrans)
{
	TRANS *ptTrans;
	BYTE *pbData;

	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(ptSource != NULL);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
#line 789
	pbData = (BYTE *)SMemAlloc(ptSource->dwBufferSize, D2_THIS_FILE, __LINE__, 0);
	SMemCopy(pbData, ptSource->pbData, ptSource->dwUsedSize);
	ptTrans = STransNew(ptSource);
	ptTrans->pbData = pbData;
	*pptTrans = ptTrans;
	return TRUE;
}

BOOL __stdcall STransInvertMask(TRANS *ptSource, TRANS **pptTrans)
{
	TRANS *ptTrans;
	const BYTE *pbRuns;
	BYTE *pbData;
	BYTE *pbOut;
	DWORD dwAlloc;
	DWORD dwSize;
	DWORD dwRows;
	BYTE bCopy;
	BYTE bSkip;

	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(ptSource != NULL);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	dwAlloc = ptSource->dwUsedSize + ptSource->dwHeight * 2 - ptSource->dwRunsOffset;
#line 813
	pbData = (BYTE *)SMemAlloc(dwAlloc, D2_THIS_FILE, __LINE__, 0);
	pbRuns = ptSource->pbData + ptSource->dwRunsOffset;
	pbOut = pbData;
	dwSize = 0;
	for (dwRows = ptSource->dwHeight; dwRows--; )
	{
		bSkip = 0;
		do
		{
			bCopy = *pbRuns++;
			if (bSkip || bCopy)
			{
				*pbOut++ = bSkip;
				*pbOut++ = bCopy;
				dwSize += 2;
			}
			bSkip = *pbRuns++;
		}
		while (bSkip || bCopy);
		*pbOut++ = bCopy;
		*pbOut++ = bCopy;
		dwSize += 2;
	}
	ptTrans = STransNew(ptSource);
	ptTrans->dwUsedSize = dwSize;
	ptTrans->pbData = pbData;
	ptTrans->dwBufferSize = dwAlloc;
	ptTrans->dwRunsOffset = 0;
	*pptTrans = ptTrans;
	return TRUE;
}

BOOL __stdcall STransIntersectDirtyArray(TRANS *ptTrans, const BYTE *pbDirty, BYTE bMask, TRANS **pptTrans)
{
	TRANS *ptNew;
	TRANSBUF tBuf;
	DWORD dwBytes;
	const BYTE *pbRuns;
	const BYTE *pbPrevRow;
	const BYTE *pbMask;
	BYTE *pbOut;
	BYTE *pbPrevOut;
	int nRowBytes;
	int nY;
	DWORD dwCellX;
	DWORD dwAvail;
	BOOL fDirty;
	BOOL fCell;
	BYTE bCopy;
	BYTE bSkip;
	BYTE bLeft;
	BYTE bCount;

	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(ptTrans != NULL);
	VALIDATE(pbDirty != NULL);
	VALIDATE(bMask != 0);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	if (!sgpnTransDirtyRows)
		return FALSE;
	STransTakeBuffer(&tBuf);
	pbRuns = ptTrans->pbData + ptTrans->dwRunsOffset;
	pbOut = tBuf.pbData;
	pbPrevRow = pbRuns;
	pbPrevOut = pbOut;
	for (nY = 0; nY < (int)ptTrans->dwHeight; nY++)
	{
		STransGrowBuffer(&tBuf, ptTrans->dwWidth * 2 + 2, &pbOut, &pbPrevOut);

		if (nY & (sgnTransCellHeight - 1) && *(const DWORD *)pbRuns == *(const DWORD *)pbPrevRow)
		{
			nRowBytes = pbRuns - pbPrevRow;
			if (!memcmp(pbRuns + 4, pbPrevRow + 4, nRowBytes - 4))
			{
				dwBytes = pbOut - pbPrevOut;
				SMemCopy(pbOut, pbPrevOut, dwBytes);
				pbPrevRow = pbRuns;
				pbPrevOut = pbOut;
				pbRuns += nRowBytes;
				pbOut += dwBytes;
				tBuf.dwUsedSize += dwBytes;
				continue;
			}
		}

		pbMask = pbDirty + sgpnTransDirtyRows[nY >> sgdwTransCellShiftY];
		pbPrevRow = pbRuns;
		pbPrevOut = pbOut;
		dwCellX = 0;
		do
		{
			bCopy = *pbRuns++;
			bSkip = *pbRuns++;
			if (bCopy)
			{
				bLeft = bCopy;
				bCount = 0;
				fDirty = TRUE;
				for (;;)
				{
					if (!bLeft)
					{
						if (!bCount)
							break;
					}
					else
					{
						fCell = (*pbMask & bMask) != 0;
						if (fCell == fDirty)
						{
							dwAvail = (DWORD)sgnTransCellWidth - dwCellX;
							if ((DWORD)bLeft < dwAvail)
							{
								bCount += bLeft;
								dwCellX += bLeft;
								bLeft = 0;
							}
							else
							{
								bCount += (BYTE)dwAvail;
								bLeft -= (BYTE)dwAvail;
								dwCellX = 0;
								pbMask++;
							}
							continue;
						}
					}
					*pbOut++ = bCount;
					tBuf.dwUsedSize++;
					bCount = 0;
					fDirty = !fDirty;
				}
				if (bSkip || !fDirty)
				{
					if (bSkip && fDirty)
					{
						*pbOut++ = 0;
						tBuf.dwUsedSize++;
					}
					*pbOut++ = bSkip;
					tBuf.dwUsedSize++;
				}

			}
			else
			{
				*pbOut++ = 0;
				*pbOut++ = bSkip;
				tBuf.dwUsedSize += 2;
			}
			if (bSkip)
			{
				dwCellX += bSkip;
				pbMask += dwCellX >> sgdwTransCellShiftX;
				dwCellX &= sgnTransCellWidth - 1;
			}
		}
		while (bCopy || bSkip);
	}
	ptNew = STransNew(ptTrans);
	ptNew->pbData = tBuf.pbData;
	ptNew->dwBufferSize = tBuf.dwBufferSize;
	ptNew->dwUsedSize = tBuf.dwUsedSize;
	ptNew->dwRunsOffset = 0;
	*pptTrans = ptNew;
	return TRUE;
}

BOOL __stdcall STransCombineMasks(TRANS *ptTrans1, TRANS *ptTrans2, int nX, int nY, DWORD dwFlags, TRANS **pptTrans)
{
	int anTable[2][2][2];
	int anRuns[2][2];
	BYTE abOut[2];
	TRANSCURSOR atRuns[2];
	TRANS *ptNew;
	TRANSBUF tBuf;
	TRANSCURSOR tOut;
	DWORD dwFlag0;
	DWORD dwFlag1;
	int nPart1;
	int nPart2;
	int nTake;
	int nOut;
	int nRow;
	int nSkip;
	int nCount;
	int nWidth;
	int nRun;
	BOOL fEnded2;

	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(ptTrans1 != NULL);
	VALIDATE(ptTrans2 != NULL);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	dwFlag0 = dwFlags & 1;
	dwFlag1 = dwFlags >> 1 & 1;
	for (nPart1 = 0; nPart1 <= 1; nPart1++)
		for (nOut = 0; nOut <= 1; nOut++)
			if (dwFlag0)
			{
				anTable[nPart1][nOut][dwFlag1 != 0] = nPart1 == nOut;
				anTable[nPart1][nOut][dwFlag1 == 0] = nOut == 1;
			}
			else
			{
				anTable[nPart1][nOut][dwFlag1 != 0] = nOut == 0;
				anTable[nPart1][nOut][dwFlag1 == 0] = nPart1 == nOut;
			}

	atRuns[0].pb = ptTrans1->pbData + ptTrans1->dwRunsOffset;
	atRuns[1].pb = ptTrans2->pbData + ptTrans2->dwRunsOffset;
	if (nY < 0)
	{
		nSkip = -nY;
		do
			while (*atRuns[1].pw++)
				;
		while (--nSkip);
	}
	STransTakeBuffer(&tBuf);
	tOut.pb = tBuf.pbData;
	for (nRow = 0; nRow < (int)ptTrans1->dwHeight; nRow++)
	{
		STransGrowBuffer(&tBuf, ptTrans1->dwWidth * 2 + 2, &tOut.pb, NULL);

		if (nRow < nY || nRow > nY + (int)ptTrans2->dwHeight - 1)
		{
			if (dwFlag0 == dwFlag1)
			{
				do
					tBuf.dwUsedSize += 2;
				while ((*tOut.pw++ = *atRuns[0].pw++) != 0);
			}
			else
			{
				for (nWidth = (int)ptTrans1->dwWidth; nWidth; nWidth -= nRun)
				{
					nRun = nWidth > 252 ? 252 : nWidth;
					*tOut.pb++ = 0;
					*tOut.pb++ = (BYTE)nRun;
					tBuf.dwUsedSize += 2;
				}
				*tOut.pw++ = 0;
				tBuf.dwUsedSize += 2;
				while (*atRuns[0].pw++)
					;
			}
		}
		else
		{
			anRuns[0][0] = 0;
			anRuns[0][1] = 0;
			anRuns[1][0] = 0;
			anRuns[1][1] = nX < 0 ? 0 : nX;
			fEnded2 = FALSE;
			if (nX < 0)
			{
				nCount = -nX;
				while (nCount)
				{
					anRuns[1][0] = *atRuns[1].pb++;
					anRuns[1][1] = *atRuns[1].pb++;
					if (!anRuns[1][0] && !anRuns[1][1])
					{
						anRuns[1][1] = 2147483647;
						fEnded2 = TRUE;
						break;
					}
					for (nPart2 = 0; nPart2 < 2; nPart2++)
					{
						nTake = nCount < anRuns[1][nPart2] ? nCount : anRuns[1][nPart2];
						anRuns[1][nPart2] -= nTake;
						nCount -= nTake;
					}
				}
			}
			for (;;)
			{
				anRuns[0][0] = *atRuns[0].pb++;
				anRuns[0][1] = *atRuns[0].pb++;
				if (!anRuns[0][0] && !anRuns[0][1])
					break;
				for (nPart1 = 0; nPart1 < 2; nPart1++)
					while (anRuns[0][nPart1])
					{
						if (!anRuns[1][0] && !anRuns[1][1])
						{
							anRuns[1][0] = *atRuns[1].pb++;
							anRuns[1][1] = *atRuns[1].pb++;
							if (!anRuns[1][0] && !anRuns[1][1])
							{
								anRuns[1][1] = 2147483647;
								fEnded2 = TRUE;
							}
						}
						abOut[0] = 0;
						abOut[1] = 0;
						for (nOut = 0; nOut <= 1; nOut++)
						{
							nCount = 0;
							if (anTable[nPart1][nOut][0])
								nCount = anRuns[1][0];
							if (anTable[nPart1][nOut][1] && (anTable[nPart1][nOut][0] || !anRuns[1][0]))
								nCount += anRuns[1][1];
							if (nCount >= anRuns[0][nPart1])
								nCount = anRuns[0][nPart1];
							abOut[nOut] = (BYTE)nCount;
							anRuns[0][nPart1] -= nCount;
							for (nPart2 = 0; nPart2 < 2; nPart2++)
								if (anTable[nPart2])
								{
									nTake = nCount < anRuns[1][nPart2] ? nCount : anRuns[1][nPart2];
									anRuns[1][nPart2] -= nTake;
									nCount -= nTake;
								}
						}
						if (*(WORD *)abOut)
						{
							*tOut.pw++ = *(WORD *)abOut;
							tBuf.dwUsedSize += 2;
						}
					}
			}
			*tOut.pw++ = 0;
			tBuf.dwUsedSize += 2;
			if (!fEnded2)
				while (*atRuns[1].pw++)
					;
		}
	}
	ptNew = STransNew(ptTrans1);
	ptNew->pbData = tBuf.pbData;
	ptNew->dwBufferSize = tBuf.dwBufferSize;
	ptNew->dwUsedSize = tBuf.dwUsedSize;
	ptNew->dwRunsOffset = 0;
	*pptTrans = ptNew;
	return TRUE;
}

BOOL __stdcall STransIsPixelInMask(TRANS *ptTrans, int nX, int nY)
{
	const BYTE *pbRuns;
	const WORD *pwRuns;
	BYTE bCopy;
	BYTE bSkip;

	VALIDATEBEGIN;
	VALIDATE(ptTrans);
	VALIDATEEND;
	if (nX < 0 || nY < 0 || nX >= (int)ptTrans->dwWidth || nY >= (int)ptTrans->dwHeight)
		return FALSE;
	pwRuns = (const WORD *)(ptTrans->pbData + ptTrans->dwRunsOffset);
	while (nY--)
	{
		while (*pwRuns++)
			;
	}
	pbRuns = (const BYTE *)pwRuns;
	for (;;)
	{
		bCopy = *pbRuns++;
		bSkip = *pbRuns++;
		if (!bCopy && !bSkip)
			return FALSE;
		if ((int)bCopy > nX)
			return TRUE;
		nX -= bCopy;
		if ((int)bSkip > nX)
			return FALSE;
		nX -= bSkip;
	}
}

BOOL __stdcall STransLoad(const char *pszName, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	BYTE *pbBits;
	DWORD dwWidth;
	DWORD dwHeight;

	if (pptTrans)
		*pptTrans = NULL;
	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(*pszName);
	VALIDATE(pptTrans != NULL);
	VALIDATEEND;
	dwWidth = 0;
	dwHeight = 0;
	if (!SBmpLoadImage(pszName, NULL, NULL, 0, &dwWidth, &dwHeight, NULL))
		return FALSE;
#line 1241
	pbBits = (BYTE *)SMemAlloc(dwHeight * dwWidth, D2_THIS_FILE, __LINE__, 0);
	if (!SBmpLoadImage(pszName, NULL, pbBits, dwHeight * dwWidth, NULL, NULL, NULL))
		return FALSE;
	STransCreate(pbBits, (int)dwWidth, (int)dwHeight, 8, prcArea, dwColorKey, pptTrans);
#line 1255
	SMemFree(pbBits, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}

BOOL __stdcall STransLoadInclusive(const char *pszName, const RECT *prcArea, DWORD dwColorKey, TRANS **pptTrans)
{
	RECT rcArea;

	if (prcArea)
	{
		rcArea.left = prcArea->left;
		rcArea.top = prcArea->top;
		rcArea.right = prcArea->right + 1;
		rcArea.bottom = prcArea->bottom + 1;
		prcArea = &rcArea;
	}
	return STransLoad(pszName, prcArea, dwColorKey, pptTrans);
}

BOOL __stdcall STransSetDirtyArrayInfo(int nScreenWidth, int nScreenHeight, int nCellWidth, int nCellHeight)
{
	int nRow;
	int nOffset;

	if (sgpnTransDirtyRows)
	{
#line 1288
		SMemFree(sgpnTransDirtyRows, D2_THIS_FILE, __LINE__, 0);
		sgpnTransDirtyRows = NULL;
	}
	if (!STransCalcLogTwo(nCellWidth, &sgdwTransCellShiftX))
		return FALSE;
	if (!STransCalcLogTwo(nCellHeight, &sgdwTransCellShiftY))
		return FALSE;
	sgnTransCellWidth = nCellWidth;
	sgnTransCellHeight = nCellHeight;
	sgtTransCells.cx = ((1 << sgdwTransCellShiftX) + nScreenWidth - 1) >> sgdwTransCellShiftX;
	sgtTransCells.cy = ((1 << sgdwTransCellShiftY) + nScreenHeight - 1) >> sgdwTransCellShiftY;
#line 1303
	sgpnTransDirtyRows = (int *)SMemAlloc(sgtTransCells.cy * sizeof(int), D2_THIS_FILE, __LINE__, 0);
	nOffset = 0;
	for (nRow = 0; nRow < sgtTransCells.cy; nRow++)
	{
		sgpnTransDirtyRows[nRow] = nOffset;
		nOffset += sgtTransCells.cx;
	}
	return TRUE;
}

BOOL __fastcall STransCalcLogTwo(int nValue, DWORD *pdwLog2)
{
	int nPower;
	DWORD dwLog2;

	nPower = 1;
	dwLog2 = 0;
	if (nValue > nPower)
	{
		do
		{
			nPower <<= 1;
			dwLog2++;
		}
		while (nPower < nValue);
	}
	*pdwLog2 = dwLog2;
	return nPower == nValue;
}

BOOL __stdcall STransUpdateDirtyArray(BYTE *pbDirty, BYTE bMask, int nX, int nY, TRANS *ptTrans, DWORD dwReserved)
{
	BYTE *pbCell;
	int nRight;
	int nBottom;
	int nCount;

	VALIDATEBEGIN;
	VALIDATE(pbDirty != NULL);
	VALIDATE(bMask != 0);
	VALIDATE(ptTrans != NULL);
	VALIDATEEND;
	if (!sgpnTransDirtyRows || (int)ptTrans->dwWidth <= 0 || (int)ptTrans->dwHeight <= 0 || dwReserved)
		return FALSE;
	nRight = (ptTrans->tBounds.right + nX) >> sgdwTransCellShiftX;
	nBottom = (ptTrans->tBounds.bottom + nY) >> sgdwTransCellShiftY;
	nX = (ptTrans->tBounds.left + nX) >> sgdwTransCellShiftX;
	nY = (ptTrans->tBounds.top + nY) >> sgdwTransCellShiftY;
	for (; nY < nBottom; nY++)
	{
		pbCell = sgpnTransDirtyRows[nY] + pbDirty + nX;
		if (nX < nRight)
		{
			nCount = nRight - nX;
			do { *pbCell++ |= bMask; } while (--nCount);
		}
	}
	return TRUE;
}
