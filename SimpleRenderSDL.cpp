#include "SimpleRenderSDL.h"
#include "SDL_View.h"
#include "SDL_gfxPrimitives.h"
#include "stb_image.h"
#include "herrors.h"

SimpleRenderSDL::SimpleRenderSDL() 
{
	ZeroVars();
}

SimpleRenderSDL::~SimpleRenderSDL() 
{
	Close();
}

void SimpleRenderSDL::ZeroVars(void)
{
	hBitmap = NULL;
	screen = NULL;
	svWidth = svHeight = -1;
}

bool SimpleRenderSDL::Init(int w, int h, HWND vWind)
{
	Close();
	TRACE("SimpleRenderSDL::Init(%i,%i)", w, h);

	void* bits = NULL;

	BITMAPINFO bminfo;

	memset(&bminfo, 0, sizeof(BITMAPINFO));

	bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bminfo.bmiHeader.biWidth = w;
	bminfo.bmiHeader.biHeight = -h;	/* -ve for topdown bitmap */
	bminfo.bmiHeader.biPlanes = 1;
	bminfo.bmiHeader.biSizeImage = h * (w * 4);
	bminfo.bmiHeader.biXPelsPerMeter = 0;
	bminfo.bmiHeader.biYPelsPerMeter = 0;
	bminfo.bmiHeader.biClrUsed = 0;
	bminfo.bmiHeader.biClrImportant = 0;
	bminfo.bmiHeader.biBitCount = 32;
	bminfo.bmiHeader.biCompression = BI_RGB;
	HDC hdc = GetDC(vWind);
	hBitmap = CreateDIBSection(hdc, &bminfo, DIB_RGB_COLORS, (void**)&bits, NULL, 0);
	ReleaseDC(vWind, hdc);
	if (NULL == hBitmap)return false;

	screen = SDL_CreateRGBSurfaceFrom(bits, w, h, 32, w * 4, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	if (NULL == screen)return false;

	TRACE("SimpleRenderSDL::Init() SUCCESS!!!");

	svWidth = w;
	svHeight = h;
	return true;
}

void SimpleRenderSDL::Close(void) {

	TRACE("SimpleRenderSDL::Close()");

	//This call frees any font surfaces we may have created
	gfxPrimitivesSetFont(NULL, 0, 0);

	if (hBitmap) {
		DeleteObject(hBitmap);
	}
	if (screen) {
		SDL_FreeSurface(screen);
	}
	ZeroVars();
}

int SimpleRenderSDL::BlitSDL(SDL_Surface* surf, SDL_Rect* src, SDL_Rect* dst)
{
	return SDL_BlitSurface(surf, src, screen, dst);
}

void SimpleRenderSDL::Copy(HDC hdcDest)
{
	HDC myHDC = CreateCompatibleDC(hdcDest);
	if (NULL == myHDC) { TRACE("SimpleRenderSDL::Copy()-BitBlt-CreateCompatibleDC() failed"); return; }

	HGDIOBJ oldobj = SelectObject(myHDC, hBitmap);
	if (NULL == oldobj) { TRACE("SimpleRenderSDL::Copy()-BitBlt-SelectObject() failed"); }

	int dw = svWidth;//GetDeviceCaps(hdcDest,HORZRES);
	int dh = svHeight;//GetDeviceCaps(hdcDest,VERTRES);

	BOOL res = BitBlt(hdcDest, 0, 0, dw, dh, myHDC, 0, 0, SRCCOPY);
	if (!res) {
		TRACE("SimpleRenderSDL::Copy()-BitBlt failed with error:%lu", GetLastError());
	}

	SelectObject(myHDC, oldobj);
	DeleteDC(myHDC);
}

void SimpleRenderSDL::Copy2(HDC hdcDest, int x, int y)
{
	HDC myHDC = CreateCompatibleDC(hdcDest);
	if (NULL == myHDC)return;

	HGDIOBJ oldobj = SelectObject(myHDC, hBitmap);

	BitBlt(hdcDest, x, y, svWidth, svHeight, myHDC, 0, 0, SRCCOPY);

	SelectObject(myHDC, oldobj);
	DeleteDC(myHDC);
}

void SimpleRenderSDL::Line(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	lineRGBA(screen, x1, y1, x2, y2, r, g, b, a);
}

void SimpleRenderSDL::String(int x, int y, const char* str, int r, int g, int b, int a)
{
	stringRGBA(screen, x, y, str, r, g, b, a);
}

void SimpleRenderSDL::Circle(int x1, int y1, int radius, int r, int g, int b, int a)
{
	circleRGBA(screen, x1, y1, radius, r, g, b, a);
}

void SimpleRenderSDL::Rectangle(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	rectangleRGBA(screen, x1, y1, x2, y2, r, g, b, a);
}

void SimpleRenderSDL::Clear(int r, int g, int b, int a)
{

	boxRGBA(screen, 0, 0, screen->w, screen->h, r, g, b, a);
}

void SimpleRenderSDL::Text(int x, int y, const char* text, Colour c, int rightBounds, int bottomBounds)
{

}

void SimpleRenderSDL::DrawRectangle(int left, int top, int right, int bottom)
{
	int w = right - left;
	int h = bottom - top;

	DrawRectangleWH(left, top, w, h);
}

void SimpleRenderSDL::FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry)
{
	roundedRectangleRGBA(screen, left, top, left + width, top + height, rx, brushColor.r, brushColor.g, brushColor.b, brushColor.unused);
}

void SimpleRenderSDL::LineWH(int left, int top, int right, int bottom, float thickness)
{
	Line(left, top, left + right, top + bottom, brushColor.r, brushColor.g, brushColor.b, brushColor.unused);
}

void SimpleRenderSDL::DrawRectangleWH(int left, int top, int width, int height)
{
	Rectangle(left, top, left + width, top + height, brushColor.r, brushColor.g, brushColor.b, brushColor.unused);
}