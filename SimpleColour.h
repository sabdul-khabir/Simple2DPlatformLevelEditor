#pragma once
#include <windows.h>

enum Colour
{
	SlateGray,
	Yellow,
	White,
	Black,
	LightBlue
};

COLORREF  GetColourRGB(Colour c);

const char* GetColourName(Colour c);