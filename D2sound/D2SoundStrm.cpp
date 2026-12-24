#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Sound\\Src\\D2SoundStrm.cpp"
#include <stdlib.h>
#include "D2Sound.h"
#include "Macros.h"
#include "D2soundImports.h"

struct D2MUSICTRACK
{
	const char *pszFile;
	BOOL fPlayed;
};

static D2MUSICTRACK sgatStreamTracks[] =
	{
		{"data\\global\\music\\common\\options.wav", FALSE},
		{"data\\global\\music\\act1\\caves.wav", FALSE},
		{"data\\global\\music\\act1\\monastery.wav", FALSE},
		{"data\\global\\music\\act1\\crypt.wav", FALSE},
		{"data\\global\\music\\act2\\harem.wav", FALSE},
		{"data\\global\\music\\act2\\tombs.wav", FALSE},
		{"data\\global\\music\\act3\\spider.wav", FALSE},
		{"data\\global\\music\\act3\\kurastsewer.wav", FALSE},
};
static int sgnStreamTrackCount = sizeof(sgatStreamTracks) / sizeof(sgatStreamTracks[0]);

static D2MUSICTRACK sgatStreamTracksEx[] =
	{
		{"data\\global\\music\\introedit.wav", FALSE},
		{"data\\global\\music\\act5\\icecaves.wav", FALSE},
		{"data\\global\\music\\act5\\xtemple.wav", FALSE},
		{"data\\global\\music\\act2\\desert.wav", FALSE},
		{"data\\global\\music\\act2\\sewer.wav", FALSE},
		{"data\\global\\music\\act3\\kurast.wav", FALSE},
		{"data\\global\\music\\act3\\kurastsewer.wav", FALSE},
		{"data\\global\\music\\act4\\diablo.wav", FALSE},
};
static int sgnStreamTrackCountEx = sizeof(sgatStreamTracksEx) / sizeof(sgatStreamTracksEx[0]);

static D2SAMPLE *sgptMusicSample = 0;
static DWORD sgdwSmpState = 0;
static BOOL sgfMusicFirst = 0;

BOOL __fastcall D2SoundSmpIsStream(D2SAMPLE *ptSample);
BOOL __fastcall D2SoundSmpPlayStream(D2SAMPLE *ptSample, const char *pszFile, DWORD dwPosition, BOOL fFlag40000);
int __fastcall D2SoundSmpGetMasterVolume(void);
BOOL __fastcall D2SoundSmpMusicPlay(const char *pszFile, BOOL fFlag40000);

static D2MUSICTRACK *D2SoundSmpGetTrack(int nIndex)
{
	static BOOL sfChecked = FALSE;
	static BOOL sfExpansion = FALSE;

	if (!sfChecked)
	{
		sfChecked = TRUE;
		sfExpansion = D2SoundIsExpansion();
	}
#line 81
	D2ASSERT(sgnStreamTrackCount == sgnStreamTrackCountEx);
	D2ASSERT(nIndex < sgnStreamTrackCount);
	return sfExpansion ? &sgatStreamTracksEx[nIndex] : &sgatStreamTracks[nIndex];
}

void __fastcall D2SoundSmpStormInit(void)
{
	SFileDdaInitialize(D2SoundGetDirectSound());
	sgptMusicSample = D2SoundSmpCreate(SAMPLE_STEREO);
}

DWORD __fastcall D2SoundSmpStormShutdown(void)
{
	if (sgptMusicSample)
	{
		D2SoundSmpFree(sgptMusicSample);
		sgptMusicSample = NULL;
	}
	return SFileDdaDestroy();
}

BOOL __fastcall D2SoundSmpMusicPlay(const char *pszFile, BOOL fFlag40000)
{
	if (sgptMusicSample && D2SoundSmpGetMasterVolume() && !D2SoundSmpIsStream(sgptMusicSample) && pszFile)
	{
		D2SoundSmpReset(sgptMusicSample);
		D2SoundSmpSetVolume(sgptMusicSample, 110);
		if (D2SoundSmpPlayStream(sgptMusicSample, pszFile, 0, fFlag40000))
			return TRUE;
	}
	return FALSE;
}

void __fastcall D2SoundSmpMusicStop(void)
{
	if (!sgptMusicSample)
		return;
	sgdwSmpState = 0;
	if (D2SoundSmpIsStream(sgptMusicSample))
		D2SoundSmpStop(sgptMusicSample);
}

void __fastcall D2SoundSmpMusicFade(void)
{
	if (!sgptMusicSample)
		return;
	sgdwSmpState = 0;
	if (D2SoundSmpIsStream(sgptMusicSample))
		D2SoundSmpFade(sgptMusicSample, 0, 200);
}

BOOL __fastcall D2SoundSmpMusicIsPlaying(void)
{
	if (sgptMusicSample && D2SoundSmpIsStream(sgptMusicSample))
		return TRUE;
	return FALSE;
}

static BOOL D2SoundSmpMusicAllPlayed(void)
{
	int i;

	for (i = 0; i < sgnStreamTrackCount; i++)
	{
		if (!D2SoundSmpGetTrack(i)->fPlayed)
			return FALSE;
	}
	return TRUE;
}

BOOL __fastcall D2SoundSmpMusicNext(void)
{
	BOOL fCleared;
	BOOL fStarted;
	D2MUSICTRACK *ptTrack;
	const char *pszFile;
	int i;

	EnterCriticalSection(&sgtCriticalSection);
	if (sgptMusicSample && D2SoundSmpGetMasterVolume() && !D2SoundSmpMusicIsPlaying())
	{
		fStarted = FALSE;
		fCleared = FALSE;
		for (;;)
		{
			if (D2SoundSmpMusicAllPlayed())
			{
				if (fCleared)
					break;
				for (i = 0; i < sgnStreamTrackCount; i++)
					D2SoundSmpGetTrack(i)->fPlayed = FALSE;
				fCleared = TRUE;
			}
			if (sgfMusicFirst)
			{
				ptTrack = D2SoundSmpGetTrack(0);
				sgfMusicFirst = FALSE;
			}
			else
			{
				i = rand() % sgnStreamTrackCount;
				while (1)
				{
					ptTrack = D2SoundSmpGetTrack(i);
					if (!ptTrack->fPlayed)
						break;
					i++;
					if (i >= sgnStreamTrackCount)
						i = 0;
				}
			}
			pszFile = ptTrack->pszFile;
			ptTrack->fPlayed = TRUE;
			if (D2SoundSmpMusicPlay(pszFile, FALSE))
			{
				fStarted = TRUE;
				break;
			}
		}
		if (fStarted)
		{
			LeaveCriticalSection(&sgtCriticalSection);
			return TRUE;
		}
		sgdwSmpState = 0;
	}
	LeaveCriticalSection(&sgtCriticalSection);
	return FALSE;
}

void __fastcall D2SoundSmpMusicSetState(DWORD dwState)
{
	int i;

	if (dwState && !sgdwSmpState)
	{
		for (i = 0; i < sgnStreamTrackCount; i++)
			D2SoundSmpGetTrack(i)->fPlayed = FALSE;
		sgfMusicFirst = TRUE;
	}
	sgdwSmpState = dwState;
}

DWORD __fastcall D2SoundSmpGetState(void)
{
	return sgdwSmpState;
}

