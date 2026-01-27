#include "SharedPlatformCode.h"
// Include all GLM core / GLSL features
#include <glm/glm.hpp> // vec2, vec3, mat4, radians

// Include all GLM extensions
#include <glm/ext.hpp> // perspective, translate, rotate


using namespace olc::utils::geom2d;
// Create geometry from a geometry definition
// The shape type, pos/width/height and all transform parameters and surface type must be filled in
// Remaining members of GeometryDefinition are ignored
SimpleGeometry SharedTools::CreateGeometry(const GeometryDefinition &obj)
{
	SimpleGeometry g;

	// Create geometry
	if (obj.shape == GT_Rectangle)
		g = MakeRectangleGeometry(obj.topLeftX, obj.topLeftY, obj.width, obj.height);


	// Transform geometry
	g.SetTransform(
		g.Scale(obj.scaleX, obj.scaleY, obj.scalePoint)
		* g.Skew(obj.skewAngleX, obj.skewAngleY, obj.skewPoint)
		* g.Rotate(obj.rotAngle, obj.rotPoint)
		* g.Move(obj.topLeftX, obj.topLeftY));

	g.SetTransform(g.Identity());
	const auto rotate_pivot_point = g.GetTransformPoint(obj.rotPoint);
	const auto scale_pivot_point = g.GetTransformPoint(obj.scalePoint);
	const auto skew_pivot_point = g.GetTransformPoint(obj.skewPoint);
	const glm::vec3 g_pos(obj.topLeftX, obj.topLeftY, 0.0f);
	//g.SetTransform(g.Move(pnt.x, pnt.y));
	//Scale, then Rotate, then Skew, then Translate
	
	//const D2D1_RECT_F bounds = g.GetBounds();
	//const glm::vec3 pivot_point = GetTransformPoint(point);

	//return D2D1::Matrix3x2F::Rotation(angle, tp);

	glm::mat4 model(1.0f);

	model = glm::translate(model, g_pos);

#if 1
	const glm::vec3 scale_factors(obj.scaleX, obj.scaleY, 1.0f);
	model = glm::translate(model, scale_pivot_point);
	model = glm::scale(model, scale_factors);
	model = glm::translate(model, -scale_pivot_point);
#endif

#if 1
	const glm::vec3 rotation_axis(0.0f, 0.0f, 1.0f);
	model = glm::translate(model, rotate_pivot_point);
	model = glm::rotate(model, glm::radians(obj.rotAngle), rotation_axis);
	model = glm::translate(model, -rotate_pivot_point);
#endif

#if 1
	model = glm::translate(model, skew_pivot_point);
	//model = glm::shearX3D(model, obj.skewAngleX+.4f, obj.skewAngleY);
	model = glm::shearY3D(model, obj.skewAngleY, obj.skewAngleY);
	model = glm::shearX3D(model, obj.skewAngleX, obj.skewAngleX);
	//model = glm::shearX2D(model, obj.skewAngleX + .4f);
	model = glm::translate(model, -skew_pivot_point);
#endif

	g.SetTransform(model);
	// Make sure tiles render aligned to geometry shape
	g.SetAutoAdjustBrushTransform(true);

	return g;
}

SimpleGeometry SharedTools::MakeRectangleGeometry(int x, int y, int width, int height)//x1 = 0, y1 = 0
{
	rect<float> rc;
	rc.pos = { (float)x, (float)y};
	rc.size = { (float)width, (float)height };

	return SimpleGeometry(rc);
}
