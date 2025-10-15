#include "SimpleRender.h"
#include "Resource.h"

using namespace olc::utils::geom2d;

Image SimpleRender::MakeImage(const TCHAR* image)
{
	Image i;

	HINSTANCE hInstance = GetModuleHandle(NULL); // Get instance handle of the current module
	//HRSRC  imageResHandle = FindResource(hInstance, image, MAKEINTRESOURCE(2));
	HBITMAP hBitmap = (HBITMAP)LoadImage(
		hInstance,
		image,
		IMAGE_BITMAP,
		0, // Desired width (0 for default)
		0, // Desired height (0 for default)
		LR_DEFAULTCOLOR | LR_LOADFROMFILE | LR_CREATEDIBSECTION// Or other flags like LR_CREATEDIBSECTION
	);

	if (hBitmap == NULL)
	{
		OutputDebugString(L"SimpleRender::MakeImage - Error loading: ");
		OutputDebugString(image);
		OutputDebugString(L"\n");
		return i;
	}

	// Get the dimensions of the bitmap
	BITMAP bitmap;
	if (GetObject(hBitmap, sizeof(BITMAP), &bitmap) == 0) 
	{
		OutputDebugString(L"SimpleRender::MakeImage - Failed to get bitmap information: ");
		OutputDebugString(image);
		OutputDebugString(L"\n");
		return i;
	}

	i.name = image;
	i.hBitmap = hBitmap;
	i.hBrush = NULL;
	i.width = bitmap.bmWidth;
	i.height = bitmap.bmHeight;

	OutputDebugString(L"SimpleRender::MakeImage - Loading OK: ");
	OutputDebugString(image);
	OutputDebugString(L"\n");

	return i;
}
//HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255));
ImageBrush SimpleRender::MakeBrush(Image image, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode)
{
	ImageBrush ib;

	HBRUSH hBrush = CreatePatternBrush(image.hBitmap);
	if (hBrush == NULL) {
		// Handle error
		OutputDebugString(L"SimpleRender::MakeBrush - Error creating brush: ");
		OutputDebugString(image.name);
		OutputDebugString(L"\n");
		return ib;
	}

	ib.hBrush = hBrush;

	//OutputDebugString(L"SimpleRender::MakeBrush - Created OK: ");
	//OutputDebugString(image.name);
	//OutputDebugString(L"\n");

	return ib;
}

ImageBrush SimpleRender::MakeBrush(Colour c)
{
	ImageBrush ib;
	
	HBRUSH hBrush = CreateSolidBrush(GetColourRGB(c));
	if (hBrush == NULL) {
		// Handle error
		OutputDebugString(L"SimpleRender::MakeBrush - Error creating color brush: ");
	   OutputDebugStringA(GetColourName(c));
		OutputDebugString(L"\n");
		return ib;
	}

	ib.hBrush = hBrush;

	//OutputDebugString(L"SimpleRender::MakeBrush - Created color OK: ");
	//OutputDebugString(c);
	//OutputDebugString(L"\n");

	return ib;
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
	::SetWindowTextA(this->WindowHandle, title);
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


ImageBrush SimpleRender::SetBrush(ImageBrush b, HDC hdc)
{
	b.MakeBrushCurrent(hdc);
	return b;
}

ImageBrush SimpleRender::SetBrush(Colour c, HDC hdc)
{
	auto b = MakeBrush(c);
	b.MakeBrushCurrent(hdc);
	return b;
}


TextAsset SimpleRender::MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align)
{
	TextAsset ta;

	ta.hFont = CreateFont(size, 0, 0, 0, FW_DONTCARE, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_OUTLINE_PRECIS,
		CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, VARIABLE_PITCH, font);//todo delete font on cleanup

	ta.hOldFont = NULL;

	if (align == DWRITE_TEXT_ALIGNMENT_CENTER)
	{
		ta.flags = DT_CENTER | DT_VCENTER;
	}
	else if (align == DWRITE_TEXT_ALIGNMENT_LEADING)
	{
		ta.flags = DT_LEFT;
	}
	else if (align == DWRITE_TEXT_ALIGNMENT_TRAILING)
	{
		ta.flags = DT_RIGHT;
	}
	return ta;///TODO
}

void SimpleRender::SetTextFormat(TextAsset ta, HDC hdc)
{
	ta.hOldFont = (HFONT)SelectObject(hdc, ta.hFont);//todo select old font after drawing
}

void SimpleRender::Text(int x, int y, const char* text, Colour c, int rightBounds, int bottomBounds, HDC hdc)
{
	if (rightBounds <= 0) rightBounds = ResolutionX;
	if (bottomBounds <= 0) bottomBounds = ResolutionY;

	SetTextColor(hdc, GetColourRGB(c));

	RECT txtBounds;
	txtBounds.left = x;
	txtBounds.top = y;
	txtBounds.right = x + rightBounds;
	txtBounds.bottom = y + bottomBounds;

	DrawTextA(hdc, text, -1, &txtBounds, 0);
}


void SimpleRender::DrawRectangle(int left, int top, int right, int bottom, HDC hdc)
{
	Rectangle(hdc, left, top, right, bottom);
}

void SimpleRender::FillRoundedRectangleWH(int left, int top, int width, int height, int rx, int ry, HDC hdc)
{
	RoundRect(hdc, left, top, left + width, top + height, rx, ry);
}

void SimpleRender::LineWH(int left, int top, int right, int bottom, float thickness, HDC hdc)
{


	MoveToEx(hdc, left, top, (LPPOINT)NULL);
	LineTo(hdc, right, bottom);
	//MoveToEx(hdc, (int)x, (int)y - 10, (LPPOINT)NULL);
	//LineTo(hdc, (int)x, (int)y + 10);
}

void SimpleRender::DrawRectangleWH(int left, int top, int width, int height, HDC hdc)
{
	DrawRectangle(left, top, left + width, top + height, hdc);
}
