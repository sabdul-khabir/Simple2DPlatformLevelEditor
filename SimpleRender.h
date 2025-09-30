#pragma once
#include "framework.h"
#include <dwrite.h>
#include <d2d1.h>
// Include all GLM core / GLSL features
#include <glm/glm.hpp> // vec2, vec3, mat4, radians

// Include all GLM extensions
#include <glm/ext.hpp> // perspective, translate, rotate
// A transformation point
enum GeometryTransformPoint
{
   PointCenter, PointTopLeft, PointTopRight, PointBottomLeft, PointBottomRight
};
typedef double(*Simple2DAnimFunc)(double);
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
	void Draw(int x, int y);
};

class ImageBrush
{

};

class SimpleGeometry
{

public:
	void SetTransform(glm::mat4);
	glm::mat4 Scale(float x, float y, GeometryTransformPoint point);
	glm::mat4 Skew(float x, float y, GeometryTransformPoint point);
	glm::mat4 Rotate(float angle, GeometryTransformPoint point);
	glm::mat4 Move(int x, int y);


	// Make sure tiles render aligned to geometry shape
	void SetAutoAdjustBrushTransform(bool auto_adjust);


	D2D1_RECT_F GetBounds(void);
	D2D1_RECT_F GetBounds(glm::mat4);
	bool ContainsPoint(int x, int y);
	void Fill(void);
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

	Image* MakeImageA(const char* image);
	Image* MakeImage(const TCHAR* image);
	ImageBrush MakeBrush(Image* pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode = D2D1_EXTEND_MODE::D2D1_EXTEND_MODE_CLAMP);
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
	void Text(int x, int y, const char* text, Colour c = Colour::Black, void* p, int rightBounds, int bottomBounds);

	void DrawRectangle(int left, int top, int right, int bottom);
	void FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry);
	void LineWH(int left, int top, int right, int bottom, float thickness);
	void DrawRectangleWH(int left, int top, int width, int height);
};