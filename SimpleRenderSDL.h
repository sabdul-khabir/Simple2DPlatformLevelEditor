#pragma once

#include <Windows.h>
#include "SDL_Defs.h"
#include "herrors.h"
#include "stb_image.h"
#include "SimpleColour.h"
#include <dwrite.h>//todo remove all direct2d and directwrite dependencies
#include <d2d1.h>//todo remove all direct2d and directwrite dependencies
#include "SimpleGeometry.h"

class ImageSDL
{
public:
	ImageSDL() :hBitmap(NULL), name(NULL), hBrush(NULL) {}

	SDL_Surface* hBitmap;
	HBRUSH hBrush;
	int width;
	int height;
	const TCHAR* name;
};

class ImageBrushSDL
{
public:
	ImageSDL hBrush;
	Colour c;
	ImageBrushSDL()  {}

};

class TextAssetSDL
{
public:

	HFONT hFont;
	HFONT hOldFont;
	unsigned int flags;
};

class SimpleRenderSDL 
{
private:

	HBITMAP hBitmap;//created with CreateBitmap()
	SDL_Surface* screen;//holds the actual memory
	int svWidth, svHeight;

	//Brushes
	//SDL_Color brushColor;
	//SDL_Surface* brushImage;
	Colour clearColor;
	ImageBrushSDL currentBrush;
	TextAssetSDL currentFont;

	void ZeroVars(void);

public:

	SimpleRenderSDL();
	~SimpleRenderSDL();

	bool Init(int w, int h, HWND vWind = NULL);
	void Close(void);

	int GetWidth(void) const
	{
		return svWidth;
	}

	int GetHeight(void) const
	{
		return svHeight;
	}

	bool IsInit(void) const {
		return (screen) ? true : false;
	}

	int BlitSDL(SDL_Surface* surf, SDL_Rect* src, SDL_Rect* dst);
	void Copy(HDC hdcDest);
	void Copy2(HDC hdcDest, int x, int y);

	void Rectangle(int x1, int y1, int x2, int y2, int r, int g, int b, int a);
	void Circle(int x1, int y1, int radius, int r, int g, int b, int a);
	void Line(int x1, int y1, int x2, int y2, int r, int g, int b, int a = SDL_ALPHA_OPAQUE);
	void String(int x, int y, const char* str, int r, int g, int b, int a);
	void Clear(int r, int g, int b, int a);

	void Text(int x, int y, const char* text, Colour c, int rightBounds, int bottomBounds);
	void DrawRectangle(int left, int top, int right, int bottom);
	void FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry);
	void LineWH(int left, int top, int right, int bottom, float thickness);
	void DrawRectangleWH(int left, int top, int width, int height);

	void Blt(SDL_Surface* s, int x, int y);

	void FillGeom(SimpleGeometry);
	// Compat
	ImageSDL MakeImage(const TCHAR* image);
	ImageBrushSDL MakeBrush(ImageSDL pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode = D2D1_EXTEND_MODE::D2D1_EXTEND_MODE_CLAMP);
	ImageBrushSDL MakeBrush(Colour c);

	void SetBackgroundColour(Colour);
	void SetResizableWindow(bool isResizable);

	ImageBrushSDL SetBrush(ImageBrushSDL);
	ImageBrushSDL SetBrush(Colour);

	TextAssetSDL MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT::DWRITE_TEXT_ALIGNMENT_LEADING);
	void SetTextFormat(TextAssetSDL);
};


