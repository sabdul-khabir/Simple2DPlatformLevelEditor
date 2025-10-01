#include "SimpleRender.h"

Image SimpleRender::MakeImageA(const char* image)
{
	Image i;
	return i;
}

Image SimpleRender::MakeImage(const TCHAR* image)
{

}

ImageBrush SimpleRender::MakeBrush(Image image, D2D1_EXTEND_MODE hmode, D2D1_EXTEND_MODE vmode)
{

}

SimpleGeometry SimpleRender::MakeRectangleGeometry(int width, int height)
{

}


HWND SimpleRender::GetWindow(void)
{

}

void SimpleRender::SetWindowTitle(const char* title)
{

}

void SimpleRender::SetWindowName(const TCHAR* name)
{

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


TextAsset SimpleRender::MakeTextFormat(const TCHAR* font, float size, DWRITE_TEXT_ALIGNMENT align = DWRITE_TEXT_ALIGNMENT::DWRITE_TEXT_ALIGNMENT_LEADING)
{

}

void SimpleRender::SetTextFormat(TextAsset)
{

}

void SimpleRender::Text(int x, int y, const char* text, Colour c = Colour::Black, void* p = nullptr, int rightBounds = 0, int bottomBounds = 0)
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
