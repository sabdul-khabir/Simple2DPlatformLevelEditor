#include "SDL_View.h"
#include "SDL_gfxPrimitives.h"
#include "stb_image.h"
#include "herrors.h"

bool SDL_View::Init(int w, int h, HWND vWind)
{
	Close();
	TRACE("cSpeditView::Init(%i,%i)", w, h);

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

	TRACE("cSpeditView::Init() SUCCESS!!!");

	svWidth = w;
	svHeight = h;
	return true;
}

void SDL_View::Close(void) {

	TRACE("cSpeditView::Close()");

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

void SDL_View::rLine(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	lineRGBA(screen, x1, y1, x2, y2, r, g, b, a);
}

void SDL_View::rString(int x, int y, const char* str, int r, int g, int b, int a)
{
	stringRGBA(screen, x, y, str, r, g, b, a);
}

void SDL_View::rCircle(int x1, int y1, int radius, int r, int g, int b, int a)
{
	circleRGBA(screen, x1, y1, radius, r, g, b, a);
}

void SDL_View::rRectangle(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	rectangleRGBA(screen, x1, y1, x2, y2, r, g, b, a);
}

void SDL_View::rClear(int r, int g, int b, int a)
{

	boxRGBA(screen, 0, 0, screen->w, screen->h, r, g, b, a);
}