/* A source file of its own; its name is ours (it sorts behind SaveLoad). In 1.14d the function stands between BNet.cpp and SaveLoad.cpp on Windows and behind the end of SaveLoad.cpp on the Mac. */
#include "D2Launch.h"

void __fastcall MainMenusBackground(void)
{
	MainMenusClear();
	MainMenusCreateChild(8);
	MainMenusCreateChild(6);
	MainMenusCreateChild(7);
	MainMenusLoadPalette(gszPaletteSkyDat, gszPaletteSkyPl2);
	MainMenusAdjustLayout();
}
