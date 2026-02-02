#include "SimpleGeometry.h"
#include <D2DBaseTypes.h>
#include <glm/gtx/transform2.hpp> //shear
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "olcUTIL_Geometry2D.h"
#include "herrors.h"

void SimpleGeometry::SetTransform(glm::mat4 t)
{
	transform = t;
}

glm::vec3 SimpleGeometry::GetTransformPoint(const GeometryTransformPoint point)
{
	auto ident = glm::mat4(1.0);
	D2D1_RECT_F bounds = GetBounds(ident);
	glm::vec3 pivot_point = glm::vec3(0.0f);
	const float geo_width = (bounds.right - bounds.left);
	const float geo_height = (bounds.bottom - bounds.top);
	//const float geo_width = std::max(0.0f, bounds.right - bounds.left);
	//const float geo_height = std::max(0.0f, bounds.bottom - bounds.top);
	switch (point) {

	case PointTopLeft:
		pivot_point.x = 0;
		pivot_point.y = 0;
		break;

	case PointTopRight:
		pivot_point.x = geo_width;
		pivot_point.y = 0;
		break;

	case PointBottomLeft:
		pivot_point.x = 0;
		pivot_point.y = geo_height;
		break;

	case PointBottomRight:
		pivot_point.x = geo_width;
		pivot_point.y = geo_height;
		break;

	case PointCenter:
		pivot_point.x = geo_width / 2;
		pivot_point.y = geo_height / 2;
		break;

	}

	switch (point) {

	case PointTopLeft://1
		pivot_point.x = 0;
		pivot_point.y = 0;
		break;

	case PointTopRight:
		pivot_point.x = geo_width;
		pivot_point.y = 0;
		break;

	case PointBottomLeft:
		pivot_point.x = 0;
		pivot_point.y = geo_height;
		break;

	case PointBottomRight://1
		pivot_point.x = geo_width;
		pivot_point.y = geo_height;
		break;

	case PointCenter:
		pivot_point.x = geo_width / 2;
		pivot_point.y = geo_height / 2;
		break;

	}
	const float geo_width_h = geo_width / 2.0f;
	const float geo_height_h = geo_height / 2.0f;

	switch (point) {

	case PointTopLeft://1
		pivot_point.x = 0;
		pivot_point.y = 0;
		break;

	case PointTopRight:
		pivot_point.x = geo_width;
		pivot_point.y = 0;
		break;

	case PointBottomLeft:
		pivot_point.x = 0;
		pivot_point.y = geo_height;
		break;

	case PointBottomRight://1
		pivot_point.x = geo_width;
		pivot_point.y = geo_height;
		break;

	case PointCenter:
		pivot_point.x = geo_width_h;
		pivot_point.y = geo_height_h;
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

	glm::vec4 my_4d_vector(glm::vec3(transform[3]));

	glm::vec4 transformedPoint = glm::vec4(1.0);// = res * my_4d_vector;
	//glm::vec4 transformedPoint = my_4d_vector * res;

	olc::utils::geom2d::rect<float> b;
	b.pos.x = transformedPoint.x;
	b.pos.y = transformedPoint.y;
	b.size.x = geo.size.x;//todo
	b.size.y = geo.size.y;//todo

	return b;
}

struct D2D_RECT_F SimpleGeometry::GetBounds(glm::mat4 mat)
{
	return GetBoundsInternal();
#if 1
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
	b.left = geo.pos.x;// transformedPoint.x;
	b.top = geo.pos.y;// transformedPoint.y;
	b.right = geo.size.x + geo.pos.x;
	b.bottom = geo.size.y + geo.pos.y;
	TRACE("GetBounds() - x1:%f y1:%f x2:%f y2:%f", b.left, b.top, b.right, b.bottom);
	return b;
#else
		// Combine object transform with caller-supplied matrix
	const glm::mat4 combined = transform * mat;

	// Local corners of the geometry (clockwise)
	const glm::vec4 corners[4] = {
		glm::vec4(geo.pos.x,                  geo.pos.y,                   0.0f, 1.0f),
		glm::vec4(geo.pos.x + geo.size.x,    geo.pos.y,                   0.0f, 1.0f),
		glm::vec4(geo.pos.x + geo.size.x,    geo.pos.y + geo.size.y,      0.0f, 1.0f),
		glm::vec4(geo.pos.x,                  geo.pos.y + geo.size.y,     0.0f, 1.0f)
	};

	// Init bounds
	float minx = FLT_MAX;
	float miny = FLT_MAX;
	float maxx = -FLT_MAX;
	float maxy = -FLT_MAX;

	// Transform each corner and extend AABB
	for (const auto &c : corners)
	{
		const glm::vec4 w = combined * c;
		if (w.x < minx) minx = w.x;
		if (w.x > maxx) maxx = w.x;
		if (w.y < miny) miny = w.y;
		if (w.y > maxy) maxy = w.y;
	}

	// If geometry is degenerate (size 0) fall back to geo pos
	if (minx == FLT_MAX || miny == FLT_MAX || maxx == -FLT_MAX || maxy == -FLT_MAX)
	{
		minx = geo.pos.x;
		miny = geo.pos.y;
		maxx = geo.pos.x + geo.size.x;
		maxy = geo.pos.y + geo.size.y;
	}

	D2D_RECT_F b;
	b.left = minx;
	b.top = miny;
	b.right = maxx;
	b.bottom = maxy;

	TRACE("GetBounds() - left:%f top:%f right:%f bottom:%f", b.left, b.top, b.right, b.bottom);
	return b;
#endif
}

struct D2D_RECT_F SimpleGeometry::GetBoundsInternal(void)
{
	// Get world points
	const auto points = UpdatePoints();

	// Init bounds
	float minx = FLT_MAX;
	float miny = FLT_MAX;
	float maxx = -FLT_MAX;
	float maxy = -FLT_MAX;

	// Transform each corner and extend AABB
	for (const auto& c : points)
	{
		if (c.x < minx) minx = c.x;
		if (c.x > maxx) maxx = c.x;
		if (c.y < miny) miny = c.y;
		if (c.y > maxy) maxy = c.y;
	}

	// If geometry is degenerate (size 0) fall back to geo pos
	if (minx == FLT_MAX || miny == FLT_MAX || maxx == -FLT_MAX || maxy == -FLT_MAX)
	{
		minx = geo.pos.x;
		miny = geo.pos.y;
		maxx = geo.pos.x + geo.size.x;
		maxy = geo.pos.y + geo.size.y;
	}

	D2D_RECT_F b;
	b.left = minx;
	b.top = miny;
	b.right = maxx;
	b.bottom = maxy;

	return b;
}

std::vector< DefPointF> SimpleGeometry::UpdatePoints(void)
{
#if 1
	std::vector<DefPointF> outP;
	std::vector<DefPointF> inP;
	//const DefPointF p0{ geo.pos.x, geo.pos.y };
	//const DefPointF p1{ geo.pos.x + geo.size.x, geo.pos.y };
	//const DefPointF p2{ geo.pos.x + geo.size.x, geo.pos.y + geo.size.y };
	//const DefPointF p3{ geo.pos.x, geo.pos.y + geo.size.y };
	const float halfW = geo.size.x / 2.0f;
	const float halfH = geo.size.y / 2.0f;
	//const DefPointF p0{ -halfW, -halfH };
	//const DefPointF p1{ halfW, -halfH };
	//const DefPointF p2{ halfW, halfH };
	//const DefPointF p3{ -halfW, halfH };

	const DefPointF p0{ 0, 0 };
	const DefPointF p1{ geo.size.x, 0 };
	const DefPointF p2{ geo.size.x, geo.size.y };
	const DefPointF p3{ 0, geo.size.y };
	inP.push_back(p0); inP.push_back(p1); inP.push_back(p2); inP.push_back(p3);

	for (const DefPointF& p : inP) {
		const glm::vec4 in4(p.x, p.y, 0.0f, 1.0f);

		const glm::vec4 transformedPoint = transform * in4;
		outP.push_back(DefPointF({ transformedPoint.x, transformedPoint.y }));
	}

	return outP;
#else
	std::vector<DefPointF> outP;
	outP.reserve(4);
	const glm::mat4* overrideTransform;
	// Choose transform: if override provided, use it (replace); otherwise use the geometry's transform.
	// Change this behavior to combine (transform * *overrideTransform) if you prefer the override to be applied on top.
//	const glm::mat4 worldTransform = (overrideTransform != nullptr) ? *overrideTransform : transform;


	// Degenerate geometry - return 4 identical points (optional early-out)
	if (geo.size.x == 0.0f && geo.size.y == 0.0f) {
		glm::vec4 v(geo.pos.x, geo.pos.y, 0.0f, 1.0f);
		glm::vec4 w = transform * v;
		outP.emplace_back(DefPointF{ w.x, w.y });
		outP.emplace_back(DefPointF{ w.x, w.y });
		outP.emplace_back(DefPointF{ w.x, w.y });
		outP.emplace_back(DefPointF{ w.x, w.y });
		return outP;
	}

	// Local corner coordinates (clockwise)
	const std::array<glm::vec2, 4> corners = {
		 glm::vec2(0.0f, 0.0f),
		 glm::vec2(geo.size.x, 0.0f),
		 glm::vec2(geo.size.x, geo.size.y),
		 glm::vec2(0.0f, geo.size.y)
	};

	for (const auto& c : corners) {
		// Construct local point including geo.pos, then transform to world space
		glm::vec4 local(geo.pos.x + c.x, geo.pos.y + c.y, 0.0f, 1.0f);
		glm::vec4 world = transform * local;
		outP.emplace_back(DefPointF{ world.x, world.y });
	}

	return outP;
#endif
}

bool PolygonVersusPoint(const std::vector< DefPointF> points, int worldX, int worldY)
{
	const int num_points = points.size();
	bool intersect = false;
	for (int ind = 0; ind < num_points; ++ind)
	{
		const int next_ind = (ind + 1) % num_points;
		const auto vc = points[ind];
		const auto vn = points[next_ind];
		if (((vc.y > worldY) != (vn.y > worldY)) &&
			(worldX < (vn.x - vc.x) * (worldY - vc.y) / (vn.y - vc.y) + vc.x)) 
		{
			intersect = !intersect;
		}

	}
	return intersect;
}

bool SimpleGeometry::ContainsPoint(int worldX, int worldY)
{
	const auto points = UpdatePoints();

	return PolygonVersusPoint(points, worldX, worldY);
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
	geo.size.x = w;
	geo.size.y = h;
}

void SimpleGeometry::SetDebugGeo(float x, float y, float w, float h)
{
	geo.pos.x = x;
	geo.pos.y = y;
	geo.size.x = w;
	geo.size.y = h;
}