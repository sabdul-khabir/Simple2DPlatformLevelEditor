#include "SDL_View.h"
#include "SDL_gfxPrimitives.h"
#include "stb_image.h"


/*
 * Set the pixel at (x, y) to the given value
 * NOTE: The surface must be locked before calling this!
 */
Uint8* getpixelp(SDL_Surface* surface, int x, int y)
{
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

	return p;
}
void putpixel(SDL_Surface* surface, int x, int y, Uint32 pixel)
{
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)surface->pixels + y * surface->pitch + x * bpp;

	switch (bpp) {
	case 1:
		*p = pixel;
		break;

	case 2:
		*(Uint16*)p = pixel;
		break;

	case 3:
		if (SDL_BYTEORDER == SDL_BIG_ENDIAN) {
			p[0] = (pixel >> 16) & 0xff;
			p[1] = (pixel >> 8) & 0xff;
			p[2] = pixel & 0xff;
		}
		else {
			p[0] = pixel & 0xff;
			p[1] = (pixel >> 8) & 0xff;
			p[2] = (pixel >> 16) & 0xff;
		}
		break;

	case 4:
		*(Uint32*)p = pixel;
		break;
	}
}

Uint8* getpixel_stb(unsigned char* image_data, int x, int y, int width, int height, int numchannels)
{
	int bpp = numchannels;
	int pitch = width * bpp;
	/* Here p is the address to the pixel we want to set */
	Uint8* p = (Uint8*)image_data + y * pitch + x * bpp;

	return p;
}

SDL_Surface* STB_IMAGE_2_SDL(unsigned char* image_data, int width, int height, int numchannels)
{
	if (numchannels != 4) return NULL;

	SDL_Surface* surf = SDL_CreateRGBSurface(SDL_SWSURFACE | SDL_SRCALPHA | SDL_SRCCOLORKEY, width, height, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	if (NULL == surf)return NULL;


	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++)
		{

			Uint8* col = getpixel_stb(image_data, x, y, width, height, numchannels);
			//putpixel(surf,x,y, Uint32 pixel)
			Uint8* pix = getpixelp(surf, x, y);
#if 1
			//BGRA FORMAT FOR WINDOWS
			pix[0] = col[2];
			pix[1] = col[1];
			pix[2] = col[0];
			pix[3] = col[3];
#else
			pix[3] = color.rgbRed;
			pix[2] = color.rgbGreen;
			pix[1] = color.rgbBlue;
			pix[0] = color.rgbReserved;
#endif
		}

	return surf;
}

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