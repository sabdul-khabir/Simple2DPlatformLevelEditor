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
	Image() :hBitmap(NULL) {}

	HBITMAP hBitmap;
	HBRUSH hBrush;
	void Draw(int x, int y) {}

	void CleanupBitmap(void)
	{
		DeleteObject(hBitmap);
		hBitmap = NULL;
	}
};

class ImageBrush
{
public:
	HBRUSH hBrush;

	ImageBrush() :hBrush(NULL) {}

};



enum Colour
{
	SlateGray,
	Yellow, 
	White,
	Black,
	LightBlue
};

class TextAsset
{

};

class SimpleRender
{
public:
	SimpleGeometry* Screen;
	int ResolutionX;
	int ResolutionY;
	PWSTR WindowName;
	HWND WindowHandle;

	Image MakeImageA(const char* image);
	Image MakeImage(const TCHAR* image);
	ImageBrush MakeBrush(Image pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode = D2D1_EXTEND_MODE::D2D1_EXTEND_MODE_CLAMP);
   SimpleGeometry MakeRectangleGeometry(int width, int height);

	HWND GetWindow(void);
	void SetWindowTitle(const char* title);
	void SetWindowName(const TCHAR* name);
	void SetBackgroundColour(Colour);
	void SetResizableWindow(bool isResizable);

	void SetBrush(ImageBrush);
	void SetBrush(Colour);

	TextAsset MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT::DWRITE_TEXT_ALIGNMENT_LEADING);
	void SetTextFormat(TextAsset);
	void Text(int x, int y, const char* text, Colour c = Colour::Black, void* p = nullptr, int rightBounds=0, int bottomBounds=0);

	void DrawRectangle(int left, int top, int right, int bottom);
	void FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry);
	void LineWH(int left, int top, int right, int bottom, float thickness);
	void DrawRectangleWH(int left, int top, int width, int height);
};