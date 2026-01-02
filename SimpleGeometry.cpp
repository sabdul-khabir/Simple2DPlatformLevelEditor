#include "SimpleGeometry.h"
#include <D2DBaseTypes.h>
#include <glm/gtx/transform2.hpp> //shear
#include "olcUTIL_Geometry2D.h"

void SimpleGeometry::SetTransform(glm::mat4 t)
{
	transform = t;
}

glm::vec3 SimpleGeometry::GetTransformPoint(const GeometryTransformPoint point)
{
	auto ident = glm::mat4(1.0);
	D2D1_RECT_F bounds = GetBounds(ident);
	glm::vec3 pivot_point = glm::vec3(0.0f);

	switch (point) {

	case PointTopLeft:
		pivot_point.x = bounds.left; 
		pivot_point.y = bounds.top;
		break;

	case PointTopRight:
		pivot_point.x = bounds.right; 
		pivot_point.y = bounds.top;
		break;

	case PointBottomLeft:
		pivot_point.x = bounds.left; 
		pivot_point.y = bounds.bottom;
		break;

	case PointBottomRight:
		pivot_point.x = bounds.right; 
		pivot_point.y = bounds.bottom;
		break;

	case PointCenter:
		pivot_point.x = (bounds.right - bounds.left) / 2 + bounds.left;
		pivot_point.y = (bounds.bottom - bounds.top) / 2 + bounds.top;
		break;

	}

	return pivot_point;
}

glm::mat4 SimpleGeometry::Scale(float scaleX, float scaleY, GeometryTransformPoint point)
{
	const D2D1_RECT_F bounds = GetBounds(glm::mat4(1.0));
	const glm::vec3 pivot_point = GetTransformPoint(point);
	const glm::vec3 scale_factors(scaleX, scaleY, 1.0f);

	//return D2D1::Matrix3x2F::Scale(scaleX, scaleY, tp);
	glm::mat4 model = this->transform;
	model = glm::translate(model, pivot_point);
	model = glm::scale(model, scale_factors);
	model = glm::translate(model, -pivot_point);

	return model;
}

glm::mat4 SimpleGeometry::Skew(float angleX, float angleY, GeometryTransformPoint point)
{
	const D2D1_RECT_F bounds = GetBounds();
	const glm::vec3 pivot_point = GetTransformPoint(point);
	
	//return D2D1::Matrix3x2F::Skew(angleX, angleY, tp);
	glm::mat4 model = this->transform;
	model = glm::translate(model, pivot_point);
	model = glm::shearZ3D(model, angleX, angleY);
	model = glm::translate(model, -pivot_point);

	return model;
}

glm::mat4 SimpleGeometry::Rotate(float angle_in_degrees, GeometryTransformPoint point)
{
	const D2D1_RECT_F bounds = GetBounds();
	const glm::vec3 pivot_point = GetTransformPoint(point);
	const glm::vec3 rotation_axis(0.0f, 0.0f, 1.0f);
	//return D2D1::Matrix3x2F::Rotation(angle, tp);

	glm::mat4 model = this->transform;
	model = glm::translate(model, pivot_point);
	model = glm::rotate(model, glm::radians(angle_in_degrees), rotation_axis);
	model = glm::translate(model, -pivot_point);

	return model;
}

glm::mat4 SimpleGeometry::Move(int x, int y)
{
	//return D2D1::Matrix3x2F::Translation(x, y);
	return glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0));
}


// Make sure tiles render aligned to geometry shape
void SimpleGeometry::SetAutoAdjustBrushTransform(bool auto_adjust)
{

}
//mat should contain scoll position
olc::utils::geom2d::rect<float> SimpleGeometry::GetBounds2(glm::mat4 mat)
{
	//ID2D1Geometry& geom = *static_cast<ID2D1Geometry*>(resource.get());

	//D2D1_MATRIX_3X2_F wt;
	//renderer->Screen->GetTransform(&wt);

	//D2D1_RECT_F bounds;
	//if (fillType == Filled)
	//	geom.GetBounds(transform * trans * wt, &bounds);
	//else
	//	geom.GetWidenedBounds(strokeWidth < 0.f ? defaultStrokeWidth : strokeWidth, strokeStyle == NULL ? defaultStrokeStyle : strokeStyle, transform * trans * wt, &bounds);

	glm::mat4 res = transform * mat;

	glm::vec4 my_4d_vector(glm::vec3(transform[3]) );

	glm::vec4 transformedPoint = glm::vec4(1.0);// = res * my_4d_vector;
	//glm::vec4 transformedPoint = my_4d_vector * res;

	olc::utils::geom2d::rect<float> b;
	b.pos.x = transformedPoint.x;
	b.pos.y = transformedPoint.y;
	b.size.x = 0;//todo
	b.size.y = 0;//todo

	return b;
}

struct D2D_RECT_F SimpleGeometry::GetBounds(glm::mat4 mat)
{
	//ID2D1Geometry& geom = *static_cast<ID2D1Geometry*>(resource.get());

	//D2D1_MATRIX_3X2_F wt;
	//renderer->Screen->GetTransform(&wt);

	//D2D1_RECT_F bounds;
	//if (fillType == Filled)
	//	geom.GetBounds(transform * trans * wt, &bounds);
	//else
	//	geom.GetWidenedBounds(strokeWidth < 0.f ? defaultStrokeWidth : strokeWidth, strokeStyle == NULL ? defaultStrokeStyle : strokeStyle, transform * trans * wt, &bounds);

	glm::mat4 res = transform * mat;

	glm::vec4 my_4d_vector(glm::vec3(transform[3]));

	glm::vec4 transformedPoint = glm::vec4(1.0);// = res * my_4d_vector;
	//glm::vec4 transformedPoint = my_4d_vector * res;

	D2D_RECT_F b;
	b.left = transformedPoint.x;
	b.top = transformedPoint.y;
	b.right = 0;//todo
	b.bottom = 0;//todo

	return b;
}

bool SimpleGeometry::ContainsPoint(int x, int y)
{
	D2D1_MATRIX_3X2_F wt;
	//renderer->Screen->GetTransform(&wt);

	BOOL contains = FALSE;
	//GetGeometry().GetOriginalGeometry()->FillContainsPoint(point, wt, &contains);
	return (contains == TRUE);
}

void SimpleGeometry::Fill(HDC hdc)
{
	// Draw a filled rectangle using the brush
	Rectangle(hdc, 50, 50, 200, 150);
}

glm::vec3 SimpleGeometry::GetTranslation(void)
{
	return glm::vec3(transform[3]);
}

void SimpleGeometry::SetSize(float w, float h)
{
	geo.pos.x = 0.0f;
	geo.pos.y = 0.0f;
	geo.size.x = w;
	geo.size.y = h;
}