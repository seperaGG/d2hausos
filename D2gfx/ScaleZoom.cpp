#include "D2gfx.h"

static int sgnScaleTarget = 256;
static int sgnScale = 256;

void __fastcall D2GfxScaleApply(void)
{
	sgnScale = sgnScaleTarget;
	gpfnGraphics->field_54(sgnScale);
}

int __fastcall D2GfxScaleGet(void)
{
	return sgnScale;
}

void __fastcall D2GfxScaleReset(void)
{
	sgnScale = 256;
	gpfnGraphics->field_54(sgnScale);
}

void __fastcall D2GfxScaleStepUp(void)
{
	if (sgnScaleTarget < 512)
	{
		sgnScaleTarget += 32;
		if (sgnScaleTarget > 512)
			sgnScaleTarget = 512;
	}
}

void __fastcall D2GfxScaleStepDown(void)
{
	if (sgnScaleTarget > 256)
	{
		sgnScaleTarget -= 32;
		if (sgnScaleTarget < 256)
			sgnScaleTarget = 256;
	}
}
