#include "SimpleRender.h"

using namespace olc::utils::geom2d;

Image SimpleRender::MakeImageA(const char* image)
{
	Image i;
	return i;
}

Image SimpleRender::MakeImage(const TCHAR* image)
{
	Image i;
	return i;//todo stub
}

ImageBrush SimpleRender::MakeBrush(Image image, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode)
{
	ImageBrush ib;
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
