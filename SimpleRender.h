#pragma once
#include "framework.h"
#include <dwrite.h>
#include <d2d1.h>

#include "SimpleGeometry.h"


typedef double(*Simple2DAnimFunc)(double);
// Type required by animation functions
// Animation functions should return a value between -1 and 1
// which is multiplied by intervalMs and added to base to get the final result
//typedef std::function<double(double)> Simple2DAnimFunc;

class Animation 
{
public:
	
	enum CycleType { Repeat, Clamp, Reverse };

	double amplitude;
	int intervalMs;
	int startTime;
	double base;
	bool paused;
	CycleType cycleType;
	Simple2DAnimFunc animFunc;

	Animation(Simple2DAnimFunc func, int interval, double amp, double b, CycleType ct, bool startPaused)
		: animFunc(func), amplitude(amp), intervalMs(interval), base(b), cycleType(ct), paused(startPaused)
	{
		Reset();
	}


		void Reset()
	{
		startTime = GetTickCount();
	}

		double GetAnimOffset()
	{
		return animFunc(GetAnimPos()) * amplitude + base;
	}

		double GetAnimPos()
	{
		double animPc = static_cast<double>(GetTickCount() - startTime) / intervalMs;

		if (cycleType == Repeat)
			animPc -= static_cast<int>(animPc);

		else if (cycleType == Clamp)
			animPc = std::min(animPc, 1.0);

		else if (cycleType == Reverse)
		{
			bool reverseSection = (static_cast<int>(animPc) % 2 == 1);
			animPc -= static_cast<int>(animPc);
			if (reverseSection)
				animPc = 1 - animPc;
		}

		return animPc;
	}
};

class Image
{
public:
	Image() :hBitmap(NULL), name(NULL), hBrush(NULL) {}

	HBITMAP hBitmap;
	HBRUSH hBrush;
	int width;
	int height;
	const TCHAR* name;

	//// memory DC should be compatible with the target HD
	void Draw(HDC targetHDC, int x, int y)
	{
		if (hBitmap != NULL)
		{
			// Create a memory DC compatible with the target HDC
			HDC memDC = CreateCompatibleDC(targetHDC);
			if (!memDC) {
				//MessageBox(NULL, "Failed to create memory DC.", "Error", MB_ICONERROR);
				return;
			}


			// Select the HBITMAP into the memory DC
			HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, hBitmap);
			if (!oldBitmap) {
				//MessageBox(NULL, "Failed to select HBITMAP into memory DC.", "Error", MB_ICONERROR);
				DeleteDC(memDC);
				return;
			}

			// Transfer the bitmap from the memory DC to the target HDC
			if (!BitBlt(targetHDC, x, y, width, height, memDC, 0, 0, SRCCOPY)) {
				//MessageBox(NULL, "Failed to draw the bitmap.", "Error", MB_ICONERROR);
			}

			// Clean up: Restore the original bitmap and delete the memory DC
			SelectObject(memDC, oldBitmap);
			DeleteDC(memDC);
		}
	}

	void CleanupBitmap(void)
	{
		DeleteObject(hBitmap);
		hBitmap = NULL;
		name = NULL;
	}
};

class ImageBrush
{
public:
	HBRUSH hBrush;
	HBRUSH hOldBrush;

	ImageBrush() :hBrush(NULL), hOldBrush(NULL) {}
	void MakeBrushCurrent(HDC hdc)
	{
		// Select the brush into the device context
		hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
	}

	void CleanupBrush(HDC hdc)
	{
		if (hOldBrush != NULL)
		{
			// Restore the old brush and clean up
			SelectObject(hdc, hOldBrush);
		}
		DeleteObject(hBrush);
		hBrush = NULL;
	}
};

class TextAsset
{
public:

	HFONT hFont;
	HFONT hOldFont;
	unsigned int flags;
};

class SimpleRender
{
public:
	SimpleGeometry* Screen;
	int ResolutionX;
	int ResolutionY;
	PWSTR WindowName;
	HWND WindowHandle;

	Image MakeImage(const TCHAR* image);
	ImageBrush MakeBrush(Image pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode = D2D1_EXTEND_MODE::D2D1_EXTEND_MODE_CLAMP);
	ImageBrush MakeBrush(Colour c);
   SimpleGeometry MakeRectangleGeometry(int width, int height);

	HWND GetWindow(void);
	void SetWindowTitle(const char* title);
	void SetWindowName(const TCHAR* name);
	void SetBackgroundColour(Colour);
	void SetResizableWindow(bool isResizable);

	ImageBrush SetBrush(ImageBrush,HDC);
	ImageBrush SetBrush(Colour,HDC);

	TextAsset MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT::DWRITE_TEXT_ALIGNMENT_LEADING);
	void SetTextFormat(TextAsset, HDC hdc);
	void Text(int x, int y, const char* text, Colour c, int rightBounds, int bottomBounds, HDC hdc);

	void DrawRectangle(int left, int top, int right, int bottom, HDC hdc);
	void FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry, HDC hdc);
	void LineWH(int left, int top, int right, int bottom, float thickness, HDC hdc);
	void DrawRectangleWH(int left, int top, int width, int height, HDC hdc);
};