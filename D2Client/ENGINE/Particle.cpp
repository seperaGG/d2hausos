#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\ENGINE\\Particle.cpp"
#include "D2Client.h"
#include "D2Macros.h"

int __stdcall ParticleGetAcross(UNIT *ptUnit);
int __stdcall ParticleGetBounces(UNIT *ptUnit);
void __stdcall ParticleSetBounce(UNIT *ptUnit, int nBounces, int nKeeps);
void __fastcall ParticleSetOnSourceUnit(UNIT *ptUnit);
BOOL __stdcall ParticleIsEnded(UNIT *ptUnit);
DWORD __fastcall ParticleTestEndFromBelow(UNIT *ptUnit);

void __stdcall ParticleCreateOnUnit(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);
	DWORD *pdw;
	int i;

	if (!ptParticle)
	{
#line 71
		ptParticle = (PARTICLE *)D2ALLOC2(sizeof(PARTICLE));
#line 73
		D2ASSERT(ptParticle);
	}
	pdw = (DWORD *)ptParticle;
	for (i = 0; i < 19; i++)
		pdw[i] = 0;
	GfxUnitSetParticle(ptUnit, ptParticle);
}

void __stdcall ParticleDestroyOnUnit(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
	{
#line 99
		D2FREE2(ptParticle);
		GfxUnitSetParticle(ptUnit, NULL);
	}
}

int __stdcall ParticleGetScreenX(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nScreenX : 0;
}

int __stdcall ParticleGetScreenY(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nScreenY : 0;
}

int __stdcall ParticleGetScreenHeight(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nScreenHeight : 0;
}

int __stdcall ParticleGetAcrossWhole(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nX >> 11 : 0;
}

int __stdcall ParticleGetDownWhole(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nY >> 11 : 0;
}

int __stdcall ParticleGetUpWhole(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nZ >> 11 : 0;
}

int __stdcall ParticleGetAcross(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nX : 0;
}

int __stdcall ParticleGetDown(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nY : 0;
}
int __stdcall ParticleGetUp(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nZ : 0;
}

void __stdcall ParticleSetPlace(UNIT *ptUnit, int nX, int nY, int nZ)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
	{
		ptParticle->nX = nX << 11;
		ptParticle->nY = nY << 11;
		ptParticle->nZ = nZ << 11;
	}
}

void __stdcall ParticleSetSpeed(UNIT *ptUnit, DWORD dwSpeedX, DWORD dwSpeedY, DWORD dwSpeedZ, DWORD dwWhole)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (!ptParticle)
		return;
	if (dwWhole)
	{
		ptParticle->nSpeedX = (int)(dwSpeedX << 11);
		ptParticle->nSpeedY = (int)(dwSpeedY << 11);
		ptParticle->nSpeedZ = (int)(dwSpeedZ << 11);
	}
	else
	{
		ptParticle->nSpeedX = (int)dwSpeedX;
		ptParticle->nSpeedY = (int)dwSpeedY;
		ptParticle->nSpeedZ = (int)dwSpeedZ;
	}
}

void __stdcall ParticleSetAcceleration(UNIT *ptUnit, DWORD dwAccelX, DWORD dwAccelY, DWORD dwAccelZ, DWORD dwWhole)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);
	if (!ptParticle)
		return;
	if (dwWhole)
	{
		ptParticle->nAccelX = (int)(dwAccelX << 11);
		ptParticle->nAccelY = (int)(dwAccelY << 11);
		ptParticle->nAccelZ = (int)(dwAccelZ << 11);
	}
	else
	{
		ptParticle->nAccelX = (int)dwAccelX;
		ptParticle->nAccelY = (int)dwAccelY;
		ptParticle->nAccelZ = (int)dwAccelZ;
	}
}

void __stdcall ParticleSetEnd(UNIT *ptUnit, DWORD dwEndX, DWORD dwEndY, DWORD dwEndZ, DWORD dwWhole)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (!ptParticle)
		return;
	if (dwWhole)
	{
		ptParticle->nEndX = (int)(dwEndX << 11);
		ptParticle->nEndY = (int)(dwEndY << 11);
		ptParticle->nEndZ = (int)(dwEndZ << 11);
	}
	else
	{
		ptParticle->nEndX = (int)dwEndX;
		ptParticle->nEndY = (int)dwEndY;
		ptParticle->nEndZ = (int)dwEndZ;
	}
}

void __stdcall ParticleSetBounce(UNIT *ptUnit, int nBounces, int nKeeps)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);
	DWORD dwFlags;

	if (ptParticle)
	{
		dwFlags = ptParticle->dwFlags | 4;
		ptParticle->dwFlags = dwFlags;
		ptParticle->nBounces = nBounces;
		ptParticle->nBounceKeepPercent = nKeeps;
	}
}

int __stdcall ParticleGetBounces(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	return ptParticle ? ptParticle->nBounces : 0;
}

DWORD __fastcall ParticleSetNoStepLimit(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
		ptParticle->dwFlags &= ~2u;
	return (DWORD)ptParticle;
}

void __stdcall ParticleUpdate(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);
	PARTICLE *ptOther;
	UNIT *hSourceUnit;
	DWORD dwFlags;
	DWORD dwWhat;

	if (!ptParticle)
		return;
	dwFlags = ptParticle->dwFlags;
	if (dwFlags & 1)
		return;
	ptParticle->nX += ptParticle->nSpeedX;
	ptParticle->nSpeedX += ptParticle->nAccelX;
	ptParticle->nY += ptParticle->nSpeedY;
	ptParticle->nSpeedY += ptParticle->nAccelY;
	ptParticle->nZ += ptParticle->nSpeedZ;
	ptParticle->nSpeedZ += ptParticle->nAccelZ;
	if (dwFlags & 2)
	{
		if (ptParticle->nSteps)
			ptParticle->nSteps--;
		else
		{
			ptParticle->nX = 0;
			ptParticle->dwFlags = dwFlags | 1;
			ptParticle->nY = 0;
		}
	}
	dwFlags = ptParticle->dwFlags;
	if (dwFlags & 4)
	{
		if (ptParticle->nZ >> 11 <= ptParticle->nEndZ)
		{
			ptParticle->nSpeedZ = ptParticle->nBounceKeepPercent * ptParticle->nSpeedZ / -100;
			ptParticle->nZ = ptParticle->nEndZ;
			if (ptParticle->nBounces)
				ptParticle->nBounces--;
			else
				ptParticle->dwFlags = dwFlags | 1;
		}
	}
	else if (dwFlags & 16)
	{
		int nX;
		int nY;

		hSourceUnit = UnitFindReferenced(ptUnit);
		if (hSourceUnit) {
		nX = 0;
		nY = 0;
		dwWhat = 8;
		switch (ptUnit->eType)
		{
		case 1:
			dwWhat = 14;
			break;
		case 3:
#line 424
			D2WARN(UnitGetType (hSourceUnit) == UNIT_MONSTER);
			if (hSourceUnit->dwMode == 0 || hSourceUnit->dwMode == 12)
				return;
			dwWhat = 14;
			break;
		}
		GfxUnitLoadCelOffsets(hSourceUnit, dwWhat, &nX, &nY);
		ptParticle->nScreenX = nX;
		ptParticle->nScreenHeight = nY;
		if (ptUnit->eType == 3)
			ptParticle->nScreenHeight += 10;
		ptOther = GfxUnitGetParticle(hSourceUnit);
		ptParticle->nScreenX += ptOther ? ptOther->nScreenX : 0;
		ptOther = GfxUnitGetParticle(hSourceUnit);
		ptParticle->nScreenHeight += ptOther ? ptOther->nScreenHeight : 0;
		ptParticle->nX = ptParticle->nScreenX;
		ptParticle->nY = ptParticle->nScreenY;
		EnvScreenToTilePair(&ptParticle->nX, &ptParticle->nY);
		ptParticle->nZ = -(ptParticle->nScreenHeight << 11); }
	}
	else if (!(dwFlags & 32) && ptParticle->nX >> 11 <= ptParticle->nEndX && ptParticle->nY >> 11 <= ptParticle->nEndY && ptParticle->nZ >> 11 <= ptParticle->nEndZ)
	{
		ptParticle->nX = ptParticle->nEndX << 11;
		ptParticle->nY = ptParticle->nEndY << 11;
		ptParticle->nZ = ptParticle->nEndZ << 11;
		ptParticle->dwFlags = dwFlags | 1;
	}
	else if ((dwFlags & 32) && ptParticle->nX >> 11 >= ptParticle->nEndX && ptParticle->nY >> 11 >= ptParticle->nEndY && ptParticle->nZ >> 11 >= ptParticle->nEndZ)
	{
		ptParticle->nX = ptParticle->nEndX << 11;
		ptParticle->nY = ptParticle->nEndY << 11;
		ptParticle->nZ = ptParticle->nEndZ << 11;
		ptParticle->dwFlags = dwFlags | 1;
	}
	if (ptParticle->dwFlags & 16)
		return;
	ptParticle->nScreenX = ptParticle->nX >> 11;
	ptParticle->nScreenY = ptParticle->nY >> 11;
	DungeonCalcScaledSubtileToScreen(&ptParticle->nScreenX, &ptParticle->nScreenY);
	ptParticle->nScreenHeight = -(ptParticle->nZ >> 11);
}

void __fastcall ParticleSetFall(UNIT *ptUnit, DWORD dwHeight, DWORD dwSteps)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);
	int nSteps;
	int nFall;

	if (ptParticle)
	{
		ptParticle->dwFlags |= 2;
		ptParticle->nSteps = (int)dwSteps;
		if ((int)dwSteps < 1)
			ptParticle->nSteps = 1;
		ptParticle->nX = 0;
		ptParticle->nY = 0;
		ptParticle->nZ = (int)(dwHeight << 11);
		if (ptParticle->nAccelZ == 0)
			ptParticle->nAccelZ = (int)0xFFFFF000;
		nSteps = ptParticle->nSteps;
		ptParticle->nSpeedX = 0;
		nFall = ptParticle->nAccelZ * nSteps * nSteps;
		ptParticle->nSpeedY = 0;
		ptParticle->nSpeedZ = (-(int)(dwHeight << 11) - nFall / 2) / nSteps;
	}
}

void __fastcall ParticleSetFlag16(UNIT *ptUnit, BOOL fSet)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (!ptParticle)
		return;
	if (fSet)
		ptParticle->dwFlags |= 16;
	else
		ptParticle->dwFlags &= ~16;
}


void __fastcall ParticleSetOnSourceUnit(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
		ptParticle->dwFlags |= 16;
}

DWORD __stdcall ParticleSetEnded(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
		ptParticle->dwFlags |= 1;
	return (DWORD)ptParticle;
}

BOOL __stdcall ParticleIsEnded(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle && (ptParticle->dwFlags & 1))
		return TRUE;
	return FALSE;
}

void __stdcall ParticleSetResumed(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
		ptParticle->dwFlags = (ptParticle->dwFlags & ~1u) | 8;
}

BOOL __stdcall ParticleTestActive(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle && (ptParticle->dwFlags & 1) && !(ptParticle->dwFlags & 8))
		return FALSE;
	return TRUE;
}

void __fastcall ParticleSetEndFromBelow(UNIT *ptUnit, DWORD dwFromBelow)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (!ptParticle)
		return;
	if (dwFromBelow)
		ptParticle->dwFlags |= 32;
	else
		ptParticle->dwFlags &= ~32u;
}

DWORD __fastcall ParticleTestEndFromBelow(UNIT *ptUnit)
{
	PARTICLE *ptParticle = GfxUnitGetParticle(ptUnit);

	if (ptParticle)
	{
		if (ptParticle->dwFlags & 32)
			return TRUE;
		return FALSE;
	}
	return FALSE;
}
