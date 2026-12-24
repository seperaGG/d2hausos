#define _WIN32_WINNT 1024
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SFILE.CPP"
#define CINTERFACE
#define DIRECTSOUND_VERSION 768
#include "Storm.h"
#include "StormTpl.h"

#define SFILETRACELOG	0
inline void SFILETRACE(int nLog, const char *pszFormat)
{
}

#include <ctype.h>
#include <wincrypt.h>
#include <mmsystem.h>
#include <dsound.h>

#define SFILEASSERT(x)		__assume(x)

#define SFILEFREEUSED(p)	do if (p) SMemFree(p, D2_THIS_FILE, __LINE__, 0); while (0)

struct MPQHEADER
{
	DWORD	dwMagic;
	DWORD	dwHeaderSize;
	DWORD	dwArchiveSize;
	WORD	field_0C;
	WORD	wSectorSizeShift;
	DWORD	dwHashTableOffset;
	DWORD	dwBlockTableOffset;
	DWORD	dwHashTableEntries;
	DWORD	dwBlockTableEntries;
};

struct HASHENTRY
{
	DWORD	dwHashA;
	DWORD	dwHashB;
	WORD	wLocale;
	BYTE	bPlatform;
	BYTE	field_0B;
	DWORD	dwBlockIndex;
};

struct BLOCKRECORD
{
	DWORD	dwOffset;
	DWORD	field_04;
	DWORD	dwSize;
	DWORD	dwFlags;
};

struct BLOCKENTRY : BLOCKRECORD
{
	FILETIME	ftTime;
	DWORD		dwCrc32;
};

struct ATTRIBHEADER
{
	DWORD	dwVersion;
	DWORD	dwFlags;
};

#define ATTRIB_CRC32		1
#define ATTRIB_FILETIME		2

#define SCRC_INIT			1
#define SCRC_UPDATE			2
#define SCRC_FINISH			4

#define FILECRC_OFF			1
#define FILECRC_RUNNING		2
#define FILECRC_DONE		4

#define SFILECRCSEEK(ptFile, dwPos)	\
	if ((ptFile)->fCrc && (ptFile)->dwCrcState != FILECRC_OFF && (ptFile)->dwCrcPosition != (dwPos))	\
		(ptFile)->dwCrcState = FILECRC_OFF
#define SFILECRCLOSSY(ptFile, bMethods)	\
	if ((ptFile)->fCrc && (ptFile)->dwCrcState != FILECRC_OFF && ((bMethods) & 192))	\
		(ptFile)->dwCrcState = FILECRC_OFF
#define SFILECRCADD(ptFile, pbData, dwBytes)	\
	if ((ptFile)->fCrc && (ptFile)->dwCrcState == FILECRC_RUNNING)	\
	{	\
		SCrc32((pbData), (dwBytes), &(ptFile)->dwCrc, SCRC_UPDATE);	\
		(ptFile)->dwCrcPosition += (dwBytes);	\
	}
#define SFILECRCFINISH(ptFile)	\
	if ((ptFile)->fCrc && (ptFile)->dwCrcState == FILECRC_RUNNING && (ptFile)->dwCrcPosition == (ptFile)->ptBlock->dwSize)	\
	{	\
		SCrc32(NULL, 0, &(ptFile)->dwCrc, SCRC_FINISH);	\
		(ptFile)->dwCrcState = FILECRC_DONE;	\
	}
#define SFILECRCVERIFY(ptFile)	\
	if ((ptFile)->fCrc && (ptFile)->dwCrcState == FILECRC_DONE && (ptFile)->dwCrc != (ptFile)->ptBlock->dwCrc32)	\
		SErrDisplayError(0x85100083, (ptFile)->szName, -4, NULL, FALSE, 1)

#define FILE_IMPLODE		256
#define FILE_COMPRESS		512
#define FILE_COMPRESSED		65280
#define FILE_ENCRYPTED		65536
#define FILE_FIXKEY			131072
#define FILE_EXISTS			0x80000000

struct FILEREC;

struct ARCHIVEREC : TSLinkedNode<ARCHIVEREC>
{
	char		szFileName[260];
	HANDLE		hFile;
	DWORD		dwReadMode;
	int			nPriority;
	FILEREC		*ptCacheFile;
	DWORD		dwCachePosition;
	DWORD		dwSectorSize;
	BYTE		*pbCache;
	DWORD		dwCacheBytes;
	DWORD		dwArchiveOffset;
	MPQHEADER	*ptHeader;
	BLOCKENTRY	*ptBlockTable;
	HASHENTRY	*ptHashTable;
	DWORD		dwFilePosition;
	int			nRefCount;

	~ARCHIVEREC()
	{
		if (hFile != INVALID_HANDLE_VALUE)
			CloseHandle(hFile);
#line 214
		SFILEFREEUSED(pbCache);
#line 215
		SFILEFREEUSED(ptHeader);
#line 222
		SFILEFREEUSED(ptBlockTable);
#line 223
		SFILEFREEUSED(ptHashTable);
	}
};

inline void SFileArchiveRelease(ARCHIVEREC *ptArchive)
{
	if (ptArchive != NULL)
	{
		if (--ptArchive->nRefCount == 0)
		{
			delete ptArchive;
		}
	}
}

struct EVENTREC : TSLinkedNode<EVENTREC>
{
	HANDLE		hEvent;
};

struct FILEREC : TSLinkedNode<FILEREC>
{
	char		szName[260];
	HANDLE		hFile;
	ARCHIVEREC	*ptArchive;
	BLOCKENTRY	*ptBlock;
	DWORD		dwKey;
	DWORD		dwPosition;
	DWORD		field_120;
	DWORD		dwNumSectors;
	DWORD		*pdwSectorOffsets;
	BOOL		fSectorTableLoaded;
	BOOL		fStreaming;
	BYTE		*pbReadBuffer;
	DWORD		dwBufferPosition;
	DWORD		dwBufferBytes;
	int			nRefCount;
	DWORD		dwCrc;
	BOOL		fCrc;
	DWORD		dwCrcState;
	DWORD		dwCrcPosition;

	~FILEREC()
	{
		if (hFile != INVALID_HANDLE_VALUE)
			CloseHandle(hFile);
		if (ptArchive)
			ptArchive->ptCacheFile = NULL;
#line 260
		SFILEFREEUSED(pdwSectorOffsets);
#line 261
		SFILEFREEUSED(pbReadBuffer);
		SFileArchiveRelease(ptArchive);
	}
};

extern void SFileAddRef(FILEREC *ptFile);
inline void __fastcall SFileRelease(FILEREC *ptFile);

struct AUDIOSTREAM : TSLinkedNode<AUDIOSTREAM>
{
	FILEREC		*ptFile;
	DWORD		dwWritePos;
	DWORD		dwAvgBytesPerSec;
	DWORD		dwLoop;
	DWORD		dwState;
	DWORD		dwSilenceBytes;
	DWORD		dwDataOffset;
	DWORD		dwDataSize;
	DWORD		dwStartOffset;
	DWORD		dwBytesPlayed;
	DWORD		dwBytesWritten;
	LONG		lVolume;
	LONG		lPan;
	LPDIRECTSOUNDBUFFER pDsBuffer;
	DWORD		dwBufferSize;
	BOOL		fOwnBuffer;
	BYTE		bSilence;
	BYTE		field_49[3];
	int			nRefCount;

	~AUDIOSTREAM()
	{
		SFileRelease(ptFile);
		if (pDsBuffer && fOwnBuffer)
			IDirectSoundBuffer_Release(pDsBuffer);
	}
};

static inline void SFileAudioStreamAddRef(AUDIOSTREAM *ptStream)
{
	if (ptStream)
		ptStream->nRefCount++;
}

inline void __fastcall SFileAudioStreamRelease(AUDIOSTREAM *ptStream);

struct REQUEST : TSLinkedNode<REQUEST>
{
	HANDLE		hEvent;
	FILEREC		*ptFile;
	DWORD		dwPosition;
	DWORD		dwSeekPosition;
	DWORD		dwDueTick;
	int			nPriority;
	BYTE		*pbDest;
	BYTE		*pbKey;
	LPDIRECTSOUNDBUFFER pDsBuffer;
	DWORD		dwBufferPosition;
	AUDIOSTREAM	*ptStream;
	DWORD		dwBytes;
	BOOL		fFree;
	DWORD		dwBytesRead;
	struct FILECALLBACK *ptCallback;

	~REQUEST()
	{
		SFileRelease(ptFile);
		SFileAudioStreamRelease(ptStream);
	}
};

struct FILECALLBACK
{
	void		(__stdcall *field_00)(BYTE *pbKey, DWORD dwBytes, FILECALLBACK *ptRecord);
};

struct EXPLODEPARAM
{
	BYTE		*pbSource;
	DWORD		dwSourcePosition;
	BYTE		*pbDest;
	DWORD		dwDestPosition;
	DWORD		dwSourceBytes;
};

typedef BOOL (__stdcall *PFNFILERETRY)(const char *pszName, DWORD dwError, DWORD dwRetry);

static DWORD sgdwFileRate = 131072;
static DWORD sgdwFileErrorMode = 2;
static BOOL sgfFileSeekOrder = TRUE;

typedef char FILEPATH[MAX_PATH];

struct CStormCrit : CRITICAL_SECTION
{
	CStormCrit() { InitializeCriticalSection(this); }
	~CStormCrit() { DeleteCriticalSection(this); }
	void Enter() { EnterCriticalSection(this); }
	void Leave() { LeaveCriticalSection(this); }
};

static TSList<ARCHIVEREC, TSGetLink<ARCHIVEREC> > s_archivelist;
static TSList<REQUEST, TSGetLink<REQUEST> > s_cdreqlist;
static CStormCrit s_critsect;
static TSList<FILEREC, TSGetLink<FILEREC> > s_filelist;
static TSList<EVENTREC, TSGetLink<EVENTREC> > s_canceledqueue;
static TSList<AUDIOSTREAM, TSGetLink<AUDIOSTREAM> > s_streamlist;
static CStormCrit s_explodecrit;
static HANDLE s_cdthread;
static CODECDCMP *s_explodebuffer;
static BOOL s_cdshutdown;
static BOOL s_dsoundmute;
static DWORD s_directaccess;
static PFNFILERETRY s_ioerrorproc;
static BYTE *s_soundreadbuffer = NULL;
static HANDLE s_cdevent = NULL;
static DWORD sgdwFileStreamBytes = 0;
static DWORD sgdwFileRateDivisor = 0;
static LPDIRECTSOUND s_directsound = NULL;
static REQUEST *sgptFileRequest = NULL;
static DWORD *s_hashsource = NULL;
static FILEPATH s_basepath = { 0 };
static WORD sgwFileLocale = 0;
static BYTE sgbFilePlatform = 0;

struct FILESIGNKEY
{
	const char	*pszResourceName;
	DWORD		dwResult;
};

static const FILESIGNKEY sgatFileSignKeys[1] =
{
	{ "BLIZZARDKEY", 5 },
};

typedef BOOL (WINAPI *PFNCRYPTACQUIRE)(HCRYPTPROV *phProv, LPCSTR pszContainer, LPCSTR pszProvider, DWORD dwType, DWORD dwFlags);
typedef BOOL (WINAPI *PFNCRYPTCREATEHASH)(HCRYPTPROV hProv, ALG_ID nAlg, HCRYPTKEY hKey, DWORD dwFlags, HCRYPTHASH *phHash);
typedef BOOL (WINAPI *PFNCRYPTDESTROYHASH)(HCRYPTHASH hHash);
typedef BOOL (WINAPI *PFNCRYPTDESTROYKEY)(HCRYPTKEY hKey);
typedef BOOL (WINAPI *PFNCRYPTHASHDATA)(HCRYPTHASH hHash, const BYTE *pbData, DWORD dwBytes, DWORD dwFlags);
typedef BOOL (WINAPI *PFNCRYPTIMPORTKEY)(HCRYPTPROV hProv, const BYTE *pbData, DWORD dwBytes, HCRYPTKEY hPubKey, DWORD dwFlags, HCRYPTKEY *phKey);
typedef BOOL (WINAPI *PFNCRYPTRELEASE)(HCRYPTPROV hProv, DWORD dwFlags);
typedef BOOL (WINAPI *PFNCRYPTVERIFY)(HCRYPTHASH hHash, const BYTE *pbSignature, DWORD dwBytes, HCRYPTKEY hPubKey, LPCSTR pszDescription, DWORD dwFlags);

struct FILECRYPTFNS
{
	PFNCRYPTACQUIRE		pfnCryptAcquireContext;
	PFNCRYPTCREATEHASH	pfnCryptCreateHash;
	PFNCRYPTDESTROYHASH	pfnCryptDestroyHash;
	PFNCRYPTDESTROYKEY	pfnCryptDestroyKey;
	PFNCRYPTHASHDATA	pfnCryptHashData;
	PFNCRYPTIMPORTKEY	pfnCryptImportKey;
	PFNCRYPTRELEASE		pfnCryptReleaseContext;
	FARPROC				pfnCryptSignHash;
	PFNCRYPTVERIFY		pfnCryptVerifySignature;
};

void __fastcall SCrc32(const BYTE *pbData, DWORD dwBytes, DWORD *pdwCrc, DWORD dwFlags);
BLOCKENTRY *__fastcall SFileHashBlock(ARCHIVEREC *ptArchive, DWORD dwHash);
BOOL __fastcall SFileValidateHandle(HANDLE hHandle, void **ppRecord);
BOOL __fastcall SFileCancelRequests(void *pKey, LPDIRECTSOUNDBUFFER pBuffer);
static DWORD __fastcall SFileReadAt(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes);
static DWORD __fastcall SFileReadSectors(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes);
static BOOL __fastcall SFileExplode(BYTE *pbDest, BYTE *pbSource, DWORD dwSourceBytes);
static DWORD __cdecl SFileExplodeRead(BYTE *pbBuffer, DWORD *pdwSize, void *pParam);
static void __cdecl SFileExplodeWrite(BYTE *pbBuffer, DWORD *pdwSize, void *pParam);
static void __fastcall SFileDecrypt(DWORD *pdwData, DWORD dwBytes, DWORD dwKey);
static DWORD __fastcall SFileLoadSector(FILEREC *ptFile, DWORD dwPosition);
static BOOL __fastcall SFileReadRetry(DWORD dwOffset, DWORD *pdwPosition, HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, const char *pszName);
static BOOL __fastcall SFileReadDirect(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes, DWORD *pdwRead);
BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult);
BOOL __stdcall SFileDdaBegin(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags);
BOOL __stdcall SFileDdaBeginEx(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags, DWORD dwOffset, LONG lVolume, LONG lPan, LPDIRECTSOUNDBUFFER pBuffer);
void __fastcall SFileStartThread(void);
DWORD __stdcall SFileThreadProc(void *pParam);
void __fastcall SFileAudioStreamPump(void);
DWORD __fastcall SFileAudioStreamPosition(AUDIOSTREAM *ptStream);
BOOL __fastcall SFileNextRequest(ARCHIVEREC *ptArchive, DWORD dwPosition, REQUEST **pptRequest);
void __fastcall SFileFillSoundBuffer(REQUEST *ptRequest);
REQUEST *__fastcall SFileQueueRequest(FILEREC *ptFile, DWORD dwPosition, BYTE *pbDest, BYTE *pbKey, LPDIRECTSOUNDBUFFER pBuffer, DWORD dwBufferPosition, AUDIOSTREAM *ptStream, DWORD dwBytes, DWORD dwDelay, BOOL fWaitCapped, HANDLE hEvent, BOOL fFree, BOOL fSignal, FILECALLBACK *ptCallback);
BOOL __fastcall SFileFindChunk(HANDLE hFile, DWORD dwTag, DWORD *pdwChunk);
BOOL __stdcall SFileDdaDestroy(void);
BOOL __stdcall SFileDdaEnd(HANDLE hFile);
BOOL __stdcall SFileDdaGetPos(HANDLE hFile, DWORD *pdwPosition, DWORD *pdwMaxPosition);
BOOL __stdcall SFileDdaGetVolume(HANDLE hFile, LONG *plVolume, LONG *plPan);
BOOL __stdcall SFileDdaInitialize(LPDIRECTSOUND pDirectSound);
BOOL __stdcall SFileDdaSetVolume(HANDLE hFile, LONG lVolume, LONG lPan);
BOOL __stdcall SFileDestroy(void);
BOOL __stdcall SFileEnableDirectAccess(DWORD dwFlags);
void __stdcall SFileEnableSeekOptimization(BOOL fEnable);
BOOL __stdcall SFileGetArchiveInfo(HANDLE hArchive, int *pnPriority, BOOL *pfCdRom);
BOOL __stdcall SFileGetArchiveName(HANDLE hArchive, char *pszBuffer, DWORD dwBufferChars);
BOOL __stdcall SFileGetBasePath(char *pszBuffer, DWORD dwBufferChars);
void __fastcall SFileInitBasePath(void);
BOOL __stdcall SFileGetFileArchive(HANDLE hFile, HANDLE *phArchive);
BOOL __stdcall SFileGetFileName(HANDLE hFile, char *pszBuffer, DWORD dwBufferChars);
DWORD __stdcall SFileGetFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh);
BOOL __stdcall SFileLoadFile(const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, LPOVERLAPPED ptOverlapped);
DWORD __fastcall SFileOpenFlags(void);
BOOL __stdcall SFileLoadFileFrom(HANDLE hArchive, const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, DWORD dwFlags, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileLoadFileFromPriority(HANDLE hArchive, const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, DWORD dwFlags, LPOVERLAPPED ptOverlapped, int nPriority);
BOOL __stdcall SFileOpenArchive(const char *pszName, int nPriority, DWORD dwFlags, HANDLE *phArchive);
void __fastcall SFileExpandBlockTable(BLOCKENTRY *ptTable, DWORD dwEntries);
BOOL __fastcall SFileLoadAttributes(ARCHIVEREC *ptArchive, BLOCKENTRY *ptTable, DWORD dwEntries);
BOOL __fastcall SFileExists(const char *pszPath);
void __fastcall SFileFullPath(const char *pszName, char *pszPath, BOOL fNameOnly);
void __fastcall SFileBuildCryptTable(void);
BOOL __stdcall SFileOpenFile(const char *pszName, HANDLE *phFile);
BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile);
inline DWORD __fastcall SFileHashName(const char *pszName, DWORD dwType);
void __stdcall SFilePrioritizeRequest(void *pKey, int nPriority);
void __fastcall SFilePrioritizeRequests(void *pKey, int nPriority);
void __fastcall SFileMergeRequests(REQUEST *ptFirst, REQUEST *ptSecond);
BOOL __stdcall SFileReadFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped);
BOOL __stdcall SFileReadFileEx(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped, FILECALLBACK *ptCallback);
BOOL __stdcall SFileReadFileEx2(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped, int nPriority, FILECALLBACK *ptCallback);
void __stdcall SFileSetAsyncRate(DWORD dwRate);
BOOL __stdcall SFileSetBasePath(const char *pszPath);
void __stdcall SFileSetDataChunkSize(DWORD dwSize);
DWORD __stdcall SFileSetFilePointer(HANDLE hFile, LONG lDistance, LONG *plDistanceHigh, DWORD dwMethod);
BOOL __stdcall SFileSetIoErrorMode(DWORD dwMode, PFNFILERETRY pfnCallback);
void __stdcall SFileSetLocale(WORD wLocale);
void __stdcall SFileSetPlatform(BYTE bPlatform);
BOOL __stdcall SFileUnloadFile(void *pBuffer);

DWORD __fastcall SFileReadAt(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes)
{
	DWORD dwSize;
	DWORD dwDone;
	DWORD dwPart;
	DWORD dwRead;
	DWORD dwGot;
	DWORD dwLoaded;
	DWORD dwOffset;
	ARCHIVEREC *ptArchive;

	dwSize = ptFile->ptBlock->dwSize;
	if (dwSize <= dwPosition)
		return 0;
	if (dwBytes >= dwSize - dwPosition)
		dwBytes = dwSize - dwPosition;
	if (ptFile->fCrc && !dwPosition)
	{
		SCrc32(NULL, 0, &ptFile->dwCrc, SCRC_INIT);
		ptFile->dwCrcPosition = dwPosition;
		ptFile->dwCrcState = FILECRC_RUNNING;
	}
	dwDone = 0;
	if (dwPosition & (ptFile->ptArchive->dwSectorSize - 1))
	{
		SFILECRCSEEK(ptFile, dwPosition);
		dwLoaded = SFileLoadSector(ptFile, dwPosition & ~(ptFile->ptArchive->dwSectorSize - 1));
		ptArchive = ptFile->ptArchive;
		dwPart = ptArchive->dwSectorSize - (dwPosition & (ptArchive->dwSectorSize - 1));
		if (dwBytes < dwPart)
			dwPart = dwBytes;
		SMemCopy(pbBuffer, ptArchive->pbCache + (dwPosition & (ptArchive->dwSectorSize - 1)), dwPart);
		SFILECRCADD(ptFile, pbBuffer, dwPart);
		pbBuffer += dwPart;
		dwBytes -= dwPart;
		if (dwLoaded != ptFile->ptArchive->dwSectorSize || !dwBytes)
		{
			dwOffset = dwPosition & (ptFile->ptArchive->dwSectorSize - 1);
			if (dwLoaded < dwOffset)
				return 0;
			return min(dwPart, dwLoaded - dwOffset);
		}
		dwDone = dwPart;
		dwPosition += dwPart;
	}
	dwRead = 0;
	if (dwBytes)
	{
		SFILECRCSEEK(ptFile, dwPosition);
		dwPart = dwBytes & ~(ptFile->ptArchive->dwSectorSize - 1);
		dwRead = SFileReadSectors(ptFile, dwPosition, pbBuffer, dwPart);
		SFILECRCADD(ptFile, pbBuffer, dwRead);
		pbBuffer += dwPart;
		dwBytes -= dwPart;
		dwPosition += dwPart;
		if (dwPart != dwRead || !dwBytes)
			return dwRead + dwDone;
	}
	dwGot = 0;
	if (dwBytes)
	{
		SFILECRCSEEK(ptFile, dwPosition);
		dwLoaded = SFileLoadSector(ptFile, dwPosition);
		SMemCopy(pbBuffer, ptFile->ptArchive->pbCache, dwBytes);
		dwGot = dwBytes < dwLoaded ? dwBytes : dwLoaded;
		SFILECRCADD(ptFile, pbBuffer, dwGot);
	}
	return dwGot + dwRead + dwDone;
}

DWORD __fastcall SFileReadSectors(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes)
{
	VALIDATEBEGIN;
	VALIDATE(!(dwPosition & (ptFile->ptArchive->dwSectorSize - 1)));
	VALIDATEEND;
	if (!dwBytes)
		return 0;

	if ((ptFile->ptBlock->dwFlags & FILE_COMPRESSED) && !ptFile->fSectorTableLoaded)
	{
		DWORD dwTableRead = 0;
		DWORD i;

		if (!SFileReadRetry(ptFile->ptBlock->dwOffset, &ptFile->ptArchive->dwFilePosition, ptFile->ptArchive->hFile, ptFile->pdwSectorOffsets, (ptFile->dwNumSectors + 1) * sizeof(DWORD), &dwTableRead, ptFile->ptArchive->szFileName))
			return 0;
		if (ptFile->ptBlock->dwFlags & FILE_ENCRYPTED)
			SFileDecrypt(ptFile->pdwSectorOffsets, dwTableRead, ptFile->dwKey - 1);
		for (i = 0; i < ptFile->dwNumSectors; i++)
			if (ptFile->pdwSectorOffsets[i] > ptFile->pdwSectorOffsets[i + 1])
				return 0;
		ptFile->fSectorTableLoaded = TRUE;
	}

	DWORD dwOffset = dwPosition;
	DWORD dwToRead = dwBytes;
	if (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
	{
		dwOffset = ptFile->pdwSectorOffsets[dwPosition / ptFile->ptArchive->dwSectorSize];
		dwToRead = ptFile->pdwSectorOffsets[(dwPosition + dwBytes) / ptFile->ptArchive->dwSectorSize]
			- dwOffset;
	}
	BYTE *pbRead = pbBuffer;
	if (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
#line 1069
		pbRead = (BYTE *)SMemAlloc(dwToRead + sizeof(DWORD), D2_THIS_FILE, __LINE__, 0);
	DWORD dwRead = 0;
	SFileReadRetry(ptFile->ptBlock->dwOffset + dwOffset, &ptFile->ptArchive->dwFilePosition, ptFile->ptArchive->hFile, pbRead, dwToRead, &dwRead, ptFile->ptArchive->szFileName);

	DWORD dwResult = dwBytes;
	if (dwRead < dwToRead)
		if (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
		{
			dwResult = 0;
			DWORD dwSector = dwPosition / ptFile->ptArchive->dwSectorSize + 1;
			while (dwSector <= ptFile->dwNumSectors && dwRead >= ptFile->pdwSectorOffsets[dwSector] - dwOffset)
			{
				++dwSector;
				dwResult += ptFile->ptArchive->dwSectorSize;
			}
		}
		else
			dwResult = dwRead;

	if (ptFile->ptBlock->dwFlags & FILE_ENCRYPTED)
	{
		DWORD dwIn = 0;
		DWORD dwSector = dwPosition / ptFile->ptArchive->dwSectorSize;
		DWORD dwCount = (dwResult + ptFile->ptArchive->dwSectorSize - 1) / ptFile->ptArchive->dwSectorSize;
		while (dwSector < ptFile->dwNumSectors && dwCount--)
		{
			DWORD dwStored;
			if (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
				dwStored = ptFile->pdwSectorOffsets[dwSector + 1] - ptFile->pdwSectorOffsets[dwSector];
			else
			{
				dwStored = min(ptFile->ptArchive->dwSectorSize, dwResult - dwIn);
				if (dwSector == ptFile->dwNumSectors - 1 && (ptFile->ptBlock->dwSize & (ptFile->ptArchive->dwSectorSize - 1)))
					dwStored = min(dwStored, ptFile->ptBlock->dwSize & (ptFile->ptArchive->dwSectorSize - 1));
			}
			SFileDecrypt((DWORD *)(pbRead + dwIn), dwStored & ~3, ptFile->dwKey + dwSector);
			++dwSector;
			dwIn += dwStored;
		}
	}

	if (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
	{
		DWORD dwOut = 0;
		DWORD dwIn = 0;
		DWORD dwSector = dwPosition / ptFile->ptArchive->dwSectorSize;
		DWORD dwCount = (dwResult + ptFile->ptArchive->dwSectorSize - 1) / ptFile->ptArchive->dwSectorSize;
		while (dwSector < ptFile->dwNumSectors && dwCount--)
		{
			DWORD dwStored = ptFile->pdwSectorOffsets[dwSector + 1] - ptFile->pdwSectorOffsets[dwSector];
			DWORD dwSectorBytes = (dwSector == ptFile->dwNumSectors - 1)
				? (ptFile->ptBlock->dwSize && !(ptFile->ptBlock->dwSize & (ptFile->ptArchive->dwSectorSize - 1)))
					? ptFile->ptArchive->dwSectorSize
					: (ptFile->ptBlock->dwSize & (ptFile->ptArchive->dwSectorSize - 1))
				: ptFile->ptArchive->dwSectorSize;
			if (dwSectorBytes > dwStored)
				switch (ptFile->ptBlock->dwFlags & FILE_COMPRESSED)
				{
				case FILE_IMPLODE:
					SFileExplode(pbBuffer + dwOut, pbRead + dwIn, dwStored);
					break;
				case FILE_COMPRESS:
				{
					DWORD dwDestSize = dwSectorBytes;
					SFILECRCLOSSY(ptFile, pbRead[dwIn]);
					if (!SCompDecompress(pbBuffer + dwOut, &dwDestSize, pbRead + dwIn, dwStored))
						SErrDisplayError(0x85100083, ptFile->ptArchive->szFileName, -4, NULL, FALSE, 1);
					break;
				}
				}
			else if (pbRead != pbBuffer)
				SMemCopy(pbBuffer + dwOut, pbRead + dwIn, dwSectorBytes);
			dwOut += dwSectorBytes;
			dwIn += dwStored;
			++dwSector;
		}
	}
	if (pbRead != pbBuffer)
#line 1177
		SMemFree(pbRead, D2_THIS_FILE, __LINE__, 0);
	return dwResult;
}

BOOL __fastcall SFileExplode(BYTE *pbDest, BYTE *pbSource, DWORD dwSourceBytes)
{
	EXPLODEPARAM tParam;

	s_explodecrit.Enter();
	if (!s_explodebuffer)
#line 891
		s_explodebuffer = (CODECDCMP *)SMemAlloc(sizeof(CODECDCMP), D2_THIS_FILE, __LINE__, 0);
	tParam.pbSource = pbSource;
	tParam.dwSourcePosition = 0;
	tParam.pbDest = pbDest;
	tParam.dwDestPosition = 0;
	tParam.dwSourceBytes = dwSourceBytes;
	CodecDecompress(SFileExplodeRead, SFileExplodeWrite, s_explodebuffer, &tParam);
	s_explodecrit.Leave();
	return TRUE;
}

DWORD __cdecl SFileExplodeRead(BYTE *pbBuffer, DWORD *pdwSize, void *pParam)
{
	EXPLODEPARAM *ptParam;
	DWORD dwBytes;

	ptParam = (EXPLODEPARAM *)pParam;
	if (*pdwSize < ptParam->dwSourceBytes - ptParam->dwSourcePosition)
		dwBytes = *pdwSize;
	else
		dwBytes = ptParam->dwSourceBytes - ptParam->dwSourcePosition;
	SMemCopy(pbBuffer, ptParam->pbSource + ptParam->dwSourcePosition, dwBytes);
	ptParam->dwSourcePosition += dwBytes;
	return dwBytes;
}

void __cdecl SFileExplodeWrite(BYTE *pbBuffer, DWORD *pdwSize, void *pParam)
{
	EXPLODEPARAM *ptParam;

	ptParam = (EXPLODEPARAM *)pParam;
	SMemCopy(ptParam->pbDest + ptParam->dwDestPosition, pbBuffer, *pdwSize);
	ptParam->dwDestPosition += *pdwSize;
}

void __fastcall SFileDecrypt(DWORD *pdwData, DWORD dwBytes, DWORD dwKey)
{
	DWORD dwCount;
	DWORD dwSeed;

	dwCount = dwBytes >> 2;
	dwSeed = 0xEEEEEEEE;
	while (dwCount--)
	{
		dwSeed += s_hashsource[1024 + (dwKey & 255)];
		*pdwData ^= dwKey + dwSeed;
		dwSeed = *pdwData + dwSeed + (dwSeed << 5) + 3;
		pdwData++;
		dwKey = (((dwKey ^ 2047) << 21) + 286331153) | (dwKey >> 11);
	}
}

DWORD __fastcall SFileLoadSector(FILEREC *ptFile, DWORD dwPosition)
{
	ARCHIVEREC *ptArchive;
	BLOCKENTRY *ptBlock;
	DWORD dwBytes;

	ptArchive = ptFile->ptArchive;
	if (ptArchive->ptCacheFile == ptFile && ptArchive->dwCachePosition == dwPosition)
		return ptArchive->dwCacheBytes;
	dwBytes = ptArchive->dwSectorSize;
	ptBlock = ptFile->ptBlock;
	if (dwBytes + dwPosition > ptBlock->dwSize && !(ptBlock->dwFlags & FILE_COMPRESSED))
		dwBytes = ptBlock->dwSize - dwPosition;
	ptArchive->ptCacheFile = ptFile;
	ptFile->ptArchive->dwCachePosition = dwPosition;
	ptFile->ptArchive->dwCacheBytes = SFileReadSectors(ptFile, dwPosition, ptFile->ptArchive->pbCache, dwBytes);
	return ptFile->ptArchive->dwCacheBytes;
}

BOOL __fastcall SFileReadRetry(DWORD dwOffset, DWORD *pdwPosition, HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, const char *pszName)
{
	DWORD dwRetry;
	DWORD dwError;
	BOOL fRead;

	dwRetry = 0;
	for (;;)
	{
		if (dwOffset != 0xFFFFFFFF && dwOffset != *pdwPosition)
			SetFilePointer(hFile, (LONG)dwOffset, NULL, FILE_BEGIN);
		fRead = ReadFile(hFile, pBuffer, dwBytes, pdwRead, NULL);
		*pdwPosition = *pdwRead + dwOffset;
		if (fRead)
			return *pdwRead == dwBytes;
		dwError = GetLastError();
		switch (sgdwFileErrorMode)
		{
		case 0:
			return FALSE;
		case 1:
			if (!s_ioerrorproc)
				return FALSE;
			if (!s_ioerrorproc(pszName, dwError, dwRetry++))
				return FALSE;
			break;
		case 2:
			SErrDisplayError(dwError, pszName, -4, NULL, FALSE, 1);
			break;
		}
	}
}

BOOL __fastcall SFileReadDirect(FILEREC *ptFile, DWORD dwPosition, BYTE *pbBuffer, DWORD dwBytes, DWORD *pdwRead)
{
	DWORD dwRead;
	DWORD dwFilePosition;

	dwFilePosition = 0xFFFFFFFF;
	dwRead = 0;
	SFileReadRetry(dwPosition, &dwFilePosition, ptFile->hFile, pbBuffer, dwBytes, &dwRead, ptFile->szName);
	if (pdwRead)
		*pdwRead = dwRead;
	return dwRead == dwBytes;
}

inline void __fastcall SFileRelease(FILEREC *ptFile)
{
	if (ptFile != NULL)
	{
		if (--ptFile->nRefCount == 0)
		{
			delete ptFile;
		}
	}
}

inline void __fastcall SFileAudioStreamRelease(AUDIOSTREAM *ptStream)
{
	if (ptStream != NULL)
	{
		if (--ptStream->nRefCount == 0)
		{
			delete ptStream;
		}
	}
}

static inline REQUEST *SFileRequestPrev(REQUEST *ptRequest)
{
	return ptRequest->m_link.Prev();
}

static inline DWORD SFileFindHash(ARCHIVEREC *ptArchive, const char *pszName, WORD wLocale, BYTE bPlatform)
{
	DWORD dwHash;
	DWORD dwIndex;
	DWORD dwHashA;
	DWORD dwHashB;
	DWORD dwEntries;
	DWORD dwStart;
	DWORD dwFound;
	HASHENTRY *ptTable;
	HASHENTRY *ptHash;

	dwHash = SFileHashName(pszName, 0);
	dwHashA = SFileHashName(pszName, 1);
	dwHashB = SFileHashName(pszName, 2);
	dwEntries = ptArchive->ptHeader->dwHashTableEntries;
	dwIndex = (dwEntries - 1) & dwHash;
	dwFound = 0xFFFFFFFF;
	ptTable = ptArchive->ptHashTable;
	dwStart = dwIndex;
	while (ptTable[dwIndex].dwBlockIndex != 0xFFFFFFFF)
	{
		ptHash = &ptTable[dwIndex];
		if (ptHash->dwHashA == dwHashA && ptHash->dwHashB == dwHashB && ptHash->dwBlockIndex != 0xFFFFFFFE)
		{
			if (ptHash->wLocale == wLocale && ptHash->bPlatform == bPlatform)
				return dwIndex;
			if ((!ptHash->wLocale || ptHash->wLocale == wLocale) && (!ptHash->bPlatform || ptHash->bPlatform == bPlatform))
				dwFound = dwIndex;
		}
		dwIndex = (dwIndex + 1) & (dwEntries - 1);
		if (dwIndex == dwStart)
			break;
	}
	return dwFound;
}

static inline void SFileArchiveAddRef(ARCHIVEREC *ptArchive)
{
	if (ptArchive)
		ptArchive->nRefCount++;
}

static inline AUDIOSTREAM *SFileAudioStreamFind(FILEREC *ptFile)
{
	AUDIOSTREAM *ptStream;

	for (ptStream = s_streamlist.Head(); ptStream; ptStream = ptStream->m_link.Next())
	{
		if (ptStream->ptFile == ptFile)
			break;
	}
	return ptStream;
}

static inline void SFileAllocHashSource(void)
{
#line 1003
	s_hashsource = (DWORD *)SMemAlloc(1280 * sizeof(DWORD), D2_THIS_FILE, __LINE__, 0);
}

void __fastcall SFileInitCryptTable(void)
{
	DWORD dwSeed;
	DWORD dwHigh;
	int i;
	int j;

	dwSeed = 268435712;
	if (!s_hashsource)
		SFileAllocHashSource();
	for (i = 0; i < 256; i++)
	{
		for (j = 0; j < 5; j++)
		{
			dwSeed = (dwSeed * 125 + 3) % 2796203;
			dwHigh = dwSeed & 65535;
			dwSeed = (dwSeed * 125 + 3) % 2796203;
			s_hashsource[i + j * 256] = (dwHigh << 16) | (dwSeed & 65535);
		}
	}
	SFILETRACE(SFILETRACELOG, "  AddStreamRef(0x%x)");
	SFILETRACE(SFILETRACELOG, "  deleting archive 0x%x");
	SFILETRACE(SFILETRACELOG, "  deleting file 0x%x");
	SFILETRACE(SFILETRACELOG, "  deleting stream 0x%x");
}

BOOL __stdcall SFileAuthenticateArchive(HANDLE hArchive, DWORD *pdwResult)
{
	ARCHIVEREC *ptArchive;
	HMODULE hAdvapi;
	FILECRYPTFNS *ptCrypt;
	HCRYPTPROV hProv;
	HCRYPTKEY hKey;
	HCRYPTHASH hHash;
	HANDLE hMapping;
	BYTE *pbView;
	BLOCKENTRY *ptBlock;
	DWORD dwIndex;
	DWORD dwVersion;
	HRSRC hResource;
	HGLOBAL hLoaded;
	BYTE *pbKey;
	BYTE *pbZeros;
	BOOL fHashed;
	BOOL fResult;

	SFILETRACE(SFILETRACELOG, "SFileAuthenticateArchive(0x%x,*extendedresult)");
	if (pdwResult)
		*pdwResult = 0;
	if (!SFileValidateHandle(hArchive, (void **)&ptArchive))
		return FALSE;
	if (SFileFindHash(ptArchive, "(signature)", 0, 0) == 0xFFFFFFFF)
	{
		if (pdwResult)
			*pdwResult = 1;
		SErrSetLastError(ERROR_NOT_AUTHENTICATED);
		return FALSE;
	}
	ptCrypt = NULL;
	hHash = 0;
	hKey = 0;
	hMapping = NULL;
	hProv = 0;
	fResult = FALSE;
	pbView = NULL;
	for (;;)
	{
		hAdvapi = LoadLibraryA("advapi32.dll");
		if (!hAdvapi)
			break;
#line 2839
		ptCrypt = (FILECRYPTFNS *)SMemAlloc(sizeof(FILECRYPTFNS), D2_THIS_FILE, __LINE__, 0);
		if (!(ptCrypt->pfnCryptAcquireContext = (PFNCRYPTACQUIRE)GetProcAddress(hAdvapi, "CryptAcquireContextA")))
			break;
		if (!(ptCrypt->pfnCryptCreateHash = (PFNCRYPTCREATEHASH)GetProcAddress(hAdvapi, "CryptCreateHash")))
			break;
		if (!(ptCrypt->pfnCryptDestroyHash = (PFNCRYPTDESTROYHASH)GetProcAddress(hAdvapi, "CryptDestroyHash")))
			break;
		if (!(ptCrypt->pfnCryptDestroyKey = (PFNCRYPTDESTROYKEY)GetProcAddress(hAdvapi, "CryptDestroyKey")))
			break;
		if (!(ptCrypt->pfnCryptHashData = (PFNCRYPTHASHDATA)GetProcAddress(hAdvapi, "CryptHashData")))
			break;
		if (!(ptCrypt->pfnCryptImportKey = (PFNCRYPTIMPORTKEY)GetProcAddress(hAdvapi, "CryptImportKey")))
			break;
		if (!(ptCrypt->pfnCryptReleaseContext = (PFNCRYPTRELEASE)GetProcAddress(hAdvapi, "CryptReleaseContext")))
			break;
		if (!(ptCrypt->pfnCryptSignHash = GetProcAddress(hAdvapi, "CryptSignHashA")))
			break;
		if (!(ptCrypt->pfnCryptVerifySignature = (PFNCRYPTVERIFY)GetProcAddress(hAdvapi, "CryptVerifySignatureA")))
			break;
		if (!ptCrypt->pfnCryptAcquireContext(&hProv, "Blizzard_Storm", "Microsoft Base Cryptographic Provider v1.0", PROV_RSA_FULL, 0) && !ptCrypt->pfnCryptAcquireContext(&hProv, "Blizzard_Storm", "Microsoft Base Cryptographic Provider v1.0", PROV_RSA_FULL, CRYPT_NEWKEYSET))
			break;
		hMapping = CreateFileMappingA(ptArchive->hFile, NULL, PAGE_READONLY | SEC_COMMIT, 0, 0, NULL);
		if (!hMapping)
			break;
		pbView = (BYTE *)MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0);
		if (!pbView)
			break;
		dwIndex = SFileFindHash(ptArchive, "(signature)", 0, 0);
		if (dwIndex == 0xFFFFFFFF)
			break;
		ptBlock = SFileHashBlock(ptArchive, dwIndex);
		if ((ptBlock->dwFlags & 130816) || ptBlock->dwSize <= 8 || !ptBlock->dwOffset)
		{
			if (pdwResult)
				*pdwResult = 2;
			break;
		}
		dwVersion = *(DWORD *)(pbView + ptBlock->dwOffset);
		if (dwVersion >= 1)
		{
			if (pdwResult)
				*pdwResult = 3;
			break;
		}
		hResource = FindResourceA(StormGetInstance(), sgatFileSignKeys[dwVersion].pszResourceName, "#256");
		hLoaded = LoadResource(StormGetInstance(), hResource);
		pbKey = (BYTE *)LockResource(hLoaded);
		if (pbKey)
			ptCrypt->pfnCryptImportKey(hProv, pbKey, SizeofResource(StormGetInstance(), hResource), 0, 0, &hKey);
		FreeResource(hLoaded);
		if (!hKey)
			break;
		if (!ptCrypt->pfnCryptCreateHash(hProv, CALG_MD5, 0, 0, &hHash))
			break;
		if (!ptCrypt->pfnCryptHashData(hHash, pbView + ptArchive->dwArchiveOffset, ptBlock->dwOffset - ptArchive->dwArchiveOffset, 0))
			break;
#line 2925
		pbZeros = (BYTE *)SMemAlloc(ptBlock->dwSize, D2_THIS_FILE, __LINE__, 8);
		fHashed = ptCrypt->pfnCryptHashData(hHash, pbZeros, ptBlock->dwSize, 0);
#line 2930
		SMemFree(pbZeros, D2_THIS_FILE, __LINE__, 0);
		if (!fHashed)
			break;
		if (ptBlock->dwOffset + ptBlock->dwSize < ptArchive->ptHeader->dwArchiveSize + ptArchive->dwArchiveOffset && !ptCrypt->pfnCryptHashData(hHash, pbView + ptBlock->dwOffset + ptBlock->dwSize, ptArchive->ptHeader->dwArchiveSize - ptBlock->dwOffset - ptBlock->dwSize + ptArchive->dwArchiveOffset, 0))
			break;
		if (ptCrypt->pfnCryptVerifySignature(hHash, pbView + ptBlock->dwOffset + 8, ptBlock->dwSize - 8, hKey, NULL, 0))
		{
			fResult = TRUE;
			if (pdwResult)
				*pdwResult = sgatFileSignKeys[dwVersion].dwResult;
		}
		else if (pdwResult)
			*pdwResult = 2;
		break;
	}
	if (hHash)
		ptCrypt->pfnCryptDestroyHash(hHash);
	if (hKey)
		ptCrypt->pfnCryptDestroyKey(hKey);
	if (pbView)
		UnmapViewOfFile(pbView);
	if (hMapping)
		CloseHandle(hMapping);
	if (hProv)
	{
		ptCrypt->pfnCryptReleaseContext(hProv, 0);
		ptCrypt->pfnCryptAcquireContext(&hProv, "Blizzard_Storm", "Microsoft Base Cryptographic Provider v1.0", PROV_RSA_FULL, CRYPT_DELETEKEYSET);
	}
	if (ptCrypt)
#line 2971
		SMemFree(ptCrypt, D2_THIS_FILE, __LINE__, 0);
	if (hAdvapi)
		FreeLibrary(hAdvapi);
	if (!fResult)
		SErrSetLastError(ERROR_NOT_AUTHENTICATED);
	return fResult;
}

BLOCKENTRY *__fastcall SFileHashBlock(ARCHIVEREC *ptArchive, DWORD dwHash)
{
	return &ptArchive->ptBlockTable[ptArchive->ptHashTable[dwHash].dwBlockIndex];
}

BOOL __fastcall SFileValidateHandle(HANDLE hHandle, void **ppRecord)
{
	*ppRecord = hHandle;
	return TRUE;
}

BOOL __stdcall SFileCancelRequest(void *pKey)
{
	SFILETRACE(SFILETRACELOG, "SFileCancelRequest(0x%x)");
	VALIDATEBEGIN;
	VALIDATE(pKey);
	if (!__nValid) { SErrSetLastError(ERROR_INVALID_PARAMETER); } else
		return SFileCancelRequests(pKey, NULL); }
}

BOOL __fastcall SFileCancelRequests(void *pKey, LPDIRECTSOUNDBUFFER pBuffer)
{
	BOOL fFound;
	EVENTREC *ptEvent;

	if (!pKey && !pBuffer)
		return FALSE;
	s_critsect.Enter();
	fFound = FALSE;
	STORM_ITERATE(REQUEST, s_cdreqlist, ptRequest)
	{
		if ((pKey && ptRequest->pbKey == pKey) || (pBuffer && ptRequest->pDsBuffer == pBuffer))
		{
			fFound = TRUE;
			if (ptRequest->hEvent)
			{
				ptEvent = s_canceledqueue.NewNode(LINK_BEFORE, 0, 0);
				ptEvent->hEvent = ptRequest->hEvent;
			}
			STORM_ITERATE_DELETE;
		}
	}
	s_critsect.Leave();
	return fFound;
}

BOOL __stdcall SFileCancelRequestEx(void *pKey)
{
	SFILETRACE(SFILETRACELOG, "SFileCancelRequestEx(0x%x)");
	VALIDATEBEGIN;
	VALIDATE(pKey);
	VALIDATEEND;
	return SFileCancelRequests(pKey, NULL);
}

BOOL __stdcall SFileCloseArchive(HANDLE hArchive)
{
	ARCHIVEREC *ptArchive;

	SFILETRACE(SFILETRACELOG, "SFileCloseArchive(0x%x)");
	s_critsect.Enter();
	if (!SFileValidateHandle(hArchive, (void **)&ptArchive))
	{
		s_critsect.Leave();
		return FALSE;
	}
	s_archivelist.UnlinkNode(ptArchive);
	SFileArchiveRelease(ptArchive);
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileCloseFile(HANDLE hFile)
{
	FILEREC *ptFile;

	SFILETRACE(SFILETRACELOG, "SFileCloseFile(0x%x)");
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	s_filelist.UnlinkNode(ptFile);
	SFileRelease(ptFile);
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileDdaBegin(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags)
{
	SFILETRACE(SFILETRACELOG, "SFileDdaBegin(0x%x,%u,0x%x)");
	return SFileDdaBeginEx(hFile, dwBufferSize, dwFlags, 0, 2147483647, 2147483647, NULL);
}

BOOL __stdcall SFileDdaBeginEx(HANDLE hFile, DWORD dwBufferSize, DWORD dwFlags, DWORD dwOffset, LONG lVolume, LONG lPan, LPDIRECTSOUNDBUFFER pBuffer)
{
	FILEREC *ptFile;
	AUDIOSTREAM *ptStream;
	DWORD dwDataStart;
	DWORD dwDataSize;
	WAVEFORMATEX tFormat;
	BOOL fDiskAllowed;
	BOOL fOwn;

	SFILETRACE(SFILETRACELOG, "SFileDdaBeginEx(0x%x,%u,0x%x,%u,%d,%d,0x%x)");
	VALIDATEBEGIN;
	VALIDATE(dwBufferSize);
	VALIDATEEND;
	if (!s_directsound)
	{
		SErrSetLastError(0x85100071);
		return FALSE;
	}
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	if (ptFile->fStreaming)
		SFileDdaEnd(hFile);
	fDiskAllowed = (s_directaccess | dwFlags) & 1;
	if (!fDiskAllowed && (ptFile->hFile != INVALID_HANDLE_VALUE || !ptFile->ptArchive))
	{
		SErrSetLastError(0x8510006F);
		s_critsect.Leave();
		return fDiskAllowed;
	}
	if (!sgdwStormOption2)
		sgdwStormOption2 = 16384;
	sgdwFileStreamBytes = sgdwStormOption2;
	if (!s_soundreadbuffer)
#line 3178
		s_soundreadbuffer = (BYTE *)SMemAlloc(sgdwFileStreamBytes, D2_THIS_FILE, __LINE__, 0);
	if (ptFile->ptArchive && (ptFile->ptArchive->dwReadMode == 0 || ptFile->ptArchive->dwReadMode == 1))
		ptFile->ptArchive->dwReadMode = 2;
	s_critsect.Leave();
	if (dwBufferSize & (sgdwFileStreamBytes - 1))
		dwBufferSize += sgdwFileStreamBytes - (dwBufferSize & (sgdwFileStreamBytes - 1));
	if (dwBufferSize < sgdwFileStreamBytes * 2)
		dwBufferSize = sgdwFileStreamBytes * 2;

	{
		MMCKINFO tRiff;
		DWORD adwChunk[2];

		SFileSetFilePointer(hFile, 0, NULL, FILE_BEGIN);
		if (!SFileReadFileEx2(hFile, &tRiff, 3 * sizeof(DWORD), NULL, NULL, 0, NULL))
		{
			SErrSetLastError(ERROR_INVALID_DATA);
			return FALSE;
		}
		if (tRiff.ckid != 1179011410 || tRiff.fccType != 1163280727)
		{
			SErrSetLastError(ERROR_INVALID_DATA);
			return FALSE;
		}
		if (!SFileFindChunk(hFile, 544501094, adwChunk) || adwChunk[0] < sizeof(PCMWAVEFORMAT))
		{
			SErrSetLastError(ERROR_INVALID_DATA);
			return FALSE;
		}
		{
			PCMWAVEFORMAT tPcm;

			if (!SFileReadFileEx2(hFile, &tPcm, sizeof(PCMWAVEFORMAT), NULL, NULL, 0, NULL))
			{
				SErrSetLastError(ERROR_INVALID_DATA);
				return FALSE;
			}
			if (SFileSetFilePointer(hFile, adwChunk[0] - sizeof(PCMWAVEFORMAT), NULL, FILE_CURRENT) == 0xFFFFFFFF)
			{
				SErrSetLastError(ERROR_INVALID_DATA);
				return FALSE;
			}
			tFormat.wFormatTag = tPcm.wf.wFormatTag;
			tFormat.nChannels = tPcm.wf.nChannels;
			tFormat.nSamplesPerSec = tPcm.wf.nSamplesPerSec;
			tFormat.nAvgBytesPerSec = tPcm.wf.nAvgBytesPerSec;
			tFormat.nBlockAlign = tPcm.wf.nBlockAlign;
			tFormat.wBitsPerSample = tPcm.wBitsPerSample;
			tFormat.cbSize = 0;
		}
		if (!SFileFindChunk(hFile, 1635017060, adwChunk))
		{
			SErrSetLastError(ERROR_INVALID_DATA);
			return FALSE;
		}
		dwDataStart = adwChunk[1];
		dwDataSize = adwChunk[0];
	}
	if (dwOffset)
		dwOffset %= dwDataSize;

	fOwn = !pBuffer;
	if (fOwn)
	{
		DSBUFFERDESC tDesc;

		SMemZero(&tDesc, sizeof(tDesc));
		tDesc.dwSize = sizeof(tDesc);
		tDesc.dwFlags = DSBCAPS_CTRLVOLUME;
		if (dwFlags & 32)
			tDesc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY;
		if (dwFlags & 64)
			tDesc.dwFlags |= DSBCAPS_CTRLPAN;
		tDesc.dwBufferBytes = dwBufferSize;
		tDesc.lpwfxFormat = &tFormat;
		IDirectSound_CreateSoundBuffer(s_directsound, &tDesc, &pBuffer, NULL);
		if (!pBuffer)
			return FALSE;
		if (lVolume && lVolume != 2147483647)
			IDirectSoundBuffer_SetVolume(pBuffer, lVolume);
		if (lPan && lPan != 2147483647)
			IDirectSoundBuffer_SetPan(pBuffer, lPan);
	}

	s_critsect.Enter();
	ptStream = s_streamlist.NewNode(LINK_BEFORE, 0, 0);
	ptStream->ptFile = ptFile;
	ptStream->dwBufferSize = dwBufferSize;
	ptStream->dwAvgBytesPerSec = tFormat.nAvgBytesPerSec;
	ptStream->dwDataOffset = dwDataStart;
	ptStream->dwState = 0;
	ptStream->dwLoop = (dwFlags >> 18) & 1;
	ptStream->dwDataSize = dwDataSize;
	ptStream->dwStartOffset = dwOffset;
	ptStream->dwBytesPlayed = dwOffset;
	ptStream->dwBytesWritten = dwOffset;
	ptStream->lVolume = lVolume;
	ptStream->lPan = lPan;
	ptStream->pDsBuffer = pBuffer;
	ptStream->fOwnBuffer = fOwn;
	ptStream->bSilence = tFormat.wBitsPerSample == 8 ? 128 : 0;
	ptStream->nRefCount = 1;
	if (ptFile)
		ptFile->nRefCount++;
	pBuffer->lpVtbl->SetCurrentPosition(pBuffer, 0);
	ptFile->fStreaming = TRUE;
	s_critsect.Leave();
	SFileStartThread();
	SetEvent(s_cdevent);
	return TRUE;
}

void __fastcall SFileStartThread(void)
{
	DWORD dwThreadId;

	if (s_cdthread)
		return;
	s_cdevent = CreateEventA(NULL, FALSE, FALSE, NULL);
	s_cdthread = CreateThread(NULL, 0, SFileThreadProc, NULL, 0, &dwThreadId);
	SetThreadPriority(s_cdthread, THREAD_PRIORITY_ABOVE_NORMAL);
}

BOOL __stdcall SFileGetFileTimeByName(HANDLE hArchive, const char *pszName, FILETIME *pftTime)
{
	ARCHIVEREC *ptArchive;
	DWORD dwIndex;
	BLOCKENTRY *ptBlock;

	VALIDATEBEGIN;
	VALIDATE(pszName);
	VALIDATE(*pszName);
	VALIDATE(pftTime);
	VALIDATEEND;
	s_critsect.Enter();
	SFileBuildCryptTable();
	ptArchive = NULL;
	if (hArchive && !SFileValidateHandle(hArchive, (void **)&ptArchive))
	{
		s_critsect.Leave();
		return FALSE;
	}
	dwIndex = 0xFFFFFFFF;
	if (ptArchive)
		dwIndex = SFileFindHash(ptArchive, pszName, sgwFileLocale, sgbFilePlatform);
	else
	{
		for (ptArchive = s_archivelist.Head(); ptArchive; ptArchive = ptArchive->m_link.Next())
		{
			dwIndex = SFileFindHash(ptArchive, pszName, sgwFileLocale, sgbFilePlatform);
			if (dwIndex != 0xFFFFFFFF)
				break;
		}
	}
	if (dwIndex == 0xFFFFFFFF)
	{
		s_critsect.Leave();
		SErrSetLastError(ERROR_FILE_NOT_FOUND);
		return FALSE;
	}
	ptBlock = SFileHashBlock(ptArchive, dwIndex);
	if (!(ptBlock->dwFlags & FILE_EXISTS))
	{
		s_critsect.Leave();
		SErrSetLastError(ERROR_FILE_INVALID);
		return FALSE;
	}
	*pftTime = ptBlock->ftTime;
	s_critsect.Leave();
	return TRUE;
}
#line 3302
DWORD __stdcall SFileThreadProc(void *pParam)
{
	DWORD dwLast;
	ARCHIVEREC *ptLastArchive;
	DWORD dwLastPosition;
	DWORD dwNow;
	DWORD dwInterval;
	BOOL fUrgent;
	REQUEST *ptRequest;
	BYTE *pbDest;
	DWORD dwRead;
	HANDLE hEvent;

	ptLastArchive = NULL;
	dwLastPosition = 0;
	dwLast = GetTickCount();
	while (!s_cdshutdown)
	{
		dwNow = GetTickCount();
		dwInterval = 0;
		if (sgdwFileRateDivisor)
			dwInterval = sgdwFileRate * 1000 / sgdwFileRateDivisor;
		s_critsect.Enter();
		STORM_ITERATE(EVENTREC, s_canceledqueue, ptEvent)
		{
			SetEvent(ptEvent->hEvent);
			STORM_ITERATE_DELETE;
		}
		SFileAudioStreamPump();
		fUrgent = SFileNextRequest(ptLastArchive, dwLastPosition, &ptRequest);
		if (!ptRequest || (!fUrgent && dwNow - dwLast < dwInterval))
		{
			s_critsect.Leave();
			WaitForSingleObject(s_cdevent, ptRequest ? dwInterval - dwNow + dwLast : 250);
			continue;
		}

		sgptFileRequest = ptRequest;
		dwLast = dwNow;
		ptLastArchive = ptRequest->ptFile->ptArchive;
		dwLastPosition = ptRequest->dwSeekPosition;
		s_cdreqlist.UnlinkNode(ptRequest);
		s_critsect.Leave();

		pbDest = sgptFileRequest->pbDest;
		if (sgptFileRequest->pDsBuffer)
			pbDest = s_soundreadbuffer;
		if (pbDest)
		{
			if (sgptFileRequest->ptFile->hFile == INVALID_HANDLE_VALUE)
			{
				dwRead = SFileReadAt(sgptFileRequest->ptFile, sgptFileRequest->dwPosition, pbDest, sgptFileRequest->dwBytes);
				sgptFileRequest->dwBytesRead = dwRead;
				SFILECRCFINISH(sgptFileRequest->ptFile);
			}
			else
				SFileReadDirect(sgptFileRequest->ptFile, sgptFileRequest->dwPosition, pbDest, sgptFileRequest->dwBytes, &sgptFileRequest->dwBytesRead);
		}
		else
			sgptFileRequest->dwBytesRead = 0;

		if (sgptFileRequest->pDsBuffer)
		{
			if (sgptFileRequest->dwBytesRead)
				SFileFillSoundBuffer(sgptFileRequest);
			else if (sgptFileRequest->dwBytes)
			{
				IDirectSoundBuffer_Stop(sgptFileRequest->pDsBuffer);
				if (sgptFileRequest->ptStream)
					sgptFileRequest->ptStream->dwState = 4;
			}
		}
		if (sgptFileRequest->ptCallback && sgptFileRequest->ptCallback->field_00)
		{
			SFILECRCVERIFY(sgptFileRequest->ptFile);
			FILECALLBACK *ptCallback = sgptFileRequest->ptCallback;

			ptCallback->field_00(sgptFileRequest->pbKey, (DWORD)(sgptFileRequest->pbDest + sgptFileRequest->dwBytesRead - sgptFileRequest->pbKey), ptCallback);
		}

		hEvent = sgptFileRequest->hEvent;
		s_critsect.Enter();
		if (sgptFileRequest->fFree)
			delete sgptFileRequest;
		sgptFileRequest = NULL;
		s_critsect.Leave();
		if (hEvent)
			SetEvent(hEvent);
	}
	s_cdshutdown = FALSE;
	return 0;
}

// FIT: a row of 1 - 16 bytes without a relocation stands between SFileThreadProc and SFileReadAt in 1.06, 1.08 and 1.09d: an inline function with an extern
// prototype (only that leaves a copy), dropped by /OPT:REF. That it is this one is a guess.
inline void SFileAddRef(FILEREC *ptFile)
{
	if (ptFile)
		ptFile->nRefCount++;
}

void __fastcall SFileAudioStreamPump(void)
{
	AUDIOSTREAM *ptStream;
	FILEREC *ptFile;
	DWORD dwPlay;
	DWORD dwBytes;
	DWORD dwEnd;
	DWORD dwTotal;
	DWORD dwDone;
	DWORD dwDelay;
	int nFirst;

	if (s_dsoundmute)
		return;
	nFirst = StormMax((int)s_streamlist.m_terminator.m_next, 0);
	for (ptStream = (AUDIOSTREAM *)nFirst; (INT_PTR)ptStream > 0; ptStream = s_streamlist.LinkNext(ptStream))
	{
		if (ptStream->dwState == 3 || (ptStream->dwState == 2 && ptStream->ptFile->dwPosition >= ptStream->dwDataSize + ptStream->dwDataOffset))
		{
			if (ptStream->dwLoop)
			{
				ptStream->ptFile->dwPosition = ptStream->dwDataOffset;
				ptStream->dwBytesWritten = 0;
				ptStream->dwSilenceBytes = 0;
			}
			else
			{
				dwPlay = SFileAudioStreamPosition(ptStream);
				if (dwPlay == 0xFFFFFFFF)
					continue;
				if (ptStream->dwBytesPlayed >= ptStream->dwDataSize)
				{
					IDirectSoundBuffer_Stop(ptStream->pDsBuffer);
					ptStream->dwState = 4;
					continue;
				}
				if ((dwPlay - ptStream->dwWritePos) % ptStream->dwBufferSize >= sgdwFileStreamBytes)
				{
					DWORD dwLocked;
					void *pvLocked;

					dwBytes = sgdwFileStreamBytes < ptStream->dwBufferSize - ptStream->dwWritePos
						? sgdwFileStreamBytes : ptStream->dwBufferSize - ptStream->dwWritePos;
					pvLocked = NULL;
					dwLocked = dwBytes;
					if (IDirectSoundBuffer_Lock(ptStream->pDsBuffer, ptStream->dwWritePos, dwBytes, &pvLocked, &dwLocked, NULL, NULL, 0) >= 0)
					{
						SMemFill(pvLocked, dwLocked, ptStream->bSilence);
						IDirectSoundBuffer_Unlock(ptStream->pDsBuffer, pvLocked, dwLocked, NULL, 0);
						ptStream->dwBytesWritten += dwLocked;
						ptStream->dwSilenceBytes += dwLocked;
						ptStream->dwWritePos += dwLocked;
						if (ptStream->dwWritePos >= ptStream->dwBufferSize)
							ptStream->dwWritePos -= ptStream->dwBufferSize;
					}
				}
				ptStream->dwState = 3;
			}
		}

		if (ptStream->dwState == 2)
		{
			dwPlay = SFileAudioStreamPosition(ptStream);
			if (dwPlay == 0xFFFFFFFF)
				continue;
			if ((dwPlay - ptStream->dwWritePos) % ptStream->dwBufferSize < sgdwFileStreamBytes)
				continue;
			dwBytes = ptStream->dwBufferSize - ptStream->dwWritePos;
			if (sgdwFileStreamBytes < dwBytes)
				dwBytes = sgdwFileStreamBytes;
			ptFile = ptStream->ptFile;
			if (dwBytes >= ptStream->dwDataSize + ptStream->dwDataOffset - ptFile->dwPosition)
				dwBytes = ptStream->dwDataSize + ptStream->dwDataOffset - ptFile->dwPosition;
			if (sgdwStormOption4)
			{
				dwEnd = (ptFile->dwPosition + dwBytes) & (ptFile->ptArchive->dwSectorSize - 1);
				if (dwEnd && dwEnd < dwBytes)
					dwBytes -= dwEnd;
			}
			SFileQueueRequest(ptStream->ptFile, ptStream->ptFile->dwPosition, NULL, NULL, ptStream->pDsBuffer, ptStream->dwWritePos, ptStream, dwBytes, (ptStream->dwBufferSize - 2 * sgdwFileStreamBytes) * 1000 / ptStream->dwAvgBytesPerSec, FALSE, NULL, TRUE, FALSE, NULL);
			ptStream->ptFile->dwPosition += dwBytes;
			ptStream->dwWritePos += sgdwFileStreamBytes;
			if (ptStream->dwWritePos >= ptStream->dwBufferSize)
				ptStream->dwWritePos -= ptStream->dwBufferSize;
		}
		else if (!ptStream->dwState)
		{
			dwDone = 0;
			dwTotal = ptStream->dwBufferSize < ptStream->dwDataSize - ptStream->dwStartOffset
				? ptStream->dwBufferSize : ptStream->dwDataSize - ptStream->dwStartOffset;
			dwDelay = 0;
			ptStream->ptFile->dwPosition = ptStream->dwDataOffset + ptStream->dwStartOffset;
			if (sgdwStormOption4)
			{
				dwDone = sgdwFileStreamBytes < dwTotal ? sgdwFileStreamBytes : dwTotal;
				dwEnd = (ptStream->ptFile->dwPosition + dwDone)
					& (ptStream->ptFile->ptArchive->dwSectorSize - 1);
				if (dwEnd && dwEnd < dwDone)
					dwDone -= dwEnd;
				SFileQueueRequest(ptStream->ptFile, ptStream->ptFile->dwPosition, NULL, NULL, ptStream->pDsBuffer, 0, ptStream, dwDone, dwDelay, FALSE, NULL, TRUE, FALSE, NULL);
				ptStream->ptFile->dwPosition += dwDone;
			}
			while (dwDone < dwTotal)
			{
				dwBytes = dwTotal - dwDone;
				if (sgdwFileStreamBytes < dwBytes)
					dwBytes = sgdwFileStreamBytes;
				SFileQueueRequest(ptStream->ptFile, ptStream->ptFile->dwPosition, NULL, NULL, ptStream->pDsBuffer, dwDone, ptStream, dwBytes, dwDelay, FALSE, NULL, TRUE, FALSE, NULL);
				dwDelay += sgdwFileStreamBytes * 1000 / ptStream->dwAvgBytesPerSec;
				ptStream->ptFile->dwPosition += dwBytes;
				dwDone += sgdwFileStreamBytes;
			}
			ptStream->dwWritePos = dwDone % ptStream->dwBufferSize;
			ptStream->dwState = 1;
		}
	}
}
DWORD __fastcall SFileAudioStreamPosition(AUDIOSTREAM *ptStream)
{
	DWORD dwPlay;
	DWORD dwWrite;
	int nAhead;
	DWORD dwPlayed;

	dwPlay = 0;
	dwWrite = 0;
	if (IDirectSoundBuffer_GetCurrentPosition(ptStream->pDsBuffer, &dwPlay, &dwWrite) < 0)
		return 0xFFFFFFFF;
	nAhead = ptStream->dwBytesWritten % ptStream->dwBufferSize - dwPlay;
	if (nAhead <= 0)
		nAhead += ptStream->dwBufferSize;
	dwPlayed = ptStream->dwBytesWritten - nAhead;
	if (dwPlayed >= ptStream->dwDataSize)
		dwPlayed = ptStream->dwDataSize;
	ptStream->dwBytesPlayed = dwPlayed;
	return dwPlay;
}

BOOL __fastcall SFileNextRequest(ARCHIVEREC *ptArchive, DWORD dwPosition, REQUEST **pptRequest)
{
	REQUEST *ptRequest;
	REQUEST *ptBest;
	ARCHIVEREC *ptOther;
	DWORD dwBest;
	DWORD dwDistance;
	DWORD dwBehind;
	DWORD dwNow;
	int nWait;
	int nBestWait;
	BOOL fStream;
	BOOL fPriority;
	BOOL fDue;
	int nFirst;

	ptBest = NULL;
	fDue = FALSE;
	fPriority = FALSE;
	fStream = FALSE;
	nBestWait = 2147483647;
	dwBest = 0xFFFFFFFF;
	dwNow = GetTickCount();
	nFirst = StormMax((int)s_cdreqlist.m_terminator.m_next, 0);
	for (ptRequest = (REQUEST *)nFirst; (INT_PTR)ptRequest > 0; ptRequest = s_cdreqlist.LinkNext(ptRequest))
	{
		if (ptRequest->pbKey)
		{
			if (SFileRequestPrev(ptRequest) && ptRequest->pbKey == SFileRequestPrev(ptRequest)->pbKey)
				continue;
		}
		nWait = ptRequest->dwDueTick - dwNow;
		if (nWait < 1000 && ptRequest->ptStream)
		{
			if (!fStream || nWait < nBestWait)
			{
				ptBest = ptRequest;
				nBestWait = nWait;
				fStream = TRUE;
				continue;
			}
		}
		if (fStream)
			continue;
		if (ptRequest->nPriority >= 1)
		{
			if (!fPriority || nWait < nBestWait)
			{
				ptBest = ptRequest;
				nBestWait = nWait;
				fPriority = TRUE;
				continue;
			}
		}
		if (fPriority)
			continue;
		if (nWait < 1000 && nWait < nBestWait)
		{
			ptBest = ptRequest;
			nBestWait = nWait;
			fDue = TRUE;
			continue;
		}
		if (fDue)
			continue;
		if (ptBest && ptBest->nPriority > ptRequest->nPriority)
			continue;
		dwDistance = 0;
		if (sgfFileSeekOrder)
		{
			ptOther = ptRequest->ptFile->ptArchive;
			dwBehind = 0;
			if (ptOther && dwPosition > ptOther->dwSectorSize)
				dwBehind = dwPosition - ptOther->dwSectorSize;
			if (ptOther == ptArchive)
			{
				if (ptRequest->dwSeekPosition < dwBehind)
					dwDistance = ptRequest->dwSeekPosition + 134217728;
				else
					dwDistance = ptRequest->dwSeekPosition - dwBehind;
			}
			else
				dwDistance = 0xFFFFFFFE;
		}
		if (!ptBest || ptRequest->nPriority > ptBest->nPriority || dwDistance < dwBest || (dwDistance == dwBest && nWait < nBestWait))
		{
			ptBest = ptRequest;
			nBestWait = nWait;
			dwBest = dwDistance;
		}
	}
	*pptRequest = ptBest;
	return fStream | fPriority | fDue;
}

void __fastcall SFileFillSoundBuffer(REQUEST *ptRequest)
{
	DWORD dwLocked;
	DWORD dwBytes;
	DWORD dwQueued;
	DWORD dwStart;
	AUDIOSTREAM *ptStream;

	s_critsect.Enter();
	if (IDirectSoundBuffer_Lock(ptRequest->pDsBuffer, ptRequest->dwBufferPosition, sgdwFileStreamBytes, (void **)&ptRequest->pbDest, &dwLocked, NULL, NULL, 0) >= 0 && dwLocked == sgdwFileStreamBytes)
	{
		dwBytes = dwLocked;
		if (ptRequest->dwBytesRead < dwBytes)
			dwBytes = ptRequest->dwBytesRead;
		SMemCopy(ptRequest->pbDest, s_soundreadbuffer, dwBytes);
		if (dwBytes < dwLocked)
			SMemFill(ptRequest->pbDest + dwBytes, dwLocked - dwBytes, ptRequest->ptStream->bSilence);
		IDirectSoundBuffer_Unlock(ptRequest->pDsBuffer, ptRequest->pbDest, dwLocked, NULL, 0);
		ptStream = ptRequest->ptStream;
		ptStream->dwBytesWritten = ptRequest->dwPosition - ptStream->dwDataOffset + dwLocked;
		ptStream = ptRequest->ptStream;
		if (ptStream->dwBytesWritten > ptStream->dwDataSize)
			ptStream->dwSilenceBytes = ptStream->dwBytesWritten - ptStream->dwDataSize;
		ptStream = ptRequest->ptStream;
		if (ptStream->dwState == 1)
		{
			dwQueued = ptRequest->dwBytes - ptStream->dwDataOffset + ptRequest->dwPosition;
			dwStart = ptStream->dwDataSize;
			if (dwStart > 65536)
				dwStart = 65536;
			if (dwStart >= ptStream->dwBufferSize)
				dwStart = ptStream->dwBufferSize;
			if (dwQueued >= dwStart)
			{
				IDirectSoundBuffer_Play(ptStream->pDsBuffer, 0, 0, DSBPLAY_LOOPING);
				ptRequest->ptStream->dwState = 2;
			}
		}
	}
	s_critsect.Leave();
}

REQUEST *__fastcall SFileQueueRequest(FILEREC *ptFile, DWORD dwPosition, BYTE *pbDest, BYTE *pbKey, LPDIRECTSOUNDBUFFER pBuffer, DWORD dwBufferPosition, AUDIOSTREAM *ptStream, DWORD dwBytes, DWORD dwDelay, BOOL fWaitCapped, HANDLE hEvent, BOOL fFree, BOOL fSignal, FILECALLBACK *ptCallback)
{
	REQUEST *ptRequest;
	DWORD dwTick;
	VALIDATEBEGIN;
	VALIDATE(pbDest || pBuffer);
	VALIDATEEND;
	s_critsect.Enter();
	ptRequest = s_cdreqlist.NewNode(LINK_BEFORE, 0, 0);

	dwTick = GetTickCount();
	ptRequest->ptFile = ptFile;
	ptRequest->hEvent = hEvent;
	ptRequest->dwPosition = dwPosition;
	ptRequest->dwSeekPosition =
		(ptFile->hFile != INVALID_HANDLE_VALUE)
		? dwPosition
		: ptFile->ptBlock->dwOffset + (dwPosition >> 1);
	ptRequest->dwDueTick = dwTick + dwDelay;
	ptRequest->nPriority = fWaitCapped;
	ptRequest->pbDest = pbDest;
	ptRequest->pbKey = pbKey;
	ptRequest->pDsBuffer = pBuffer;
	ptRequest->dwBufferPosition = dwBufferPosition;
	ptRequest->ptStream = ptStream;
	ptRequest->dwBytes = dwBytes;
	ptRequest->fFree = fFree;
	ptRequest->ptCallback = ptCallback;
	SFileAddRef(ptFile);
	SFileAudioStreamAddRef(ptStream);
	s_critsect.Leave();
	if (fSignal)
		SetEvent(s_cdevent);
	return ptRequest;
}

BOOL __fastcall SFileFindChunk(HANDLE hFile, DWORD dwTag, DWORD *pdwChunk)
{
	DWORD adwHeader[2];

	if (SFileReadFileEx2(hFile, adwHeader, sizeof(adwHeader), NULL, NULL, 0, NULL)) {
		while (1)
		{
			if (adwHeader[0] == dwTag)
				break;
			if (SFileSetFilePointer(hFile, adwHeader[1], NULL, FILE_CURRENT) == 0xFFFFFFFF)
				return FALSE;
			if (!SFileReadFileEx2(hFile, adwHeader, sizeof(adwHeader), NULL, NULL, 0, NULL))
				return FALSE;
		}
		pdwChunk[0] = adwHeader[1];
		pdwChunk[1] = SFileSetFilePointer(hFile, 0, NULL, FILE_CURRENT);
		return pdwChunk[1] != 0xFFFFFFFF; }
	return FALSE;
}

BOOL __stdcall SFileDdaDestroy(void)
{
	AUDIOSTREAM *ptStream;
	AUDIOSTREAM *ptNext;

	SFILETRACE(SFILETRACELOG, "SFileDdaDestroy()");
	s_critsect.Enter();
	s_dsoundmute = TRUE;
	s_critsect.Leave();
	while (s_cdthread && (sgptFileRequest || s_cdreqlist.Head()) && WaitForSingleObject(s_cdthread, 10) == WAIT_TIMEOUT)
		;
	s_critsect.Enter();
	for (ptStream = s_streamlist.Head(); ptStream; ptStream = ptNext)
	{
		ptNext = ptStream->m_link.Next();
		s_streamlist.UnlinkNode(ptStream);
		SFileAudioStreamRelease(ptStream);
	}
	s_directsound = NULL;
	s_dsoundmute = FALSE;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileDdaEnd(HANDLE hFile)
{
	FILEREC *ptFile;
	AUDIOSTREAM *ptStream;
	AUDIOSTREAM *ptNext;

	SFILETRACE(SFILETRACELOG, "SFileDdaEnd(0x%x)");
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	for (ptStream = s_streamlist.Head(); ptStream; ptStream = ptNext)
	{
		ptNext = ptStream->m_link.Next();
		if (ptStream->ptFile != ptFile)
			continue;
		if (sgptFileRequest && sgptFileRequest->pDsBuffer && sgptFileRequest->pDsBuffer == ptStream->pDsBuffer)
			sgptFileRequest->pDsBuffer = NULL;
		SFileCancelRequests(NULL, ptStream->pDsBuffer);
		s_streamlist.UnlinkNode(ptStream);
		SFileAudioStreamRelease(ptStream);
	}
	ptFile->fStreaming = FALSE;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileDdaGetPos(HANDLE hFile, DWORD *pdwPosition, DWORD *pdwMaxPosition)
{
	BOOL fResult;
	DWORD dwPosition;
	DWORD dwMaxPosition;
	AUDIOSTREAM *ptStream;

	SFILETRACE(SFILETRACELOG, "SFileDdaGetPos(0x%x,*position,*maxposition)");
	fResult = FALSE;
	dwPosition = 0;
	dwMaxPosition = 0;
	s_critsect.Enter();
	if (SFileValidateHandle(hFile, (void **)&hFile))
	{
		ptStream = SFileAudioStreamFind((FILEREC *)hFile);
		if (!ptStream)
			SErrSetLastError(0x85100072);
		else
		{
			dwMaxPosition = ptStream->dwDataSize;
			if (ptStream->dwState == 4)
				SErrSetLastError(0x85100072);
			else
			{
				fResult = TRUE;
				if (ptStream->dwState != 0 && ptStream->dwState != 1)
				{
					SFileAudioStreamPosition(ptStream);
					dwPosition = ptStream->dwBytesPlayed;
				}
			}
		}
	}
	if (pdwPosition)
		*pdwPosition = dwPosition;
	if (pdwMaxPosition)
		*pdwMaxPosition = dwMaxPosition;
	s_critsect.Leave();
	return fResult;
}

BOOL __stdcall SFileDdaGetVolume(HANDLE hFile, LONG *plVolume, LONG *plPan)
{
	FILEREC *ptFile;
	AUDIOSTREAM *ptStream;

	SFILETRACE(SFILETRACELOG, "SFileDdaGetVolume(0x%x,*volume,*pan)");
	if (plVolume)
		*plVolume = 0;
	if (plPan)
		*plPan = 0;
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	ptStream = SFileAudioStreamFind(ptFile);
	if (!ptStream)
	{
		SErrSetLastError(0x85100072);
		s_critsect.Leave();
		return FALSE;
	}
	if (ptStream->lVolume == 2147483647)
		IDirectSoundBuffer_GetVolume(ptStream->pDsBuffer, &ptStream->lVolume);
	if (ptStream->lPan == 2147483647)
		IDirectSoundBuffer_GetPan(ptStream->pDsBuffer, &ptStream->lPan);
	if (plVolume)
		*plVolume = ptStream->lVolume;
	if (plPan)
		*plPan = ptStream->lPan;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileDdaInitialize(LPDIRECTSOUND pDirectSound)
{
	VALIDATEBEGIN;
	VALIDATE(pDirectSound);
	VALIDATEEND;
	SFILETRACE(SFILETRACELOG, "SFileDdaInitialize(0x%x)");
	s_directsound = pDirectSound;
	return TRUE;
}

BOOL __stdcall SFileDdaSetVolume(HANDLE hFile, LONG lVolume, LONG lPan)
{
	FILEREC *ptFile;
	AUDIOSTREAM *ptStream;

	SFILETRACE(SFILETRACELOG, "SFileDdaSetVolume(0x%x,%d,%d)");
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	ptStream = SFileAudioStreamFind(ptFile);
	if (!ptStream)
	{
		s_critsect.Leave();
		SErrSetLastError(0x85100072);
		return FALSE;
	}
	if (lVolume != 2147483647 && lVolume != ptStream->lVolume)
	{
		ptStream->lVolume = lVolume;
		IDirectSoundBuffer_SetVolume(ptStream->pDsBuffer, lVolume);
	}
	if (lPan != 2147483647 && lPan != ptStream->lPan)
	{
		ptStream->lPan = lPan;
		IDirectSoundBuffer_SetPan(ptStream->pDsBuffer, lPan);
	}
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileDestroy(void)
{
	REQUEST *ptRequest;
	AUDIOSTREAM *ptStream;
	FILEREC *ptFile;
	ARCHIVEREC *ptArchive;

	SFILETRACE(SFILETRACELOG, "SFileDestroy()");
	SFileDdaDestroy();
	if (s_cdthread)
	{
		s_cdshutdown = TRUE;
		SetEvent(s_cdevent);
		WaitForSingleObject(s_cdthread, 1000);
		if (s_cdevent)
		{
			CloseHandle(s_cdevent);
			s_cdevent = NULL;
		}
		if (s_cdthread)
		{
			CloseHandle(s_cdthread);
			s_cdthread = NULL;
		}
	}
	if (sgptFileRequest)
	{
		delete sgptFileRequest;
		sgptFileRequest = NULL;
	}
	while ((ptRequest = s_cdreqlist.Head()) != NULL)
		delete ptRequest;
	while ((ptStream = s_streamlist.Head()) != NULL)
	{
		SFILETRACE(SFILETRACELOG, "  reporting resource leak 0x%x");
		SErrReportUnreleasedHandle("AUDIOSTREAM");
		delete ptStream;
	}
	while ((ptFile = s_filelist.Head()) != NULL)
	{
		SFILETRACE(SFILETRACELOG, "  reporting resource leak 0x%x");
		SErrReportUnreleased("HSFILE", ptFile->szName);
		delete ptFile;
	}
	while ((ptArchive = s_archivelist.Head()) != NULL)
	{
		SFILETRACE(SFILETRACELOG, "  reporting resource leak 0x%x");
		SErrReportUnreleased("HSARCHIVE", ptArchive->szFileName);
		delete ptArchive;
	}
	if (s_hashsource)
	{
#line 3631
		SMemFree(s_hashsource, D2_THIS_FILE, __LINE__, 0);
		s_hashsource = NULL;
	}
	if (s_explodebuffer)
	{
#line 3637
		SMemFree(s_explodebuffer, D2_THIS_FILE, __LINE__, 0);
		s_explodebuffer = NULL;
	}
	if (s_soundreadbuffer)
	{
#line 3643
		SMemFree(s_soundreadbuffer, D2_THIS_FILE, __LINE__, 0);
		s_soundreadbuffer = NULL;
	}
	return TRUE;
}

BOOL __stdcall SFileEnableDirectAccess(DWORD dwFlags)
{
	SFILETRACE(SFILETRACELOG, "SFileEnableDirectAccess(%u)");
	s_directaccess = dwFlags;
	return TRUE;
}

void __stdcall SFileEnableSeekOptimization(BOOL fEnable)
{
	SFILETRACE(SFILETRACELOG, "SFileEnableSeekOptimization(%u)");
	sgfFileSeekOrder = fEnable;
}

BOOL __stdcall SFileGetArchiveInfo(HANDLE hArchive, int *pnPriority, BOOL *pfCdRom)
{
	ARCHIVEREC *ptArchive;

	SFILETRACE(SFILETRACELOG, "SFileGetArchiveInfo(0x%x,*priority,*cdrom)");
	if (pnPriority)
		*pnPriority = 0;
	if (pfCdRom)
		*pfCdRom = FALSE;
	s_critsect.Enter();
	if (!SFileValidateHandle(hArchive, (void **)&ptArchive))
	{
		s_critsect.Leave();
		return FALSE;
	}
	if (pnPriority)
		*pnPriority = ptArchive->nPriority;
	if (pfCdRom)
		*pfCdRom = ptArchive->dwReadMode == 3;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileGetArchiveName(HANDLE hArchive, char *pszBuffer, DWORD dwBufferChars)
{
	ARCHIVEREC *ptArchive;
	BOOL fValid;

	SFILETRACE(SFILETRACELOG, "SFileGetArchiveName(0x%x,0x%x,%u)");
	fValid = FALSE;
	if (pszBuffer)
	{
		*pszBuffer = 0;
		s_critsect.Enter();
		if (!SFileValidateHandle(hArchive, (void **)&ptArchive))
		{
			s_critsect.Leave();
			return FALSE;
		}
		fValid = TRUE;
	}
	if (!fValid)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	SStrCopy(pszBuffer, ptArchive->szFileName, dwBufferChars);
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileGetBasePath(char *pszBuffer, DWORD dwBufferChars)
{
	SFILETRACE(SFILETRACELOG, "SFileGetBasePath(0x%x,%u)");
	s_critsect.Enter();
	if (!s_basepath[0])
		SFileInitBasePath();
	SStrCopy(pszBuffer, s_basepath, dwBufferChars);
	s_critsect.Leave();
	return TRUE;
}

void __fastcall SFileInitBasePath(void)
{
	char *pszSlash;

	GetModuleFileNameA(GetModuleHandleA(NULL), s_basepath, MAX_PATH);
	pszSlash = SStrChr(s_basepath, '\\');
	while (pszSlash && SStrChr(pszSlash + 1, '\\'))
		pszSlash = SStrChr(pszSlash + 1, '\\');
	if (pszSlash)
		*pszSlash = 0;
	SStrAppend(s_basepath, "\\", MAX_PATH);
}

BOOL __stdcall SFileGetFileArchive(HANDLE hFile, HANDLE *phArchive)
{
	FILEREC *ptFile;
	BOOL fValid;

	SFILETRACE(SFILETRACELOG, "SFileGetFileArchive(0x%x,*archive)");
	fValid = FALSE;
	if (phArchive)
	{
		*phArchive = NULL;
		s_critsect.Enter();
		if (!SFileValidateHandle(hFile, (void **)&ptFile))
		{
			s_critsect.Leave();
			return FALSE;
		}
		fValid = TRUE;
	}
	if (!fValid)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	*phArchive = (HANDLE)ptFile->ptArchive;
	s_critsect.Leave();
	return TRUE;
}

// Unreferenced and not exported (the linker drops it); 1.14d has a function that reads this field at this place; 1.08, 1.09d and 1.10 want a row of about
// 96 bytes here. FIT: the text.
BOOL __stdcall SFileGetFileCrc(HANDLE hFile, DWORD *pdwCrc)
{
	FILEREC *ptFile;

	s_critsect.Enter();
	if (!pdwCrc || !SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	*pdwCrc = ptFile->ptBlock->dwCrc32;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileGetFileName(HANDLE hFile, char *pszBuffer, DWORD dwBufferChars)
{
	FILEREC *ptFile;
	BOOL fValid;

	SFILETRACE(SFILETRACELOG, "SFileGetFileName(0x%x,0x%x,%u)");
	fValid = FALSE;
	if (pszBuffer)
	{
		*pszBuffer = 0;
		s_critsect.Enter();
		if (!SFileValidateHandle(hFile, (void **)&ptFile))
		{
			s_critsect.Leave();
			return FALSE;
		}
		fValid = TRUE;
	}
	if (!fValid)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	SStrCopy(pszBuffer, ptFile->szName, dwBufferChars);
	s_critsect.Leave();
	return TRUE;
}

DWORD __stdcall SFileGetFileSize(HANDLE hFile, DWORD *pdwFileSizeHigh)
{
	FILEREC *ptFile;
	DWORD dwSize;

	SFILETRACE(SFILETRACELOG, "SFileGetFileSize(0x%x,*filesizehigh)");
	if (pdwFileSizeHigh)
		*pdwFileSizeHigh = 0;
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return 0xFFFFFFFF;
	}
	if (ptFile->hFile != INVALID_HANDLE_VALUE)
	{
		s_critsect.Leave();
		return GetFileSize(ptFile->hFile, pdwFileSizeHigh);
	}
	dwSize = ptFile->ptBlock->dwSize;
	s_critsect.Leave();
	return dwSize;
}

// Unreferenced and not exported (the linker drops it); 1.14d has it live at this place. It is the one user of GetFileTime, which the Rich header counts.
BOOL __stdcall SFileGetFileStamp(HANDLE hFile, FILETIME *pftTime)
{
	FILEREC *ptFile;
	BOOL fResult;

	VALIDATEBEGIN;
	VALIDATE(pftTime);
	VALIDATEEND;
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}
	if (ptFile->hFile != INVALID_HANDLE_VALUE)
	{
		s_critsect.Leave();
		fResult = GetFileTime(ptFile->hFile, NULL, NULL, pftTime);
		return fResult;
	}
	*pftTime = ptFile->ptBlock->ftTime;
	s_critsect.Leave();
	return TRUE;
}

BOOL __stdcall SFileLoadFile(const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, LPOVERLAPPED ptOverlapped)
{
	return SFileLoadFileFromPriority(NULL, pszName, ppBuffer, pdwSize, dwExtra, SFileOpenFlags(), ptOverlapped, 0);
}

DWORD __fastcall SFileOpenFlags(void)
{
	DWORD dwFlags;

	dwFlags = 0;
	if (s_directaccess & 1)
		dwFlags = 1;
	if (s_directaccess & 2)
		dwFlags |= 2;
	if (!s_archivelist.Head() && !s_directaccess)
		dwFlags |= 1;
	return dwFlags;
}

BOOL __stdcall SFileLoadFileFrom(HANDLE hArchive, const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, DWORD dwFlags, LPOVERLAPPED ptOverlapped)
{
	return SFileLoadFileFromPriority(hArchive, pszName, ppBuffer, pdwSize, dwExtra, dwFlags, ptOverlapped, 0);
}

BOOL __stdcall SFileLoadFileFromPriority(HANDLE hArchive, const char *pszName, void **ppBuffer, DWORD *pdwSize, DWORD dwExtra, DWORD dwFlags, LPOVERLAPPED ptOverlapped, int nPriority)
{
	HANDLE hFile;
	DWORD dwSize;
	BYTE *pbBuffer;

	VALIDATEBEGIN;
	VALIDATE(pszName);
	if (ppBuffer)
		*ppBuffer = NULL;
	else VALIDATE(0);
	VALIDATEEND;
	if (pdwSize)
		*pdwSize = 0;
	pbBuffer = NULL;
	hFile = NULL;
	if (SFileOpenFileEx(hArchive, pszName, dwFlags, &hFile))
	{
		dwSize = SFileGetFileSize(hFile, NULL);
#line 3933
		pbBuffer = (BYTE *)SMemAlloc(dwSize + dwExtra, D2_THIS_FILE, __LINE__, 0);
		if (SFileReadFileEx2(hFile, pbBuffer, dwSize, NULL, ptOverlapped, nPriority, NULL))
		{
			if (dwExtra)
				SMemZero(pbBuffer + dwSize, dwExtra);
			*ppBuffer = pbBuffer;
			if (pdwSize)
				*pdwSize = dwSize;
		}
		else if (pbBuffer)
#line 3946
			SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
	}
	if (hFile)
		SFileCloseFile(hFile);
	return *ppBuffer != NULL;
}

static inline BOOL SFileIsGameDisc(const char *pszPath)
{
	char szRoot[4];
	DWORD dwSectorsPerCluster;
	DWORD dwBytesPerSector;
	DWORD dwFreeClusters;
	DWORD dwTotalClusters;
	DWORD dwFsFlags;
	DWORD dwSum;
	WORD wSum;
	UINT uDriveType;
	char szFileSystem[MAX_PATH];

	SStrCopy(szRoot, pszPath, sizeof(szRoot));
	uDriveType = GetDriveTypeA(szRoot);
	dwFsFlags = 0;
	SMemZero(szFileSystem, MAX_PATH);
	if (!GetVolumeInformationA(szRoot, NULL, 0, NULL, NULL, &dwFsFlags, szFileSystem, MAX_PATH))
		return FALSE;
	dwSectorsPerCluster = 0;
	dwBytesPerSector = 0;
	dwFreeClusters = 0;
	dwTotalClusters = 0;
	if (!GetDiskFreeSpaceA(szRoot, &dwSectorsPerCluster, &dwBytesPerSector, &dwFreeClusters, &dwTotalClusters))
		return FALSE;
	dwSum = (dwFsFlags & FILE_UNICODE_ON_DISK) ^ *(DWORD *)szFileSystem ^ dwFreeClusters ^
		dwBytesPerSector ^ uDriveType;
	wSum = HIWORD(dwSum) ^ LOWORD(dwSum);
	return wSum == 7936 || wSum == 2053;
}

BOOL __stdcall SFileOpenArchive(const char *pszName, int nPriority, DWORD dwFlags, HANDLE *phArchive)
{
	BOOL fCdRom;
	BOOL fNeedCdRom;
	HANDLE hFile;
	ARCHIVEREC *ptArchive;
	ARCHIVEREC *ptBefore;
	MPQHEADER *ptHeader;
	BYTE *pbBuffer;
	DWORD dwBufferStart;
	DWORD dwBufferBytes;
	DWORD dwTableRead;
	DWORD i;
	DWORD dwOffset;
	char szPath[MAX_PATH];

	VALIDATEBEGIN;
	if (!phArchive)
		VALIDATE(0);
	else
		*phArchive = NULL;
	VALIDATE(pszName);
	VALIDATE(*pszName);
	VALIDATEEND;
	SFILETRACE(SFILETRACELOG, "SFileOpenArchive(\"%s\",%d,%x,*handle)");
	s_critsect.Enter();
	SFileBuildCryptTable();
	SStrCopy(szPath, pszName, MAX_PATH);
	szPath[MAX_PATH - 1] = 0;
	if (!SFileExists(szPath))
	{
		if (*pszName == '\\' || strstr(pszName, ":\\") || strstr(pszName, "\\\\"))
			SStrCopy(szPath, pszName, MAX_PATH);
		else
			SFileFullPath(pszName, szPath, FALSE);
	}

	fCdRom = SFileIsGameDisc(szPath);
	fNeedCdRom = dwFlags & 1;
	if (fNeedCdRom && !fCdRom)
	{
		SErrSetLastError(ERROR_INVALID_DRIVE);
		s_critsect.Leave();
		return FALSE;
	}
	hFile = CreateFileA(szPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
	{
		s_critsect.Leave();
		return FALSE;
	}
	ptArchive = s_archivelist.NewNode(0, 0, 0);
	SStrCopy(ptArchive->szFileName, szPath, MAX_PATH);
	ptArchive->hFile = hFile;
	ptArchive->nRefCount = 1;

	ptArchive->nPriority = nPriority;
	if (fCdRom)
		ptArchive->dwReadMode = 3;
	else if (dwFlags & 2)
		ptArchive->dwReadMode = 1;
	else
		ptArchive->dwReadMode = 0;

#line 4031
	ptArchive->ptHeader = (MPQHEADER *)SMemAlloc(sizeof(MPQHEADER), D2_THIS_FILE, __LINE__, 0);
	ptArchive->dwArchiveOffset = 0;
#line 4036
	pbBuffer = (BYTE *)SMemAlloc(4096, D2_THIS_FILE, __LINE__, 0);
	dwBufferStart = 0;
	dwBufferBytes = 0;
	for (;;)
	{
		if (ptArchive->dwArchiveOffset >= dwBufferStart + dwBufferBytes)
		{
			DWORD dwRead;

			dwBufferStart = ptArchive->dwArchiveOffset;
			SetFilePointer(hFile, ptArchive->dwArchiveOffset, NULL, FILE_BEGIN);
			dwRead = 0;
			ReadFile(hFile, pbBuffer, 4096, &dwRead, NULL);
			if (dwRead < sizeof(MPQHEADER))
			{
				delete ptArchive;
				SErrSetLastError(0x8510006C);
				s_critsect.Leave();
#line 4063
				SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);
				return FALSE;
			}
			dwBufferBytes = dwRead;
		}
		SMemCopy(ptArchive->ptHeader, pbBuffer + (ptArchive->dwArchiveOffset - dwBufferStart), sizeof(MPQHEADER));
		ptHeader = ptArchive->ptHeader;
		if (ptHeader->dwMagic == 441536589 && ptHeader->dwHeaderSize >= sizeof(MPQHEADER))
			break;
		ptArchive->dwArchiveOffset += 512;
	}
#line 4102
	SMemFree(pbBuffer, D2_THIS_FILE, __LINE__, 0);

	ptArchive->dwSectorSize = 512 << (BYTE)ptArchive->ptHeader->wSectorSizeShift;
#line 4107
	ptArchive->pbCache = (BYTE *)SMemAlloc(ptArchive->dwSectorSize, D2_THIS_FILE, __LINE__, 0);
	ptArchive->ptHashTable = (HASHENTRY *)SMemAlloc(ptArchive->ptHeader->dwHashTableEntries * sizeof(HASHENTRY),
#line 4116
		D2_THIS_FILE, __LINE__, 0);
	SFileReadRetry(ptArchive->ptHeader->dwHashTableOffset + ptArchive->dwArchiveOffset, &ptArchive->dwFilePosition, hFile, ptArchive->ptHashTable, ptArchive->ptHeader->dwHashTableEntries * sizeof(HASHENTRY), &dwTableRead, ptArchive->szFileName);
	SFileDecrypt((DWORD *)ptArchive->ptHashTable, ptArchive->ptHeader->dwHashTableEntries * sizeof(HASHENTRY), SFileHashName("(hash table)", 3));
	ptArchive->ptBlockTable = (BLOCKENTRY *)SMemAlloc(ptArchive->ptHeader->dwBlockTableEntries * sizeof(BLOCKENTRY),
#line 4141
		D2_THIS_FILE, __LINE__, 0);
	SFileReadRetry(ptArchive->ptHeader->dwBlockTableOffset + ptArchive->dwArchiveOffset, &ptArchive->dwFilePosition, hFile, ptArchive->ptBlockTable, ptArchive->ptHeader->dwBlockTableEntries * sizeof(BLOCKRECORD), &dwTableRead, ptArchive->szFileName);
	SFileDecrypt((DWORD *)ptArchive->ptBlockTable, ptArchive->ptHeader->dwBlockTableEntries * sizeof(BLOCKRECORD), SFileHashName("(block table)", 3));
	SFileExpandBlockTable(ptArchive->ptBlockTable, ptArchive->ptHeader->dwBlockTableEntries);
	if (ptArchive->dwArchiveOffset)
	{
		for (i = 0; i < ptArchive->ptHeader->dwBlockTableEntries; i++)
		{
			dwOffset = ptArchive->ptBlockTable[i].dwOffset;
			if (dwOffset)
				ptArchive->ptBlockTable[i].dwOffset = ptArchive->dwArchiveOffset + dwOffset;
		}
	}
	for (ptBefore = s_archivelist.Head(); ptBefore; ptBefore = ptBefore->m_link.Next())
	{
		if (ptBefore->nPriority <= nPriority)
			break;
	}
	s_archivelist.LinkNode(ptArchive, LINK_BEFORE, ptBefore);
	if (ptArchive->dwReadMode)
		SFileStartThread();
	else if (fNeedCdRom && !fCdRom)
	{
		SFileCloseArchive(ptArchive);
		SErrSetLastError(ERROR_INVALID_DRIVE);
		s_critsect.Leave();
		return FALSE;
	}
	*phArchive = ptArchive;
	s_critsect.Leave();
	SFileLoadAttributes(ptArchive, ptArchive->ptBlockTable, ptArchive->ptHeader->dwBlockTableEntries);
	return TRUE;
}

void __fastcall SFileExpandBlockTable(BLOCKENTRY *ptTable, DWORD dwEntries)
{
	BLOCKENTRY *ptDest;
	BLOCKRECORD *ptSource;
	DWORD i;

	ptSource = &((BLOCKRECORD *)ptTable)[dwEntries - 1];
	ptDest = &ptTable[dwEntries - 1];
	for (i = 1; i < dwEntries; i++)
	{
		memmove(ptDest, ptSource, sizeof(BLOCKRECORD));
		ptDest->ftTime.dwHighDateTime = 0;
		ptDest->ftTime.dwLowDateTime = 0;
		ptDest->dwCrc32 = 0;
		ptDest--;
		ptSource--;
	}
	if (dwEntries)
	{
		ptDest->ftTime.dwHighDateTime = 0;
		ptDest->ftTime.dwLowDateTime = 0;
		ptDest->dwCrc32 = 0;
	}
}

BOOL __fastcall SFileLoadAttributes(ARCHIVEREC *ptArchive, BLOCKENTRY *ptTable, DWORD dwEntries)
{
	BOOL fResult;
	HANDLE hFile;
	DWORD dwSize;
	ATTRIBHEADER *ptHeader;
	DWORD dwExpected;
	DWORD dwFlags;
	BYTE *pbData;
	DWORD i;

	fResult = FALSE;
	if (SFileOpenFileEx(ptArchive, "(attributes)", 0, &hFile))
	{
		dwSize = SFileGetFileSize(hFile, NULL);
#line 1574
		ptHeader = (ATTRIBHEADER *)SMemAlloc(dwSize, D2_THIS_FILE, __LINE__, 0);
		if (SFileReadFile(hFile, ptHeader, dwSize, NULL, NULL))
		{
			dwExpected = sizeof(ATTRIBHEADER);
			if (dwSize >= dwExpected)
			{
				pbData = (BYTE *)(ptHeader + 1);
				dwFlags = ptHeader->dwFlags;
				if (dwFlags & ATTRIB_CRC32)
					dwExpected += dwEntries * sizeof(DWORD);
				if (dwFlags & ATTRIB_FILETIME)
					dwExpected += dwEntries * sizeof(FILETIME);
				if (dwSize == dwExpected)
				{
					if (dwFlags & ATTRIB_CRC32)
					{
						for (i = 0; i < dwEntries; i++)
						{
							ptTable[i].dwCrc32 = *(DWORD *)pbData;
							pbData += sizeof(DWORD);
						}
					}
					if (dwFlags & ATTRIB_FILETIME)
					{
						for (i = 0; i < dwEntries; i++)
						{
							ptTable[i].ftTime = *(FILETIME *)pbData;
							pbData += sizeof(FILETIME);
						}
					}
					fResult = TRUE;
				}
			}
		}
#line 1604
		SFILEFREEUSED(ptHeader);
		SFileCloseFile(hFile);
	}
	return fResult;
}

BOOL __fastcall SFileExists(const char *pszPath)
{
	return !(GetFileAttributesA(pszPath) & FILE_ATTRIBUTE_DIRECTORY);
}

void __fastcall SFileFullPath(const char *pszName, char *pszPath, BOOL fNameOnly)
{
	char *pszSlash;
	char szJoined[MAX_PATH];

	if (!s_basepath[0])
		SFileInitBasePath();
	if (fNameOnly)
	{
		pszSlash = SStrChrR(pszName, '\\');
		if (pszSlash)
			pszName = pszSlash + 1;
	}
	wsprintfA(szJoined, "%s%s", s_basepath, pszName);
	_fullpath(pszPath, szJoined, MAX_PATH);
}

void __fastcall SFileBuildCryptTable(void)
{
	DWORD dwSeed;
	DWORD dwHigh;
	int i;
	int j;

	if (s_hashsource)
		return;
	dwSeed = 1048577;
	SFileAllocHashSource();
	for (i = 0; i < 256; i++)
	{
		for (j = 0; j < 5; j++)
		{
			dwSeed = (dwSeed * 125 + 3) % 2796203;
			dwHigh = dwSeed & 65535;
			dwSeed = (dwSeed * 125 + 3) % 2796203;
			s_hashsource[i + j * 256] = (dwHigh << 16) | (dwSeed & 65535);
		}
	}
}

BOOL __stdcall SFileOpenFile(const char *pszName, HANDLE *phFile)
{
	return SFileOpenFileEx(NULL, pszName, SFileOpenFlags(), phFile);
}

BOOL __stdcall SFileOpenFileEx(HANDLE hArchive, const char *pszName, DWORD dwFlags, HANDLE *phFile)
{
	BOOL fResult;
	BOOL fDisk;
	HANDLE hFile;
	FILEREC *ptFile;
	ARCHIVEREC *ptArchive;
	ARCHIVEREC *ptFirst;
	DWORD dwIndex;
	BLOCKENTRY *ptBlock;
	const char *pszBase;
	DWORD dwKey;
	DWORD dwSectors;
	DWORD *pdwTable;
	char szPath[MAX_PATH];

	VALIDATEBEGIN;
	if (!phFile)
		VALIDATE(0);
	else
		*phFile = NULL;
	VALIDATE(pszName);
	VALIDATE(*pszName);
	VALIDATEEND;
	SFILETRACE(SFILETRACELOG, "SFileOpenFileEx(0x%x,\"%s\",0x%x,*handle)");
	SFILEASSERT(pszName);
	s_critsect.Enter();
	SFileBuildCryptTable();
	fResult = FALSE;

	fDisk = FALSE;
	if (dwFlags & 3)
	{
		if (dwFlags & 2)
		{
			SFileFullPath(pszName, szPath, TRUE);
			fDisk = SFileExists(szPath);
		}
		if (!fDisk && (dwFlags & 1))
		{
			if (*pszName == '\\' || strstr(pszName, ":\\") || strstr(pszName, "\\\\"))
				SStrCopy(szPath, pszName, MAX_PATH);
			else
				SFileFullPath(pszName, szPath, FALSE);
			fDisk = SFileExists(szPath);
		}
	}
	if (fDisk)
	{
		hFile = CreateFileA(szPath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
		if (hFile != INVALID_HANDLE_VALUE)
		{
			if (dwFlags & 4)
				*phFile = hFile;
			else
			{
				ptFile = s_filelist.NewNode(LINK_AFTER, 0, 0);
				SStrCopy(ptFile->szName, pszName, MAX_PATH);
				ptFile->hFile = hFile;
				ptFile->nRefCount = 1;
				ptFile->fCrc = FALSE;
				*phFile = ptFile;
			}
			fResult = TRUE;
			goto done;
		}
	}

	ptArchive = NULL;
	if (hArchive && !SFileValidateHandle(hArchive, (void **)&ptArchive))
		goto done;
	if (!ptArchive)
	{
		ptFirst = s_archivelist.Head();
		if (!ptFirst || !s_hashsource)
		{
			SErrSetLastError(ERROR_FILE_NOT_FOUND);
			goto done;
		}
		ptArchive = ptFirst;
		do
		{
			dwIndex = SFileFindHash(ptArchive, pszName, sgwFileLocale, sgbFilePlatform);
			if (dwIndex == 0xFFFFFFFF)
				ptArchive = ptArchive->m_link.Next();
		} while (ptArchive && dwIndex == 0xFFFFFFFF);
		if (!ptArchive)
		{
			SErrSetLastError(ERROR_FILE_NOT_FOUND);
			goto done;
		}
	}
	dwIndex = SFileFindHash(ptArchive, pszName, sgwFileLocale, sgbFilePlatform);
	if (dwIndex == 0xFFFFFFFF)
		SErrSetLastError(ERROR_FILE_NOT_FOUND);
	else
	{
		ptBlock = SFileHashBlock(ptArchive, dwIndex);
		if (!(ptBlock->dwFlags & FILE_EXISTS))
			SErrSetLastError(ERROR_FILE_INVALID);
		else if (dwFlags & 4)
		{
			if (ptBlock->dwFlags & (FILE_COMPRESSED | FILE_ENCRYPTED))
				SErrSetLastError(ERROR_FILE_INVALID);
			else
			{
				hFile = CreateFileA(ptArchive->szFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
				*phFile = hFile;
				fResult = hFile != INVALID_HANDLE_VALUE;
				if (fResult)
					SetFilePointer(hFile, ptBlock->dwOffset, NULL, FILE_BEGIN);
				else
					SErrSetLastError(ERROR_FILE_NOT_FOUND);
			}
		}
		else
		{
			pszBase = pszName;
			while (SStrChr(pszBase, ':'))
				pszBase = SStrChr(pszBase, ':') + 1;
			while (SStrChr(pszBase, '\\'))
				pszBase = SStrChr(pszBase, '\\') + 1;
			dwKey = SFileHashName(pszBase, 3);
			if (ptBlock->dwFlags & FILE_FIXKEY)
				dwKey = (dwKey + ptBlock->dwOffset - ptArchive->dwArchiveOffset) ^ ptBlock->dwSize;
			dwSectors = (ptBlock->dwSize + ptArchive->dwSectorSize - 1) / ptArchive->dwSectorSize;
			pdwTable = NULL;
			if (ptBlock->dwFlags & FILE_COMPRESSED)
#line 4375
				pdwTable = (DWORD *)SMemAlloc((dwSectors + 1) * sizeof(DWORD), D2_THIS_FILE, __LINE__, 0);
			ptFile = s_filelist.NewNode(LINK_AFTER, 0, 0);
			SStrCopy(ptFile->szName, pszName, MAX_PATH);
			ptFile->hFile = INVALID_HANDLE_VALUE;
			ptFile->ptArchive = ptArchive;
			ptFile->ptBlock = ptBlock;
			ptFile->dwKey = dwKey;
			ptFile->dwNumSectors = dwSectors;
			ptFile->pdwSectorOffsets = pdwTable;
#line 4386
			ptFile->pbReadBuffer = (BYTE *)SMemAlloc(4096, D2_THIS_FILE, __LINE__, 0);
			ptFile->nRefCount = 1;
			ptFile->fCrc = ptBlock->dwCrc32 != 0;
			ptFile->dwCrcState = FILECRC_OFF;
			SFileArchiveAddRef(ptArchive);
			*phFile = ptFile;
			fResult = TRUE;
		}
	}
done:
	s_critsect.Leave();
	return fResult;
}

inline DWORD __fastcall SFileHashName(const char *pszName, DWORD dwType)
{
	DWORD dwSeed1;
	DWORD dwSeed2;

	dwSeed1 = 2146271213;
	dwSeed2 = 0xEEEEEEEE;
	while (pszName && *pszName)
	{
		char chUpper = toupper(*pszName++);
		dwSeed1 = (dwSeed1 + dwSeed2) ^ *(s_hashsource + (dwType << 8) + chUpper);
		dwSeed2 += chUpper + dwSeed1 + (dwSeed2 << 5) + 3;
	}
	return dwSeed1;
}

void __stdcall SFilePrioritizeRequest(void *pKey, int nPriority)
{
	VALIDATEBEGIN;
	VALIDATE(pKey);
	VALIDATEENDVOID;
	SFILETRACE(SFILETRACELOG, "SFilePrioritizeRequest(0x%x,%d)");
	SFilePrioritizeRequests(pKey, nPriority);
	if (nPriority >= 1)
		SetEvent(s_cdevent);
}

void __fastcall SFilePrioritizeRequests(void *pKey, int nPriority)
{
	REQUEST *ptRequest;
	REQUEST *ptPrevious;
	BOOL fWasUrgent;
	int nFirst;

	if (!pKey)
		return;
	s_critsect.Enter();
	ptPrevious = NULL;
	nFirst = StormMax((int)s_cdreqlist.m_terminator.m_next, 0);
	for (ptRequest = (REQUEST *)nFirst; (INT_PTR)ptRequest > 0; ptRequest = s_cdreqlist.LinkNext(ptRequest))
	{
		if (ptRequest->pbKey == pKey)
		{
			fWasUrgent = ptRequest->nPriority >= 1;
			ptRequest->nPriority = nPriority;
			if (ptPrevious && nPriority >= 1 && !fWasUrgent)
				SFileMergeRequests(ptPrevious, ptRequest);
			ptPrevious = ptRequest;
		}
	}
	s_critsect.Leave();
}

void __fastcall SFileMergeRequests(REQUEST *ptFirst, REQUEST *ptSecond)
{
	if (ptFirst->pbKey != ptSecond->pbKey)
		return;
	if (ptFirst->dwPosition + ptFirst->dwBytes != ptSecond->dwPosition)
		return;
	if (ptFirst->dwBytes + ptSecond->dwBytes > 1048576)
		return;
	if (!ptFirst->fFree)
		return;
	if ((DWORD)ptFirst->hEvent | (DWORD)ptFirst->pDsBuffer | (DWORD)ptFirst->ptStream | ptFirst->dwBytesRead | (DWORD)ptFirst->ptCallback | (DWORD)ptSecond->pDsBuffer | (DWORD)ptSecond->ptStream | ptSecond->dwBytesRead)
		return;
	ptSecond->dwPosition = ptFirst->dwPosition;
	ptSecond->dwSeekPosition = ptFirst->dwSeekPosition;
	ptSecond->dwDueTick = ptFirst->dwDueTick;
	ptSecond->pbDest = ptFirst->pbDest;
	ptSecond->dwBytes += ptFirst->dwBytes;
	delete ptFirst;
}

BOOL __stdcall SFileReadFile(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped)
{
	return SFileReadFileEx2(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, 0, NULL);
}

BOOL __stdcall SFileReadFileEx(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped, FILECALLBACK *ptCallback)
{
	return SFileReadFileEx2(hFile, pBuffer, dwBytes, pdwRead, ptOverlapped, 0, ptCallback);
}

BOOL __stdcall SFileReadFileEx2(HANDLE hFile, void *pBuffer, DWORD dwBytes, DWORD *pdwRead, LPOVERLAPPED ptOverlapped, int nPriority, FILECALLBACK *ptCallback)
{
	if (pdwRead)
		*pdwRead = 0;
	VALIDATEBEGIN;
	VALIDATE(pBuffer);
	VALIDATEEND;
	SFILETRACE(SFILETRACELOG, "SFileReadFileEx2(0x%x,0x%x,%u,*bytesread,0x%x,%d,0x%x)");

	FILEREC *ptFile;
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return FALSE;
	}

	if (!dwBytes)
	{
		if (ptOverlapped && ptOverlapped->hEvent)
			SetEvent(ptOverlapped->hEvent);
		s_critsect.Leave();
		return TRUE;
	}

	if (ptFile->hFile != INVALID_HANDLE_VALUE && !ptOverlapped)
	{
		BOOL fResult = SFileReadDirect(ptFile, 0xFFFFFFFF, (BYTE *)pBuffer, dwBytes, pdwRead);
		s_critsect.Leave();
		return fResult;
	}

	if (ptFile->pbReadBuffer && ptFile->dwBufferPosition < ptFile->dwBufferBytes && !ptOverlapped)
	{
		DWORD dwCopy = min(dwBytes, ptFile->dwBufferBytes - ptFile->dwBufferPosition);
		SMemCopy(pBuffer, ptFile->pbReadBuffer + ptFile->dwBufferPosition, dwCopy);
		ptFile->dwPosition += dwCopy;
		ptFile->dwBufferPosition += dwCopy;
		pBuffer = (BYTE *)pBuffer + dwCopy;
		dwBytes -= dwCopy;
		if (pdwRead)
			*pdwRead = dwCopy;
		if (!dwBytes)
		{
			SFILECRCVERIFY(ptFile);
			s_critsect.Leave();
			return TRUE;
		}
	}

	BYTE *pbDest = (BYTE *)pBuffer;
	DWORD dwToRead = dwBytes;
	if (!ptOverlapped)
	{
		DWORD dwChunk = min(4096, ptFile->ptArchive->dwSectorSize - (ptFile->dwPosition & (ptFile->ptArchive->dwSectorSize - 1)));
		if (dwBytes < dwChunk)
		{
			pbDest = ptFile->pbReadBuffer;
			dwToRead = dwChunk;
		}
	}

	if (!dwToRead)
	{
		if (ptOverlapped && ptOverlapped->hEvent)
			SetEvent(ptOverlapped->hEvent);
		s_critsect.Leave();
		return TRUE;
	}

	DWORD dwPosition = ptOverlapped ? ptOverlapped->Offset : ptFile->dwPosition;
	DWORD dwRead = 0;
	if (ptFile->hFile == INVALID_HANDLE_VALUE && !ptFile->ptArchive->dwReadMode)
	{
		dwRead = SFileReadAt(ptFile, dwPosition, pbDest, dwToRead);
		SFILECRCFINISH(ptFile);
		if (ptOverlapped && ptOverlapped->hEvent)
			SetEvent(ptOverlapped->hEvent);
	}
	else
	{
		DWORD dwRate = 1048576;
		if (ptFile->ptArchive)
		{
			DWORD dwMode = ptFile->ptArchive->dwReadMode;
			if (dwMode == 3 || dwMode == 2 || (dwMode == 1 && ptOverlapped))
				dwRate = sgdwFileRate;
		}
		SFileStartThread();
		REQUEST *ptRequest = NULL;
		HANDLE hEvent = ptOverlapped ? ptOverlapped->hEvent : CreateEventA(NULL, TRUE, FALSE, NULL);
		DWORD dwParts = (dwToRead + dwRate - 1) / dwRate;
		DWORD dwPart;
		for (dwPart = 0; dwPart < dwParts; ++dwPart)
		{
			BOOL fLast = dwPart == dwParts - 1;
			DWORD dwOffset = dwPart * dwRate;
			DWORD dwPartBytes = min(dwRate, dwToRead - dwOffset);
			ptRequest = SFileQueueRequest(ptFile, dwPosition + dwPart * dwRate, pbDest + dwOffset, pbDest, NULL, 0, NULL, dwPartBytes, ptOverlapped ? 2147483647 : 0, ptOverlapped ? nPriority : 1, fLast ? hEvent : NULL, ptOverlapped || !fLast, fLast, fLast ? ptCallback : NULL);
			if (!fLast)
				dwRead += dwPartBytes;
		}
		if (ptOverlapped)
		{
			s_critsect.Leave();
			return TRUE;
		}
		s_critsect.Leave();
		WaitForSingleObject(hEvent, INFINITE);
		s_critsect.Enter();
		CloseHandle(hEvent);
		dwRead += ptRequest->dwBytesRead;
		delete ptRequest;
	}

	DWORD dwCopy = min(dwBytes, dwRead);
	if (pbDest != pBuffer)
	{
		SMemCopy(pBuffer, pbDest, dwCopy);
		ptFile->dwBufferPosition = dwCopy;
		ptFile->dwBufferBytes = dwRead;
	}
	if (!ptOverlapped)
		ptFile->dwPosition += dwCopy;
	if (pdwRead)
		*pdwRead += dwCopy;
	if (dwCopy == dwBytes)
	{
		SFILECRCVERIFY(ptFile);
		s_critsect.Leave();
		return TRUE;
	}
	else
	{
		SErrSetLastError(ERROR_HANDLE_EOF);
		s_critsect.Leave();
		return FALSE;
	}
}

void __stdcall SFileSetAsyncRate(DWORD dwRate)
{
	sgdwFileRateDivisor = dwRate;
}

BOOL __stdcall SFileSetBasePath(const char *pszPath)
{
	BOOL fSlash;

	VALIDATEBEGIN;
	VALIDATE(pszPath);
	VALIDATEEND;
	SFILETRACE(SFILETRACELOG, "SFileSetBasePath(\"%s\")");
	if (!*pszPath)
	{
		s_basepath[0] = 0;
		return TRUE;
	}
	fSlash = pszPath[SStrLen(pszPath) - 1] == '\\';
	if (SStrLen(pszPath) + !fSlash + 1 > MAX_PATH)
	{
		SErrSetLastError(ERROR_BAD_PATHNAME);
		return FALSE;
	}
	s_critsect.Enter();
	SStrCopy(s_basepath, pszPath, MAX_PATH);
	if (!fSlash)
		SStrAppend(s_basepath, "\\", MAX_PATH);
	s_critsect.Leave();
	return TRUE;
}

void __stdcall SFileSetDataChunkSize(DWORD dwSize)
{
	BOOL fValid;

	fValid = !(dwSize & (dwSize - 1));
	VALIDATEBEGIN;
	VALIDATE(fValid);
	VALIDATEENDVOID;
	sgdwFileRate = dwSize;
}

DWORD __stdcall SFileSetFilePointer(HANDLE hFile, LONG lDistance, LONG *plDistanceHigh, DWORD dwMethod)
{
	FILEREC *ptFile;
	DWORD dwPosition;

	SFILETRACE(SFILETRACELOG, "SFileSetFilePointer(0x%x,%d,0x%x,%u)");
	if (plDistanceHigh && *plDistanceHigh)
	{
		SErrSetLastError(ERROR_INVALID_PARAMETER);
		return 0xFFFFFFFF;
	}
	s_critsect.Enter();
	if (!SFileValidateHandle(hFile, (void **)&ptFile))
	{
		s_critsect.Leave();
		return 0xFFFFFFFF;
	}
	if (ptFile->hFile != INVALID_HANDLE_VALUE)
	{
		s_critsect.Leave();
		return SetFilePointer(ptFile->hFile, lDistance, NULL, dwMethod);
	}
	switch (dwMethod)
	{
	case FILE_BEGIN:
		ptFile->dwPosition = lDistance;
		break;
	case FILE_CURRENT:
		if (lDistance < 0 && ptFile->dwPosition < 0 - (DWORD)lDistance)
			ptFile->dwPosition = 0;
		else
			ptFile->dwPosition += lDistance;
		break;
	case FILE_END:
		if (lDistance < 0 && ptFile->ptBlock->dwSize < 0 - (DWORD)lDistance)
			ptFile->dwPosition = 0;
		else
			ptFile->dwPosition = ptFile->ptBlock->dwSize + lDistance;
		break;
	}
	ptFile->dwPosition = ptFile->dwPosition < ptFile->ptBlock->dwSize - 1 ? ptFile->dwPosition : ptFile->ptBlock->dwSize - 1;
	ptFile->dwBufferPosition = 0;
	ptFile->dwBufferBytes = 0;
	dwPosition = ptFile->dwPosition;
	s_critsect.Leave();
	return dwPosition;
}

BOOL __stdcall SFileSetIoErrorMode(DWORD dwMode, PFNFILERETRY pfnCallback)
{
	SFILETRACE(SFILETRACELOG, "SFileSetIoErrorMode(%u,0x%x)");
	sgdwFileErrorMode = dwMode;
	s_ioerrorproc = pfnCallback;
	return TRUE;
}

void __stdcall SFileSetLocale(WORD wLocale)
{
	SFILETRACE(SFILETRACELOG, "SFileSetLocale(0x%x)");
	sgwFileLocale = wLocale;
}

void __stdcall SFileSetPlatform(BYTE bPlatform)
{
	SFILETRACE(SFILETRACELOG, "SFileSetPlatform(0x%x)");
	sgbFilePlatform = bPlatform;
}

BOOL __stdcall SFileUnloadFile(void *pBuffer)
{
	VALIDATEBEGIN;
	VALIDATE(pBuffer);
	VALIDATEEND;
#line 4824
	SMemFree(pBuffer, D2_THIS_FILE, __LINE__, 0);
	return TRUE;
}
