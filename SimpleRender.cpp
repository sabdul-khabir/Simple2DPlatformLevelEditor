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
		_tprintf(L"LoadImage failed image:%s (%d)\n", image, GetLastError());
		const int BUFSIZE = 1000;
		DWORD  retval = 0;
		BOOL   success;
		TCHAR  buffer[BUFSIZE] = TEXT("");
		TCHAR  buf[BUFSIZE] = TEXT("");
		TCHAR** lppPart = { NULL };
		retval = GetFullPathName(image,
			BUFSIZE,
			buffer,
			lppPart);

		if (retval == 0)
		{
			// Handle an error condition.
			char abuf[1024];
			sprintf_s(abuf, "GetFullPathName failed (%d)\n", GetLastError());
			OutputDebugStringA(abuf);
			//return i;
		}
		else
		{
			wchar_t wbuf[1024];
			_stprintf_s(wbuf, TEXT("The full path name is:  %s\n"), buffer);
			OutputDebugString(wbuf);
			if (lppPart != NULL && *lppPart != 0)
			{
				_stprintf_s(wbuf, TEXT("The final component in the path name is:  %s\n"), *lppPart);
				OutputDebugString(wbuf);
			}
		}
		OutputDebugString(L"SimpleRender::MakeImage - Error loading: ");
		OutputDebugString(image);
		OutputDebugString(L"\n");
		return i;
	}

	i.hBitmap = hBitmap;

	OutputDebugString(L"SimpleRender::MakeImage - Loading OK: ");
	OutputDebugString(image);
	OutputDebugString(L"\n");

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
