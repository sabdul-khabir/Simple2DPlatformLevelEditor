#include "SharedPlatformCode.h"

using namespace olc::utils::geom2d;
// Create geometry from a geometry definition
// The shape type, pos/width/height and all transform parameters and surface type must be filled in
// Remaining members of GeometryDefinition are ignored
SimpleGeometry SharedTools::CreateGeometry(GeometryDefinition &obj)
{
	SimpleGeometry g;

	// Create geometry
	if (obj.shape == GT_Rectangle)
		g = MakeRectangleGeometry(obj.width, obj.height);

	// Transform geometry
	g.SetTransform(
		g.Scale(obj.scaleX, obj.scaleY, obj.scalePoint)
		* g.Skew(obj.skewAngleX, obj.skewAngleY, obj.skewPoint)
		* g.Rotate(obj.rotAngle, obj.rotPoint)
		* g.Move(obj.topLeftX, obj.topLeftY));

	// Make sure tiles render aligned to geometry shape
	g.SetAutoAdjustBrushTransform(true);

	return g;
}
SimpleGeometry SharedTools::MakeRectangleGeometry(int width, int height)//x1 = 0, y1 = 0
{
	rect<float> rc;
	rc.pos = { 0.0f, 0.0f };
	rc.size = { (float)width, (float)height };

	return SimpleGeometry(rc);
}