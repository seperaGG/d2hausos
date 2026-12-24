#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\Sound\\SoundInst.cpp"
#include "D2Client.h"
#include "D2Macros.h"

int sgnSoundInst1011ae60 = 100;
int sgnSoundInst1011ae64 = 100;
SOUNDINST sgatSoundInsts[200] = {0};
static SOUNDINSTNODE *sgptSoundInstList = 0;
BOOL sgfSoundInst1014a4b4 = 0;
DWORD sgdwSoundInstHandle = 0;
DWORD sgdwSoundInst1014a4bc = 0;
BOOL sgfSoundInst1014a4c0 = 0;

SOUNDINST *__fastcall SoundInstFindByHandle(DWORD hInst);
BOOL __fastcall SoundInstTestListed(DWORD hInst);
int __fastcall SoundInstCountPlayingInGroup(int nFirst);
void __fastcall SoundInstSetFade(SOUNDINST *ptInst, int nVolume, DWORD dwStart, DWORD dwTicks);
void __fastcall SoundInstSetPriority(DWORD hInst, BYTE bPriority);
void __fastcall SoundInstCreateRandomSpeech(void);

#define ESOUND_FIRST_LOCAL		2303
#define ESOUND_LAST_LOCAL		3553
#define ESOUND_FIRST_MUSIC		3554
#define ESOUND_LAST_MUSIC		3586
#define SOUNDINST_PLAYING		1
#define SOUNDINST_RELEASED		2
#define SOUNDINST_FADEIN		255
#define SOUNDINST_MAXPOS		2000.0f
#define SOUNDINST_HEARD			490000.0f
#define SOUNDINST_SOUND7E6		2022
#define SOUNDINST_SOUNDC3		195
#define SOUNDINST_RESUMETICKS	3

typedef long double SOUNDINSTX87;

static void __fastcall SoundInstCalcUnitPlace(UNIT *hUnit, int eSound, float *pflLoc);

SOUNDINST * __fastcall SoundInstFindByHandle(DWORD hInst)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;

	if (!hInst)
		return NULL;
	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->hInst == hInst)
			return ptInst;
	}
	return NULL;
}

BOOL __fastcall SoundInstTestListed(DWORD hInst)
{
	return SoundInstFindByHandle(hInst) != NULL;
}

BOOL __fastcall SoundInstTestOnChannel(DWORD hInst)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return FALSE;
	return ptInst->dwPlayState == SOUNDINST_PLAYING;
}

BOOL __fastcall SoundInstTestChannelPlaying(DWORD hInst)
{
	SOUNDINST *ptInst;
	SOUNDCHANNEL *hChannel;

	ptInst = SoundInstFindByHandle(hInst);
	if (ptInst) {
		hChannel = ptInst->hChannel;
		if (!hChannel)
			return FALSE;
		if (!SoundInstTestOnChannel(hInst))
			return FALSE;
		if (SoundChanIsBufferPlaying(hChannel))
			return TRUE; }
	return FALSE;
}

static void SoundInstStopChannel(SOUNDINST *ptInst)
{
	if (ptInst->dwPlayState == SOUNDINST_PLAYING)
		SoundChanStop(ptInst->hChannel);
#line 147
	D2ASSERT(!ptInst->hChannel);
}

void __fastcall SoundInstRemoveUnitMaybeStop(DWORD hInst, UNIT *hUnit, BOOL fForce)
{
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;
	BOOL fEnds;

#line 206
	D2ASSERT(hInst && hUnit);
	UnitSndRemoveInstance(hUnit, hInst);
	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return;
	ptHeader = SoundHdrGet(ptInst->nSound);
	D2SoundUtilListRemove(&ptInst->ptUnitList, hUnit);
	if (!ptHeader->Loop || (ptInst->dwFading && !ptInst->nFadeEndVolume))
		fEnds = TRUE;
	else
		fEnds = FALSE;
	if (ptInst->ptUnitList)
		return;
	if (!fForce && fEnds)
		return;
	ptHeader = SoundHdrGet(ptInst->nSound);
	ptInst->dwStopped = 1;
	if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
		SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
}

void __fastcall SoundInstStopByHandle(DWORD hInst)
{
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return;
	ptHeader = SoundHdrGet(ptInst->nSound);
	ptInst->dwStopped = 1;
	if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
		SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
}

DWORD __fastcall SoundInstFindHandleBySound(int eSound)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->nSound == eSound)
			return ptInst->hInst;
	}
	return 0;
}

int __fastcall SoundInstCountPlayingInGroup(int nFirst)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	int nCount;

	nCount = 0;
	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (SoundHdrGet(ptInst->nSound)->nGroupFirst == nFirst && ptInst->dwPlayState == SOUNDINST_PLAYING)
			nCount++;
	}
	return nCount;
}

static __inline float SoundInstHigher(float flA, float flB)
{
	return flA > flB ? flA : flB;
}

static __inline float SoundInstLower(float flA, float flB)
{
	return flA < flB ? flA : flB;
}

static __inline float SoundInstLimit(float flValue, float flLow, float flHigh)
{
	return SoundInstLower(SoundInstHigher(flValue, flLow), flHigh);
}

static __inline void SoundInstSetPlace(SOUNDINST *ptInst, float *ptSoundLoc)
{
	float flX, flY;

#line 422
	D2ASSERT(ptInst && ptSoundLoc);
	memcpy(ptInst->afPos, ptSoundLoc, sizeof(ptInst->afPos));
	flX = SoundInstLimit(ptSoundLoc[0], -SOUNDINST_MAXPOS, SOUNDINST_MAXPOS);
	flY = SoundInstLimit(ptSoundLoc[1], -SOUNDINST_MAXPOS, SOUNDINST_MAXPOS);
	ptInst->flLengthSquared = ClientCalcLengthSquared(flX, flY);
}

void __fastcall SoundInstSetHandlePlace(DWORD hInst, int nX, int nY, int nZ)
{
	SOUNDINST *ptInst;
	float afLoc[3];

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return;
	afLoc[0] = (float)nX;
	afLoc[1] = (float)nY;
	afLoc[2] = (float)nZ + 640.0f;
	SoundInstSetPlace(ptInst, afLoc);
}

static __inline float SoundInstCalcReverbMix(UNIT *hUnit, int eSound)
{
	SOUNDHEADER *ptMix;
	SOUNDENVIRON *ptEnviron;
	UNIT *hPlayer;

	ptMix = SoundHdrGet(eSound);
	if (ptMix)
	{
		if (ptMix->Falloff == 4)
			return 0.0f;
		if (ptMix->nGroupFirst == SOUNDINST_SOUNDC3)
		{
			ptEnviron = SoundHdrGetEnviron((int)SoundHdrGetPlayerSoundEnv());
			if (ptEnviron && ptEnviron->bIndoors)
				return 0.5f;
			return 0.0f;
		}
	}
	hPlayer = UnitGetPlayer();
	if (UnitTestLineBlocked(hPlayer, hUnit, 2))
		return 0.5f;
	return 0.0f;
}

static __inline SOUNDINST *SoundInstAlloc(void)
{
	SOUNDINST *ptInst;
	int i;

	for (i = 0; i < 200; i++)
	{
		ptInst = &sgatSoundInsts[i];
		if (!ptInst->dwInUse)
		{
			memset(ptInst, 0, sizeof(SOUNDINST));
			ptInst->dwInUse = 1;
			(void)D2SoundUtilListPush(&sgptSoundInstList, ptInst);
			ptInst->hInst = ++sgdwSoundInstHandle;
			return ptInst;
		}
	}
	return NULL;
}

DWORD __fastcall SoundInstCreateOrReuse(int eSound, UNIT *hUnit, DWORD dwDelay, DWORD dwFlags, DWORD dwStream)
{
	SOUNDHEADER *ptHeader;
	SOUNDHEADER *ptGroup;
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDINST *ptOther;
	DWORD dwNow;
	float afLoc[3];

	if (!sgfSoundInst1014a4b4)
		return 0;
	if (!eSound)
		return 0;
	ptHeader = SoundHdrGet(eSound);
	dwNow = SoundHdrGetTick();
	if (!ptHeader->Volume)
		return 0;
	ptInst = NULL;
	if (ptHeader->Compound)
	{
		ptGroup = SoundHdrGet(eSound);
		for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
		{
			ptOther = ptNode->ptInst;
			if (SoundHdrGetGroupFirst(ptOther->nSound) == ptGroup->nGroupFirst && ptOther && !ptOther->dwStopped && (ptGroup->Compound < 0 || SoundHdrGetTick() - ptOther->dwStartTick <= (DWORD)(int)ptGroup->Compound))
			{
				ptInst = ptOther;
				break;
			}
		}
	}
	if (!ptInst)
	{
		ptInst = SoundInstAlloc();
		if (!ptInst)
			return 0;
		ptInst->dwFlags = dwFlags;
		ptInst->nSound = eSound;
		ptInst->dwStartTick = dwNow + dwDelay;
		ptInst->dwStreamStart = dwStream;
		ptInst->nVolume = 255;
		ptInst->bPriority = ptHeader->Priority;
		if (hUnit)
		{
			SoundInstCalcUnitPlace(hUnit, eSound, afLoc);
			SoundInstSetPlace(ptInst, afLoc);
			ptInst->flReverbMix = SoundInstCalcReverbMix(hUnit, eSound);
		}
		else
		{
			afLoc[0] = 0.0f;
			afLoc[1] = 0.0f;
			afLoc[2] = 320.0f;
			SoundInstSetPlace(ptInst, afLoc);
		}
	}
	if (hUnit == UnitGetPlayer())
		ptInst->bPriority += 80;
	if (hUnit)
	{
		(void)D2SoundUtilListPush(&ptInst->ptUnitList, hUnit);
		UnitSndAddInstance(hUnit, ptInst->hInst);
	}
	return ptInst->hInst;
}
static void __fastcall SoundInstCalcUnitPlace(UNIT *hUnit, int eSound, float *pflLoc)
{
	GAMECOORD tUnit;
	GAMECOORD tPlayer;
	const float flTilt = -2.0f;
	float flPlayerX, flPlayerY;
	float flUnitX, flUnitY;
	float flPart;
	int nX, nY;

	UNIT *t07 = UnitGetPlayer();
	UnitGetScreenPosition(t07, &tPlayer);
	UnitGetScreenPosition(hUnit, &tUnit);
	if (eSound == SOUNDINST_SOUND7E6)
	{
		flPlayerX = (float)(int)tPlayer.dwX;
		flPlayerY = (float)(int)tPlayer.dwY;
		flUnitX = (float)(int)tUnit.dwX;
		flUnitY = (float)(int)tUnit.dwY;
		flPart = (flTilt * flPlayerX - flUnitX * 0.5f + flPlayerY - flUnitY) * -0.4f;
		nX = (int)flPart;
		nY = (int)(flTilt * flPlayerX - flTilt * flPart + flPlayerY);
	}
	else
	{
		nY = (int)tUnit.dwY;
		nX = (int)tUnit.dwX;
	}
	pflLoc[0] = (float)(nX - (int)tPlayer.dwX);
	pflLoc[2] = 640.0f;
	pflLoc[1] = (float)((SOUNDINSTX87)(nY - (int)tPlayer.dwY) * 2);
}

int __fastcall SoundInstGetVolume(DWORD hInst)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return 0;
	return ptInst->nVolume;
}

void __fastcall SoundInstSetVolume(DWORD hInst, int nVolume)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (ptInst)
		ptInst->nVolume = nVolume;
}

void __fastcall SoundInstSetFade(SOUNDINST *ptInst, int nVolume, DWORD dwStart, DWORD dwTicks)
{
	ptInst->nFadeEndVolume = nVolume;
	ptInst->nFadeStartVolume = ptInst->nVolume;
	ptInst->dwFading = 1;
	ptInst->dwFadeStartTick = dwStart;
	ptInst->dwFadeEndTick = dwStart + dwTicks;
}

void __fastcall SoundInstFadeToVolume(DWORD hInst, int nVolume, DWORD dwFadeBeginDelay, DWORD dwFadeTicks)
{
	SOUNDINST *ptInst;
	SOUNDINST *ptHeld;
	SOUNDHEADER *ptHeader;
	DWORD dwTicks, dwStart;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return;
	ptHeld = SoundInstFindByHandle(hInst);
	if (ptHeld && ptHeld->ptUnitList && ptHeld->ptUnitList->ptNext)
		return;
	ptHeader = SoundHdrGet(ptInst->nSound);
	if (nVolume == SOUNDINST_FADEIN)
	{
		dwTicks = ptHeader->FadeIn;
		if (dwTicks > dwFadeTicks)
			dwFadeTicks = dwTicks;
	}
	else if (nVolume == 0)
	{
		dwTicks = ptHeader->FadeOut;
		if (dwTicks > dwFadeTicks)
			dwFadeTicks = dwTicks;
	}
	dwTicks = dwFadeTicks;
	if (ptInst->dwFading)
	{
		if (nVolume == ptInst->nFadeEndVolume && SoundHdrGetTick() + dwFadeBeginDelay + dwTicks >= ptInst->dwFadeEndTick)
			return;
		if (!ptInst->nFadeEndVolume && nVolume)
			return;
	}
	if (!nVolume)
		ptInst->dwStopped = 1;
	if (!dwTicks)
	{
#line 603
		D2ASSERT(!dwFadeBeginDelay);
		SoundInstSetVolume(hInst, nVolume);
		return;
	}
	dwStart = SoundHdrGetTick() + dwFadeBeginDelay;
	ptInst->nFadeStartVolume = ptInst->nVolume;
	ptInst->dwFadeStartTick = dwStart;
	ptInst->nFadeEndVolume = nVolume;
	ptInst->dwFadeEndTick = dwStart + dwTicks;
	ptInst->dwFading = 1;
}

BOOL __fastcall SoundInstHasMultipleUnits(DWORD hInst)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst || !ptInst->ptUnitList || !ptInst->ptUnitList->ptNext)
		return FALSE;
	return TRUE;
}

void __fastcall SoundInstStopSound(int eSound)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->nSound != eSound)
			continue;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

void __fastcall SoundInstStopSongs(void)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->nSound < ESOUND_FIRST_SONG_SOUND || ptInst->nSound > ESOUND_LAST_SONG_SOUND)
			continue;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

void __fastcall SoundInstStopAmbienceExcept(int nKeep1, int nKeep2)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (SoundHdrGetGroupFirst(ptInst->nSound) == nKeep1 || SoundHdrGetGroupFirst(ptInst->nSound) == nKeep2)
			continue;
		if (ptInst->nSound < 45 || ptInst->nSound > 64)
			continue;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

void __fastcall SoundInstStopEventExcept(int nKeep1, int nKeep2)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (SoundHdrGetGroupFirst(ptInst->nSound) == nKeep1 || SoundHdrGetGroupFirst(ptInst->nSound) == nKeep2)
			continue;
		if (ptInst->nSound < 65 || ptInst->nSound > 194)
			continue;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

void __fastcall SoundInstStopSpeech(void)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->nSound < ESOUND_FIRST_LOCAL || ptInst->nSound > ESOUND_LAST_LOCAL)
			continue;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

void __fastcall SoundInstStopAll(void)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDHEADER *ptHeader;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		ptHeader = SoundHdrGet(ptInst->nSound);
		ptInst->dwStopped = 1;
		if (ptHeader->FadeOut && ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstFadeToVolume(ptInst->hInst, 0, 0, ptHeader->FadeOut);
	}
}

BOOL __fastcall SoundInstTestSpeechNotReleased(void)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->dwPlayState != SOUNDINST_RELEASED && ptInst->nSound >= ESOUND_FIRST_LOCAL && ptInst->nSound <= ESOUND_LAST_LOCAL)
			return TRUE;
	}
	return FALSE;
}

BOOL __fastcall SoundInstTestMusicNotReleased(void)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (ptInst->dwPlayState != SOUNDINST_RELEASED && ptInst->nSound >= ESOUND_FIRST_MUSIC && ptInst->nSound <= ESOUND_LAST_MUSIC)
			return TRUE;
	}
	return FALSE;
}

int __fastcall SoundInstGetSound(DWORD hInst)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return 0;
	return ptInst->nSound;
}

void __fastcall SoundInstSetPriority(DWORD hInst, BYTE bPriority)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (ptInst)
		ptInst->bPriority = bPriority;
}

typedef struct
{
	float afPos[3];
} SOUNDINSTPLACE;

static __inline SOUNDINST *SoundInstFindGroupOldest(int nGroup, UNIT *ptOnly, SOUNDINST *ptInst)
{
	SOUNDINSTNODE *ptWalk;
	SOUNDINST *ptOther;
	SOUNDINST *ptVictim;

	ptVictim = NULL;
	for (ptWalk = sgptSoundInstList; ptWalk; ptWalk = ptWalk->ptNext)
	{
		ptOther = ptWalk->ptInst;
		if (SoundHdrGet(ptOther->nSound)->nGroupFirst == nGroup && ptOther != ptInst && ptOther->dwPlayState == SOUNDINST_PLAYING && (!ptOnly || D2SoundUtilListContains(ptOther->ptUnitList, ptOnly)) && (!ptVictim || ptOther->dwStartTick < ptVictim->dwStartTick))
			ptVictim = ptOther;
	}
	return ptVictim;
}

static __inline SOUNDINST *SoundInstFindOtherSpeech(SOUNDINST *ptInst, UNIT *ptOnly)
{
	SOUNDINSTNODE *ptWalk;
	SOUNDINST *ptOther;

	for (ptWalk = sgptSoundInstList; ptWalk; ptWalk = ptWalk->ptNext)
	{
		ptOther = ptWalk->ptInst;
		if (ptOther != ptInst && ptOther->dwPlayState == SOUNDINST_PLAYING && D2SoundUtilListContains(ptOther->ptUnitList, ptOnly) && ptOther->nSound >= ESOUND_FIRST_LOCAL && ptOther->nSound <= ESOUND_LAST_LOCAL)
			return ptOther;
	}
	return NULL;
}

void __fastcall SoundInstUpdate(DWORD dwTick)
{
	SOUNDINSTNODE *ptStop;
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	SOUNDINST *ptVictim;
	SOUNDHEADER *ptHeader;
	SOUNDUNITNODE *ptUnitNode;
	UNIT *hUnit;
	UNIT *ptNear;
	UNIT *ptOnly;
	BOOL fSorted, fSound, fPlay, fPlaced, fResume, fQuiet, fSolo;
	int nUnits, nEndVolume, nVolume;
	int nChaos;
	SOUNDCHANNEL *hChannel;
	DWORD dwFadeTicks;
	float flNearest;
	float flMix;
	float flMean;
	float flFar;
	float flDistance, flValue, flStep;

	if (!sgfSoundInst1014a4b4)
		return;
	ptStop = NULL;
	if (sgfSoundInst1014a4c0 && SoundHdrGetTick() % 3 == 0)
	{
		nChaos = (int)SoundSongRollBetween(ESOUND_FIRST_LOCAL, ESOUND_LAST_LOCAL);
		SoundInstCreateOrReuse(nChaos, NULL, 0, 0, 0);
	}
	do
	{
		fSorted = TRUE;
		for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
		{
			if (ptNode->ptNext && SoundInstTestOrderedBefore(ptNode->ptNext->ptInst, ptNode->ptInst, TRUE, TRUE))
			{
				ptInst = ptNode->ptInst;
				ptNode->ptInst = ptNode->ptNext->ptInst;
				ptNode->ptNext->ptInst = ptInst;
				fSorted = FALSE;
			}
		}
	} while (!fSorted);
	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (!ptInst->dwStopped)
			continue;
		if (ptInst->dwFading && !ptInst->nFadeEndVolume)
			continue;
		if (!ptInst->dwPlayState)
			ptInst->dwPlayState = SOUNDINST_RELEASED;
		if (ptInst->dwPlayState == SOUNDINST_PLAYING)
			SoundInstStopChannel(ptInst);
	}
	fSound = (int)D2SoundGetMasterVolume() > 0;
	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		ptHeader = SoundHdrGet(ptInst->nSound);
		fPlay = fSound;
		if (ptInst->nSound >= ESOUND_FIRST_SONG_SOUND && ptInst->nSound <= ESOUND_LAST_SONG_SOUND && !(int)D2SoundGetMusicVolume())
			fPlay = FALSE;
		if (ptInst->dwPlayState == SOUNDINST_RELEASED)
		{
#line 838
			D2ASSERT(!ptInst->hChannel);
			if (ptHeader->Loop && !ptHeader->Duration && !ptInst->dwStopped)
			{
				if (ptInst->dwFading)
				{
					ptInst->dwFading = 0;
					ptInst->nVolume = ptInst->nFadeEndVolume;
				}
				ptInst->dwPlayState = 0;
			}
			else
				(void)D2SoundUtilListPush(&ptStop, ptInst);
			continue;
		}
		if (sgfInGame && ptHeader->Tracking && ptInst->ptUnitList)
		{
			SOUNDINSTPLACE tUnitLoc = { 0.0f, 0.0f, 0.0f };
			SOUNDINSTPLACE tLoc = { 0.0f, 0.0f, 0.0f };

			flNearest = -1.0f;
			ptNear = NULL;
			flMix = 0.0f;
			nUnits = 0;
			for (ptUnitNode = ptInst->ptUnitList; ptUnitNode; ptUnitNode = ptUnitNode->ptNext)
			{
				hUnit = ptUnitNode->ptUnit;
#line 873
				D2ASSERT(hUnit);
				SoundInstCalcUnitPlace(hUnit, ptInst->nSound, tUnitLoc.afPos);
				flDistance = ClientCalcLengthSquared(tUnitLoc.afPos[0], tUnitLoc.afPos[1]);
				if (!ptNear || flDistance < flNearest)
				{
					tLoc = tUnitLoc;
					flNearest = flDistance;
					ptNear = hUnit;
				}
				flMix += SoundInstCalcReverbMix(hUnit, ptInst->nSound);
				nUnits++;
			}
			SoundInstSetPlace(ptInst, tLoc.afPos);
			flMean = flMix / nUnits;
			if (flMean > ptInst->flReverbMix)
			{
				flStep = ptInst->flReverbMix + 0.05f;
				ptInst->flReverbMix = flStep < flMean ? flStep : flMean;
			}
			else
			{
				flStep = ptInst->flReverbMix - 0.05f;
				ptInst->flReverbMix = flStep > flMean ? flStep : flMean;
			}
		}
		if (ptInst->dwFading)
		{
			if (dwTick > ptInst->dwFadeEndTick)
			{
				ptInst->dwFading = 0;
				ptInst->nVolume = ptInst->nFadeEndVolume;
			}
			else if (dwTick < ptInst->dwFadeStartTick)
				ptInst->nVolume = ptInst->nFadeStartVolume;
			else
				ptInst->nVolume = ptInst->nFadeStartVolume + (ptInst->nFadeEndVolume - ptInst->nFadeStartVolume)
					* (int)(dwTick - ptInst->dwFadeStartTick) / (int)(ptInst->dwFadeEndTick - ptInst->dwFadeStartTick);
		}
		flValue = SoundHdrGetFalloffFar(ptInst->nSound);
		flFar = (float)(flValue * flValue);
		if (!ptInst->dwPlayState && dwTick >= ptInst->dwStartTick && ptInst->nVolume)
		{
			if (fPlay && ptInst->flLengthSquared <= flFar)
			{
#line 926
				D2ASSERT(!ptInst->hChannel);
				ptOnly = NULL;
				if (ptInst->ptUnitList && !ptInst->ptUnitList->ptNext)
					ptOnly = ptInst->ptUnitList->ptUnit;
				fPlaced = ptInst->afPos[0] != 0.0f || ptInst->afPos[1] != 0.0f || ptInst->afPos[2] != 0.0f;
				ptVictim = NULL;
				if (ptHeader->DeferInst || ptHeader->StopInst)
					ptVictim = SoundInstFindGroupOldest(ptHeader->nGroupFirst, ptOnly, ptInst);
				if (ptOnly && ptInst->nSound >= ESOUND_FIRST_LOCAL && ptInst->nSound <= ESOUND_LAST_LOCAL)
					ptVictim = SoundInstFindOtherSpeech(ptInst, ptOnly);
				if ((!ptHeader->DeferInst || ptInst->ptUnitList || !fPlaced) && ptVictim)
				{
					if (ptHeader->StopInst)
					{
						ptVictim->dwStopped = 1;
						(void)D2SoundUtilListPush(&ptStop, ptVictim);
					}
					else
					{
						ptInst->dwStopped = 1;
						(void)D2SoundUtilListPush(&ptStop, ptInst);
						continue;
					}
				}
				fResume = FALSE;
				if (ptInst->dwStreamPosition)
				{
					ptInst->dwStreamStart = ptInst->dwStreamPosition;
					ptInst->dwStreamPosition = 0;
					fResume = TRUE;
				}
				nEndVolume = 0;
				dwFadeTicks = 0;
				if (fResume)
				{
					nEndVolume = ptInst->nVolume;
					dwFadeTicks = SOUNDINST_RESUMETICKS;
					ptInst->nVolume = 0;
				}
				else if (ptHeader->FadeIn && !ptInst->dwFading && !(ptInst->dwFlags & 2))
				{
					nEndVolume = ptInst->nVolume;
					dwFadeTicks = ptHeader->FadeIn;
					ptInst->nVolume = 0;
				}
				hChannel = SoundChanPlayInst(ptInst);
				ptInst->hChannel = hChannel;
				if (hChannel)
				{
					ptInst->dwPlayState = SOUNDINST_PLAYING;
					if (dwFadeTicks)
					{
						ptInst->nFadeStartVolume = ptInst->nVolume;
						ptInst->nFadeEndVolume = nEndVolume;
						ptInst->dwFadeStartTick = dwTick;
						ptInst->dwFadeEndTick = dwTick + dwFadeTicks;
						ptInst->dwFading = 1;
					}
				}
				ptHeader = SoundHdrGet(ptInst->nSound);
			}
			if (!ptInst->hChannel && !ptHeader->Loop && (!ptHeader->AsyncOnly || ptHeader->eDataState != ESOUNDDATASTATE_ASYNCLOADING))
				(void)D2SoundUtilListPush(&ptStop, ptInst);
		}
		if (ptInst->dwPlayState == SOUNDINST_PLAYING)
		{
#line 1008
			D2ASSERT(ptInst->hChannel);
			if (ptHeader->Duration && dwTick - ptInst->dwStartTick > ptHeader->Duration)
				SoundInstStopChannel(ptInst);
			else if (fPlay && ptInst->flLengthSquared <= flFar)
			{
				SoundChanUpdateSample(ptInst->hChannel);
				if (ptHeader->eDataState == ESOUNDDATASTATE_LOADED)
					SoundHdrMarkWaveUsed(ptInst->nSound);
			}
			else
				SoundInstStopChannel(ptInst);
		}
	}
	for (ptNode = ptStop; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (!ptInst)
			continue;
		D2SoundUtilListRemove(&sgptSoundInstList, ptInst);
		for (ptUnitNode = ptInst->ptUnitList; ptUnitNode; ptUnitNode = ptUnitNode->ptNext)
			UnitSndRemoveInstance(ptUnitNode->ptUnit, ptInst->hInst);
		D2SoundUtilListFree(&ptInst->ptUnitList);
		SoundInstStopChannel(ptInst);
		ptInst->dwInUse = 0;
	}
	D2SoundUtilListFree(&ptStop);
	fQuiet = (GameGetGameType() == 0 || GameGetGameType() == 1)
		&& (UIGetStateUnchecked(9) || UIGetStateUnchecked(11));
	fSolo = FALSE;
	ptNode = sgptSoundInstList;
	do
	{
		if (!ptNode)
			break;
		ptInst = ptNode->ptInst;
		if (SoundHdrGet(ptInst->nSound)->Solo && (!ptInst->dwFading || ptInst->nFadeEndVolume))
		{
			fSolo = TRUE;
			break;
		}
		ptNode = ptNode->ptNext;
	} while (ptNode);
	if (dwTick > sgdwSoundInst1014a4bc)
	{
		if (fQuiet)
		{
			nVolume = sgnSoundInst1011ae60 - 5;
			sgnSoundInst1011ae60 = nVolume < 0 ? 0 : nVolume;
		}
		else
		{
			nVolume = sgnSoundInst1011ae60 + 5;
			sgnSoundInst1011ae60 = nVolume > 100 ? 100 : nVolume;
		}
		if (fSolo)
		{
			nVolume = sgnSoundInst1011ae64 - 2;
			sgnSoundInst1011ae64 = nVolume < 70 ? 70 : nVolume;
		}
		else
		{
			nVolume = sgnSoundInst1011ae64 + 2;
			sgnSoundInst1011ae64 = nVolume > 100 ? 100 : nVolume;
		}
	}
	sgdwSoundInst1014a4bc = dwTick;
}

void __fastcall SoundInstInit(void)
{
	sgfSoundInst1014a4b4 = TRUE;
	sgdwSoundInstHandle = 0;
	SoundEnvReset();
}

void __fastcall SoundInstShutdown(void)
{
	SOUNDINST *ptInst;
	SOUNDUNITNODE *ptNode;

	SoundEnvReset();
	while (sgptSoundInstList)
	{
		ptInst = sgptSoundInstList->ptInst;
		if (!ptInst)
			continue;
		D2SoundUtilListRemove(&sgptSoundInstList, ptInst);
		for (ptNode = ptInst->ptUnitList; ptNode; ptNode = ptNode->ptNext)
			UnitSndRemoveInstance(ptNode->ptUnit, ptInst->hInst);
		D2SoundUtilListFree(&ptInst->ptUnitList);
		SoundInstStopChannel(ptInst);
		ptInst->dwInUse = 0;
	}
	sgfSoundInst1014a4b4 = TRUE;
}

DWORD __fastcall SoundInstGetStreamPosition(DWORD hInst)
{
	SOUNDINST *ptInst;

	ptInst = SoundInstFindByHandle(hInst);
	if (!ptInst)
		return 0;
#line 1111
	D2ASSERT(ptInst->hChannel);
	return SoundChanGetStreamPosition(ptInst->hChannel);
}

BOOL __fastcall SoundInstTestOrderedBefore(SOUNDINST *ptInst, SOUNDINST *ptOther, BOOL fDistance, BOOL fAge)
{
	if (ptInst->bPriority > ptOther->bPriority)
		return TRUE;
	if (ptInst->bPriority < ptOther->bPriority)
		return FALSE;
	if (fDistance)
	{
		if (ptInst->flLengthSquared < ptOther->flLengthSquared)
			return TRUE;
		if (ptInst->flLengthSquared > ptOther->flLengthSquared)
			return FALSE;
	}
	if (fAge)
	{
		if (ptInst->dwStartTick > ptOther->dwStartTick)
			return TRUE;
		if (ptInst->dwStartTick < ptOther->dwStartTick)
			return FALSE;
	}
	return ptOther < ptInst;
}

BOOL __fastcall SoundInstTestUnitHeard(UNIT *ptUnit)
{
	float afLoc[3];

	SoundInstCalcUnitPlace(ptUnit, 0, afLoc);
	if (ClientCalcLengthSquared(afLoc[0], afLoc[1]) <= SOUNDINST_HEARD)
		return TRUE;
	return FALSE;
}

static SOUNDINST *SoundInstFindUnitSpeech(UNIT *ptUnit)
{
	SOUNDINSTNODE *ptNode;
	SOUNDINST *ptInst;
	int nSound;

	for (ptNode = sgptSoundInstList; ptNode; ptNode = ptNode->ptNext)
	{
		ptInst = ptNode->ptInst;
		if (!ptInst || ptInst->dwPlayState != SOUNDINST_PLAYING)
			continue;
		if (ptUnit && !D2SoundUtilListContains(ptInst->ptUnitList, ptUnit))
			continue;
		nSound = ptInst->nSound;
		if (nSound >= ESOUND_FIRST_LOCAL && nSound <= ESOUND_LAST_LOCAL)
			return ptInst;
	}
	return NULL;
}

BOOL __fastcall SoundInstTestUnitSpeechPlaying(UNIT *ptUnit)
{
	return SoundInstFindUnitSpeech(ptUnit) != NULL;
}

void __fastcall SoundInstCreateRandomSpeech(void)
{
	int nSound;

	if (SoundHdrGetTick() % 3 == 0)
	{
		nSound = (int)SoundSongRollBetween(ESOUND_FIRST_LOCAL, ESOUND_LAST_LOCAL);
		SoundInstCreateOrReuse(nSound, NULL, 0, 0, 0);
	}
}

void __fastcall SoundInstToggleSpeech(void)
{
	sgfSoundInst1014a4c0 = !sgfSoundInst1014a4c0;
	if (!sgfSoundInst1014a4c0)
		SoundInstStopSpeech();
}
