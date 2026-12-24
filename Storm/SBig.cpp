#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SBig.cpp"
#include "Storm.h"
#include "StormTpl.h"

#define SBIGASSERT(x)		__assume(x)

struct BIGBUFFER : TSGrowableArray<unsigned int>
{
	DWORD	dwFirstLimb;

	BIGBUFFER()
	{
		dwFirstLimb = 0;
	}
	void GrowLimb(DWORD dwLimb)
	{
		GrowTo(dwFirstLimb + dwLimb, TRUE);
	}
	UINT &operator[](DWORD dwLimb)
	{
		GrowLimb(dwLimb);
		return TSGrowableArray<unsigned int>::operator[](dwFirstLimb + dwLimb);
	}
	DWORD Length() const
	{
		return m_count - dwFirstLimb;
	}
	void SetFirstLimb(DWORD dwLimb)
	{
		dwFirstLimb = dwLimb;
		if (dwFirstLimb)
			GrowTo(dwFirstLimb - 1, TRUE);
	}
	void SetLength(DWORD dwLength)
	{
		SetCount(dwFirstLimb + dwLength);
	}
	void Trim()
	{
		for (;;)
		{
			if (!(Count() - dwFirstLimb))
				break;
			if (*Top())
				break;
			SetCount(Count() - 1);
		}
	}
};

struct BIGSTACK
{
	BIGBUFFER	atNumbers[16];
	DWORD		dwNumUsed;

	BIGSTACK()
	{
		dwNumUsed = 0;
	}

	BIGBUFFER *Alloc(DWORD *pdwCount)
	{
		if (pdwCount)
			(*pdwCount)++;
		return &atNumbers[dwNumUsed++];
	}
	BIGBUFFER *AllocChecked(DWORD *pdwCount)
	{
		SBIGASSERT(dwNumUsed < 16);
		if (pdwCount)
			(*pdwCount)++;
		return &atNumbers[dwNumUsed++];
	}
	void Free(DWORD dwCount)
	{
		SBIGASSERT(dwCount <= dwNumUsed);
		dwNumUsed -= dwCount;
	}
	BIGBUFFER *Work(BIGBUFFER *ptDest, BOOL fShared)
	{
		return fShared ? Alloc(NULL) : ptDest;
	}
	void CopyBack(BIGBUFFER *ptDest, BIGBUFFER *ptWork)
	{
		if (ptDest != ptWork)
		{
			*ptDest = *ptWork;
			Free(1);
		}
	}
};

struct BIGBYTES : TSGrowableArray<unsigned char>
{
};

struct SBIGACC
{
	unsigned __int64	qwSum;
	DWORD SBigCarry(unsigned __int64 qwValue);
};

struct BIGDATA
{
	BIGBUFFER	tNumber;
	BIGSTACK	tStack;
	BIGBYTES	tBytes;

	BIGBUFFER &Number() { return tNumber; }
	BIGSTACK &Stack() { return tStack; }
	BIGBYTES &Bytes() { return tBytes; }
};

#define SBIG_TAG_UINT	STORM_TYPENAME(unsigned int)
#define SBIG_TAG_UCHAR	STORM_TYPENAME(unsigned char)
#define SBIG_TAG_CHAR	STORM_TYPENAME(char)
#define SBIG_TAG_LINE	(-2)

#define SBIG_BASE		((unsigned __int64)0x100000000)
#define SBIG_HIGHMASK	((unsigned __int64)0xFFFFFFFF << 32)

static const DWORD sgadwBigPrimes[171] =
{
	3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103,
	107, 109, 113, 127, 131, 137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211,
	223, 227, 229, 233, 239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311, 313, 317, 331,
	337, 347, 349, 353, 359, 367, 373, 379, 383, 389, 397, 401, 409, 419, 421, 431, 433, 439, 443, 449,
	457, 461, 463, 467, 479, 487, 491, 499, 503, 509, 521, 523, 541, 547, 557, 563, 569, 571, 577, 587,
	593, 599, 601, 607, 613, 617, 619, 631, 641, 643, 647, 653, 659, 661, 673, 677, 683, 691, 701, 709,
	719, 727, 733, 739, 743, 751, 757, 761, 769, 773, 787, 797, 809, 811, 821, 823, 827, 829, 839, 853,
	857, 859, 863, 877, 881, 883, 887, 907, 911, 919, 929, 937, 941, 947, 953, 967, 971, 977, 983, 991,
	997, 1009, 1013, 1019, 1021
};

static const DWORD sgadwBigWitness[1] =
{
	2
};

#define SBIG_NUMPRIMES		171
#define SBIG_NUMSTRONG		6
#define SBIG_NUMWITNESS		1

static const BYTE sgabBigRandSeed[8] =
{
	181, 59, 18, 31, 229, 85, 154, 21
};

static const BYTE sgabBigRandMult[8] =
{
	80, 70, 0, 0, 105, 144, 0, 0
};

static inline void SBigSetCount(BIGBUFFER *ptArray, DWORD dwCount)
{
	ptArray->SetCount(dwCount);
}

static inline void SBigSetCountRC(BIGBUFFER *ptArray, DWORD dwCount)
{
	ptArray->SetCount(dwCount);
}

static inline void SBigArrayConstruct(UINT *pdwElement, const UINT *pdwSource)
{
	if (pdwElement)
		*pdwElement = *pdwSource;
}

static inline void SBigArrayCopyInline(BIGBUFFER *ptArray, DWORD dwCount, const UINT *pdwSource)
{
	DWORD dwIndex;

	ptArray->m_alloc = dwCount;
	if (ptArray->m_data || dwCount)
		ptArray->m_data = (UINT *)SMemReAlloc(ptArray->m_data, dwCount * sizeof(DWORD), SBIG_TAG_UINT, SBIG_TAG_LINE, 0);
	for (dwIndex = 0; dwIndex < dwCount; dwIndex++)
		SBigArrayConstruct(&ptArray->m_data[dwIndex], pdwSource++);
	ptArray->m_count = dwCount;
}

static inline BOOL SBigIsEither(const BIGBUFFER *ptBig, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	return ptBig == ptA || ptBig == ptB;
}

static inline BOOL SBigUsed(const BIGBUFFER *ptBig, DWORD dwLimb)
{
	return ptBig->dwFirstLimb + dwLimb < ptBig->Count();
}

static inline DWORD SBigGet(const BIGBUFFER *ptBig, DWORD dwLimb)
{
	return SBigUsed(ptBig, dwLimb) ? ptBig->m_data[ptBig->dwFirstLimb + dwLimb] : 0;
}

static inline DWORD SBigLowSigned(unsigned __int64 &qwValue, unsigned __int64 qwAdd)
{
	DWORD dwLow;

	qwValue += qwAdd;
	dwLow = (DWORD)qwValue;
	qwValue >>= 32;
	if (qwValue >= 2147483648)
		qwValue |= SBIG_HIGHMASK;
	return dwLow;
}

static inline unsigned __int64 SBigShiftIn(unsigned __int64 qwHigh, DWORD dwLow)
{
	return qwHigh * SBIG_BASE + dwLow;
}

static inline void SBigPut(BIGBUFFER *ptBig, DWORD dwLimb, DWORD dwValue)
{
	(*ptBig)[dwLimb] = dwValue;
}

static inline void SBigBytesAddOne(BIGBYTES *ptArray, BYTE bValue)
{
	*ptArray->AddEmpty() = bValue;
}

void __fastcall SBigBufferAdd(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB);

void __stdcall SBigAdd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferAdd(&ptDest->Number(), &ptA->Number(), &ptB->Number());
}

void __fastcall SBigBufferAdd(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	unsigned __int64 qwCarry;
	DWORD dwLimb;
	DWORD dwValue;

	qwCarry = 0;
	for (dwLimb = 0; qwCarry || SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
	{
		qwCarry += (unsigned __int64)SBigGet(ptA, dwLimb) + SBigGet(ptB, dwLimb);
		dwValue = (DWORD)qwCarry;
		qwCarry >>= 32;
		SBigPut(ptDest, dwLimb, dwValue);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

void __fastcall SBigBufferAnd(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB);

void __stdcall SBigAnd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferAnd(&ptDest->Number(), &ptA->Number(), &ptB->Number());
}

void __fastcall SBigBufferAnd(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	DWORD dwLimb;
	DWORD dwA;
	DWORD dwB;

	for (dwLimb = 0; SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
	{
		dwA = SBigGet(ptA, dwLimb);
		dwB = SBigGet(ptB, dwLimb);
		SBigPut(ptDest, dwLimb, dwB & dwA);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

int __fastcall SBigBufferCompare(const BIGBUFFER *ptA, const BIGBUFFER *ptB);

int __stdcall SBigCompare(BIGDATA *ptA, BIGDATA *ptB)
{
	return SBigBufferCompare(&ptA->Number(), &ptB->Number());
}

int __fastcall SBigBufferCompare(const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	DWORD dwLimb;
	int nResult;

	nResult = 0;
	for (dwLimb = 0; SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
		if (SBigGet(ptA, dwLimb) != SBigGet(ptB, dwLimb))
			nResult = SBigGet(ptA, dwLimb) > SBigGet(ptB, dwLimb) ? 1 : -1;
	return nResult;
}

void __stdcall SBigCopy(BIGDATA *ptDest, BIGDATA *ptSource)
{
	if (ptDest != ptSource)
		SBigArrayCopyInline(&ptDest->Number(), ptSource->Number().m_count, ptSource->Number().m_data);
	ptDest->Number().m_chunk = ptSource->Number().m_chunk;
	ptDest->Number().dwFirstLimb = ptSource->Number().dwFirstLimb;
}

void __fastcall SBigSubtractSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwValue);

void __stdcall SBigDec(BIGDATA *ptDest, BIGDATA *ptSource)
{
	SBigSubtractSmall(&ptDest->Number(), &ptSource->Number(), 1);
}

void __fastcall SBigSubtractSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwValue)
{
	unsigned __int64 qwCarry;
	DWORD dwLimb;
	DWORD dwResult;

	qwCarry = ~(unsigned __int64)dwValue + 1;
	for (dwLimb = 0; SBigUsed(ptSource, dwLimb); dwLimb++)
	{
		qwCarry += SBigGet(ptSource, dwLimb);
		dwResult = (DWORD)qwCarry;
		qwCarry >>= 32;
		if (qwCarry >= 2147483648)
			qwCarry |= SBIG_HIGHMASK;
		SBigPut(ptDest, dwLimb, dwResult);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

void __stdcall SBigDel(BIGDATA *ptBig)
{
	delete ptBig;
}

void __fastcall SBigBufferDiv(BIGBUFFER *ptQuot, BIGBUFFER *ptRem, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGSTACK *ptStack);

void __stdcall SBigDiv(BIGDATA *ptQuot, BIGDATA *ptA, BIGDATA *ptB)
{
	DWORD dwCount;
	BIGBUFFER *ptRem;

	dwCount = 0;
	ptRem = ptQuot->Stack().Alloc(&dwCount);
	SBigBufferDiv(&ptQuot->Number(), ptRem, &ptA->Number(), &ptB->Number(), &ptQuot->Stack());
	ptQuot->Stack().Free(dwCount);
}

void __fastcall SBigDivSmall(BIGBUFFER *ptQuot, UINT *pdwRem, const BIGBUFFER *ptA, unsigned __int64 qwDivisor);
DWORD __fastcall SBigHighBit(const BIGBUFFER *ptBig);
void __fastcall SBigMulSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptA, unsigned __int64 qwValue);
void __fastcall SBigBufferSetZero(BIGBUFFER *ptBig);
void __fastcall SBigBufferShl(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwBits);
void __fastcall SBigBufferShr(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwBits);
void __fastcall SBigBufferSubtract(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB);

void __fastcall SBigBufferDiv(BIGBUFFER *ptQuot, BIGBUFFER *ptRem, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGSTACK *ptStack)
{
	DWORD dwCount;
	DWORD dwLenA;
	DWORD dwLenB;
	DWORD dwTop;
	DWORD dwShift;
	DWORD dwDigit;
	BIGBUFFER *ptWork;
	BIGBUFFER *ptDivisor;
	BIGBUFFER *ptProduct;

	ptA->Trim();
	ptB->Trim();
	dwLenA = ptA->Count() - ptA->dwFirstLimb;
	dwLenB = ptB->Count() - ptB->dwFirstLimb;
	if (dwLenB > dwLenA)
	{
		*ptRem = *ptA;
		SBigBufferSetZero(ptQuot);
		return;
	}
	if (dwLenB <= 1)
	{
		SBigDivSmall(ptQuot, &(*ptRem)[0], ptA, SBigGet(ptB, 0));
		ptRem->SetLength(1);
		return;
	}
	dwCount = 0;
	ptWork = ptStack->AllocChecked(&dwCount);
	ptDivisor = ptStack->AllocChecked(&dwCount);
	ptProduct = ptStack->AllocChecked(&dwCount);
	dwShift = 31 - (SBigHighBit(ptB) & 31);
	SBigBufferShl(ptWork, ptA, dwShift);
	SBigBufferShl(ptDivisor, ptB, dwShift);
	dwTop = (*ptDivisor)[dwLenB - 1] + 1;
	dwDigit = dwLenA - dwLenB + 1;
	ptQuot->SetLength(dwDigit);
	while (dwDigit--)
	{
		ptQuot->SetFirstLimb(dwDigit);
		ptWork->SetFirstLimb(dwDigit);
		if (!dwTop)
			(*ptQuot)[0] = (*ptWork)[dwLenB];
		else
			(*ptQuot)[0] = (DWORD)(((unsigned __int64)(*ptWork)[dwLenB] * SBIG_BASE + (*ptWork)[dwLenB - 1]) / dwTop);
		if ((*ptQuot)[0])
		{
			SBigMulSmall(ptProduct, ptDivisor, (*ptQuot)[0]);
			SBigBufferSubtract(ptWork, ptWork, ptProduct);
		}
		while ((*ptWork)[dwLenB] || SBigBufferCompare(ptWork, ptDivisor) >= 0)
		{
			(*ptQuot)[0]++;
			SBigBufferSubtract(ptWork, ptWork, ptDivisor);
		}
	}
	SBigBufferShr(ptRem, ptWork, dwShift);
	ptRem->Trim();
	ptStack->Free(dwCount);
}

void __fastcall SBigDivSmall(BIGBUFFER *ptQuot, UINT *pdwRem, const BIGBUFFER *ptA, unsigned __int64 qwDivisor)
{
	unsigned __int64 qwRem;
	DWORD dwLimb;

	ptQuot->SetLength(ptA->Length());
	dwLimb = ptA->Length();
	qwRem = 0;
	while (dwLimb--)
	{
		qwRem = SBigShiftIn(qwRem, SBigGet(ptA, dwLimb));
		(*ptQuot)[dwLimb] = (DWORD)(qwRem / qwDivisor);
		qwRem %= qwDivisor;
	}
	ptQuot->Trim();
	*pdwRem = (DWORD)qwRem;
}

DWORD __fastcall SBigHighBit(const BIGBUFFER *ptBig)
{
	DWORD dwLimb;
	DWORD dwMask;
	DWORD dwBit;
	DWORD dwLength;

	dwLength = ptBig->m_count - ptBig->dwFirstLimb;
	for (dwLimb = dwLength; dwLimb--; )
	{
		if (!SBigGet(ptBig, dwLimb))
			continue;
		dwMask = 0x80000000;
		dwBit = 31;
		do
		{
			if (dwMask & SBigGet(ptBig, dwLimb))
				return dwLimb * 32 + dwBit;
			dwMask >>= 1;
		}
		while (dwBit--);
	}
	return 0;
}

void __fastcall SBigMulSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptA, unsigned __int64 qwValue)
{
	unsigned __int64 qwCarry;
	DWORD dwLimb;
	DWORD dwValue;

	qwCarry = 0;
	for (dwLimb = 0; qwCarry || SBigUsed(ptA, dwLimb); dwLimb++)
	{
		qwCarry += SBigGet(ptA, dwLimb) * qwValue;
		dwValue = (DWORD)qwCarry;
		qwCarry >>= 32;
		SBigPut(ptDest, dwLimb, dwValue);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

void __fastcall SBigBufferSetZero(BIGBUFFER *ptBig)
{
	SBigSetCount(ptBig, ptBig->dwFirstLimb);
}

void __fastcall SBigBufferShl(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwBits)
{
	DWORD dwWords;
	DWORD dwShift;
	DWORD dwCount;
	DWORD dwLimb;
	DWORD dwValue;

	dwWords = dwBits >> 5;
	dwShift = dwBits & 31;
	dwCount = ptSource->m_count - ptSource->dwFirstLimb + dwWords + 1;
	dwLimb = dwCount;
	while (dwLimb--)
	{
		dwValue = 0;
		if (dwLimb >= dwWords)
			dwValue = SBigGet(ptSource, dwLimb - dwWords) << dwShift;
		if (dwLimb > dwWords && dwShift)
			dwValue += SBigGet(ptSource, dwLimb - dwWords - 1) >> (32 - dwShift);
		(*ptDest)[dwLimb] = dwValue;
	}
	ptDest->SetLength(dwCount);
	ptDest->Trim();
}

void __fastcall SBigBufferShr(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwBits)
{
	DWORD dwWords;
	DWORD dwShift;
	DWORD dwLimb;
	DWORD dwValue;

	dwWords = dwBits >> 5;
	dwShift = dwBits & 31;
	for (dwLimb = 0; SBigUsed(ptSource, dwLimb + dwWords); dwLimb++)
	{
		dwValue = SBigGet(ptSource, dwLimb + dwWords) >> dwShift;
		if (dwShift)
			dwValue += SBigGet(ptSource, dwLimb + dwWords + 1) << (32 - dwShift);
		SBigPut(ptDest, dwLimb, dwValue);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

void __fastcall SBigBufferSubtract(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	unsigned __int64 qwCarry;
	DWORD dwLimb;
	DWORD dwResult;

	qwCarry = 0;
	for (dwLimb = 0; SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
	{
		dwResult = SBigLowSigned(qwCarry, (unsigned __int64)SBigGet(ptA, dwLimb) - SBigGet(ptB, dwLimb));
		SBigPut(ptDest, dwLimb, dwResult);
	}
	ptDest->SetLength(dwLimb);
}

void __fastcall SBigBufferFindPrime(BIGBUFFER *ptDest, DWORD dwBits, BIGBUFFER *ptSeed, BIGBUFFER *ptExponent, BIGSTACK *ptStack);

void __stdcall SBigFindPrime(BIGDATA *ptDest, DWORD dwBits, BIGDATA *ptSeed, BIGDATA *ptExponent)
{
	SBigBufferFindPrime(&ptDest->Number(), dwBits, &ptSeed->Number(), &ptExponent->Number(), &ptDest->Stack());
}

void __fastcall SBigBufferSetPowerOfTwo(BIGBUFFER *ptBig, DWORD dwBit);
void __fastcall SBigAddSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwValue);
void __fastcall SBigBufferGcd(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGSTACK *ptStack);
BOOL __fastcall SBigBufferIsEven(const BIGBUFFER *ptBig);
BOOL __fastcall SBigBufferIsOne(BIGBUFFER *ptBig);
BOOL __fastcall SBigBufferIsPrime(BIGBUFFER *ptBig, BIGSTACK *ptStack);

void __fastcall SBigBufferFindPrime(BIGBUFFER *ptDest, DWORD dwBits, BIGBUFFER *ptSeed, BIGBUFFER *ptExponent, BIGSTACK *ptStack)
{
	DWORD dwCount;
	BIGBUFFER *ptStep;
	BIGBUFFER *ptLimit;
	BIGBUFFER *ptWork;

	dwCount = 0;
	ptStep = ptStack->Alloc(&dwCount);
	ptLimit = ptStack->Alloc(&dwCount);
	ptWork = ptStack->Alloc(&dwCount);
	SBigBufferSetPowerOfTwo(ptStep, dwBits - 2);
	SBigBufferSetPowerOfTwo(ptLimit, dwBits - 1);
	SBigBufferAdd(ptLimit, ptLimit, ptStep);
	SBigBufferDiv(ptWork, ptDest, ptSeed, ptStep, ptStack);
	SBigBufferAdd(ptDest, ptDest, ptLimit);
	if (SBigBufferIsEven(ptDest))
		SBigAddSmall(ptDest, ptDest, 1);
	SBigBufferAdd(ptLimit, ptLimit, ptStep);
	SBigSubtractSmall(ptLimit, ptLimit, 2);
	for (;;)
	{
		if (SBigBufferIsPrime(ptDest, ptStack))
		{
			if (SBigBufferIsOne(ptExponent))
				break;
			SBigSubtractSmall(ptWork, ptDest, 1);
			SBigBufferGcd(ptWork, ptWork, ptExponent, ptStack);
			if (SBigBufferIsOne(ptWork))
				break;
		}
		SBigAddSmall(ptDest, ptDest, 2);
		if (SBigBufferCompare(ptDest, ptLimit) > 0)
			SBigBufferSubtract(ptDest, ptDest, ptStep);
	}
	ptStack->Free(dwCount);
}

void __fastcall SBigAddSmall(BIGBUFFER *ptDest, const BIGBUFFER *ptSource, DWORD dwValue)
{
	unsigned __int64 qwCarry;
	DWORD dwLimb;
	DWORD dwLow;

	qwCarry = dwValue;
	for (dwLimb = 0; qwCarry || SBigUsed(ptSource, dwLimb); dwLimb++)
	{
		qwCarry += SBigGet(ptSource, dwLimb);
		dwLow = (DWORD)qwCarry;
		qwCarry >>= 32;
		SBigPut(ptDest, dwLimb, dwLow);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

BOOL __fastcall SBigBufferIsZero(BIGBUFFER *ptBig);

void __fastcall SBigBufferGcd(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGSTACK *ptStack)
{
	DWORD dwCount;
	BIGBUFFER *ptRem;
	BIGBUFFER *ptOther;

	dwCount = 0;
	ptRem = ptStack->Alloc(&dwCount);
	ptOther = ptStack->Alloc(&dwCount);
	if (SBigBufferCompare(ptA, ptB) > 0)
	{
		*ptDest = *ptA;
		*ptOther = *ptB;
	}
	else
	{
		*ptDest = *ptB;
		*ptOther = *ptA;
	}
	while (!SBigBufferIsZero(ptOther))
	{
		SBigBufferDiv(ptDest, ptRem, ptDest, ptOther, ptStack);
		*ptDest = *ptOther;
		*ptOther = *ptRem;
	}
	ptStack->Free(dwCount);
}

BOOL __fastcall SBigBufferIsEven(const BIGBUFFER *ptBig)
{
	if (ptBig->m_count - ptBig->dwFirstLimb && (SBigGet(ptBig, 0) & 1))
		return FALSE;
	return TRUE;
}

BOOL __fastcall SBigBufferIsOne(BIGBUFFER *ptBig)
{
	ptBig->Trim();
	return ptBig->Count() - ptBig->dwFirstLimb == 1 && SBigGet(ptBig, 0) == 1;
}

DWORD __fastcall SBigLowBit(const BIGBUFFER *ptBig);
void __fastcall SBigBufferMulMod(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGBUFFER *ptMod, BIGSTACK *ptStack);
void __fastcall SBigBufferPowMod(BIGBUFFER *ptDest, BIGBUFFER *ptBase, BIGBUFFER *ptExponent, BIGBUFFER *ptMod, BIGSTACK *ptStack);
void __fastcall SBigSetUnsigned(BIGBUFFER *ptBig, DWORD dwValue);

static inline DWORD SBigCopyLowBit(BIGBUFFER *ptDest, const BIGBUFFER *ptSource)
{
	*ptDest = *ptSource;
	return SBigLowBit(ptDest);
}

BOOL __fastcall SBigBufferIsPrime(BIGBUFFER *ptBig, BIGSTACK *ptStack)
{
	DWORD dwCount;
	BOOL fPrime;
	DWORD i;
	unsigned __int64 qwPrime;
	DWORD dwShift;
	DWORD dwSquare;
	BIGBUFFER *ptLess;
	BIGBUFFER *ptOdd;
	BIGBUFFER *ptWork;
	BIGBUFFER *ptBase;

	dwCount = 0;
	ptLess = ptStack->Alloc(&dwCount);
	ptOdd = ptStack->Alloc(&dwCount);
	ptWork = ptStack->Alloc(&dwCount);
	ptBase = ptStack->Alloc(&dwCount);
	fPrime = TRUE;
	ptBig->Trim();
	if (SBigBufferIsZero(ptBig))
		fPrime = FALSE;
	else if (!(SBigGet(ptBig, 0) & 1))
		fPrime = FALSE;
	for (i = 0; fPrime && i < SBIG_NUMPRIMES; i++)
	{
		qwPrime = sgadwBigPrimes[i];
		if (qwPrime < SBIG_BASE)
		{
			UINT dwRem;
			SBigDivSmall(ptWork, &dwRem, ptBig, qwPrime);
			if (!dwRem && !SBigBufferIsOne(ptWork))
				fPrime = FALSE;
		}
		else
		{
			SBigSetUnsigned(ptBase, (DWORD)qwPrime);
			SBigBufferDiv(ptWork, ptOdd, ptBig, ptBase, ptStack);
			if (SBigBufferIsZero(ptOdd) && !SBigBufferIsOne(ptWork))
				fPrime = FALSE;
		}
	}
	SBigSubtractSmall(ptLess, ptBig, 1);
	dwShift = SBigCopyLowBit(ptOdd, ptLess);
	if (dwShift)
		SBigBufferShr(ptOdd, ptOdd, dwShift);
	for (i = 0; fPrime && i < SBIG_NUMSTRONG; i++)
	{
		SBigSetUnsigned(ptBase, sgadwBigPrimes[i]);
		if (SBigBufferCompare(ptBase, ptBig) >= 0)
			break;
		SBigBufferPowMod(ptWork, ptBase, ptOdd, ptBig, ptStack);
		if (SBigBufferIsOne(ptWork))
			continue;
		dwSquare = 0;
		while (SBigBufferCompare(ptWork, ptLess))
		{
			if (++dwSquare == dwShift)
			{
				fPrime = FALSE;
				break;
			}
			SBigBufferMulMod(ptWork, ptWork, ptWork, ptBig, ptStack);
			if (SBigBufferIsOne(ptWork))
			{
				fPrime = FALSE;
				break;
			}
		}
	}
	for (i = 0; fPrime && i < SBIG_NUMWITNESS; i++)
	{
		SBigSetUnsigned(ptBase, sgadwBigWitness[i]);
		SBigBufferPowMod(ptWork, ptBase, ptBig, ptBig, ptStack);
		if (SBigBufferCompare(ptWork, ptBase))
			fPrime = FALSE;
	}
	ptStack->Free(dwCount);
	return fPrime;
}

BOOL __fastcall SBigBufferIsZero(BIGBUFFER *ptBig)
{
	ptBig->Trim();
	return ptBig->Count() - ptBig->dwFirstLimb == 0;
}

DWORD __fastcall SBigLowBit(const BIGBUFFER *ptBig)
{
	DWORD dwLimb;
	DWORD dwMask;
	DWORD dwBit;

	for (dwLimb = 0; dwLimb < ptBig->m_count - ptBig->dwFirstLimb; dwLimb++)
	{
		if (!SBigGet(ptBig, dwLimb))
			continue;
		for (dwMask = 1, dwBit = 0; dwBit < 32; dwBit++, dwMask <<= 1)
			if (dwMask & SBigGet(ptBig, dwLimb))
				return dwLimb * 32 + dwBit;
	}
	return 0;
}

void __fastcall SBigBufferMul(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB, BIGSTACK *ptStack);

void __fastcall SBigBufferMulMod(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptB, BIGBUFFER *ptMod, BIGSTACK *ptStack)
{
	DWORD dwCount;
	BIGBUFFER *ptProduct;

	dwCount = 0;
	ptProduct = ptStack->Alloc(&dwCount);
	SBigBufferMul(ptProduct, ptA, ptB, ptStack);
	SBigBufferDiv(ptProduct, ptDest, ptProduct, ptMod, ptStack);
	ptStack->Free(dwCount);
}

void __fastcall SBigBufferMul(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB, BIGSTACK *ptStack)
{
	BIGBUFFER *ptWork;
	DWORD dwA;
	DWORD dwB;
	DWORD dwLimbA;
	DWORD dwLimbB;
	DWORD dwIndex;
	DWORD dwValue;
	unsigned __int64 qwCarry;

	ptWork = ptStack->Work(ptDest, SBigIsEither(ptDest, ptA, ptB));
	SBIGASSERT(ptStack->dwNumUsed <= 16);
	ptWork->SetLength(0);
	for (dwLimbA = 0; SBigUsed(ptA, dwLimbA); dwLimbA++)
	{
		qwCarry = 0;
		for (dwLimbB = 0; SBigUsed(ptB, dwLimbB); dwLimbB++)
		{
			dwA = SBigGet(ptA, dwLimbA);
			dwB = SBigGet(ptB, dwLimbB);
			dwIndex = dwLimbA + dwLimbB;
			qwCarry += (unsigned __int64)dwB * dwA + (*ptWork)[dwIndex];
			dwValue = (DWORD)qwCarry;
			qwCarry >>= 32;
			(*ptWork)[dwIndex] = dwValue;
		}
		(*ptWork)[dwLimbA + dwLimbB] = (DWORD)qwCarry;
	}
	ptStack->CopyBack(ptDest, ptWork);
}

void __fastcall SBigBufferSetOne(BIGBUFFER *ptBig);
void __fastcall SBigBufferSquare(BIGBUFFER *ptDest, const BIGBUFFER *ptA, BIGSTACK *ptStack);

void __fastcall SBigBufferPowMod(BIGBUFFER *ptDest, BIGBUFFER *ptBase, BIGBUFFER *ptExponent, BIGBUFFER *ptMod, BIGSTACK *ptStack)
{
	DWORD dwCount;
	DWORD dwLimb;
	DWORD dwValue;
	DWORD dwBits;
	DWORD dwBit;
	BIGBUFFER *ptQuot;
	BIGBUFFER *ptSquare;
	BIGBUFFER *ptCube;
	BIGBUFFER *ptResult;
	BIGBUFFER *aptPower[3];

	ptExponent->Trim();
	if (!(ptExponent->Count() - ptExponent->dwFirstLimb))
	{
		SBigBufferSetOne(ptDest);
		return;
	}
	dwCount = 0;
	ptQuot = ptStack->Alloc(&dwCount);
	ptSquare = ptStack->Alloc(&dwCount);
	ptCube = ptStack->Alloc(&dwCount);
	ptResult = ptStack->Work(ptDest, ptDest == ptBase || ptDest == ptExponent || ptDest == ptMod);
	SBigBufferMulMod(ptSquare, ptBase, ptBase, ptMod, ptStack);
	SBigBufferMulMod(ptCube, ptSquare, ptBase, ptMod, ptStack);
	aptPower[0] = ptBase;
	aptPower[1] = ptSquare;
	aptPower[2] = ptCube;
	SBigBufferSetOne(ptResult);
	dwLimb = ptExponent->Count() - ptExponent->dwFirstLimb;
	while (dwLimb--)
	{
		dwValue = SBigGet(ptExponent, dwLimb);
		dwBits = 32;
		if (dwLimb + 1 == ptExponent->Count() - ptExponent->dwFirstLimb && !(dwValue & 0xC0000000))
		{
			do
			{
				dwValue <<= 2;
				dwBits -= 2;
			}
			while (!(dwValue & 0xC0000000));
		}
		for (dwBit = 0; dwBit < dwBits; dwBit += 2)
		{
			SBigBufferSquare(ptResult, ptResult, ptStack);
			SBigBufferDiv(ptQuot, ptResult, ptResult, ptMod, ptStack);
			SBigBufferSquare(ptResult, ptResult, ptStack);
			SBigBufferDiv(ptQuot, ptResult, ptResult, ptMod, ptStack);
			if (dwValue & 0xC0000000)
				SBigBufferMulMod(ptResult, ptResult, aptPower[(dwValue >> 30) - 1], ptMod, ptStack);
			dwValue <<= 2;
		}
	}
	ptStack->CopyBack(ptDest, ptResult);
	ptStack->Free(dwCount);
}

void __fastcall SBigBufferSetPowerOfTwo(BIGBUFFER *ptBig, DWORD dwBit)
{
	DWORD dwWords;
	DWORD dwLimb;

	dwLimb = 0;
	dwWords = dwBit >> 5;
	for (; dwLimb < dwWords; dwLimb++)
		(*ptBig)[dwLimb] = 0;
	(*ptBig)[dwLimb++] = 1 << (dwBit & 31);
	ptBig->SetLength(dwLimb);
}

void __fastcall SBigBufferSetOne(BIGBUFFER *ptBig)
{
	ptBig->SetLength(1);
	(*ptBig)[0] = 1;
}

void __fastcall SBigBufferSquare(BIGBUFFER *ptDest, const BIGBUFFER *ptA, BIGSTACK *ptStack)
{
	BIGBUFFER *ptWork;
	DWORD dwLimb;
	DWORD dwOther;
	DWORD dwIndex;
	UINT *pdwLimb;
	DWORD dwResult;
	unsigned __int64 qwProduct;
	unsigned __int64 qwSum;

	ptWork = ptStack->Work(ptDest, SBigIsEither(ptDest, ptA, ptA));
	ptWork->SetLength(0);
	for (dwLimb = 0; SBigUsed(ptA, dwLimb); dwLimb++)
	{
		unsigned __int64 qwAcc;

		qwAcc = 0;
		dwOther = 0;
		do
		{
			qwProduct = (unsigned __int64)SBigGet(ptA, dwLimb) * SBigGet(ptA, dwOther);
			dwIndex = dwLimb + dwOther;
			qwSum = (*ptWork)[dwIndex] + qwProduct;
			if (dwOther < dwLimb)
				qwAcc += qwProduct;
			pdwLimb = &(*ptWork)[dwIndex];
			*pdwLimb = ((SBIGACC *)&qwAcc)->SBigCarry(qwSum);
			dwOther++;
		}
		while (dwOther <= dwLimb);
		dwResult = (DWORD)qwAcc;
		qwAcc >>= 32;
		(*ptWork)[dwLimb + dwOther] = dwResult;
	}
	ptStack->CopyBack(ptDest, ptWork);
}

DWORD SBIGACC::SBigCarry(unsigned __int64 qwValue)
{
	unsigned __int64 *pqwAcc = &qwSum;
	int nOverflow;
	DWORD dwResult;

	*pqwAcc += qwValue;
	nOverflow = *pqwAcc < qwValue ? 1 : 0;
	dwResult = (DWORD)*pqwAcc;
	*pqwAcc >>= 32;
	*pqwAcc += (__int64)nOverflow * SBIG_BASE;
	return dwResult;
}

void __fastcall SBigSetUnsigned(BIGBUFFER *ptBig, DWORD dwValue)
{
	SBigPut(ptBig, 0, dwValue);
	SBigSetCount(ptBig, ptBig->dwFirstLimb + 1);
}

void __fastcall SBigBufferFromBinary(BIGBUFFER *ptBig, const BYTE *pbData, DWORD dwBytes);

void __stdcall SBigFromBinary(BIGDATA *ptBig, const BYTE *pbData, DWORD dwBytes)
{
	SBigBufferFromBinary(&ptBig->Number(), pbData, dwBytes);
}

void __fastcall SBigBufferFromBinary(BIGBUFFER *ptBig, const BYTE *pbData, DWORD dwBytes)
{
	DWORD dwByte;
	DWORD dwLimb;
	DWORD dwShift;
	DWORD dwOld;
	DWORD dwValue;

	SBigSetCountRC(ptBig, ptBig->dwFirstLimb);
	for (dwByte = 0; dwByte < dwBytes; dwByte++)
	{
		dwLimb = dwByte >> 2;
		dwShift = dwByte & 3;
		dwValue = pbData[dwByte];
		if (dwShift)
		{
			dwOld = (*ptBig)[dwLimb];
		}
		else
			dwOld = 0;
		(*ptBig)[dwLimb] = (dwValue << (dwShift * 8)) + dwOld;
	}
}

static void __fastcall SBigBufferFromStr(BIGBUFFER *ptBig, const char *pszString);

void __stdcall SBigFromStr(BIGDATA *ptBig, const char *pszString)
{
	SBigBufferFromStr(&ptBig->Number(), pszString);
}

static void __fastcall SBigBufferFromStr(BIGBUFFER *ptBig, const char *pszString)
{
	SBigBufferSetZero(ptBig);
	while (*pszString)
	{
		SBigMulSmall(ptBig, ptBig, 10);
		SBigAddSmall(ptBig, ptBig, (DWORD)(*pszString++ - '0'));
	}
}

static void __fastcall SBigBufferFromStuffed(BIGBUFFER *ptBig, const BYTE *pbData, DWORD dwBytes, DWORD *pdwUsed);
void __fastcall SBigStuffedLength(const BYTE *pbData, DWORD dwBytes, DWORD *pdwStart, DWORD *pdwLength);

void __stdcall SBigFromStuffed(BIGDATA *ptBig, const BYTE *pbData, DWORD dwBytes, DWORD *pdwUsed)
{
	SBigBufferFromStuffed(&ptBig->Number(), pbData, dwBytes, pdwUsed);
}

static void __fastcall SBigBufferFromStuffed(BIGBUFFER *ptBig, const BYTE *pbData, DWORD dwBytes, DWORD *pdwUsed)
{
	DWORD dwStart;
	DWORD dwLength;

	SBigStuffedLength(pbData, dwBytes, &dwStart, &dwLength);
	SBigBufferFromBinary(ptBig, pbData + dwStart, dwLength);
	if (pdwUsed)
		*pdwUsed = dwStart + dwLength;
}

void __fastcall SBigStuffedLength(const BYTE *pbData, DWORD dwBytes, DWORD *pdwStart, DWORD *pdwLength)
{
	DWORD dwDigit;

	*pdwLength = 0;
	*pdwStart = 0;
	while (*pdwStart < dwBytes)
	{
		dwDigit = pbData[(*pdwStart)++];
		if (dwDigit == 255)
			break;
		*pdwLength = *pdwLength * 255 + dwDigit;
	}
	*pdwLength = (*pdwLength < dwBytes - *pdwStart) ? *pdwLength : dwBytes - *pdwStart;
}

void __stdcall SBigFromUnsigned(BIGDATA *ptBig, DWORD dwValue)
{
	SBigSetUnsigned(&ptBig->Number(), dwValue);
}

void __stdcall SBigGcd(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferGcd(&ptDest->Number(), &ptA->Number(), &ptB->Number(), &ptDest->Stack());
}

void __stdcall SBigInc(BIGDATA *ptDest, BIGDATA *ptSource)
{
	SBigAddSmall(&ptDest->Number(), &ptSource->Number(), 1);
}

void __fastcall SBigBufferInvMod(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptMod, BIGSTACK *ptStack);

void __stdcall SBigInvMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptMod)
{
	SBigBufferInvMod(&ptDest->Number(), &ptA->Number(), &ptMod->Number(), &ptDest->Stack());
}

void __fastcall SBigBufferInvMod(BIGBUFFER *ptDest, BIGBUFFER *ptA, BIGBUFFER *ptMod, BIGSTACK *ptStack)
{
	DWORD dwCount;
	int nSign;
	BIGBUFFER *ptPrev;
	BIGBUFFER *ptDividend;
	BIGBUFFER *ptDivisor;
	BIGBUFFER *ptQuot;
	BIGBUFFER *ptRem;

	dwCount = 0;
	ptPrev = ptStack->Alloc(&dwCount);
	ptDividend = ptStack->Alloc(&dwCount);
	ptDivisor = ptStack->Alloc(&dwCount);
	ptQuot = ptStack->Alloc(&dwCount);
	ptRem = ptStack->Alloc(&dwCount);
	*ptDividend = *ptA;
	*ptDivisor = *ptMod;
	SBigBufferSetOne(ptDest);
	SBigBufferSetZero(ptPrev);
	nSign = 1;
	while (!SBigBufferIsZero(ptDivisor))
	{
		SBigBufferDiv(ptQuot, ptRem, ptDividend, ptDivisor, ptStack);
		SBigBufferMul(ptQuot, ptQuot, ptPrev, ptStack);
		SBigBufferAdd(ptQuot, ptDest, ptQuot);
		*ptDest = *ptPrev;
		*ptPrev = *ptQuot;
		*ptDividend = *ptDivisor;
		*ptDivisor = *ptRem;
		nSign = -nSign;
	}
	if (nSign < 0)
		SBigBufferSubtract(ptDest, ptMod, ptDest);
	ptStack->Free(dwCount);
}

BOOL __stdcall SBigIsEven(BIGDATA *ptBig)
{
	return SBigBufferIsEven(&ptBig->Number());
}

BOOL __fastcall SBigBufferIsOdd(BIGBUFFER *ptBig);

BOOL __stdcall SBigIsOdd(BIGDATA *ptBig)
{
	return SBigBufferIsOdd(&ptBig->Number());
}

BOOL __fastcall SBigBufferIsOdd(BIGBUFFER *ptBig)
{
	ptBig->Trim();
	if (ptBig->Count() - ptBig->dwFirstLimb >= 1 && (SBigGet(ptBig, 0) & 1))
		return TRUE;
	return FALSE;
}

BOOL __stdcall SBigIsOne(BIGDATA *ptBig)
{
	return SBigBufferIsOne(&ptBig->Number());
}

BOOL __stdcall SBigIsPrime(BIGDATA *ptBig)
{
	return SBigBufferIsPrime(&ptBig->Number(), &ptBig->Stack());
}

BOOL __stdcall SBigIsZero(BIGDATA *ptBig)
{
	return SBigBufferIsZero(&ptBig->Number());
}

void __stdcall SBigMod(BIGDATA *ptRem, BIGDATA *ptA, BIGDATA *ptB)
{
	DWORD dwCount;
	BIGBUFFER *ptQuot;

	dwCount = 0;
	ptQuot = ptRem->Stack().Alloc(&dwCount);
	SBigBufferDiv(ptQuot, &ptRem->Number(), &ptA->Number(), &ptB->Number(), &ptRem->Stack());
	ptRem->Stack().Free(dwCount);
}

void __stdcall SBigMul(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferMul(&ptDest->Number(), &ptA->Number(), &ptB->Number(), &ptDest->Stack());
}

void __stdcall SBigMulMod(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB, BIGDATA *ptMod)
{
	SBigBufferMulMod(&ptDest->Number(), &ptA->Number(), &ptB->Number(), &ptMod->Number(), &ptDest->Stack());
}

void __stdcall SBigNew(BIGDATA **pptBig)
{
#line 1305
	*pptBig = new (SMemAlloc(sizeof(BIGDATA), D2_THIS_FILE, __LINE__, 0)) BIGDATA;
}

void __fastcall SBigBufferNot(BIGBUFFER *ptDest, const BIGBUFFER *ptSource);

void __stdcall SBigNot(BIGDATA *ptDest, BIGDATA *ptSource)
{
	SBigBufferNot(&ptDest->Number(), &ptSource->Number());
}

void __fastcall SBigBufferNot(BIGBUFFER *ptDest, const BIGBUFFER *ptSource)
{
	DWORD dwLimb;

	for (dwLimb = 0; SBigUsed(ptSource, dwLimb); dwLimb++)
		SBigPut(ptDest, dwLimb, ~SBigGet(ptSource, dwLimb));
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

void __fastcall SBigBufferOr(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB);

void __stdcall SBigOr(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferOr(&ptDest->Number(), &ptA->Number(), &ptB->Number());
}

void __fastcall SBigBufferOr(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	DWORD dwLimb;
	DWORD dwA;
	DWORD dwB;

	for (dwLimb = 0; SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
	{
		dwA = SBigGet(ptA, dwLimb);
		dwB = SBigGet(ptB, dwLimb);
		SBigPut(ptDest, dwLimb, dwB | dwA);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}

static void __fastcall SBigBufferPow(BIGBUFFER *ptDest, BIGBUFFER *ptBase, DWORD dwExponent, BIGSTACK *ptStack);

void __stdcall SBigPow(BIGDATA *ptDest, BIGDATA *ptBase, DWORD dwExponent)
{
	SBigBufferPow(&ptDest->Number(), &ptBase->Number(), dwExponent, &ptDest->Stack());
}

static void __fastcall SBigBufferPow(BIGBUFFER *ptDest, BIGBUFFER *ptBase, DWORD dwExponent, BIGSTACK *ptStack)
{
	DWORD dwBit;
	BIGBUFFER *ptWork;

	dwBit = dwExponent;
	while (dwBit & (dwBit - 1))
		dwBit &= dwBit - 1;
	ptWork = ptDest == ptBase ? ptStack->AllocChecked(NULL) : ptDest;
	*ptWork = *ptBase;
	while (dwBit > 1)
	{
		SBigBufferMul(ptWork, ptWork, ptWork, ptStack);
		dwBit >>= 1;
		if (dwExponent & dwBit)
			SBigBufferMul(ptWork, ptWork, ptBase, ptStack);
	}
	ptStack->CopyBack(ptDest, ptWork);
}

void __stdcall SBigPowMod(BIGDATA *ptDest, BIGDATA *ptBase, BIGDATA *ptExponent, BIGDATA *ptMod)
{
	SBigBufferPowMod(&ptDest->Number(), &ptBase->Number(), &ptExponent->Number(), &ptMod->Number(), &ptDest->Stack());
}

void __fastcall SBigBufferRand(BIGBUFFER *ptDest, BIGBUFFER *ptMod, BIGBUFFER *ptState, BIGSTACK *ptStack);

void __stdcall SBigRand(BIGDATA *ptDest, BIGDATA *ptMod, BIGDATA *ptState)
{
	SBigBufferRand(&ptDest->Number(), &ptMod->Number(), &ptState->Number(), &ptDest->Stack());
}

void __fastcall SBigBufferRand(BIGBUFFER *ptDest, BIGBUFFER *ptMod, BIGBUFFER *ptState, BIGSTACK *ptStack)
{
	DWORD dwCount;
	DWORD dwByte;
	DWORD i;
	DWORD dwRound;
	BOOL fShort;
	BIGBUFFER *ptMult;
	BIGBUFFER *ptHigh;
	BIGBUFFER *ptWork;
	BIGBUFFER *ptSeed;

	dwCount = 0;
	ptMult = ptStack->Alloc(&dwCount);
	ptHigh = ptStack->Alloc(&dwCount);
	ptWork = ptStack->Work(ptDest, SBigIsEither(ptDest, ptMod, ptState));
	ptSeed = ptStack->Work(ptState, ptState == ptMod);
	ptSeed->Trim();
	fShort = ptSeed->Count() - ptSeed->dwFirstLimb < 2;
	ptSeed->SetLength(2);
	if (fShort)
		for (dwByte = 0; dwByte < 8; dwByte++)
			((BYTE *)&(*ptSeed)[0])[dwByte] = sgabBigRandSeed[dwByte];
	ptMult->SetLength(2);
	for (i = 0; i < 8; i++)
		((BYTE *)&(*ptMult)[0])[i] = sgabBigRandMult[i];
	ptMod->Trim();
	ptWork->SetLength(0);
	for (dwRound = 0; dwRound < (((ptMod->Count() - ptMod->dwFirstLimb) * 32) + 31) / 32; dwRound++)
	{
		SBigBufferMul(ptSeed, ptSeed, ptMult, ptStack);
		SBigBufferShr(ptHigh, ptSeed, 16);
		SBigBufferAdd(ptSeed, ptHigh, ptSeed);
		ptSeed->SetLength(2);
		SBigBufferShl(ptWork, ptWork, 32);
		SBigBufferAdd(ptWork, ptWork, ptSeed);
		SBigBufferShr(ptHigh, ptSeed, 32);
		SBigBufferAdd(ptWork, ptWork, ptHigh);
	}
	SBigBufferDiv(ptHigh, ptWork, ptWork, ptMod, ptStack);
	ptStack->CopyBack(ptState, ptSeed);
	ptStack->CopyBack(ptDest, ptWork);
	ptStack->Free(dwCount);
}

void __stdcall SBigSetPowerOfTwo(BIGDATA *ptBig, DWORD dwBit)
{
	SBigBufferSetPowerOfTwo(&ptBig->Number(), dwBit);
}

void __stdcall SBigSetOne(BIGDATA *ptBig)
{
	SBigBufferSetOne(&ptBig->Number());
}

void __stdcall SBigSetZero(BIGDATA *ptBig)
{
	SBigBufferSetZero(&ptBig->Number());
}

void __stdcall SBigShl(BIGDATA *ptDest, BIGDATA *ptSource, DWORD dwBits)
{
	SBigBufferShl(&ptDest->Number(), &ptSource->Number(), dwBits);
}

void __stdcall SBigShr(BIGDATA *ptDest, BIGDATA *ptSource, DWORD dwBits)
{
	SBigBufferShr(&ptDest->Number(), &ptSource->Number(), dwBits);
}

void __stdcall SBigSquare(BIGDATA *ptDest, BIGDATA *ptA)
{
	SBigBufferSquare(&ptDest->Number(), &ptA->Number(), &ptDest->Stack());
}

void __stdcall SBigSubtract(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferSubtract(&ptDest->Number(), &ptA->Number(), &ptB->Number());
}

void __fastcall SBigToBinary(BIGBYTES *ptBytes, const BIGBUFFER *ptBig);

void __stdcall SBigToBinaryArray(BIGDATA *ptBig, BIGBYTES *ptOut, BOOL fAppend)
{
	SBigToBinary(&ptBig->Bytes(), &ptBig->Number());
	if (fAppend)
		ptOut->Add(ptBig->Bytes().Count(), ptBig->Bytes().Ptr());
	else
		ptOut->Set(ptBig->Bytes().Count(), ptBig->Bytes().Ptr());
}

void __fastcall SBigAppendBinary(BIGBYTES *ptBytes, const BIGBUFFER *ptBig);

void __fastcall SBigToBinary(BIGBYTES *ptBytes, const BIGBUFFER *ptBig)
{
	ptBytes->SetCount(0);
	SBigAppendBinary(ptBytes, ptBig);
}

void __fastcall SBigAppendBinary(BIGBYTES *ptBytes, const BIGBUFFER *ptBig)
{
	DWORD dwByte;
	DWORD dwLimb;
	DWORD dwShift;
	DWORD dwValue;
	BYTE *pbElement;

	for (dwByte = 0; dwByte < (ptBig->m_count - ptBig->dwFirstLimb) * 4; dwByte++)
	{
		dwLimb = dwByte / 4;
		dwShift = dwByte % 4;
		dwValue = SBigGet(ptBig, dwLimb) >> (dwShift * 8);
		if (!dwValue && dwLimb + 1 >= ptBig->m_count - ptBig->dwFirstLimb)
			continue;
		pbElement = ptBytes->AddEmpty();
		*pbElement = (BYTE)dwValue;
	}
}

void __stdcall SBigToBinaryBuffer(BIGDATA *ptBig, BYTE *pbOut, DWORD dwMax, DWORD *pdwBytes)
{
	DWORD dwCount;

	SBigToBinary(&ptBig->Bytes(), &ptBig->Number());
	dwCount = ptBig->Bytes().m_count >= dwMax ? dwMax : ptBig->Bytes().m_count;
	SMemCopy(pbOut, ptBig->Bytes().m_data, dwCount);
	if (pdwBytes)
		*pdwBytes = dwCount;
}

void __stdcall SBigToBinaryPtr(BIGDATA *ptBig, BYTE **ppbData, DWORD *pdwBytes)
{
	SBigToBinary(&ptBig->Bytes(), &ptBig->Number());
	*ppbData = ptBig->Bytes().m_data;
	if (pdwBytes)
		*pdwBytes = ptBig->Bytes().m_count;
}

void __fastcall SBigToStr(BIGBYTES *ptBytes, const BIGBUFFER *ptBig, BIGSTACK *ptStack);

void __stdcall SBigToStrArray(BIGDATA *ptBig, TSGrowableArray<char> *ptOut, BOOL fAppend)
{
	SBigToStr(&ptBig->Bytes(), &ptBig->Number(), &ptBig->Stack());
	if (fAppend)
		ptOut->Add(ptBig->Bytes().Count(), (const char *)ptBig->Bytes().Ptr());
	else
		ptOut->Set(ptBig->Bytes().Count(), (const char *)ptBig->Bytes().Ptr());
}

int __fastcall SBigCompareSmall(BIGBUFFER *ptBig, DWORD dwValue);

static inline void SBigToStrDigit(BIGBYTES *ptBytes, BIGBUFFER *ptWork)
{
	UINT dwRem;
	BYTE bDigit;

	SBigDivSmall(ptWork, &dwRem, ptWork, 10);
	bDigit = (BYTE)dwRem + '0';
	ptBytes->Add(1, &bDigit);
}

void __fastcall SBigToStr(BIGBYTES *ptBytes, const BIGBUFFER *ptBig, BIGSTACK *ptStack)
{
	DWORD dwCount;
	DWORD dwIndex;
	DWORD dwLength;
	BYTE *pbTail;
	BYTE bSwap;
	BIGBUFFER *ptWork;

	dwCount = 0;
	ptWork = ptStack->Alloc(&dwCount);
	*ptWork = *ptBig;
	ptBytes->SetCount(0);
	do
	{
		SBigToStrDigit(ptBytes, ptWork);
	}
	while (SBigCompareSmall(ptWork, 0));
	dwLength = ptBytes->Count();
	for (dwIndex = 0; dwIndex < dwLength >> 1; dwIndex++)
	{
		pbTail = &(*ptBytes)[dwLength - 1 - dwIndex];
		bSwap = (*ptBytes)[dwIndex];
		(*ptBytes)[dwIndex] = *pbTail;
		*pbTail = bSwap;
	}
	*ptBytes->AddEmpty() = 0;
	ptStack->Free(dwCount);
}

int __fastcall SBigCompareSmall(BIGBUFFER *ptBig, DWORD dwValue)
{
	DWORD dwLimb;

	ptBig->Trim();
	if (ptBig->Count() - ptBig->dwFirstLimb > 1)
		return 1;
	dwLimb = SBigGet(ptBig, 0);
	if (dwLimb)
		return dwValue < dwLimb ? 1 : -1;
	return 0;
}

DWORD __stdcall SBigToStrBuffer(BIGDATA *ptBig, char *pszOut, DWORD dwMax)
{
	SBigToStr(&ptBig->Bytes(), &ptBig->Number(), &ptBig->Stack());
	return SStrCopy(pszOut, (const char *)ptBig->Bytes().m_data, dwMax);
}

void __stdcall SBigToStrPtr(BIGDATA *ptBig, char **ppszOut)
{
	SBigToStr(&ptBig->Bytes(), &ptBig->Number(), &ptBig->Stack());
	*ppszOut = (char *)ptBig->Bytes().m_data;
}

static void __fastcall SBigToStuffed(BIGBYTES *ptBytes, const BIGBUFFER *ptBig);

void __stdcall SBigToStuffedArray(BIGDATA *ptBig, BIGBYTES *ptOut, BOOL fAppend)
{
	SBigToStuffed(&ptBig->Bytes(), &ptBig->Number());
	if (fAppend)
		ptOut->Add(ptBig->Bytes().Count(), ptBig->Bytes().Ptr());
	else
		ptOut->Set(ptBig->Bytes().Count(), ptBig->Bytes().Ptr());
}

void __fastcall SBigAppendLength(BIGBYTES *ptBytes, DWORD dwLength);

static void __fastcall SBigToStuffed(BIGBYTES *ptBytes, const BIGBUFFER *ptBig)
{
	SBigToBinary(ptBytes, ptBig);
	SBigAppendLength(ptBytes, ptBytes->m_count);
	SBigAppendBinary(ptBytes, ptBig);
}

void __fastcall SBigAppendLength(BIGBYTES *ptBytes, DWORD dwLength)
{
	while (dwLength)
	{
		SBigBytesAddOne(ptBytes, (BYTE)(dwLength % 255));
		dwLength /= 255;
	}
	SBigBytesAddOne(ptBytes, 255);
}

void __stdcall SBigToStuffedBuffer(BIGDATA *ptBig, BYTE *pbOut, DWORD dwMax, DWORD *pdwBytes)
{
	DWORD dwCount;

	SBigToStuffed(&ptBig->Bytes(), &ptBig->Number());
	dwCount = ptBig->Bytes().m_count >= dwMax ? dwMax : ptBig->Bytes().m_count;
	SMemCopy(pbOut, ptBig->Bytes().m_data, dwCount);
	if (pdwBytes)
		*pdwBytes = dwCount;
}

void __stdcall SBigToStuffedPtr(BIGDATA *ptBig, BYTE **ppbData, DWORD *pdwBytes)
{
	SBigToStuffed(&ptBig->Bytes(), &ptBig->Number());
	*ppbData = ptBig->Bytes().m_data;
	*pdwBytes = ptBig->Bytes().m_count;
}

void __fastcall SBigBufferToUnsigned(DWORD *pdwValue, const BIGBUFFER *ptBig);

void __stdcall SBigToUnsigned(BIGDATA *ptBig, DWORD *pdwValue)
{
	SBigBufferToUnsigned(pdwValue, &ptBig->Number());
}

void __fastcall SBigBufferToUnsigned(DWORD *pdwValue, const BIGBUFFER *ptBig)
{
	DWORD dwLimb;

	*pdwValue = 0;
	for (dwLimb = 0; ; ) { *pdwValue = SBigGet(ptBig, dwLimb);
		if (!dwLimb--) break; }

}

void __fastcall SBigBufferXor(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB);

void __stdcall SBigXor(BIGDATA *ptDest, BIGDATA *ptA, BIGDATA *ptB)
{
	SBigBufferXor(&ptDest->Number(), &ptA->Number(), &ptB->Number());
}

void __fastcall SBigBufferXor(BIGBUFFER *ptDest, const BIGBUFFER *ptA, const BIGBUFFER *ptB)
{
	DWORD dwLimb;
	DWORD dwA;
	DWORD dwB;

	for (dwLimb = 0; SBigUsed(ptA, dwLimb) || SBigUsed(ptB, dwLimb); dwLimb++)
	{
		dwA = SBigGet(ptA, dwLimb);
		dwB = SBigGet(ptB, dwLimb);
		SBigPut(ptDest, dwLimb, dwB ^ dwA);
	}
	SBigSetCount(ptDest, ptDest->dwFirstLimb + dwLimb);
}
