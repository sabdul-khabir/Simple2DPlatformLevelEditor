#pragma once
#include <Windows.h>
//NOTE: To avoid pollution of this head move SDL functions .cpp along with necessary headers
#include "SDL_Defs.h"
//
//
//
#include "herrors.h"
#include "stb_image.h"
//
class SDL_View {
private:
	HBITMAP hBitmap;//created with CreateBitmap()
	SDL_Surface* screen;//holds the actual memory
	int svWidth, svHeight;
	void ZeroVars(void)
	{
		hBitmap = NULL;
		screen = NULL;
		svWidth = svHeight = -1;
	}
public:
	SDL_View() {
		ZeroVars();
	}
	~SDL_View() {
		Close();
	}
	int GetWidth(void)const
	{
		return svWidth;
	}
	int GetHeight(void)const
	{
		return svHeight;
	}
	bool Init(int w, int h, HWND vWind = NULL);
	bool IsInit(void) {
		return (screen) ? true : false;
	}
	int BlitSDL(SDL_Surface* surf, SDL_Rect* src, SDL_Rect* dst)
	{
		return SDL_BlitSurface(surf, src, screen, dst);
	}
	void Copy(HDC hdcDest)
	{
		HDC myHDC = CreateCompatibleDC(hdcDest);
		if (NULL == myHDC) { TRACE("cSpeditView::Copy()-BitBlt-CreateCompatibleDC() failed"); return; }

		HGDIOBJ oldobj = SelectObject(myHDC, hBitmap);
		if (NULL == oldobj) { TRACE("cSpeditView::Copy()-BitBlt-SelectObject() failed"); }

		int dw = svWidth;//GetDeviceCaps(hdcDest,HORZRES);
		int dh = svHeight;//GetDeviceCaps(hdcDest,VERTRES);

		BOOL res = BitBlt(hdcDest, 0, 0, dw, dh, myHDC, 0, 0, SRCCOPY);
		if (!res) {
			TRACE("cSpeditView::Copy()-BitBlt failed with error:%lu", GetLastError());
		}

		SelectObject(myHDC, oldobj);
		DeleteDC(myHDC);
	}
	void Copy2(HDC hdcDest, int x, int y)
	{
		HDC myHDC = CreateCompatibleDC(hdcDest);
		if (NULL == myHDC)return;

		HGDIOBJ oldobj = SelectObject(myHDC, hBitmap);

		BitBlt(hdcDest, x, y, svWidth, svHeight, myHDC, 0, 0, SRCCOPY);

		SelectObject(myHDC, oldobj);
		DeleteDC(myHDC);
	}
	void rRectangle(int x1, int y1, int x2, int y2, int r, int g, int b, int a);
	void rCircle(int x1, int y1, int radius, int r, int g, int b, int a);
	void rLine(int x1, int y1, int x2, int y2, int r, int g, int b, int a = SDL_ALPHA_OPAQUE);
	void rString(int x, int y, const char* str, int r, int g, int b, int a);
	void rClear(int r, int g, int b, int a);
	void Close(void);
};

SDL_Surface* Free_Image2SDL(FIBITMAP* dib);

