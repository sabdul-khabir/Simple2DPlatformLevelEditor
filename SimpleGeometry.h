#pragma once
// Include all GLM core / GLSL features
#include <glm/glm.hpp> // vec2, vec3, mat4, radians

// Include all GLM extensions
#include <glm/ext.hpp> // perspective, translate, rotate

#include "olcUTIL_Geometry2D.h"
#include <windows.h>
#include "SimpleColour.h"
#include <vector>
//#include "SharedPlatformCode.h"

// Relative drawing start co-ordinates
enum GeometryDrawStart { Default, TopLeft, Center, Assigned };

// GeometryTransformPoint is part of the shared level format
#include "SimpleLevelFile.h"

typedef struct _DefPointF
{
	float x;
	float y;
}DefPointF;

typedef struct _DefPoint
{
	int x;
	int y;
}DefPoint;

class SimpleGeometry
{
public:
	// Fill types
	enum FillType { Filled, Hollow };

	// Figure fill types
	enum FigureFillType { Winding, Alternate };

	// Path types
	enum PathType { Open, Closed };

private:
	// The fill type
	FillType fillType;

	// The default relative drawing start co-ordinate type
	GeometryDrawStart relativeDrawPos;

	// The default stroke width
	float defaultStrokeWidth;

	// True to auto-adjust brush to have the same transform as the geometry
	bool autoAdjustBrush;

	olc::utils::geom2d::rect<float> geo;
	glm::mat4 transform;

	struct D2D_RECT_F GetBoundsInternal(void);
public:

	glm::vec3 GetTransformPoint(const GeometryTransformPoint point);

public:

	SimpleGeometry() : SimpleGeometry(olc::utils::geom2d::rect<float>{}, FillType::Filled) {}
	SimpleGeometry(olc::utils::geom2d::rect<float> rc, FillType ft = FillType::Filled) :
		geo(rc) , 
		fillType(ft), 
		transform(glm::mat4(1.0f)), 
		autoAdjustBrush(false), 
		defaultStrokeWidth(1.0f),
		relativeDrawPos(Default){}

	void SetDebugGeo(float x, float y, float w, float h);
	void SetSize(float w, float h);
	void SetTransform(glm::mat4);
	glm::mat4 Scale(float x, float y, GeometryTransformPoint point);
	glm::mat4 Skew(float x, float y, GeometryTransformPoint point);
	glm::mat4 Rotate(float angle, GeometryTransformPoint point);
	glm::mat4 Move(int x, int y);
	glm::mat4 Identity(void){return glm::mat4(1.0f);}

	// Make sure tiles render aligned to geometry shape
	void SetAutoAdjustBrushTransform(bool auto_adjust);

	olc::utils::geom2d::rect<float> GetBounds2(glm::mat4 d = glm::mat4(1.0f));
	struct D2D_RECT_F GetBounds(glm::mat4 mat = glm::mat4(1.0f));
	glm::vec3 GetTranslation(void);
	const glm::mat4& GetTransform(void) const { return transform; }
	glm::vec2 GetSize(void) const { return glm::vec2(geo.size.x, geo.size.y); }

	bool ContainsPoint(int x, int y);
	void Fill(HDC);
	std::vector< DefPointF> UpdatePoints(void);
};