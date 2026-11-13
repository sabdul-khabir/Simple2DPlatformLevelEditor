#pragma once

#include <Windows.h>
#include "SDL_Defs.h"
#include "herrors.h"
#include "stb_image.h"
#include "SimpleColour.h"
#include <dwrite.h>//todo remove all direct2d and directwrite dependencies
#include <d2d1.h>//todo remove all direct2d and directwrite dependencies
#include "SimpleGeometry.h"
#include "SDL_rotozoom.h"

class ImageSDL
{
protected:
	SDL_Surface* scaled[4];

public:
	ImageSDL() :hBitmap(NULL), name(NULL), hBrush(NULL), scaled{ 0 } {}
	ImageSDL(const ImageSDL& i) :hBitmap(i.hBitmap), name(i.name), hBrush(i.hBrush), width(i.width), height(i.height), channels(i.channels), scaled{ 0 } {
		for(int ind= 0;ind < 4;ind++)
		{
			scaled[ind] = i.scaled[ind];
		}
	}

	SDL_Surface* hBitmap;
	HBRUSH hBrush;
	int width;
	int height;
	const TCHAR* name;
	int channels;

	SDL_Surface* GetScaledVarient(const int w, const int h)
	{
		if (hBitmap != NULL)
		{
			if(hBitmap->w == w && hBitmap->h == h)
			{
				return hBitmap;
			}
		}

		int empty_index = -1;
		for(int i =0 ;i < 4;i++)
		{
			if(scaled[i] != NULL)
			{
				if(scaled[i]->w == w && scaled[i]->h == h)
				{
					return scaled[i];
				}
			}
			else if(empty_index == -1)
			{
				empty_index = i;
			}
		}

		if(empty_index != -1)
		{
			SDL_Surface* new_surf = zoomSurface(hBitmap, (double)w / (double)hBitmap->w, (double)h / (double)hBitmap->h, SMOOTHING_ON);
			scaled[empty_index] = new_surf;
			return new_surf;
		}

		return NULL;
	}
};

enum class BrushType
{
	None,
	Image,
	Color
};

class ImageBrushSDL
{
	BrushType type;
	ImageSDL hBrush;
	Colour c;
	D2D1_EXTEND_MODE extendX = D2D1_EXTEND_MODE_WRAP;
	D2D1_EXTEND_MODE extendY = D2D1_EXTEND_MODE_WRAP;
public:

	ImageBrushSDL(): type(BrushType::None)  {}
	ImageBrushSDL(ImageSDL b, D2D1_EXTEND_MODE ex = D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE ey = D2D1_EXTEND_MODE_WRAP)
		: hBrush(b), type(BrushType::Image), extendX(ex), extendY(ey) {}
	ImageBrushSDL(Colour col): c(col), type(BrushType::Color) {}

	D2D1_EXTEND_MODE GetExtendX(void) const { return extendX; }
	D2D1_EXTEND_MODE GetExtendY(void) const { return extendY; }

	void SetImage(ImageSDL b) { hBrush = b; type = BrushType::Image; }
	void SetColor(Colour col) { c = col; type = BrushType::Color; }

	BrushType GetType(void) { return type; }
	ImageSDL GetImage(void) { return hBrush; }
	Colour GetColor(void) { return c; }

	void Reset(void)
	{
		type = BrushType::None;
	}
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
protected:

	HBITMAP hBitmap;//created with CreateBitmap()
	SDL_Surface* screen;//holds the actual memory
	int svWidth, svHeight;
	RECT safeClientRect;//where to blt the bitmap on the client rect
	//Brushes
	//SDL_Color brushColor;
	//SDL_Surface* brushImage;
	Colour clearColor;
	ImageBrushSDL currentBrush;
	TextAssetSDL currentFont;
	SimpleGeometry Viewport;

	void ZeroVars(void);

	void FreeScreen(void);
public:

	SimpleRenderSDL();
	~SimpleRenderSDL();

	void Close(void);
	void SetSafeClientRect(RECT& rc, HWND vWind);
	bool ResizeScreen(int w, int h, HWND vWnd);
	bool IsRendererInit(void);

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

	// Draw an image scaled to the given screen rectangle (ignores the viewport), alpha blended
	void BltStretched(SDL_Surface* s, int x, int y, int w, int h);

	// Fill geometry with the current brush. Image brushes are mapped through the
	// geometry's transform (like Simple2D's SetAutoAdjustBrushTransform(true)) so
	// tiles scale, skew and rotate with the shape.
	void FillGeom(SimpleGeometry);
	// Compat
	ImageSDL MakeImage(const TCHAR* image);
	ImageBrushSDL MakeBrush(ImageSDL pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode);
	Colour GetBackgroundColour(void) const { return clearColor; }
	ImageBrushSDL MakeBrush(Colour c);

	void SetBackgroundColour(Colour);
	void SetResizableWindow(bool isResizable);

	ImageBrushSDL SetBrush(ImageBrushSDL);
	ImageBrushSDL SetBrush(Colour);

	TextAssetSDL MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT::DWRITE_TEXT_ALIGNMENT_LEADING);
	void SetTextFormat(TextAssetSDL);
};


