#include "SimpleRender.h"
#include "Resource.h"

using namespace olc::utils::geom2d;

Image SimpleRender::MakeImageA(const char* image)
{
	Image i;

	HINSTANCE hInstance = GetModuleHandle(NULL); // Get instance handle of the current module
	//HRSRC  imageResHandle = FindResource(hInstance, image, MAKEINTRESOURCE(2));
	HBITMAP hBitmap = LoadBitmapA(hInstance, image);
	if (hBitmap == NULL)
	{
		return i;
	}
	i.hBitmap = hBitmap;

	return i;//todo stub
}

Image SimpleRender::MakeImage(const TCHAR* image)
{
#if 0
	HBITMAP hBitmap = (HBITMAP)LoadImage(
		hInstance,
		MAKEINTRESOURCE(IDB_MYBITMAP),
		IMAGE_BITMAP,
		0, // Desired width (0 for default)
		0, // Desired height (0 for default)
		LR_DEFAULTCOLOR // Or other flags like LR_CREATEDIBSECTION
	);
#endif
	Image i;

	HINSTANCE hInstance = GetModuleHandle(NULL); // Get instance handle of the current module
	//HRSRC  imageResHandle = FindResource(hInstance, image, MAKEINTRESOURCE(2));
	HBITMAP hBitmap = LoadBitmap(hInstance, image);
	if (hBitmap == NULL)
	{
		return i;
	}
	i.hBitmap = hBitmap;

	return i;//todo stub
}
//HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255));
ImageBrush SimpleRender::MakeBrush(Image image, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode)
{
	ImageBrush ib;

	HBRUSH hBrush = CreatePatternBrush(image.hBitmap);
	if (hBrush == NULL) {
		// Handle error

		return ib;
	}

	ib.hBrush = hBrush;

	return ib;//todo
}

SimpleGeometry SimpleRender::MakeRectangleGeometry(int width, int height)//x1 = 0, y1 = 0
{
	rect<float> rc;
	rc.pos = { 0.0f, 0.0f };
	rc.size = { (float)width, (float)height };
#if 0
	ID2D1Geometry* g = static_cast<ID2D1Geometry*>(Get());
	ID2D1TransformedGeometry* t = internalTransform(m);
	return Geometry(t, fillType, relativeDrawPos);
	----

	ID2D1RectangleGeometry* geom;

	HRESULT hr = Direct2D->CreateRectangleGeometry(D2D1::RectF(
		static_cast<float>(x1), static_cast<float>(y1), static_cast<float>(x2), static_cast<float>(y2)), &geom);

	if (SUCCEEDED(hr))
		return Geometry(geom, Geometry::Filled, Default);
#endif
	return SimpleGeometry(rc);
}


HWND SimpleRender::GetWindow(void)
{
	return this->WindowHandle;
}

void SimpleRender::SetWindowTitle(const char* title)
{
	//this->WindowName = title;
}

void SimpleRender::SetWindowName(const TCHAR* name)
{
	//this->WindowName = name;
}

void SimpleRender::SetBackgroundColour(Colour)
{

}

void SimpleRender::SetResizableWindow(bool isResizable)
{

}


void SimpleRender::SetBrush(ImageBrush)
{

}

void SimpleRender::SetBrush(Colour)
{

}


TextAsset SimpleRender::MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align)
{
	TextAsset ta;
	return ta;///TODO
}

void SimpleRender::SetTextFormat(TextAsset)
{

}

void SimpleRender::Text(int x, int y, const char* text, Colour c, void* p, int rightBounds, int bottomBounds)
{

}


void SimpleRender::DrawRectangle(int left, int top, int right, int bottom)
{

}

void SimpleRender::FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry)
{

}

void SimpleRender::LineWH(int left, int top, int right, int bottom, float thickness)
{

}

void SimpleRender::DrawRectangleWH(int left, int top, int width, int height)
{

}
