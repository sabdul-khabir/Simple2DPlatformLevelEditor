#include "SimpleGeometry.h"
#include <D2DBaseTypes.h>

void SimpleGeometry::SetTransform(glm::mat4)
{

}

glm::mat4 SimpleGeometry::Scale(float x, float y, GeometryTransformPoint point)
{
	D2D1_RECT_F bounds = GetBounds();
	D2D1_POINT_2F tp;

	switch (point) {

	case PointTopLeft:
		tp.x = bounds.left; tp.y = bounds.top;
		break;

	case PointTopRight:
		tp.x = bounds.right; tp.y = bounds.top;
		break;

	case PointBottomLeft:
		tp.x = bounds.left; tp.y = bounds.bottom;
		break;

	case PointBottomRight:
		tp.x = bounds.right; tp.y = bounds.bottom;
		break;

	case PointCenter:
		tp.x = (bounds.right - bounds.left) / 2 + bounds.left;
		tp.y = (bounds.bottom - bounds.top) / 2 + bounds.top;
		break;

	}
	return D2D1::Matrix3x2F::Scale(scaleX, scaleY, tp);
}

glm::mat4 SimpleGeometry::Skew(float x, float y, GeometryTransformPoint point)
{
	D2D1_RECT_F bounds = GetBounds();
	D2D1_POINT_2F tp;

	switch (point) {

	case PointTopLeft:
		tp.x = bounds.left; tp.y = bounds.top;
		break;

	case PointTopRight:
		tp.x = bounds.right; tp.y = bounds.top;
		break;

	case PointBottomLeft:
		tp.x = bounds.left; tp.y = bounds.bottom;
		break;

	case PointBottomRight:
		tp.x = bounds.right; tp.y = bounds.bottom;
		break;

	case PointCenter:
		tp.x = (bounds.right - bounds.left) / 2 + bounds.left;
		tp.y = (bounds.bottom - bounds.top) / 2 + bounds.top;
		break;

	}
	return D2D1::Matrix3x2F::Skew(angleX, angleY, tp);
}

glm::mat4 SimpleGeometry::Rotate(float angle, GeometryTransformPoint point)
{
	D2D1_RECT_F bounds = GetBounds();
	D2D1_POINT_2F tp;

	switch (point) {

	case PointTopLeft:
		tp.x = bounds.left; tp.y = bounds.top;
		break;

	case PointTopRight:
		tp.x = bounds.right; tp.y = bounds.top;
		break;

	case PointBottomLeft:
		tp.x = bounds.left; tp.y = bounds.bottom;
		break;

	case PointBottomRight:
		tp.x = bounds.right; tp.y = bounds.bottom;
		break;

	case PointCenter:
		tp.x = (bounds.right - bounds.left) / 2 + bounds.left;
		tp.y = (bounds.bottom - bounds.top) / 2 + bounds.top;
		break;

	}
	return D2D1::Matrix3x2F::Rotation(angle, tp);
}
glm::mat4 SimpleGeometry::Move(int x, int y)
{
	return D2D1::Matrix3x2F::Translation(x, y);
}


// Make sure tiles render aligned to geometry shape
void SimpleGeometry::SetAutoAdjustBrushTransform(bool auto_adjust)
{

}

D2D1_RECT_F SimpleGeometry::GetBounds(glm::mat4 mat)
{

}
bool SimpleGeometry::ContainsPoint(int x, int y)
{

}
void SimpleGeometry::Fill(void)
{

}