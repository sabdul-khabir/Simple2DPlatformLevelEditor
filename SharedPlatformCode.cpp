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
/*
	else // GT_Freeform (or other) -> build bounding rect from in_points if present
	{
		if (!obj.in_points.empty())
		{
			float minx = std::numeric_limits<float>::infinity();
			float miny = std::numeric_limits<float>::infinity();
			float maxx = -std::numeric_limits<float>::infinity();
			float maxy = -std::numeric_limits<float>::infinity();

			for (const auto &p : obj.in_points)
			{
				minx = std::min(minx, p.x);
				miny = std::min(miny, p.y);
				maxx = std::max(maxx, p.x);
				maxy = std::max(maxy, p.y);
			}

			int ix = static_cast<int>(std::floor(minx));
			int iy = static_cast<int>(std::floor(miny));
			int iw = static_cast<int>(std::ceil(maxx - minx));
			int ih = static_cast<int>(std::ceil(maxy - miny));

			g = MakeRectangleGeometry(ix, iy, std::max(1, iw), std::max(1, ih));
		}
		else
		{
			// Fallback to the provided top-left / size even if shape isn't rectangle
			g = MakeRectangleGeometry(obj.topLeftX, obj.topLeftY, std::max(1, obj.width), std::max(1, obj.height));
		}
	}
*/

	// Transform geometry
	/*
	g.SetTransform(
		g.Scale(obj.scaleX, obj.scaleY, obj.scalePoint)
		* g.Skew(obj.skewAngleX, obj.skewAngleY, obj.skewPoint)
		* g.Rotate(obj.rotAngle, obj.rotPoint)
		* g.Move(obj.topLeftX, obj.topLeftY));
	*/
	g.SetTransform(g.Identity());
	const auto rotate_pivot_point = g.GetTransformPoint(obj.rotPoint);
	const auto scale_pivot_point = g.GetTransformPoint(obj.scalePoint);
	const auto skew_pivot_point = g.GetTransformPoint(obj.skewPoint);
	const glm::vec3 g_pos(obj.topLeftX, obj.topLeftY, 0.0f);

	// The original Direct2D code built:  Scale * Skew * Rotate * Move
	// D2D uses row vectors, so a point is scaled first, then skewed, rotated and
	// finally moved. glm uses column vectors, so the equivalent matrix is:
	//   model = Move * Rotate * Skew * Scale
	// Every pivot is relative to the untransformed rectangle (0,0)-(w,h), exactly
	// as in the original where the pivots came from the geometry's own bounds.

	// Scale about scale pivot
	glm::mat4 scale(1.0f);
	scale = glm::translate(scale, scale_pivot_point);
	scale = glm::scale(scale, glm::vec3(obj.scaleX, obj.scaleY, 1.0f));
	scale = glm::translate(scale, -scale_pivot_point);

	// Skew about skew pivot, angles in degrees like D2D1::Matrix3x2F::Skew:
	//   x' = x + y * tan(skewAngleX)
	//   y' = y + x * tan(skewAngleY)
	// glm is column-major: m[col][row]
	glm::mat4 shear(1.0f);
	shear[1][0] = std::tan(glm::radians(obj.skewAngleX));
	shear[0][1] = std::tan(glm::radians(obj.skewAngleY));

	glm::mat4 skew(1.0f);
	skew = glm::translate(skew, skew_pivot_point);
	skew = skew * shear;
	skew = glm::translate(skew, -skew_pivot_point);

	// Rotate about rotation pivot (degrees, clockwise on screen like D2D)
	glm::mat4 rotate(1.0f);
	rotate = glm::translate(rotate, rotate_pivot_point);
	rotate = glm::rotate(rotate, glm::radians(obj.rotAngle), glm::vec3(0.0f, 0.0f, 1.0f));
	rotate = glm::translate(rotate, -rotate_pivot_point);

	const glm::mat4 move = glm::translate(glm::mat4(1.0f), g_pos);

	const glm::mat4 model = move * rotate * skew * scale;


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
