#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Win\\Src\\D2WinArchive.cpp"
#include "D2Win.h"
#include "D2CMP.h"
#include "Macros.h"
#include "Archive.h"

extern char *const gpszD2WinDll;

/* the game's start parameters (Game.h of D2Launch); D2Win reads one of them */
struct INIT_PARAMS
{
	BYTE unobserved_00[524];
	BOOL (*pfnIsExpansion)(void);
};

void __fastcall D2WinArchiveCloseDiscs(void);

static HD2ARCHIVE sghArchiveMusic = {0};
static HD2ARCHIVE sghArchiveSpeech = {0};
static HD2ARCHIVE sghArchiveChar = {0};
static HD2ARCHIVE sghArchiveExpansionMusic = {0};
static HD2ARCHIVE sghArchiveData = {0};
static HD2ARCHIVE sghArchiveVideo = {0};
static HD2ARCHIVE sghArchiveDelta = {0};
static HD2ARCHIVE sghArchivePatch = {0};
static HD2ARCHIVE sghArchiveKoreanFixup = {0};
static HD2ARCHIVE sghArchiveExpansionVideo = {0};
static HD2ARCHIVE sghArchiveExpansionTalk = {0};
static HD2ARCHIVE sghArchiveExpansion = {0};
static HD2ARCHIVE sghArchiveSfx = {0};

HCELFILE __fastcall D2WinArchiveLoadCel(const char *pszName, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	HCELFILE hFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
#line 65
	hFile = (HCELFILE)ArchiveAllocBufferAndRead(NULL, szPath, NULL, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(hFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, 0);
	return hCelFile;
}

HCELFILE __fastcall D2WinArchiveLoadCelWithSize(const char *pszName, DWORD *pdwSize, DWORD eType)
{
	HCELFILE hCelFile;
	char szPath[MAX_PATH];
	HCELFILE hFile;

	strcpy(szPath, pszName);
	strcat(szPath, D2CMPSpriteCacheGetExtension(eType));
#line 82
	hFile = (HCELFILE)ArchiveAllocBufferAndRead(NULL, szPath, pdwSize, D2_THIS_FILE, __LINE__);
	D2CMPCelFileLoadSerialized(hFile, &hCelFile, D2_THIS_FILE, __LINE__, -1, 0);
	return hCelFile;
}

void __fastcall D2WinArchiveFreeCel(HCELFILE hCelFile)
{
	D2CMPCelFileFreeHardware(hCelFile);
	if (hCelFile)
	{
#line 92
		D2FREE2(hCelFile);
	}
}

BOOL __cdecl D2WinArchiveAskExpansionDisc(void)
{
	return MessageBoxA(D2GfxWindowGetHandle(), "Insert Expansion Disc", "Diablo II", MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK;
}

BOOL __cdecl D2WinArchiveAskPlayDisc(void)
{
	return MessageBoxA(D2GfxWindowGetHandle(), "Insert Play Disc", "Diablo II", MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK;
}

BOOL __cdecl D2WinArchiveAskCinematicsDisc(void)
{
	return MessageBoxA(D2GfxWindowGetHandle(), "Insert Cinematics Disc", "Diablo II", MB_OKCANCEL | MB_ICONEXCLAMATION) == IDOK;
}

BOOL __fastcall D2WinArchiveOpenInstalled(void)
{
	sghArchiveData = ArchiveOpen(gpszD2WinDll, "d2data.mpq", "D2DATA", NULL, FALSE, NULL, 1000);
	sghArchiveSfx = ArchiveOpen(gpszD2WinDll, "d2sfx.mpq", "D2SFX", NULL, FALSE, NULL, 1000);
	sghArchiveSpeech = ArchiveOpen(gpszD2WinDll, "d2speech.mpq", "D2SPEECH", NULL, FALSE, NULL, 1000);
	sghArchiveDelta = ArchiveOpen(gpszD2WinDll, "d2delta.mpq", "D2DELTA", NULL, FALSE, NULL, 1000);
	sghArchiveKoreanFixup = ArchiveOpen(gpszD2WinDll, "d2kfixup.mpq", "D2KOREANFIXUP", NULL, FALSE, NULL, 1000);
	sghArchivePatch = ArchiveOpen(gpszD2WinDll, "patch_d2.mpq", "PATCH_D2", NULL, FALSE, NULL, 5000);
	sghArchiveExpansion = ArchiveOpen(gpszD2WinDll, "d2exp.mpq", "D2EXPANSION", NULL, FALSE, NULL, 3000);
	if (!SafesockGetFileOption())
	{
		if (!sghArchiveData || !sghArchiveSfx || !sghArchiveSpeech)
			return FALSE;
		if (FogIsExpansion() && !sghArchiveExpansion)
			return FALSE;
	}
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
	if (sghArchiveExpansion)
	{
		ArchiveClose(sghArchiveExpansion);
		sghArchiveExpansion = NULL;
	}
	if (sghArchiveExpansionMusic)
	{
		ArchiveClose(sghArchiveExpansionMusic);
		sghArchiveExpansionMusic = NULL;
	}
	if (sghArchivePatch)
	{
		ArchiveClose(sghArchivePatch);
		sghArchivePatch = NULL;
	}
	D2WinArchiveCloseDiscs();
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

BOOL __fastcall D2WinArchiveOpenPlayDisc(BOOL (__cdecl *pfnRetry)(void), BOOL (__cdecl *pfnExpansionRetry)(void), BOOL fCdRom, INIT_PARAMS *ptParams)
{
	BOOL fOpen;

	if (SafesockGetFileOption())
	{
		pfnRetry = NULL;
		pfnExpansionRetry = NULL;
	}
	sghArchiveExpansionVideo = NULL;
	if (FogIsExpansion() && (!ptParams || ptParams->pfnIsExpansion()))
	{
		sghArchiveChar = ArchiveOpen(gpszD2WinDll, "d2char.mpq", "D2CHAR", NULL, FALSE, pfnRetry, 1000);
		sghArchiveMusic = ArchiveOpen(gpszD2WinDll, "d2music.mpq", "D2MUSIC", NULL, FALSE, pfnRetry, 1000);
		sghArchiveExpansionMusic = ArchiveOpen(gpszD2WinDll, "d2Xmusic.mpq", "D2EXPANSION", NULL, fCdRom, pfnExpansionRetry, 3000);
		sghArchiveExpansionTalk = ArchiveOpen(gpszD2WinDll, "d2Xtalk.mpq", "D2EXPANSION", NULL, fCdRom, pfnExpansionRetry, 3000);
		sghArchiveExpansionVideo = ArchiveOpen(gpszD2WinDll, "d2Xvideo.mpq", "D2EXPANSION", NULL, fCdRom, pfnExpansionRetry, 3000);
		fOpen = sghArchiveChar && sghArchiveMusic && sghArchiveExpansionMusic && sghArchiveExpansionTalk && sghArchiveExpansionVideo;
	}
	else
	{
		sghArchiveChar = ArchiveOpen(gpszD2WinDll, "d2char.mpq", "D2CHAR", NULL, fCdRom, pfnRetry, 1000);
		sghArchiveMusic = ArchiveOpen(gpszD2WinDll, "d2music.mpq", "D2MUSIC", NULL, fCdRom, pfnRetry, 1000);
		sghArchiveExpansionMusic = NULL;
		sghArchiveExpansionTalk = NULL;
		fOpen = sghArchiveChar && sghArchiveMusic;
	}
	if (!fOpen)
	{
		D2WinArchiveCloseDiscs();
		return FALSE;
	}
	return TRUE;
}

BOOL __fastcall D2WinArchiveOpenCinematicsDisc(BOOL (__cdecl *pfnRetry)(void), BOOL fCdRom, BOOL fExpansion)
{
	if (SafesockGetFileOption())
		pfnRetry = NULL;
	if (fExpansion)
	{
		sghArchiveExpansionVideo = ArchiveOpen(gpszD2WinDll, "d2Xvideo.mpq", "D2EXPANSION", NULL, fCdRom, pfnRetry, 1000);
		if (!sghArchiveExpansionVideo)
			return FALSE;
	}
	else
	{
		sghArchiveVideo = ArchiveOpen(gpszD2WinDll, "d2video.mpq", "D2VIDEO", NULL, fCdRom, pfnRetry, 1000);
		if (!sghArchiveVideo)
			return FALSE;
	}
	return TRUE;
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
	if (sghArchiveExpansionMusic)
	{
		ArchiveClose(sghArchiveExpansionMusic);
		sghArchiveExpansionMusic = NULL;
	}
	if (sghArchiveExpansionTalk)
	{
		ArchiveClose(sghArchiveExpansionTalk);
		sghArchiveExpansionTalk = NULL;
	}
	if (sghArchiveExpansionVideo)
	{
		ArchiveClose(sghArchiveExpansionVideo);
		sghArchiveExpansionVideo = NULL;
	}
}
