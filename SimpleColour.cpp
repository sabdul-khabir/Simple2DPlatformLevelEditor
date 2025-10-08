#include "SimpleColour.h"

COLORREF  GetColourRGB(Colour c)
{
	switch (c)
	{
	case Colour::SlateGray:
		return RGB(112, 128, 144);
	case Colour::Yellow:
		return RGB(255, 246, 0);
	case Colour::White:
		return RGB(255, 255, 255);
	case Colour::Black:
		return RGB(0, 0, 0);
	case Colour::LightBlue:
		return RGB(125, 158, 192);
	}
	return RGB(0, 0, 0);
}

const char* GetColourName(Colour c)
{
	switch (c)
	{
	case Colour::SlateGray:
		return "Slate Gray";
	case Colour::Yellow:
		return "Yellow";
	case Colour::White:
		return "White";
	case Colour::Black:
		return "Black";
	case Colour::LightBlue:
		return "LightBlue";
	}
	return "Undefined Colour";
}