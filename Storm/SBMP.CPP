#define D2_THIS_FILE "C:\\D2\\3rdParty\\STORM\\SOURCE\\SBMP.CPP"
#include "Storm.h"
extern "C" void *__cdecl memset(void *, int, size_t);
#pragma intrinsic(memset)

#define BMPTYPE_BMP			1
#define BMPTYPE_PCX			2
#define BMPTYPE_TGA			3

#define STORMLINE_NAME		(-4)

#define GIFHASHSIZE			5003

#define SMEM_ZERO			8

#pragma pack(push, 1)

struct TGAHEADER
{
	BYTE	bIdLength;
	BYTE	bColorMapType;
	BYTE	bImageType;
	WORD	wColorMapStart;
	WORD	wColorMapLength;
	BYTE	bColorMapBits;
	WORD	field_08;
	WORD	field_0A;
	WORD	wWidth;
	WORD	wHeight;
	BYTE	bBitDepth;
	BYTE	bImageDescriptor;
};

struct PCXHEADER
{
	BYTE	field_00;
	BYTE	field_01;
	BYTE	field_02;
	BYTE	bBitsPerPixel;
	WORD	wXMin;
	WORD	wYMin;
	WORD	wXMax;
	WORD	wYMax;
	WORD	field_0C;
	WORD	field_0E;
	BYTE	field_10[49];
	BYTE	bPlanes;
	WORD	wLineBytes;
	BYTE	field_44[60];
};

struct GIFSCREEN
{
	BYTE	abSignature[6];
	WORD	wWidth;
	WORD	wHeight;
	BYTE	field_0A;
	BYTE	field_0B;
	BYTE	field_0C;
};

struct GIFIMAGE
{
	WORD	field_00;
	WORD	field_02;
	WORD	wWidth;
	WORD	wHeight;
	BYTE	field_08;
	BYTE	field_09;
};

#pragma pack(pop)

struct GIFLZW
{
	int		nCodeSize;
	int		nMaxCode;
	int		nFirstCodeSize;
	int		nBitBuffer;
	int		nBitCount;
	int		nPrefixCode;
	BOOL	fFirstByte;
	int		nClearCode;
	int		nEndCode;
	int		nNextCode;
	int		*pnHashCodes;
	int		*pnHashKeys;
	int		nBlockBytes;
	BYTE	abBlock[256];
};

typedef void *(__stdcall *PFNBMPALLOC)(DWORD dwBytes);

BOOL __stdcall SBmpAllocLoadImage(const char *pszName, PALETTEENTRY *pPalette, BYTE **ppbBuffer, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth, DWORD dwRequestedDepth, PFNBMPALLOC pfnAlloc);
BOOL __fastcall SBmpDecodeTga(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __fastcall SBmpCheckTgaHeader(const TGAHEADER *ptHeader);
BOOL __fastcall SBmpTgaPalette(const TGAHEADER *ptHeader, const BYTE *pbSource, DWORD dwBytes, PALETTEENTRY *pPalette);
BOOL __fastcall SBmpTgaPixels(const TGAHEADER *ptHeader, const BYTE *pbSource, int nSourceBytes, BYTE *pbDest, int nDestBytes);
BOOL __fastcall SBmpDecodeBmp(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
void __fastcall SBmpCopyRows(BYTE *pbDest, const BYTE *pbSource, DWORD dwDestSize, int nRowBytes, int nStride, int nRows);
BOOL __fastcall SBmpDecodePcx(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
void __fastcall SBmpPcxPixels(BYTE *pbDest, const BYTE *pbSource, DWORD dwDestBytes, DWORD dwSourceBytes, DWORD dwWidth, DWORD dwLineBytes, int nPlanes);
DWORD __fastcall SBmpGetType(WORD wMagic);
BOOL __fastcall SBmpLoadTga(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __fastcall SBmpLoadBmp(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __fastcall SBmpLoadPcx(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth);
BOOL __fastcall SBmpSaveTga(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth, int nStride);
BOOL __fastcall SBmpSaveBmp(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight);
BOOL __fastcall SBmpSaveGif(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight);
int __fastcall SBmpGifCompress(BYTE *pbDest, const BYTE *pbSource, DWORD dwCount);
void __fastcall SBmpGifClear(GIFLZW *ptLzw, BYTE **ppbOut);
void __fastcall SBmpGifFlush(GIFLZW *ptLzw, BYTE **ppbOut);
__inline void __fastcall SBmpGifPutCode(GIFLZW *ptLzw, BYTE **ppbOut, int nCode);
BOOL __fastcall SBmpSavePcx(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight);
void __fastcall SBmpPcxEncodeLine(BYTE **ppbOut, const BYTE **ppbIn, DWORD dwCount);
const char *__fastcall SBmpGetExtension(const char *pszName);

BOOL __stdcall SBmpAllocLoadImage(const char *pszName, PALETTEENTRY *pPalette, BYTE **ppbBuffer, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth, DWORD dwRequestedDepth, PFNBMPALLOC pfnAlloc)
{
	HANDLE hFile;
	DWORD dwFileSize;
	BYTE *pbFile;
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	int nBytes;
	BOOL fResult;

	if (ppbBuffer)
		*ppbBuffer = NULL;
	if (pdwWidth)
		*pdwWidth = 0;
	if (pdwHeight)
		*pdwHeight = 0;
	if (pdwBitDepth)
		*pdwBitDepth = 0;
	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(*pszName);
	VALIDATE(ppbBuffer != NULL);
	VALIDATEEND;
	if (!SFileOpenFile(pszName, &hFile))
		return FALSE;
	dwFileSize = SFileGetFileSize(hFile, NULL);
#line 1388
	pbFile = (BYTE *)SMemAlloc(dwFileSize, D2_THIS_FILE, __LINE__, 0);
	SFileReadFile(hFile, pbFile, dwFileSize, NULL, NULL);
	SFileCloseFile(hFile);
	fResult = FALSE;
	if (SBmpDecodeImage(0, pbFile, dwFileSize, NULL, NULL, 0, &dwWidth, &dwHeight, &dwBitDepth))
	{
		if (!dwRequestedDepth)
			dwRequestedDepth = dwBitDepth;
		if (dwRequestedDepth == dwBitDepth)
		{
			nBytes = (int)(dwWidth * dwHeight * dwRequestedDepth) / 8;
			if (pfnAlloc)
				*ppbBuffer = (BYTE *)pfnAlloc(nBytes);
			else
				*ppbBuffer = (BYTE *)SMemAlloc(nBytes, pszName, STORMLINE_NAME, 0);
			if (*ppbBuffer)
			{
				SBmpDecodeImage(0, pbFile, dwFileSize, pPalette, *ppbBuffer, nBytes, NULL, NULL, NULL);
				if (pdwWidth)
					*pdwWidth = dwWidth;
				if (pdwHeight)
					*pdwHeight = dwHeight;
				if (pdwBitDepth)
					*pdwBitDepth = dwRequestedDepth;
				fResult = TRUE;
			}
		}
	}
#line 1449
	SMemFree(pbFile, D2_THIS_FILE, __LINE__, 0);
	return fResult;
}

BOOL __stdcall SBmpDecodeImage(DWORD dwType, const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	if (pdwWidth)
		*pdwWidth = 0;
	if (pdwHeight)
		*pdwHeight = 0;
	if (pdwBitDepth)
		*pdwBitDepth = 0;
	VALIDATEBEGIN;
	VALIDATE(pbData);
	VALIDATE(dwSize);
	if (!(__nValid & ((dwDestSize || !pbDest) ? -1 : 0))) { SErrSetLastError(ERROR_INVALID_PARAMETER); return 0; } }
	if (!dwType && dwSize >= 2)
		dwType = SBmpGetType(*(const WORD *)pbData);
	switch (dwType)
	{
	case BMPTYPE_BMP:
		return SBmpDecodeBmp(pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
	case BMPTYPE_PCX:
		return SBmpDecodePcx(pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
	case BMPTYPE_TGA:
		return SBmpDecodeTga(pbData, dwSize, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
	}
	return FALSE;
}

BOOL __fastcall SBmpDecodeTga(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	const TGAHEADER *ptHeader;
	const BYTE *pbPixels;
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	int nPaletteBytes;
	int nPixelBytes;

	ptHeader = (const TGAHEADER *)pbData;
	if (dwSize < sizeof(TGAHEADER))
		return FALSE;
	if (!SBmpCheckTgaHeader(ptHeader))
		return FALSE;
	dwWidth = ptHeader->wWidth;
	dwHeight = ptHeader->wHeight;
	dwBitDepth = ptHeader->bBitDepth;
	if (ptHeader->bColorMapType)
		nPaletteBytes = (ptHeader->bColorMapBits + 7) / 8 * ptHeader->wColorMapLength;
	else
		nPaletteBytes = 0;
	if (ptHeader->bImageType >= 9)
		nPixelBytes = 1;
	else
		nPixelBytes = ((int)dwBitDepth + 7) / 8 * dwHeight * dwWidth;
	if (ptHeader->bIdLength + nPixelBytes + nPaletteBytes + sizeof(TGAHEADER) > dwSize)
		return FALSE;
	if (pdwWidth)
		*pdwWidth = dwWidth;
	if (pdwHeight)
		*pdwHeight = dwHeight;
	if (pdwBitDepth)
		*pdwBitDepth = dwBitDepth;
	if (pPalette && ptHeader->bColorMapType)
		if (!SBmpTgaPalette(ptHeader, pbData + sizeof(TGAHEADER) + ptHeader->bIdLength, nPaletteBytes, pPalette))
			return FALSE;
	if (pbDest)
	{
		pbPixels = pbData + sizeof(TGAHEADER) + ptHeader->bIdLength + nPaletteBytes;
		if (!SBmpTgaPixels(ptHeader, pbPixels, dwSize - (pbPixels - pbData), pbDest, dwDestSize))
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SBmpCheckTgaHeader(const TGAHEADER *ptHeader)
{
	if (ptHeader->bImageType != 1 && ptHeader->bImageType != 2 && ptHeader->bImageType != 9 && ptHeader->bImageType != 10)
		return FALSE;
	if ((!ptHeader->bColorMapType && ((ptHeader->bBitDepth == 24 && !(ptHeader->bImageDescriptor & 15)) || (ptHeader->bBitDepth == 32 && (ptHeader->bImageDescriptor & 15) == 8))) || (ptHeader->bColorMapType == 1 && ptHeader->bBitDepth == 8 && ptHeader->wColorMapStart + ptHeader->wColorMapLength <= 256 && (ptHeader->bColorMapBits == 24 || ptHeader->bColorMapBits == 32)))
		if (!(ptHeader->bImageDescriptor & 192)) return TRUE;
	return FALSE;
}

BOOL __fastcall SBmpTgaPalette(const TGAHEADER *ptHeader, const BYTE *pbSource, DWORD dwBytes, PALETTEENTRY *pPalette)
{
	int nEntryBytes;
	int nEntry;
	int nEnd;

	nEntryBytes = (ptHeader->bColorMapBits + 7) / 8;
	nEntry = ptHeader->wColorMapStart;
	nEnd = nEntry + ptHeader->wColorMapLength;
	if ((DWORD)((nEnd - nEntry) * nEntryBytes) != dwBytes)
		return FALSE;
	SMemZero(pPalette, nEntry * sizeof(PALETTEENTRY));
	for (; nEntry < nEnd; nEntry++)
	{
		pPalette[nEntry].peRed = pbSource[2];
		pPalette[nEntry].peGreen = pbSource[1];
		pPalette[nEntry].peBlue = pbSource[0];
		pPalette[nEntry].peFlags = nEntryBytes > 3 ? pbSource[3] : 0;
		pbSource += nEntryBytes;
	}
	SMemZero(&pPalette[nEntry], (256 - nEntry) * sizeof(PALETTEENTRY));
	return TRUE;
}

static inline void SBmpCopyPixel(BYTE *pbDest, const BYTE *pbSource, int nBytes)
{
	switch (nBytes)
	{
	case 4:
		*(DWORD *)pbDest = *(const DWORD *)pbSource;
		break;
	case 3:
		pbDest[2] = pbSource[2];
	case 2:
		pbDest[1] = pbSource[1];
	case 1:
		pbDest[0] = pbSource[0];
	}
}

BOOL __fastcall SBmpTgaPixels(const TGAHEADER *ptHeader, const BYTE *pbSource, int nSourceBytes, BYTE *pbDest, int nDestBytes)
{
	int nPixelBytes;
	int nHeight;
	int nWidth;
	int nBytes;
	BYTE fRightToLeft;
	BYTE fTopFirst;
	int nStep;
	int nRowSkip;
	BYTE *pbOut;
	const BYTE *pbEnd;
	int nPixels;
	int nColumn;
	int nRun;
	int nPacket;

	nWidth = ptHeader->wWidth;
	nHeight = ptHeader->wHeight;
	nPixelBytes = (ptHeader->bBitDepth + 7) / 8;
	pbOut = pbDest;
	nBytes = min(nDestBytes, nPixelBytes * nHeight * nWidth);
	fRightToLeft = ptHeader->bImageDescriptor & 16;
	nStep = fRightToLeft ? -nPixelBytes : nPixelBytes;
	fTopFirst = ptHeader->bImageDescriptor & 32;
	if (fTopFirst)
		nRowSkip = (nPixelBytes - nStep) * nWidth;
	else
		nRowSkip = -((nStep + nPixelBytes) * nWidth);
	if (fRightToLeft)
		pbOut = pbDest + (nWidth - 1) * nPixelBytes;
	if (!fTopFirst)
		pbOut += (nHeight - 1) * nPixelBytes * nWidth;
	switch (ptHeader->bImageType)
	{
	case 1:
	case 2:
		if (nSourceBytes < nBytes)
			return FALSE;
		if (!fRightToLeft && fTopFirst)
		{
			SMemCopy(pbOut, pbSource, nBytes);
			return TRUE;
		}
		nPixels = nBytes / nPixelBytes;
		nColumn = nWidth;
		while (nPixels--)
		{
			SBmpCopyPixel(pbOut, pbSource, nPixelBytes);
			pbOut += nStep;
			if (!--nColumn)
			{
				nColumn = nWidth;
				pbOut += nRowSkip;
			}
			pbSource += nPixelBytes;
		}
		break;
	case 9:
	case 10:
		nPixels = nBytes / nPixelBytes;
		nColumn = nWidth;
		pbEnd = pbSource + nSourceBytes;
		while (nPixels)
		{
			if (pbSource >= pbEnd)
				break;
			nPacket = *pbSource++;
			if (nPacket & 128)
			{
				nRun = min((nPacket & 127) + 1, nPixels);
				nPixels -= nRun;
				if (pbSource + nPixelBytes > pbEnd)
					return FALSE;
				while (nRun--)
				{
					SBmpCopyPixel(pbOut, pbSource, nPixelBytes);
					pbOut += nStep;
					if (!--nColumn)
					{
						nColumn = nWidth;
						pbOut += nRowSkip;
					}
				}
				pbSource += nPixelBytes;
			}
			else
			{
				nRun = min(nPacket + 1, nPixels);
				nPixels -= nRun;
				if (pbSource + nRun * nPixelBytes > pbEnd)
					return FALSE;
				while (nRun--)
				{
					SBmpCopyPixel(pbOut, pbSource, nPixelBytes);
					pbOut += nStep;
					if (!--nColumn)
					{
						nColumn = nWidth;
						pbOut += nRowSkip;
					}
					pbSource += nPixelBytes;
				}
			}
		}
		break;
	default:
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SBmpDecodeBmp(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	const BITMAPFILEHEADER *ptFile;
	const BITMAPINFOHEADER *ptInfo;
	const RGBQUAD *ptColor;
	int nEntry;
	int nRowBytes;
	int nStride; DWORD nOffset;

	ptFile = (const BITMAPFILEHEADER *)pbData;
	ptInfo = (const BITMAPINFOHEADER *)(pbData + sizeof(BITMAPFILEHEADER));
	if (pdwWidth)
		*pdwWidth = ptInfo->biWidth;
	if (pdwHeight)
		*pdwHeight = ptInfo->biHeight;
	if (pdwBitDepth)
		*pdwBitDepth = ptInfo->biBitCount;
	if (ptInfo->biBitCount <= 8 && pPalette)
	{
		ptColor = (const RGBQUAD *)(pbData + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER));
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			pPalette[nEntry].peRed = ptColor[nEntry].rgbRed;
			pPalette[nEntry].peGreen = ptColor[nEntry].rgbGreen;
			pPalette[nEntry].peBlue = ptColor[nEntry].rgbBlue;
			pPalette[nEntry].peFlags = 0;
		}
	}
	if (pbDest)
	{
		nRowBytes = (ptInfo->biWidth * ptInfo->biBitCount) >> 3; nOffset = ptFile->bfOffBits;
		nStride = nRowBytes;
		if (nRowBytes & 3)
			nStride = nRowBytes - (nRowBytes & 3) + 4;
		SBmpCopyRows(pbDest, pbData + nOffset, dwDestSize, nRowBytes, nStride, ptInfo->biHeight);
	}
	return TRUE;
}

void __fastcall SBmpCopyAlignedRows(BYTE *pbDest, const BYTE *pbSource, DWORD dwDestSize, int nRowBytes, int nRows)
{
	if (nRowBytes > 0 && nRows > 0)
		SBmpCopyRows(pbDest, pbSource, dwDestSize, nRowBytes, (nRowBytes + 3) & ~3, nRows);
}

void __fastcall SBmpCopyRows(BYTE *pbDest, const BYTE *pbSource, DWORD dwDestSize, int nRowBytes, int nStride, int nRows)
{
	BYTE *pbEnd;
	int nBytes;
	int nRow;

	VALIDATEBEGIN;
	VALIDATE(pbDest);
	VALIDATE(pbSource);
	VALIDATE(dwDestSize);
	VALIDATE(nRowBytes);
	VALIDATE(nStride);
	VALIDATE(nRows);
	VALIDATEENDVOID;
	pbSource += (nRows - 1) * nStride;
	pbEnd = pbDest + dwDestSize;
	nRow = nRows - 1;
	do
	{
		nBytes = min(nRowBytes, pbEnd - pbDest);
		if (!nBytes)
			return;
		SMemCopy(pbDest, pbSource, nBytes);
		pbDest += nBytes;
		pbSource -= nStride;
	} while (nRow--);
}

BOOL __fastcall SBmpDecodePcx(const BYTE *pbData, DWORD dwSize, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	const PCXHEADER *ptHeader;
	int nWidth;
	int nHeight;
	int nBitDepth;
	DWORD dwBytes;
	const BYTE *pbColor;
	int nEntry;

	ptHeader = (const PCXHEADER *)pbData;
	nWidth = ptHeader->wXMax - ptHeader->wXMin + 1;
	nHeight = ptHeader->wYMax - ptHeader->wYMin + 1;
	nBitDepth = ptHeader->bBitsPerPixel * ptHeader->bPlanes;
	if (pdwWidth)
		*pdwWidth = nWidth;
	if (pdwHeight)
		*pdwHeight = nHeight;
	if (pdwBitDepth)
		*pdwBitDepth = nBitDepth;
	if (pbDest)
	{
		dwBytes = (nBitDepth + 7) / 8 * nHeight * nWidth;
		if (dwDestSize < dwBytes)
			dwBytes = dwDestSize;
		SBmpPcxPixels(pbDest, pbData + sizeof(PCXHEADER), dwBytes, dwSize - (nBitDepth == 8 ? 769 : 0) - sizeof(PCXHEADER), nWidth, ptHeader->wLineBytes, ptHeader->bPlanes);
	}
	if (pPalette && nBitDepth == 8)
	{
		pbColor = pbData + dwSize - 766;
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			pPalette[nEntry].peRed = pbColor[-2];
			pPalette[nEntry].peGreen = pbColor[-1];
			pPalette[nEntry].peBlue = pbColor[0];
			pPalette[nEntry].peFlags = 0;
			pbColor += 3;
		}
	}
	return TRUE;
}

void __fastcall SBmpPcxPixels(BYTE *pbDest, const BYTE *pbSource, DWORD dwDestBytes, DWORD dwSourceBytes, DWORD dwWidth, DWORD dwLineBytes, int nPlanes)
{
	BYTE *pbDestEnd;
	const BYTE *pbSourceEnd;
	int nRowBytes;
	int nPlane;
	DWORD dwColumn;
	DWORD dwCount;
	DWORD dwPart;
	int nIndex;
	int nEnd;
	BYTE bValue;

	dwColumn = 0;
	pbDestEnd = pbDest + dwDestBytes;
	pbSourceEnd = pbSource + dwSourceBytes;
	nRowBytes = dwWidth * nPlanes;
	nPlane = nPlanes - 1;
	while (pbDest < pbDestEnd)
	{
		if (pbSource >= pbSourceEnd)
			return;
		bValue = *pbSource++;
		if (bValue >= 192)
		{
			dwCount = bValue & 63;
			if (dwCount >= (DWORD)(pbDestEnd - pbDest))
				dwCount = pbDestEnd - pbDest;
			bValue = *pbSource++;
			do
			{
				if (dwColumn >= dwWidth)
				{
					DWORD dwSkip = min(dwCount, dwLineBytes - dwColumn);
					dwColumn += dwSkip;
					if (dwColumn >= dwLineBytes)
					{
						dwColumn -= dwLineBytes;
						if (--nPlane < 0)
						{
							pbDest += nRowBytes;
							nPlane = nPlanes - 1;
						}
					}
					dwCount -= dwSkip;
					if (!dwCount)
						break;
				}
				dwPart = min(dwCount, dwWidth - dwColumn);
				switch (nPlanes)
				{
				case 1:
					memset(pbDest + dwColumn, bValue, dwPart);
					break;
				case 3:
					nIndex = dwColumn * 3 + nPlane;
					nEnd = pbDestEnd - pbDest < (int)(dwPart * 3) ? pbDestEnd - pbDest : (int)(dwPart * 3);
					for (nEnd += nIndex; nIndex < nEnd; nIndex += 3)
						pbDest[nIndex] = bValue;
					break;
				default:
					nIndex = dwColumn * nPlanes + nPlane;
					nEnd = pbDestEnd - pbDest < (int)(dwPart * nPlanes) ? pbDestEnd - pbDest : (int)(dwPart * nPlanes);
					for (nEnd += nIndex; nIndex < nEnd; nIndex += nPlanes)
						pbDest[nIndex] = bValue;
					break;
				}
				dwColumn += dwPart;
				if (dwColumn >= dwLineBytes)
				{
					dwColumn -= dwLineBytes;
					if (--nPlane < 0)
					{
						pbDest += nRowBytes;
						nPlane = nPlanes - 1;
					}
				}
			} while (dwCount -= dwPart);
		}
		else
		{
			if (dwColumn < dwWidth)
			{
				switch (nPlanes)
				{
				case 1:
					pbDest[dwColumn] = bValue;
					break;
				case 3:
					if (pbDest + dwColumn * 3 + nPlane < pbDestEnd)
						pbDest[dwColumn * 3 + nPlane] = bValue;
					break;
				default:
					if (pbDest + dwColumn * nPlanes + nPlane < pbDestEnd)
						pbDest[dwColumn * nPlanes + nPlane] = bValue;
					break;
				}
			}
			if (++dwColumn >= dwLineBytes)
			{
				dwColumn -= dwLineBytes;
				if (--nPlane < 0)
				{
					pbDest += nRowBytes;
					nPlane = nPlanes - 1;
				}
			}
		}
	}
}

DWORD __fastcall SBmpGetType(WORD wMagic)
{
	switch (wMagic)
	{
	case 19778:
		return BMPTYPE_BMP;
	case 1290:
		return BMPTYPE_PCX;
	default:
		return BMPTYPE_TGA;
	}
}

BOOL __stdcall SBmpLoadImage(const char *pszName, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	HANDLE hFile;
	DWORD dwType;
	WORD wMagic;
	BOOL fResult;

	if (pdwWidth)
		*pdwWidth = 0;
	if (pdwHeight)
		*pdwHeight = 0;
	if (pdwBitDepth)
		*pdwBitDepth = 0;
	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(*pszName);
	if (!(__nValid & ((dwDestSize != 0 || !pbDest) ? -1 : 0))) { SErrSetLastError(ERROR_INVALID_PARAMETER); return 0; } }
	if (!SFileOpenFile(pszName, &hFile))
		return FALSE;
	dwType = 0;
	if (SFileReadFile(hFile, &wMagic, sizeof(wMagic), NULL, NULL))
	{
		SFileSetFilePointer(hFile, -(LONG)sizeof(wMagic), NULL, FILE_CURRENT);
		dwType = SBmpGetType(wMagic);
	}
	fResult = FALSE;
	switch (dwType)
	{
	case BMPTYPE_BMP:
		fResult = SBmpLoadBmp(hFile, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
		break;
	case BMPTYPE_PCX:
		fResult = SBmpLoadPcx(hFile, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
		break;
	case BMPTYPE_TGA:
		fResult = SBmpLoadTga(hFile, pPalette, pbDest, dwDestSize, pdwWidth, pdwHeight, pdwBitDepth);
		break;
	}
	SFileCloseFile(hFile);
	return fResult;
}

BOOL __fastcall SBmpLoadTga(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	TGAHEADER tHeader;
	DWORD dwRead;
	BYTE abPalette[1024];
	DWORD dwWidth;
	DWORD dwHeight;
	DWORD dwBitDepth;
	int nPaletteBytes;
	int nPixelBytes;
	DWORD dwSize;
	BYTE *pbBuffer;

	if (!SFileReadFile(hFile, &tHeader, sizeof(TGAHEADER), &dwRead, NULL) || dwRead != sizeof(TGAHEADER))
		return FALSE;
	if (!SBmpCheckTgaHeader(&tHeader))
		return FALSE;
	dwWidth = tHeader.wWidth;
	dwHeight = tHeader.wHeight;
	dwBitDepth = tHeader.bBitDepth;
	if (tHeader.bColorMapType)
		nPaletteBytes = (tHeader.bColorMapBits + 7) / 8 * tHeader.wColorMapLength;
	else
		nPaletteBytes = 0;
	if (tHeader.bImageType >= 9)
		nPixelBytes = 1;
	else
		nPixelBytes = ((int)dwBitDepth + 7) / 8 * dwHeight * dwWidth;
	if (nPixelBytes + tHeader.bIdLength + nPaletteBytes + sizeof(TGAHEADER) > SFileGetFileSize(hFile, NULL))
		return FALSE;
	if (pdwWidth)
		*pdwWidth = dwWidth;
	if (pdwHeight)
		*pdwHeight = dwHeight;
	if (pdwBitDepth)
		*pdwBitDepth = dwBitDepth;
	SFileSetFilePointer(hFile, tHeader.bIdLength, NULL, FILE_CURRENT);
	if (pPalette && tHeader.bColorMapType)
	{
		SFileReadFile(hFile, abPalette, nPaletteBytes, NULL, NULL);
		if (!SBmpTgaPalette(&tHeader, abPalette, nPaletteBytes, pPalette))
			return FALSE;
	}
	if (pbDest)
	{
		dwSize = SFileGetFileSize(hFile, NULL) - sizeof(TGAHEADER) - tHeader.bIdLength - nPaletteBytes;
#line 273
		pbBuffer = (BYTE *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
		SFileReadFile(hFile, pbBuffer, dwSize, NULL, NULL);
		if (!SBmpTgaPixels(&tHeader, pbBuffer, dwSize, pbDest, dwDestSize))
		{
#line 280
			SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
			return FALSE;
		}
#line 283
		SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
	}
	return TRUE;
}

BOOL __fastcall SBmpLoadBmp(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	BITMAPINFOHEADER tInfo;
	BITMAPFILEHEADER tFile;
	RGBQUAD atColor[256];
	DWORD dwRead;
	BYTE *pbBuffer;
	int nEntry;
	int nRowBytes;
	int nStride;

	if (!SFileReadFile(hFile, &tFile, sizeof(BITMAPFILEHEADER), NULL, NULL))
		return FALSE;
	if (!SFileReadFile(hFile, &tInfo, sizeof(BITMAPINFOHEADER), NULL, NULL))
		return FALSE;
	if (pdwWidth)
		*pdwWidth = tInfo.biWidth;
	if (pdwHeight)
		*pdwHeight = tInfo.biHeight;
	if (pdwBitDepth)
		*pdwBitDepth = tInfo.biBitCount;
	if (tInfo.biBitCount > 8)
		pPalette = NULL;
	else if (pPalette)
	{
		if (!SFileReadFile(hFile, atColor, sizeof(atColor), NULL, NULL))
			return FALSE;
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			pPalette[nEntry].peRed = atColor[nEntry].rgbRed;
			pPalette[nEntry].peGreen = atColor[nEntry].rgbGreen;
			pPalette[nEntry].peBlue = atColor[nEntry].rgbBlue;
			pPalette[nEntry].peFlags = 0;
		}
	}
	if (pbDest)
	{
		SFileSetFilePointer(hFile, tFile.bfOffBits - (pPalette ? sizeof(atColor) : 0) - sizeof(BITMAPFILEHEADER) - sizeof(BITMAPINFOHEADER), NULL, FILE_CURRENT);
		dwRead = 0;
#line 486
		pbBuffer = (BYTE *)SMemAlloc(tInfo.biSizeImage, D2_THIS_FILE, __LINE__, 0);
		SFileReadFile(hFile, pbBuffer, tInfo.biSizeImage, &dwRead, NULL);
		nRowBytes = (tInfo.biBitCount * tInfo.biWidth) >> 3;
		nStride = nRowBytes;
		if (nRowBytes & 3)
			nStride = nRowBytes - (nRowBytes & 3) + 4;
		SBmpCopyRows(pbDest, pbBuffer, dwDestSize, nRowBytes, nStride, tInfo.biHeight);
#line 498
		SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
		if (dwRead < tInfo.biSizeImage)
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall SBmpLoadPcx(HANDLE hFile, PALETTEENTRY *pPalette, BYTE *pbDest, DWORD dwDestSize, DWORD *pdwWidth, DWORD *pdwHeight, DWORD *pdwBitDepth)
{
	PCXHEADER tHeader;
	BYTE abPalette[768];
	int nWidth;
	int nHeight;
	int nBitDepth;
	BOOL fPalette;
	DWORD dwSize;
	BYTE *pbBuffer;
	const BYTE *pbColor;
	int nEntry;

	if (!SFileReadFile(hFile, &tHeader, sizeof(PCXHEADER), NULL, NULL))
		return FALSE;
	nWidth = tHeader.wXMax - tHeader.wXMin + 1;
	nHeight = tHeader.wYMax - tHeader.wYMin + 1;
	nBitDepth = tHeader.bBitsPerPixel * tHeader.bPlanes;
	if (pdwWidth)
		*pdwWidth = nWidth;
	if (pdwHeight)
		*pdwHeight = nHeight;
	if (pdwBitDepth)
		*pdwBitDepth = nBitDepth;
	fPalette = pPalette && nBitDepth == 8;
	if (pbDest)
	{
		dwSize = SFileGetFileSize(hFile, NULL) - (nBitDepth == 8 ? 768 : 0);
		dwSize -= SFileSetFilePointer(hFile, 0, NULL, FILE_CURRENT);
#line 1078
		pbBuffer = (BYTE *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
		SFileReadFile(hFile, pbBuffer, dwSize, NULL, NULL);
		SBmpPcxPixels(pbDest, pbBuffer, dwDestSize, dwSize - (nBitDepth == 8), nWidth, tHeader.wLineBytes, tHeader.bPlanes);
#line 1087
		SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
	}
	else if (fPalette)
		SFileSetFilePointer(hFile, -768, NULL, FILE_END);
	if (fPalette)
	{
		SFileReadFile(hFile, abPalette, sizeof(abPalette), NULL, NULL);
		pbColor = abPalette + 2;
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			pPalette[nEntry].peRed = pbColor[-2];
			pPalette[nEntry].peGreen = pbColor[-1];
			pPalette[nEntry].peBlue = pbColor[0];
			pPalette[nEntry].peFlags = 0;
			pbColor += 3;
		}
	}
	return TRUE;
}

BOOL __stdcall SBmpSaveImage(const char *pszName, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth)
{
	return SBmpSaveImageStride(pszName, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth, 0);
}

BOOL __stdcall SBmpSaveImageStride(const char *pszName, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth, DWORD dwStride)
{
	const char *pszExt;
	HANDLE hFile;
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pszName != NULL);
	VALIDATE(*pszName);
	*__pnValid &= ((dwBitDepth != 8 || pPalette != NULL) ? -1 : 0)
		& ((pbBuffer != NULL) ? -1 : 0);
	VALIDATE(nWidth > 0);
	VALIDATE(nHeight > 0);
	VALIDATEEND;
	pszExt = SBmpGetExtension(pszName);
	if (pszExt && !_stricmp(pszExt, ".tga"))
	{
		if (dwBitDepth != 8 && dwBitDepth != 24 && dwBitDepth != 32)
			return FALSE;
	}
	else if (dwBitDepth != 8)
		return FALSE;
	if (!dwStride)
		dwStride = ((int)dwBitDepth + 7) / 8 * nWidth;
	hFile = CreateFileA(pszName, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;
	if (pszExt && !_stricmp(pszExt, ".pcx"))
		fResult = SBmpSavePcx(hFile, pPalette, pbBuffer, nWidth, nHeight);
	else if (pszExt && !_stricmp(pszExt, ".gif"))
		fResult = SBmpSaveGif(hFile, pPalette, pbBuffer, nWidth, nHeight);
	else if (pszExt && !_stricmp(pszExt, ".tga"))
		fResult = SBmpSaveTga(hFile, pPalette, pbBuffer, nWidth, nHeight, dwBitDepth, dwStride);
	else
		fResult = SBmpSaveBmp(hFile, pPalette, pbBuffer, nWidth, nHeight);
	CloseHandle(hFile);
	return fResult;
}

BOOL __fastcall SBmpSaveTga(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight, DWORD dwBitDepth, int nStride)
{
	TGAHEADER tHeader;
	DWORD dwWritten;
	BYTE abPalette[768];
	int nEntry;
	int nRowBytes;
	int nRow;
	const BYTE *pbRow;

	tHeader.bIdLength = 0;
	if (dwBitDepth == 8)
	{
		tHeader.bColorMapType = 1;
		tHeader.bImageType = 1;
		tHeader.wColorMapStart = 0;
		tHeader.wColorMapLength = 256;
		tHeader.bColorMapBits = 24;
	}
	else
	{
		tHeader.bColorMapType = 0;
		tHeader.bImageType = 2;
		tHeader.wColorMapStart = 0;
		tHeader.wColorMapLength = 0;
		tHeader.bColorMapBits = 0;
	}
	tHeader.field_08 = 0;
	tHeader.field_0A = 0;
	tHeader.wWidth = (WORD)nWidth;
	tHeader.wHeight = (WORD)nHeight;
	tHeader.bBitDepth = (BYTE)dwBitDepth;
	tHeader.bImageDescriptor = ((dwBitDepth == 32 ? 8 : 0) & 15) | 32;
	WriteFile(hFile, &tHeader, sizeof(TGAHEADER), &dwWritten, NULL);
	if (dwBitDepth == 8)
	{
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			abPalette[nEntry * 3] = pPalette[nEntry].peBlue;
			abPalette[nEntry * 3 + 1] = pPalette[nEntry].peGreen;
			abPalette[nEntry * 3 + 2] = pPalette[nEntry].peRed;
		}
		WriteFile(hFile, abPalette, sizeof(abPalette), &dwWritten, NULL);
	}
	nRowBytes = ((int)dwBitDepth + 7) / 8 * nWidth;
	if (nStride == nRowBytes)
		WriteFile(hFile, pbBuffer, nRowBytes * nHeight, &dwWritten, NULL);
	else
	{
		pbRow = pbBuffer;
		for (nRow = nHeight; nRow; nRow--)
		{
			WriteFile(hFile, pbRow, nRowBytes, &dwWritten, NULL);
			pbRow += nStride;
		}
	}
	return TRUE;
}

BOOL __fastcall SBmpSaveBmp(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight)
{
	int nEntry;
	int nStride;
	int nBytes;
	BYTE *pbData;

	{
		BITMAPFILEHEADER tFile;
		DWORD dwWritten;

		SMemZero(&tFile, sizeof(BITMAPFILEHEADER));
		tFile.bfType = 19778;
		tFile.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD);
		tFile.bfSize = nWidth * nHeight + sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) + 256 * sizeof(RGBQUAD);
		WriteFile(hFile, &tFile, sizeof(BITMAPFILEHEADER), &dwWritten, NULL);
	}
	{
		BITMAPINFOHEADER tInfo;
		DWORD dwWritten;

		SMemZero(&tInfo, sizeof(BITMAPINFOHEADER));
		tInfo.biSize = sizeof(BITMAPINFOHEADER);
		tInfo.biWidth = nWidth;
		tInfo.biHeight = nHeight;
		tInfo.biPlanes = 1;
		tInfo.biBitCount = 8;
		tInfo.biCompression = BI_RGB;
		tInfo.biSizeImage = nWidth * nHeight;
		tInfo.biClrUsed = 256;
		tInfo.biClrImportant = 256;
		WriteFile(hFile, &tInfo, sizeof(BITMAPINFOHEADER), &dwWritten, NULL);
	}
	{
		RGBQUAD atColor[256];
		DWORD dwWritten;

		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			atColor[nEntry].rgbRed = pPalette[nEntry].peRed;
			atColor[nEntry].rgbGreen = pPalette[nEntry].peGreen;
			atColor[nEntry].rgbBlue = pPalette[nEntry].peBlue;
			atColor[nEntry].rgbReserved = 0;
		}
		WriteFile(hFile, atColor, sizeof(atColor), &dwWritten, NULL);
	}
	nStride = nWidth;
	if (nWidth & 3)
		nStride = nWidth - (nWidth & 3) + 4;
	nBytes = nStride * nHeight;
	{
		DWORD dwWritten;

#line 616
		pbData = (BYTE *)SMemAlloc(nBytes, D2_THIS_FILE, __LINE__, 0);
		SBmpCopyRows(pbData, pbBuffer, nBytes, nStride, nWidth, nHeight);
		WriteFile(hFile, pbData, nBytes, &dwWritten, NULL);
#line 624
		SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
	}
	return TRUE;
}

BOOL __fastcall SBmpSaveGif(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight)
{
	DWORD dwWritten;
	BYTE abPalette[768];
	BYTE bByte;
	int nEntry;
	BYTE *pbData;
	int nBytes;

	{
		GIFSCREEN tScreen;

		tScreen.abSignature[0] = 'G';
		tScreen.abSignature[1] = 'I';
		tScreen.abSignature[2] = 'F';
		tScreen.abSignature[3] = '8';
		tScreen.abSignature[4] = '7';
		tScreen.abSignature[5] = 'a';
		tScreen.wWidth = (WORD)nWidth;
		tScreen.wHeight = (WORD)nHeight;
		tScreen.field_0A = 247;
		tScreen.field_0B = 0;
		tScreen.field_0C = 0;
		WriteFile(hFile, &tScreen, sizeof(GIFSCREEN), &dwWritten, NULL);
	}
	for (nEntry = 0; nEntry < 256; nEntry++)
	{
		abPalette[nEntry * 3] = pPalette[nEntry].peRed;
		abPalette[nEntry * 3 + 1] = pPalette[nEntry].peGreen;
		abPalette[nEntry * 3 + 2] = pPalette[nEntry].peBlue;
	}
	WriteFile(hFile, abPalette, sizeof(abPalette), &dwWritten, NULL);
	bByte = ',';
	WriteFile(hFile, &bByte, 1, &dwWritten, NULL);
	{
		GIFIMAGE tImage;

		tImage.field_00 = 0;
		tImage.field_02 = 0;
		tImage.wWidth = (WORD)nWidth;
		tImage.wHeight = (WORD)nHeight;
		tImage.field_08 = 0;
		tImage.field_09 = 8;
		WriteFile(hFile, &tImage, sizeof(GIFIMAGE), &dwWritten, NULL);
	}
#line 956
	pbData = (BYTE *)SMemAlloc(nWidth * nHeight * 2, D2_THIS_FILE, __LINE__, 0);
	nBytes = SBmpGifCompress(pbData, pbBuffer, nWidth * nHeight);
	WriteFile(hFile, pbData, nBytes, &dwWritten, NULL);
#line 962
	SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
	{
		DWORD dwTrailer;

		bByte = 0;
		WriteFile(hFile, &bByte, 1, &dwTrailer, NULL);
		bByte = ';';
		WriteFile(hFile, &bByte, 1, &dwTrailer, NULL);
	}
	return TRUE;
}

static inline void SBmpGifAddByte(GIFLZW *ptLzw, BYTE **ppbOut, int nByte)
{
	int nHash;
	int nStep;
	int nKey;

	if (ptLzw->fFirstByte)
	{
		ptLzw->nPrefixCode = nByte;
		ptLzw->fFirstByte = FALSE;
		return;
	}
	nHash = (nByte << 4) + ptLzw->nPrefixCode;
	if (nHash >= GIFHASHSIZE)
		nHash -= GIFHASHSIZE;
	nKey = ptLzw->nPrefixCode << 8 | nByte;
	if (ptLzw->pnHashCodes[nHash])
	{
		if (ptLzw->pnHashKeys[nHash] == nKey)
		{
			ptLzw->nPrefixCode = ptLzw->pnHashCodes[nHash];
			return;
		}
		if (nHash == 0)
			nStep = 1;
		else
			nStep = GIFHASHSIZE - nHash;
		for (;;)
		{
			nHash -= nStep;
			if (nHash < 0)
				nHash += GIFHASHSIZE;
			if (!ptLzw->pnHashCodes[nHash])
				break;
			if (ptLzw->pnHashKeys[nHash] == nKey)
			{
				ptLzw->nPrefixCode = ptLzw->pnHashCodes[nHash];
				return;
			}
		}
	}
	SBmpGifPutCode(ptLzw, ppbOut, ptLzw->nPrefixCode);
	if (ptLzw->nNextCode < 4096)
	{
		ptLzw->pnHashCodes[nHash] = ptLzw->nNextCode++;
		ptLzw->pnHashKeys[nHash] = nKey;
	}
	else
		SBmpGifClear(ptLzw, ppbOut);
	ptLzw->nPrefixCode = nByte;
}

int __fastcall SBmpGifCompress(BYTE *pbDest, const BYTE *pbSource, DWORD dwCount)
{
	BYTE *pbStart;
	GIFLZW tLzw;

	pbStart = pbDest;
	SMemZero(&tLzw, sizeof(GIFLZW));
	tLzw.nCodeSize = 9;
	tLzw.nFirstCodeSize = 9;
	tLzw.nMaxCode = 511;
	tLzw.nClearCode = 256;
	tLzw.nEndCode = 257;
	tLzw.nNextCode = 258;
	tLzw.fFirstByte = TRUE;
#line 860
	tLzw.pnHashCodes = (int *)SMemAlloc(GIFHASHSIZE * sizeof(int), D2_THIS_FILE, __LINE__, SMEM_ZERO);
#line 861
	tLzw.pnHashKeys = (int *)SMemAlloc(GIFHASHSIZE * sizeof(int), D2_THIS_FILE, __LINE__, SMEM_ZERO);
	SBmpGifPutCode(&tLzw, &pbDest, tLzw.nClearCode);
	while (dwCount--)
	{
		SBmpGifAddByte(&tLzw, &pbDest, *pbSource);
		pbSource++;
	}
	if (!tLzw.fFirstByte)
		SBmpGifPutCode(&tLzw, &pbDest, tLzw.nPrefixCode);
	SBmpGifPutCode(&tLzw, &pbDest, tLzw.nEndCode);
	if (tLzw.nBitCount > 0)
		tLzw.abBlock[++tLzw.nBlockBytes] = (BYTE)tLzw.nBitBuffer;
	SBmpGifFlush(&tLzw, &pbDest);
#line 888
	SMemFree(tLzw.pnHashCodes, D2_THIS_FILE, __LINE__, 0);
#line 889
	SMemFree(tLzw.pnHashKeys, D2_THIS_FILE, __LINE__, 0);
	return pbDest - pbStart;
}

void __fastcall SBmpGifClear(GIFLZW *ptLzw, BYTE **ppbOut)
{
	SMemZero(ptLzw->pnHashCodes, GIFHASHSIZE * sizeof(int));
	ptLzw->nNextCode = ptLzw->nClearCode + 2;
	SBmpGifPutCode(ptLzw, ppbOut, ptLzw->nClearCode);
	ptLzw->nCodeSize = ptLzw->nFirstCodeSize;
	ptLzw->nMaxCode = (1 << ptLzw->nFirstCodeSize) - 1;
}

void __fastcall SBmpGifFlush(GIFLZW *ptLzw, BYTE **ppbOut)
{
	if (ptLzw->nBlockBytes)
	{
		ptLzw->abBlock[0] = (BYTE)ptLzw->nBlockBytes;
		ptLzw->nBlockBytes++;
		SMemCopy(*ppbOut, ptLzw->abBlock, ptLzw->nBlockBytes);
		*ppbOut += ptLzw->nBlockBytes;
		ptLzw->nBlockBytes = 0;
	}
}

void __fastcall SBmpGifPutCode(GIFLZW *ptLzw, BYTE **ppbOut, int nCode)
{
	ptLzw->nBitBuffer |= nCode << ptLzw->nBitCount;
	ptLzw->nBitCount += ptLzw->nCodeSize;
	while (ptLzw->nBitCount >= 8)
	{
		ptLzw->abBlock[++ptLzw->nBlockBytes] = (BYTE)ptLzw->nBitBuffer;
		if (ptLzw->nBlockBytes >= 255)
			SBmpGifFlush(ptLzw, ppbOut);
		ptLzw->nBitBuffer >>= 8;
		ptLzw->nBitCount -= 8;
	}
	if (ptLzw->nNextCode > ptLzw->nMaxCode)
	{
		if (++ptLzw->nCodeSize == 12)
			ptLzw->nMaxCode = 4096;
		else
			ptLzw->nMaxCode = (1 << ptLzw->nCodeSize) - 1;
	}
}

BOOL __fastcall SBmpSavePcx(HANDLE hFile, const PALETTEENTRY *pPalette, const BYTE *pbBuffer, int nWidth, int nHeight)
{
	PCXHEADER tHeader;
	DWORD dwWritten;
	BYTE *pbData;
	int nEntry;

	SMemZero(&tHeader, sizeof(PCXHEADER));
	*(WORD *)&tHeader.field_00 = 1290;

	tHeader.field_02 = 1;
	tHeader.bBitsPerPixel = 8;
	tHeader.wXMax = (WORD)(nWidth - 1);
	tHeader.wYMax = (WORD)(nHeight - 1);
	tHeader.field_0C = 72;
	tHeader.field_0E = 72;
	tHeader.bPlanes = 1;
	tHeader.wLineBytes = (WORD)nWidth;
	{
		DWORD dwHeaderWritten;

		WriteFile(hFile, &tHeader, sizeof(PCXHEADER), &dwHeaderWritten, NULL);
	}
#line 1185
	pbData = (BYTE *)SMemAlloc(nWidth * nHeight * 2, D2_THIS_FILE, __LINE__, 0);
	{
		BYTE *pbOut;
		const BYTE *pbIn;

		pbIn = pbBuffer;
		pbOut = pbData;
		for (; nHeight > 0; nHeight--)
			SBmpPcxEncodeLine(&pbOut, &pbIn, nWidth);
		WriteFile(hFile, pbData, pbOut - pbData, &dwWritten, NULL);
	}
#line 1192
	SMemFree(pbData, D2_THIS_FILE, __LINE__, 0);
	{
		BYTE abPalette[769];

		abPalette[0] = 12;
		for (nEntry = 0; nEntry < 256; nEntry++)
		{
			abPalette[1 + nEntry * 3] = pPalette[nEntry].peRed;
			abPalette[2 + nEntry * 3] = pPalette[nEntry].peGreen;
			abPalette[3 + nEntry * 3] = pPalette[nEntry].peBlue;
		}
		WriteFile(hFile, abPalette, sizeof(abPalette), &dwWritten, NULL);
	}
	return TRUE;
}

void __fastcall SBmpPcxEncodeLine(BYTE **ppbOut, const BYTE **ppbIn, DWORD dwCount)
{
	BYTE bValue;
	int nRun;

	do
	{
		bValue = *(*ppbIn)++;
		nRun = 1;
		dwCount--;
		while (dwCount && bValue == **ppbIn && nRun < 63)
		{
			nRun++;
			dwCount--;
			(*ppbIn)++;
		}
		if (nRun > 1 || bValue >= 192)
			*(*ppbOut)++ = (BYTE)nRun | 192;
		*(*ppbOut)++ = bValue;
	} while (dwCount);
}

const char *__fastcall SBmpGetExtension(const char *pszName)
{
	const char *pszExt;

	pszExt = pszName;
	while (SStrChr(pszExt, '\\'))
		pszExt = SStrChr(pszExt, '\\') + 1;
	while (SStrChr(pszExt + 1, '.'))
		pszExt = SStrChr(pszExt + 1, '.');
	return pszExt;
}
