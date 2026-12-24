#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Win\\Src\\D2WinArchive.cpp"
#include "D2Win.h"
#include "D2Macros.h"
#include "Archive.h"

extern char *const gpszD2WinDll;

void __fastcall D2WinArchiveCloseDiscs(void);

static HD2ARCHIVE sghArchiveMusic = {0};
static HD2ARCHIVE sghArchiveSpeech = {0};
static HD2ARCHIVE sghArchiveChar = {0};
static HD2ARCHIVE sghArchiveData = {0};
static HD2ARCHIVE sghArchiveVideo = {0};
static HD2ARCHIVE sghArchiveDelta = {0};
static HD2ARCHIVE sghArchivePatch = {0};
static HD2ARCHIVE sghArchiveKoreanFixup = {0};
static HD2ARCHIVE sghArchiveSfx = {0};

HCELFILE __fastcall D2WinArchiveLoadCel(const char *pszName, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	void *pFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
#line 63
	pFile = ArchiveAllocBufferAndRead(NULL, szPath, NULL, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(pFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, 0);
	return hCelFile;
}

HCELFILE __fastcall D2WinArchiveLoadCelWithSize(const char *pszName, DWORD *pdwSize, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	void *pFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
#line 80
	pFile = ArchiveAllocBufferAndRead(NULL, szPath, pdwSize, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(pFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, 0);
	return hCelFile;
}

void __fastcall D2WinArchiveFreeCel(HCELFILE hCelFile)
{
	D2CMPCelFileFreeHardware(hCelFile);
	if (hCelFile)
	{
#line 90
		D2FREE2(hCelFile);
	}
}

BOOL __fastcall D2WinArchiveAskPlayDisc(void)
{
	return MessageBoxA(D2GfxWindowGetHandle(), "Insert Play Disc", "Diablo II", MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK;
}

BOOL __fastcall D2WinArchiveAskCinematicsDisc(void)
{
	return MessageBoxA(D2GfxWindowGetHandle(), "Insert Cinematics Disc", "Diablo II", MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK;
}

BOOL __fastcall D2WinArchiveOpenInstalled(void)
{
	sghArchiveData = ArchiveOpen(gpszD2WinDll, "d2data.mpq", "D2DATA", NULL, FALSE, NULL);
	sghArchiveSfx = ArchiveOpen(gpszD2WinDll, "d2sfx.mpq", "D2SFX", NULL, FALSE, NULL);
	sghArchiveSpeech = ArchiveOpen(gpszD2WinDll, "d2speech.mpq", "D2SPEECH", NULL, FALSE, NULL);
	sghArchiveDelta = ArchiveOpen(gpszD2WinDll, "d2delta.mpq", "D2DELTA", NULL, FALSE, NULL);
	sghArchiveKoreanFixup = ArchiveOpen(gpszD2WinDll, "d2kfixup.mpq", "D2KOREANFIXUP", NULL, FALSE, NULL);
	sghArchivePatch = ArchiveOpen(gpszD2WinDll, "patch_d2.mpq", "PATCH_D2", NULL, FALSE, NULL);
	if (!SafesockGetFileOption() && (!sghArchiveData || !sghArchiveSfx || !sghArchiveSpeech))
		return FALSE;
	return TRUE;
}

void __fastcall D2WinArchiveCloseAll(void)
{
	if (sghArchiveData)
	{
		ArchiveClose(sghArchiveData);
		sghArchiveData = NULL;
	}
	if (sghArchiveSpeech)
	{
		ArchiveClose(sghArchiveSpeech);
		sghArchiveSpeech = NULL;
	}
	if (sghArchiveSfx)
	{
		ArchiveClose(sghArchiveSfx);
		sghArchiveSfx = NULL;
	}
	if (sghArchiveDelta)
	{
		ArchiveClose(sghArchiveDelta);
		sghArchiveDelta = NULL;
	}
	if (sghArchiveKoreanFixup)
	{
		ArchiveClose(sghArchiveKoreanFixup);
		sghArchiveKoreanFixup = NULL;
	}
	if (sghArchivePatch)
	{
		ArchiveClose(sghArchivePatch);
		sghArchivePatch = NULL;
	}
	if (sghArchiveMusic)
	{
		ArchiveClose(sghArchiveMusic);
		sghArchiveMusic = NULL;
	}
	if (sghArchiveChar)
	{
		ArchiveClose(sghArchiveChar);
		sghArchiveChar = NULL;
	}
	if (sghArchiveVideo)
	{
		ArchiveClose(sghArchiveVideo);
		sghArchiveVideo = NULL;
	}
}

HD2ARCHIVE __fastcall D2WinArchiveGetArchive(void)
{
	return NULL;
}

BOOL __fastcall D2WinArchiveNeedPlayDisc(void)
{
	char szPath[MAX_PATH];

	SafesockGetInstallPath(szPath, MAX_PATH);
	SStrAppend(szPath, "d2char.mpq", MAX_PATH);
	if (GetFileAttributesA(szPath) != (DWORD)-1)
		return FALSE;
	SStrCopy(szPath, "d2char.mpq", MAX_PATH);
	if (GetFileAttributesA(szPath) != (DWORD)-1)
		return FALSE;
	return !SafesockGetFileOption();
}

BOOL __fastcall D2WinArchiveOpenPlayDisc(BOOL (*pfnRetry)(void), BOOL fCdRom)
{
	if (SafesockGetFileOption())
		pfnRetry = NULL;
	sghArchiveChar = ArchiveOpen(gpszD2WinDll, "d2char.mpq", "D2CHAR", NULL, fCdRom, pfnRetry);
	sghArchiveMusic = ArchiveOpen(gpszD2WinDll, "d2music.mpq", "D2MUSIC", NULL, fCdRom, pfnRetry);
	if (!sghArchiveChar || !sghArchiveMusic)
	{
		D2WinArchiveCloseDiscs();
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall D2WinArchiveOpenCinematicsDisc(BOOL (*pfnRetry)(void), BOOL fCdRom)
{
	if (SafesockGetFileOption())
		pfnRetry = NULL;
	sghArchiveVideo = ArchiveOpen(gpszD2WinDll, "d2video.mpq", "D2VIDEO", NULL, fCdRom, pfnRetry);
	return sghArchiveVideo != NULL;
}

void __fastcall D2WinArchiveCloseDiscs(void)
{
	if (sghArchiveMusic)
	{
		ArchiveClose(sghArchiveMusic);
		sghArchiveMusic = NULL;
	}
	if (sghArchiveChar)
	{
		ArchiveClose(sghArchiveChar);
		sghArchiveChar = NULL;
	}
	if (sghArchiveVideo)
	{
		ArchiveClose(sghArchiveVideo);
		sghArchiveVideo = NULL;
	}
}

BOOL __fastcall D2WinArchiveCheckExpansion(void)
{
	char szPath[MAX_PATH];

	SafesockGetInstallPath(szPath, MAX_PATH);
	SStrAppend(szPath, "d2exp.mpq", MAX_PATH);
	if (GetFileAttributes(szPath) != (DWORD)-1)
	{
		SStrCopy(szPath, "d2exp.mpq", MAX_PATH);
		if (GetFileAttributes(szPath) == (DWORD)-1)
			return TRUE;
	}
	return !SafesockGetFileOption();
}
