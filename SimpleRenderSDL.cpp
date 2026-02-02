#include "SimpleRenderSDL.h"
#include "SDL_View.h"
#include "SDL_gfxPrimitives.h"
#include "stb_image.h"
#include "herrors.h"
#include "SimpleColour.h"
#include "ImageLoader.h"
#include "SDL_gfxBlitFunc.h"
#include "SDL_gfxPrimitives_font.h"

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
	safeClientRect.left = safeClientRect.right = safeClientRect.top = safeClientRect.bottom = 0;
	gfxPrimitivesSetFont(NULL, 8, 8);
}

bool  SimpleRenderSDL::ResizeScreen(int w, int h, HWND vWind)
{
	if (w == svWidth && h == svHeight)
	{
		return true;
	}

	FreeScreen();

	if (w <= 0 || h <= 0)
	{
		return true;
	}

	void* bits = NULL;

	BITMAPINFO bminfo;
	ZeroMemory(&bminfo, sizeof(BITMAPINFO));

	const int BitsPerPixel = 24;
	const int BytesPerPixel = BitsPerPixel / 8;
	const int pitch = w * BytesPerPixel;// Pitch in bytes per pixel
	const int padding = (4 - (pitch % 4)) % 4;
	const int adj_pitch = pitch + padding;

	bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bminfo.bmiHeader.biWidth = w;
	bminfo.bmiHeader.biHeight = -h;	/* -ve for topdown bitmap */
	bminfo.bmiHeader.biPlanes = 1;
	bminfo.bmiHeader.biSizeImage = h * adj_pitch;
	bminfo.bmiHeader.biXPelsPerMeter = 0;
	bminfo.bmiHeader.biYPelsPerMeter = 0;
	bminfo.bmiHeader.biClrUsed = 0;
	bminfo.bmiHeader.biClrImportant = 0;
	bminfo.bmiHeader.biBitCount = BitsPerPixel;
	bminfo.bmiHeader.biCompression = BI_RGB;
	HDC hdc = GetDC(vWind);
	hBitmap = CreateDIBSection(hdc, &bminfo, DIB_RGB_COLORS, (void**)&bits, NULL, 0);
	ReleaseDC(vWind, hdc);
	if (NULL == hBitmap)return false;

	screen = SDL_CreateRGBSurfaceFrom(bits, w, h, BitsPerPixel, adj_pitch, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
	if (NULL == screen)
	{
		FreeScreen();
		return false;
	}
	screen->flags |= SDL_PREALLOC;

	svWidth = w;
	svHeight = h;

	Viewport.SetSize(w, h);


	TRACE("SimpleRenderSDL::ResizeScreen() SUCCESS!!! W:%i H:%i", w, h);

	return true;
}

void  SimpleRenderSDL::FreeScreen(void)
{
	if (hBitmap) {
		DeleteObject(hBitmap);
		hBitmap = NULL;
	}

	if (screen) {
		SDL_FreeSurface(screen);
		screen = NULL;
	}
}

bool SimpleRenderSDL::IsRendererInit(void)
{
	if (screen == NULL) return false;
	return true;
}
//The client area may be obscured by a toolbar or it just needs to be in a certain position/size. Use this function to acheive that.
void  SimpleRenderSDL::SetSafeClientRect(RECT& rc, HWND hwnd)
{
	if (FALSE == EqualRect(&rc, &safeClientRect))
	{
		const int w = rc.right - rc.left;
		const int h = rc.bottom - rc.top;
		ResizeScreen(w, h, hwnd);
		safeClientRect = rc;
		TRACE("SimpleRenderSDL::SetSafeClientRect() NEW Left:%i Top:%i Right:%i Bottom:%i (W:%i H:%i)", rc.left, rc.top, rc.right, rc.bottom, w, h);
	}
}
void SimpleRenderSDL::Close(void) {

	TRACE("SimpleRenderSDL::Close()");

	//This call frees any font surfaces we may have created
	gfxPrimitivesSetFont(NULL, 0, 0);

	FreeScreen();
	ZeroVars();
}

int SimpleRenderSDL::BlitSDL(SDL_Surface* surf, SDL_Rect* src, SDL_Rect* dst)
{
	return SDL_BlitSurface(surf, src, screen, dst);
}

void SimpleRenderSDL::Copy(HDC hdcDest)
{
	if (!IsRendererInit())
	{ 
		TRACE("SimpleRenderSDL::Copy() - Renderer is not ready!!");
		return;
	}

	HDC myHDC = CreateCompatibleDC(hdcDest);
	if (NULL == myHDC) { TRACE("SimpleRenderSDL::Copy()-BitBlt-CreateCompatibleDC() failed"); return; }

	HGDIOBJ oldobj = SelectObject(myHDC, hBitmap);
	if (NULL == oldobj) { TRACE("SimpleRenderSDL::Copy()-BitBlt-SelectObject() failed"); }
	int bitsPerPixel = GetDeviceCaps(hdcDest, BITSPIXEL);

	int dw = svWidth;//GetDeviceCaps(hdcDest,HORZRES);
	int dh = svHeight;//GetDeviceCaps(hdcDest,VERTRES);
	
	BOOL res = BitBlt(hdcDest, safeClientRect.left, safeClientRect.top, dw, dh, myHDC, 0, 0, SRCCOPY);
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
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	lineRGBA(screen, x1- offset.x, y1-offset.y, x2- offset.x, y2-offset.y, r, g, b, a);
}

void SimpleRenderSDL::String(int x, int y, const char* str, int r, int g, int b, int a)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	stringRGBA(screen, x-offset.x, y-offset.y, str, r, g, b, a);
}

void SimpleRenderSDL::Circle(int x1, int y1, int radius, int r, int g, int b, int a)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	circleRGBA(screen, x1-offset.x, y1-offset.y, radius, r, g, b, a);
}

void SimpleRenderSDL::Rectangle(int x1, int y1, int x2, int y2, int r, int g, int b, int a)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	rectangleRGBA(screen, x1-offset.x, y1-offset.y, x2-offset.x, y2-offset.y, r, g, b, a);
}

void SimpleRenderSDL::Clear(int r, int g, int b, int a)
{
	boxRGBA(screen, 0, 0, screen->w, screen->h, r, g, b, a);
}

void SimpleRenderSDL::Text(int x, int y, const char* text, Colour c, int rightBounds, int bottomBounds)
{
	const COLORREF cref = GetColourRGB(c);
	String(x, y, text, GetRValue(cref), GetGValue(cref), GetBValue(cref), 255);
}

void SimpleRenderSDL::DrawRectangle(int left, int top, int right, int bottom)
{
	int w = right - left;
	int h = bottom - top;

	DrawRectangleWH(left, top, w, h);
}
#define GetAValue(rgb)      (LOBYTE((rgb)>>24))
void SimpleRenderSDL::FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	const COLORREF cref = GetColourRGB(currentBrush.GetColor());
	SDL_Color col;
	col.r = GetRValue(cref);
	col.g = GetGValue(cref);
	col.b = GetBValue(cref);
	col.unused = 255;
	roundedRectangleRGBA(screen, left- offset.x, top-offset.y, left + width- offset.x, top + height-offset.y, rx, col.r, col.g, col.b, col.unused);
}

void SimpleRenderSDL::LineWH(int left, int top, int right, int bottom, float thickness)
{
	const COLORREF cref = GetColourRGB(currentBrush.GetColor());
	SDL_Color col;
	col.r = GetRValue(cref);
	col.g = GetGValue(cref);
	col.b = GetBValue(cref);
	col.unused = 255;
	Line(left, top, left + right, top + bottom, col.r, col.g, col.b, col.unused);
}

void SimpleRenderSDL::DrawRectangleWH(int left, int top, int width, int height)
{
	const COLORREF cref = GetColourRGB(currentBrush.GetColor());
	SDL_Color col;
	col.r = GetRValue(cref);
	col.g = GetGValue(cref);
	col.b = GetBValue(cref);
	col.unused = 255;
	Rectangle(left, top, left + width, top + height, col.r, col.g, col.b, col.unused);
}

void SimpleRenderSDL::Blt(SDL_Surface* s, int x, int y)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();

	SDL_Rect dst;
	dst.x = x - offset.x;
	dst.y = y - offset.y;
	dst.w = s->w;
	dst.h = s->h;

	SDL_Rect src;
	src.x = 0;
	src.y = 0;
	src.w = s->w;
	src.h = s->h;
	//SDL_BlitSurface(s, &src, screen, &dst);

	SDL_gfxBlitRGBA(s, &src, screen, &dst);
	//auto r = MakeBrush(Colour::Yellow);
	SetBrush(Colour::Yellow);
	DrawRectangleWH(x, y, s->w, s->h);
}
float SDL_modff(float x, float* y)
{
#ifdef HAVE_MODFF
	return modff(x, y);
#else
	double double_result, double_y;
	double_result = modf((double)x, &double_y);
	*y = (float)double_y;
	return (float)double_result;
#endif
}

#define SDL_copyp(dst, src)                                                                 \
    memcpy((dst), (src), sizeof(*(src)))

void SDL_FRectToRect(const SDL_FRect* frect, SDL_Rect* rect)
{
	rect->x = static_cast< Sint16>( frect->x);
	rect->y = static_cast<Sint16>( frect->y);
	rect->w = static_cast<Sint16>( frect->w);
	rect->h = static_cast<Sint16>( frect->h);
}

int SDL_gfxFBlitRGBA(SDL_Surface* src, SDL_FRect* srcfrect, SDL_Surface* dst, SDL_FRect* dstfrect)
{
	SDL_Rect srcrect, dstrect;

	SDL_FRectToRect(srcfrect, &srcrect);
	SDL_FRectToRect(dstfrect, &dstrect);

	return SDL_gfxBlitRGBA(src, &srcrect, dst, &dstrect);
}

static bool SDL_RenderTextureTiled_Iterate(SDL_Surface* renderer, SDL_Surface* texture, const SDL_FRect* srcrect, float scale, const SDL_FRect* dstrect)
{
	float tile_width = srcrect->w * scale;
	float tile_height = srcrect->h * scale;
	float float_rows, float_cols;
	float remaining_w = SDL_modff(dstrect->w / tile_width, &float_cols);
	float remaining_h = SDL_modff(dstrect->h / tile_height, &float_rows);
	float remaining_src_w = remaining_w * srcrect->w;
	float remaining_src_h = remaining_h * srcrect->h;
	float remaining_dst_w = remaining_w * tile_width;
	float remaining_dst_h = remaining_h * tile_height;
	int rows = (int)float_rows;
	int cols = (int)float_cols;
	SDL_FRect curr_src, curr_dst;

	SDL_copyp(&curr_src, srcrect);
	curr_dst.y = dstrect->y;
	curr_dst.w = tile_width;
	curr_dst.h = tile_height;
	for (int y = 0; y < rows; ++y) {
		curr_dst.x = dstrect->x;
		for (int x = 0; x < cols; ++x) {
			if (!SDL_gfxFBlitRGBA(texture, &curr_src, renderer, &curr_dst)) {
				return false;
			}
			curr_dst.x += curr_dst.w;
		}
		if (remaining_dst_w > 0.0f) {
			curr_src.w = remaining_src_w;
			curr_dst.w = remaining_dst_w;
			if (!SDL_gfxFBlitRGBA(texture, &curr_src, renderer, &curr_dst)) {
				return false;
			}
			curr_src.w = srcrect->w;
			curr_dst.w = tile_width;
		}
		curr_dst.y += curr_dst.h;
	}
	if (remaining_dst_h > 0.0f) {
		curr_src.h = remaining_src_h;
		curr_dst.h = remaining_dst_h;
		curr_dst.x = dstrect->x;
		for (int x = 0; x < cols; ++x) {
			if (!SDL_gfxFBlitRGBA(texture, &curr_src, renderer, &curr_dst)) {
				return false;
			}
			curr_dst.x += curr_dst.w;
		}
		if (remaining_dst_w > 0.0f) {
			curr_src.w = remaining_src_w;
			curr_dst.w = remaining_dst_w;
			if (!SDL_gfxFBlitRGBA(texture, &curr_src, renderer, &curr_dst)) {
				return false;
			}
		}
	}
	return true;
}
#if 0
void SimpleRenderSDL::BltTiled(SDL_Surface* dst, int x, int y, float scale)
{
	//Respect the viewport transformation
	auto offset = Viewport.GetTranslation();
	SDL_Rect dstRect;
	dstRect.x = x - offset.x;
	dstRect.y = y - offset.y;
	dstRect.w = static_cast<int>(dst->w * scale);
	dstRect.h = static_cast<int>(dst->h * scale);
	SDL_Rect srcRect;
	srcRect.x = 0;
	srcRect.y = 0;
	srcRect.w = dst->w;
	srcRect.h = dst->h;
	//Tile the image to fill the destination rectangle
	for (int posY = dstRect.y; posY < dstRect.y + dstRect.h; posY += srcRect.h)
	{
		for (int posX = dstRect.x; posX < dstRect.x + dstRect.w; posX += srcRect.w)
		{
			SDL_Rect blitDst;
			blitDst.x = posX;
			blitDst.y = posY;
			blitDst.w = srcRect.w;
			blitDst.h = srcRect.h;
			SDL_gfxBlitRGBA(dst, &srcRect, screen, &blitDst);
		}
	}
}
#endif
//For rectangle shapes only, doesn't work for freeform currently
void SimpleRenderSDL::FillGeom(SimpleGeometry geo)
{
	//fill using current brushd
	SDL_Rect rc;

	//Respect the viewport transformation
	const auto offset = Viewport.GetTranslation();

	const auto bound = geo.GetBounds();
	rc.x = bound.left - offset.x;
	rc.y = bound.top - offset.y;
	rc.w = bound.right - bound.left;
	rc.h = bound.bottom - bound.top;
	auto col = GetColourRGB(currentBrush.GetColor());
	SDL_FillRect(screen, &rc, col);
	//TRACE("FilGeom: x:%i y:%i w:%i h:%i", rc.x, rc.y, rc.w, rc.h);
	if (currentBrush.GetType() == BrushType::Color)
	{
		auto col = GetColourRGB(currentBrush.GetColor());
		SDL_FillRect(screen, &rc, col);
	}
	else if(currentBrush.GetType() == BrushType::Image)
	{
		Sint16 vx[4];
		Sint16 vy[4];

		const auto points = geo.UpdatePoints();
		for(int i = 0;i < 4; i++)
		{
			vx[i] = static_cast<Sint16>(points[i].x) - static_cast<Sint16>(offset.x);
			vy[i] = static_cast<Sint16>(points[i].y) - static_cast<Sint16>(offset.y);
		}
		auto img = currentBrush.GetImage();
		texturedPolygon(screen, vx, vy, 4, img.hBitmap, offset.x, offset.y);

		/*
		SDL_FRect fdstrect;
		fdstrect.x = rc.x;
		fdstrect.y = rc.y;
		fdstrect.w = rc.w;
		fdstrect.h = rc.h;
		//tile_width = srcrect->w * scale;
		//scale = tile_width / srcrect->w;
		const float tile_scale = 0.25f;
		const float tile_width = 80.0f * tile_scale;

		auto scaled_img = img.GetScaledVarient(tile_width, tile_width);
		const float scale = 1.0f;

		SDL_FRect fsrcrect;
		fsrcrect.x = 0.0f;
		fsrcrect.y = 0.0f;
		fsrcrect.w = (float)scaled_img->w;
		fsrcrect.h = (float)scaled_img->h;

		SDL_RenderTextureTiled_Iterate(screen, scaled_img, &fsrcrect, scale, &fdstrect);
		*/
	}

}
//Delete the returned/converted string when you are finished with it
const char* ConvertToNarrow(const TCHAR* orig)
{
	if (orig == NULL)
	{
		orig = L"";
	}
	// Convert the wchar_t string to a char* string. Record
	// the length of the original string and add 1 to it to
	// account for the terminating null character.
	size_t origsize = wcslen(orig) + 1;
	size_t convertedChars = 0;

	// Allocate two bytes in the multibyte output string for every wide
	// character in the input string (including a wide character
	// null). Because a multibyte character can be one or two bytes,
	// you should allot two bytes for each character. Having extra
	// space for the new string isn't an error, but having
	// insufficient space is a potential security problem.
	const size_t newsize = origsize * 2;
	// The new string will contain a converted copy of the original
	// string plus the type of string appended to it.
	char* resmem = new char[newsize];

	// Put a copy of the converted string into nstring
	wcstombs_s(&convertedChars, resmem, newsize, orig, _TRUNCATE);

	return resmem;
}

ImageSDL SimpleRenderSDL::MakeImage(const TCHAR* image)
{
	int w = 0;
	int h = 0;
	const char* imageA = ConvertToNarrow(image);
	SDL_Surface* surf = LoadImageFile(imageA, &w, &h);

	//
	delete[] imageA;
	imageA = NULL;

	if (NULL == surf)
	{
		return ImageSDL();
	}

	ImageSDL i;
	i.hBitmap = surf;
	i.width = w;
	i.height = h;
	i.name = image;

	return i;
}

ImageBrushSDL SimpleRenderSDL::MakeBrush(ImageSDL pImage, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode)
{
	ImageBrushSDL b(pImage);

	return b;
}

ImageBrushSDL SimpleRenderSDL::MakeBrush(Colour c)
{
	ImageBrushSDL b(c);

	return b;
}

void SimpleRenderSDL::SetBackgroundColour(Colour c)
{
	clearColor = c;
}

void SimpleRenderSDL::SetResizableWindow(bool isResizable)
{

}
//
ImageBrushSDL SimpleRenderSDL::SetBrush(ImageBrushSDL b)
{
	auto oldBrush = currentBrush;
	currentBrush = b;
	return oldBrush;
}

ImageBrushSDL SimpleRenderSDL::SetBrush(Colour c)
{
	auto oldBrush = currentBrush;
	currentBrush = MakeBrush(c);
	return oldBrush;
}

TextAssetSDL SimpleRenderSDL::MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align)
{
	TextAssetSDL ta;

	ta.hFont;
	return ta;
}

void SimpleRenderSDL::SetTextFormat(TextAssetSDL ta)
{
	currentFont = ta;
}